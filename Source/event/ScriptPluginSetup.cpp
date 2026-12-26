#include "ScriptPluginSetup.h"

#include "CameraManager.h"
#include "Chara.h"
#include "CharaManager.h"
#include "DataManager.h"
#include "EffectManager.h"
#include "LightManager.h"
#include "Manager.h"
#include "ObjectManager.h"
#include "PosAxis.h"
#include "ResourceManager.h"
#include "SeamlessManager.h"
#include "SeManager.h"

#include "mm/Path.h"

#include "vm/Script.h"

static void Talk(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);

	event::ObjectManager::Get().CreateGameObjTalk(Name);
}

static void Walk(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 WalkId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObjDriverByWalkId(Name, WalkId, ViewIndex);
}

static void Driver(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 DriverId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);
	uint32 BladeId = vm::ArgIntOptGet(InThread, 4, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Driver, DriverId, ViewIndex, BladeId);
}

static void Blade(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 BladeId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Blade, BladeId, ViewIndex, 0);
}

static void Npc(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 NpcId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Npc, NpcId, ViewIndex, 0);
}

static void Enemy(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 EnemyId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Enemy, EnemyId, ViewIndex, 0);
}

static void Model(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	const char* Path = vm::ArgStringGet(InThread, 2);
	int32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateModel(Name, Path, 0, ViewIndex);
}

static void DriverByWalk(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 WalkId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObjDriverByWalkId(Name, WalkId, ViewIndex);
}

static void DriverByBlade(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 BladeId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObjDriverByBladeId(Name, BladeId, ViewIndex);
}

static void BladeByWalk(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 WalkId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObjBladeByWalkId(Name, WalkId, ViewIndex);
}

static void BladeByDriver(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 DriverId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObjBladeByDriverId(Name, DriverId, ViewIndex);
}

static void DriverPartyIn(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 DriverId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);
	uint32 BladeId = vm::ArgIntOptGet(InThread, 4, 0);

	event::ObjectManager::Get().CreateGameObjPartyIn(Name, event::CharaGameObjType_Driver, DriverId, ViewIndex, BladeId);
}

static void BladePartyIn(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 BladeId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObjPartyIn(Name, event::CharaGameObjType_Blade, BladeId, ViewIndex, 0);
}

static void NpcPartyIn(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 NpcId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObjPartyIn(Name, event::CharaGameObjType_Npc, NpcId, ViewIndex, 0);
}

static void DriverSev(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 DriverId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Driver, DriverId, ViewIndex, 0);
}

static void BladeSev(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 BladeId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Blade, BladeId, ViewIndex, 0);
}

static void NpcSev(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 NpcId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Npc, NpcId, ViewIndex, 0);
}

static void EnemySev(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 EnemyId = vm::ArgIntGet(InThread, 2);
	uint32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);

	event::ObjectManager::Get().CreateGameObj(Name, event::CharaGameObjType_Enemy, EnemyId, ViewIndex, 0);
}

static void Cutscene(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	const char* Path = vm::ArgStringGet(InThread, 2);
	int32 ViewIndex = vm::ArgIntOptGet(InThread, 3, 0);
	int32 ExtraPartsId = vm::ArgIntOptGet(InThread, 4, 0);

	event::ObjectManager::Get().CreateModel(Name, Path, ExtraPartsId, ViewIndex);
}

static void Pack(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::ResourceManager::Get().LoadPack(mm::Str64::Format("event/evpa/jp/%s", mm::Path::FindFileName(Path)));
}

static void Motion(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::CharaManager::Get().LoadMotion(Path);
}

static void ModelStream(vm::Thread* InThread)
{
	int32 CutFrame = vm::ArgIntGet(InThread, 1);
	const char* Path = vm::ArgStringGet(InThread, 2);
	int32 ViewIndex = vm::ArgIntGet(InThread, 3);

	event::CharaManager::Get().LoadModelStream(CutFrame, Path, ViewIndex);
}

static void DriverStream(vm::Thread* InThread)
{
	int32 CutFrame = vm::ArgIntGet(InThread, 1);
	int32 DriverId = vm::ArgIntGet(InThread, 2);
	int32 ViewIndex = vm::ArgIntGet(InThread, 3);

	event::CharaManager::Get().LoadModelStream(CutFrame, event::CharaGameObjType_Driver, DriverId, ViewIndex);
}

static void BladeStream(vm::Thread* InThread)
{
	int32 CutFrame = vm::ArgIntGet(InThread, 1);
	int32 DriverId = vm::ArgIntGet(InThread, 2);
	int32 ViewIndex = vm::ArgIntGet(InThread, 3);

	event::CharaManager::Get().LoadModelStream(CutFrame, event::CharaGameObjType_Blade, DriverId, ViewIndex);
}

static void NpcStream(vm::Thread* InThread)
{
	int32 CutFrame = vm::ArgIntGet(InThread, 1);
	int32 DriverId = vm::ArgIntGet(InThread, 2);
	int32 ViewIndex = vm::ArgIntGet(InThread, 3);

	event::CharaManager::Get().LoadModelStream(CutFrame, event::CharaGameObjType_Npc, DriverId, ViewIndex);
}

