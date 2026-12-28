#include "DrPixelPostObjCubeMapIBL.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightObjGlobalIBL.h"
#include "DrManager.h"
#include "DrPixelPostManager.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdLightGlobalIBL.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"

#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjCubeMapIBL::DrPixelPostObjCubeMapIBL(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	CubeTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	CubeTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	CubeTarget_Dbl[0]->InitializeColorTargetCube(64, 64, 6, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	CubeTarget_Dbl[1]->InitializeColorTargetCube(64, 64, 6, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	CubeTarget_Dbl[0]->SetDebugName("Cube map IBL");
	CubeTarget_Dbl[1]->SetDebugName("Cube map IBL");

	UniformBlock = mm::New<grlib::Buffer2>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	UniformBlock->Initialize(272, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);

	mm::Mem::Zero(SHMatrices_Dbl);

	UpdateUniformBlock(UniformBlock->GetBuffer(), SHMatrices_Dbl[DblNow], mm::Mat44::Identity, PrevPosition);
	UpdateUniformBlock(UniformBlock->GetOldBuffer(), SHMatrices_Dbl[DblNow], mm::Mat44::Identity, PrevPosition);

	UniformBlock->Flush();
	UniformBlock->FlushOld();
}

ml::DrPixelPostObjCubeMapIBL::~DrPixelPostObjCubeMapIBL()
{
	mm::Delete(DrawManager->GetSysMem(), CubeTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), CubeTarget_Dbl[1]);
	mm::Delete(DrawManager->GetSysMem(), UniformBlock);
}

void ml::DrPixelPostObjCubeMapIBL::Render()
{
	if (DrawManager->IsIBLSkip())
	{
		return;
	}

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdLightGlobalIBL& ShaderGlobalIBL = DrawManager->GetShaderManager().GetLightManager().GetGlobalIBL();

	uint32 SlotIndex = 0;
	ml::DrLightObjGlobalIBL* LightObj = nullptr;

	if (not ShaderGlobalIBL.FindBestSlot(ViewManager.GetCameraPos(), SlotIndex, SHMatrices_Dbl[DblNow], LightObj))
	{
		return;
	}

	mm::Vec3 Position = LightObj->GetPosition();

	GRL_DRAW_SCOPE("Cube map IBL");

	uint8 DblNext = 1 - DblNow;
	float BlendAlpha;

	if (bClear)
	{
		BlendAlpha = 1.0f;

		bClear = false;
	}
	else if (ViewManager.IsSceneAutoReset())
	{
		BlendAlpha = 1.0f;
	}
	else if (mm::Vec3::IsNearlyEqual(Position, PrevPosition))
	{
		BlendAlpha = mm::Math::RateAlpha(1.0f - (BlendFrameCounter / BLEND_DURATION), DrawManager->GetSpeed());

		BlendFrameCounter = mm::Math::Max(BlendFrameCounter - DrawManager->GetSpeed(), 0.0f);
	}
	else
	{
		BlendAlpha = 0.0f;

		BlendFrameCounter = BLEND_DURATION - DrawManager->GetSpeed();
	}

	PrevPosition = Position;

	if (BlendAlpha < 1.0f)
	{
		for (uint32 i = 0; i < 3; ++i)
		{
			for (uint32 j = 0; j < 16; ++j)
			{
				SHMatrices_Dbl[DblNow][i].M[j] = mm::Math::LerpStable(SHMatrices_Dbl[DblNext][i].M[j], SHMatrices_Dbl[DblNow][i].M[j], BlendAlpha);
			}
		}
	}

	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_blendCubeMap);

	Shader.SetDeclarationByName("BLEND_PREV_FRAME", (BlendAlpha < 1.0f) ? 1 : 2);
	Shader.SetDeclarationByName("USE_CUBE_ARRAY_TEX", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility PassUniformUtil(Program, "U_PASS");

	uint32 MatrixValueOffset = PassUniformUtil.GetValueOffset("gMat");
	uint32 ParamValueOffset = PassUniformUtil.GetValueOffset("gPassParm");

	uint32 CubeArrayTexLocation = Program->GetTextureLocation("gTCur");
	uint32 PrevCubeTexLocation = Program->GetTextureLocation("gTPrev");

	APCache.BeginTextureSamplingCube(ml::DrAPTextureFilter_Point, true);
	APCache.SetTexture(PostManager->GetCubeMapMultiIBL().GetCubeTexture(), CubeArrayTexLocation);
	APCache.SetTexture(CubeTarget_Dbl[DblNext], PrevCubeTexLocation);

	ShaderDataManager.BindScreenQuadTex();

	uint32 LevelCount = CubeTarget_Dbl[DblNow]->GetLevelCount();

	for (uint32 i = 0; i < grlib::CubeFace_COUNT; ++i)
	{
		grlib::CubeFace Face = grlib::CubeFace(i);

		for (uint32 j = 0; j < LevelCount; ++j)
		{
			grlib::State::ClearTargets();

			CubeTarget_Dbl[DblNow]->BindColorTargetLayer(Face, j);

			grlib::State::SetViewport(CubeTarget_Dbl[DblNow]->GetViewport(j));

			if (grlib::BufferWriter PassWriter = PassUniformUtil.BeginUniformBlock())
			{
				PassWriter.SetCursor(ParamValueOffset);
				PassWriter.Vec4(j, SlotIndex, BlendAlpha, 0);

				PassWriter.SetCursor(MatrixValueOffset);
				PassWriter.Mat44(GetCubeFaceMatrix(Face));

				PassUniformUtil.EndUniformBlock();
			}

			ShaderDataManager.DrawScreenQuad();
		}
	}

	grlib::State::BarrierColorRead(CubeTarget_Dbl[DblNow]);

	UpdateUniformBlock(UniformBlock->GetBuffer(), SHMatrices_Dbl[DblNow], LightObj->GetInvWorldMatrix(), Position);

	UniformBlock->Flush();

	DblNow = DblNext;
}

