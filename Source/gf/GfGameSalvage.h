#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfObjListener.h"

#include "ai/Fsm.h"

MM_NAMESPACE(gf)

enum GfSalvageAnimationType : uint8
{
	GfSalvageAnimationType_Idle,
	GfSalvageAnimationType_DiveStart,
	GfSalvageAnimationType_DiveSuccess,
	GfSalvageAnimationType_DiveGreatSuccess,
	GfSalvageAnimationType_DiveFailure,
	GfSalvageAnimationType_Climb0,
	GfSalvageAnimationType_Climb1,
	GfSalvageAnimationType_Climb2,
	GfSalvageAnimationType_Climb3,
	GfSalvageAnimationType_Climb4,
	GfSalvageAnimationType_Climb5,
};

enum GfSalvageVoiceType : uint8
{
	GfSalvageVoiceType_Start,
	GfSalvageVoiceType_StartSkill,
	GfSalvageVoiceType_ButtonChallengeSuccess1,
	GfSalvageVoiceType_ButtonChallengeSuccess2,
	GfSalvageVoiceType_DiveSuccess,
	GfSalvageVoiceType_DiveGreatSuccess,
	GfSalvageVoiceType_DiveFailure,
};

enum GfGameSalvageSeId : uint32
{
	GfGameSalvageSeId_DiveGreatSuccess = 601,
	GfGameSalvageSeId_DiveSuccess = 602,
	GfGameSalvageSeId_DiveFailure = 603,
	GfGameSalvageSeId_Dive = 604,
	GfGameSalvageSeId_Climb0 = 605,
	GfGameSalvageSeId_Climb1 = 606,
	GfGameSalvageSeId_Climb2 = 607,
	GfGameSalvageSeId_Climb3 = 608,
	GfGameSalvageSeId_Climb4 = 609,
	GfGameSalvageSeId_Climb5 = 610,
};

enum GfGameSalvageConfigId : uint32
{
	GfGameSalvageConfigId_ScoreGood = 1,
	GfGameSalvageConfigId_ScoreExcellent = 2,
	GfGameSalvageConfigId_TreasureMultipleFactor = 4,
	GfGameSalvageConfigId_CollectMultipleFactor = 5,
	GfGameSalvageConfigId_EnemyMultipleFactor = 6,
	GfGameSalvageConfigId_TreasureSkillFactor = 7,
	GfGameSalvageConfigId_CollectSkillFactor = 8,
	GfGameSalvageConfigId_EnemySkillFactor = 9,
	GfGameSalvageConfigId_CollectScoreFactor = 12,
	GfGameSalvageConfigId_TreasureScoreFactor = 13,
	GfGameSalvageConfigId_EnemyScoreFactor = 14,
};

enum GfSalvageStateType : uint32
{
	GfSalvageStateType_Wait,
	GfSalvageStateType_TreasureBoxCheck,
	GfSalvageStateType_ErrorMessage,
	GfSalvageStateType_ItemSelect,
	GfSalvageStateType_SetupFadeOut,
	GfSalvageStateType_Load,
	GfSalvageStateType_SetupFadeIn,
	GfSalvageStateType_SkillCheck,
	GfSalvageStateType_VoiceStart,
	GfSalvageStateType_DiveStart,
	GfSalvageStateType_DiveWait,
	GfSalvageStateType_DiveEnd,
	GfSalvageStateType_DiveFadeOut,
	GfSalvageStateType_DiveFadeWait,
	GfSalvageStateType_DiveFadeIn,
	GfSalvageStateType_ClimbStart,
	GfSalvageStateType_Result,
	GfSalvageStateType_ResultUI,
	GfSalvageStateType_PartyFormationDelay,
	GfSalvageStateType_CamWait,
	GfSalvageStateType_Finish,
	GfSalvageStateType_COUNT,
};

class GfSalvageStateBase : public ai::State<GfSalvageStateBase, GfSalvageStateType, GfGameSalvage*, const fw::UpdateInfo&, void*>
{
};

