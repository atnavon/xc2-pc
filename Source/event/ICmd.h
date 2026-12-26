#pragma once

#include "event.h"

#include "Var.h"

MM_NAMESPACE(event)

enum CmdResult : uint32
{
	CmdResult_Stop,
	CmdResult_Done,
	CmdResult_Continue,
};

struct CmdParams
{
	event::Var Args[11];
};

struct CmdUpdateParams
{
	event::CmdParams Params;
	uint32 IterIndex = 0;
	float Elapsed = 0.0f;
};

class ICmd
{
public:
	virtual ~ICmd() = default;

	virtual void ICmd_Initialize()
	{
	}

	virtual void ICmd_Finalize()
	{
	}

	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) = 0;
};

MM_NAMESPACE_END()
