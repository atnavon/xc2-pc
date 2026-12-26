#include "CharaCmdLinearPos.h"

#include "Chara.h"
#include "CharaUtil.h"

event::CmdResult event::CharaCmdLinearPos::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not IkUpdater or not DynamicsUpdater)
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

		PosAnim.Clear();
		PosAnim.Append(0.0f, Chara->GetPosition(), event::Curve_LinearClamp);
		PosAnim.Append(Duration, mm::Vec3(X, Y, Z), Curve);

		if (ViewIndex == 0)
		{
			event::CharaUtil::SetGravity(Chara->GetGameObjHandle(), false);
		}

		IkUpdater->SetFootEnable(false, event::CharaIkUpdaterFootType_Main);

		DynamicsUpdater->ResetMovement(0);
	}

	PosAnim.Update(RenderDeltaFrame);

	Chara->SetPosition(PosAnim.GetValue());

	if (PosAnim.IsEnd())
	{
		PosAnim.Clear();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdLinearPos::Setup(uint8 InViewIndex, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater)
{
	ViewIndex = InViewIndex;
	IkUpdater = InIkUpdater;
	DynamicsUpdater = InDynamicsUpdater;
}

void event::CharaCmdLinearPos::Cleanup()
{
	ViewIndex = 0;
	IkUpdater = nullptr;
	DynamicsUpdater = nullptr;
}
