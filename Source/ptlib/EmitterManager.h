#pragma once

#include "ptlib.h"

#include "mm/InlineArray.h"
#include "mm/InlineBitmap.h"
#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ptlib)

struct EmitterData
{
	MM_INTRUSIVE_LIST_OBJ(ptlib::EmitterData);
	ptlib::bin::FxHeader* BinHeader;
};

struct KizunaLinkParams
{
	mm::Vec3 Points[ptlib::KIZUNA_POINT_MAX];
	float ScrollU = 0.0f;
	float ScrollV = 0.0f;
	float TilingU = 0.0f;
	float TilingV = 0.0f;
	float Bloom = 0.0f;
	mm::Col4b Color1;
	mm::Col4b Color2;
	uint8 FadeIndex = 0;
	bool bDisp = false;
	grlib::Texture* Texture = nullptr;
};

struct KizunaLink
{
	ptlib::RenderStreamKizuna* RenderStream = nullptr;
	ptlib::KizunaLinkParams Params;
};

class EmitterManager : public mm::PtrSingleton<ptlib::EmitterManager>
{
public:
	static ptlib::EmitterManager* Create();
	static void Destroy();

	EmitterManager();
	virtual ~EmitterManager() override;
	void Initialize();
	void Update(uint32 InKey, float InDeltaFrame, bool bInSkip);
	void UpdateEmitterList(mm::InlineVector<ptlib::Emitter*, ptlib::EMITTER_MAX>& OutEmittersToUpdate, mm::InlineVector<ptlib::Emitter*, ptlib::EMITTER_MAX>& OutEmittersToFree, const ptlib::CameraParams& InCameraParams, uint32 InKey, float InDeltaFrame, bool bInSkip);
	void UpdateRenderList();
	void Tail();
	void SetCategorySpeed(uint8 InCategory, float InSpeed);
	float GetCategorySpeed(uint8 InCategory) const;
	void FreeAll();
	void FreePack(ptlib::bin::FxHeader* InBinHeader);
	void Free(ptlib::bin::FxHeader* InBinHeader, bool bInUnlink);
	void Link(ptlib::bin::FxHeader* InBinHeader);
	void Unlink(ptlib::bin::FxHeader* InBinHeader);
	void FreeResources(ptlib::bin::FxHeader* InBinHeader);
	ptlib::bin::FxHeader* Search(const char* InName, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader);
	ptlib::Emitter* GetFreeEmitter();
	void AddFreeEmitter(ptlib::Emitter* InEmitter);
	ptlib::Particle* GetFreeParticle();
	void AddFreeParticle(ptlib::Particle* InParticle, bool bInFront);
	void RemoveActiveEmitter(ptlib::Emitter* InEmitter);
	ptlib::Emitter* CreateEmitter(ptlib::bin::FxHeader* InBinHeader, ptlib::bin::EmitterGroup* InBinGroup, uint32 InKey, ptlib::Particle* InParentParticle, uint32 InBatchIndex, const ptlib::EmitterParams* InParams, float InDeltaFrame, bool bInNewFrame);
	void DestroyEmitter(uint32 InKey, uint32 InDeadHint);
	void DestroyCaster(ptlib::ICasterCallback* InCallback, uint32 InDeadHint);
	void SetEmitterCaster(uint32 InKey, ptlib::ICasterCallback* InCallback, const char* InDefaultPointName, float InScale);
	void SetEmitterParams(uint32 InKey, const ptlib::EmitterParams& InParams);
	void SetEmitterMatrix(uint32 InKey, const mm::Mat44& InMatrix);
	void SetEmitterPosition(uint32 InKey, const mm::Vec3& InPosition);
	void SetEmitterScale(uint32 InKey, float InScale);
	void SetEmitterViewIndex(uint32 InKey, uint8 InViewIndex);
	void SetEmitterDisp(uint32 InKey, bool bInEnable);
	void SetEmitterColor(uint32 InKey, const mm::Col4& InColor);
	void SetEmitterAlpha(uint32 InKey, float InAlpha);
	void SetEmitterSpeed(uint32 InKey, float InSpeed);
	void SetEmitterCategory(uint32 InKey, uint8 InCategory);
	void SetEmitterSkip(uint32 InKey, uint32 InFrame);
	void SetKizunaLinkParams(uint32 InIndex, const ptlib::KizunaLinkParams& InParams);
	const mm::IntrusiveList<ptlib::Emitter>& GetActiveEmitters() const;
	ptlib::Emitter* GetRenderListHead() const;
	ptlib::KizunaLink* GetKizunaLinks() const;

private:
	uint32 RandSeed = 0;
	float CategorySpeeds[ptlib::CATEGORY_MAX] = {};
	ptlib::Emitter* RenderListHead = nullptr;
	mm::IntrusiveList<ptlib::Emitter> ActiveEmitters;
	mm::IntrusiveList<ptlib::Emitter> FreeEmitters;
	mm::IntrusiveList<ptlib::Particle> FreeParticles;
	mm::IntrusiveList<ptlib::EmitterData> ActiveEmitterData;
	mm::IntrusiveList<ptlib::EmitterData> FreeEmitterData;
	ptlib::RenderStreamEmitter* EmitterStreams = nullptr;
	ptlib::RenderStreamKizuna* KizunaStreams = nullptr;
	ptlib::KizunaLink* KizunaLinks = nullptr;
	ptlib::KizunaLinkParams* PendingKizunaLinkParams = nullptr;
	mm::InlineBitmap<ptlib::KIZUNA_MAX> PendingKizunaLinkBitmap;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
