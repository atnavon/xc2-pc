#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class IThreadValue
{
public:
	virtual ~IThreadValue() = default;
	virtual void IThreadValue_Swap() = 0;
	virtual void IThreadValue_SetCpuBank(uint8 InBank) = 0;
	virtual uint8 IThreadValue_GetCpuBank() const = 0;
};

MM_NAMESPACE_END()
