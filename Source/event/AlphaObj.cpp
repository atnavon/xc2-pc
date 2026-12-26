#include "AlphaObj.h"

#include "gf/GfGameUtil.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

event::AlphaObj::AlphaObj(GfObjHandle InGameObjHandle)
	: GameObjHandle(InGameObjHandle)
{
	Flags.Set(event::AlphaObjFlag_Active);
}

event::AlphaObj::~AlphaObj()
{
}

void event::AlphaObj::Update()
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		Flags.Clear(event::AlphaObjFlag_Active);

		return;
	}

	if (Alpha < 1.0f or BelongingAlpha < 1.0f)
	{
		InactiveFrameCounter = 0;

		return;
	}

	InactiveFrameCounter++;

	if (InactiveFrameCounter > 4)
	{
		Flags.Clear(event::AlphaObjFlag_Active);
	}
}

void event::AlphaObj::SetAlpha(event::AlphaType InType, float InAlpha, float InBelongingAlpha)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return;
	}

	float PrevAlpha = Alpha;
	float PrevBelongingAlpha = BelongingAlpha;

	if (AlphaComponents[InType] != InAlpha)
	{
		AlphaComponents[InType] = InAlpha;
		Alpha = mm::Math::ArrayMul(AlphaComponents);
	}

	if (BelongingAlphaComponents[InType] != InBelongingAlpha)
	{
		BelongingAlphaComponents[InType] = InBelongingAlpha;
		BelongingAlpha = mm::Math::ArrayMul(BelongingAlphaComponents);
	}

	if (Alpha != PrevAlpha or BelongingAlpha != PrevBelongingAlpha)
	{
		GfObjAcc GameObjAcc(GameObjHandle);

		GameObjAcc.SetAlphaEvent(Alpha);

		for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
		{
			if (GfGameUtil::HasBelonging(GameObjHandle, i))
			{
				GfGameUtil::ChangeAlphaBelonging(GameObjHandle, i, Alpha * BelongingAlpha, 0.0f);
			}
		}
	}

	InactiveFrameCounter = 0;
}

bool event::AlphaObj::IsActive() const
{
	return Flags.Test(event::AlphaObjFlag_Active);
}

GfObjHandle event::AlphaObj::GetGameObjHandle() const
{
	return GameObjHandle;
}
