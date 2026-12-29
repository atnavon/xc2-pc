#include "DrMdoCtlRender.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrIniManager.h"
#include "DrManager.h"
#include "DrMdoAlphaTableData.h"
#include "DrMdoBillboardData.h"
#include "DrMdoEtcBufferManager.h"
#include "DrMdoGeometryBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoGeometryManager.h"
#include "DrMdoManager.h"
#include "DrMdoMaterial.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoMpfBinary.h"
#include "DrMdoMpfManager.h"
#include "DrMdoMpfRenderData.h"
#include "DrMdoMpfSamplerData.h"
#include "DrMdoOcclusionData.h"
#include "DrMdoPosBillboardData.h"
#include "DrMdoPosNodeAnim.h"
#include "DrMdoPosOcclusionData.h"
#include "DrMdoSamplerData.h"
#include "DrMdoVolumeFadeData.h"
#include "DrPixelDeferredManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjCubeMapIBL.h"
#include "DrPixelShadowObj.h"
#include "DrShdDataDepthPassShader.h"
#include "DrShdDataManager.h"
#include "DrShdDataMpfShader.h"
#include "DrShdDataShadowPassShader.h"
#include "DrShdDataStreamOutShader.h"
#include "DrShdLightClustered.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"
#include "DrShdModelShaderParamTable.h"
#include "DrShdModelShaderParamTableData.h"

#include "grlib/Buffer1.h"
#include "grlib/Buffer2.h"
#include "grlib/Buffer3.h"
#include "grlib/BufferArray.h"
#include "grlib/BufferWriter.h"
#include "grlib/ColorTarget.h"
#include "grlib/ImmediateUniformBlock.h"
#include "grlib/State.h"
#include "grlib/Texture.h"
#include "grlib/UniformUtility.h"
#include "grlib/VertexBuffer.h"

#include "mm/Function.h"

ml::DrMdoCtlRender::DrMdoCtlRender(uint8 InViewIndex)
	: ml::DrMdoCtlAnim(InViewIndex)
{
}

ml::DrMdoCtlRender::~DrMdoCtlRender()
{
}

void ml::DrMdoCtlRender::PushRenderList(ml::DrMdoRenderListItem*& InOutHead, ml::DrMdoRenderListItem*& InOutTail, uint16 InMeshIndex)
{
	MM_ASSERT(RenderListBufferIndex < Work->BinModelData->RenderListBufferSize);

	ml::DrMdoRenderListItem* Item = &RenderListBuffer[RenderListBufferIndex++];

	Item->MeshIndex = InMeshIndex;
	Item->NextItemIndexPlusOne = 0;

	if (not InOutHead)
	{
		InOutHead = Item;
	}

	if (InOutTail)
	{
		InOutTail->NextItemIndexPlusOne = RenderListBufferIndex;
	}

	InOutTail = Item;
}

bool ml::DrMdoCtlRender::IterRenderList(const ml::DrMdoRenderListItem*& InOutItem)
{
	if (not InOutItem->NextItemIndexPlusOne)
	{
		InOutItem = nullptr;

		return false;
	}

	InOutItem = &RenderListBuffer[InOutItem->NextItemIndexPlusOne - 1];

	return true;
}

void ml::DrMdoCtlRender::UpdateRender()
{
	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_MatricesUpdated))
	{
		MatFlags.Set(ml::DrMdoCtlMatFlag_OldMatricesValid);
	}
	else
	{
		MatFlags.Clear(ml::DrMdoCtlMatFlag_OldMatricesValid);
	}

	RenderFlags.Clear();
	UpdateFlags.Clear();

	UpdateNode();
}

void ml::DrMdoCtlRender::BeginRenderPass(ml::DrMdoRenderPass InPass)
{
	ActiveRenderPass = InPass;

	static constexpr const ml::bin::DrMdoTechniqueType PassToTechniqueTable[] =
	{
		ml::bin::DrMdoTechniqueType_Opacity,
		ml::bin::DrMdoTechniqueType_GBufferLast,
		ml::bin::DrMdoTechniqueType_Refraction,
		ml::bin::DrMdoTechniqueType_LightPrepass,
		ml::bin::DrMdoTechniqueType_Alpha,
		ml::bin::DrMdoTechniqueType_Alpha,
		ml::bin::DrMdoTechniqueType_Opacity,
		ml::bin::DrMdoTechniqueType_Opacity,
	};

	ActiveRenderTechnique = PassToTechniqueTable[InPass];
}

void ml::DrMdoCtlRender::BeginDepthPass()
{
	ActiveDitherMode = NO_INDEX;
	ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_Opacity;
}

void ml::DrMdoCtlRender::SetActiveShader(uint16 InShaderIndex)
{
	if (ActiveShaderIndex == InShaderIndex)
	{
		bActiveShaderDirty = false;
	}
	else
	{
		bActiveShaderDirty = true;
		ActiveShaderIndex = InShaderIndex;
		ActiveShaderParamTable = Work->ShaderParamTableData->GetTable(ActiveShaderIndex);
		ActiveShaderParamTable->BindShaderData();
	}
}

void ml::DrMdoCtlRender::SetActiveMaterial(uint16 InMaterialIndex)
{
	if (ActiveMaterialIndex == InMaterialIndex)
	{
		bActiveMaterialDirty = false;
	}
	else
	{
		bActiveMaterialDirty = true;
		ActiveMaterialIndex = InMaterialIndex;

		GRL_DRAW_MARKER(Work->Materials[InMaterialIndex].GetName());
	}
}

void ml::DrMdoCtlRender::SetupMeshRender(const ml::bin::DrMdoMesh* InBinMesh, uint32 InVolumeFadeMeshIndex)
{
	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];
	const ml::bin::DrMdoMaterialTechnique* BinMaterialTechniques = mm::Mem::Offset<ml::bin::DrMdoMaterialTechnique>(Work->BinMaterialData, BinMaterial->TechniquesOffset);
	uint32 ShaderIndex = BinMaterialTechniques[0].ShaderIndex;
	uint32 MaterialUniformBlockIndex = BinMaterialTechniques[0].VariablesUniformBlockIndex;

	for (uint32 i = 0; i < BinMaterial->TechniqueCount; ++i)
	{
		if (BinMaterialTechniques[i].Type == ActiveRenderTechnique)
		{
			ShaderIndex = BinMaterialTechniques[i].ShaderIndex;
			MaterialUniformBlockIndex = BinMaterialTechniques[i].VariablesUniformBlockIndex;

			break;
		}
	}

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	SetActiveShader(ShaderIndex);
	SetActiveMaterial(InBinMesh->MaterialIndex);

	SetupShaderRender(InBinMesh, BinMaterial, &Work->BinTechniques[ShaderIndex], MaterialUniformBlockIndex, InVolumeFadeMeshIndex);
}

