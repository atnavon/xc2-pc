#include "ScriptPluginAI.h"

#include "AIManager.h"
#include "AIUtility.h"
#include "BattleGlobal.h"
#include "DataManager.h"
#include "SpAttackManager.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_ElementalCombo.h"
#include "gf/GfGameParty.h"

#include "vm/Script.h"

static void AiSize(vm::Thread* InThread)
{
	uint32 Id = vm::ArgIntGet(InThread, 1);
	uint32 Count = btl::AIManager::GetCountById(Id);

	vm::RetValPushInt(InThread, Count);
}

static void GetTargetPlayerId(vm::Thread* InThread)
{
	int32 Id = btl::AIUtility::GetTargetingCharacterId(btl::Utility::GetLeader());

	vm::RetValPushInt(InThread, Id);
}

static void GetBattleEnemyNum(vm::Thread* InThread)
{
	uint32 Count = btl::AIUtility::GetEnemyCount();

	vm::RetValPushInt(InThread, Count);
}

static void GetBattlePcNum(vm::Thread* InThread)
{
	uint32 Count = btl::AIUtility::GetPlayerCount();

	vm::RetValPushInt(InThread, Count);
}

static void GetTargetPlayerNum(vm::Thread* InThread)
{
	uint32 Count = btl::AIUtility::GetTargetingCharacterCount(btl::Utility::GetLeader());

	vm::RetValPushInt(InThread, Count);
}

static void GetUsingArtsEnemyCount(vm::Thread* InThread)
{
	uint32 Count = btl::AIUtility::GetUsingArtsEnemyCount();

	vm::RetValPushInt(InThread, Count);
}

static void GetUsingArtsPlayerCount(vm::Thread* InThread)
{
	uint32 Count = btl::AIUtility::GetUsingArtsPlayerCount();

	vm::RetValPushInt(InThread, Count);
}

static void GetElemComboStage(vm::Thread* InThread)
{
	uint32 ElementalComboId = vm::ArgIntGet(InThread, 1);
	uint32 Stage = BTL_ElementalCombo_ComboStage(ElementalComboId);

	vm::RetValPushInt(InThread, Stage);
}

static void GetElemComboAttribute(vm::Thread* InThread)
{
	uint32 ElementalComboId = vm::ArgIntGet(InThread, 1);
	uint32 Attribute = BTL_ElementalCombo_Atr(ElementalComboId);

	vm::RetValPushInt(InThread, Attribute);
}

static void GetElementalEffect(vm::Thread* InThread)
{
	btl::ElementalEffectType ElementalEffectType = btl::DataManager::GetElementalEffectType();

	vm::RetValPushInt(InThread, ElementalEffectType);
}

static void GetKillEnemyCount(vm::Thread* InThread)
{
	uint32 Count = btl::BattleGlobal::GetEnemyDeadCount();

	vm::RetValPushInt(InThread, Count);
}

static void GetPartyGauge(vm::Thread* InThread)
{
	uint32 PartyGauge = btl::DataManager::GetPartyGauge();
	float PartyGaugeRate = mm::Math::Sat(mm::Math::FDiv(PartyGauge, btl::PARTY_GAUGE_MAX));

	vm::RetValPushFixed(InThread, PartyGaugeRate);
}

static void GetChallengeId(vm::Thread* InThread)
{
	uint32 ChallengeId = btl::AIUtility::GetChallengeId();

	vm::RetValPushInt(InThread, ChallengeId);
}

static void GetIdByStamp(vm::Thread* InThread)
{
	int32 Stamp = vm::ArgIntGet(InThread, 1);
	int32 Id = btl::AIUtility::GetStampCharacterId(Stamp);

	vm::RetValPushInt(InThread, Id);
}

static void GetHpRateById(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	GfObjHandle ObjHandle = btl::AIUtility::GetCharacterObjHandle(ScriptId);
	float HpRate = btl::AIUtility::GetHpPercent(ObjHandle);

	vm::RetValPushFixed(InThread, HpRate);
}

