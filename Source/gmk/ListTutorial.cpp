#include "ListTutorial.h"

gmk::ListTutorial::ListTutorial(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)
{
}

gmk::ListTutorial::~ListTutorial()
{
}

uint32 gmk::ListTutorial::GetStringOffsetCount() const
{
	return 1;
}

uint32 gmk::ListTutorial::GetStringOffset(uint32 InIndex) const
{
	switch (InIndex)
	{
		case 0:
			return offsetof(gmk::bin::ObjTutorial, ScriptName);
	}

	return NO_INDEX;
}

void gmk::ListTutorial::SetStartedOthers(const gmk::ObjTutorial* InTutorialObj)
{
	uint32 ObjCount = GetObjCount();

	for (uint32 i = 0; i < ObjCount; ++i)
	{
		if (gmk::Obj* Obj = GetObj(i))
		{
			if (Obj->IsValid())
			{
				gmk::ObjTutorial* OtherTutorialObj = Obj->As<gmk::ObjTutorial>();

				if (InTutorialObj->GetTutorialId() == OtherTutorialObj->GetTutorialId()
					and mm::String::Equals(InTutorialObj->GetScriptName(), OtherTutorialObj->GetScriptName()))
				{
					OtherTutorialObj->SetStarted();
				}
			}
		}
	}
}