void ml::DrMdoCtlRender::SetupShaderRender(const ml::bin::DrMdoMesh* InBinMesh, const ml::bin::DrMdoMaterial* InBinMaterial, const ml::bin::DrMdoTechnique* InBinTechnique, uint32 InMaterialUniformBlockIndex, uint32 InVolumeFadeMeshIndex)
{
	if (bActiveMaterialDirty)
	{
		SetupMaterialRender(InBinMaterial);
	}

	for (uint32 i = 0; i < InBinTechnique->BufferCount; ++i)
	{
		const ml::bin::DrMdoTechniqueBuffer* BinBuffer = mm::Mem::Offset<ml::bin::DrMdoTechniqueBuffer>(Work->BinMaterialData, InBinTechnique->BuffersOffset, i);
		uint32 Location = ActiveShaderParamTable->GetLocation(i);

		switch (BinBuffer->Type)
		{
			case ml::bin::DrMdoTechniqueBufferType_Static:
				BindTechniqueBuffer_Static(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_Material:
				BindTechniqueBuffer_Material(Location, InMaterialUniformBlockIndex);
				break;
			case ml::bin::DrMdoTechniqueBufferType_Light:
				BindTechniqueBuffer_Light(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_Model:
				BindTechniqueBuffer_Model(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_Bone:
				BindTechniqueBuffer_Bones(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_ModelOld:
				BindTechniqueBuffer_ModelOld(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_BoneOld:
				BindTechniqueBuffer_BonesOld(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_Fog:
				BindTechniqueBuffer_Fog(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_Toon:
				BindTechniqueBuffer_Toon(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_VolumeTexCalc:
				BindTechniqueBuffer_VolumeFade(Location, InVolumeFadeMeshIndex);
				break;
			case ml::bin::DrMdoTechniqueBufferType_GlobalIBL:
				BindTechniqueBuffer_GlobalIBL(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_ClusterParam:
				BindTechniqueBuffer_ClusterParam(Location, BinBuffer->bStorageBuffer);
				break;
			case ml::bin::DrMdoTechniqueBufferType_ClusterPointList:
				BindTechniqueBuffer_ClusterPointList(Location, BinBuffer->bStorageBuffer);
				break;
			case ml::bin::DrMdoTechniqueBufferType_ClusterSpotList:
				BindTechniqueBuffer_ClusterSpotList(Location, BinBuffer->bStorageBuffer);
				break;
			case ml::bin::DrMdoTechniqueBufferType_ClusterIndexList:
				BindTechniqueBuffer_ClusterIndexList(Location, BinBuffer->bStorageBuffer);
				break;
			case ml::bin::DrMdoTechniqueBufferType_ClusterAddressList:
				BindTechniqueBuffer_ClusterAddressList(Location, BinBuffer->bStorageBuffer);
				break;
			case ml::bin::DrMdoTechniqueBufferType_RimBloom:
				BindTechniqueBuffer_RimBloom(Location);
				break;
			case ml::bin::DrMdoTechniqueBufferType_Toon2:
				BindTechniqueBuffer_Toon2(Location);
				break;
		}
	}

	if (bActiveMaterialDirty or bActiveShaderDirty)
	{
		if (Work->Textures)
		{
			uint32 MaterialTexturesOffset = InBinMaterial->TexturesOffset;

			if (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
			{
				if (not mm::OneOf(ActiveRenderTechnique, ml::bin::DrMdoTechniqueType_Opacity, ml::bin::DrMdoTechniqueType_GBufferLast))
				{
					MaterialTexturesOffset = InBinMaterial->TexturesWithMaskOffset;
				}
			}

			const ml::bin::DrMdoMaterialTexture* BinMaterialTextures = mm::Mem::Offset<ml::bin::DrMdoMaterialTexture>(Work->BinMaterialData, MaterialTexturesOffset);

			ActiveShaderParamTable->BindTextureData(BinMaterialTextures, Work->Textures, Work->SamplerData);
		}

		uint32 FirstTechniqueTextureIndex = InBinTechnique->BufferCount;

		for (uint32 i = 0; i < InBinTechnique->TextureCount; ++i)
		{
			const ml::bin::DrMdoTechniqueTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoTechniqueTexture>(Work->BinMaterialData, InBinTechnique->TexturesOffset, i);
			uint32 Location = ActiveShaderParamTable->GetLocation(FirstTechniqueTextureIndex + i);

			switch (BinTexture->Type)
			{
				case ml::bin::DrMdoTechniqueTextureType_ColorTex:
					BindTechniqueTexture_GBufferColor(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_NormalTex:
					BindTechniqueTexture_GBufferNormal(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_LightTex:
					BindTechniqueTexture_Light(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_DepthTex:
					BindTechniqueTexture_GBufferDepth(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_ShadowMap:
					BindTechniqueTexture_ShadowBuffer(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_Capture1:
					BindTechniqueTexture_RenderView(Location, 1);
					break;
				case ml::bin::DrMdoTechniqueTextureType_Capture2:
					BindTechniqueTexture_RenderView(Location, 2);
					break;
				case ml::bin::DrMdoTechniqueTextureType_Capture3:
					BindTechniqueTexture_RenderView(Location, 3);
					break;
				case ml::bin::DrMdoTechniqueTextureType_RefractionMap:
					BindTechniqueTexture_Refraction(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_ColorDepTex:
					BindTechniqueTexture_GBufferColor(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_CaptureMain:
					BindTechniqueTexture_RenderView(Location, 0);
					break;
				case ml::bin::DrMdoTechniqueTextureType_BaseColorTex:
					BindTechniqueTexture_GBufferColor(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_SpecularIBLTex:
					BindTechniqueTexture_SpecularIBL(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_AmbBRDFTex:
					BindTechniqueTexture_AmbientBRDF(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_ScreenCapTex:
					BindTechniqueTexture_HDR(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_ToonGradTex:
					BindTechniqueTexture_ToonGrad(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_ToonRimTex:
					BindTechniqueTexture_ToonRim(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_DitherTex:
					BindTechniqueTexture_Dither(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_VolumeTex00:
					BindTechniqueTexture_Volume1(Location, InVolumeFadeMeshIndex);
					break;
				case ml::bin::DrMdoTechniqueTextureType_VolumeTex01:
					BindTechniqueTexture_Volume2(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_BackFaceDepthTex:
					BindTechniqueTexture_Thickness(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_DownDepthTex:
					BindTechniqueTexture_DownDepth(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_VelocityTex:
					BindTechniqueTexture_GBufferVelocity(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_RefractionAfterTex:
					BindTechniqueTexture_Refraction(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_Movie0:
					BindTechniqueTexture_Movie(Location, 0);
					break;
				case ml::bin::DrMdoTechniqueTextureType_Movie1:
					BindTechniqueTexture_Movie(Location, 1);
					break;
				case ml::bin::DrMdoTechniqueTextureType_Movie2:
					BindTechniqueTexture_Movie(Location, 2);
					break;
				case ml::bin::DrMdoTechniqueTextureType_Movie3:
					BindTechniqueTexture_Movie(Location, 3);
					break;
				case ml::bin::DrMdoTechniqueTextureType_DiffuseIBL:
					BindTechniqueTexture_DiffuseIBL(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_DownBaseColorTex:
					BindTechniqueTexture_DownBaseColor(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_AOTex:
					BindTechniqueTexture_GBufferNormal(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_OrientationTex:
					BindTechniqueTexture_Orientation(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_FlagWaveTex0:
					BindTechniqueTexture_FlagWave1(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_FlagWaveTex1:
					BindTechniqueTexture_FlagWave2(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_EtcTex:
					BindTechniqueTexture_GBufferEtc(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_ToonDarkGradTex:
					BindTechniqueTexture_ToonDarkGrad(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_StencilTex:
					BindTechniqueTexture_Stencil(Location);
					break;
				case ml::bin::DrMdoTechniqueTextureType_DitherCalcTex:
					BindTechniqueTexture_DitherCalc(Location);
					break;
			}
		}

		uint32 FirstTechniqueImageIndex = FirstTechniqueTextureIndex + InBinTechnique->TextureCount;

		for (uint32 i = 0; i < InBinTechnique->ImageCount; ++i)
		{
			const ml::bin::DrMdoTechniqueImage* BinImage = mm::Mem::Offset<ml::bin::DrMdoTechniqueImage>(Work->BinMaterialData, InBinTechnique->ImagesOffset, i);
			uint32 Location = ActiveShaderParamTable->GetLocation(FirstTechniqueImageIndex + i);

			switch (BinImage->Type)
			{
				case ml::bin::DrMdoTechniqueImageType_BaseColor:
					BindTechniqueImage_Color(Location);
					break;
				case ml::bin::DrMdoTechniqueImageType_Etc:
					BindTechniqueImage_Etc(Location);
					break;
				case ml::bin::DrMdoTechniqueImageType_Normal:
					BindTechniqueImage_Normal(Location);
					break;
				case ml::bin::DrMdoTechniqueImageType_Velocity:
					BindTechniqueImage_Velocity(Location);
					break;
				case ml::bin::DrMdoTechniqueImageType_ZBuff:
					BindTechniqueImage_Depth(Location);
					break;
			}
		}
	}
}

void ml::DrMdoCtlRender::SetupMaterialRender(const ml::bin::DrMdoMaterial* InBinMaterial)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrMdoMaterialRenderState MaterialRenderState;

	QueryMaterialRenderState(MaterialRenderState, InBinMaterial, ml::DrMdoMaterialDepthStencilMode_None);

	APCache.SetDepthStencil(MaterialRenderState.DepthTest, MaterialRenderState.DepthWrite, MaterialRenderState.StencilMode, MaterialRenderState.StencilValue);

	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha))
	{
		switch (ActiveRenderTechnique)
		{
			case ml::bin::DrMdoTechniqueType_Alpha:
			case ml::bin::DrMdoTechniqueType_LightPrepass:
			case ml::bin::DrMdoTechniqueType_GBufferLast:
			case ml::bin::DrMdoTechniqueType_Refraction:
				APCache.SetCull(ml::DrAPCull_None);
				break;
			default:
				APCache.SetCull(ml::DrAPCull(InBinMaterial->CullMode));
				break;
		}
	}
	else
	{
		APCache.SetCull(ml::DrAPCull(InBinMaterial->CullMode));
	}

	switch (ActiveRenderTechnique)
	{
		case ml::bin::DrMdoTechniqueType_Opacity:
		case ml::bin::DrMdoTechniqueType_Masked:
		{
			ml::DrPixelGBufferColorTargetFlags GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_Base;

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_SpecularColor)
			{
				GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_SpecularColor;
			}

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Emissive)
			{
				DrawManager->GetModelManager().GetRenderInfo().bLightEmissive = true;

				GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_HDR;
			}

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Bloom)
			{
				DrawManager->GetModelManager().GetRenderInfo().bLightBloom = true;

				GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_Bloom;
			}

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Monitor)
			{
				GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_ResponsiveAAMask;
			}

			DrawManager->GetPixelManager().SetColorTargets(GBufferTargetFlags);

			APCache.SetColorWrite(0xFFFFFFFF);

			break;
		}
		case ml::bin::DrMdoTechniqueType_Alpha:
		case ml::bin::DrMdoTechniqueType_LightPrepass:
		case ml::bin::DrMdoTechniqueType_Refraction:
		{
			if (ActiveRenderTechnique == ml::bin::DrMdoTechniqueType_Refraction)
			{
				if (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Water)
				{
					APCache.EndRefractionRender();
				}
				else
				{
					APCache.BeginRefractionRender();
				}
			}

			ml::DrPixelGBufferColorTargetFlags GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_None;

			if (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Light)
			{
				switch (MaterialRenderState.ColorWriteMode)
				{
					case ml::bin::DrMdoMaterialColorWriteMode_EmissiveBloom:
						GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_HDR | ml::DrPixelGBufferColorTargetFlag_Bloom;
						break;
					case ml::bin::DrMdoMaterialColorWriteMode_Bloom:
						GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_Bloom;
						break;
					case ml::bin::DrMdoMaterialColorWriteMode_EmissiveVolume:
						GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_HDR | ml::DrPixelGBufferColorTargetFlag_Volume;
						break;
					case ml::bin::DrMdoMaterialColorWriteMode_Volume:
						GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_Volume;
						break;
				}
			}
			else if ((InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Water) and ActiveRenderTechnique == ml::bin::DrMdoTechniqueType_Refraction)
			{
				GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_Base;
			}
			else if (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_LightAccum)
			{
				GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_LightAccum;
			}
			else
			{
				GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_HDR;
			}

			DrawManager->GetPixelManager().SetColorTargets(GBufferTargetFlags);

			break;
		}
		case ml::bin::DrMdoTechniqueType_GBufferLast:
		{
			if (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Decal)
			{
				if (MaterialRenderState.ColorWriteMode == ml::bin::DrMdoMaterialColorWriteMode_GBufferBlend)
				{
					ml::DrPixelGBufferColorTargetFlags GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_Base;

					if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_SpecularColor)
					{
						GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_SpecularColor;
					}

					if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Emissive)
					{
						DrawManager->GetModelManager().GetRenderInfo().bLightEmissive = true;

						GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_HDR;
					}

					if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Bloom)
					{
						DrawManager->GetModelManager().GetRenderInfo().bLightBloom = true;

						GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_Bloom;
					}

					if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Monitor)
					{
						GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_ResponsiveAAMask;
					}

					DrawManager->GetPixelManager().SetColorTargets(GBufferTargetFlags);

					APCache.SetColorWrite(0xFFFFFFFF);
				}
				else if (MaterialRenderState.ColorWriteMode == ml::bin::DrMdoMaterialColorWriteMode_GBufferDecal)
				{
					ml::DrPixelGBufferColorTargetFlags GBufferTargetFlags = ml::DrPixelGBufferColorTargetFlag_None;
					uint32 EtcTargetIndex = 0;
					uint32 NormalTargetIndex = 0;
					uint32 ColorWriteBitmap = 0;

					if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_Color))
					{
						GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_Color;
						ColorWriteBitmap |= 0x7;
						EtcTargetIndex++;
						NormalTargetIndex++;
					}

					if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_Metalness | ml::bin::DrMdoMaterialGBufferWriteFlag_Glossiness | ml::bin::DrMdoMaterialGBufferWriteFlag_Scattering | ml::bin::DrMdoMaterialGBufferWriteFlag_MaterialFlags))
					{
						GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_Etc;

						if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_Metalness))
						{
							ColorWriteBitmap |= 0x1 << (4 * EtcTargetIndex);
						}

						if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_Glossiness))
						{
							ColorWriteBitmap |= 0x2 << (4 * EtcTargetIndex);
						}

						if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_Scattering))
						{
							ColorWriteBitmap |= 0x4 << (4 * EtcTargetIndex);
						}

						if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_MaterialFlags))
						{
							ColorWriteBitmap |= 0x8 << (4 * EtcTargetIndex);
						}

						NormalTargetIndex++;
					}

					if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_Normal | ml::bin::DrMdoMaterialGBufferWriteFlag_AO | ml::bin::DrMdoMaterialGBufferWriteFlag_NormalSign))
					{
						if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_Normal))
						{
							ColorWriteBitmap |= 0x3 << (4 * NormalTargetIndex);
						}

						if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_AO))
						{
							ColorWriteBitmap |= 0x4 << (4 * NormalTargetIndex);
						}

						if (InBinMaterial->GBufferWriteFlags & (ml::bin::DrMdoMaterialGBufferWriteFlag_NormalSign))
						{
							ColorWriteBitmap |= 0xB << (4 * NormalTargetIndex);
						}

						GBufferTargetFlags |= ml::DrPixelGBufferColorTargetFlag_NormalsAO;
					}

					DrawManager->GetPixelManager().SetColorTargets(GBufferTargetFlags);

					APCache.SetColorWrite(ColorWriteBitmap);
				}
				else
				{
					APCache.SetColorWrite(0xFFFFFFFF);
				}

				break;
			}
		}
	}

	APCache.SetBlend(MaterialRenderState.BlendMode);
}

void ml::DrMdoCtlRender::SetupDepthRender(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InMaterialIndex, uint32 InBillboardGroupIndex, ml::DrMdoRenderDepthPassType InPassType, ml::DrShdDataDepthPassType InDepthType)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataDepthPassShader& Shader = ShaderDataManager.GetDepthPassShader(InDepthType);

	if (mm::Mem::Update(ActiveMorphState, (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Morph) ? 1 : 0))
	{
		ActiveShaderIndex = NO_INDEX;
	}

	if (mm::Mem::Update(ActiveShaderIndex, InDepthType))
	{
		ActiveDitherMode = NO_INDEX;

		Shader.BindShader(ActiveMorphState, InPassType);

		if (Shader.GetStaticUniformBlockLocation() != NO_INDEX)
		{
			DrawManager->GetCalcManager().GetViewManager().GetStaticUniformBlock()->BindUniformBlock(Shader.GetStaticUniformBlockLocation());
		}

		if (Shader.GetMotionStorageBufferLocation() != NO_INDEX)
		{
			ShaderDataManager.GetStreamOutBuffer(0)->BindStorageBuffer(Shader.GetMotionStorageBufferLocation());
		}

		if (Shader.GetDitherTexture2Location() != NO_INDEX)
		{
			grlib::Texture* Texture = DrawManager->GetIniManager().GetDitherTexture(1);

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
			APCache.SetTexture(Texture, Shader.GetDitherTexture1Location());
		}

		if (Shader.GetFlagWaveTexture1Location() != NO_INDEX)
		{
			grlib::Texture* Texture = DrawManager->GetIniManager().GetFlagWaveTexture(0);

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
			APCache.SetTexture(Texture, Shader.GetFlagWaveTexture1Location());
		}

		if (Shader.GetFlagWaveTexture2Location() != NO_INDEX)
		{
			grlib::Texture* Texture = DrawManager->GetIniManager().GetFlagWaveTexture(1);

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
			APCache.SetTexture(Texture, Shader.GetFlagWaveTexture2Location());
		}
	}

	if (Shader.GetAlphaTestUniformBlockLocation() != NO_INDEX)
	{
		float AlphaRef = InBinMaterial->AlphaTestRef;

		switch (InDepthType)
		{
			case ml::DrShdDataDepthPassType_IP:
			case ml::DrShdDataDepthPassType_ITAP:
			case ml::DrShdDataDepthPassType_ITRP:
			case ml::DrShdDataDepthPassType_IBP:
			case ml::DrShdDataDepthPassType_IBTAP:
			case ml::DrShdDataDepthPassType_IBTRP:
			{
				if (AlphaRef == 0)
				{
					AlphaRef = 0.5f;
				}

				break;
			}
		}

		grlib::Buffer1* UniformBlock = ShaderDataManager.GetAlphaTestUniformBlock(AlphaRef);

		UniformBlock->BindUniformBlock(Shader.GetAlphaTestUniformBlockLocation());
	}

	if (Shader.GetAlphaTestTextureLocation() != NO_INDEX)
	{
		const ml::bin::DrMdoMaterialTexture* BinMaskTexture = mm::Mem::Offset<ml::bin::DrMdoMaterialTexture>(Work->BinMaterialData, Work->BinMaterialData->AlphaTestTexturesOffset, InBinMaterial->MaskTextureIndex);

		grlib::Texture* Texture = Work->Textures[BinMaskTexture->TextureIndex];
		grlib::Sampler* Sampler;

		if (Texture->GetLevelCount() > 1)
		{
			Sampler = Work->SamplerData->GetSampler(BinMaskTexture->MipmapSamplerIndex);
		}
		else
		{
			Sampler = Work->SamplerData->GetSampler(BinMaskTexture->SamplerIndex);
		}

		APCache.SetTexture(Texture, Sampler, Shader.GetAlphaTestTextureLocation());
	}

	if (Shader.GetModelUniformBlockLocation() != NO_INDEX)
	{
		Work->ModelUniformBlock->BindUniformBlock(Shader.GetModelUniformBlockLocation());
	}

	if (Shader.GetDitherUniformBlockLocation() != NO_INDEX)
	{
		if (mm::Mem::Update(ActiveDitherMode, (RenderFlags.Test(ml::DrMdoRenderFlag_DepthInvDither)) ? 2 : 1))
		{
			grlib::Texture* Texture = DrawManager->GetIniManager().GetDitherTexture(ActiveDitherMode);

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);

			if (Shader.GetDitherTexture2Location() != NO_INDEX)
			{
				APCache.SetTexture(Texture, Shader.GetDitherTexture2Location());
			}
			else if (Shader.GetDitherTexture1Location() != NO_INDEX)
			{
				APCache.SetTexture(Texture, Shader.GetDitherTexture1Location());
			}

			grlib::Buffer2* DitherUniformBlock;

			if (ActiveDitherMode == 2)
			{
				DitherUniformBlock = DrawManager->GetCalcManager().GetViewManager().GetInvDitherUniformBlock();
			}
			else
			{
				DitherUniformBlock = DrawManager->GetCalcManager().GetViewManager().GetDitherUniformBlock();
			}

			DitherUniformBlock->BindUniformBlock(Shader.GetDitherUniformBlockLocation());
		}
	}

	if (Shader.GetBillboardUniformBlockLocation() != NO_INDEX)
	{
		Work->InstanceBillboardData->BindUniformBlock(InBillboardGroupIndex, Shader.GetBillboardUniformBlockLocation());
	}

	if (Shader.GetFlagWaveUniformBlockLocation() != NO_INDEX)
	{
		if (Work->FlagWaveData)
		{
			Work->FlagWaveData->UniformBlockArray->Get(Work->FlagWaveData->BinMaterialIndices[InMaterialIndex])->BindUniformBlock(Shader.GetFlagWaveUniformBlockLocation());
		}
	}
}

void ml::DrMdoCtlRender::SetupShadowRender(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InMaterialIndex, ml::DrMdoRenderShadowType InShadowType)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	ml::DrShdDataShadowPassType ShaderType;
	ml::DrShdDataFetchType FetchType;
	ml::DrShdDataFetchType MorphFetchType;
	uint32 TextureType;

	switch (InShadowType)
	{
		case ml::DrMdoRenderShadowType_D:
			ShaderType = ml::DrShdDataShadowPassType_Default;
			FetchType = ml::DrShdDataFetchType_ShadowObj;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowObj;
			TextureType = 1;
			break;
		case ml::DrMdoRenderShadowType_DTA:
			ShaderType = ml::DrShdDataShadowPassType_Default;
			FetchType = ml::DrShdDataFetchType_ShadowObjTex;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowObjTex;
			TextureType = 2;
			break;
		case ml::DrMdoRenderShadowType_DTR:
			ShaderType = ml::DrShdDataShadowPassType_Default;
			FetchType = ml::DrShdDataFetchType_ShadowObjTex;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowObjTex;
			TextureType = 3;
			break;
		case ml::DrMdoRenderShadowType_I:
			ShaderType = ml::DrShdDataShadowPassType_Instance;
			FetchType = ml::DrShdDataFetchType_ShadowObj;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowObj;
			TextureType = 1;
			break;
		case ml::DrMdoRenderShadowType_ITA:
			ShaderType = ml::DrShdDataShadowPassType_Instance;
			FetchType = ml::DrShdDataFetchType_ShadowObjTex;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowObjTex;
			TextureType = 2;
			break;
		case ml::DrMdoRenderShadowType_ITR:
			ShaderType = ml::DrShdDataShadowPassType_Instance;
			FetchType = ml::DrShdDataFetchType_ShadowObjTex;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowObjTex;
			TextureType = 3;
			break;
		case ml::DrMdoRenderShadowType_M:
			ShaderType = ml::DrShdDataShadowPassType_Motion;
			FetchType = ml::DrShdDataFetchType_ShadowMot;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowMot;
			TextureType = 1;
			break;
		case ml::DrMdoRenderShadowType_MTA:
			ShaderType = ml::DrShdDataShadowPassType_Motion;
			FetchType = ml::DrShdDataFetchType_ShadowMotTex;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowMotTex;
			TextureType = 2;
			break;
		case ml::DrMdoRenderShadowType_MTR:
			ShaderType = ml::DrShdDataShadowPassType_Motion;
			FetchType = ml::DrShdDataFetchType_ShadowMotTex;
			MorphFetchType = ml::DrShdDataFetchType_MofShadowMotTex;
			TextureType = 3;
			break;
		case ml::DrMdoRenderShadowType_IM:
			ShaderType = ml::DrShdDataShadowPassType_InstanceNodeAnim;
			FetchType = ml::DrShdDataFetchType_ShadowMotInst;
			MorphFetchType = ml::DrShdDataFetchType_ShadowMotInst;
			TextureType = 1;
			break;
		case ml::DrMdoRenderShadowType_IMTA:
			ShaderType = ml::DrShdDataShadowPassType_InstanceNodeAnim;
			FetchType = ml::DrShdDataFetchType_ShadowMotInstTex;
			MorphFetchType = ml::DrShdDataFetchType_ShadowMotInstTex;
			TextureType = 2;
			break;
		case ml::DrMdoRenderShadowType_IMTR:
			ShaderType = ml::DrShdDataShadowPassType_InstanceNodeAnim;
			FetchType = ml::DrShdDataFetchType_ShadowMotInstTex;
			MorphFetchType = ml::DrShdDataFetchType_ShadowMotInstTex;
			TextureType = 3;
			break;
		case ml::DrMdoRenderShadowType_FW:
			ShaderType = ml::DrShdDataShadowPassType_FlagWave;
			FetchType = ml::DrShdDataFetchType_ShadowFw;
			MorphFetchType = ml::DrShdDataFetchType_ShadowFw;
			TextureType = 1;
			break;
		case ml::DrMdoRenderShadowType_FW_TA:
			ShaderType = ml::DrShdDataShadowPassType_FlagWave;
			FetchType = ml::DrShdDataFetchType_ShadowFw;
			MorphFetchType = ml::DrShdDataFetchType_ShadowFw;
			TextureType = 2;
			break;
		case ml::DrMdoRenderShadowType_FW_TR:
			ShaderType = ml::DrShdDataShadowPassType_FlagWave;
			FetchType = ml::DrShdDataFetchType_ShadowFw;
			MorphFetchType = ml::DrShdDataFetchType_ShadowFw;
			TextureType = 3;
			break;
	}

	ml::DrShdDataShadowPassShader& Shader = ShaderDataManager.GetShadowPassShader(ShaderType);

	Shader.SetTexType(TextureType);
	Shader.SetSpotType(1);

	if (mm::Mem::Update(ActiveMorphState, (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Morph) ? 1 : 0))
	{
		ActiveShaderIndex = NO_INDEX;
	}

	if (mm::Mem::Update(ActiveShaderIndex, InShadowType))
	{
		Shader.BindShader(ShaderDataManager.GetVertexFetch(ActiveMorphState ? MorphFetchType : FetchType));

		if (Shader.GetMotionStorageBufferLocation() != NO_INDEX)
		{
			ShaderDataManager.GetStreamOutBuffer(0)->BindStorageBuffer(Shader.GetMotionStorageBufferLocation());
		}

		if (Shader.GetFlagWaveTexture1Location() != NO_INDEX)
		{
			grlib::Texture* Texture = DrawManager->GetIniManager().GetFlagWaveTexture(0);

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
			APCache.SetTexture(Texture, Shader.GetFlagWaveTexture1Location());
		}

		if (Shader.GetFlagWaveTexture2Location() != NO_INDEX)
		{
			grlib::Texture* Texture = DrawManager->GetIniManager().GetFlagWaveTexture(1);

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
			APCache.SetTexture(Texture, Shader.GetFlagWaveTexture2Location());
		}
	}

	if (Shader.GetShadowUniformBlockLocation() != NO_INDEX)
	{
		if (ActiveShadowEtcUniformBlock)
		{
			ActiveShadowEtcUniformBlock->Bind(Shader.GetShadowUniformBlockLocation());
		}
		else if (ActiveShadowUniformBlock)
		{
			ActiveShadowUniformBlock->BindUniformBlock(Shader.GetShadowUniformBlockLocation());
		}
		else
		{
			MM_UNREACHABLE();
		}
	}

	if (Shader.GetAlphaTestUniformBlockLocation() != NO_INDEX)
	{
		grlib::Buffer1* UniformBlock = ShaderDataManager.GetAlphaTestUniformBlock(InBinMaterial->AlphaTestRef);

		UniformBlock->BindUniformBlock(Shader.GetAlphaTestUniformBlockLocation());
	}

	if (TextureType > 1 and Shader.GetAlphaTestTextureLocation() != NO_INDEX)
	{
		const ml::bin::DrMdoMaterialTexture* BinMaskTexture = mm::Mem::Offset<ml::bin::DrMdoMaterialTexture>(Work->BinMaterialData, Work->BinMaterialData->AlphaTestTexturesOffset, InBinMaterial->MaskTextureIndex);

		grlib::Texture* Texture = Work->Textures[BinMaskTexture->TextureIndex];
		grlib::Sampler* Sampler;

		if (Texture->GetLevelCount() > 1)
		{
			Sampler = Work->SamplerData->GetSampler(BinMaskTexture->MipmapSamplerIndex);
		}
		else
		{
			Sampler = Work->SamplerData->GetSampler(BinMaskTexture->SamplerIndex);
		}

		APCache.SetTexture(Texture, Sampler, Shader.GetAlphaTestTextureLocation());
	}

	if (Shader.GetModelUniformBlockLocation() != NO_INDEX)
	{
		Work->ModelUniformBlock->BindUniformBlock(Shader.GetModelUniformBlockLocation());
	}

	if (Shader.GetNodeAnimUniformBlockLocation() != NO_INDEX)
	{
		DrawManager->GetModelManager().GetEtcBufferManager().BindUniformBlock(Work->NodeAnimData->GetEtcBufferIndex(), Shader.GetNodeAnimUniformBlockLocation());
	}

	if (Shader.GetFlagWaveUniformBlockLocation() != NO_INDEX)
	{
		if (Work->FlagWaveData)
		{
			Work->FlagWaveData->UniformBlockArray->Get(Work->FlagWaveData->BinMaterialIndices[InMaterialIndex])->BindUniformBlock(Shader.GetFlagWaveUniformBlockLocation());
		}
	}
}

void ml::DrMdoCtlRender::SetupMpfRender(const ml::bin::DrMdoMpfMaterial* InBinMaterial, ml::DrMdoMpfSamplerData& InSamplerData, bool bInFade, ml::DrShdDataMpfType InMpfType)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataMpfShader& Shader = ShaderDataManager.GetMpfShader(InMpfType);

	bool bUniformBlockMode = (InBinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_UniformBlock) and Shader.GetMaterialUniformBlockLocation() != NO_INDEX;

	Shader.SetUniformBlockMode(bUniformBlockMode ? 1 : 2);
	Shader.SetDitherMode(bInFade ? 1 : 2);
	Shader.BindShader(bInFade ? 1 : 0);

	if (Shader.GetMpfUniformBlockLocation() != NO_INDEX)
	{
		DrawManager->GetCalcManager().GetViewManager().GetMpfUniformBlock()->BindUniformBlock(Shader.GetMpfUniformBlockLocation());
	}

	if (bUniformBlockMode)
	{
		Work->MaterialUniformBlockArray->Get(InBinMaterial->UniformBlockIndex)->BindUniformBlock(Shader.GetMaterialUniformBlockLocation());
	}

	if ((bInFade or Shader.IsForceDither() or Shader.GetMaskTextureLocation() != NO_INDEX) and Shader.GetAlphaTestUniformBlockLocation() != NO_INDEX)
	{
		ShaderDataManager.GetAlphaTestUniformBlock(InBinMaterial->AlphaTestRef)->BindUniformBlock(Shader.GetAlphaTestUniformBlockLocation());
	}

	if (Shader.GetColorTextureLocation() != NO_INDEX)
	{
		APCache.SetTexture(Work->Textures[InBinMaterial->ColorTextureIndex], InSamplerData.GetSampler(ml::DrMdoMpfSamplerType_Color), Shader.GetColorTextureLocation());
	}

	if (Shader.GetNormalTextureLocation() != NO_INDEX)
	{
		APCache.SetTexture(Work->Textures[InBinMaterial->NormalTextureIndex], InSamplerData.GetSampler(ml::DrMdoMpfSamplerType_Normal), Shader.GetNormalTextureLocation());
	}

	if (Shader.GetMaskTextureLocation() != NO_INDEX)
	{
		APCache.SetTexture(Work->Textures[InBinMaterial->MaskTextureIndex], InSamplerData.GetSampler(ml::DrMdoMpfSamplerType_Mask), Shader.GetMaskTextureLocation());
	}

	if ((bInFade or Shader.IsForceDither()) and Shader.GetDitherTextureLocation() != NO_INDEX)
	{
		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(DrawManager->GetIniManager().GetDitherTexture(1), Shader.GetDitherTextureLocation());
	}

	if (Shader.GetWindUniformBlockLocation() != NO_INDEX)
	{
		DrawManager->GetModelManager().GetMpfManager()->GetWindUniformBlock()->BindUniformBlock(Shader.GetWindUniformBlockLocation());
	}

	if (Shader.GetOldWindUniformBlockLocation() != NO_INDEX)
	{
		DrawManager->GetModelManager().GetMpfManager()->GetWindUniformBlock()->BindOldUniformBlock(Shader.GetOldWindUniformBlockLocation());
	}
}

void ml::DrMdoCtlRender::QueryMaterialRenderState(ml::DrMdoMaterialRenderState& OutState, const ml::bin::DrMdoMaterial* InBinMaterial, ml::DrMdoMaterialDepthStencilMode InDepthStencilMode)
{
	OutState.ColorWriteMode = InBinMaterial->ColorWriteMode;
	OutState.BlendMode = ml::DrAPBlend(InBinMaterial->BlendMode);
	OutState.DepthTest = ml::DrAPDepthTest(InBinMaterial->DepthMode);
	OutState.DepthWrite = (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_DepthWrite) ? ml::DrAPDepthWrite_Enabled : ml::DrAPDepthWrite_Disabled;
	OutState.StencilMode = ml::DrAPStencilMode(InBinMaterial->StencilMode);
	OutState.StencilValue = InBinMaterial->StencilValue;

	switch (ActiveRenderTechnique)
	{
		case ml::bin::DrMdoTechniqueType_Alpha:
		{
			if (OutState.ColorWriteMode == ml::bin::DrMdoMaterialColorWriteMode_Opacity)
			{
				OutState.BlendMode = ml::DrAPBlend_AlphaBlend;
				OutState.ColorWriteMode = ml::bin::DrMdoMaterialColorWriteMode_Alpha;
			}

			OutState.StencilMode = ml::DrAPStencilMode_Disabled;
			OutState.StencilValue = 0;

			break;
		}
		case ml::bin::DrMdoTechniqueType_LightPrepass:
		{
			OutState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			OutState.StencilMode = ml::DrAPStencilMode_Disabled;
			OutState.StencilValue = 0;

			if (Alpha < 1.0f)
			{
				OutState.DepthTest = ml::DrAPDepthTest_Equal;
				OutState.BlendMode = ml::DrAPBlend_None;
			}

			if (MatFlags.Test(ml::DrMdoCtlMatFlag_WriteStencil))
			{
				OutState.StencilMode = ml::DrAPStencilMode_Write;
				OutState.StencilValue |= ml::DrStencilFlag_Bloom;
			}

			break;
		}
		case ml::bin::DrMdoTechniqueType_GBufferLast:
		{
			if (OutState.ColorWriteMode == ml::bin::DrMdoMaterialColorWriteMode_GBufferBlend)
			{
				OutState.StencilValue ^= ml::DrStencilFlag_AmbientOcclusion;

				if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Static))
				{
					OutState.StencilValue |= ml::DrStencilFlag_Motion;
				}

				if (MatFlags.Test(ml::DrMdoCtlMatFlag_WriteStencil))
				{
					OutState.StencilMode = ml::DrAPStencilMode_Write;
					OutState.StencilValue |= ml::DrStencilFlag_Bloom;
				}
			}
			else
			{
				OutState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			}

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Emissive)
			{
				OutState.StencilValue |= ml::DrStencilFlag_Emissive;
			}

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Bloom)
			{
				OutState.StencilValue |= ml::DrStencilFlag_Bloom;
			}

			break;
		}
		case ml::bin::DrMdoTechniqueType_Refraction:
		{
			if (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Water)
			{
				OutState.BlendMode = ml::DrAPBlend_None;
			}
			else
			{
				OutState.BlendMode = ml::DrAPBlend_AlphaBlendTarget0;
			}

			OutState.StencilMode = ml::DrAPStencilMode_Write;
			OutState.StencilValue = ml::DrStencilFlag_AmbientOcclusion;

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Emissive)
			{
				OutState.StencilValue |= ml::DrStencilFlag_Emissive;
			}

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Bloom)
			{
				OutState.StencilValue |= ml::DrStencilFlag_Bloom;
			}

			if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Static))
			{
				OutState.StencilValue |= ml::DrStencilFlag_Motion;
			}

			break;
		}
		default:
		{
			OutState.BlendMode = ml::DrAPBlend_None;

			if (InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
			{
				if (RenderFlags.Test(ml::DrMdoRenderFlag_MaskedDepthWrite) or InBinMaterial->Flags & ml::bin::DrMdoMaterialFlag_AlwaysDepthWrite)
				{
					OutState.DepthWrite = ml::DrAPDepthWrite_Enabled;
				}
				else
				{
					OutState.DepthWrite = ml::DrAPDepthWrite_Disabled;
					OutState.DepthTest = ml::DrAPDepthTest_Equal;
				}
			}
			else if (MatFlags.Test(ml::DrMdoCtlMatFlag_DepthPrepassForced)
				and InDepthStencilMode != ml::DrMdoMaterialDepthStencilMode_Material
				and not InBinMaterial->DepthWriteMode
				and not (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_NoDepth)
				and not (InBinMaterial->Flags & (ml::bin::DrMdoMaterialFlag_AlwaysDepthWrite | ml::bin::DrMdoMaterialFlag_Glow)))
			{
				OutState.DepthWrite = ml::DrAPDepthWrite_Disabled;
				OutState.DepthTest = ml::DrAPDepthTest_Equal;
			}
			else
			{
				OutState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			}

			OutState.StencilValue ^= ml::DrStencilFlag_AmbientOcclusion;

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Emissive)
			{
				OutState.StencilValue |= ml::DrStencilFlag_Emissive;
			}

			if (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Bloom)
			{
				OutState.StencilValue |= ml::DrStencilFlag_Bloom;
			}

			if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Static))
			{
				OutState.StencilValue |= ml::DrStencilFlag_Motion;
			}

			if (MatFlags.Test(ml::DrMdoCtlMatFlag_WriteStencil))
			{
				OutState.StencilMode = ml::DrAPStencilMode_Write;
				OutState.StencilValue |= ml::DrStencilFlag_Bloom;
			}
		}

		break;
	}

	OutState.StencilValue &= ~ml::DrStencilFlag_LodBlend;
}

