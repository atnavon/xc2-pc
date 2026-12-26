#include "DrMdoSeamEnvChunk.h"

#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoCtlMat.h"
#include "DrMdoCtlRender.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoSeamEnvBinary.h"
#include "DrMdoSeamReadMemManager.h"

ml::DrMdoSeamEnvChunk::DrMdoSeamEnvChunk(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamEnvChunk::~DrMdoSeamEnvChunk()
{
	Finalize();
}

void ml::DrMdoSeamEnvChunk::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamEnvChunk::Initialize(const ml::bin::DrMdoSeamEnvChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock)
{
	RenderFlags.Clear();

	InMatWork->ModelUniformBlock = InModelUniformBlock;

	MatWork = InMatWork;
	MatWorkBuffer = InMatWorkBuffer;
	BinChunk = InBinChunk;

	mm::PackedBufferBuilder Builder;

	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	MaterialRenderBitmap.Initialize(Builder, MatWork->MaterialCount);

	for (uint32 i = 0; i < InMatWork->ModelCount; ++i)
	{
		const ml::bin::DrMdoModel* BinModel = &InMatWork->BinModels[i];

		for (uint32 j = 0; j < BinModel->MeshCount; ++j)
		{
			const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(InMatWork->BinModelData, BinModel->MeshesOffset, j);
			bool bAlpha = false;

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity)
			{
				if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_OpacityAlpha)
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_Opacity);

					if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
					{
						RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);
						bAlpha = true;
					}
				}
			}
			else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);
				bAlpha = true;
			}
			else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_SpAlpha)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_SpAlpha);
				bAlpha = true;
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Refraction)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_Refraction);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_LightPrepass)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_LightPrepass);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_GBufferLast)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_GBufferLast);
			}

			if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Bloom)
			{
				if (bAlpha)
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_AlphaBloom);
				}
				else
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_Bloom);
				}
			}

			if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Volume)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_Volume);
				VolumePos = InMatWork->BinVolumeLights[BinMesh->VolumePosIndex].Position;
			}

			if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_FullscreenShadow)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_FullscreenShadow);
			}

			const ml::bin::DrMdoMaterial* BinMaterial = &InMatWork->BinMaterials[BinMesh->MaterialIndex];

			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Glass)
			{
				if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_SpAlpha)
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_SpGlass);
				}
				else
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_Glass);
				}
			}
		}
	}
}

void ml::DrMdoSeamEnvChunk::Finalize()
{
	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), MatWorkBuffer);
	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);

	BinChunk = nullptr;
	MatWork = nullptr;
}

bool ml::DrMdoSeamEnvChunk::Update(bool bInUnload)
{
	if (not MatWork)
	{
		return false;
	}

	if (not bInUnload)
	{
		return false;
	}

	return true;
}

ml::DrMdoCtlMatWork* ml::DrMdoSeamEnvChunk::GetMatWork()
{
	return MatWork;
}

mm::Bitmap32& ml::DrMdoSeamEnvChunk::GetMaterialRenderBitmap()
{
	return MaterialRenderBitmap;
}

ml::DrMdoRenderFlags ml::DrMdoSeamEnvChunk::GetRenderFlags() const
{
	return RenderFlags;
}

const mm::Vec3& ml::DrMdoSeamEnvChunk::GetVolumePos() const
{
	return VolumePos;
}
