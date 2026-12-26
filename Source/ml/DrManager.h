#pragma once

#include "ml.h"

#include "DrDrawWorkInfo.h"
#include "IDrDrawCallback.h"

#include "cloud/Manager.h"

#include "grlib/Debug.h"

#include "mm/Bitmap.h"
#include "mm/Counter.h"
#include "mm/InlineVector.h"
#include "mm/Lock.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

static constexpr float PACKED_DEPTH_SMALL = (1.0f / 8.0f);
static constexpr float PACKED_DEPTH_MEDIUM = (255.0f / 8.0f);
static constexpr float PACKED_DEPTH_LARGE = (255.0f * 255.0f / 8.0f);
static constexpr float PACKED_DEPTH_MAX = PACKED_DEPTH_SMALL + PACKED_DEPTH_MEDIUM + PACKED_DEPTH_LARGE;

enum DrStencilFlags : uint8
{
	DrStencilFlag_None = 0x0,
	DrStencilFlag_Solid = 0x1,
	DrStencilFlag_Motion = 0x2,
	DrStencilFlag_FaceDetail = 0x4,
	DrStencilFlag_AmbientOcclusion = 0x8,
	DrStencilFlag_Mpf = 0x10,
	DrStencilFlag_LodBlend = 0x20,
	DrStencilFlag_Emissive = 0x40,
	DrStencilFlag_Bloom = 0x80,
};

enum DrViewResizeState : uint32
{
	DrViewResizeState_None,
	DrViewResizeState_Even,
	DrViewResizeState_Odd,
	DrViewResizeState_Both,
};

enum DrRenderViewFlag : uint8
{
	DrRenderViewFlag_Active,
	DrRenderViewFlag_Overlay,
	DrRenderViewFlag_OffscreenAlpha,
	DrRenderViewFlag_New,
	DrRenderViewFlag_COUNT,
};

MM_ENUM_BITMAP(DrRenderViewFlag, DrRenderViewFlags);

struct DrRenderView
{
	uint16 OutputWidth = 0;
	uint16 OutputHeight = 0;
	uint16 RenderWidth = 0;
	uint16 RenderHeight = 0;
	uint32 PixelCount = 0;
	uint8 ViewIndex = 0;
	ml::DrRenderViewFlags Flags;
	ml::DrViewResizeState ResizeState = ml::DrViewResizeState_None;
	float LodBias = 0.0f;
	mm::Vec2 RenderScale = mm::Vec2::One;
	mm::Col4 ClearColor = mm::Col4::Black;
	bool bClear = false;
	bool bHDR = false;
	bool bUpscale = false;
	uint32 Handle = 0;
};

struct DrMovieTextureParams
{
	grlib::Texture* Texture = nullptr;
	bool bLinear = false;
};

struct DrCaptureParams
{
	grlib::ColorTarget* ColorTarget = nullptr;
	uint32 Width = 0;
	uint32 Height = 0;
	bool bFinal = false;
};

struct DrRenderViewParams
{
	uint8 ViewIndex = 0;
	uint32 Width = 0;
	uint32 Height = 0;
	bool bOffscreenAlpha = false;
	bool bOverlay = false;
	bool bClear = false;
	mm::Col4 ClearColor = mm::Col4::Black;
	uint32 Handle = 0;
};

enum DrUpscaleMethod : uint8
{
	DrUpscaleMethod_TAA,
	DrUpscaleMethod_DLSS,
	DrUpscaleMethod_FSR,
};

struct DrUpscaleParams
{
	ml::DrUpscaleMethod Method = ml::DrUpscaleMethod_TAA;
	uint32 Quality = 5;
};

struct DrHDRParams
{
	bool bEnable = false;
	bool bAuto = true;
	float PaperWhite = 0.0f;
	float PeakLuminance = 0.0f;
	float HighlightScale = 1.0f;
};

enum DrQualityLevel : uint8
{
	DrQualityLevel_Default,
	DrQualityLevel_Low,
	DrQualityLevel_Medium,
	DrQualityLevel_High,
	DrQualityLevel_Ultra,
};

