#pragma once

#include "gf.h"

#include "GfMenuCommon.h"
#include "GfMenuObj.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_TargetInfoOpen, 256, uint32, DuplicateIndex);
UI_EVENT1(GfMenuObjEvent_TargetInfoClose, 257, uint32, DuplicateIndex);

struct GfMenuTargetInfoOpenSymbolParams
{
	GfObjHandle ObjHandle;
	GfMenuOffset Offset;
	ui::Str Name;
	ui::Str PointName;
	uint32 ShopId = 0;
};

struct GfMenuTargetInfoOpenEnemyParams
{
	GfObjHandle ObjHandle;
	GfMenuOffset Offset;
};

struct GfMenuTargetInfoOpenOtherParams : GfMenuTargetInfoOpenSymbolParams
{
	bool bSymbol = false;
};

class GfMenuObjTargetInfo : public GfMenuObj
{
public:
	static void Disp(bool bInEnable);
	static void DispOther(bool bInEnable);
	static void DispSymbol(bool bInEnable);
	static void DispEnemy(bool bInEnable);
	static void OpenSymbol(GfMenuCallContext* InCallContext, const GfMenuTargetInfoOpenSymbolParams& InParams);
	static void OpenEnemy(GfMenuCallContext* InCallContext, const GfMenuTargetInfoOpenEnemyParams& InParams);
	static void OpenOther(GfMenuCallContext* InCallContext, const GfMenuTargetInfoOpenOtherParams& InParams);
	static void Close(GfMenuCallContext* InCallContext);
	static void StartOpen(ui::ObjHandle InObjHandle, ui::ObjHandle InDuplicateObjHandle, uint32 InDuplicateIndex);

	explicit GfMenuObjTargetInfo(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjTargetInfo() override;
	virtual void Initialize() override;

private:
	class EnemyListener : public GfMenuObjListener<GfMenuObjTargetInfo>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class OtherListener : public GfMenuObjListener<GfMenuObjTargetInfo>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SymbolListener : public GfMenuObjListener<GfMenuObjTargetInfo>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
