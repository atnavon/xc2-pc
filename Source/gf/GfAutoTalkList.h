#pragma once

#include "gf.h"

#include "GfAutoTalk.h"

#include "mm/IntrusiveList.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfAutoTalkListParams
{
	uint32 SetId = 0;
	const bdat::Sheet* Sheet = nullptr;
	const bdat::Sheet* TextSheet = nullptr;
};

class GfAutoTalkList
{
public:
	GfAutoTalkList();
	~GfAutoTalkList();
	void Create(const GfAutoTalkListParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	GfAutoTalk& GetAutoTalk(uint32 InIndex);
	uint32 GetSetId() const;
	const bdat::Sheet* GetSheet() const;

private:
	MM_INTRUSIVE_LIST_OBJ(GfAutoTalkList);
	GfAutoTalkListParams Params;
	mm::Vector<GfAutoTalk> AutoTalks;
};

MM_NAMESPACE_END()
