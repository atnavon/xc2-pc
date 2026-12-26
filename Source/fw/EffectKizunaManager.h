#pragma once

#include "fw.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

inline constexpr uint32 KIZUNA_LINK_MAX = 8;
inline constexpr uint32 KIZUNA_POINT_MAX = 20;

enum EffectKizunaLoadState : uint8
{
	EffectKizunaLoadState_None,
	EffectKizunaLoadState_WaitLoad,
	EffectKizunaLoadState_Setup,
	EffectKizunaLoadState_Done,
};

struct EffectKizunaResourceInfo
{
	fw::EffectPack* Pack = nullptr;
};

struct EffectKizunaLinkParams
{
	float WaveSpeed;
	float WavePower;
	float WaveInterval;
	float TilingU;
	float TilingV;
	float ScrollU;
	float ScrollV;
	float Bloom;
	mm::Col4b Color1;
	mm::Col4b Color2;
	fw::CommonResource* Resource = nullptr;
	grlib::Texture* Texture = nullptr;
};

struct EffectKizunaLink
{
	mm::Vec3 Points[KIZUNA_POINT_MAX];
	mm::Vec3 PrevPoints[KIZUNA_POINT_MAX];
	mm::Vec3 Velocity[KIZUNA_POINT_MAX];
	mm::Vec3 StartPoint = mm::Vec3::Zero;
	mm::Vec3 EndPoint = mm::Vec3::Zero;
	mm::Vec2 Scroll = mm::Vec2::Zero;
	float GravityScale = 0.005f;
	float Elapsed = 0.0f;
	float FadeElapsed = 0.0f;
	bool bActive = false;
	bool bDisp = false;
	bool bReset = false;
	const fw::EffectKizunaLinkParams* Params = nullptr;
};

class EffectKizunaManager : public mm::PtrSingleton<fw::EffectKizunaManager>
{
public:
	EffectKizunaManager();
	virtual ~EffectKizunaManager() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateResourceLoad();
	void UpdateDraw();
	void DestroyResources();
	void SetPause(bool bInEnable);
	fw::EffectHandle Create();
	void Destroy(fw::EffectHandle InHandle);
	void Update(fw::EffectHandle InHandle, const mm::Vec3& InStartPos, const mm::Vec3& InEndPos, uint32 InStage);
	void UpdateLink(fw::EffectKizunaLink& InLink, float InDeltaFrame);
	bool IsResourceLoaded() const;

private:
	fw::EffectKizunaLoadState LoadState = fw::EffectKizunaLoadState_None;
	fw::EffectKizunaLink Links[KIZUNA_LINK_MAX];
	mm::InlineVector<fw::EffectKizunaLinkParams, 16> ParamTable;
	bool bPause = false;
};

MM_NAMESPACE_END()