void ml::DrMdoCtlRender::SetupMaterialDepthStencil(const ml::bin::DrMdoMaterial* InBinMaterial, ml::DrMdoMaterialDepthStencilMode InDepthStencilMode)
{
	ml::DrMdoMaterialRenderState MaterialRenderState;

	QueryMaterialRenderState(MaterialRenderState, InBinMaterial, InDepthStencilMode);

	switch (InDepthStencilMode)
	{
		case ml::DrMdoMaterialDepthStencilMode_None:
			return;
		case ml::DrMdoMaterialDepthStencilMode_OpacityTest:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Equal;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityWrite:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityWriteLodBlendMask:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityTestLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Equal;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityTestInvLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Equal;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_GBufferLastTestLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_LessEqual;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_GBufferLastTestInvLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_LessEqual;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_Material:
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessFirst:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessFirstLodBlendMask:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessSecond:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessSecondLodBlendMask:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
	}

	DrawManager->GetAPCache().SetDepthStencil(MaterialRenderState.DepthTest, MaterialRenderState.DepthWrite, MaterialRenderState.StencilMode, MaterialRenderState.StencilValue);
}

void ml::DrMdoCtlRender::SetupMaterialPrepassDepthStencil(const ml::bin::DrMdoMaterial* InBinMaterial, ml::DrMdoMaterialDepthStencilMode InDepthStencilMode)
{
	ml::DrMdoMaterialRenderState MaterialRenderState;

	QueryMaterialRenderState(MaterialRenderState, InBinMaterial, InDepthStencilMode);

	MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;

	if (MaterialRenderState.StencilMode == ml::DrAPStencilMode_WriteFaceDetail)
	{
		MaterialRenderState.DepthTest = ml::DrAPDepthTest_Equal;
	}
	else
	{
		MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
	}

	switch (InDepthStencilMode)
	{
		case ml::DrMdoMaterialDepthStencilMode_None:
			return;
		case ml::DrMdoMaterialDepthStencilMode_OpacityTest:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Equal;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityWrite:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityWriteLodBlendMask:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityTestLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Equal;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_OpacityTestInvLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Equal;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_GBufferLastTestLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_LessEqual;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_GBufferLastTestInvLodBlend:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_LessEqual;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_TestLodBlend;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_Material:
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessFirst:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessFirstLodBlendMask:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Disabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessSecond:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			break;
		case ml::DrMdoMaterialDepthStencilMode_ThicknessSecondLodBlendMask:
			MaterialRenderState.DepthWrite = ml::DrAPDepthWrite_Enabled;
			MaterialRenderState.DepthTest = ml::DrAPDepthTest_Less;
			MaterialRenderState.StencilMode = ml::DrAPStencilMode_Write;
			MaterialRenderState.StencilValue |= ml::DrStencilFlag_LodBlend;
			break;
	}

	DrawManager->GetAPCache().SetDepthStencil(MaterialRenderState.DepthTest, MaterialRenderState.DepthWrite, MaterialRenderState.StencilMode, MaterialRenderState.StencilValue);
}

