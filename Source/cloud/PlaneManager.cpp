#include "PlaneManager.h"

#include "Manager.h"
#include "ObjManager.h"
#include "ReductionManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "VertexManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"

cloud::PlaneManager::PlaneManager()
{
	ModelUniformBlock[0].Initialize(0x150, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ModelUniformBlock[0].SetDebugName("Cloud plane model");

	ModelUniformBlock[1].Initialize(0x150, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ModelUniformBlock[1].SetDebugName("Cloud plane side model");

	ColorUniformBlock[0].Initialize(0x150, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ColorUniformBlock[0].SetDebugName("Cloud plane color");

	ColorUniformBlock[1].Initialize(0x150, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ColorUniformBlock[1].SetDebugName("Cloud plane side color");

	BlurUniformBlock[0].Initialize(0x60, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	BlurUniformBlock[0].SetDebugName("Cloud plane blur vert");

	BlurUniformBlock[1].Initialize(0x60, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	BlurUniformBlock[1].SetDebugName("Cloud plane blur hor");
}

cloud::PlaneManager::~PlaneManager()
{
}

void cloud::PlaneManager::Update()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bPlaneEnable)
	{
		return;
	}

	UpdateSide();

	float Speed = Params.Speed * CloudManager.GetSpeed();

	for (uint32 i = 0; i < 2; ++i)
	{
		cloud::PlaneParams& PlaneParams = i ? Params.PlaneSide : Params.Plane;

		float RotationSin;
		float RotationCos;

		mm::Math::SinCos(mm::Math::DegToRad(PlaneParams.ScrollRotation), RotationSin, RotationCos);
		mm::Vec3 ScrollRotation = mm::Vec3::Normalize(mm::Vec3(RotationCos * mm::Math::Sqrt(2.0f), 1.0f, RotationSin * mm::Math::Sqrt(2.0f)));
		mm::Vec3 ScrollSpeed(PlaneParams.SideScrollSpeed, PlaneParams.UpScrollSpeed, PlaneParams.SideScrollSpeed);
		mm::Vec3 LayerScrollSpeed(PlaneParams.LayerSideScrollSpeed, PlaneParams.LayerUpScrollSpeed, PlaneParams.LayerSideScrollSpeed);
		mm::Vec3 ScrollVector = ScrollRotation * Speed * ScrollSpeed * mm::Math::Sqr(PlaneParams.Frequency) * 0.01f;
		mm::Vec3 LayerScrollVector = ScrollVector * LayerScrollSpeed;
		float ScaleRcp = 1.0f / PlaneParams.Scale;

		if (bSkipAdjust)
		{
			CurFrequency[i] = PlaneParams.Frequency;
			CurRoughness[i] = PlaneParams.Roughness;
			CurLayerFrequency[i] = PlaneParams.LayerFrequency;
			CurLayerRoughness[i] = PlaneParams.LayerRoughness;
		}
		else
		{
			float AdjustScale = ScaleRcp * 0.1f;
			float ScrollAdjust = 0.0f;
			float NoiseScrollAdjust = 0.0f;
			float LayerScrollAdjust = 0.0f;
			float LayerNoiseScrollAdjust = 0.0f;
			float FarScrollAdjust = 0.0f;

			if (CurFrequency[i] != PlaneParams.Frequency)
			{
				float Diff = CurFrequency[i] - PlaneParams.Frequency;

				ScrollAdjust += Diff * AdjustScale;
				NoiseScrollAdjust += Diff * AdjustScale * PlaneParams.Roughness * ScaleRcp * 20.0f;
				LayerScrollAdjust += Diff * AdjustScale * PlaneParams.LayerFrequency;
				LayerNoiseScrollAdjust += Diff * AdjustScale * PlaneParams.Roughness * ScaleRcp * PlaneParams.LayerFrequency * PlaneParams.LayerRoughness * 2.0f;
				FarScrollAdjust += Diff * AdjustScale * PlaneParams.LayerFrequency * 0.2f;

				CurFrequency[i] = PlaneParams.Frequency;
			}

			if (CurRoughness[i] != PlaneParams.Roughness)
			{
				float Diff = CurRoughness[i] - PlaneParams.Roughness;

				NoiseScrollAdjust += Diff * AdjustScale * PlaneParams.Frequency * ScaleRcp * 20.0f;
				LayerNoiseScrollAdjust += Diff * AdjustScale * PlaneParams.Frequency * ScaleRcp * PlaneParams.LayerFrequency * PlaneParams.LayerRoughness * 2.0f;

				CurRoughness[i] = PlaneParams.Roughness;
			}

			if (CurLayerFrequency[i] != PlaneParams.LayerFrequency)
			{
				float Diff = CurLayerFrequency[i] - PlaneParams.LayerFrequency;

				LayerScrollAdjust += Diff * AdjustScale * PlaneParams.Frequency;
				LayerNoiseScrollAdjust += Diff * AdjustScale * PlaneParams.Frequency * PlaneParams.Roughness * PlaneParams.LayerRoughness * AdjustScale * 2.0f;
				FarScrollAdjust += Diff * AdjustScale * PlaneParams.Frequency * 0.2f;

				CurLayerFrequency[i] = PlaneParams.LayerFrequency;
			}

			if (CurLayerRoughness[i] != PlaneParams.LayerRoughness)
			{
				float Diff = CurLayerRoughness[i] - PlaneParams.LayerRoughness;

				LayerNoiseScrollAdjust += Diff * AdjustScale * PlaneParams.Frequency * PlaneParams.Roughness * PlaneParams.LayerFrequency * 2.0f;

				CurLayerRoughness[i] = PlaneParams.LayerRoughness;
			}

			mm::Vec3 AdjustVector;

			if (i)
			{
				AdjustVector = mm::Vec3(Params.CameraPos.X, Params.CameraPos.Z, -Params.CameraPos.Y);
			}
			else
			{
				AdjustVector = Params.CameraPos;
			}

			if (ScrollAdjust != 0.0f)
			{
				ScrollPos[i] += AdjustVector * ScrollAdjust;
			}

			if (NoiseScrollAdjust != 0.0f)
			{
				NoiseScrollPos[i] += AdjustVector * NoiseScrollAdjust;
			}

			if (LayerScrollAdjust != 0.0f)
			{
				LayerScrollPos[i] += AdjustVector * LayerScrollAdjust;
			}

			if (LayerNoiseScrollAdjust != 0.0f)
			{
				LayerNoiseScrollPos[i] += AdjustVector * LayerNoiseScrollAdjust;
			}

			if (FarScrollAdjust != 0.0f)
			{
				FarScrollPos[i] += AdjustVector * FarScrollAdjust;
			}
		}

		ScrollPos[i] += ScrollVector;
		NoiseScrollPos[i] += ScrollVector * PlaneParams.Roughness * ScaleRcp * 20.0f;

		LayerScrollPos[i] += LayerScrollVector;
		LayerNoiseScrollPos[i] += LayerScrollVector * PlaneParams.Roughness * PlaneParams.LayerRoughness * ScaleRcp * 2.0f;

		FarScrollPos[i] += LayerScrollVector * 0.2f;

		cloud::ClampNoise1(ScrollPos[i]);
		cloud::ClampNoise2(NoiseScrollPos[i]);
		cloud::ClampNoise1(LayerScrollPos[i]);
		cloud::ClampNoise1(LayerNoiseScrollPos[i]);
		cloud::ClampNoise1(FarScrollPos[i]);
	}

	bSkipAdjust = false;
	HoleSize = 0.0f;

	if (Params.bInsidePlane)
	{
		if (Params.Plane.HoleRadius > 0.0f)
		{
			float HoleDistanceSqr = mm::Vec3::LengthSqr(mm::Vec3(Params.Plane.HolePos.X, Params.PlaneHeight, Params.Plane.HolePos.Y) - Params.CameraPos);

			if (HoleDistanceSqr <= mm::Math::Sqr(Params.Plane.HoleRadius))
			{
				HoleSize = Params.Plane.HoleRadius * mm::Math::Sin(mm::Math::DegToRad(45.0f));
				Params.bHole = true;
			}
		}
	}

	if (not Params.bPlaneSkipRender)
	{
		UpdateModelUniform(false);
		UpdateColorUniform(false);
	}

	if (not Params.bPlaneSideSkipRender)
	{
		UpdateModelUniform(true);
		UpdateColorUniform(true);
	}

	UpdateBlurUniform();
}

void cloud::PlaneManager::UpdateSide()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bPlaneSideEnable)
	{
		return;
	}

	if (mm::Math::IsWithin(Params.CameraPos.Z, Params.PlaneSideMin + 30.0f, Params.PlaneSideMax - 30.0f))
	{
		return;
	}

	SideHeight = 0.0f;

	if (Params.CameraPos.Z > Params.PlaneSideMax - 30.0f)
	{
		SideHeight = mm::Math::Min(Params.PlaneSideMax, Params.CameraPos.Z - 1.0f);
		bSideInvert = false;
	}
	else
	{
		SideHeight = mm::Math::Max(Params.PlaneSideMin, Params.CameraPos.Z + 1.0f);
		bSideInvert = true;
	}

	SideRotationMatrix = mm::Mat44::Pitch(mm::Math::DegToRad(bSideInvert ? 90.0f : -90.0f));

	mm::Mat44 ViewProjMatrix = mm::Mat44::Mul(Params.ViewMatrix, Params.ProjMatrix);
	mm::Mat44 InvViewProjMatrix = mm::Mat44::Invert(ViewProjMatrix);

	float LeftLength = mm::Vec3::Normalize(mm::Mat44::TransformCoord(InvViewProjMatrix, mm::Vec3(-1.0f, 0.0f, 1.0f))).Z;
	float RightLength = mm::Vec3::Normalize(mm::Mat44::TransformCoord(InvViewProjMatrix, mm::Vec3(1.0f, 0.0f, 1.0f))).Z;
	float Sign = bSideInvert ? -1.0f : 1.0f;
	float LeftDistance;

	if (not mm::Math::IsNearlyZero(LeftLength))
	{
		LeftDistance = -(Params.CameraPos.Z - (SideHeight * Sign)) / LeftLength;
	}
	else
	{
		LeftDistance = -1.0f;
	}

	float RightDistance;

	if (not mm::Math::IsNearlyZero(RightLength))
	{
		RightDistance = -(Params.CameraPos.Z - (SideHeight * Sign)) / RightLength;
	}
	else
	{
		RightDistance = -1.0f;
	}

	Params.bPlaneSideSkipRender = LeftDistance < 0.0f and RightDistance < 0.0f;
}

void cloud::PlaneManager::UpdateModelUniform(bool bInSide)
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	const cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::BufferWriter Writer(ModelUniformBlock[bInSide ? 1 : 0].GetBuffer());

	float PlaneHeight;
	mm::Mat44 ViewRotationMatrix;
	mm::Vec3 ViewPos;
	mm::Vec3 ViewPlaneUp;

	if (bInSide)
	{
		ViewRotationMatrix = mm::Mat44::Mul(SideRotationMatrix, Params.ViewRotationMatrix);
		ViewPos = mm::Mat44::TransformDir(SideRotationMatrix, Params.CameraPos);
		ViewPlaneUp = mm::Mat44::TransformDir(Params.ViewRotationMatrix, mm::Vec3(0.0f, 0.0f, SideHeight - Params.CameraPos.Z));
		PlaneHeight = bSideInvert ? -SideHeight : SideHeight;
	}
	else
	{
		ViewRotationMatrix = Params.ViewRotationMatrix;
		ViewPos = Params.CameraPos;
		ViewPlaneUp = mm::Mat44::TransformDir(Params.ViewRotationMatrix, mm::Vec3(0.0f, Params.PlaneHeight - Params.CameraPos.Y, 0.0f));
		PlaneHeight = Params.PlaneHeight;
	}

	Writer.Mat44Transpose(ViewRotationMatrix);
	Writer.Mat44Transpose(Params.ProjMatrix);
	Writer.Vec4(ViewPlaneUp.X, ViewPlaneUp.Y, ViewPlaneUp.Z, PlaneHeight);
	Writer.Vec4(Params.ProjMatrix.F.Z, Params.ProjMatrix.O.Z, (bInSide or HoleSize == 0.0f) ? 20000.0f : HoleSize, 0.0f);
	Writer.Vec4(ViewPos.X, ViewPos.Y, ViewPos.Z, 0.0f);
	Writer.Vec4(0.0f, PlaneHeight - ViewPos.Y, 0.0f, 0.0f);
	Writer.Vec4(1.0f, 1.0f, bInSide ? -1.0f : 1.0f, 1.0f);
	Writer.Vec4(Params.Far - Params.Near, Params.Far * Params.Near, Params.Far, Params.Near + 0.2f);
	Writer.Mat44Transpose(mm::Mat44::Mul(Params.ViewMatrix, Params.ShadowMatrix));
	Writer.Vec4(Params.ShadowDepthBias, Params.ShadowStrength, 1.0f - Params.ShadowStrength, 0.0f);

	grlib::ColorTarget* UpscaleTarget = CloudManager.GetObjManager().GetReductionManager().GetUpscaleTarget();
	uint16 UpscaleWidth = UpscaleTarget->GetWidth();
	uint16 UpscaleHeight = UpscaleTarget->GetHeight();

	Writer.Vec4(UpscaleWidth, UpscaleHeight, 1.0f / UpscaleWidth, 1.0f / UpscaleHeight);

	float Sign = bSideInvert ? -1.0f : 1.0f;
	float BlendHeight;

	if (bInSide)
	{
		BlendHeight = Params.PlaneHeight + (100.0f * Sign);
	}
	else
	{
		BlendHeight = SideHeight;
	}

	Writer.Vec4(0.0f, 0.0f, Sign, Sign * -BlendHeight);

	ModelUniformBlock[bInSide ? 1 : 0].Flush();
}

void cloud::PlaneManager::UpdateColorUniform(bool bInSide)
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	const cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();
	const cloud::PlaneParams& PlaneParams = bInSide ? Params.PlaneSide : Params.Plane;

	grlib::BufferWriter Writer(ColorUniformBlock[bInSide ? 1 : 0].GetBuffer());

	float PlaneHeight;
	mm::Vec3 CameraPos;

	if (bInSide)
	{
		PlaneHeight = SideHeight;
		CameraPos = mm::Mat44::TransformDir(SideRotationMatrix, Params.CameraPos);
	}
	else
	{
		PlaneHeight = Params.PlaneHeight;
		CameraPos = Params.CameraPos;
	}

	float FarOffsetFactor = (CameraPos.Y - PlaneHeight - 3.0f) * 0.1f;

	if (PlaneParams.HoleRadius > 0.0f)
	{
		float HoleDistanceSqr = mm::Vec3::LengthSqr(mm::Vec3(PlaneParams.HolePos.X, PlaneHeight, PlaneParams.HolePos.Y) - CameraPos);

		if (HoleDistanceSqr <= mm::Math::Sqr(PlaneParams.HoleRadius))
		{
			FarOffsetFactor = 1.0f;
		}
		else
		{
			FarOffsetFactor = mm::Math::LerpStable(FarOffsetFactor, 1.0f, (mm::Math::Sqrt(HoleDistanceSqr) - PlaneParams.HoleRadius) / 3.0f);
		}
	}

	FarOffsetFactor = mm::Math::Sat(FarOffsetFactor);

	float ScaleRcp = 1.0f / PlaneParams.Scale;
	float LayerBlendStart = PlaneParams.LayerStart * PlaneParams.Scale;
	float LayerBlendEnd = PlaneParams.LayerEnd * PlaneParams.Scale;
	float LayerBlendRange = LayerBlendEnd - LayerBlendStart;
	float FarBlendStart = LayerBlendEnd + (LayerBlendRange * 2.4f * FarOffsetFactor);
	float FarBlendEnd = FarBlendStart + (LayerBlendRange * 2.0f * (FarOffsetFactor + 0.5f));
	float FarBlendRange = FarBlendEnd - FarBlendStart;

	Writer.Vec4(PlaneParams.Color1.R, PlaneParams.Color1.G, PlaneParams.Color1.B, 1.0f);
	Writer.Vec4(PlaneParams.Color2.R, PlaneParams.Color2.G, PlaneParams.Color2.B, 1.0f);
	Writer.Vec4(PlaneParams.Scale * PlaneParams.Frequency * PlaneParams.Roundness * 0.1f, PlaneParams.Frequency * ScaleRcp * 0.1f, PlaneParams.NoiseFactor, PlaneParams.NoiseThreshold);
	Writer.Vec4(PlaneParams.Brightness, PlaneParams.Scale * PlaneParams.Frequency * PlaneParams.Roundness * PlaneParams.Specular * 0.1f, PlaneParams.Roughness * ScaleRcp * 20.0f, PlaneParams.Roundness);
	Writer.Vec4(PlaneParams.LayerFrequency, PlaneParams.LayerRoundness, PlaneParams.Roughness * ScaleRcp * PlaneParams.LayerRoughness * 2.0f, 0.0f);
	Writer.Vec4(1.0f / PlaneParams.InnerRange, PlaneParams.InnerFrequency, 0.0f, 0.0f);
	Writer.Vec4(LayerBlendStart, LayerBlendEnd, 1.0f / LayerBlendRange, FarBlendStart);
	Writer.Vec4(0.0f, 0.0f, 0.0f, 0.0f);
	Writer.Vec4(0.0f, 0.0f, FarBlendEnd, 1.0f / FarBlendRange);
	Writer.Vec4(0.0f, PlaneParams.Flatness, 0.0f, 0.0f);

	mm::Vec3 Scroll = ScrollPos[bInSide ? 1 : 0];
	mm::Vec3 NoiseScroll = NoiseScrollPos[bInSide ? 1 : 0];
	mm::Vec3 LayerScroll = LayerScrollPos[bInSide ? 1 : 0];
	mm::Vec3 LayerNoiseScroll = LayerNoiseScrollPos[bInSide ? 1 : 0];
	mm::Vec3 FarScroll = FarScrollPos[bInSide ? 1 : 0];

	if (not bInSide or not bSideInvert)
	{
		Scroll.Z = -Scroll.Z;
		NoiseScroll.Z = -NoiseScroll.Z;
		LayerScroll.Z = -LayerScroll.Z;
		LayerNoiseScroll.Z = -LayerNoiseScroll.Z;
		FarScroll.Z = -FarScroll.Z;
	}

	Writer.Vec4(Scroll.X, Scroll.Y, Scroll.Z, 0.0f);
	Writer.Vec4(NoiseScroll.X, NoiseScroll.Y, NoiseScroll.Z, 0.0f);
	Writer.Vec4(LayerScroll.X, LayerScroll.Y, LayerScroll.Z, 0.0f);
	Writer.Vec4(LayerNoiseScroll.X, LayerNoiseScroll.Y, LayerNoiseScroll.Z, 0.0f);
	Writer.Vec4(FarScroll.X, FarScroll.Y, FarScroll.Z, 0.0f);
	Writer.Vec4(Params.SunColor.R, Params.SunColor.G, Params.SunColor.B, 1.0f);

	mm::Vec3 SunDir;

	if (bInSide)
	{
		SunDir = mm::Mat44::TransformDir(SideRotationMatrix, Params.SunDirection);
	}
	else
	{
		SunDir = Params.SunDirection;
	}

	Writer.Vec4(SunDir.X, SunDir.Y, SunDir.Z, 1.0f);

	if (bInSide)
	{
		float FadeStart = Params.PlaneSideFadeDistance * 0.75f;
		float FadeRange = Params.PlaneSideFadeDistance - FadeStart;

		Writer.Vec4(FadeStart, 1.0f / FadeRange, 0.0f, 0.0f);
	}
	else
	{
		Writer.Vec4(0.0f, 0.0f, 0.0f, 0.0f);
	}

	Writer.Vec4(PlaneParams.HolePos.X, PlaneHeight, PlaneParams.HolePos.Y, PlaneParams.HoleRadius);
	Writer.Vec4(PlaneParams.HoleFogColor.R, PlaneParams.HoleFogColor.G, PlaneParams.HoleFogColor.B, 0.0f);
	Writer.Vec4(PlaneParams.HoleFogDensity, 1.0f / PlaneParams.HoleFogRange, 0.0f, 0.0f);

	ColorUniformBlock[bInSide ? 1 : 0].Flush();
}

