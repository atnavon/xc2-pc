#pragma once

#include "ml.h"

#include "IThreadValue.h"
#include "WorkCpu.h"

MM_NAMESPACE(ml)

template <typename TType>
class ThreadValue : public ml::IThreadValue
{
public:
	ThreadValue()
	{
		ml::WorkCpu::AddThreadValue(this);
	}

	virtual ~ThreadValue() override
	{
		ml::WorkCpu::RemoveThreadValue(this);
	}

	virtual void IThreadValue_Swap() override
	{
		if (bCopyOnSwap)
		{
			*Values[0] = *Values[1];
		}

		SwapIndex = 1 - SwapIndex;
		Values[0] = &Storage[SwapIndex];
		Values[1] = &Storage[1 - SwapIndex];
	}

	virtual void IThreadValue_SetCpuBank(uint8 InBank) override
	{
		Bank = InBank;
	}

	virtual uint8 IThreadValue_GetCpuBank() const override
	{
		return Bank;
	}

	TType& Next()
	{
		return *Values[1];
	}

	const TType& Next() const
	{
		return *Values[1];
	}

	TType& Current()
	{
		return *Values[0];
	}

	const TType& Current() const
	{
		return *Values[0];
	}

	void SetCopyOnSwap(bool bInEnable)
	{
		bCopyOnSwap = bInEnable;

		if (bCopyOnSwap)
		{
			*Values[0] = *Values[1];
		}
	}

private:
	uint8 Bank = NO_INDEX;
	uint8 SwapIndex = 0;
	bool bCopyOnSwap = false;
	TType* Values[2] = {};
	TType Storage[2];
};

MM_NAMESPACE_END()