class GfGameSalvage : public GfSingleton<GfGameSalvage>, public IGfObjListener
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void StartSalvage(GfObjHandle InObjHandle);
	static void CancelSalvage();
	static bool IsStateWait();

	GfGameSalvage();
	virtual ~GfGameSalvage() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	void CreateModel();
	void DestroyModel();
	void SetModelTransform(const mm::Vec3& InPosition, float InRotation);
	void CreateCameraDiveStart(const mm::Vec3& InPosition, float InRotation);
	void CreateCameraDive(GfSalvageAnimationType InType, const mm::Vec3& InPosition, float InRotation);
	void CreateCameraClimb(GfSalvageAnimationType InType, const mm::Vec3& InPosition, float InRotation);
	void CreateCameraCut(const mm::Vec3& InPosition, float InRotation);
	void DestroyCameraDiveStart();
	void DestroyCameraDive();
	void DestroyCameraClimb();
	void DestroyCameraCut();
	void PlayCameraDiveStart();
	void PlayCameraDive();
	void PlayCameraClimb();
	void PlayCameraCut();
	void PlayAnimation(GfSalvageAnimationType InType);
	void PlayClimbReady();
	void PlayClimb();
	void PlayVoice(GfSalvageVoiceType InType);
	void PlaySe(GfGameSalvageSeId InId);
	void PlayDiveVibration();
	void PlayWire(float InShootDuration, float InWaitDuration, float InPullDuration);
	void CalcClimb();
	void ExecRaffle(const gmk::SalvageRaffleParams& InParams);
	void ExecPop();
	void AddSalvagerPoints(uint32 InCount);
	void ApplyPartyFormation();
	void SetPartyDisp(bool bInDisp);
	void SetPartyNpcMove(bool bInEnable);
	bool GetEventOriginPosRot(mm::Vec3& OutPos, float& OutRot) const;
	bool GetEventTreasureBoxPosRot(mm::Vec3& OutPos, float& OutRot) const;
	uint32 GetButtonChallengeId(uint32 InIndex) const;
	uint32 GetResultTreasureBoxCount() const;
	uint32 GetResultTreasureBoxRank() const;
	uint32 GetResultEnemyRank() const;
	GfObjHandle GetDriverObjHandle() const;
	gmk::ObjSalvage* GetGmkObj() const;
	GfComAsm* GetAsmComponent() const;
	GfComBehaviorSalvage* GetBehaviorComponent() const;
	bool IsValidModel() const;
	bool IsTreasureBoxExist() const;
	bool IsCameraDive() const;
	bool IsCameraClimbEnd() const;
	bool IsCameraCutEnd() const;
	bool IsAnimationEnd() const;
	bool IsVoiceEnd() const;
	bool IsChaseKikuInSuperbia() const;

private:
	static constexpr uint32 BUTTON_CHALLENGE_COUNT = 3;

	ai::Fsm<GfSalvageStateBase> StateMachine;
	GfObjHandle SalvageObjHandle;
	GfVoiceHandle VoiceHandle;
	uint32 SalvageItemId = 0;
	uint32 SkillLevel = 0;
	uint32 ButtonChallengeScore = 0.0f;
	GfSalvageAnimationType ClimbAnimationType = {};
	uint32 ClimbVoiceIndex = 0;
	fw::PadVibration DiveVibration = {};
	GfEventModelSalvage* DriverModel = nullptr;
	mm::Ref<GfGimmickCamera> CameraDiveStart;
	mm::Ref<GfGimmickCamera> CameraDive;
	mm::Ref<GfGimmickCamera> CameraClimb;
	mm::Ref<GfGimmickCamera> CameraCut;

	class StateWait : public GfSalvageStateBase
	{
	};

	class StateTreasureBoxCheck : public GfSalvageStateBase
	{
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateErrorMessage : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		GfMenuCallContext* CallContext = nullptr;
	};

	class StateItemSelect : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		GfMenuCallContext* CallContext = nullptr;
	};

	class StateSetupFadeOut : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
	};

	class StateLoad : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateSetupFadeIn : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
	};

	class StateSkillCheck : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateVoiceStart : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateDiveStart : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
		void OnActionCallback();

		uint32 ButtonChallengePerfectCount = 0;
		uint32 ButtonChallengeStep = 0;
		uint32 ButtonChallengeId = 0;
		uint32 ButtonChallengeIds[BUTTON_CHALLENGE_COUNT] = {};
		GfMenuCallContext* ButtonChallengeCallContexts[BUTTON_CHALLENGE_COUNT] = {};
	};

	class StateDiveWait : public GfSalvageStateBase
	{
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateDiveEnd : public GfSalvageStateBase
	{
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateDiveFadeOut : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
	};

	class StateDiveFadeWait : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
	};

	class StateDiveFadeIn : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
	};

	class StateDiveClimbStart : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
		void OnActionCallback();

		GfSalvageAnimationType ClimbAnimationType = {};
		uint8 ClimbActionCount = 0;
	};

	class StateResult : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
		bool bResultVibration = false;
	};

	class StateResultUI : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		GfMenuCallContext* CallContext = nullptr;
	};

	class StatePartyFormationDelay : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
	};

	class StateCamWait : public GfSalvageStateBase
	{
		virtual void OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;

		uint64 StartClock = 0;
	};

	class StateFinish : public GfSalvageStateBase
	{
		virtual void OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState) override;
		virtual void OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};
};

MM_NAMESPACE_END()
