#include "CharaCmdPlayFade.h"

#include "AlphaManager.h"
#include "AlphaObj.h"
#include "Chara.h"

#include "gf/GfObjAcc.h"

event::CmdResult event::CharaCmdPlayFade::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	bool bFadeOut = InUpdateParams.Params.Args[1].GetBool();
	float RenderDeltaFrame = Chara->GetFrameInfo().RenderDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		float Duration = InUpdateParams.Params.Args[2].GetFloat();
		float AlphaNow = 0.0f;

		if (GameObjHandle)
		{
			GfObjAcc GameObjAcc(GameObjHandle);

			AlphaNow = GameObjAcc.GetAlphaEvent();
		}

		AlphaAnim.Clear();
		AlphaAnim.Append(0.0f, AlphaNow, event::Curve_LinearClamp);
		AlphaAnim.Append(Duration, bFadeOut ? 0.0f : 1.0f, event::Curve_Linear);
	}

	AlphaAnim.Update(RenderDeltaFrame);

	if (GameObjHandle)
	{
		event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, AlphaAnim.GetValue(), 1.0f);
	}

	if (AlphaAnim.IsEnd())
	{
		AlphaAnim.Clear();

		if (GameObjHandle)
		{
			event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, bFadeOut ? 0.0f : 1.0f, 1.0f);
		}

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayFade::Setup(GfObjHandle InGameObjHandle)
{
	GameObjHandle = InGameObjHandle;
}

void event::CharaCmdPlayFade::Cleanup()
{
	GameObjHandle = GfObjHandle();
}
