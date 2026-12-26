#include "DrCalcViewManager.h"

#include "DeviceKeyboard.h"
#include "DrFogManager.h"
#include "DrIniManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrMdoCtlMat.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjCubeMapMultiIBL.h"
#include "DrPixelPostObjSuperResolution.h"
#include "Scene.h"
#include "SceneObjCamera.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferWriter.h"
#include "grlib/ColorTarget.h"
#include "grlib/Device.h"

static constexpr uint32 BayerDitherMatrix4[] =
{
	0, 12, 3, 15,
	8, 4, 11, 7,
	2, 14, 1, 13,
	10, 6, 9, 5
};

static constexpr uint32 BayerDitherMatrix8[] =
{
	0,	48,	12,	60,	3,	51,	15,	63,
	32,	16,	44,	28,	35,	19,	47,	31,
	8,	56,	4,	52,	11,	59,	7, 55,
	40,	24,	36,	20,	43,	27,	39,	23,
	2,	50,	14,	62,	1,	49,	13,	61,
	34,	18,	46,	30,	33,	17,	45,	29,
	10,	58,	6,	54,	9,	57,	5,	53,
	42,	26,	38,	22,	41,	25,	37,	21,
};

ml::DrCalcViewManager::DrCalcViewManager(ml::DrManager* InDrawManager, uint8 InViewIndex)
{
	DrawManager = InDrawManager;
	ViewIndex = InViewIndex;

	FrustumClipper.SetMatrix(ViewProjMatrix);

	StaticUniformBlock.Initialize(ml::DrMdoCtlMat::GetStaticUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	StaticUniformBlock.SetDebugName("Static");

	FogUniformBlock.Initialize(ml::DrMdoCtlMat::GetFogUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	FogUniformBlock.SetDebugName("Fog");

	ToonUniformBlock.Initialize(ml::DrMdoCtlMat::GetToonUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ToonUniformBlock.SetDebugName("Toon");

	Toon2UniformBlock.Initialize(ml::DrMdoCtlMat::GetToon2UniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	Toon2UniformBlock.SetDebugName("Toon 2");

	LightUniformBlock.Initialize(ml::DrMdoCtlMat::GetLightUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	LightUniformBlock.SetDebugName("Light");

	MpfUniformBlock.Initialize(ml::DrMdoCtlMat::GetMpfUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	MpfUniformBlock.SetDebugName("Mpf");

	DitherUniformBlock.Initialize(ml::DrMdoCtlMat::GetDitherUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	DitherUniformBlock.SetDebugName("Dither");

	InvDitherUniformBlock.Initialize(ml::DrMdoCtlMat::GetDitherUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	InvDitherUniformBlock.SetDebugName("Inv dither");

	for (uint32 i = 0; i < mm::CountOf(JitterOffsets); ++i)
	{
		float OffsetX = 0.0f;
		float AddX = 1.0f;

		for (uint32 j = i + 1; j > 0; j /= 2)
		{
			AddX /= 2.0f;
			OffsetX += AddX * (j % 2);
		}

		JitterOffsets[i].X = OffsetX;

		float OffsetY = 0.0f;
		float AddY = 1.0f;

		for (uint32 j = i + 1; j > 0; j /= 3)
		{
			AddY /= 3.0f;
			OffsetY += AddY * (j % 3);
		}

		JitterOffsets[i].Y = OffsetY;
	}

	for (uint32 i = 0; i < 8; ++i)
	{
		for (uint32 j = 0; j < 8; ++j)
		{
			uint32 Field = (i / 4) * 32 + (j / 4) * 16 + (i % 4) * 4 + (j % 4);
			uint32 Bayer = BayerDitherMatrix8[i * 8 + j];

			DitherMatrix[Field] = (Bayer + 1) / 65.0f;
			InvDitherMatrix[Field] = (63 - Bayer + 1) / 65.0f;
		}
	}

	for (uint32 i = 0; i < mm::CountOf(BayerDitherMatrix4); ++i)
	{
		TSSAODitherMatrix.M[i] = BayerDitherMatrix4[i] / 16.0f;
	}
}

void ml::DrCalcViewManager::BeginUpdateView()
{
	ml::SceneObjCamera* CameraObj = DrawManager->GetScene().GetCameraObj(ViewIndex);
	const ml::SceneObjCameraRenderInfo& CameraRenderInfo = CameraObj->GetRenderInfo();
	const ml::DrRenderView& View = DrawManager->GetView();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	InvViewMatrix = CameraRenderInfo.Transform.GetMatrix();

	if (DrawManager->IsLockViewer())
	{
		if (not bLockCameraPos)
		{
			bLockCameraPos = true;
			LockCameraPos = CameraRenderInfo.Transform.GetPosition();
		}

		CameraPos = LockCameraPos;
	}
	else
	{
		bLockCameraPos = false;
		CameraPos = CameraRenderInfo.Transform.GetPosition();
	}

	Fov = mm::Math::DegToRad(CameraRenderInfo.Fov);
	Near = CameraRenderInfo.Near;
	Far = CameraRenderInfo.Far;

	ViewMatrix = mm::Mat44::Invert(InvViewMatrix);

	ViewRotationMatrix = mm::Mat44::RotationMatrix(ViewMatrix);
	BillboardMatrix = mm::Mat44::RotationMatrix(InvViewMatrix);
	BillboardMatrixCopy = BillboardMatrix;

	CameraDir = mm::Vec3::Normalize(mm::Mat44::TransformDir(InvViewMatrix, -mm::Vec3::UnitZ));
	ViewUp = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewMatrix, mm::Vec3::UnitY));

	AspectRatio = (float)View.OutputWidth / (float)View.OutputHeight;

	ProjMatrix = mm::Mat44::Perspective(Fov, AspectRatio, Near, Far);
	ProjMatrixNoJitter = ProjMatrix;

	PrevPixelJitter = PixelJitter;
	PrevHalfPixelJitter = HalfPixelJitter;

	bool bJitter = false;

	switch (DrawManager->GetDebugRenderMode())
	{
		case ml::DrDebugRenderMode_None:
		case ml::DrDebugRenderMode_GBufferPackedDepthTemporal:
		case ml::DrDebugRenderMode_ShadowRaytraceTemporal:
		case ml::DrDebugRenderMode_TSSAOTemporal:
		case ml::DrDebugRenderMode_TSSAOBlur:
		case ml::DrDebugRenderMode_TSSAOUpscale:
		case ml::DrDebugRenderMode_Hdr:
			bJitter = true;
			break;
	}

	if (PostParams.bTMAA and bJitter)
	{
		mm::Vec2 JitterOffset;
		uint32 JitterOffsetCount = 8;

		if (DrawManager->GetPixelManager().GetPostManager(ViewIndex).GetSuperResolution().IsEnableUpscale())
		{
			JitterOffsetCount *= mm::Math::Trunc(mm::Math::Pow(mm::Math::FDiv(View.OutputWidth, View.RenderWidth), 2.0f));
		}

		JitterOffsetCount = mm::Math::Clamp(JitterOffsetCount, 8, mm::CountOf(JitterOffsets));
		JitterOffset = JitterOffsets[JitterOffsetIndex];

		JitterOffsetIndex = (JitterOffsetIndex + 1) % JitterOffsetCount;

		HalfPixelJitter = (JitterOffset - mm::Vec2(0.5f)) / mm::Vec2(View.RenderWidth, View.RenderHeight);
		PixelJitter = HalfPixelJitter * 2.0f;

		ProjMatrix.F.X += PixelJitter.X;
		ProjMatrix.F.Y += PixelJitter.Y;

		DitherJitter.X = mm::ThreadRand::IntExc(8);
		DitherJitter.Y = mm::ThreadRand::IntExc(8);
		DitherJitter.Z = mm::ThreadRand::IntExc(64);
		DitherJitter.W = mm::ThreadRand::IntExc(64);
	}
	else
	{
		PixelJitter = mm::Vec2::Zero;
		HalfPixelJitter = mm::Vec2::Zero;
	}

	ViewProjMatrix = mm::Mat44::Mul(ViewMatrix, ProjMatrix);
	ViewProjMatrixNoJitter = mm::Mat44::Mul(ViewMatrix, ProjMatrixNoJitter);

	InvProjMatrix = mm::Mat44::Invert(ProjMatrix);
	InvProjMatrixNoJitter = mm::Mat44::Invert(ProjMatrixNoJitter);

	if (not DrawManager->IsLockViewer())
	{
		FrustumClipper.SetMatrix(ViewProjMatrix);
		FrustumLineClipper.SetParams(ViewMatrix, Fov, AspectRatio, CameraPos);
	}

	DepthChange.X = 1.0f / ProjMatrix.F.Z;
	DepthChange.Y = ProjMatrix.O.Z;
	DepthChange.Z = -1.0f / ProjMatrix.F.Z;

	if (bFirstRender)
	{
		PrevViewMatrix = ViewMatrix;
		PrevInvViewMatrix = InvViewMatrix;
		PrevBillboardMatrix = BillboardMatrix;
	}

	PrevViewCurrentProjMatrix = mm::Mat44::Mul(PrevViewMatrix, ProjMatrix);

	ViewToPrevProjMatrix = mm::Mat44::Mul(InvViewMatrix, PrevViewCurrentProjMatrix);
	ViewToPrevProjMatrixNoJitter = mm::Mat44::Mul(InvViewMatrix, mm::Mat44::Mul(PrevViewMatrix, ProjMatrixNoJitter));

	mm::Vec3 BillboardPitchAxis = mm::Vec3::Normalize(mm::Mat44::GetForward(InvViewMatrix));
	mm::Vec3 BillboardRollAxis = mm::Vec3::Normalize(-mm::Mat44::GetSide(InvViewMatrix));
	float BillboardPitch = mm::Math::ATan2(BillboardPitchAxis.Y, mm::Vec3::LengthXZ(BillboardPitchAxis));
	float BillboardRoll = mm::Math::ATan2(BillboardRollAxis.Y, mm::Vec3::LengthXZ(BillboardRollAxis));

	BillboardUpMatrix = mm::Mat44::YawPitchRoll(mm::Vec3(BillboardPitch, 0.0f, BillboardRoll));
	MpfAlphaResetRemaining = mm::Math::Max(MpfAlphaResetRemaining - DrawManager->GetSpeed(), 0.0f);
	CameraPosChange = mm::Vec3::Distance(CameraPos, PrevCameraPos);
	CameraPosSpeed = CameraPosChange * mm::Math::RcpSafe(DrawManager->GetSpeed());
	CameraDirSimilarity = mm::Vec3::Dot(CameraDir, PrevCameraDir);
	bSceneReset = false;
	bSceneAutoReset = false;

	if (CameraDirSimilarity < mm::Math::Cos(mm::Math::DegToRad(360.0f * 0.08f)) or (CameraPosChange > 1.0f and (CameraPosChange >= 8.0f or SmoothCameraPosSpeed < (CameraPosSpeed * 0.8f))))
	{
		bSceneReset = true;
	}
	else
	{
		if (DrawManager->IsAutoResetScene())
		{
			if ((CameraPosChange - PrevCameraPosChange) > 0.3f and PrevCameraPosChange < 0.05f)
			{
				bSceneReset = true;
			}
		}
	}

	bCameraPosResetSmall = CameraPosChange > 8.0f;
	bCameraPosResetLarge = CameraPosChange > 128.0f;

	if (bSceneReset)
	{
		MpfAlphaResetRemaining = 10.0f;

		if (DrawManager->IsAutoResetScene())
		{
			bSceneAutoReset = true;
		}
	}

	PrevCameraPos = CameraPos;
	PrevCameraDir = CameraDir;
	PrevCameraPosChange = CameraPosChange;
	SmoothCameraPosSpeed += (CameraPosSpeed - SmoothCameraPosSpeed) * mm::Math::RateAlpha(0.25f, DrawManager->GetSpeed());

	ml::DrDrawWorkInfo& WorkInfo = DrawManager->GetWorkInfo();

	WorkInfo.InvViewMatrix = InvViewMatrix;
	WorkInfo.ViewMatrix = ViewMatrix;
	WorkInfo.ProjMatrix = ProjMatrix;
	WorkInfo.InvProjMatrix = InvProjMatrix;
	WorkInfo.ProjMatrixNoJitter = ProjMatrixNoJitter;
	WorkInfo.InvProjMatrixNoJitter = InvProjMatrixNoJitter;
	WorkInfo.CameraPos = CameraPos;
	WorkInfo.CameraDir = CameraDir;
	WorkInfo.AspectRatio = AspectRatio;
	WorkInfo.Fov = Fov;
	WorkInfo.Near = Near;
	WorkInfo.Far = Far;
	WorkInfo.RenderWidth = View.RenderWidth;
	WorkInfo.RenderHeight = View.RenderHeight;
	WorkInfo.OutputWidth = View.OutputWidth;
	WorkInfo.OutputHeight = View.OutputHeight;
}

void ml::DrCalcViewManager::EndUpdateView()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrLightManager& LightManager = DrawManager->GetLightManager();
	const ml::DrFogManager& FogManager = DrawManager->GetFogManager();
	ml::DrPixelManager& PixelManager = DrawManager->GetPixelManager();
	const ml::DrRenderView& ActiveView = DrawManager->GetView();

	grlib::Texture* DitherTexture = DrawManager->GetIniManager().GetDitherTexture(1);
	uint16 DitherTextureWidth = DitherTexture->GetWidth();
	uint16 DitherTextureHeight = DitherTexture->GetHeight();

	grlib::BufferWriter Writer;

	Writer.SetBuffer(StaticUniformBlock.GetBuffer());

	Writer.Mat34Transpose(ViewMatrix);
	Writer.Mat44Transpose(ProjMatrix);
	Writer.Mat44Transpose(ViewProjMatrix);
	Writer.Mat34Transpose(InvViewMatrix);
	Writer.Mat34Transpose(BillboardMatrix);
	Writer.Mat34Transpose(BillboardUpMatrix);
	Writer.Vec4(PixelManager.GetBloomEmissiveStrength(), PostParams.DepthBias * -0.001f, CameraPos.Y, 1.0f / PixelManager.GetTonemapExposure());
	Writer.Vec4(ViewUp.X, ViewUp.Y, ViewUp.Z, 0.0f);
	Writer.Vec4(DepthChange.X, DepthChange.Y, DepthChange.Z, PixelManager.GetGamma());
	Writer.Vec4(ActiveView.RenderWidth * 0.25f, (1.0f / DitherTextureHeight) * ActiveView.RenderHeight, 4.0f / DitherTextureWidth, DitherTextureWidth * 0.25f);
	Writer.Mat44Transpose(ViewToPrevProjMatrix);

	grlib::ColorTarget* HDRTarget = PixelManager.GetColorTarget(ml::DrPixelColorTargetType_HDR);

	Writer.Vec4(1.0f / HDRTarget->GetWidth(), 1.0f / HDRTarget->GetHeight(), 0, 0);
	Writer.Vec4(PixelJitter.X, PixelJitter.Y, PrevPixelJitter.X, PrevPixelJitter.Y);
	Writer.Vec4(DitherJitter);
	Writer.Mat44Transpose(ProjMatrixNoJitter);
	Writer.Mat44Transpose(ViewToPrevProjMatrixNoJitter);

	StaticUniformBlock.Flush();

	Writer.SetBuffer(FogUniformBlock.GetBuffer());

	Writer.Vec3(FogManager.GetUpViewDir());
	Writer.Float(FogManager.GetSkyIntensity());
	Writer.Vec3(FogManager.GetSunViewDir());
	Writer.Float(0.0f);
	Writer.Vec3(FogManager.GetColor());
	Writer.Float(0.0f);
	Writer.Vec3(FogManager.GetHorizonColor());
	Writer.Float(FogManager.GetHorizonFalloff());
	Writer.Vec3(FogManager.GetSunColor());
	Writer.Float(FogManager.GetSunFalloff());
	Writer.Float(FogManager.GetStart());
	Writer.Float(FogManager.GetRangeRcp());
	Writer.Float(FogManager.GetFalloff());
	Writer.Float(FogManager.GetDensity());
	Writer.Vec3(FogManager.GetGodRayColor());
	Writer.Float(FogManager.GetGodRayFalloff());

	FogUniformBlock.Flush();

	float ToonParams[16];

	ToonParams[0] = PostParams.ToonIBLScale;
	ToonParams[1] = PostParams.ToonShadowAlpha;

	if (PostParams.bToonDirLightScale)
	{
		ToonParams[2] = PostParams.ToonDirLightScale / MM_PI;
	}
	else
	{
		ToonParams[2] = 1.0f;
	}

	ToonParams[3] = PostParams.ToonCharShadowAlpha;

	if (PostParams.ToonDirType)
	{
		ToonParams[4] = 1.0f / ((PixelManager.GetTonemapAvgLuminance() * 7.0) + 0.0001f);
		ToonParams[5] = PostParams.ToonDirIndoor;

		mm::Vec3 ToonDir = LightManager.GetToonShadingDir();
		mm::Vec3 SunDir = -LightManager.GetSunDirection();

		if (mm::Vec3::LengthXZ(ToonDir) > 0.00001f)
		{
			mm::Vec2 ToonDir2D = mm::Vec2::Normalize(mm::Vec2(ToonDir));
			mm::Vec2 SunDir2D = mm::Vec2::Normalize(mm::Vec2(SunDir));

			ToonParams[6] = PostParams.ToonDirBackBrightness * (0.5f - (mm::Vec2::Dot(ToonDir2D, SunDir2D) * 0.5f));
		}
		else
		{
			ToonParams[6] = ToonDir.Y > 0.0f ? 1.0f : 0.0f;
		}
	}
	else
	{
		ToonParams[4] = 0.0f;
		ToonParams[5] = 0.0f;
		ToonParams[6] = 0.0f;
	}

	ToonParams[7] = PostParams.ToonCharShadowMin;

	mm::Vec3 ToonViewDir = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewMatrix, LightManager.GetToonShadingDir()));

	ToonParams[8] = ToonViewDir.X;
	ToonParams[9] = ToonViewDir.Y;
	ToonParams[10] = ToonViewDir.Z;
	ToonParams[11] = 0.0f;

	if (PostParams.bToonDirPointSpot)
	{
		ToonParams[11] = PostParams.ToonDirPointSpotRatio;
	}
	else
	{
		ToonParams[11] = 0.0f;
	}

	ToonParams[12] = 0.3f;
	ToonParams[13] = 2.0f;
	ToonParams[14] = 0.0f;
	ToonParams[15] = 0.0f;

	Writer.SetBuffer(ToonUniformBlock.GetBuffer());

	Writer.Vec4(0.0f, 0.0f, 0.0f, 0.0f);
	Writer.Mat34Transpose(mm::Mat44::Identity);
	Writer.FloatArray(ToonParams, 12);

	ToonUniformBlock.Flush();

	Writer.SetBuffer(Toon2UniformBlock.GetBuffer());

	Writer.FloatArray(ToonParams, 16);

	Toon2UniformBlock.Flush();

	Writer.SetBuffer(LightUniformBlock.GetBuffer());

	if (LightManager.GetSkyLightCount() > 0)
	{
		Writer.Vec3(mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewMatrix, -LightManager.GetSkyLightDirection(0))));
	}
	else
	{
		Writer.Vec3(mm::Vec3::UnitZ);
	}

	Writer.Float(1.0f / PixelManager.GetTonemapExposure());

	if (LightManager.GetSkyLightCount() > 1)
	{
		Writer.Vec3(mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewMatrix, -LightManager.GetSkyLightDirection(1))));
	}
	else
	{
		Writer.Vec3(mm::Vec3::UnitZ);
	}

	Writer.Float(0.0f);

	if (LightManager.GetSkyLightCount() > 0)
	{
		Writer.Vec3(LightManager.GetSkyLightColor(0));
		Writer.Float(0.0f);
	}
	else
	{
		Writer.Vec4(mm::Vec4::Zero);
	}

	if (LightManager.GetSkyLightCount() > 1)
	{
		Writer.Vec3(LightManager.GetSkyLightColor(1));
		Writer.Float(0.0f);
	}
	else
	{
		Writer.Vec4(mm::Vec4::Zero);
	}

	Writer.Vec3(LightManager.GetAmbientColor());
	Writer.Float(1.0f);

	for (uint32 i = 0; i < 3; ++i)
	{
		Writer.Vec4(mm::Vec4::Zero);
		Writer.Vec4(mm::Vec4::Zero);
		Writer.Vec4(mm::Vec4::Zero);
		Writer.Vec4(mm::Vec4::Zero);
	}

	float GlobalIBLMipCount = 0;

	if (not DrawManager->IsIBLSkip())
	{
		GlobalIBLMipCount = PixelManager.GetPostManager().GetCubeMapMultiIBL().GetCubeTexture()->GetLevelCount() - 1;
	}

	Writer.Vec4(GlobalIBLMipCount, 0.0f, 0.0f, 0.0f);

	LightUniformBlock.Flush();

	Writer.SetBuffer(MpfUniformBlock.GetBuffer());

	Writer.Mat44Transpose(ViewProjMatrix);
	Writer.Mat44Transpose(PrevViewCurrentProjMatrix);
	Writer.Mat34Transpose(ViewMatrix);
	Writer.Mat34Transpose(BillboardMatrix);
	Writer.Mat34Transpose(PrevBillboardMatrix);
	Writer.Vec4(DepthChange.X, DepthChange.Y, DepthChange.Z, 0.0f);
	Writer.Vec4(ActiveView.RenderWidth * 0.25f, (1.0f / DitherTextureHeight) * ActiveView.RenderHeight, 4.0f / DitherTextureWidth, DitherTextureWidth * 0.25f);
	Writer.Vec4(ViewUp.X, ViewUp.Y, ViewUp.Z, 0.0f);
	Writer.Vec4(CameraPos.X, CameraPos.Y, CameraPos.Z, 1.0f);
	Writer.Vec4(PrevCameraPos.X, PrevCameraPos.Y, PrevCameraPos.Z, 1.0f);
	Writer.Vec4(mm::Vec4::Zero);
	Writer.Vec4(mm::Vec4::Zero);
	Writer.Vec4(mm::Vec4::Zero);

	MpfUniformBlock.Flush();

	Writer.SetBuffer(DitherUniformBlock.GetBuffer());

	Writer.FloatArray(DitherMatrix, 64);
	Writer.Vec4(1, 0, DitherParam1, DitherParam2);

	DitherUniformBlock.Flush();

	Writer.SetBuffer(InvDitherUniformBlock.GetBuffer());

	Writer.FloatArray(InvDitherMatrix, 64);
	Writer.Vec4(-1, 1, DitherParam1, DitherParam2);

	InvDitherUniformBlock.Flush();

	if (bSceneReset)
	{
		MotionBlurStrength = 0.0f;
	}
	else
	{
		float ChangeRate;
		float ChangeDir;

		if (CameraPosSpeed >= 0.4f)
		{
			ChangeRate = mm::Math::Min(((CameraPosSpeed - 0.4f) * 0.01f) + 0.02f, 0.25f);
			ChangeDir = 1.0f;
		}
		else if ((1.0f - CameraDirSimilarity) > 0.0001f * mm::Math::Sqr(DrawManager->GetSpeed()))
		{
			ChangeRate = 0.02f;
			ChangeDir = 1.0f;
		}
		else
		{
			ChangeRate = 0.2f;
			ChangeDir = 0.0f;
		}

		MotionBlurStrength += (ChangeDir - MotionBlurStrength) * mm::Math::RateAlpha(ChangeRate, DrawManager->GetSpeed());
	}
}