void ml::DrPixelPostObjCubeMapIBL::UpdateUniformBlock(void* OutBuffer, const mm::Mat44* InSHMatrices, const mm::Mat44& InProxyMatrix, const mm::Vec3& InPosition) const
{
	grlib::BufferWriter Writer(OutBuffer);

	for (uint32 i = 0; i < 3; ++i)
	{
		Writer.Mat44Transpose(InSHMatrices[i]);
	}

	Writer.Mat44Transpose(InProxyMatrix);
	Writer.Vec3(InPosition);
	Writer.Float(1.0f);
}

mm::Mat44 ml::DrPixelPostObjCubeMapIBL::GetCubeFaceMatrix(grlib::CubeFace InFace) const
{
	switch (InFace)
	{
		case grlib::CubeFace_XP:
			return mm::Mat44::Yaw(mm::Math::DegToRad(90));
		case grlib::CubeFace_XN:
			return mm::Mat44::Yaw(mm::Math::DegToRad(-90));
		case grlib::CubeFace_YP:
			return mm::Mat44::Pitch(mm::Math::DegToRad(90));
		case grlib::CubeFace_YN:
			return mm::Mat44::Pitch(mm::Math::DegToRad(-90));
		case grlib::CubeFace_ZP:
			return mm::Mat44::Identity;
		case grlib::CubeFace_ZN:
			return mm::Mat44::Yaw(mm::Math::DegToRad(180));
	}

	MM_UNREACHABLE();
}

grlib::Texture* ml::DrPixelPostObjCubeMapIBL::GetCubeTexture() const
{
	return CubeTarget_Dbl[DblNow];
}

grlib::Buffer2* ml::DrPixelPostObjCubeMapIBL::GetUniformBlock() const
{
	return UniformBlock;
}

const mm::Mat44* ml::DrPixelPostObjCubeMapIBL::GetSHMatrices() const
{
	return SHMatrices_Dbl[DblNow];
}
