#include "HideObj.h"

#include "gf/GfGameEvent.h"

#include "gmk/Common.h"

event::HideObj::HideObj(event::HideObjType InType, uint32 InId)
{
	Type = InType;
	Id = InId;

	switch (InType)
	{
		case event::HideObjType_MapPart:
			bDefaultHide = not GfGameEvent::IsMapPartDisp(InId);
			break;
		default:
			bDefaultHide = false;
			break;
	}

	bHide = bDefaultHide;
}

void event::HideObj::Clear()
{
	Exec(bDefaultHide);
}

void event::HideObj::Exec(bool bInHide)
{
	switch (Type)
	{
		case event::HideObjType_Npc:
			GfGameEvent::SetGmkDispById(gmk::Type_Npc, Id, not bInHide);
			break;
		case event::HideObjType_RoutedNpc:
			GfGameEvent::SetGmkDispById(gmk::Type_RoutedNpc, Id, not bInHide);
			break;
		case event::HideObjType_MapObj:
			GfGameEvent::SetGmkDispById(gmk::Type_MapObj, Id, not bInHide);
			break;
		case event::HideObjType_Effect:
			GfGameEvent::SetGmkDispByIndex(gmk::Type_Effect, Id - 1, not bInHide);
			break;
		case event::HideObjType_Sound:
			GfGameEvent::SetGmkDispById(gmk::Type_Se, Id, not bInHide);
			break;
		case event::HideObjType_MapPart:
			GfGameEvent::SetMapPartDisp(Id, not bInHide);
			break;
	}

	bHide = bInHide;
}

event::HideObjType event::HideObj::GetType() const
{
	return Type;
}

uint32 event::HideObj::GetId() const
{
	return Id;
}

bool event::HideObj::IsHide() const
{
	return bHide;
}
