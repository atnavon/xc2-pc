#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

class AsmCallbackDetector : public mm::NoInstance
{
public:
	static void Execute(anm::IAsmListener* InListener, anm::AsmListenerCallbackType InType, const mm::Vector<anm::AsmNotify>& InNotifies);
	static void ExecuteFrame(anm::IAsmListener* InListener, float InPrevTime, float InNewTime, bool bInReverse, bool bInNewLoop, const mm::Vector<anm::AsmFrameNotify>& InFrameNotifies);
	static void ExecuteStartFrame(anm::IAsmListener* InListener, float InTime, const mm::Vector<anm::AsmFrameNotify>& InFrameNotifies);
};

MM_NAMESPACE_END()
