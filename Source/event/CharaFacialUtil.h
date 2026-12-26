#pragma once

#include "event.h"

MM_NAMESPACE(event)

class CharaFacialUtil : public mm::NoInstance
{
public:
	static const char* GetSheetName(GfObj* InGameObj);
	static const char* GetBrowStateName(uint32 InBrowId);
	static const char* GetEyeStateName(uint32 InEyeId);
	static const char* GetLipStateName(uint32 InLipId);
	static bool IsLipDisableTalk(uint32 InLipId);
	static bool IsEyeDisableWink(uint32 InEyeId);
	static const char* GetLipTalkStateName();
	static const char* GetHeadTalkStateName();
	static void GetLensLimit(GfObj* InGameObj, mm::Vec2& OutTranslateMin, mm::Vec2& OutTranslateMax, mm::Vec2& OutRotateMin, mm::Vec2& OutRotateMax);
	static GfObjType TransferGroup(uint32 InId, GfObjType InObjType);
	static bool CheckDriverId(GfObjHandle InGameObjHandle, uint32 InDriverId);
};

MM_NAMESPACE_END()