void ml::DrCalcViewManager::EndRenderView()
{
	bFirstRender = false;
	PrevViewMatrix = ViewMatrix;
	PrevInvViewMatrix = InvViewMatrix;
	PrevBillboardMatrix = BillboardMatrix;
}

void ml::DrCalcViewManager::ShadowBegin(const mm::Mat44& InLightViewMatrix)
{
	BillboardMatrix = mm::Mat44::RotationMatrix(InLightViewMatrix);
}

void ml::DrCalcViewManager::ShadowEnd()
{
	BillboardMatrix = BillboardMatrixCopy;
}

void ml::DrCalcViewManager::SetIsCloudPlane(bool bInEnable)
{
	bCloudPlane = bInEnable;
}

void ml::DrCalcViewManager::SetIsCloudHole(bool bInEnable)
{
	bCloudHole = bInEnable;
}

void ml::DrCalcViewManager::SetCloudPlaneHeight(float InHeight)
{
	CloudPlaneHeight = InHeight;
}

const ml::DrCalcViewFrustumClipper& ml::DrCalcViewManager::GetFrustumClipper() const
{
	return FrustumClipper;
}

const ml::DrCalcFrustumLineClipper& ml::DrCalcViewManager::GetFrustumLineClipper() const
{
	return FrustumLineClipper;
}

