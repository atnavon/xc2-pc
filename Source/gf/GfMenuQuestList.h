#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuQuestListParams : ui::ListInfoParams
{
	bool bSide = false;
	bool bBlade = false;
	bool bScenario = false;
	bool bOrder = false;
	bool bComplete = false;
};

class GfMenuQuestList : public ui::ListInfo<GfQuestHandle>
{
public:
	static GfMenuQuestList* Create(const mm::CallInfo& InCallInfo);

	GfMenuQuestList();
	virtual ~GfMenuQuestList() override;
	void Setup(const GfMenuQuestListParams& InParams);
};

MM_NAMESPACE_END()
