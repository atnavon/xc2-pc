#include "GfMenuCallContext.h"

#include "ui/Manager.h"
#include "ui/ObjAcc.h"
#include "ui/ObjEventListener.h"

GfMenuCallContext* GfMenuCallContext::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuCallContext>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuCallContext::GfMenuCallContext()
	: mm::RefObj(GfMem_Program)
{
	static uint32 UniqueIdCounter = 1;

	Id = UniqueIdCounter++;
}

void GfMenuCallContext::Setup(ui::ObjHandle InObjHandle, GfMenuCallContextType InType)
{
	if (not ObjHandle)
	{
		bTerm = false;
		ObjHandle = InObjHandle;
		Type = InType;
	}
}

void GfMenuCallContext::Reset()
{
	if (not bTerm)
	{
		ObjHandle = ui::ObjHandle();
	}

	bTerm = false;
	Type = GfMenuCallContextType_None;
	Results.Clear();
}

void GfMenuCallContext::Abort()
{
	if (ObjHandle)
	{
		ui::Manager::Get().RequestObjEvent(ObjHandle, ui::ObjEvent_Terminate());
	}
	else
	{
		bTerm = true;
	}
}

void GfMenuCallContext::Terminate()
{
	bTerm = true;
	ObjHandle = ui::ObjHandle();
}

void GfMenuCallContext::CallNext(GfMenuCallContextType InType)
{
	if (ObjHandle)
	{
		Type = InType;
	}
}

void GfMenuCallContext::AddResult(const GfMenuCallContextResult& InResult)
{
	if (Results.IsFull())
	{
		return;
	}

	Results.Add(InResult);
}

bool GfMenuCallContext::PopResult(GfMenuCallContextResult& OutResult)
{
	if (Results.IsEmpty())
	{
		return false;
	}

	OutResult = Results[0];

	Results.RemoveAt(0);

	return true;
}

GfMenuCallContextState GfMenuCallContext::GetState() const
{
	if (IsTerm())
	{
		return GfMenuCallContextState_Term;
	}
	else if (IsActive())
	{
		return GfMenuCallContextState_Active;
	}
	else
	{
		return GfMenuCallContextState_Inactive;
	}
}

bool GfMenuCallContext::IsActive() const
{
	return ObjHandle != ui::ObjHandle();
}

bool GfMenuCallContext::IsTerm() const
{
	if (bTerm)
	{
		return true;
	}

	if (ObjHandle)
	{
		ui::ObjAcc ObjAcc(ObjHandle);

		return ObjAcc.IsTerm();
	}

	return false;
}

uint32 GfMenuCallContext::GetId() const
{
	return Id;
}

ui::ObjHandle GfMenuCallContext::GetObjHandle() const
{
	return ObjHandle;
}

GfMenuCallContextType GfMenuCallContext::GetType() const
{
	return Type;
}

bool GfMenuCallContext::HasResult() const
{
	return not Results.IsEmpty();
}