float ml::DrCalcViewManager::GetNear() const
{
	return Near;
}

float ml::DrCalcViewManager::GetFar() const
{
	return Far;
}

float ml::DrCalcViewManager::GetFov() const
{
	return Fov;
}

float ml::DrCalcViewManager::GetAspect() const
{
	return AspectRatio;
}

mm::Vec2 ml::DrCalcViewManager::GetPixelJitter() const
{
	return PixelJitter;
}

mm::Vec2 ml::DrCalcViewManager::GetHalfPixelJitter() const
{
	return HalfPixelJitter;
}

mm::Vec2 ml::DrCalcViewManager::GetPrevHalfPixelJitter() const
{
	return PrevHalfPixelJitter;
}

const mm::Vec3& ml::DrCalcViewManager::GetCameraPos() const
{
	return CameraPos;
}

const mm::Vec3& ml::DrCalcViewManager::GetCameraDir() const
{
	return CameraDir;
}

const mm::Vec3& ml::DrCalcViewManager::GetViewUp() const
{
	return ViewUp;
}

const mm::Vec3& ml::DrCalcViewManager::GetDepthChange() const
{
	return DepthChange;
}

const mm::Mat44& ml::DrCalcViewManager::GetViewMatrix() const
{
	return ViewMatrix;
}