void ml::DrMdoCtlRender::BindMeshToonOutline(const ml::bin::DrMdoMesh* InBinMesh)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_ToonOutline)
	{
		Work->GeometryData->BindEtcVertexData(InBinMesh->VertexBufferIndex);
	}
}

void ml::DrMdoCtlRender::BindMeshMorph(const ml::bin::DrMdoMesh* InBinMesh)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_Morph)
	{
		Work->GeometryData->BindMorphVertexData(InBinMesh->VertexBufferIndex, Work->MorphBufferArray);
	}
}

void ml::DrMdoCtlRender::BindMeshNodeAnim(const ml::bin::DrMdoMesh* InBinMesh)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_NodeAnim)
	{
		DrawManager->GetModelManager().GetEtcBufferManager().BindUniformBlock(Work->NodeAnimData->GetEtcBufferIndex(), ActiveShaderParamTable->GetNodeAnimUniformBlockLocation());
	}
}

void ml::DrMdoCtlRender::BindMeshBillboard(const ml::bin::DrMdoMesh* InBinMesh)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_Billboard)
	{
		Work->BillboardData->BindUniformBlock(InBinMesh->BillboardIndex, ActiveShaderParamTable->GetBillboardUniformBlockLocation());
	}
}

void ml::DrMdoCtlRender::BindMeshInstanceBillboard(const ml::bin::DrMdoMesh* InBinMesh)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_Billboard)
	{
		Work->InstanceBillboardData->BindUniformBlock(InBinMesh->BillboardIndex, ActiveShaderParamTable->GetBillboardUniformBlockLocation());
	}
}

void ml::DrMdoCtlRender::BindMeshOcclusion(const ml::bin::DrMdoMesh* InBinMesh)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_Occlusion)
	{
		Work->OcclusionData->GetUniformBlockArray()->Get(InBinMesh->OcclusionIndex)->BindUniformBlock(ActiveShaderParamTable->GetOcclusionUniformBlockLocation());
	}
}

void ml::DrMdoCtlRender::BindMeshInstanceOcclusion(const ml::bin::DrMdoMesh* InBinMesh)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_Occlusion)
	{
		DrawManager->GetModelManager().GetEtcBufferManager().BindUniformBlock(Work->InstanceOcclusionData->GetEtcBufferIndex(), ActiveShaderParamTable->GetOcclusionUniformBlockLocation());
	}
}

void ml::DrMdoCtlRender::BindMeshInstanceMove(const ml::bin::DrMdoMesh* InBinMesh, uint32 InEtcBufferIndex, uint32 InFirstInstanceIndex, uint32 InInstanceCount)
{
	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_InstanceMove)
	{
		uint32 Offset = GetInstanceMoveSize() * InFirstInstanceIndex;
		uint32 Size = GetInstanceMoveSize() * InInstanceCount;

		DrawManager->GetModelManager().GetEtcBufferManager().BindStorageBuffer(InEtcBufferIndex, ActiveShaderParamTable->GetInstanceMoveStorageBufferLocation(), Offset, Size);
	}
}

void ml::DrMdoCtlRender::DrawMesh(const ml::bin::DrMdoMesh* InBinMesh, bool bInDepthIndexBuffer)
{
	uint32 IndexBufferIndex;

	if (bInDepthIndexBuffer and (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_DepthIndexBuffer))
	{
		IndexBufferIndex = InBinMesh->DepthIndexBufferIndex;
	}
	else
	{
		IndexBufferIndex = InBinMesh->IndexBufferIndex;
	}

	Work->GeometryData->DrawIndexData(IndexBufferIndex);
}

void ml::DrMdoCtlRender::DrawMeshInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceCount, bool bInDepthIndexBuffer)
{
	uint32 IndexBufferIndex;

	if (bInDepthIndexBuffer and (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_DepthIndexBuffer))
	{
		IndexBufferIndex = InBinMesh->DepthIndexBufferIndex;
	}
	else
	{
		IndexBufferIndex = InBinMesh->IndexBufferIndex;
	}

	Work->GeometryData->DrawIndexDataInstanced(IndexBufferIndex, InInstanceCount);
}

void ml::DrMdoCtlRender::ClearActiveRenderState()
{
	ActiveShaderIndex = NO_INDEX;
	ActiveMaterialIndex = NO_INDEX;
	bActiveShaderDirty = true;
	bActiveMaterialDirty = true;
	ActiveMorphState = NO_INDEX;
	ActiveDitherMode = NO_INDEX;
	Work->GeometryData->ClearBoundVertexData();
}

void ml::DrMdoCtlRender::ClearActiveSeamRenderState()
{
	ActiveShaderIndex = NO_INDEX;
	ActiveMaterialIndex = NO_INDEX;
	bActiveShaderDirty = true;
	bActiveMaterialDirty = true;
	ActiveMorphState = NO_INDEX;
	ActiveDitherMode = NO_INDEX;
}

void ml::DrMdoCtlRender::UpdateMaterialUniformBlocks(const mm::Bitmap32& InMaterialRenderBitmap)
{
	for (uint32 i = 0; i < Work->MaterialCount; ++i)
	{
		if (InMaterialRenderBitmap.Test(i))
		{
			UpdateMaterialUniformBlock(&Work->BinMaterials[i], Work->Materials[i]);
		}
	}
}

void ml::DrMdoCtlRender::UpdateMaterialUniformBlock(const ml::bin::DrMdoMaterial* InBinMaterial, const ml::DrMdoMaterial& InMaterial)
{
	const ml::bin::DrMdoMaterialTechnique* BinMaterialTechnique = mm::Mem::Offset<ml::bin::DrMdoMaterialTechnique>(Work->BinMaterialData, InBinMaterial->TechniquesOffset, 0);
	const ml::bin::DrMdoTechnique* BinTechnique = &Work->BinTechniques[BinMaterialTechnique->ShaderIndex];

	if (not BinTechnique->VariableCount)
	{
		return;
	}

	if (mm::OneOf(BinMaterialTechnique->Type,
		ml::bin::DrMdoTechniqueType_Opacity,
		ml::bin::DrMdoTechniqueType_GBufferLast,
		ml::bin::DrMdoTechniqueType_Refraction))
	{
		ActiveRenderPass = ml::DrMdoRenderPass_Opacity;
	}
	else
	{
		ActiveRenderPass = ml::DrMdoRenderPass_Alpha;
	}

	grlib::Buffer2* UniformBlock = Work->MaterialUniformBlockArray->Get(BinMaterialTechnique->VariablesUniformBlockIndex);
	grlib::BufferWriter Writer(UniformBlock->GetBuffer());

	for (uint32 i = 0; i < BinTechnique->VariableCount; ++i)
	{
		const ml::bin::DrMdoTechniqueVariable* BinVariable = mm::Mem::Offset<ml::bin::DrMdoTechniqueVariable>(Work->BinMaterialData, BinTechnique->VariablesOffset, i);

		switch (BinVariable->Type)
		{
			case ml::bin::DrMdoTechniqueVariableType_DepthRatio:
			{
				float Value = Work->WorkValues[BinVariable->FirstWorkValueIndex + InBinMaterial->FirstWorkValueIndex];
				float InvValue = mm::Math::Max(1.0f - mm::Math::Abs(Value), 0.0f);

				Writer.Float(Value);
				Writer.Float(Value);
				Writer.Float(1.0f);
				Writer.Float(InvValue);

				break;
			}
			case ml::bin::DrMdoTechniqueVariableType_TexMatrix:
			{
				Writer.FloatArray(&Work->WorkValues[BinVariable->FirstWorkValueIndex + InBinMaterial->FirstWorkValueIndex], BinVariable->ValueCount * 8);

				break;
			}
			case ml::bin::DrMdoTechniqueVariableType_WorkFloat4:
			case ml::bin::DrMdoTechniqueVariableType_WorkColor:
			{
				Writer.FloatArray(&Work->WorkValues[BinVariable->FirstWorkValueIndex + InBinMaterial->FirstWorkValueIndex], BinVariable->ValueCount * 4);

				break;
			}
			case ml::bin::DrMdoTechniqueVariableType_ProjectionMat:
			case ml::bin::DrMdoTechniqueVariableType_NomProjectionMat:
			{
				uint32 ValueCursor = BinVariable->FirstWorkValueIndex + InBinMaterial->FirstWorkValueIndex;

				for (uint32 j = 0; j < BinVariable->ValueCount; ++j)
				{
					mm::Mat44 Matrix(&Work->WorkValues[ValueCursor]);

					Writer.Mat34Transpose(Matrix);
					ValueCursor += 16;
				}

				break;
			}
			case ml::bin::DrMdoTechniqueVariableType_AlphaInfo:
			{
				float MaterialAlphaRef = InMaterial.GetAlphaTestRef();
				float MaterialAlpha = InMaterial.GetAlpha();

				if (not (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_NoAlpha))
				{
					MaterialAlpha *= Alpha;
				}

				Writer.Vec4(1.0f, MaterialAlphaRef, MaterialAlpha, 1.0f);

				break;
			}
			case ml::bin::DrMdoTechniqueVariableType_MatColor:
			{
				mm::Col4 Color = InMaterial.GetColor();

				if (ActiveRenderPass != ml::DrMdoRenderPass_Opacity)
				{
					float Gamma = DrawManager->GetPixelManager().GetGamma();

					Color.R = mm::Math::Pow(Color.R, Gamma);
					Color.G = mm::Math::Pow(Color.G, Gamma);
					Color.B = mm::Math::Pow(Color.B, Gamma);
				}

				if (not (InBinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_NoAlpha))
				{
					Color.A *= Alpha;
				}

				Writer.Vec4(Color);

				break;
			}
		}
	}

	MM_ASSERT(Writer.GetCursor() == UniformBlock->GetSize());

	UniformBlock->Flush();
}