void cloud::PlaneManager::UpdateBlurUniform()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ReductionManager& ReductionManager = ObjManager.GetReductionManager();
	cloud::ObjParams& Params = ObjManager.GetParams();

	mm::Vec4 Offsets[2][5];
	int32 KernelRadius = 2;
	float Deviation = 0.999999f;
	int32 OffsetCount = KernelRadius * 2 + 1;
	float Width = ReductionManager.GetPlaneTarget()->GetWidth();
	float Height = ReductionManager.GetPlaneTarget()->GetHeight();
	float WidthOffset = 1.0f / (Width * Params.PlaneBlurWidth);
	float HeightOffset = 1.0f / (Height * Params.PlaneBlurHeight);
	float DeviationSqr2 = mm::Math::Sqr(Deviation) * 2.0f;
	float TotalStrength = 0.0f;

	for (int32 i = 0; i < OffsetCount; ++i)
	{
		float Strength = (1.0f / mm::Math::Sqrt(DeviationSqr2 * MM_PI)) * mm::Math::Exp(-mm::Math::Sqr(-KernelRadius + i) / DeviationSqr2);

		Offsets[0][i].X = 0.0;
		Offsets[0][i].Y = HeightOffset * (-KernelRadius + i);
		Offsets[0][i].Z = Strength;
		Offsets[0][i].W = 0.0f;
		Offsets[1][i].X = WidthOffset * (-KernelRadius + i);
		Offsets[1][i].Z = Strength;
		Offsets[1][i].W = 0.0f;
		Offsets[1][i].Y = 0.0f;

		TotalStrength += Strength;
	}

	for (int32 i = 0; i < OffsetCount; ++i)
	{
		Offsets[0][i].Z = (Offsets[0][i].Z / TotalStrength);
		Offsets[1][i].Z = (Offsets[1][i].Z / TotalStrength);
	}

	for (uint32 i = 0; i < 2; ++i)
	{
		grlib::BufferWriter Writer(BlurUniformBlock[i].GetBuffer());

		Writer.Vec4(1.0f / Width, 1.0f / Height, 0.0f, 0.0f);
		Writer.Vec4Array(Offsets[i]);

		BlurUniformBlock[i].Flush();
	}
}