struct DrQualityParams
{
	ml::DrQualityLevel Shadow = ml::DrQualityLevel_Default;
	ml::DrQualityLevel Reflection = ml::DrQualityLevel_Default;
	ml::DrQualityLevel PostProcessing = ml::DrQualityLevel_Default;
	ml::DrQualityLevel Environment = ml::DrQualityLevel_Default;
	ml::DrQualityLevel Cloud = ml::DrQualityLevel_Default;
};

struct DrCallbackParams
{
	ml::IDrDrawCallback* Object = nullptr;
	int8 Priority = 0;
};

class DrManager : public mm::PtrSingleton<ml::DrManager>
{
public:
	explicit DrManager(ml::Scene* InScene);
	virtual ~DrManager() override;
	mm::Lock& GetLock();
	ml::Scene& GetScene();
	mm::MemHandle GetClassMem();
	mm::MemHandle GetSysMem();
	mm::MemHandle GetWorkMem();
	mm::MemHandle GetDataMem();
	mm::MemHandle GetStreamMem();
	mm::MemHandle GetGxWorkMem();
	void Begin();
	void End();
	void Update();
	void Render();
	void Tail();
	void BeginSetup();
	void SetActiveView(uint8 InViewIndex);
	void AddView(uint8 InViewIndex);
	void RemoveView(uint8 InViewIndex);
	const ml::DrRenderView& GetView(uint8 InViewIndex = NO_INDEX) const;
	ml::DrDrawWorkInfo& GetWorkInfo(uint8 InViewIndex = NO_INDEX);
	ml::DrPostParams& GetPostParams(uint8 InViewIndex = NO_INDEX) const;
	ml::DrIniManager& GetIniManager() const;
	ml::DrAPCache& GetAPCache() const;
	ml::DrLightManager& GetLightManager(uint8 InViewIndex = NO_INDEX) const;
	ml::DrFogManager& GetFogManager(uint8 InViewIndex = NO_INDEX) const;
	ml::DrEnvManager& GetEnvManager(uint8 InViewIndex = NO_INDEX) const;
	ml::DrGlobalIBLManager& GetGlobalIBLManager(uint8 InViewIndex = NO_INDEX) const;
	ml::DrCalcManager& GetCalcManager(uint8 InViewIndex = NO_INDEX) const;
	ml::DrShdManager& GetShaderManager() const;
	ml::DrFilterLutManager& GetFilterLutManager() const;
	ml::DrMdoManager& GetModelManager() const;
	ml::DrPixelManager& GetPixelManager() const;
	ml::DrStreamingManager& GetStreamingManager() const;
	cloud::Manager& GetCloudManager() const;
	void SetViewRenderSkip(uint8 InViewIndex, bool bInEnable);
	bool IsViewRenderSkip(uint8 InViewIndex) const;
	void SetOutputView(uint8 InViewIndex);
	bool IsOutputView(uint8 InViewIndex) const;
	bool IsDisplayView(uint8 InViewIndex) const;
	void UpdateView(uint8 InViewIndex);
	void UpdateViewOffScreen(uint8 InViewIndex);
	void RenderView(uint8 InViewIndex);
	void RenderOcclusion(bool bInFullResDepth);
	void RenderScene();
	void RenderCapture(bool bInFinal);
	void RenderBlurCallback();
	void RegisterCallback(ml::IDrDrawCallback* InCallback, int8 InPriority);
	void UnregisterCallback(ml::IDrDrawCallback* InCallback);
	uint32 AddRenderView(const ml::DrRenderViewParams& InParams);
	void RemoveRenderView(uint8 InViewIndex);
	bool IsRenderViewReady(uint8 InViewIndex, uint32 InHandle);
	grlib::ColorTarget* GetRenderViewColorTarget(uint8 InViewIndex) const;
	void SetMovieTexture(uint32 InIndex, const ml::DrMovieTextureParams& InParams);
	void ClearMovieTexture(uint32 InIndex);
	void StartCapture(const ml::DrCaptureParams& InParams);
	void TakeScreenshot();
	void SetPersistImage(bool bInEnable);
	void SetHidePartId(uint16 InId, bool bInEnable);
	void SetSpeed(float InSpeed);
	void SetDayTime(float InTime);
	void SetAutoResetScene(bool bInEnable);
	void SetLockViewer(bool bInEnable);
	void SetCameraLight(bool bInEnable);
	void SetGamma(float InGamma);
	void SetUpscaleParams(const ml::DrUpscaleParams& InParams);
	void ApplyUpscaleParams(ml::DrPostParams& OutPostParams, const ml::DrUpscaleParams& InParams);
	void SetHDRParams(const ml::DrHDRParams& InParams);
	void ApplyHDRParams(const ml::DrHDRParams& InParams);
	void SetQualityParams(const ml::DrQualityParams& InParams);
	void ApplyQualityParams(ml::DrPostParams& OutPostParams, const ml::DrQualityParams& InParams);
	void SetStreamingRead();
	void SetSeamRead();
	void SetSeamActive();
	void SetShadowCacheRender();
	void SetGlobalWind(const mm::Vec3& InPower);
	void SetDebugPause(bool bInEnable);
	void SetDebugRenderMode(ml::DrDebugRenderMode InMode);
	uint8 GetActiveViewIndex() const;
	ml::DrDebugRenderMode GetDebugRenderMode() const;
	bool IsAutoResetScene() const;
	bool IsLockViewer() const;
	bool IsCameraLight() const;
	uint32 GetSeparateDepthPrepassSampleCount(uint8 InViewIndex) const;
	uint32 GetAnisotropyMax() const;
	float GetGamma() const;
	ml::DrUpscaleParams GetUpscaleParams() const;
	ml::DrHDRParams GetHDRParams() const;
	ml::DrMdoSeamReadLevel GetSeamReadLevel() const;
	float GetDayTime() const;
	float GetSpeed() const;
	bool IsStreamingRead() const;
	bool IsSeamRead() const;
	bool IsSeamActive() const;
	bool IsShadowCacheRender() const;
	void SetSkipModelHighResTextures(bool bInEnable);
	bool IsSkipModelHighResTextures();
	void SetSkipSeamHighResTextures(bool bInEnable);
	bool IsSeamSkipHighResTextures() const;
	void SetSeamPreload(bool bInEnable);
	void SetSeamPreloadPos(const mm::Vec3& InPos);
	bool IsSeamPreload() const;
	mm::Vec3 GetSeamPreloadPos() const;
	float GetSeamBaseChunkReadDistance() const;
	float GetSeamBaseChunkPartRadius() const;
	float GetSeamBaseChunkLodPartRadius() const;
	float GetSeamBaseForcedDepthPrepassDistance() const;
	float GetSeamInstForcedDepthPrepassDistance() const;
	float GetSeamLowChunkReadDistance() const;
	uint32 GetSeamFileReadPriority() const;
	bool IsSeparateDepthPrepassEnabled() const;
	bool IsStaticIBL() const;
	bool IsIBLSkip() const;
	bool IsPartIdHide(uint16 InId) const;
	const ml::DrMovieTextureParams& GetMovieTextureParams(uint32 InIndex) const;
	const mm::Vec3& GetGlobalWind() const;

private:
	static constexpr uint32 MOVIE_TEXTURE_MAX = 4;

