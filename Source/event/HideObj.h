#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum HideObjType : uint32
{
	HideObjType_None,
	HideObjType_Npc,
	HideObjType_RoutedNpc,
	HideObjType_MapObj,
	HideObjType_Effect,
	HideObjType_Sound,
	HideObjType_MapPart,
};

class HideObj : public mm::NoCopy
{
public:
	explicit HideObj(event::HideObjType InType, uint32 InId);
	void Clear();
	void Exec(bool bInHide);
	event::HideObjType GetType() const;
	uint32 GetId() const;
	bool IsHide() const;

private:
	event::HideObjType Type = event::HideObjType_None;
	uint32 Id = 0;
	bool bHide = false;
	bool bDefaultHide = false;
};

MM_NAMESPACE_END()