void cloud::PlaneManager::RenderFirst()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ReductionManager& ReductionManager = ObjManager.GetReductionManager();
	const cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bPlaneEnable)
	{
		return;
	}

	if (Params.bPlaneSkipRender and Params.bPlaneSideSkipRender)
	{
		return;
	}

	GRL_DRAW_SCOPE("Plane first");

	ReductionManager.GetPlaneDepthTarget()->ClearColor(mm::Col4::Transparent.V);
	ReductionManager.GetPlaneBlurTarget()->ClearColor(mm::Col4::Transparent.V);
	ReductionManager.GetPlaneMaskTarget()->ClearColor(mm::Col4::Transparent.V);

	if (not Params.bPlaneSideSkipRender)
	{
		RenderBuffer(true);
		RenderBlur(true);
		RenderDepth(true);
	}

	if (not Params.bPlaneSkipRender)
	{
		RenderBuffer(false);
		RenderBlur(false);
		RenderDepth(false);
	}
}

void cloud::PlaneManager::RenderLast()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	const cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bPlaneEnable)
	{
		return;
	}

	if (Params.bPlaneSkipRender and Params.bPlaneSideSkipRender)
	{
		return;
	}

	GRL_DRAW_SCOPE("Plane last");

	if (not Params.bPlaneSideSkipRender)
	{
		RenderOutput(true);
	}

	if (not Params.bPlaneSkipRender)
	{
		RenderOutput(false);
	}
}

