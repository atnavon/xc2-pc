#pragma once

#include "fw.h"

#include "Manager.h"

#include "ml/IDrDrawCallback.h"

#include "mm/HashMap.h"
#include "mm/InlineVector.h"
#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

#include "ptlib/ForceManager.h"

MM_NAMESPACE(fw)

enum EffectCategory : uint8
{
	EffectCategory_None,
	EffectCategory_Field,
	EffectCategory_Event,
	EffectCategory_COUNT,
};

struct EffectParams
{
	mm::Mat44 Matrix = mm::Mat44::Identity;
	mm::Col4 Color = mm::Col4::White;
	float Scale = 1.0f;
	float Speed = -1.0f;
	float FadeInStart = -1.0f;
	float FadeInEnd = -1.0f;
	float FadeOutStart = -1.0f;
	float FadeOutEnd = -1.0f;
	float OcclusionQueryRadius = -1.0f;
	float WeaponTrailTime = 0.0f;
	float WeaponTrailScale = 0.0f;
	bool bDisp = true;
	uint8 Category = NO_INDEX;
	uint8 Priority = 0;
	uint8 BurstInterval = 0;
	uint8 TessLevel = 0;
	uint8 Importance = 0;
	uint8 WeaponTrailIndex = 0;
	uint8 SoftMode = NO_INDEX;
	bool bCoverMap = false;
};

inline constexpr uint32 COMMAND_MAX = 1024;
inline constexpr uint32 COMMAND_HIGHPRIO_MAX = COMMAND_MAX + 128;

enum EffectCommandType : uint32
{
	EffectCommandType_Pause,
	EffectCommandType_Create,
	EffectCommandType_CreateWithParams,
	EffectCommandType_SetMatrix,
	EffectCommandType_SetPosition,
	EffectCommandType_SetScale,
	EffectCommandType_SetParams,
	EffectCommandType_SetCaster,
	EffectCommandType_SetColor,
	EffectCommandType_SetAlpha,
	EffectCommandType_SetViewIndex,
	EffectCommandType_SetDisp,
	EffectCommandType_SetSpeed,
	EffectCommandType_SetCategory,
	EffectCommandType_Skip,
	EffectCommandType_Destroy,
	EffectCommandType_Register,
	EffectCommandType_Free,
	EffectCommandType_RegisterPack,
	EffectCommandType_FreePack,
};

struct EffectCommand
{
	fw::EffectCommandType Type;
	uint32 Key;
	union
	{
		struct
		{
			bool bEnable;
		} Pause;
		struct
		{
			void* Data;
			uint32 Size;
		} Register;
		struct
		{
			void* Data;
		} Free;
		struct
		{
			void* Data;
			fw::EffectParams Params;
		} Create;
		struct
		{
			mm::Mat44 Matrix;
		} SetMatrix;
		struct
		{
			mm::Vec3 Position;
		} SetPosition;
		struct
		{
			float Scale;
		} SetScale;
		struct
		{
			ptlib::ICasterCallback* Callback;
			const char* DefaultPointName;
			float Scale;
		} SetCaster;
		struct
		{
			fw::EffectParams Params;
		} SetParams;
		struct
		{
			uint8 ViewIndex;
		} SetViewIndex;
		struct
		{
			bool bDisp;
		} SetDisp;
		struct
		{
			mm::Col4 Color;
		} SetColor;
		struct
		{
			float Alpha;
		} SetAlpha;
		struct
		{
			float Speed;
		} SetSpeed;
		struct
		{
			uint8 Category;
		} SetCategory;
		struct
		{
			uint32 Frame;
		} Skip;
		struct
		{
			uint32 DeadHint;
			ptlib::ICasterCallback* CasterCallback;
		} Destroy;
	};

	EffectCommand()
	{
	}
};

struct EffectCommandBuffer
{
	fw::EffectCommand Commands[COMMAND_HIGHPRIO_MAX];
	uint32 CommandCount = 0;
};

enum EffectResourceLoadState : uint8
{
	EffectResourceLoadState_None,
	EffectResourceLoadState_WaitLoad,
	EffectResourceLoadState_Setup,
	EffectResourceLoadState_Wait1,
	EffectResourceLoadState_Wait2,
	EffectResourceLoadState_ExtRequest,
	EffectResourceLoadState_ExtWaitLoad,
	EffectResourceLoadState_ExtSetup,
	EffectResourceLoadState_Done,
};