const mm::Mat44& ml::DrCalcViewManager::GetPrevViewMatrix() const
{
	return PrevViewMatrix;
}

const mm::Mat44& ml::DrCalcViewManager::GetInvViewMatrix() const
{
	return InvViewMatrix;
}

const mm::Mat44& ml::DrCalcViewManager::GetPrevInvViewMatrix() const
{
	return PrevInvViewMatrix;
}

const mm::Mat44& ml::DrCalcViewManager::GetProjMatrix(bool bNoJitter) const
{
	if (bNoJitter)
	{
		return ProjMatrixNoJitter;
	}
	else
	{
		return ProjMatrix;
	}
}

const mm::Mat44& ml::DrCalcViewManager::GetInvProjMatrix(bool bNoJitter) const
{
	if (bNoJitter)
	{
		return InvProjMatrixNoJitter;
	}
	else
	{
		return InvProjMatrix;
	}
}

const mm::Mat44& ml::DrCalcViewManager::GetViewProjMatrix(bool bNoJitter) const
{
	if (bNoJitter)
	{
		return ViewProjMatrixNoJitter;
	}
	else
	{
		return ViewProjMatrix;
	}
}

const mm::Mat44& ml::DrCalcViewManager::GetViewToPrevProjMatrix(bool bNoJitter) const
{
	if (bNoJitter)
	{
		return ViewToPrevProjMatrixNoJitter;
	}
	else
	{
		return ViewToPrevProjMatrix;
	}
}

