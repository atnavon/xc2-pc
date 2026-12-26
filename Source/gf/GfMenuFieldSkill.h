#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "ai/Fsm.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfMenuFieldSkillBladeSkillInfo
{
	uint32 BladeId = 0;
	uint16 FieldSkillId = 0;
	uint8 FieldSkillLevel = 0;
};

struct GfMenuFieldSkillSkillInfo
{
	uint16 FieldSkillId = 0;
	uint16 FieldSkillLevel = 0;
};

struct GfMenuFieldSkillParams
{
	uint32 FieldSkillSettingId = 0;
	bool bFailed = false;
	bool bTotal = false;
	mm::InlineVector<GfMenuFieldSkillBladeSkillInfo, 30> BladeSkills;
	mm::InlineVector<GfMenuFieldSkillSkillInfo, 2> RequiredSkills;
};

struct GfMenuFieldSkillDispSkillInfo
{
	uint8 RequiredSkillIndex = 0;
	uint8 SkillLevel = 0;
	mm::Ref<GfMenuCallContext> CallContext;
};

enum GfMenuFieldSkillStateType : uint32
{
	GfMenuFieldSkillStateType_Idle,
	GfMenuFieldSkillStateType_Start,
	GfMenuFieldSkillStateType_DispInfo,
	GfMenuFieldSkillStateType_DispTotal,
	GfMenuFieldSkillStateType_Wait,
	GfMenuFieldSkillStateType_TotalNext,
	GfMenuFieldSkillStateType_DispResult,
	GfMenuFieldSkillStateType_Skip,
	GfMenuFieldSkillStateType_Quit,
	GfMenuFieldSkillStateType_COUNT,
};

class GfMenuFieldSkillStateBase : public ai::State<GfMenuFieldSkillStateBase, GfMenuFieldSkillStateType, GfMenuFieldSkill*, const fw::UpdateInfo&, void*>
{
};

class GfMenuFieldSkill : public GfSingleton<GfMenuFieldSkill>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Start(const GfMenuFieldSkillParams& InParams);
	static bool IsRunning();

	GfMenuFieldSkill();
	virtual ~GfMenuFieldSkill() override;

private:
	ai::Fsm<GfMenuFieldSkillStateBase> StateMachine;
	mm::Ref<GfMenuCallContext> SkipCallContext;
	mm::Ref<GfMenuCallContext> ResultCallContext;
	mm::Ref<GfMenuCallContext> TotalCallContext;
	GfMenuFieldSkillParams Params;
	bool bSkip = false;
	uint8 RequiredSkillIndex = NO_INDEX;
	float WaitRemaining = 0.0f;
	GfMenuFieldSkillStateType WaitStateType = {};
	mm::InlineVector<GfMenuFieldSkillDispSkillInfo, 3> DispSkillInfos;

	class StateIdle : public GfMenuFieldSkillStateBase
	{
	};

	class StateStart : public GfMenuFieldSkillStateBase
	{
		virtual void OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState) override;
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateDispInfo : public GfMenuFieldSkillStateBase
	{
		virtual void OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState) override;
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;

		bool bSkip = false;
	};

	class StateDispTotal : public GfMenuFieldSkillStateBase
	{
		virtual void OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState) override;
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateWait : public GfMenuFieldSkillStateBase
	{
		virtual void OnLeave(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InNextState) override;
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateTotalNext : public GfMenuFieldSkillStateBase
	{
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};

	class StateDispResult : public GfMenuFieldSkillStateBase
	{
		virtual void OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState) override;
		virtual void OnLeave(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InNextState) override;
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;

		float Elapsed = 0.0f;
		bool bWaitTerm = false;
	};

	class StateSkip : public GfMenuFieldSkillStateBase
	{
		virtual void OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState) override;
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;

		float WaitRemaining = 0.0f;
	};

	class StateQuit : public GfMenuFieldSkillStateBase
	{
		virtual void OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState) override;
		virtual void OnLeave(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InNextState) override;
		virtual void OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext) override;
	};
};

MM_NAMESPACE_END()
