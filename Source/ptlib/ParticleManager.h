#pragma once

#include "ptlib.h"

#include "mm/Counter.h"
#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ptlib)

struct CameraParams
{
	mm::Mat44 ViewMatrix;
	mm::Mat44 InvViewMatrix;
	mm::Mat44 ProjMatrix;
	mm::Mat44 ViewProjMatrix;
	mm::Mat44 BillboardMatrix;
	uint8 ViewIndex = 0;
};

struct EmitterAliveInfo
{
	uint32 Key = 0;
	const char* Name = nullptr;
	uint32 DeadType = NO_INDEX;
};

class ParticleManager : public mm::PtrSingleton<ptlib::ParticleManager>
{
public:
	static ptlib::ParticleManager* Create(const mm::MemHandle& InSysMemHandle, const mm::MemHandle& InResMemHandle);
	static void Destroy();

	ParticleManager();
	virtual ~ParticleManager() override;
	void Tail();
	void Begin();
	void End();
	void Update();
	void Draw(const ml::DrDrawWorkInfo* InDrawWorkInfo, bool bInBlurPass);
	void UpdatePause();
	void SetPause(bool bInEnable);
	void SetDisableCollision(bool bInDisable);
	void SetCategorySpeed(uint8 InCategory, float InSpeed);
	ptlib::bin::FxHeader* SearchEfb(void* InBinData, uint32 InSize);
	void ParseEfb(void* InBinData, uint32 InSize);
	void ParseEfb(ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader);
	void ParseEfbEffect(ptlib::bin::FxHeader* InBinHeader);
	void ParseEfbTexturePack(ptlib::bin::FxHeader* InBinHeader);
	void ParseEfbModelPack(ptlib::bin::FxHeader* InBinHeader);
	void FreeEfbEffect(void* InBinData);
	void FreeEfbPack(void* InBinData);
	void FreeAll();
	ml::DrMdoCtlObj* CreateModel(const void* InBinData, uint8 InViewIndex, uint8 InPriority);
	void DestroyModel(ml::DrMdoCtlObj* InModel);
	ml::DrLightObj* CreateLight(uint8 InViewIndex, bool bInSpot);
	void DestroyLight(ml::DrLightObj* InLight, uint8 InViewIndex, bool bInSpot);
	ptlib::MaterialTexture* ParseEfbTexture(uint32 InKey, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader, bool bInGlobal);
	void* ParseEfbModel(uint32 InKey, ptlib::bin::FxHeader* InBinHeader);
	void CreateEmitter(uint32 InKey, ptlib::bin::FxHeader* InBinHeader, const ptlib::EmitterParams* InParams);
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
	bool TestLineGround(mm::Vec3& OutPosition, mm::Vec3& OutNormal, const mm::Vec3& InLineStart, const mm::Vec3& InLineEnd);
	bool TestLineGroundColor(mm::Col4& OutColor, const mm::Vec3& InLineStart, const mm::Vec3& InLineEnd);
	void AddEmitterAlive(uint32 InKey, const char* InName = nullptr, uint32 InDeadType = NO_INDEX);
	bool IsEmitterAlive(uint32 InKey) const;
	uint32 GetDeadType(uint32 InKey) const;
	uint32 GetCreateKey();
	ml::DrMdoCtlGrp* GetGroupModel(uint8 InViewIndex) const;
	ptlib::CameraParams& GetCameraParams();
	bool IsPause() const;
	bool IsCollisionDisabled() const;

private:
	ptlib::CameraParams CameraParams;
	ptlib::bin::ModelData* BinModelData = nullptr;
	bool bPause = false;
	bool bPendingPause = false;
	bool bCollisionDisable = false;
	float PendingFrames[ml::RENDER_VIEW_MAX] = {};
	ml::DrMdoCtlGrp* GroupModels[ml::RENDER_VIEW_MAX] = {};
	mm::FixedCounter<uint32, 1, UINT32_MAX> KeyCounter;
	mm::InlineVector<ptlib::EmitterAliveInfo, 4000> EmitterAlive;
};

MM_NAMESPACE_END()
