#include "Bank.h"

#include "Entry.h"
#include "Group.h"
#include "Source.h"
#include "System.h"

ssd::Bank::Bank()
	: ssd::Object(ssd::ObjectType_Bank)
{
	Groups.Initialize(ssd::Mem_Proc);
}

ssd::Bank::~Bank()
{
	if (Id != NO_INDEX)
	{
		Finalize();
	}
}

bool ssd::Bank::Initialize(int32 InId, const char* InName)
{
	if (not ssd::System::IsInstance())
	{
		return false;
	}

	Id = InId;
	Name = InName;

	ssd::System::Get().AddBank(this);

	return true;
}

bool ssd::Bank::Finalize()
{
	if (not ssd::System::IsInstance())
	{
		return false;
	}

	if (Id == NO_INDEX)
	{
		return false;
	}

	MM_ASSERT(GetRefCount() == 0);
	MM_ASSERT(Entries.IsEmpty());

	ssd::System::Get().LockAudio();

	Entries.Clear();
	Groups.Clear();

	ssd::System::Get().UnlockAudio();

	ssd::System::Get().RemoveBank(this);

	Id = NO_INDEX;

	return true;
}

bool ssd::Bank::Stop(float InFadeTime)
{
	if (not ssd::System::IsInstance())
	{
		return false;
	}

	if (Id == NO_INDEX)
	{
		return false;
	}

	ssd::System::Get().StopBank(this, InFadeTime);

	return true;
}

bool ssd::Bank::AddEntry(ssd::Entry* InEntry)
{
	if (not ssd::System::IsInstance())
	{
		return false;
	}

	if (Id == NO_INDEX)
	{
		return false;
	}

	InEntry->SetBank(this);

	ssd::System::Get().LockAudio();

	Entries.Add(InEntry);

	ssd::System::Get().UnlockAudio();

	return true;
}

bool ssd::Bank::RemoveEntry(ssd::Entry* InEntry)
{
	if (not ssd::System::IsInstance())
	{
		return false;
	}

	if (Id == NO_INDEX)
	{
		return false;
	}

	if (not InEntry)
	{
		return false;
	}

	ssd::System::Get().LockAudio();

	Entries.Remove(InEntry);

	ssd::System::Get().UnlockAudio();

	return true;
}

bool ssd::Bank::AddGroup(ssd::Group* InGroup)
{
	if (not ssd::System::IsInstance())
	{
		return false;
	}

	if (Id == NO_INDEX)
	{
		return false;
	}

	Groups.Add(InGroup);

	return true;
}

uint32 ssd::Bank::GetId() const
{
	return Id;
}

ssd::Group* ssd::Bank::GetGroup(uint32 InId) const
{
	if (not ssd::System::IsInstance())
	{
		return nullptr;
	}

	if (Id == NO_INDEX)
	{
		return nullptr;
	}

	for (ssd::Group* Group : Groups)
	{
		if (Group->GetId() == InId)
		{
			return Group;
		}
	}

	return nullptr;
}

uint32 ssd::Bank::GetRefCount() const
{
	if (not ssd::System::IsInstance())
	{
		return 0;
	}

	if (Id == NO_INDEX)
	{
		return 0;
	}

	uint32 UseCount = 0;

	for (ssd::Entry* Entry : Entries)
	{
		UseCount += Entry->GetSource()->GetRefCount();
	}

	return UseCount;
}

uint32 ssd::Bank::GetEntryCount() const
{
	return Entries.GetSize();
}