struct EffectResourceInfo
{
	fw::CommonResource* Resource = nullptr;
	fw::EffectPack* Pack = nullptr;
};

struct EffectResVolumeFade
{
	DirectX::XMFLOAT3 Colors[5];
	DirectX::XMFLOAT3 Scale;
	DirectX::XMFLOAT3 Center;
	float BlendRatios[5];
	float KeepRatios[5];
	float Alphas[5];
	float Distance;
	float Directivity;
	uint32 TextureIndex;
	float KeyFrameTimes[fw::VOLUME_FADE_KEY_FRAME_MAX];
	float KeyFrameRatios[fw::VOLUME_FADE_KEY_FRAME_MAX];
};

struct EffectResParticleMesh
{
	float EmitInterval;
	float ParticleLifeTime;
	float EmitSpeed;
	float MoveSpeed;
	uint32 EmitParticleMax;
	DirectX::XMFLOAT3 Color;
	float Damping;
	float EmitSpread;
	float EmitInheritVelocityFactor;
	float ParticleSize;
};

struct EffectResRimBloomKeyFrame
{
	float Time;
	float Value;
	float SlopeIn;
	float SlopeOut;
};

struct EffectResRimBloomCurve
{
	char Name[16];
	uint32 KeyFrameCount;
};

struct EffectResRimBloom
{
	DirectX::XMFLOAT3 Color;
	float Power;
	float BlackRatio;
	float Emissive;
	float LoopStart;
	float LoopEnd;
};

class EffectManager : public fw::Manager, public mm::PtrSingleton<fw::EffectManager>, public ml::IDrDrawCallback
{
public:
	static mm::Str128 GetAgnosticPath(const char* InPath);

