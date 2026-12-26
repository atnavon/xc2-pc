#pragma once

#include "gf.h"

#include "GfMenuCallContext.h"

#include "gmk/Acc.h"
#include "gmk/Common.h"

MM_NAMESPACE(gf)

struct GfAutoTalkParams
{
	const bdat::Sheet* Sheet = nullptr;
	const bdat::Sheet* TextSheet = nullptr;
	uint32 Id = 0;
};

class GfAutoTalk
{
public:
	GfAutoTalk();
	~GfAutoTalk();
	void Create(const GfAutoTalkParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	bool IsValid() const;
	bool IsDispEnd() const;

private:
	void CreateMenuObj();
	void UpdateMenuObj();
	void DisposeMenuObj();
	bool CanDispText() const;

	GfAutoTalkParams Params;
	uint16 MobId = 0;
	uint16 TextId = 0;
	uint16 OnTime = 0;
	uint16 BeforeId = 0;
	gmk::DistHeightCond DistCond;
	gmk::GameCond GameCond;
	gmk::Acc Acc;
	mm::Ref<GfMenuCallContext> MenuCallContext;
	bool bDisp = false;
	float DispTime = 0.0f;
};

MM_NAMESPACE_END()