void cloud::PlaneManager::RenderOcclusion(bool bInSide)
{
	GRL_DRAW_SCOPE("Plane occlusion");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_DepthCheck);

	Shader->SetDeclarationByName("CLD_MDL_CALC", 2);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");

	ModelUniformBlock[bInSide ? 1 : 0].BindUniformBlock(ModelUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(cloud::VertexType_PlaneQuad);
}

void cloud::PlaneManager::RenderBuffer(bool bInSide)
{
	GRL_DRAW_SCOPE("Buffer");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::TextureManager& TextureManager = CloudManager.GetTextureManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();
	const cloud::PlaneParams& PlaneParams = bInSide ? Params.PlaneSide : Params.Plane;

	grlib::State::BarrierDepthStencilRead(Params.ShadowDepthTarget);

	uint32 BlendMode;

	if (bInSide or Params.bPlaneSideSkipRender)
	{
		BlendMode = 1;
	}
	else
	{
		BlendMode = 2;
	}

	grlib::ColorTarget* PlaneReadTarget = ReductionManager.GetPlaneTarget();
	grlib::ColorTarget* PlaneDepthReadTarget = ReductionManager.GetPlaneDepthTarget();
	grlib::ColorTarget* PlaneMaskReadTarget = ReductionManager.GetPlaneMaskTarget();

	if (BlendMode == 2)
	{
		PlaneReadTarget = ReductionManager.GetPlaneCopyTarget();
		PlaneDepthReadTarget = ReductionManager.GetPlaneDepthCopyTarget();
		PlaneMaskReadTarget = ReductionManager.GetPlaneMaskCopyTarget();

		grlib::State::CopyColorTarget(ReductionManager.GetPlaneTarget(), PlaneReadTarget);
		grlib::State::CopyColorTarget(ReductionManager.GetPlaneDepthTarget(), PlaneDepthReadTarget);
		grlib::State::CopyColorTarget(ReductionManager.GetPlaneMaskTarget(), PlaneMaskReadTarget);
	}

	grlib::ColorTarget* ColorTargets[] =
	{
		ReductionManager.GetPlaneTarget(),
		ReductionManager.GetPlaneDepthTarget(),
		ReductionManager.GetPlaneMaskTarget(),
	};
	grlib::DepthStencilTarget* DepthTarget = nullptr;

	if (not bInSide and Params.bInsidePlane and HoleSize == 0.0f)
	{
		grlib::State::SetDepthStateOff();
	}
	else
	{
		DepthTarget = ReductionManager.GetDepthTarget();

		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	}

	grlib::State::SetStencilStateOff();
	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), DepthTarget, true);
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Plane);

	uint32 HoleMode;

	if (bInSide)
	{
		HoleMode = 3;
	}
	else if (PlaneParams.HoleRadius >= 0.1f)
	{
		HoleMode = 2;
	}
	else
	{
		HoleMode = 1;
	}

	Shader->SetDeclarationByName("CLD_LV_NUM", PlaneParams.QualityLevel);
	Shader->SetDeclarationByName("HOLE_MODE", HoleMode);
	Shader->SetDeclarationByName("BLND_MODE", BlendMode);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 Volume1TexLocation = Program->GetTextureLocation("t3d");
	uint32 Volume2TexLocation = Program->GetTextureLocation("noisetex");
	uint32 NoiseTexLocation = Program->GetTextureLocation("texNoise");
	uint32 DepthTexLocation = Program->GetTextureLocation("zBufTex");
	uint32 PlaneBufferTexLocation = Program->GetTextureLocation("defTarTex");
	uint32 ShadowTexLocation = Program->GetTextureLocation("shwTex");
	uint32 PlaneMaskTexLocation = Program->GetTextureLocation("maskTex");
	uint32 PlaneDepthTexLocation = Program->GetTextureLocation("defTarZtex");

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(Volume1TexLocation);
	TextureManager.GetVolumeTexture(0)->BindTexture(Volume1TexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(Volume2TexLocation);
	TextureManager.GetVolumeTexture(1)->BindTexture(Volume2TexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(NoiseTexLocation);
	TextureManager.GetNoiseTexture()->BindTexture(NoiseTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DepthTexLocation);
	ReductionManager.GetDepthTarget()->BindTexture(DepthTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(PlaneBufferTexLocation);
	PlaneReadTarget->BindTexture(PlaneBufferTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(PlaneMaskTexLocation);
	PlaneMaskReadTarget->BindTexture(PlaneMaskTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(PlaneDepthTexLocation);
	PlaneDepthReadTarget->BindTexture(PlaneDepthTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_DepthCompare)->BindSampler(ShadowTexLocation);
	Params.ShadowDepthTarget->BindTexture(ShadowTexLocation);

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 ColorUniLocation = Program->GetUniformBlockLocation("U_COL");
	uint32 FogUniLocation = Program->GetUniformBlockLocation("U_FOG");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ModelUniformBlock[bInSide ? 1 : 0].BindUniformBlock(ModelUniLocation);
	ColorUniformBlock[bInSide ? 1 : 0].BindUniformBlock(ColorUniLocation);
	Params.FogUniformBlock.BindUniformBlock(FogUniLocation);

	cloud::VertexType VertexType = cloud::VertexType_PlaneQuad;

	if (bInSide)
	{
		ReductionManager.GetPlaneSideOcclusionQuery()->BindUniformBlock(CountUniLocation);
	}
	else
	{
		if (Params.bInsidePlane)
		{
			VertexType = cloud::VertexType_PlaneBox;
			ReductionManager.GetSkyOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}
		else
		{
			ReductionManager.GetPlaneOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}
	}

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(VertexType);

	grlib::State::BarrierColorRead(ColorTargets, mm::CountOf(ColorTargets));
}

void cloud::PlaneManager::RenderBlur(bool bInSide)
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	if (not Params.bPlaneBlur)
	{
		return;
	}

	GRL_DRAW_SCOPE("Blur");

	grlib::DepthStencilTarget* DepthTarget = nullptr;

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetStencilStateOff();

	if (not bInSide and Params.bInsidePlane and HoleSize == 0.0f)
	{
		grlib::State::SetDepthStateOff();
	}
	else
	{
		DepthTarget = ReductionManager.GetDepthTarget();

		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	}

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Blur);

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 InputTexLocation = Program->GetTextureLocation("tex");

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 PostUniLocation = Program->GetUniformBlockLocation("U_POST");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ModelUniformBlock[bInSide ? 1 : 0].BindUniformBlock(ModelUniLocation);

	cloud::VertexType VertexType = cloud::VertexType_PlaneQuadSides;

	if (bInSide)
	{
		ReductionManager.GetPlaneSideOcclusionQuery()->BindUniformBlock(CountUniLocation);
	}
	else
	{
		if (Params.bInsidePlane)
		{
			VertexType = cloud::VertexType_PlaneBox;
			ReductionManager.GetSkyOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}
		else
		{
			ReductionManager.GetPlaneOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}
	}

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();

	grlib::State::SetTargets(ReductionManager.GetPlaneBlurTarget(), DepthTarget, true);

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(InputTexLocation);
	ReductionManager.GetPlaneTarget()->BindTexture(InputTexLocation);
	BlurUniformBlock[0].BindUniformBlock(PostUniLocation);

	CloudManager.GetVertexManager().Draw(VertexType);

	grlib::State::BarrierColorRead(ReductionManager.GetPlaneBlurTarget());
	grlib::State::SetTargets(ReductionManager.GetPlaneTarget(), DepthTarget, true);

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(InputTexLocation);
	ReductionManager.GetPlaneBlurTarget()->BindTexture(InputTexLocation);
	BlurUniformBlock[1].BindUniformBlock(PostUniLocation);

	CloudManager.GetVertexManager().Draw(VertexType);

	grlib::State::BarrierColorRead(ReductionManager.GetPlaneTarget());
}

void cloud::PlaneManager::RenderDepth(bool bInSide)
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	if (not bInSide and Params.bInsidePlane)
	{
		return;
	}

	GRL_DRAW_SCOPE("Depth");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_PlaneDepth);

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 PlaneDepthTexLocation = Program->GetTextureLocation("zmdl");

	ShaderManager.GetSampler(cloud::SamplerType_PointClamp)->BindSampler(PlaneDepthTexLocation);
	ReductionManager.GetPlaneDepthTarget()->BindTexture(PlaneDepthTexLocation);

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ModelUniformBlock[bInSide ? 1 : 0].BindUniformBlock(ModelUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();

	if (bInSide)
	{
		ReductionManager.GetPlaneSideOcclusionQuery()->BindUniformBlock(CountUniLocation);

		grlib::State::SetDepthStencilTargetOnly(ReductionManager.GetDepthTarget(), true);

		CloudManager.GetVertexManager().Draw(cloud::VertexType_PlaneQuadSides);

		grlib::State::BarrierDepthStencilRead(ReductionManager.GetDepthTarget());
		grlib::State::SetDepthStencilTargetOnly(ReductionManager.GetDownDepthTarget(), true);

		CloudManager.GetVertexManager().Draw(cloud::VertexType_PlaneQuadSides);

		grlib::State::BarrierDepthStencilRead(ReductionManager.GetDownDepthTarget());
	}
	else
	{
		cloud::VertexType VertexType = cloud::VertexType_PlaneQuadSides;

		if (Params.bInsidePlane)
		{
			VertexType = cloud::VertexType_PlaneBox;
			ReductionManager.GetSkyOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}
		else
		{
			ReductionManager.GetPlaneOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}

		grlib::State::SetDepthStencilTargetOnly(ReductionManager.GetDownDepthTarget(), true);

		CloudManager.GetVertexManager().Draw(VertexType);

		grlib::State::BarrierDepthStencilRead(ReductionManager.GetDownDepthTarget());
	}
}

void cloud::PlaneManager::RenderOutput(bool bInSide)
{
	GRL_DRAW_SCOPE("Output");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::State::CopyColorTarget(Params.PackedDepthTarget, Params.PackedDepthCopyTarget);

	grlib::ColorTarget* ColorTargets[3];
	uint32 ColorTargetCount = 0;

	ColorTargets[ColorTargetCount++] = Params.ColorTarget;
	ColorTargets[ColorTargetCount++] = Params.PackedDepthTarget;

	if (bInSide)
	{
		ColorTargets[ColorTargetCount++] = Params.BloomTarget;
	}

	grlib::State::SetTargets(ColorTargets, ColorTargetCount, Params.DepthStencilTarget, true);
	grlib::State::SetColorWrite(true, true, true, false);
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilState(true, grlib::ComparisonFunc_NotEqual, 0x20, 0x20, 0x20, grlib::StencilOp_Replace, grlib::StencilOp_Keep, grlib::StencilOp_Keep);

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Output);

	Shader->SetDeclarationByName("OUT_MODE", bInSide ? 4 : 2);
	Shader->SetDeclarationByName("EARLY_Z_ON", 1);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 PlaneBufferTexLocation = Program->GetTextureLocation("base");
	uint32 PlaneDepthTexLocation = Program->GetTextureLocation("zmdl");
	uint32 MaskTexLocation = Program->GetTextureLocation("maskTex");
	uint32 DepthTexLocation = Program->GetTextureLocation("dept");

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(PlaneBufferTexLocation);
	ReductionManager.GetPlaneTarget()->BindTexture(PlaneBufferTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(PlaneDepthTexLocation);
	ReductionManager.GetPlaneDepthTarget()->BindTexture(PlaneDepthTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointClamp)->BindSampler(MaskTexLocation);
	ReductionManager.GetPlaneMaskTarget()->BindTexture(MaskTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DepthTexLocation);
	Params.PackedDepthCopyTarget->BindTexture(DepthTexLocation);

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 ColorUniLocation = Program->GetUniformBlockLocation("U_COL");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ModelUniformBlock[bInSide ? 1 : 0].BindUniformBlock(ModelUniLocation);
	ColorUniformBlock[bInSide ? 1 : 0].BindUniformBlock(ColorUniLocation);

	cloud::VertexType VertexType = cloud::VertexType_PlaneQuadSides;

	if (bInSide)
	{
		ReductionManager.GetPlaneSideOcclusionQuery()->BindUniformBlock(CountUniLocation);
	}
	else
	{
		if (Params.bInsidePlane)
		{
			VertexType = cloud::VertexType_PlaneBox;
			ReductionManager.GetSkyOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}
		else
		{
			ReductionManager.GetPlaneOcclusionQuery()->BindUniformBlock(CountUniLocation);
		}
	}

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(VertexType);

	grlib::State::SetColorWrite(true);
	grlib::State::BarrierColorRead(ColorTargets, ColorTargetCount);
	grlib::State::BarrierDepthStencilRead(Params.DepthStencilTarget);
}