const mm::Mat44& ml::DrCalcViewManager::GetViewRotationMatrix() const
{
	return ViewRotationMatrix;
}

const mm::Mat44& ml::DrCalcViewManager::GetTSSAODitherMatrix() const
{
	return TSSAODitherMatrix;
}

mm::Vec2 ml::DrCalcViewManager::GetTemporalJitterOffset(uint32 InIndex) const
{
	return JitterOffsets[InIndex];
}

grlib::Buffer2* ml::DrCalcViewManager::GetStaticUniformBlock()
{
	return &StaticUniformBlock;
}

grlib::Buffer2* ml::DrCalcViewManager::GetFogUniformBlock()
{
	return &FogUniformBlock;
}

grlib::Buffer2* ml::DrCalcViewManager::GetToonUniformBlock()
{
	return &ToonUniformBlock;
}

grlib::Buffer2* ml::DrCalcViewManager::GetToon2UniformBlock()
{
	return &Toon2UniformBlock;
}

grlib::Buffer2* ml::DrCalcViewManager::GetLightUniformBlock()
{
	return &LightUniformBlock;
}

grlib::Buffer2* ml::DrCalcViewManager::GetMpfUniformBlock()
{
	return &MpfUniformBlock;
}

grlib::Buffer2* ml::DrCalcViewManager::GetDitherUniformBlock()
{
	return &DitherUniformBlock;
}

grlib::Buffer2* ml::DrCalcViewManager::GetInvDitherUniformBlock()
{
	return &InvDitherUniformBlock;
}

bool ml::DrCalcViewManager::IsSceneReset() const
{
	return bSceneReset;
}

bool ml::DrCalcViewManager::IsSceneAutoReset() const
{
	return bSceneAutoReset;
}

bool ml::DrCalcViewManager::IsCameraPosResetSmall() const
{
	return bCameraPosResetSmall;
}

bool ml::DrCalcViewManager::IsCameraPosResetLarge() const
{
	return bCameraPosResetLarge;
}

bool ml::DrCalcViewManager::IsMpfAlphaReset() const
{
	return MpfAlphaResetRemaining > 0.0f;
}

bool ml::DrCalcViewManager::IsCloudPlane() const
{
	return bCloudPlane;
}

bool ml::DrCalcViewManager::IsCloudHole() const
{
	return bCloudHole;
}

float ml::DrCalcViewManager::GetCloudPlaneHeight() const
{
	return CloudPlaneHeight;
}

float ml::DrCalcViewManager::GetMotionBlurStrength() const
{
	return MotionBlurStrength;
}