	mm::MemHandle MemHandle;
	mm::MemHandle SysMemHandle;
	mm::MemHandle ClassMemHandle;
	mm::MemHandle WorkMemHandle;
	mm::MemHandle StreamMemHandle;
	mm::MemHandle DataMemHandle;
	mm::MemHandle GxWorkMemHandle;
	ml::Scene* Scene = nullptr;
	float Speed = 1.0f;
	float DayTime = 0.0f;
	float Gamma = 2.2f;
	float PendingDayTime_Dbl[2] = { 0.0f, 0.0f };
	ml::DrMdoSeamReadLevel SeamReadLevel;
	uint8 ActiveViewIndex = NO_INDEX;
	ml::DrRenderView* ActiveView = nullptr;
	ml::DrLightManager* ActiveLightManager = nullptr;
	ml::DrFogManager* ActiveFogManager = nullptr;
	ml::DrEnvManager* ActiveEnvManager = nullptr;
	ml::DrGlobalIBLManager* ActiveGlobalIBLManager = nullptr;
	ml::DrCalcManager* ActiveCalcManager = nullptr;
	ml::DrIniManager* IniManager = nullptr;
	ml::DrAPCache* APCache = nullptr;
	ml::DrShdManager* ShaderManager = nullptr;
	ml::DrFilterLutManager* FilterLutManager = nullptr;
	ml::DrMdoManager* ModelManager = nullptr;
	ml::DrPixelManager* PixelManager = nullptr;
	ml::DrStreamingManager* StreamingManager = nullptr;
	cloud::Manager* CloudManager = nullptr;
	mm::Lock CallbackLock;
	mm::InlineVector<ml::DrCallbackParams, 16> Callbacks;
	mm::InlineVector<ml::DrCallbackParams, 16> PendingAddCallbacks_Dbl[2];
	ml::DrDrawWorkInfo DrawWorkInfo[RENDER_VIEW_MAX];
	mm::Bitmap32 PartIdHideBitmap;
	uint8 ViewSkipRenderBitmap = 0;
	uint8 PendingAddViewSkipRenderBitmap_Dbl[2] = {};
	uint8 PendingRemoveViewSkipRenderBitmap_Dbl[2] = {};
	uint8 OutputViewIndex = 0;
	uint8 PendingOutputViewIndex = NO_INDEX;
	ml::DrDebugRenderMode DebugRenderMode = ml::DrDebugRenderMode(0);
	ml::DrRenderView Views[RENDER_VIEW_MAX];
	ml::DrLightManager* LightManagers[RENDER_VIEW_MAX] = {};
	ml::DrFogManager* FogManagers[RENDER_VIEW_MAX] = {};
	ml::DrEnvManager* EnvManagers[RENDER_VIEW_MAX] = {};
	ml::DrGlobalIBLManager* GlobalIBLManagers[RENDER_VIEW_MAX] = {};
	ml::DrCalcManager* CalcManagers[RENDER_VIEW_MAX] = {};
	ml::DrPostParams* PostParams[RENDER_VIEW_MAX] = {};
	bool bStreamingRead_Dbl[2] = {};
	bool bSeamActive_Dbl[2] = {};
	bool bSeamRead_Dbl[2] = {};
	bool bShadowCacheRender_Dbl[2] = {};
	uint32 PendingMovieTextureBitmap_Dbl[2] = {};
	ml::DrMovieTextureParams PendingMovieTextureParams_Dbl[MOVIE_TEXTURE_MAX][2];
	ml::DrMovieTextureParams MovieTextureParams[MOVIE_TEXTURE_MAX];
	ml::DrCaptureParams PendingCaptureParams_Dbl[2];
	bool bPendingCaptures_Dbl[2] = {};
	bool bPendingScreenshots_Dbl[2] = {};
	uint32 PendingPersistImage_Dbl[2] = {};
	ml::DrUpscaleParams PendingUpscaleParams_Dbl[2];
	bool bPendingUpscaleParams_Dbl[2] = {};
	ml::DrHDRParams PendingHDRParams_Dbl[2];
	bool bPendingHDRParams_Dbl[2] = {};
	ml::DrQualityParams PendingQualityParams_Dbl[2];
	bool bPendingQualityParams_Dbl[2] = {};
	mm::InlineVector<ml::DrRenderViewParams, RENDER_VIEW_MAX> PendingAddRenderViewParams_Dbl[2];
	mm::InlineVector<uint8, RENDER_VIEW_MAX> PendingRemoveRenderViewIndices_Dbl[2] = {};
	mm::FixedCounter<uint32, 1, UINT32_MAX> RenderViewHandleCounter;
	uint32 ReadyRenderViewHandles_Dbl[RENDER_VIEW_MAX][2] = {};
	grlib::ColorTarget* RenderViewColorTargets_Dbl[RENDER_VIEW_MAX][2] = {};
	mm::Vec3 GlobalWind_Dbl[2] = {};
	bool bDebugPause = false;
	bool bAutoResetScene = false;
	bool bLockViewer = false;
	bool bCameraLight = true;
	bool bStaticIBL = false;
	bool bSeamPreload = false;
	bool bSkipModelHighResTextures = false;
	bool bSkipSeamHighResTextures = false;
	mm::Vec3 SeamPreloadPos = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
