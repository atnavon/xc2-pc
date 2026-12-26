#include "EffectCmdLinearColor.h"

#include "Effect.h"

event::CmdResult event::EffectCmdLinearColor::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not Control)
	{
		return event::CmdResult_Done;
	}

	event::Effect* Effect = InUpdateParams.Params.Args[0].GetPtr<event::Effect>();
	float RenderDeltaFrame = Effect->GetFrameInfo().RenderDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		float R = InUpdateParams.Params.Args[1].GetFloat();
		float G = InUpdateParams.Params.Args[2].GetFloat();
		float B = InUpdateParams.Params.Args[3].GetFloat();
		float A = InUpdateParams.Params.Args[4].GetFloat();
		float Duration = InUpdateParams.Params.Args[5].GetFloat();
		event::Curve Curve = (event::Curve)InUpdateParams.Params.Args[6].GetInt();

		ColorAnim.Clear();
		ColorAnim.Append(0.0f, Effect->GetColor(), event::Curve_LinearClamp);
		ColorAnim.Append(Duration, mm::Col4(R, G, B, A), Curve);
	}

	ColorAnim.Update(RenderDeltaFrame);

	Control->SetColor(ColorAnim.GetValue());

	if (ColorAnim.IsEnd())
	{
		ColorAnim.Clear();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::EffectCmdLinearColor::Setup(event::EffectControl* InControl)
{
	Control = InControl;
}
