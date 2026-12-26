#include "AsmCallbackDetector.h"

#include "AsmCommon.h"
#include "IAsmListener.h"

#include "mm/Vector.h"

void anm::AsmCallbackDetector::Execute(anm::IAsmListener* InListener, anm::AsmListenerCallbackType InType, const mm::Vector<anm::AsmNotify>& InNotifies)
{
	for (const anm::AsmNotify& Notify : InNotifies)
	{
		InListener->IAsmListener_Callback(InType, Notify);
	}
}

void anm::AsmCallbackDetector::ExecuteFrame(anm::IAsmListener* InListener, float InPrevTime, float InNewTime, bool bInReverse, bool bInNewLoop, const mm::Vector<anm::AsmFrameNotify>& InFrameNotifies)
{
	uint32 Index = InFrameNotifies.UpperBound([InPrevTime](const anm::AsmFrameNotify& IterFrameNotify)
	{
		return InPrevTime < IterFrameNotify.Time;
	});

	if (Index == NO_INDEX)
	{
		Index = InFrameNotifies.GetSize();
	}

	if (bInReverse)
	{
		if (bInNewLoop)
		{
			for (int32 i = Index - 1; i >= 0; --i)
			{
				InListener->IAsmListener_Callback(anm::AsmListenerCallbackType_Frame, InFrameNotifies[i].Notify);
			}

			if (InPrevTime != InNewTime)
			{
				for (int32 i = InFrameNotifies.GetSize() - 1; i >= 0; --i)
				{
					if (InNewTime > InFrameNotifies[i].Time)
					{
						break;
					}

					InListener->IAsmListener_Callback(anm::AsmListenerCallbackType_Frame, InFrameNotifies[i].Notify);
				}
			}
		}
		else
		{
			if (InPrevTime != InNewTime)
			{
				for (int32 i = Index - 1; i >= 0; --i)
				{
					if (InPrevTime < InFrameNotifies[i].Time)
					{
						continue;
					}

					if (InNewTime > InFrameNotifies[i].Time)
					{
						break;
					}

					InListener->IAsmListener_Callback(anm::AsmListenerCallbackType_Frame, InFrameNotifies[i].Notify);
				}
			}
		}
	}
	else
	{
		if (bInNewLoop)
		{
			for (uint32 i = Index; i < InFrameNotifies.GetSize(); ++i)
			{
				InListener->IAsmListener_Callback(anm::AsmListenerCallbackType_Frame, InFrameNotifies[i].Notify);
			}

			if (InPrevTime != InNewTime)
			{
				for (uint32 i = 0; i < InFrameNotifies.GetSize(); ++i)
				{
					if (InNewTime < InFrameNotifies[i].Time)
					{
						break;
					}

					InListener->IAsmListener_Callback(anm::AsmListenerCallbackType_Frame, InFrameNotifies[i].Notify);
				}
			}
		}
		else
		{
			if (InPrevTime != InNewTime)
			{
				for (uint32 i = Index; i < InFrameNotifies.GetSize(); ++i)
				{
					if (InNewTime < InFrameNotifies[i].Time)
					{
						break;
					}

					InListener->IAsmListener_Callback(anm::AsmListenerCallbackType_Frame, InFrameNotifies[i].Notify);
				}
			}
		}
	}
}

void anm::AsmCallbackDetector::ExecuteStartFrame(anm::IAsmListener* InListener, float InTime, const mm::Vector<anm::AsmFrameNotify>& InFrameNotifies)
{
	uint32 FirstIndex = InFrameNotifies.LowerBound([InTime](const anm::AsmFrameNotify& IterFrameNotify)
	{
		return IterFrameNotify.Time < InTime;
	});

	for (uint32 i = FirstIndex; i < InFrameNotifies.GetSize(); ++i)
	{
		if (InFrameNotifies[i].Time != InTime)
		{
			break;
		}

		InListener->IAsmListener_Callback(anm::AsmListenerCallbackType_Frame, InFrameNotifies[i].Notify);
	}
}