void ml::DrMdoCtlRender::UpdateMpfMaterialUniformBlocks()
{
	for (uint32 i = 0; i < Work->BinMpfMaterialData->UniformBlockCount; ++i)
	{
		grlib::Buffer2* UniformBlock = Work->MaterialUniformBlockArray->Get(i);

		const ml::bin::DrMdoMpfUniformBlock* BinUniformBlock = &Work->BinMpfUniformBlocks[i];

		grlib::BufferWriter Writer(UniformBlock->GetBuffer());

		Writer.Float(BinUniformBlock->Metalness);
		Writer.Float(BinUniformBlock->Glossiness);
		Writer.Float(0.0f);
		Writer.UInt32(BinUniformBlock->MaterialFlags);
		Writer.Float(BinUniformBlock->Scattering);
		Writer.Float(BinUniformBlock->Flatness);
		Writer.Float(0.0f);
		Writer.Float(0.0f);

		float FadeStart = BinUniformBlock->FadeStart;
		float FadeEnd = BinUniformBlock->FadeEnd;
		float FadeStrength = BinUniformBlock->FadeStrength;
		bool bDefaultFade = FadeStart == 0.0f and FadeEnd == 0.0f and FadeStrength == 0.0f;

		if (bDefaultFade)
		{
			FadeStart = 7000.0f;
			FadeEnd = 8000.0f;
			FadeStrength = 1.0f;
		}

		Writer.Vec4(FadeStart, 1.0f / ((FadeEnd - FadeStart) + MM_SMALL_FLOAT), FadeStrength, 0.0f);

		UniformBlock->Flush();
	}
}

void ml::DrMdoCtlRender::UpdateVertexWeights(ml::DrMdoWeightsPass InPass, uint32 InLodDispBitmap, bool bInOldData)
{
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	grlib::Buffer1* OutputBuffer = ShaderDataManager.GetStreamOutBuffer(bInOldData ? 1 : 0);

	grlib::State::SetRasterizerDiscard(true);

	ml::bin::DrMdoWeightPass Passes[2];
	uint32 PassCount = 0;

	if (const ml::bin::DrMdoWeightData* BinWeightData = Work->GeometryData->GetBinWeightData())
	{
		ml::DrShdDataStreamOutShader& StreamOutShader = ShaderDataManager.GetStreamOutShader(ml::DrShdDataStreamOutType_WeightsNum);
		grlib::VertexBuffer* WeightVertexBuffer = Work->GeometryData->GetVertexBuffer(BinWeightData->VertexBufferIndex);

		switch (InPass)
		{
			case ml::DrMdoWeightsPass_Opacity:
			{
				if (MatFlags.Test(ml::DrMdoCtlMatFlag_Opacity))
				{
					Passes[PassCount++] = ml::bin::DrMdoWeightPass_Opacity;

					if (MatFlags.TestAny(ml::DrMdoCtlMatFlag_OpacityAlpha, ml::DrMdoCtlMatFlag_Thickness))
					{
						Passes[PassCount++] = ml::bin::DrMdoWeightPass_OpacityAlphaThickness;
					}
				}
				else
				{
					Passes[PassCount++] = ml::bin::DrMdoWeightPass_OpacityAlphaThickness;
				}

				break;
			}
			case ml::DrMdoWeightsPass_Alpha:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_Alpha;

				break;
			}
			case ml::DrMdoWeightsPass_Refraction:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_Refraction;

				break;
			}
			case ml::DrMdoWeightsPass_GBufferLast:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_GBufferLast;

				break;
			}
			case ml::DrMdoWeightsPass_LightPrepass:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_OpacityAlphaThickness;

				break;
			}
			case ml::DrMdoWeightsPass_Thickness:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_OpacityAlphaThickness;

				break;
			}
			case ml::DrMdoWeightsPass_DepthPrepass:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_Opacity;

				break;
			}
		}

		uint32 WeightCount = NO_INDEX;

		for (uint32 i = 0; i < PassCount; ++i)
		{
			for (uint32 j = 0; j < MODEL_LOD_MAX; ++j)
			{
				if (mm::Bit::Test(InLodDispBitmap, j))
				{
					if (const ml::bin::DrMdoWeightGroup* BinWeightGroup = Work->GeometryData->GetBinWeightGroup(Passes[i], j))
					{
						if (BinWeightGroup->WeightCount != WeightCount)
						{
							StreamOutShader.SetWeightCount(BinWeightGroup->WeightCount);
							StreamOutShader.BindShader(0);

							if (WeightCount == NO_INDEX)
							{
								if (bInOldData)
								{
									Work->NodesUniformBlock->BindOldUniformBlock(StreamOutShader.GetNodesUniformBlockLocation());
									Work->ModelUniformBlock->BindOldUniformBlock(StreamOutShader.GetModelUniformBlockLocation());
								}
								else
								{
									Work->NodesUniformBlock->BindUniformBlock(StreamOutShader.GetNodesUniformBlockLocation());
									Work->ModelUniformBlock->BindUniformBlock(StreamOutShader.GetModelUniformBlockLocation());
								}
							}

							WeightCount = BinWeightGroup->WeightCount;
						}

						uint32 OutputOffset = BinWeightGroup->OutputIndex * sizeof(DirectX::XMFLOAT3X4);

						WeightVertexBuffer->BindVertexBuffer(0, BinWeightGroup->InputIndex);
						OutputBuffer->BindStorageBuffer(0, OutputOffset, OutputBuffer->GetSize() - OutputOffset);
						ShaderDataManager.DrawPoints(BinWeightGroup->PointCount);
					}
				}
			}
		}
	}
	else
	{
		const ml::bin::DrMdoGeometryData* BinGeometryData = Work->GeometryData->GetBinGeometryData();
		ml::DrShdDataStreamOutShader& StreamOutShader = ShaderDataManager.GetStreamOutShader(ml::DrShdDataStreamOutType_Weights4);

		switch (InPass)
		{
			case ml::DrMdoWeightsPass_Opacity:
			{
				if (MatFlags.Test(ml::DrMdoCtlMatFlag_Opacity))
				{
					Passes[PassCount++] = ml::bin::DrMdoWeightPass_Opacity;

					if (MatFlags.Test(ml::DrMdoCtlMatFlag_OpacityAlpha))
					{
						Passes[PassCount++] = ml::bin::DrMdoWeightPass_OpacityAlphaThickness;
					}
				}
				else
				{
					Passes[PassCount++] = ml::bin::DrMdoWeightPass_OpacityAlphaThickness;
				}

				break;
			}
			case ml::DrMdoWeightsPass_Alpha:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_Alpha;

				break;
			}
			case ml::DrMdoWeightsPass_Refraction:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_Refraction;

				break;
			}
			case ml::DrMdoWeightsPass_GBufferLast:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_GBufferLast;

				break;
			}
			case ml::DrMdoWeightsPass_LightPrepass:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_OpacityAlphaThickness;

				break;
			}
			case ml::DrMdoWeightsPass_Thickness:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_Opacity;

				break;
			}
			case ml::DrMdoWeightsPass_DepthPrepass:
			{
				Passes[PassCount++] = ml::bin::DrMdoWeightPass_Opacity;

				break;
			}
		}

		StreamOutShader.BindShader(0);

		if (bInOldData)
		{
			Work->NodesUniformBlock->BindOldUniformBlock(StreamOutShader.GetNodesUniformBlockLocation());
			Work->ModelUniformBlock->BindOldUniformBlock(StreamOutShader.GetModelUniformBlockLocation());
		}
		else
		{
			Work->NodesUniformBlock->BindUniformBlock(StreamOutShader.GetNodesUniformBlockLocation());
			Work->ModelUniformBlock->BindUniformBlock(StreamOutShader.GetModelUniformBlockLocation());
		}

		uint32 OutputOffset = 0;

		for (uint32 i = 0; i < PassCount; ++i)
		{
			uint16 VertexBufferIndex = BinGeometryData->WeightVertexBufferIndices[Passes[i]];
			grlib::VertexBuffer* VertexBuffer = Work->GeometryData->GetVertexBuffer(VertexBufferIndex);
			uint32 PointCount = VertexBuffer->GetCount();

			VertexBuffer->BindVertexBuffer(0, 0);
			OutputBuffer->BindStorageBuffer(2, OutputOffset, OutputBuffer->GetSize() - OutputOffset);

			ShaderDataManager.DrawPoints(PointCount);

			OutputOffset += PointCount * sizeof(DirectX::XMFLOAT3X4);
		}
	}

	grlib::State::SetRasterizerDiscard(false);
}

void ml::DrMdoCtlRender::WaitBeginVertexWeights()
{
	grlib::State::BarrierOrderPrimitives();
}

void ml::DrMdoCtlRender::WaitEndVertexWeights()
{
	grlib::State::BarrierOrderPrimitives();
}

void ml::DrMdoCtlRender::RenderMesh(const ml::bin::DrMdoMesh* InBinMesh, uint32 InVolumeFadeMeshIndex, bool bInLodBlend)
{
	SetupMeshRender(InBinMesh, InVolumeFadeMeshIndex);

	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];

	BindMeshBillboard(InBinMesh);
	BindMeshOcclusion(InBinMesh);
	BindMeshToonOutline(InBinMesh);
	BindMeshMorph(InBinMesh);

	if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_FlagWave)
	{
		grlib::Buffer3* UniformBlock = Work->FlagWaveData->UniformBlockArray->Get(Work->FlagWaveData->BinMaterialIndices[InBinMesh->MaterialIndex]);

		UniformBlock->BindUniformBlock(ActiveShaderParamTable->GetFlagWaveUniformBlockLocation());
		UniformBlock->BindOldUniformBlock(ActiveShaderParamTable->GetFlagWaveOldUniformBlockLocation());
	}

	if (bInLodBlend)
	{
		SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTestInvLodBlend);
	}

	if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Fur)
	{
		if (not UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha))
		{
			uint32 PassCount = Work->FurShaderData->Materials[Work->FurShaderData->BinMaterialIndices[InBinMesh->MaterialIndex]].PassCount;

			if (PassCount > 0)
			{
				DrawMeshInstanced(InBinMesh, PassCount, false);
			}
		}
	}
	else
	{
		DrawMesh(InBinMesh, false);
	}

	if (bInLodBlend)
	{
		SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTest);
	}
}

