#pragma once

#include "gf.h"

#include "GfPcAgent.h"
#include "GfPcAiAgentBattle.h"
#include "GfPcAiAgentField.h"

MM_NAMESPACE(gf)

enum GfPcAiAgentFlag : uint8
{
	GfPcAiAgentFlag_Field,
	GfPcAiAgentFlag_Battle,
	GfPcAiAgentFlag_COUNT,
};

MM_ENUM_BITMAP(GfPcAiAgentFlag, GfPcAiAgentFlags);

class GfPcAiAgent : public GfPcAgent
{
public:
	MM_RTTI_CHILD(GfPcAiAgent, GfPcAgent);

	GfPcAiAgent();
	virtual ~GfPcAiAgent() override;
	virtual void Setup(GfComPropertyPc* InPropertyComponent) override;
	virtual void Cleanup(GfComPropertyPc* InPropertyComponent) override;
	virtual void Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo) override;
	virtual bool TestFieldAi() const override;
	virtual void SetFieldAi(GfComPropertyPc* InPropertyComponent, bool bInEnable) override;
	virtual bool TestBattleAi() const override;
	virtual void SetBattleAi(GfComPropertyPc* InPropertyComponent, bool bInEnable) override;
	virtual bool ReceiveMessage(GfComPropertyPc* InPropertyComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
	const ai::BehaviorTree* GetBehaviorTree() const;
	const void* GetFieldParams(uint32 InIndex) const;

private:
	GfPcAiAgentFlags Flags;
	GfPcAiAgentField Field;
	GfPcAiAgentBattle Battle;
};

MM_NAMESPACE_END()
