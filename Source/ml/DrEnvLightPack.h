#pragma once

#include "ml.h"

#include "DrEnvAnim.h"
#include "DrEnvTime.h"

#include "mm/Bitmap.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrEnvLightPackFlag : uint8
{
	DrEnvLightPackFlag_Disabled,
	DrEnvLightPackFlag_Zone,
	DrEnvLightPackFlag_GroupEnable,
	DrEnvLightPackFlag_OffsetMatrix,
	DrEnvLightPackFlag_PendingReleaseEven,
	DrEnvLightPackFlag_PendingReleaseOdd,
	DrEnvLightPackFlag_COUNT,
};

MM_ENUM_BITMAP(DrEnvLightPackFlag, DrEnvLightPackFlags);

class DrEnvLightPack : public mm::NoCopy
{
public:
	explicit DrEnvLightPack(const void* InBinData, ml::DrManager* InDrawManager, ml::DrLightManager* InLightManager, ml::DrFogManager* InFogManager, uint8 InViewIndex);
	~DrEnvLightPack();
	void Initialize();
	void Finalize();
	void Update();
	void Release();
	void SetGroup(uint32 InGroup);
	void SetGroupEnable(bool bInEnable);
	void SetEnabled(bool bInEnable);
	void SetOffsetPos(const mm::Vec3& InPos);
	void SetOffsetMatrix(bool bInEnable, const mm::Mat44& InMatrix);
	bool IsZone() const;
	bool IsPendingRelease() const;
	void InitializeAmbientLight(ml::DrEnvLight& InLight, ml::DrLightObjAmbient* InLightObj);
	void InitializeDirectionalLight(ml::DrEnvLight& InLight, ml::DrLightObjDirectional* InLightObj);
	void InitializePointLight(ml::DrEnvLight& InLight, ml::DrLightObjPoint* InLightObj);
	void InitializeSpotLight(ml::DrEnvLight& InLight, ml::DrLightObjSpot* InLightObj);
	void InitializeFog(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog);
	void UpdateLights();
	void UpdateFogs();
	void UpdateLightOffsetMatrix();
	void UpdateLightOffsetPos();
	void UpdateLightTreeNode(const ml::bin::DrEnvLightTreeNode* InNode, const ml::DrCalcViewManager& InViewManager);
	void UpdateLight(uint32 InIndex, const ml::DrCalcViewManager& InViewManager);
	void UpdateFog(uint32 InIndex);
	bool CheckAmbientLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	bool CheckDirectionalLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	bool CheckPointLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	bool CheckSpotLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	bool UpdateAmbientLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	bool UpdateDirectionalLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	bool UpdatePointLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	bool UpdateSpotLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager);
	void UpdateFogGlobal(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog);

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrEnvLightPack);
	ml::DrManager* DrawManager = nullptr;
	ml::DrLightManager* LightManager = nullptr;
	ml::DrFogManager* FogManager = nullptr;
	uint8 ViewIndex = 0;
	ml::DrEnvLightPackFlags Flags;
	uint32 Group = 0;
	float Speed = 1.0f;
	float AnimationTimeMax = 0.0f;
	mm::Vec3 OffsetPos = mm::Vec3::Zero;
	mm::Mat44 OffsetMatrix = mm::Mat44::Identity;
	const ml::bin::DrEnvLightPackData* BinData = nullptr;
	const ml::bin::DrEnvLight* BinLights = nullptr;
	const ml::bin::DrEnvFog* BinFogs = nullptr;
	const ml::bin::DrEnvLightTreeNode* BinTreeNodes = nullptr;
	const ml::bin::DrEnvZoneGroup* BinZoneGroups = nullptr;
	ml::DrEnvTime Time;
	ml::DrEnvAnim Anim;
	ml::DrEnvLight* Lights = nullptr;
	uint32 LightCount = 0;
	uint32 AmbientLightCount = 0;
	uint32 DirectionalLightCount = 0;
	uint32 PointLightCount = 0;
	uint32 SpotLightCount = 0;
	uint32 FogCount = 0;
	uint32 ZoneId = 0;
	ml::DrLightObjAmbient* AmbientLights = nullptr;
	ml::DrLightObjDirectional* DirectionalLights = nullptr;
	ml::DrLightObjPoint* PointLights = nullptr;
	ml::DrLightObjSpot* SpotLights = nullptr;
	ml::DrFogObj* Fogs = nullptr;
	ml::DrCalcClipList* ClipList = nullptr;
	mm::Vec3 LocalCameraPos = mm::Vec3::Zero;
	mm::Vec3 ActiveOffsetPos = mm::Vec3::Zero;
	mm::Col3 AmbientColor = mm::Col3::Black;
	bool bAmbientColorSet = false;
	void* WorkBuffer = nullptr;
};

struct DrEnvLight
{
	const ml::bin::DrEnvLight* BinLight = nullptr;
	const ml::bin::DrEnvLightInstance* BinLightInstance = nullptr;
	ml::DrLightObj* LightObj = nullptr;
	float Intensity = 0.0f;
	uint32 Index = NO_INDEX;
};

MM_NAMESPACE_END()