void ml::DrMdoCtlRender::RenderMeshInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InInstanceCount, uint32 InNonDepthPrepassInstanceCount, uint32 InAlphaInstanceCount, uint32 InLodBlendInstanceCount, ml::DrMdoRenderInstanceDepthStencilMode InDepthStencilMode, uint32 InInstanceMoveEtcBufferIndex)
{
	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];
	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	uint32 DepthPrepassInstanceCount = InInstanceCount - InNonDepthPrepassInstanceCount;
	uint32 NonLodBlendInstanceCount = DepthPrepassInstanceCount - InLodBlendInstanceCount;

	if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
	{
		if (DepthPrepassInstanceCount)
		{
			SetupMeshRender(InBinMesh, 0);
			BindMeshInstanceBillboard(InBinMesh);
			BindMeshInstanceOcclusion(InBinMesh);
			BindMeshNodeAnim(InBinMesh);

			if (NonLodBlendInstanceCount)
			{
				if (InDepthStencilMode == ml::DrMdoRenderInstanceDepthStencilMode_EqualLodBlend)
				{
					SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTestLodBlend);
				}
				else if (InDepthStencilMode == ml::DrMdoRenderInstanceDepthStencilMode_Equal)
				{
					SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTest);
				}

				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, InNonDepthPrepassInstanceCount, NonLodBlendInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * InNonDepthPrepassInstanceCount, InInstanceStride);
				DrawMeshInstanced(InBinMesh, NonLodBlendInstanceCount, false);
			}

			if (InLodBlendInstanceCount)
			{
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTestInvLodBlend);
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, InInstanceCount - InLodBlendInstanceCount, InLodBlendInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * (InInstanceCount - InLodBlendInstanceCount), InInstanceStride);
				DrawMeshInstanced(InBinMesh, InLodBlendInstanceCount, false);
			}

			if (InNonDepthPrepassInstanceCount)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_MaskedDepthWrite);
				ActiveMaterialIndex = NO_INDEX;
				ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_Masked;

				SetupMeshRender(InBinMesh, 0);
				BindMeshInstanceBillboard(InBinMesh);
				BindMeshInstanceOcclusion(InBinMesh);
				BindMeshNodeAnim(InBinMesh);
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, InNonDepthPrepassInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
				DrawMeshInstanced(InBinMesh, InNonDepthPrepassInstanceCount, false);

				ActiveMaterialIndex = NO_INDEX;
				ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_Opacity;
				RenderFlags.Clear(ml::DrMdoRenderFlag_MaskedDepthWrite);
			}
		}
		else
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_MaskedDepthWrite);
			ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_Masked;

			SetupMeshRender(InBinMesh, 0);
			BindMeshInstanceBillboard(InBinMesh);
			BindMeshInstanceOcclusion(InBinMesh);
			BindMeshNodeAnim(InBinMesh);
			BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, InInstanceCount);

			InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
			DrawMeshInstanced(InBinMesh, InInstanceCount, false);

			ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_Opacity;
			RenderFlags.Clear(ml::DrMdoRenderFlag_MaskedDepthWrite);
		}
	}
	else
	{
		SetupMeshRender(InBinMesh, 0);
		BindMeshInstanceBillboard(InBinMesh);
		BindMeshInstanceOcclusion(InBinMesh);
		BindMeshNodeAnim(InBinMesh);

		if (DepthPrepassInstanceCount and (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_Depth))
		{
			if (InNonDepthPrepassInstanceCount)
			{
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, InNonDepthPrepassInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
				DrawMeshInstanced(InBinMesh, InNonDepthPrepassInstanceCount, false);
			}

			if (NonLodBlendInstanceCount)
			{
				if (InDepthStencilMode == ml::DrMdoRenderInstanceDepthStencilMode_EqualLodBlend)
				{
					SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTestLodBlend);
				}
				else if (InDepthStencilMode == ml::DrMdoRenderInstanceDepthStencilMode_Equal)
				{
					SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTest);
				}

				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, InNonDepthPrepassInstanceCount, NonLodBlendInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * InNonDepthPrepassInstanceCount, InInstanceStride);
				DrawMeshInstanced(InBinMesh, NonLodBlendInstanceCount, false);
			}

			if (InLodBlendInstanceCount)
			{
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTestInvLodBlend);
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, InInstanceCount - InLodBlendInstanceCount, InLodBlendInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * (InInstanceCount - InLodBlendInstanceCount), InInstanceStride);
				DrawMeshInstanced(InBinMesh, InLodBlendInstanceCount, false);
			}

			SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityWrite);
		}
		else if (InAlphaInstanceCount
			and (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_Billboard)
			and (InBinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity))
		{
			bool bRestoreDepthStencil = false;
			uint32 OpacityInstanceCount = InInstanceCount - InAlphaInstanceCount;

			if (OpacityInstanceCount)
			{
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, OpacityInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
				DrawMeshInstanced(InBinMesh, OpacityInstanceCount, false);
			}

			uint32 NonLodBlendAlphaInstanceCount = InAlphaInstanceCount - InLodBlendInstanceCount;

			if (NonLodBlendAlphaInstanceCount)
			{
				if (InDepthStencilMode == ml::DrMdoRenderInstanceDepthStencilMode_EqualLodBlend)
				{
					bRestoreDepthStencil = true;
					SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTestLodBlend);
				}
				else if (InDepthStencilMode == ml::DrMdoRenderInstanceDepthStencilMode_Equal)
				{
					bRestoreDepthStencil = true;
					SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTest);
				}

				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, OpacityInstanceCount, NonLodBlendAlphaInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * OpacityInstanceCount, InInstanceStride);
				DrawMeshInstanced(InBinMesh, NonLodBlendAlphaInstanceCount, false);
			}

			if (InLodBlendInstanceCount)
			{
				bRestoreDepthStencil = true;
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityTestInvLodBlend);
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, OpacityInstanceCount + NonLodBlendAlphaInstanceCount, InLodBlendInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * (OpacityInstanceCount + NonLodBlendAlphaInstanceCount), InInstanceStride);
				DrawMeshInstanced(InBinMesh, InLodBlendInstanceCount, false);
			}

			if (bRestoreDepthStencil)
			{
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_Material);
			}
		}
		else if (InAlphaInstanceCount and (InBinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_GBufferLast))
		{
			bool bRestoreDepthStencil = false;
			uint32 OpaqueInstanceCount = InInstanceCount - InAlphaInstanceCount;

			if (OpaqueInstanceCount)
			{
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, OpaqueInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
				DrawMeshInstanced(InBinMesh, OpaqueInstanceCount, false);
			}

			uint32 NonLodBlendAlphaInstanceCount = InAlphaInstanceCount - InLodBlendInstanceCount;

			if (NonLodBlendAlphaInstanceCount)
			{
				bRestoreDepthStencil = true;
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_GBufferLastTestLodBlend);
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, OpaqueInstanceCount, NonLodBlendAlphaInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * OpaqueInstanceCount, InInstanceStride);
				DrawMeshInstanced(InBinMesh, NonLodBlendAlphaInstanceCount, false);
			}

			if (InLodBlendInstanceCount)
			{
				bRestoreDepthStencil = true;
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_GBufferLastTestInvLodBlend);
				BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, OpaqueInstanceCount + NonLodBlendAlphaInstanceCount, InLodBlendInstanceCount);

				InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * (OpaqueInstanceCount + NonLodBlendAlphaInstanceCount), InInstanceStride);
				DrawMeshInstanced(InBinMesh, InLodBlendInstanceCount, false);
			}

			if (bRestoreDepthStencil)
			{
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_Material);
			}
		}
		else
		{
			BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, InInstanceCount);

			InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
			DrawMeshInstanced(InBinMesh, InInstanceCount, false);
		}
	}
}

void ml::DrMdoCtlRender::RenderMeshInstancedGBufferBlend(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InInstanceCount, uint32 InInstanceMoveEtcBufferIndex)
{
	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];
	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_MaskedDepthWrite);
		ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_Masked;

		SetupMeshRender(InBinMesh, 0);
		BindMeshInstanceBillboard(InBinMesh);
		BindMeshInstanceOcclusion(InBinMesh);
		BindMeshNodeAnim(InBinMesh);
		BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, InInstanceCount);

		grlib::State::BarrierOrderFragmentsByRegion();

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
		DrawMeshInstanced(InBinMesh, InInstanceCount, false);

		ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_Opacity;
		RenderFlags.Clear(ml::DrMdoRenderFlag_MaskedDepthWrite);
	}
	else
	{
		SetupMeshRender(InBinMesh, 0);
		BindMeshInstanceBillboard(InBinMesh);
		BindMeshInstanceOcclusion(InBinMesh);
		BindMeshNodeAnim(InBinMesh);
		BindMeshInstanceMove(InBinMesh, InInstanceMoveEtcBufferIndex, 0, InInstanceCount);

		grlib::State::BarrierOrderFragmentsByRegion();

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
		DrawMeshInstanced(InBinMesh, InInstanceCount, false);
	}
}

void ml::DrMdoCtlRender::RenderMeshDepth(const ml::bin::DrMdoMesh* InBinMesh, bool bInMotion, ml::DrMdoAlphaTableData* InAlphaTableData, uint32 InAlphaTableIndex, ml::DrMdoRenderDepthPassType InPassType)
{
	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];

	if (BinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_NoDepth)
	{
		return;
	}

	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	if (InPassType == ml::DrMdoRenderDepthPassType_Depth)
	{
		if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha))
		{
			APCache.SetCull(ml::DrAPCull_None);
		}
		else
		{
			APCache.SetCull(ml::DrAPCull(BinMaterial->CullMode));
		}
	}
	else if (InPassType == ml::DrMdoRenderDepthPassType_ThicknessFirst)
	{
		APCache.SetCull(ml::DrAPCull_Front);
	}
	else if (InPassType == ml::DrMdoRenderDepthPassType_ThicknessSecond)
	{
		APCache.SetCull(ml::DrAPCull_Back);
	}

	bool bDepthStencilOverride = false;

	if (InPassType == ml::DrMdoRenderDepthPassType_Depth)
	{
		if (BinMaterial->StencilValue & ml::DrStencilFlag_FaceDetail
			or mm::OneOf(BinMaterial->StencilMode, ml::bin::DrMdoStencilMode_TestFaceDetail, ml::bin::DrMdoStencilMode_WriteFaceDetail))
		{
			bDepthStencilOverride = true;
			SetupMaterialPrepassDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_Material);
		}
	}

	ml::DrShdDataDepthPassType DepthType;
	bool bSeparateMask = BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture;

	if (not InAlphaTableData or InAlphaTableData->GetAlpha(InAlphaTableIndex) >= 1.0f)
	{
		if (bInMotion)
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Dither)
				{
					DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_MTRF : ml::DrShdDataDepthPassType_MTAF;
				}
				else
				{
					DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_MTR : ml::DrShdDataDepthPassType_MTA;
				}
			}
			else
			{
				DepthType = ml::DrShdDataDepthPassType_M;
			}
		}
		else
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_FlagWave)
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
				{
					if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Dither)
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_FW_TRF : ml::DrShdDataDepthPassType_FW_TAF;
					}
					else
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_FW_TR : ml::DrShdDataDepthPassType_FW_TA;
					}
				}
				else
				{
					DepthType = ml::DrShdDataDepthPassType_FW;
				}
			}
			else
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
				{
					if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Dither)
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_DTRF : ml::DrShdDataDepthPassType_DTAF;
					}
					else
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_DTR : ml::DrShdDataDepthPassType_DTA;
					}
				}
				else
				{
					DepthType = ml::DrShdDataDepthPassType_D;
				}
			}
		}
	}
	else
	{
		if (InAlphaTableData->IsFadingOut(InAlphaTableIndex))
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_DepthInvDither);

			bDepthStencilOverride = true;

			SetupMaterialPrepassDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityWriteLodBlendMask);
		}
		else
		{
			RenderFlags.Clear(ml::DrMdoRenderFlag_DepthInvDither);
		}

		if (bInMotion)
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Dither)
				{
					DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_MTRPF : ml::DrShdDataDepthPassType_MTAPF;
				}
				else
				{
					DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_MTRP : ml::DrShdDataDepthPassType_MTAP;
				}
			}
			else
			{
				DepthType = ml::DrShdDataDepthPassType_MP;
			}
		}
		else
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_FlagWave)
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
				{
					if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Dither)
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_FW_TRPF : ml::DrShdDataDepthPassType_FW_TAPF;
					}
					else
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_FW_TRP : ml::DrShdDataDepthPassType_FW_TAP;
					}
				}
				else
				{
					DepthType = ml::DrShdDataDepthPassType_FW_P;
				}
			}
			else
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
				{
					if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Dither)
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_DTRPF : ml::DrShdDataDepthPassType_DTAPF;
					}
					else
					{
						DepthType = bSeparateMask ? ml::DrShdDataDepthPassType_DTRP : ml::DrShdDataDepthPassType_DTAP;
					}
				}
				else
				{
					DepthType = ml::DrShdDataDepthPassType_DP;
				}
			}
		}

		InAlphaTableData->GetInstanceBuffer()->BindVertexBuffer(1, InAlphaTableIndex * sizeof(float), sizeof(float));
	}

	SetupDepthRender(BinMaterial, InBinMesh->MaterialIndex, 0, InPassType, DepthType);

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	BindMeshMorph(InBinMesh);
	DrawMesh(InBinMesh, true);

	if (bDepthStencilOverride)
	{
		switch (InPassType)
		{
			case ml::DrMdoRenderDepthPassType_Depth:
				APCache.BeginDepthRender();
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessFirst:
				APCache.BeginThicknessFirstRender();
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessSecond:
				APCache.BeginThicknessSecondRender();
				break;
		}
	}
}

void ml::DrMdoCtlRender::RenderMeshDepthInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InOpacityInstanceCount, uint32 InAlphaInstanceCount, uint32 InLodBlendInstanceCount, bool bInLodBlend, ml::DrMdoRenderDepthPassType InPassType)
{
	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];
	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	if (InPassType == ml::DrMdoRenderDepthPassType_Depth)
	{
		APCache.SetCull(ml::DrAPCull(BinMaterial->CullMode));
	}

	uint32 NonLodBlendAlphaInstanceCount = InAlphaInstanceCount - InLodBlendInstanceCount;
	ml::DrShdDataDepthPassType OpacityDepthType;
	ml::DrShdDataDepthPassType AlphaDepthType;

	if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
	{
		if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture)
		{
			OpacityDepthType = ml::DrShdDataDepthPassType_ITR;
			AlphaDepthType = ml::DrShdDataDepthPassType_ITRP;
		}
		else
		{
			OpacityDepthType = ml::DrShdDataDepthPassType_ITA;
			AlphaDepthType = ml::DrShdDataDepthPassType_ITAP;
		}
	}
	else
	{
		OpacityDepthType = ml::DrShdDataDepthPassType_I;
		AlphaDepthType = ml::DrShdDataDepthPassType_IP;
	}

	if (bInLodBlend)
	{
		switch (InPassType)
		{
			case ml::DrMdoRenderDepthPassType_Depth:
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityWrite);
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessFirst:
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_ThicknessFirst);
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessSecond:
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_ThicknessSecond);
				break;
		}
	}

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	if (InOpacityInstanceCount)
	{
		SetupDepthRender(BinMaterial, InBinMesh->MaterialIndex, 0, InPassType, OpacityDepthType);

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
		DrawMeshInstanced(InBinMesh, InOpacityInstanceCount, true);
	}

	if (NonLodBlendAlphaInstanceCount)
	{
		SetupDepthRender(BinMaterial, InBinMesh->MaterialIndex, 0, InPassType, AlphaDepthType);

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * InOpacityInstanceCount, InInstanceStride);
		DrawMeshInstanced(InBinMesh, NonLodBlendAlphaInstanceCount, true);
	}

	if (InLodBlendInstanceCount)
	{
		switch (InPassType)
		{
			case ml::DrMdoRenderDepthPassType_Depth:
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityWriteLodBlendMask);
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessFirst:
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_ThicknessFirstLodBlendMask);
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessSecond:
				SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_ThicknessSecondLodBlendMask);
				break;
		}

		RenderFlags.Set(ml::DrMdoRenderFlag_DepthInvDither);
		SetupDepthRender(BinMaterial, InBinMesh->MaterialIndex, 0, InPassType, AlphaDepthType);
		RenderFlags.Clear(ml::DrMdoRenderFlag_DepthInvDither);

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * (InOpacityInstanceCount + NonLodBlendAlphaInstanceCount), InInstanceStride);
		DrawMeshInstanced(InBinMesh, InLodBlendInstanceCount, true);
	}

	if (bInLodBlend or InLodBlendInstanceCount)
	{
		switch (InPassType)
		{
			case ml::DrMdoRenderDepthPassType_Depth:
				APCache.BeginDepthRender();
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessFirst:
				APCache.BeginThicknessFirstRender();
				break;
			case ml::DrMdoRenderDepthPassType_ThicknessSecond:
				APCache.BeginThicknessSecondRender();
				break;
		}
	}
}

