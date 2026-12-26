#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)

class Util : mm::NoInstance
{
public:
	static void SetDisp(gmk::Type InType, bool bInDisp);
	static void SetDispById(gmk::Type InType, uint32 InId, bool bInDisp);
	static void SetDispByIndex(uint32 InSetId, gmk::Type InType, uint32 InIndex, bool bInDisp);
	static void BindGameObj(GfObjHandle InGameObjHandle, gmk::Obj* InObj);
	static void UnbindGameObj(GfObjHandle InGameObjHandle);
	static gmk::Obj* GetBoundGameObj(GfObjHandle InGameObjHandle);
	static bool IsValidGameObj(GfObjHandle InGameObjHandle);
	static void DestroyGameObj(GfObjHandle InGameObjHandle);
	static void DisposeGameObj(GfObjHandle InGameObjHandle, float InFadeOutDuration);
	static void DisposeGameObjWithAttribute(GfObjHandle InGameObjHandle, GfAttribute InAttribute, float InFadeOutDuration);
	static bool CanDepopGameObj(GfObjHandle InGameObjHandle);
	static void SetGameObjDisp(GfObjHandle InGameObjHandle, bool bInDisp);
	static void SetGameObjAccess(GfObjHandle InGameObjHandle, bool bInEnable);
	static bool IsGameObjRender(GfObjHandle InGameObjHandle);
	static bool IsValidView(GfObjHandle InGameObjHandle);
	static bool IsEnemyHoming(GfObjHandle InGameObjHandle);
	static bool CanPopSquadMember(GfObjHandle InGameObjHandle);
	static void ApplyMapPartFade(uint32 InPartId, bool bInReset);
	static void ReqDrawHelpMessage(uint32 InTextId);
	static void SetOpenMainMenuEnable(bool bInEnable);
	static uint32 GetFieldSkillSettingId(gmk::Obj* InObj);
	static bool IsPointObstructed(const mm::Vec3& InPoint);
	static bool IsCameraExist();
	static mm::Vec3 GetCameraPos();
	static bool IsPlayerExist();
	static mm::Vec3 GetPlayerPos();
	static gmk::InterestPosType GetInterestPosType();
	static bool IsInterestPosExist();
	static mm::Vec3 GetInterestPos();
	static float GetMobPopDistanceSqr();
	static void ResetMobPopDistanceSqr();
	static bool AddFailedPopDistanceSqr(float InDistanceSqr);
	static bool HasEyeBlink(gmk::Obj* InObj);
	static bool IsNaviMeshExist(const mm::Vec3& InPos);
	static bool GetPositionYSnap(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRange);
	static bool GetPositionYSnap(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRange, const fw::ColiQueryParams& InQueryParams);
	static bool GetPositionRotationYSnap(mm::Vec3& OutPos, mm::Quat& OutRot, const mm::Vec3& InPos, float InRange);
	static bool GetPositionRotationYSnap(mm::Vec3& OutPos, mm::Quat& OutRot, const mm::Vec3& InPos, float InRange, const fw::ColiQueryParams& InQueryParams);
	static bool GetWaterHeight(float& OutHeight, const mm::Vec3& InPos, float InRange);
	static bool CheckPopPositionSafe(mm::Vec3& OutPosition, GfEnemyActType InActType, const mm::Vec3& InPosition, float InChestHeight);
	static bool CheckPopWaterHeight(GfEnemyActType InActType, const mm::Vec3& InPosition, float InChestHeight);
	static bool IsBattle();
	static void InitDistCond(gmk::DistCond& InCond, float InRadius);
	static void InitDistCond(gmk::DistHeightCond& InCond, float InRadius, float InHeight);
	static bool IsValidDistCond(const gmk::DistCond& InCond);
	static bool IsValidDistCond(const gmk::DistHeightCond& InCond);
	static bool CheckDistCond(const gmk::DistCond& InCond, const mm::Vec3& InPosition);
	static bool CheckDistCond(const gmk::DistHeightCond& InCond, const mm::Vec3& InPosition);
	static void InitScenarioCond(gmk::ScenarioCond& InCond, uint16 InScenarioMin, uint16 InScenarioMax);
	static bool IsValidScenarioCond(const gmk::ScenarioCond& InCond);
	static bool CheckScenarioCond(const gmk::ScenarioCond& InCond);
	static void InitQuestCond(gmk::QuestCond& InCond, uint16 InQuest, uint8 InQuestMin, uint8 InQuestMax);
	static bool IsValidQuestCond(const gmk::QuestCond& InCond);
	static bool CheckQuestCond(const gmk::QuestCond& InCond);
	static void InitGameCond(gmk::GameCond& InCond, uint16 InConditionId);
	static bool IsValidGameCond(const gmk::GameCond& InCond);
	static bool CheckGameCond(const gmk::GameCond& InCond);
	static void InitTimeCond(gmk::TimeCond& InCond, uint32 InTimeRangeMask);
	static bool IsValidTimeCond(const gmk::TimeCond& InCond);
	static bool CheckTimeCond(const gmk::TimeCond& InCond);
	static void InitWeatherCond(gmk::WeatherCond& InCond, uint32 InWeatherPresetMask);
	static bool IsValidWeatherCond(const gmk::WeatherCond& InCond);
	static bool CheckWeatherCond(const gmk::WeatherCond& InCond);
	static void InitInOutCond(gmk::InOutCond& InCond, bool bInIn, bool bInOut);
	static bool CheckInOutCond(const gmk::InOutCond& InCond);
	static void InitCloudCond(gmk::CloudCond& InCond, uint32 InCloudSeaType);
	static bool IsValidCloudCond(const gmk::CloudCond& InCond);
	static bool CheckCloudCond(const gmk::CloudCond& InCond);
	static void InitGimmickCond(gmk::GimmickCond& InCond, uint8 InType, uint16 InId);
	static bool IsValidGimmickCond(const gmk::GimmickCond& InCond);
	static bool CheckGimmickCond(const gmk::GimmickCond& InCond);
};

MM_NAMESPACE_END()
