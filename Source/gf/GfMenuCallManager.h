#pragma once

#include "gf.h"

#include "GfMenuCallContext.h"
#include "GfMenuStringLinker.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuGameEvent_CallContextResult, 8, GfMenuCallContextResult, Result);
UI_EVENT(GfMenuGameEvent_CallContextTerm, 9);

struct GfMenuCallContextInfo
{
	GfMenuCallContext* CallContext = nullptr;
	ui::ObjHandle EventObjHandle;
};

class GfMenuCallManager : public GfSingleton<GfMenuCallManager>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void ReceiveUIEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle);

	GfMenuCallManager();
	virtual ~GfMenuCallManager() override;
	void AttachCall(GfMenuCallContextType InType, ui::ObjHandle InObjHandle);
	void DetachCall(GfMenuCallContextType InType);
	bool CanCall(GfMenuCallContextType InType);
	ui::ObjHandle GetAttachedObj(GfMenuCallContextType InType);
	void StartCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType, ui::ObjHandle InObjHandle);
	void NextCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType);
	void SetCallContextEventHandler(GfMenuCallContext* InCallContext, ui::ObjHandle InObjHandle);
	GfMenuStrHandle RegisterString(const ui::Str& InStr);
	void ReleaseString(GfMenuStrHandle InHandle);
	const ui::Str& GetString(GfMenuStrHandle InHandle) const;
	GfMenuStringLinker& GetStringLinker();

private:
	ui::ObjHandle CallObjHandles[GfMenuCallContextType_COUNT] = {};
	mm::InlineVector<GfMenuCallContextInfo, 256> CallContextInfos;
	GfMenuStringLinker StringLinker;
};

MM_NAMESPACE_END()
