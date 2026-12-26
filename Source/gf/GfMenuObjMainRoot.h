#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

class GfMenuObjMainRoot : public GfMenuObj
{
public:
	static void SetFsMenuId(uint32 InFsMenuId);

	explicit GfMenuObjMainRoot(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMainRoot() override;
	virtual void Initialize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjMainRoot>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
