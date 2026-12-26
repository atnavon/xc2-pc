#pragma once

#include "event.h"

MM_NAMESPACE(event)

class CharaUtil : public mm::NoInstance
{
public:
	static bool HasAsm(GfObj* InGameObj);
	static bool SetState(GfObj* InGameObj, const char* InState);
	static const char* GetState(GfObj* InGameObj);
	static bool CheckState(GfObj* InGameObj, const char* InState);
	static bool CheckStates(GfObj* InGameObj, const char* InState1, const char* InState2);
	static bool CheckStateSeries(GfObj* InGameObj, const char* InState);
	static bool EaseIn(GfObj* InGameObj, const char* InState, GfAnimLayer InAnimLayer);
	static bool EaseOut(GfObj* InGameObj, const char* InState, GfAnimLayer InAnimLayer);
	static bool SetEaseSpeed(GfObj* InGameObj, const char* InState, float InSpeed, GfAnimLayer InAnimLayer);
	static bool SetEaseWeight(GfObj* InGameObj, const char* InState, float InWeight, GfAnimLayer InAnimLayer);
	static bool ExecCommand(GfObj* InGameObj, const char* InCommand);
	static void ExecCommand(GfObj* InGameObj, const char* InCommand, const char* InFallbackState, const char* InExpectedState);
	static bool SetVariable(GfObj* InGameObj, const char* InVariable, float InValue);
	static bool IsActionBusy(GfObj* InGameObj);
	static bool IsNeedTurn(float InYaw, float InYawTo);
	static void SetGravity(GfObjHandle InGameObjHandle, bool bInEnable);
	static void SnapHeightToGround(mm::Vec3& InOutPosition, const mm::Vec3* InRefPosition);
};

MM_NAMESPACE_END()