void ml::DrMdoCtlRender::RenderMeshBillboardDepthInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InOpacityInstanceCount, uint32 InAlphaInstanceCount, uint32 InLodBlendInstanceCount, ml::DrMdoRenderDepthPassType InPassType)
{
	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];
	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	if (InPassType == ml::DrMdoRenderDepthPassType_Depth)
	{
		APCache.SetCull(ml::DrAPCull(BinMaterial->CullMode));
	}

	uint32 NonLodBlendAlphaInstanceCount = InAlphaInstanceCount - InLodBlendInstanceCount;
	ml::DrShdDataDepthPassType DepthType;

	if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_BillboardUpright)
	{
		if (Work->Textures and BinMaterial->TextureCount)
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture)
			{
				DepthType = ml::DrShdDataDepthPassType_IYBTRP;
			}
			else
			{
				DepthType = ml::DrShdDataDepthPassType_IYBTAP;
			}
		}
		else
		{
			DepthType = ml::DrShdDataDepthPassType_IYBP;
		}
	}
	else if (InBinMesh->Flags & ml::bin::DrMdoMeshFlag_BillboardAlphaTest)
	{
		if (Work->Textures and BinMaterial->TextureCount)
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture)
			{
				DepthType = ml::DrShdDataDepthPassType_IBTRP;
			}
			else
			{
				DepthType = ml::DrShdDataDepthPassType_IBTAP;
			}
		}
		else
		{
			DepthType = ml::DrShdDataDepthPassType_IBP;
		}
	}
	else
	{
		DepthType = ml::DrShdDataDepthPassType_IBP;
	}

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	if (NonLodBlendAlphaInstanceCount)
	{
		SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityWrite);

		SetupDepthRender(BinMaterial, InBinMesh->MaterialIndex, InBinMesh->BillboardIndex, InPassType, DepthType);

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * InOpacityInstanceCount, InInstanceStride);
		DrawMeshInstanced(InBinMesh, NonLodBlendAlphaInstanceCount, true);
	}

	if (InLodBlendInstanceCount)
	{
		SetupMaterialDepthStencil(BinMaterial, ml::DrMdoMaterialDepthStencilMode_OpacityWriteLodBlendMask);

		RenderFlags.Set(ml::DrMdoRenderFlag_DepthInvDither);
		SetupDepthRender(BinMaterial, InBinMesh->MaterialIndex, InBinMesh->BillboardIndex, InPassType, DepthType);
		RenderFlags.Clear(ml::DrMdoRenderFlag_DepthInvDither);

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset + InInstanceStride * (InOpacityInstanceCount + NonLodBlendAlphaInstanceCount), InInstanceStride);
		DrawMeshInstanced(InBinMesh, InLodBlendInstanceCount, true);
	}

	switch (InPassType)
	{
		case ml::DrMdoRenderDepthPassType_Depth:
			APCache.BeginDepthRender();
			break;
		case ml::DrMdoRenderDepthPassType_ThicknessFirst:
			APCache.BeginThicknessFirstRender();
			break;
		case ml::DrMdoRenderDepthPassType_ThicknessSecond:
			APCache.BeginThicknessSecondRender();
			break;
	}
}

void ml::DrMdoCtlRender::RenderMeshShadow(const ml::bin::DrMdoMesh* InBinMesh, bool bInMotion)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[InBinMesh->MaterialIndex];
	ml::DrMdoRenderShadowType ShadowType;

	if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
	{
		if (bInMotion)
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture)
			{
				ShadowType = ml::DrMdoRenderShadowType_MTR;
			}
			else
			{
				ShadowType = ml::DrMdoRenderShadowType_MTA;
			}
		}
		else
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture)
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_FlagWave)
				{
					ShadowType = ml::DrMdoRenderShadowType_FW_TR;
				}
				else
				{
					ShadowType = ml::DrMdoRenderShadowType_DTR;
				}
			}
			else
			{
				if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_FlagWave)
				{
					ShadowType = ml::DrMdoRenderShadowType_FW_TA;
				}
				else
				{
					ShadowType = ml::DrMdoRenderShadowType_DTA;
				}
			}
		}
	}
	else
	{
		if (bInMotion)
		{
			ShadowType = ml::DrMdoRenderShadowType_M;
		}
		else
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_FlagWave)
			{
				ShadowType = ml::DrMdoRenderShadowType_FW;
			}
			else
			{
				ShadowType = ml::DrMdoRenderShadowType_D;
			}
		}
	}

	SetupShadowRender(BinMaterial, InBinMesh->MaterialIndex, ShadowType);

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	if (ActiveMaterialIndex != InBinMesh->MaterialIndex)
	{
		APCache.SetCull(ml::DrAPCull(BinMaterial->CullMode));
		ActiveMaterialIndex = InBinMesh->MaterialIndex;
	}

	BindMeshMorph(InBinMesh);
	DrawMesh(InBinMesh, true);
}

void ml::DrMdoCtlRender::RenderMpfStreamOut(ml::DrShdDataMpfType InMpfType, uint32 InVertexCount, uint32 InInstanceCount)
{
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	grlib::Buffer1* StreamOutBuffer = ShaderDataManager.GetStreamOutBuffer(0);

	grlib::State::BarrierOrderPrimitives();
	grlib::State::SetRasterizerDiscard(true);

#ifdef SWITCH2_EDITION
	grlib::UniformUtility UniformUtility(ShaderDataManager.GetMpfShader(InMpfType).GetActiveProgram(), "U_MpfVtx");

	if (grlib::BufferWriter Writer = UniformUtility.BeginUniformBlock())
	{
		Writer.UInt32(InVertexCount);

		UniformUtility.EndUniformBlock();
	}

	StreamOutBuffer->BindStorageBuffer(0);

	ShaderDataManager.DrawPoints(InVertexCount, InInstanceCount);
#else
	StreamOutBuffer->BindStreamOut(0);

	grlib::State::BeginStreamOut(grlib::PrimitiveType_PointList);

	ShaderDataManager.DrawPoints(InVertexCount, InInstanceCount);

	grlib::State::EndStreamOut();
#endif

	grlib::State::SetRasterizerDiscard(false);
	grlib::State::BarrierOrderPrimitives();
}

void ml::DrMdoCtlRender::RenderMeshMpf(const ml::bin::DrMdoMesh* InBinMesh, const ml::DrMdoMpfObjectRenderData& InObjectRenderData, grlib::InstanceBuffer2* InInstanceBuffer)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	const ml::bin::DrMdoMpfMaterial* BinMaterial = &Work->BinMpfMaterials[InBinMesh->MaterialIndex];
	ml::DrMdoMpfSamplerData& SamplerData = Work->MpfSamplers[InBinMesh->MaterialIndex];

	uint32 InstanceStride;

	if (BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_Billboard)
	{
		InstanceStride = GetMpfBillboardInstanceSize();
	}
	else
	{
		InstanceStride = GetMpfInstanceSize();
	}

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	if ((BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_UniformBlock) and not (BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_Billboard))
	{
		const ml::bin::DrMdoMpfUniformBlock* BinUniformBlock = &Work->BinMpfUniformBlocks[BinMaterial->UniformBlockIndex];

		if (BinUniformBlock->Flags & ml::bin::DrMdoMpfUniformBlockFlag_CullMode)
		{
			APCache.SetCull(ml::DrAPCull(BinUniformBlock->CullMode));
		}
		else
		{
			APCache.SetCull(ml::DrAPCull_None);
		}
	}
	else
	{
		APCache.SetCull(ml::DrAPCull_None);
	}

	if (BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_NoWind)
	{
		SetupMpfRender(BinMaterial, SamplerData, false, ml::DrShdDataMpfType(BinMaterial->DrawType));

		for (uint32 i = 0; i < InObjectRenderData.ClusterCount; ++i)
		{
			if (InObjectRenderData.ClusterInstanceCount[i])
			{
				InInstanceBuffer->BindVertexBuffer(1, InObjectRenderData.ClusterInstanceOffsets[i], InstanceStride);
				Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterInstanceCount[i]);
			}

			if (InObjectRenderData.ClusterAlphaInstanceCount[i])
			{
				InInstanceBuffer->BindVertexBuffer(1, InObjectRenderData.ClusterAlphaInstanceOffsets[i], InstanceStride);
				Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterAlphaInstanceCount[i]);
			}
		}
	}
	else
	{
		SetupMpfRender(BinMaterial, SamplerData, false, ml::DrShdDataMpfType(BinMaterial->StreamOutType));

		if (InObjectRenderData.ClusterListSize)
		{
			InInstanceBuffer->BindVertexBuffer(1, InObjectRenderData.ClusterListOffset, InObjectRenderData.ClusterListStride);
		}

		uint32 VertexCount = Work->GeometryData->GetVertexBuffer(InBinMesh->VertexBufferIndex)->GetCount();
		grlib::Buffer1* StreamOutBuffer = ShaderDataManager.GetStreamOutBuffer(0);
		uint32 StreamOutStride;

		if (BinMaterial->StreamOutType == ml::DrShdDataMpfType_MpfStmNomMapWindVNom)
		{
			StreamOutStride = GetMpfStreamOutWithVertexNormalsSize();
		}
		else
		{
			StreamOutStride = GetMpfStreamOutSize();
		}

		RenderMpfStreamOut(ml::DrShdDataMpfType(BinMaterial->StreamOutType), VertexCount, InObjectRenderData.ClusterCount);

		SetupMpfRender(BinMaterial, SamplerData, false, ml::DrShdDataMpfType(BinMaterial->DrawType));

		uint32 StreamOutOffset = 0;

		for (uint32 i = 0; i < InObjectRenderData.ClusterCount; ++i)
		{
			StreamOutBuffer->BindVertexBuffer(1, StreamOutOffset, StreamOutStride);

			if (InObjectRenderData.ClusterInstanceCount[i])
			{
				InInstanceBuffer->BindVertexBuffer(2, InObjectRenderData.ClusterInstanceOffsets[i], InstanceStride);
				Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterInstanceCount[i]);
			}

			if (InObjectRenderData.ClusterAlphaInstanceCount[i])
			{
				InInstanceBuffer->BindVertexBuffer(2, InObjectRenderData.ClusterAlphaInstanceOffsets[i], InstanceStride);
				Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterAlphaInstanceCount[i]);
			}

			StreamOutOffset += VertexCount * StreamOutStride;
		}
	}
}

void ml::DrMdoCtlRender::RenderMeshDepthMpf(const ml::bin::DrMdoMesh* InBinMesh, const ml::DrMdoMpfObjectRenderData& InObjectRenderData, grlib::InstanceBuffer2* InInstanceBuffer)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	const ml::bin::DrMdoMpfMaterial* BinMaterial = &Work->BinMpfMaterials[InBinMesh->MaterialIndex];
	ml::DrMdoMpfSamplerData& SamplerData = Work->MpfSamplers[InBinMesh->MaterialIndex];

	uint32 InstanceStride;

	if (BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_Billboard)
	{
		InstanceStride = GetMpfBillboardInstanceSize();
	}
	else
	{
		InstanceStride = GetMpfInstanceSize();
	}

	Work->GeometryData->BindVertexData(InBinMesh->VertexBufferIndex);

	if ((BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_UniformBlock) and not (BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_Billboard))
	{
		const ml::bin::DrMdoMpfUniformBlock* BinUniformBlock = &Work->BinMpfUniformBlocks[BinMaterial->UniformBlockIndex];

		if (BinUniformBlock->Flags & ml::bin::DrMdoMpfUniformBlockFlag_CullMode)
		{
			APCache.SetCull(ml::DrAPCull(BinUniformBlock->CullMode));
		}
		else
		{
			APCache.SetCull(ml::DrAPCull_None);
		}
	}
	else
	{
		APCache.SetCull(ml::DrAPCull_None);
	}

	if (BinMaterial->Flags & ml::bin::DrMdoMpfMaterialFlag_NoWind)
	{
		SetupMpfRender(BinMaterial, SamplerData, false, ml::DrShdDataMpfType(BinMaterial->DepthType));

		for (uint32 i = 0; i < InObjectRenderData.ClusterCount; ++i)
		{
			if (InObjectRenderData.ClusterInstanceCount[i])
			{
				InInstanceBuffer->BindVertexBuffer(1, InObjectRenderData.ClusterInstanceOffsets[i], InstanceStride);
				Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterInstanceCount[i]);
			}
		}

		if (InObjectRenderData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Alpha))
		{
			SetupMpfRender(BinMaterial, SamplerData, true, ml::DrShdDataMpfType(BinMaterial->DepthType));

			for (uint32 i = 0; i < InObjectRenderData.ClusterCount; ++i)
			{
				if (InObjectRenderData.ClusterAlphaInstanceCount[i])
				{
					InInstanceBuffer->BindVertexBuffer(1, InObjectRenderData.ClusterAlphaInstanceOffsets[i], InstanceStride);
					Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterAlphaInstanceCount[i]);
				}
			}
		}
	}
	else
	{
		SetupMpfRender(BinMaterial, SamplerData, false, ml::DrShdDataMpfType(BinMaterial->StreamOutType));

		if (InObjectRenderData.ClusterListSize)
		{
			InInstanceBuffer->BindVertexBuffer(1, InObjectRenderData.ClusterListOffset, InObjectRenderData.ClusterListStride);
		}

		uint32 VertexCount = Work->GeometryData->GetVertexBuffer(InBinMesh->VertexBufferIndex)->GetCount();
		grlib::Buffer1* StreamOutBuffer = ShaderDataManager.GetStreamOutBuffer(0);
		uint32 StreamOutStride;

		if (BinMaterial->StreamOutType == ml::DrShdDataMpfType_MpfStmNomMapWindVNom)
		{
			StreamOutStride = GetMpfStreamOutWithVertexNormalsSize();
		}
		else
		{
			StreamOutStride = GetMpfStreamOutSize();
		}

		RenderMpfStreamOut(ml::DrShdDataMpfType(BinMaterial->StreamOutType), VertexCount, InObjectRenderData.ClusterCount);

		SetupMpfRender(BinMaterial, SamplerData, false, ml::DrShdDataMpfType(BinMaterial->DepthType));

		uint32 StreamOutOffset = 0;

		for (uint32 i = 0; i < InObjectRenderData.ClusterCount; ++i)
		{
			if (InObjectRenderData.ClusterInstanceCount[i])
			{
				StreamOutBuffer->BindVertexBuffer(1, StreamOutOffset, StreamOutStride);
				InInstanceBuffer->BindVertexBuffer(2, InObjectRenderData.ClusterInstanceOffsets[i], InstanceStride);
				Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterInstanceCount[i]);
			}

			StreamOutOffset += VertexCount * StreamOutStride;
		}

		if (InObjectRenderData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Alpha))
		{
			SetupMpfRender(BinMaterial, SamplerData, true, ml::DrShdDataMpfType(BinMaterial->DepthType));

			StreamOutOffset = 0;

			for (uint32 i = 0; i < InObjectRenderData.ClusterCount; ++i)
			{
				if (InObjectRenderData.ClusterAlphaInstanceCount[i])
				{
					StreamOutBuffer->BindVertexBuffer(1, StreamOutOffset, StreamOutStride);
					InInstanceBuffer->BindVertexBuffer(2, InObjectRenderData.ClusterAlphaInstanceOffsets[i], InstanceStride);
					Work->GeometryData->DrawIndexDataInstanced(InBinMesh->IndexBufferIndex, InObjectRenderData.ClusterAlphaInstanceCount[i]);
				}

				StreamOutOffset += VertexCount * StreamOutStride;
			}
		}
	}
}

