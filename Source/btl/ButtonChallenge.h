#pragma once

#include "btl.h"

#include "mm/Counter.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(btl)

enum ButtonChallengeType : uint8
{
	ButtonChallengeType_None,
	ButtonChallengeType_Arts,
	ButtonChallengeType_ChainAttack,
	ButtonChallengeType_Enemy,
	ButtonChallengeType_FutureView,
};

enum ButtonChallengeMode : uint8
{
	ButtonChallengeMode_None,
	ButtonChallengeMode_Single,
	ButtonChallengeMode_Sequence,
};

struct ButtonChallengeParams
{
	btl::ButtonChallengeType Type = btl::ButtonChallengeType_None;
	btl::ButtonChallengeMode Mode = btl::ButtonChallengeMode_None;
	uint16 Id = 0;
	uint8 Priority = 0;
	GfArtsType ArtsType = GfArtsType_None;
	bool bWeaponJustDistance = false;
	btl::CharacterHandle CharacterHandle;
	btl::CharacterHandle TargetCharacterHandle;
};

class ButtonChallenge : public mm::PtrSingleton<btl::ButtonChallenge>
{
public:
	static btl::ButtonChallengeHandle Start(const btl::ButtonChallengeParams& InParams);
	static void Cancel(btl::ButtonChallengeHandle InHandle);
	static void ProgressSeparately();
	static void AutoSuccessTimingCallback(btl::ButtonChallengeHandle InHandle);
	static bool IsProc();
	static bool IsEnemyChallengeSuccess();
	static bool IsEnemyChallengeProc();

	ButtonChallenge();
	virtual ~ButtonChallenge() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void DeleteSlow();
	void ResultProc(uint32 InResultId, bool bInNarrator);
	void CancelProc();
	void EndProc();
	void FinalizeProc();

private:
	btl::ButtonChallengeHandle ActiveHandle;
	mm::FixedCounter<uint32, 1, UINT32_MAX> HandleCounter;
	bool bOpen = false;
	bool bResult = false;
	bool bAutoSuccess = false;
	bool bEnemyChallengeSuccess = false;
	uint8 ExcellentChainCount = 0;
	btl::SlowHandle SlowHandle;
	btl::ButtonChallengeParams Params;
	mm::Ref<GfMenuCallContext> MenuCallContext;
	mm::Ref<GfMenuCallContext> CancelMenuCallContext;
};

MM_NAMESPACE_END()
