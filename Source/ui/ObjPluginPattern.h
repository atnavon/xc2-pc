#pragma once

#include "ui.h"

#include "ObjPluginDisp.h"

MM_NAMESPACE(ui)

class ObjPluginPattern : public ui::ObjPluginDisp
{
public:
	MM_RTTI_CHILD(ui::ObjPluginPattern, ui::ObjPluginDisp);

	static ui::ObjPluginPattern* Create(ui::ObjHandle InObjHandle);

	ObjPluginPattern();
	virtual ~ObjPluginPattern() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	void SetFacePattern(const char* InName);
	void SetFacePattern(uint32 InIndex);

private:
	uint32 FacePatternIndex = 0;
};

MM_NAMESPACE_END()
