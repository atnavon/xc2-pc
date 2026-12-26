#pragma once

#include "cloud.h"

#include "grlib/Buffer2.h"

#include "ml/ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(cloud)

class ObjManager : public mm::NoCopy
{
public:
	ObjManager();
	~ObjManager();
	void Initialize();
	void Finalize();
	bool Update(const ml::DrDrawWorkInfo* InDrawWorkInfo);
	void UpdateParams(const ml::DrDrawWorkInfo* InDrawWorkInfo);
	void Render();
	cloud::ModelData* CreateModelData(const void* BinData);
	cloud::SkyManager& GetSkyManager();
	cloud::PlaneManager& GetPlaneManager();
	cloud::ModelManager& GetModelManager();
	cloud::ObjParams& GetParams();
	cloud::ReductionManager& GetReductionManager();
	bool IsRender() const;

private:
	mm::IntrusiveList<cloud::ModelData> ModelDataList;
	cloud::SkyManager* SkyManager = nullptr;
	cloud::PlaneManager* PlaneManager = nullptr;
	cloud::ModelManager* ModelManager = nullptr;
	cloud::ObjParams* Params = nullptr;
	cloud::ReductionManager* ReductionManager = nullptr;
};

struct SkyParams
{
	mm::Col3 Color1 = mm::Col3(0.5916f, 0.62375f, 0.68f);
	mm::Col3 Color2 = mm::Col3(0.121f, 0.15466f, 0.22f);
	uint32 QualityLevel = 2;
	float Height = 143.0f;
	float Curvature = 3.0f;
	float Roundness = 0.21f;
	float Roughness = 0.135f;
	float NoiseFactor = 3.224f;
	float NoiseThreshold = -0.03f;
	float ScrollRotation = 45.0f;
	float SideScrollSpeed = 0.75f;
	float UpScrollSpeed = 0.299f;
	mm::Vec3 DetailScrollSpeed = mm::Vec3(0.01f);
	float DetailFrequency = 7.314f;
	float DetailNoiseFactor = 2.389f;
	float DetailNoiseThreshold = -0.343f;
	uint16 DetailTargetSize = 128;
};

struct ModelParams
{
	mm::Col3 Color1 = mm::Col3(0.72f, 0.77f, 0.86f);
	mm::Col3 Color2 = mm::Col3(0.05f, 0.08f, 0.13f);
	float SideScrollSpeed = 0.15f;
	float UpScrollSpeed = 0.1f;
	float HeightFogRange = 4000.0f;
	float HeightFogDensity = 4.0f;
};

struct PlaneParams
{
	mm::Col3 Color1 = mm::Col3(0.72f, 0.77f, 0.86f);
	mm::Col3 Color2 = mm::Col3(0.05f, 0.09f, 0.13f);
	uint32 QualityLevel = 3;
	float SideScrollSpeed = 1.5f;
	float UpScrollSpeed = 3.0f;
	float ScrollRotation = 45.0f;
	float Scale = 1.0f;
	float Frequency = 0.128f;
	float Roughness = 2.5f;
	float Roundness = 6.25f;
	float NoiseFactor = 4.2f;
	float NoiseThreshold = -0.2f;
	float Flatness = 0.2f;
	float Brightness = 0.6f;
	float Specular = 0.7f;
	float InnerRange = 2.0f;
	float InnerFrequency = 8.0f;
	float LayerFrequency = 0.13f;
	float LayerRoughness = 1.6f;
	float LayerRoundness = 0.7f;
	float LayerStart = 4.0f;
	float LayerEnd = 130.0f;
	float LayerSideScrollSpeed = 0.6f;
	float LayerUpScrollSpeed = 0.6f;
	mm::Vec2 HolePos = mm::Vec2::Zero;
	float HoleRadius = 0.0f;
	mm::Col3 HoleFogColor = mm::Col3(0.1f);
	float HoleFogDensity = 100.0f;
	float HoleFogRange = 100.0f;
};

struct ObjParams
{
	const ml::DrDrawWorkInfo* DrawWorkInfo;
	mm::Mat44 InvViewMatrix;
	mm::Mat44 ViewMatrix;
	mm::Mat44 ViewRotationMatrix;
	mm::Mat44 ProjMatrix;
	mm::Mat44 InvProjMatrix;
	mm::Vec3 CameraPos;
	mm::Vec3 CameraDir;
	uint16 RenderWidth;
	uint16 RenderHeight;
	float AspectRatio;
	float Fov;
	float Near;
	float Far;
	mm::Col3 AmbientColor;
	mm::Col3 SunColor;
	mm::Vec3 SunDirection;
	float ShadowStrength;
	float ShadowDepthBias;
	mm::Mat44 ShadowMatrix;
	grlib::ColorTarget* ColorTarget;
	grlib::ColorTarget* PackedDepthTarget;
	grlib::ColorTarget* PackedDepthCopyTarget;
	grlib::ColorTarget* BloomTarget;
	grlib::DepthStencilTarget* DepthStencilTarget;
	grlib::DepthStencilTarget* DownDepthTarget;
	grlib::DepthStencilTarget* ShadowDepthTarget;
	cloud::SkyParams Sky;
	cloud::ModelParams Model;
	cloud::PlaneParams Plane;
	cloud::PlaneParams PlaneSide;
	float Speed = 1.0f;
	float PlaneHeight = -10.3f;
	float PlaneSideMin = -50.0f;
	float PlaneSideMax = 50.0f;
	float PlaneSideFadeDistance = 4000.0f;
	float ReductionWidthFactor = 0.25f;
	float ReductionHeightFactor = 0.5f;
	bool bPlaneBlur = false;
	float PlaneBlurWidth = 1.0f;
	float PlaneBlurHeight = 1.0f;
	bool bSkyEnable = false;
	bool bSkySkipRender = false;
	bool bModelEnable = false;
	bool bModelSkipRender = false;
	bool bPlaneEnable = false;
	bool bPlaneSkipRender = false;
	bool bPlaneSideEnable = false;
	bool bPlaneSideSkipRender = true;
	bool bInsidePlane = false;
	bool bHole = false;
	grlib::Buffer2 FogUniformBlock;
};

MM_NAMESPACE_END()