static void GetLevelById(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	GfObjHandle ObjHandle = btl::AIUtility::GetCharacterObjHandle(ScriptId);
	uint32 Level = btl::AIUtility::GetLevel(ObjHandle);

	vm::RetValPushInt(InThread, Level);
}

static void GetAttributeById(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	GfObjHandle ObjHandle = btl::AIUtility::GetCharacterObjHandle(ScriptId);
	uint32 Attribute = btl::AIUtility::GetAttribute(ObjHandle);

	vm::RetValPushInt(InThread, Attribute);
}

static void GetVoiceCode(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	GfObjHandle ObjHandle = btl::AIUtility::GetCharacterObjHandle(ScriptId);
	uint32 VoiceCode = btl::AIUtility::GetVoiceCode(ObjHandle);

	vm::RetValPushInt(InThread, VoiceCode);
}

static void IsDeadById(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	GfObjHandle ObjHandle = btl::AIUtility::GetCharacterObjHandle(ScriptId);
	bool bDead = btl::AIUtility::CheckState(ObjHandle, btl::AIState_Dead);

	vm::RetValPushBool(InThread, bDead);
}

static void IsAngryById(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	GfObjHandle ObjHandle = btl::AIUtility::GetCharacterObjHandle(ScriptId);
	bool bAngry = btl::AIUtility::IsAngry(ObjHandle);

	vm::RetValPushBool(InThread, bAngry);
}

static void IsValidId(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	bool bValid = btl::AIUtility::IsValidId(ScriptId);

	vm::RetValPushBool(InThread, bValid);
}

static void IsBuff(vm::Thread* InThread)
{
	int32 ScriptId = vm::ArgIntGet(InThread, 1);
	uint32 Buff = vm::ArgIntGet(InThread, 2);
	GfObjHandle ObjHandle = btl::AIUtility::GetCharacterObjHandle(ScriptId);
	bool bBuff = btl::AIUtility::IsBuff(ObjHandle, Buff);

	vm::RetValPushBool(InThread, bBuff);
}

static void IsBladeArtsMax(vm::Thread* InThread)
{
	bool bSpecialAttack = btl::SpAttackManager::IsProc();

	vm::RetValPushBool(InThread, bSpecialAttack);
}

static void IsPartyDriverId(vm::Thread* InThread)
{
	uint32 ObjId = vm::ArgIntGet(InThread, 1);
	bool bPartyMember = btl::AIUtility::IsPartyMember(ObjId);

	vm::RetValPushBool(InThread, bPartyMember);
}

static void IsBenkeiWeather(vm::Thread* InThread)
{
	bool bBenkeiWeather = btl::DataManager::IsSpecialEffect(btl::SpecialEffectType_SpBenkeiWeapon);

	vm::RetValPushBool(InThread, bBenkeiWeather);
}

static void IsKillChild(vm::Thread* InThread)
{
	bool bChildDead = btl::BattleGlobal::IsChildDead();

	vm::RetValPushBool(InThread, bChildDead);
}

static void IsUseSirenSp(vm::Thread* InThread)
{
	bool bSirenSpAttack = btl::BattleGlobal::IsSirenSpAttack();

	vm::RetValPushBool(InThread, bSirenSpAttack);
}

static void IsPause(vm::Thread* InThread)
{
	bool bPause = btl::BattleGlobal::IsPause() or btl::BattleGlobal::GetPlaySpeed() <= 0.0f;

	vm::RetValPushBool(InThread, bPause);
}

static void StartButtonChallenge(vm::Thread* InThread)
{
	uint32 Id = vm::ArgIntGet(InThread, 1);
	bool bSuccess = btl::AIUtility::RegisterButtonChallenge(Id, false);

	vm::RetValPushBool(InThread, bSuccess);
}

static void GetButtonChallengeResult(vm::Thread* InThread)
{
	uint32 Result = btl::AIUtility::GetButtonChallengeResult();

	vm::RetValPushInt(InThread, Result);
}

