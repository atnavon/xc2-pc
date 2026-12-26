#pragma once

#include "event.h"

#include "ICmd.h"

#include "gf/GfInfo.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

struct CmdInfo
{
	event::ICmd* Command = nullptr;
	event::CmdUpdateParams UpdateParams;
	uint32 DelayCounter = 0;
};

template <uint8 TCapacity>
class CmdQueue : public mm::NoCopy
{
public:
	void Add(event::ICmd* InCommand, const event::CmdParams& InParams)
	{
		if (CmdInfos.IsFull())
		{
			CmdInfos.RemoveAt(0);
		}

		InCommand->ICmd_Initialize();

		event::CmdInfo& CmdInfo = CmdInfos.Add();

		CmdInfo.Command = InCommand;
		CmdInfo.UpdateParams.Params = InParams;
	}

	void Remove(event::ICmd* InCommand)
	{
		for (auto Iter = CmdInfos.Iter(); Iter; ++Iter)
		{
			event::CmdInfo& CmdInfo = *Iter;

			if (CmdInfo.Command == InCommand)
			{
				CmdInfo.Command->ICmd_Finalize();

				Iter.RemoveCurrent();

				return;
			}
		}
	}

	void Clear()
	{
		while (not CmdInfos.IsEmpty())
		{
			CmdInfos[0].Command->ICmd_Finalize();

			CmdInfos.RemoveAt(0);
		}
	}

	void Update()
	{
		for (auto Iter = CmdInfos.Iter(); Iter; ++Iter)
		{
			event::CmdInfo& CmdInfo = *Iter;

			if (CmdInfo.DelayCounter > 0)
			{
				break;
			}

			event::CmdResult Result = CmdInfo.Command->ICmd_Update(CmdInfo.UpdateParams);

			if (CmdInfo.UpdateParams.IterIndex < UINT32_MAX)
			{
				CmdInfo.UpdateParams.IterIndex++;
			}

			CmdInfo.UpdateParams.Elapsed += ml::TimeToFrame(GfInfo::GetFrameTime());

			if (Result == event::CmdResult_Stop)
			{
				break;
			}
			else if (Result == event::CmdResult_Continue)
			{
				continue;
			}
			else if (Result == event::CmdResult_Done)
			{
				CmdInfo.Command->ICmd_Finalize();

				Iter.RemoveCurrent();
			}
		}

		for (event::CmdInfo& CmdInfo : CmdInfos)
		{
			if (CmdInfo.DelayCounter > 0)
			{
				--CmdInfo.DelayCounter;
			}
		}
	}

	bool HasCommand(const event::ICmd* InCommand) const
	{
		for (const event::CmdInfo& CmdInfo : CmdInfos)
		{
			if (CmdInfo.Command == InCommand)
			{
				return true;
			}
		}

		return false;
	}

	event::ICmd* GetActiveCommand() const
	{
		if (CmdInfos.IsEmpty())
		{
			return nullptr;
		}

		return CmdInfos[0].Command;
	}

	bool IsEmpty() const
	{
		return CmdInfos.IsEmpty();
	}

private:
	mm::InlineVector<event::CmdInfo, TCapacity> CmdInfos;
};

MM_NAMESPACE_END()
