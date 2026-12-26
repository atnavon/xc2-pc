#include "CharaCmdSetPosition.h"

#include "gf/GfComTransform.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

event::CmdResult event::CharaCmdSetPosition::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not GameObjHandle)
	{
		return event::CmdResult_Done;
	}

	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return event::CmdResult_Stop;
	}

	float X = InUpdateParams.Params.Args[0].GetFloat();
	float Y = InUpdateParams.Params.Args[1].GetFloat();
	float Z = InUpdateParams.Params.Args[2].GetFloat();

	GameObj->GetTransformComponent()->SetPosition(mm::Vec3(X, Y, Z));

	return event::CmdResult_Done;
}

void event::CharaCmdSetPosition::Setup(GfObjHandle InGameObjHandle)
{
	GameObjHandle = InGameObjHandle;
}

void event::CharaCmdSetPosition::Cleanup()
{
	GameObjHandle = GfObjHandle();
}
