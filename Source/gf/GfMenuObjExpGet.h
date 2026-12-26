#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

enum GfMenuObjExpGetType : uint8
{
	GfMenuObjExpGetType_Exp,
	GfMenuObjExpGetType_Sp,
	GfMenuObjExpGetType_Wp,
	GfMenuObjExpGetType_Levelup,
};

UI_EVENT2(GfMenuObjEvent_ExpGetOpen, 33, GfMenuObjExpGetType, Type, uint32, DuplicateIndex);
UI_EVENT2(GfMenuObjEvent_ExpGetClose, 34, uint32, DuplicateIndex, bool, bSp);

struct GfMenuObjExpGetOpenParams
{
	GfMenuObjExpGetType Type = GfMenuObjExpGetType_Exp;
	uint32 Value = 0;
	bool bBonus = false;
	GfObjHandle ObjHandle;
};

class GfMenuObjExpGet : public GfMenuObj
{
public:
	static void Open(const GfMenuObjExpGetOpenParams& InParams);
	static void OpenDirect(const GfMenuObjExpGetOpenParams& InParams);
	static void CloseExpWp(ui::ObjHandle InObjHandle);
	static void CloseSp(ui::ObjHandle InObjHandle);
	static void CloseAll();
	static void RemoveObjectExpWp(ui::ObjAcc InObjAcc);
	static void RemoveObjectSp(ui::ObjAcc InObjAcc);
	static void RemoveObject(ui::ObjAcc InMainLayAcc, ui::ObjAcc InObjAcc, GfMenuObjExpGetType InType);

	explicit GfMenuObjExpGet(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjExpGet() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjExpGet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	static inline mm::InlineQueue<GfMenuObjExpGetOpenParams, 64> PendingOpenParams;
};

MM_NAMESPACE_END()
