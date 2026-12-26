#pragma once

#include "btl.h"

#include "KizunaGaugeData.h"

MM_NAMESPACE(btl)

enum GroupBladeFlag : uint8
{
	GroupBladeFlag_Player,
	GroupBladeFlag_FightComboOpportunity,
	GroupBladeFlag_ElementalComboOpportunity,
	GroupBladeFlag_Active,
	GroupBladeFlag_COUNT,
};

MM_ENUM_BITMAP(GroupBladeFlag, GroupBladeFlags);

class GroupBladeData : public mm::NoCopy
{
public:
	GroupBladeData();
	~GroupBladeData();
	void Initialize(uint32 InId, uint32 InDriverId, uint32 InGroupIndex);
	void Finalize();
	void ResetElapsed();
	void InitializeCoolTime(float InStartRatio);
	void ProgressCoolTime(float InDeltaTime);
	void FinishCoolTime();
	void SyncHomuraData(const btl::GroupBladeData& InSource);
	void SetFightComboOpportunity(bool bInEnable);
	void SetElementalComboOpportunity(bool bInEnable);
	btl::KizunaGaugeData& GetKizunaGauge();
	uint32 GetBladeId() const;
	uint32 GetTrustRank() const;
	bool IsActive() const;
	bool IsPlayer() const;
	bool IsCoolTimeEnd() const;
	bool IsFightComboOpportunity() const;
	bool IsElementalComboOpportunity() const;
	float GetCoolTimeRatio() const;

private:
	btl::GroupBladeFlags Flags;
	float CoolElapsed = 0.0f;
	float CoolTime = 0.0f;
	uint16 BladeId = 0;
	btl::KizunaGaugeData KizunaGauge;
};

MM_NAMESPACE_END()
