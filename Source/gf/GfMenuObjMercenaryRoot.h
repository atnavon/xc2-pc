#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_MercenaryRootOpen, 33, uint32, BackgroundImageIndex);

class GfMenuObjMercenaryRoot : public GfMenuObj
{
public:
	static void OpenBg(uint32 InImageIndex);

	explicit GfMenuObjMercenaryRoot(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMercenaryRoot() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqWaitBgStream();

private:
	uint32 BackgroundImageIndex = NO_INDEX;
	GfMenuSequence<GfMenuObjMercenaryRoot, 4> Sequence;
	fw::SoundHandle BgmHandle;

	class MainListener : public GfMenuObjListener<GfMenuObjMercenaryRoot>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
