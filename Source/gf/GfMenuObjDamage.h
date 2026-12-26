#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

enum GfMenuObjDamageType : uint8
{
	GfMenuObjDamageType_Damage,
	GfMenuObjDamageType_Heal,
	GfMenuObjDamageType_Miss,
	GfMenuObjDamageType_Spike,
	GfMenuObjDamageType_Dot,
	GfMenuObjDamageType_Evade,
	GfMenuObjDamageType_Levelup,
};

enum GfMenuObjDamageAttackerType : uint8
{
	GfMenuObjDamageAttackerType_Enemy,
	GfMenuObjDamageAttackerType_Party,
	GfMenuObjDamageAttackerType_Player,
};

struct GfMenuObjDamageInfo
{
	GfMenuObjDamageType Type;
	GfMenuObjDamageAttackerType AttackerType;
	uint8 DirectType = 0;
	bool bCritical = false;
	bool bGuard = false;
	bool bEnhance = false;
	uint32 Value = 0;
};

UI_EVENT2(GfMenuObjEvent_DamageOpen, 33, GfMenuObjDamageInfo, Info, uint32, DuplicateIndex);
UI_EVENT1(GfMenuObjEvent_DamageClose, 34, uint32, DuplicateIndex);

struct GfMenuObjDamageOpenParams
{
	GfMenuObjDamageType Type = GfMenuObjDamageType_Damage;
	GfMenuObjDamageAttackerType AttackerType = GfMenuObjDamageAttackerType_Enemy;
	uint8 DirectType = 0;
	bool bCritical = false;
	bool bGuard = false;
	bool bEnhance = false;
	uint32 Value = 0;
	mm::Vec3 Position = mm::Vec3::Zero;
};

class GfMenuObjDamage : public GfMenuObj
{
public:
	static void Open(const GfMenuObjDamageOpenParams& InParams);
	static void OpenDirect(const GfMenuObjDamageOpenParams& InParams);
	static void Close(ui::ObjHandle InObjHandle);
	static void CloseAll();
	static void RemoveObject(ui::ObjAcc InObjAcc);

	explicit GfMenuObjDamage(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjDamage() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjDamage>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	static inline mm::InlineQueue<GfMenuObjDamageOpenParams, 32> PendingOpenParams;
};

MM_NAMESPACE_END()
