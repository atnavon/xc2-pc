#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjChainAttack_OpenResult, 33, bool, bDead, float, Duration);

class GfMenuObjChainAttack : public GfMenuObj
{
public:
	static void OpenStart(GfMenuCallContext* InCallContext);
	static void OpenStatus(GfMenuCallContext* InCallContext);
	static void OpenOverkill(GfMenuCallContext* InCallContext);
	static void OpenResult(bool bInDead, float InDuration);
	static void OpenFullBurst(GfMenuCallContext* InCallContext);
	static void OpenRoundExtend();
	static void CloseStatus();
	static void CloseResult();
	static void CloseRoundExtend();
	static void ChangeCharacter();

	explicit GfMenuObjChainAttack(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjChainAttack() override;
	virtual void Initialize() override;

private:
	uint32 OverkillIndex = 0;
	uint8 ResistantAttributeHp[GfAttribute_COUNT] = {};

	class StartListener : public GfMenuObjListener<GfMenuObjChainAttack>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class StatusListener : public GfMenuObjListener<GfMenuObjChainAttack>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		bool bOverkill = false;
	};

	class ResultListener : public GfMenuObjListener<GfMenuObjChainAttack>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		float Duration = 0.0f;
	};

	class FullBurstListener : public GfMenuObjListener<GfMenuObjChainAttack>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ExtendListener : public GfMenuObjListener<GfMenuObjChainAttack>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class OverkillListener : public GfMenuObjListener<GfMenuObjChainAttack>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
