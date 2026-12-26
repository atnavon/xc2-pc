#pragma once

#include "ui.h"

#include "ControlSimple.h"
#include "ObjPlugin.h"

MM_NAMESPACE(ui)

enum ObjDispFlag : uint8
{
	ObjDispFlag_Alpha,
	ObjDispFlag_Reverse,
	ObjDispFlag_Fade,
	ObjDispFlag_Suspend,
	ObjDispFlag_COUNT,
};

MM_ENUM_BITMAP(ObjDispFlag, ObjDispFlags);

class ObjPluginDisp : public ui::ObjPlugin
{
public:
	MM_RTTI_CHILD(ui::ObjPluginDisp, ui::ObjPlugin);

	static ui::ObjPluginDisp* Create(ui::ObjHandle InObjHandle);

	ObjPluginDisp();
	virtual ~ObjPluginDisp() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void Initialize(ui::ObjHandle InObjHandle);
	void SetFollowObjHandle(ui::ObjHandle InObjHandle);
	void SetFadeMode(float InDuration);
	void SetSuspendMode(bool bInEnable);
	void SetReverseMode(bool bInEnable);
	void SetAlphaMode(bool bInEnable);
	void SetDisp(bool bInEnable);
	void SetEnabled(bool bInEnable);
	bool IsDisp() const;

protected:
	ui::ObjDispFlags DispFlags;
	bool bDisp = true;
	bool bEnable = true;
	float FadeDuration = 0.0f;
	ui::ObjHandle FollowObjHandle;
	ui::ControlSimple<1> AlphaControl;
	ui::ControlSimpleUpdater<1> AlphaControlUpdater;
	ui::ObjParamAlpha* AlphaParam = nullptr;
};

MM_NAMESPACE_END()
