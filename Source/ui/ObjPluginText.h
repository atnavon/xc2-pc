#pragma once

#include "ui.h"

#include "ObjPluginDisp.h"
#include "Str.h"

MM_NAMESPACE(ui)

class ObjPluginText : public ui::ObjPluginDisp
{
public:
	MM_RTTI_CHILD(ui::ObjPluginText, ui::ObjPluginDisp);

	static ui::ObjPluginText* Create(ui::ObjHandle InObjHandle);

	ObjPluginText();
	virtual ~ObjPluginText() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	void SetText(const ui::Str& InText);
	const ui::Str& GetText() const;

private:
	ui::Str Text;
};

MM_NAMESPACE_END()
