#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

enum KizunaGaugeFlag : uint8
{
	KizunaGaugeFlag_Max,
	KizunaGaugeFlag_NowMax,
	KizunaGaugeFlag_NowMin,
	KizunaGaugeFlag_LockAdd,
	KizunaGaugeFlag_Lock,
	KizunaGaugeFlag_NoFluctuateUp,
	KizunaGaugeFlag_NoFluctuateDown,
	KizunaGaugeFlag_COUNT,
};

MM_ENUM_BITMAP(KizunaGaugeFlag, KizunaGaugeFlags);

enum KizunaGaugeFluctuateType : uint8
{
	KizunaGaugeFluctuateType_None,
	KizunaGaugeFluctuateType_Up,
	KizunaGaugeFluctuateType_Down,
	KizunaGaugeFluctuateType_Recover,
};

class KizunaGaugeData
{
public:
	KizunaGaugeData();
	~KizunaGaugeData();
	void Initialize(uint32 InKizunaBaseId);
	void UpdateBuddy(float InDeltaTime, uint32 InTrustRank, bool bInKizunaLink);
	void UpdateReserve(float InDeltaTime);
	void Update();
	void SetLockAdd(bool bInEnable);
	void SetLock(bool bInEnable);
	void SetNoFluctuateUp();
	void SetNoFluctuateDown();
	void ResetElapsed();
	void ResetGauge(uint32 InGroupIndex, bool bInPouchBuff);
	void ResetTimingFlag();
	void SetKizunaMax(uint32 InMax);
	void SetGauge(float InValue);
	void AddGauge(float InValue, bool bInRev);
	void SetGaugeMax();
	void SetStage(uint32 InStage, float InRate);
	uint32 GetKizunaStage(float* OutAlpha = nullptr);
	float GetGauge() const;
	bool IsNowMax() const;
	bool IsNowMin() const;
	bool IsMax() const;

private:
	btl::KizunaGaugeFlags Flags;
	uint8 BaseId = 0;
	uint8 Stage = btl::KIZUNA_STAGE_MAX + 1;
	btl::KizunaGaugeFluctuateType GaugeFluctuateType = btl::KizunaGaugeFluctuateType_None;
	uint16 GaugeMax = 0;
	float GaugeValue = 0.0f;
	float GaugeAccum = -1.0f;
	float StageAlpha = 0.0f;
	float ElapsedTime = 0.0f;
};

MM_NAMESPACE_END()
