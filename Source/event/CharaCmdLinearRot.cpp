#include "CharaCmdLinearRot.h"

#include "Chara.h"

event::CmdResult event::CharaCmdLinearRot::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not DynamicsUpdater)
	{
		return event::CmdResult_Continue;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float RenderDeltaFrame = Chara->GetFrameInfo().RenderDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		float X = InUpdateParams.Params.Args[1].GetFloat();
		float Y = InUpdateParams.Params.Args[2].GetFloat();
		float Z = InUpdateParams.Params.Args[3].GetFloat();
		float Duration = InUpdateParams.Params.Args[4].GetFloat();
		event::Curve Curve = (event::Curve)InUpdateParams.Params.Args[5].GetInt();

		RotAnim.Clear();
		RotAnim.Append(0.0f, Chara->GetRotation(), event::Curve_LinearClamp);
		RotAnim.Append(Duration, mm::Vec3(X, Y, Z), Curve);

		DynamicsUpdater->ResetMovement(0);
	}

	RotAnim.Update(RenderDeltaFrame);

	Chara->SetRotation(RotAnim.GetValue());

	if (RotAnim.IsEnd())
	{
		RotAnim.Clear();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdLinearRot::Setup(event::CharaDynamicsUpdater* InDynamicsUpdater)
{
	DynamicsUpdater = InDynamicsUpdater;
}

void event::CharaCmdLinearRot::Cleanup()
{
	DynamicsUpdater = nullptr;
}
