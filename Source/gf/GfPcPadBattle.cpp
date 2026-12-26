#include "GfPcPadBattle.h"

#include "GfComPropertyPc.h"

#include "btl/BattleChallengeManager.h"
#include "btl/BattleGlobal.h"

GfPcPadBattle::GfPcPadBattle()
{
}

GfPcPadBattle::~GfPcPadBattle()
{
}

void GfPcPadBattle::Bind()
{
	PadRelay.Bind(GfPadResource_Battle, GfMem_Program);
	PadRelay.BindAction("btl_start", this, &GfPcPadBattle::ActionStart);
	PadRelay.BindAction("btl_end", this, &GfPcPadBattle::ActionEnd);
	PadRelay.BindAction("art_01", this, &GfPcPadBattle::ActionArt1);
	PadRelay.BindAction("art_02", this, &GfPcPadBattle::ActionArt2);
	PadRelay.BindAction("art_03", this, &GfPcPadBattle::ActionArt3);
	PadRelay.BindAction("blade_change_00", this, &GfPcPadBattle::ActionBladeChange1);
	PadRelay.BindAction("blade_change_01", this, &GfPcPadBattle::ActionBladeChange2);
	PadRelay.BindAction("blade_change_02", this, &GfPcPadBattle::ActionBladeChange3);
	PadRelay.BindAction("kakusei", this, &GfPcPadBattle::ActionKakusei);
	PadRelay.BindAction("request_permit_01", this, &GfPcPadBattle::ActionRequestPermit1);
	PadRelay.BindAction("request_permit_02", this, &GfPcPadBattle::ActionRequestPermit2);
	PadRelay.BindAction("sp_attack", this, &GfPcPadBattle::ActionSpAttack);
	PadRelay.BindAction("chain_attack", this, &GfPcPadBattle::ActionChainAttack);
	PadRelay.BindAction("battle_rescue", this, &GfPcPadBattle::ActionRescue);
	PadRelay.BindAction("change_camera_mode", this, &GfPcPadBattle::ActionChangeCameraMode);
	PadRelay.BindAction("tactics", this, &GfPcPadBattle::ActionOrderRally);
	PadRelay.BindAction("auto_switch", this, &GfPcPadBattle::ActionSwitchAuto);
	PadRelay.BindAction("mind_eye", this, &GfPcPadBattle::ActionMindEye);
	PadRelay.BindAction("spskill", this, &GfPcPadBattle::ActionOCG);
	PadRelay.BindAxis("move_front", this, &GfPcPadBattle::AxisMoveFront);
	PadRelay.BindAxis("move_side", this, &GfPcPadBattle::AxisMoveSide);

	PadRelayTarget.Bind(GfPadResource_Target, GfMem_Program);
	PadRelayTarget.BindAction("select_right", this, &GfPcPadBattle::ActionChangeTargetR);
	PadRelayTarget.BindAction("select_left", this, &GfPcPadBattle::ActionChangeTargetL);
}

void GfPcPadBattle::Unbind()
{
	PadRelay.Unbind();
	PadRelayTarget.Unbind();
}

void GfPcPadBattle::Update(GfComPropertyPc* InPropertyComponent)
{
	PropertyComponent = InPropertyComponent;
	PadRelay.Update();
	PadRelayTarget.Update();
	PropertyComponent = nullptr;
}

void GfPcPadBattle::SetInput(GfPcInput InInput)
{
	if (not PropertyComponent)
	{
		return;
	}

	if (btl::BattleChallengeManager::IsExit())
	{
		return;
	}

	switch (InInput)
	{
		case GfPcInput_BattleEnd:
		case GfPcInput_BattleArt3:
			InInput = btl::BattleGlobal::IsShift() ? GfPcInput_BattleEnd : GfPcInput_BattleArt3;
			break;
		case GfPcInput_BattleArt1:
		case GfPcInput_BattleKakusei:
			InInput = btl::BattleGlobal::IsShift() ? GfPcInput_BattleKakusei : GfPcInput_BattleArt1;
			break;
		case GfPcInput_BattleArt2:
		case GfPcInput_ChangeTargetL:
			InInput = btl::BattleGlobal::IsShift() ? GfPcInput_ChangeTargetL : GfPcInput_BattleArt2;
			break;
		case GfPcInput_BladeArts:
		case GfPcInput_ChangeTargetR:
			InInput = btl::BattleGlobal::IsShift() ? GfPcInput_ChangeTargetR : GfPcInput_BladeArts;
			break;
	}

	PropertyComponent->SetInputFlag(InInput);
}

void GfPcPadBattle::ActionStart()
{
	SetInput(GfPcInput_BattleStart);
}

void GfPcPadBattle::ActionEnd()
{
	SetInput(GfPcInput_BattleEnd);
}

void GfPcPadBattle::ActionArt1()
{
	SetInput(GfPcInput_BattleArt1);
}

void GfPcPadBattle::ActionArt2()
{
	SetInput(GfPcInput_BattleArt2);
}

void GfPcPadBattle::ActionArt3()
{
	SetInput(GfPcInput_BattleArt3);
}

void GfPcPadBattle::ActionBladeChange1()
{
	SetInput(GfPcInput_BattleBladeChange1);
}

void GfPcPadBattle::ActionBladeChange2()
{
	SetInput(GfPcInput_BattleBladeChange2);
}

void GfPcPadBattle::ActionBladeChange3()
{
	SetInput(GfPcInput_BattleBladeChange3);
}

void GfPcPadBattle::ActionKakusei()
{
	SetInput(GfPcInput_BattleKakusei);
}

void GfPcPadBattle::ActionRequestPermit1()
{
	SetInput(GfPcInput_RequestPermit1);
}

void GfPcPadBattle::ActionRequestPermit2()
{
	SetInput(GfPcInput_RequestPermit2);
}

void GfPcPadBattle::ActionSpAttack()
{
	SetInput(GfPcInput_BladeArts);
}

void GfPcPadBattle::ActionChainAttack()
{
	SetInput(GfPcInput_ChainAttack);
}

void GfPcPadBattle::ActionRescue()
{
	SetInput(GfPcInput_Rescue);
}

void GfPcPadBattle::ActionChangeCameraMode()
{
	SetInput(GfPcInput_ChangeCameraMode);
}

void GfPcPadBattle::ActionOrderRally()
{
	SetInput(GfPcInput_OrderRally);
}

void GfPcPadBattle::ActionSwitchAuto()
{
	SetInput(GfPcInput_SwitchAuto);
}

void GfPcPadBattle::ActionMindEye()
{
	SetInput(GfPcInput_MindEye);
}

void GfPcPadBattle::ActionOCG()
{
	SetInput(GfPcInput_OCG);
}

void GfPcPadBattle::AxisMoveFront(float InValue)
{
	if (PropertyComponent and PropertyComponent->IsBattle())
	{
		PropertyComponent->SetInputY(InValue);
	}
}

void GfPcPadBattle::AxisMoveSide(float InValue)
{
	if (PropertyComponent and PropertyComponent->IsBattle())
	{
		PropertyComponent->SetInputX(InValue);
	}
}

void GfPcPadBattle::ActionChangeTargetR()
{
	SetInput(GfPcInput_ChangeTargetR);
}

void GfPcPadBattle::ActionChangeTargetL()
{
	SetInput(GfPcInput_ChangeTargetL);
}