void ml::DrMdoCtlRender::RenderModelShadow(const ml::bin::DrMdoModel* InBinModel)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	for (uint32 i = 0; i < InBinModel->MeshCount; ++i)
	{
		const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, InBinModel->MeshesOffset, i);

		if (not (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Shadow))
		{
			continue;
		}

		if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_NodeAnim)
		{
			continue;
		}

		const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[BinMesh->MaterialIndex];

		if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
		{
			continue;
		}

		Work->GeometryData->BindVertexData(BinMesh->VertexBufferIndex);

		if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_ShadowTwoSided))
		{
			APCache.SetCull(ml::DrAPCull_None);
		}
		else
		{
			APCache.SetCull(ml::DrAPCull(BinMaterial->CullMode));
		}

		SetupShadowRender(BinMaterial, BinMesh->MaterialIndex, ml::DrMdoRenderShadowType_I);
		DrawMesh(BinMesh, true);
	}
}

void ml::DrMdoCtlRender::RenderModelShadowAlphaTest(const ml::bin::DrMdoModel* InBinModel)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	for (uint32 i = 0; i < InBinModel->MeshCount; ++i)
	{
		const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, InBinModel->MeshesOffset, i);

		if (not (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Shadow))
		{
			continue;
		}

		if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_NodeAnim)
		{
			continue;
		}

		const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[BinMesh->MaterialIndex];

		if (not (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked))
		{
			continue;
		}

		if (not Work->Textures)
		{
			continue;
		}

		if (not BinMaterial->TextureCount)
		{
			continue;
		}

		Work->GeometryData->BindVertexData(BinMesh->VertexBufferIndex);

		if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_ShadowTwoSided))
		{
			APCache.SetCull(ml::DrAPCull_None);
		}
		else
		{
			APCache.SetCull(ml::DrAPCull(BinMaterial->CullMode));
		}

		ml::DrMdoRenderShadowType ShadowType;

		if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture)
		{
			ShadowType = ml::DrMdoRenderShadowType_ITR;
		}
		else
		{
			ShadowType = ml::DrMdoRenderShadowType_ITA;
		}

		SetupShadowRender(BinMaterial, BinMesh->MaterialIndex, ShadowType);
		DrawMesh(BinMesh, true);
	}
}

void ml::DrMdoCtlRender::RenderModelShadowNodeAnim(const ml::bin::DrMdoModel* InBinModel, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InInstanceCount)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();

	for (uint32 i = 0; i < InBinModel->MeshCount; ++i)
	{
		const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, InBinModel->MeshesOffset, i);

		if (not (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Shadow))
		{
			continue;
		}

		if (not (BinMesh->Flags & ml::bin::DrMdoMeshFlag_NodeAnim))
		{
			continue;
		}

		const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[BinMesh->MaterialIndex];

		Work->GeometryData->BindVertexData(BinMesh->VertexBufferIndex);

		APCache.SetCull(ml::DrAPCull(BinMaterial->CullMode));

		ml::DrMdoRenderShadowType ShadowType;

		if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked)
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_MaskTexture)
			{
				ShadowType = ml::DrMdoRenderShadowType_IMTR;
			}
			else
			{
				ShadowType = ml::DrMdoRenderShadowType_IMTA;
			}
		}
		else
		{
			ShadowType = ml::DrMdoRenderShadowType_IM;
		}

		SetupShadowRender(BinMaterial, BinMesh->MaterialIndex, ShadowType);

		InstanceBuffer->BindVertexBuffer(1, InInstanceOffset, InInstanceStride);
		DrawMeshInstanced(BinMesh, InInstanceCount, true);
	}
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Static(uint32 InLocation)
{
	grlib::Buffer2* UniformBlock = DrawManager->GetCalcManager().GetViewManager().GetStaticUniformBlock();

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Material(uint32 InLocation, uint32 InMaterialUniformBlockIndex)
{
	grlib::Buffer2* UniformBlock = Work->MaterialUniformBlockArray->Get(InMaterialUniformBlockIndex);

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Light(uint32 InLocation)
{
	grlib::Buffer2* UniformBlock = DrawManager->GetCalcManager().GetViewManager().GetLightUniformBlock();

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Model(uint32 InLocation)
{
	Work->ModelUniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_ModelOld(uint32 InLocation)
{
	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_OldRenderStale))
	{
		Work->ModelUniformBlock->BindUniformBlock(InLocation);
	}
	else
	{
		Work->ModelUniformBlock->BindOldUniformBlock(InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Bones(uint32 InLocation)
{
	grlib::Buffer1* Buffer = DrawManager->GetShaderManager().GetDataManager().GetStreamOutBuffer(0);

	Buffer->BindStorageBuffer(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_BonesOld(uint32 InLocation)
{
	grlib::Buffer1* Buffer = DrawManager->GetShaderManager().GetDataManager().GetStreamOutBuffer(UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_OldRenderStale) ? 0 : 1);

	Buffer->BindStorageBuffer(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Fog(uint32 InLocation)
{
	grlib::Buffer2* UniformBlock = DrawManager->GetCalcManager().GetViewManager().GetFogUniformBlock();

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Toon(uint32 InLocation)
{
	grlib::Buffer2* UniformBlock = DrawManager->GetCalcManager().GetViewManager().GetToonUniformBlock();

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_VolumeFade(uint32 InLocation, uint32 InVolumeFadeMeshIndex)
{
	grlib::Buffer2* UniformBlock = Work->VolumeFadeUniformBlockArray->Get(InVolumeFadeMeshIndex);

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_GlobalIBL(uint32 InLocation)
{
	grlib::Buffer2* UniformBlock = DrawManager->GetPixelManager().GetPostManager().GetCubeMapIBL().GetUniformBlock();

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_ClusterParam(uint32 InLocation, bool bInStorage)
{
	grlib::Buffer2* Buffer = DrawManager->GetShaderManager().GetLightManager().GetClustered().GetParamBuffer(DrawManager->GetActiveViewIndex());

	if (bInStorage)
	{
		Buffer->BindStorageBuffer(InLocation);
	}
	else
	{
		Buffer->BindUniformBlock(InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_ClusterPointList(uint32 InLocation, bool bInStorage)
{
	grlib::Buffer2* Buffer = DrawManager->GetShaderManager().GetLightManager().GetClustered().GetPointLightBuffer(DrawManager->GetActiveViewIndex());

	if (bInStorage)
	{
		Buffer->BindStorageBuffer(InLocation);
	}
	else
	{
		Buffer->BindUniformBlock(InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_ClusterSpotList(uint32 InLocation, bool bInStorage)
{
	grlib::Buffer2* Buffer = DrawManager->GetShaderManager().GetLightManager().GetClustered().GetSpotLightBuffer(DrawManager->GetActiveViewIndex());

	if (bInStorage)
	{
		Buffer->BindStorageBuffer(InLocation);
	}
	else
	{
		Buffer->BindUniformBlock(InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_ClusterIndexList(uint32 InLocation, bool bInStorage)
{
	grlib::Buffer2* Buffer = DrawManager->GetShaderManager().GetLightManager().GetClustered().GetIndexListBuffer(DrawManager->GetActiveViewIndex());

	if (bInStorage)
	{
		Buffer->BindStorageBuffer(InLocation);
	}
	else
	{
		Buffer->BindUniformBlock(InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_ClusterAddressList(uint32 InLocation, bool bInStorage)
{
	grlib::Buffer2* Buffer = DrawManager->GetShaderManager().GetLightManager().GetClustered().GetClusterListBuffer(DrawManager->GetActiveViewIndex());

	if (bInStorage)
	{
		Buffer->BindStorageBuffer(InLocation);
	}
	else
	{
		Buffer->BindUniformBlock(InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_RimBloom(uint32 InLocation)
{
	Work->RimBloomUniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueBuffer_Toon2(uint32 InLocation)
{
	grlib::Buffer2* UniformBlock = DrawManager->GetCalcManager().GetViewManager().GetToon2UniformBlock();

	UniformBlock->BindUniformBlock(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_GBufferColor(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::Texture* Texture = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_Color);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(Texture, InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_GBufferEtc(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::Texture* Texture = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_Etc);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(Texture, InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_GBufferNormal(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::Texture* Texture = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_NormalsAO);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(Texture, InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_GBufferVelocity(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::Texture* Texture = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_Velocity);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(Texture, InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_GBufferDepth(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::Texture* Texture = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_PackedDepth);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(Texture, InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_HDR(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::Texture* Texture = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_HDR);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(Texture, InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Stencil(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::DepthStencilTarget* DepthStencilTarget = DrawManager->GetPixelManager().GetDepthStencilTarget();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DepthStencilTarget->GetStencilViewTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_DownBaseColor(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);

	if (DrawManager->GetPixelManager().GetPostManager().GetRefractionAlpha() >= 0.05f)
	{
		APCache.SetTexture(DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_DownColor), InLocation);
	}
	else
	{
		APCache.SetTexture(DrawManager->GetPixelManager().GetZeroTexture(), InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueTexture_DownDepth(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetPixelManager().GetPostManager().GetDownLinearDepthTarget(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Refraction(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetPixelManager().GetPostManager().GetGlassRefractionTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_RenderView(uint32 InLocation, uint32 InIndex)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	grlib::ColorTarget* Texture = DrawManager->GetPixelManager().GetOutputTarget(InIndex);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);

	if (Texture)
	{
		APCache.SetTexture(Texture, InLocation);
	}
	else
	{
		APCache.SetTexture(DrawManager->GetPixelManager().GetZeroTexture(), InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Movie(uint32 InLocation, uint32 InIndex)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrMovieTextureParams& Params = DrawManager->GetMovieTextureParams(InIndex);

	if (Params.bLinear)
	{
		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	}
	else
	{
		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	}

	if (Params.Texture)
	{
		APCache.SetMipmap(Params.Texture->GetLevelCount() > 1);
		APCache.SetTexture(Params.Texture, InLocation);
	}
	else
	{
		APCache.SetTexture(DrawManager->GetPixelManager().GetZeroTexture(), InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueTexture_ShadowBuffer(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetPixelManager().GetDeferredManager().GetShadowBufferOutputTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Light(uint32 InLocation)
{
	grlib::State::BarrierOrderFragmentsByRegion();

	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_LightAccum), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_DiffuseIBL(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetPixelManager().GetDiffuseIBLTarget(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_SpecularIBL(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSamplingCube(ml::DrAPTextureFilter_Linear, true);

	if (DrawManager->IsIBLSkip())
	{
		APCache.SetTexture(DrawManager->GetIniManager().GetIBLEnvTexture(), InLocation);
	}
	else
	{
		APCache.SetTexture(DrawManager->GetPixelManager().GetPostManager().GetCubeMapIBL().GetCubeTexture(), InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueTexture_ToonGrad(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetPixelManager().GetPostManager().GetToonLightGradTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_ToonDarkGrad(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetPixelManager().GetPostManager().GetToonDarkGradTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_ToonRim(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetIniManager().GetToonRimTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_AmbientBRDF(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetIniManager().GetAmbientBRDFTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Orientation(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DrawManager->GetIniManager().GetOrientationTexture(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Dither(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	if (RenderFlags.Test(ml::DrMdoRenderFlag_GBufferBlend))
	{
		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(DrawManager->GetPixelManager().GetOneTexture(), InLocation);
	}
	else
	{
		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(DrawManager->GetIniManager().GetDitherTexture(1), InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueTexture_DitherCalc(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);

	if (RenderFlags.Test(ml::DrMdoRenderFlag_GBufferBlend))
	{
		APCache.SetTexture(DrawManager->GetIniManager().GetDitherTexture(2), InLocation);
	}
	else
	{
		APCache.SetTexture(DrawManager->GetIniManager().GetDitherTexture(1), InLocation);
	}
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Volume1(uint32 InLocation, uint32 InVolumeFadeMeshIndex)
{
	uint32 TextureIndex = 0;

	if (Work->VolumeFadeData)
	{
		TextureIndex = Work->VolumeFadeData->GetParams(InVolumeFadeMeshIndex).TextureIndex;
	}

	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSamplingRepeat3D(ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetIniManager().GetVolumeTexture(TextureIndex), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Volume2(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSamplingRepeat3D(ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetIniManager().GetVolumeTexture(0), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_Thickness(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DrawManager->GetPixelManager().GetThicknessTarget(), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_FlagWave1(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetIniManager().GetFlagWaveTexture(0), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueTexture_FlagWave2(uint32 InLocation)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetIniManager().GetFlagWaveTexture(1), InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueImage_Color(uint32 InLocation)
{
	grlib::Texture* Image = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_Color);

	Image->BindImage(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueImage_Etc(uint32 InLocation)
{
	grlib::Texture* Image = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_Etc);

	Image->BindImage(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueImage_Normal(uint32 InLocation)
{
	grlib::Texture* Image = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_NormalsAO);

	Image->BindImage(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueImage_Velocity(uint32 InLocation)
{
	grlib::Texture* Image = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_Velocity);

	Image->BindImage(InLocation);
}

void ml::DrMdoCtlRender::BindTechniqueImage_Depth(uint32 InLocation)
{
	grlib::Texture* Image = DrawManager->GetPixelManager().GetColorTarget(ml::DrPixelColorTargetType_PackedDepth);

	Image->BindImage(InLocation);
}
