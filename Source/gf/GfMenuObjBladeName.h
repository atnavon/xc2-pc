#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

class GfMenuObjBladeName : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext);
	static void Close();

	explicit GfMenuObjBladeName(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeName() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqStart();
	bool SeqAppearRare();
	bool SeqAppearNormal();
	bool SeqAppearWait();
	bool SeqLeave();

private:
	GfMenuSequence<GfMenuObjBladeName, 8> Sequence;
	bool bLeaving = false;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeName>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