static void EnemyStream(vm::Thread* InThread)
{
	int32 CutFrame = vm::ArgIntGet(InThread, 1);
	int32 DriverId = vm::ArgIntGet(InThread, 2);
	int32 ViewIndex = vm::ArgIntGet(InThread, 3);

	event::CharaManager::Get().LoadModelStream(CutFrame, event::CharaGameObjType_Enemy, DriverId, ViewIndex);
}

static void CameraMotion(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::CameraManager::Get().LoadResource(Path);
}

static void Camera(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	int32 ViewIndex = vm::ArgIntGet(InThread, 2);

	event::ObjectManager::Get().CreateCamera(Name, ViewIndex);
}

static void EffectMotion(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::EffectManager::Get().LoadResource(Path);
}

static void Effect(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);

	event::ObjectManager::Get().CreateEffect(Name);
}

static void LightMotion(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::LightManager::Get().LoadResource(Path);
}

static void Light(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	int32 ViewIndex = vm::ArgIntGet(InThread, 2);

	event::ObjectManager::Get().CreateLight(Name, ViewIndex);
}

static void Se(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);

	event::SeManager::Get().Load(Name);
}

static void Focal(vm::Thread* InThread)
{
	bool bFocal = vm::ArgBoolGet(InThread, 1);

	event::CameraManager::Get().SetFocal(bFocal);
}

static void OffsetSrc(vm::Thread* InThread)
{
	float X = vm::ArgIntGet(InThread, 1) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Rot = vm::ArgIntGet(InThread, 4) / 1000.0f;
	bool bGlobal = vm::ArgBoolOptGet(InThread, 5, false);

	event::DataManager::Get().SetSrcOffset(mm::Vec3(X, Y, Z), mm::Math::DegToRad(Rot), bGlobal);
}

static void OffsetDst(vm::Thread* InThread)
{
	float X = vm::ArgIntGet(InThread, 1) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Rot = vm::ArgIntGet(InThread, 4) / 1000.0f;
	bool bGlobal = vm::ArgBoolOptGet(InThread, 5, false);

	event::DataManager::Get().SetDstOffset(mm::Vec3(X, Y, Z), mm::Math::DegToRad(Rot), bGlobal);
}

static void KeyFrame(vm::Thread* InThread)
{
	int32 Frame = vm::ArgIntGet(InThread, 1);

	event::FrameManager::Get().AddKeyFrame(Frame, false);
}

static void CameraFrame(vm::Thread* InThread)
{
	int32 Frame = vm::ArgIntGet(InThread, 1);

	event::FrameManager::Get().AddKeyFrame(Frame, true);
}

static void SetSeamlessReadPos(vm::Thread* InThread)
{
	float X = vm::ArgIntGet(InThread, 1) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 3) / 1000.0f;

	event::PosAxis PosAxis(event::PosAxisType_PosG, X, Y, Z);

	event::SeamlessManager::Get().AddFirstPoint(event::Manager::Get().GetSceneName(), PosAxis);
}

static void SetSeamlessReadAxis(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	event::PosAxis PosAxis(AxisType, X, Y, Z);

	event::SeamlessManager::Get().AddFirstPoint(event::Manager::Get().GetSceneName(), PosAxis);
}

static vm::PluginFunction Functions[] =
{
	{ "talk", Talk },
	{ "walk", Walk },
	{ "pc", Driver },
	{ "blade", Blade },
	{ "npc", Npc },
	{ "en", Enemy },
	{ "model", Model },
	{ "pcByWalk", DriverByWalk },
	{ "pcByBlade", DriverByBlade },
	{ "bladeByWalk", BladeByWalk },
	{ "bladeByPc", BladeByDriver },
	{ "pcPartyIn", DriverPartyIn },
	{ "bladePartyIn", BladePartyIn },
	{ "npcPartyIn", NpcPartyIn },
	{ "pcsev", DriverSev },
	{ "blsev", BladeSev },
	{ "npsev", NpcSev },
	{ "ensev", EnemySev },
	{ "cs", Cutscene },
	{ "evpa", Pack },
	{ "motion", Motion },
	{ "mdlstm", ModelStream },
	{ "pcstm", DriverStream },
	{ "blstm", BladeStream },
	{ "npstm", NpcStream },
	{ "enstm", EnemyStream },
	{ "cammotion", CameraMotion },
	{ "camera", Camera },
	{ "effmotion", EffectMotion },
	{ "effect", Effect },
	{ "lgtmotion", LightMotion },
	{ "light", Light },
	{ "se", Se },
	{ "focal", Focal },
	{ "offsetSrc", OffsetSrc },
	{ "offsetDes", OffsetDst },
	{ "keyframe", KeyFrame },
	{ "camframe", CameraFrame },
	{ "setSeamlessReadPos", SetSeamlessReadPos },
	{ "setSeamlessReadAxis", SetSeamlessReadAxis },
	{ nullptr, nullptr },
};

void event::RegisterPluginSetup()
{
	vm::PluginRegister("evt_setup", Functions);
}