static void CanButtonChallenge(vm::Thread* InThread)
{
	bool bEnable = btl::AIUtility::IsEnableButtonChallenge();

	vm::RetValPushBool(InThread, bEnable);
}

static void Rand(vm::Thread* InThread)
{
	int32 Percent = vm::ArgIntGet(InThread, 1);

	vm::RetValPushBool(InThread, Percent >= mm::ThreadRand::IntExc(100));
}

static void Rand2(vm::Thread* InThread)
{
	int32 Max = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, mm::ThreadRand::IntExc(Max));
}

static void SetSpAttackRecast(vm::Thread* InThread)
{
	uint32 PartyIndex = vm::ArgIntGet(InThread, 1);
	uint32 Level = vm::ArgIntGet(InThread, 2);
	bool bReset = vm::ArgBoolOptGet(InThread, 3, false);
	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);

	btl::AIUtility::SetBladeArtsRecastByLevel(DriverObjHandle, Level, bReset);
}

static void SetResistantAttribute(vm::Thread* InThread)
{
	GfAttribute Attribute = (GfAttribute)vm::ArgIntGet(InThread, 1);

	btl::AIUtility::SetResistantAttribute(Attribute);
}

static void SetKizunaStage(vm::Thread* InThread)
{
	uint32 Stage = vm::ArgIntOptGet(InThread, 1, btl::KIZUNA_STAGE_MAX);
	bool bBuddyOnly = vm::ArgBoolOptGet(InThread, 2, false);

	btl::DataManager::SetKizunaStage(Stage, bBuddyOnly);
}

static void FullCoolTime(vm::Thread* InThread)
{
	btl::DataManager::RequestFinishCoolTime();
}

static vm::PluginFunction Functions[] =
{
	{ "aiSize", AiSize },
	{ "getTargetPlayerId", GetTargetPlayerId },
	{ "getBattleEnemyNum", GetBattleEnemyNum },
	{ "getBattlePcNum", GetBattlePcNum },
	{ "getTargetPlayerNum", GetTargetPlayerNum },
	{ "getIdByStamp", GetIdByStamp },
	{ "getHpRateById", GetHpRateById },
	{ "getLevelById", GetLevelById },
	{ "getElemById", GetAttributeById },
	{ "getVoiceCode", GetVoiceCode },
	{ "getUsingArtsEnemyNum", GetUsingArtsEnemyCount },
	{ "getUsingArtsPcNum", GetUsingArtsPlayerCount },
	{ "getElemComboStage", GetElemComboStage },
	{ "getElemComboAtr", GetElemComboAttribute },
	{ "getElementalEffect", GetElementalEffect },
	{ "getKillEnemyNum", GetKillEnemyCount },
	{ "getPartyGaugeNum", GetPartyGauge },
	{ "getChallengeID", GetChallengeId },
	{ "isDeadById", IsDeadById },
	{ "isAngryById", IsAngryById },
	{ "isValidId", IsValidId },
	{ "isBuff", IsBuff },
	{ "isBladeArtsMax", IsBladeArtsMax },
	{ "isPartyDriverID", IsPartyDriverId },
	{ "isBenkeiWeather", IsBenkeiWeather },
	{ "isKillChild", IsKillChild },
	{ "isUseSirenSp", IsUseSirenSp },
	{ "isPause", IsPause },
	{ "buttonChallange", StartButtonChallenge },
	{ "getButtonChallangeResult", GetButtonChallengeResult },
	{ "canButtonChallange", CanButtonChallenge },
	{ "rand", Rand },
	{ "rand2", Rand2 },
	{ "setSpAttackRecast", SetSpAttackRecast },
	{ "setResistantAttr", SetResistantAttribute },
	{ "setKizunaStage", SetKizunaStage },
	{ "fullCoolTime", FullCoolTime },
	{ nullptr, nullptr },
};

void btl::RegisterScriptPluginAI()
{
	vm::PluginRegister("btl_ai", Functions);
}