	explicit EffectManager(uint32 InCapacity, ml::Scene* InScene);
	virtual ~EffectManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	virtual void IDrDrawCallback_Begin() override;
	virtual void IDrDrawCallback_End() override;
	virtual void IDrDrawCallback_Update(const ml::DrDrawWorkInfo* InDrawWorkInfo) override;
	virtual void IDrDrawCallback_RenderAlpha(const ml::DrDrawWorkInfo* InDrawWorkInfo) override;
	virtual void IDrDrawCallback_RenderBlur(const ml::DrDrawWorkInfo* InDrawWorkInfo) override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateLayer(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void PostUpdateLayer(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void Tail(const fw::UpdateInfo& InUpdateInfo);
	void UpdateResourceLoad();
	void UpdateCamera(const ml::DrDrawWorkInfo* InDrawWorkInfo);
	void UpdateCommands();
	void AddCommand(const fw::EffectCommand& InCommand, bool bInHighPriority);
	void SetMasterPause(bool bInEnable);
	void SetDisableCollision(bool bInDisable);
	void AddForce(const ptlib::AddForceParam* InParams);
	void AddCaster(fw::EffectCaster* InCaster);
	void RemoveCaster(fw::EffectCaster* InCaster);
	void ChangeLayerCaster(fw::EffectCaster* InCaster, uint8 InPrevLayerIndex, uint32 InNewLayerIndex);
	void AddPack(fw::EffectPack* InPack);
	void RemovePack(fw::EffectPack* InPack);
	fw::EffectPack* GetPack(const char* InName);
	void AddData(fw::EffectData* InData);
	void RemoveData(fw::EffectData* InData);
	fw::EffectData* FindData(const char* InName);
	fw::EffectData* SearchData(const char* InName);
	void* SearchBinData(const char* InName, fw::EffectPack* InPack);
	fw::EffectHandle CreateEfb(void* InBinData);
	fw::EffectHandle CreateEfb(void* InBinData, const fw::EffectParams& InParams);
	fw::EffectHandle Create(const char* InName, fw::EffectPack* InPack = nullptr);
	fw::EffectHandle Create(const char* InName, const fw::EffectParams& InParams, fw::EffectPack* InPack = nullptr);
	void Remove(fw::EffectHandle InHandle);
	void Dead(fw::EffectHandle InHandle);
	void Kill(fw::EffectHandle InHandle);
	void FadeOut(fw::EffectHandle InHandle, uint32 InDuration);
	void Skip(fw::EffectHandle InHandle, uint32 InFrame);
	void SetCaster(fw::EffectHandle InHandle, fw::EffectCaster* InCaster, float InScale);
	void SetParams(fw::EffectHandle InHandle, const fw::EffectParams& InParams);
	void SetMatrix(fw::EffectHandle InHandle, const mm::Mat44& InMatrix);
	void SetPosition(fw::EffectHandle InHandle, const mm::Vec3& InPosition);
	void SetScale(fw::EffectHandle InHandle, float InScale);
	void SetCategory(fw::EffectHandle InHandle, fw::EffectCategory InCategory);
	void SetViewIndex(fw::EffectHandle InHandle, uint8 InViewIndex);
	void SetColor(fw::EffectHandle InHandle, const mm::Col4& InColor);
	void SetAlpha(fw::EffectHandle InHandle, float InAlpha);
	void SetDisp(fw::EffectHandle InHandle, bool bInEnable);
	void SetSpeed(fw::EffectHandle InHandle, float InSpeed);
	bool IsAlive(fw::EffectHandle InHandle);
	uint32 GetDeadType(fw::EffectHandle InHandle);
	void SetCategorySpeed(fw::EffectCategory InCategory, float InSpeed);
	void DestroyResources();
	bool IsResourceLoaded() const;
	bool IsLoop(void* InBinData) const;
	bool IsCamAxis(void* InBinData) const;
	mm::MemHandle GetSysMem() const;
	mm::MemHandle GetResMem() const;
	float GetGlobalSpeed() const;
	const fw::EffectResVolumeFade* GetVolumeFadeEffectInfo(uint32 InId) const;
	bool GetVolumeFadeParams(uint32 InId, ml::DrMdoVolumeFadeParams& OutParams) const;
	bool GetParticleMeshParams(uint32 InId, ml::DrMdoParticleMeshParams& OutParams) const;
	bool GetRimBloomParams(uint32 InId, float& OutDuration, float& OutLoopStart, float& OutLoopEnd, mm::Col3& OutColor);
	bool GetRimBloomValue(uint32 InId, uint32 InIndex, float InTime, float& OutValue);
	bool GetAfterImageParams(uint32 InStartId, uint32 InEndId, ml::DrMdoAfterImageParams& OutParams) const;

private:
	mm::MemHandle MemHandle;
	mm::MemHandle SysMemHandle;
	mm::MemHandle ResMemHandle;
	ml::Scene* Scene = nullptr;
	float GlobalSpeed = 1.0f;
	float GlobalSpeed_Dbl[2];
	float CategorySpeeds[fw::EffectCategory_COUNT];
	float CategorySpeeds_Dbl[2][fw::EffectCategory_COUNT];
	bool bMasterPause = false;
	fw::EffectResourceLoadState LoadState = fw::EffectResourceLoadState_None;
	mm::HashMap<const char*, fw::EffectPack*> Packs;
	mm::HashMap<const char*, fw::EffectData*> Datas;
	mm::IntrusiveList<fw::EffectCaster> Casters[fw::LAYER_MAX];
	mm::InlineVector<fw::EffectResourceInfo, 16> CommonResourceInfos;
	mm::InlineVector<fw::EffectResourceInfo, 32> ParticleMeshResourceInfos;
	const fw::EffectResParticleMesh* ParticleMeshParams[32] = {};
	mm::InlineVector<fw::EffectResourceInfo, 64> RimBloomResourceInfos;
	const fw::EffectResRimBloom* RimBloomParams[64] = {};
	float RimBloomDurations[64] = {};
	const fw::EffectResRimBloomCurve* RimBloomCurves[64][3] = {};
	mm::InlineVector<fw::EffectResourceInfo, 32> VolumeFadeResourceInfos;
	const fw::EffectResVolumeFade* VolumeFadeParams[32] = {};
	fw::EffectCommandBuffer CommandBuffer_Dbl[2];
	mm::InlineVector<ptlib::AddForceParam, 8> AddForceParams;
	uint8 ClearFrameCounter = 0;
	uint8 BufferIndex = 0;
	fw::EffectMapManager* MapManager = nullptr;
	fw::EffectKizunaManager* KizunaManager = nullptr;
};

MM_NAMESPACE_END()
