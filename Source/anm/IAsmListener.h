#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

enum AsmListenerCallbackType : uint32
{
	AsmListenerCallbackType_Enter,
	AsmListenerCallbackType_Leave,
	AsmListenerCallbackType_Frame,
};

class IAsmListener
{
public:
	virtual ~IAsmListener() = default;
	virtual void IAsmListener_Callback(anm::AsmListenerCallbackType InType, const anm::AsmNotify& InNotify) = 0;
};

MM_NAMESPACE_END()
