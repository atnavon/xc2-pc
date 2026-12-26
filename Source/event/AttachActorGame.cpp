#include "AttachActorGame.h"

#include "AttachUtil.h"

#include "gf/GfComTransform.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

event::AttachActorGame::AttachActorGame(const char* InName, GfObjHandle InGameObjHandle)
	: event::AttachActor(InName, InGameObjHandle)
{
}

event::AttachActorGame::~AttachActorGame()
{
}

void event::AttachActorGame::SetEffectCaster(bool bInEnable, fw::EffectHandle InEffectHandle)
{
	event::AttachUtil::SetEffectCaster(bInEnable, GameObjHandle, InEffectHandle);
}

void event::AttachActorGame::SetEffectMount(bool bInEnable, fw::EffectHandle InEffectHandle, const char* InName, const mm::Vec3& InOffset, bool bInBone, event::AttachType InAttachType)
{
	event::AttachUtil::SetEffectMount(bInEnable, GameObjHandle, InEffectHandle, InName, InOffset, bInBone, InAttachType);
}
