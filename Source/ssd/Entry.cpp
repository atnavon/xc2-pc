#include "Entry.h"

#include "Bank.h"
#include "System.h"

ssd::Entry::Entry()
	: ssd::Object(ssd::ObjectType_Entry)
{
}

ssd::Entry::~Entry()
{
}

void ssd::Entry::Initialize(ssd::Source* InSource, const ssd::SoundParams& InParams)
{
	Params = InParams;
	Source = InSource;
}

void ssd::Entry::SetBank(ssd::Bank* InBank)
{
	Bank = InBank;
}

ssd::Source* ssd::Entry::GetSource() const
{
	return Source;
}

const ssd::SoundParams& ssd::Entry::GetParams() const
{
	return Params;
}

ssd::Group* ssd::Entry::GetGroup() const
{
	return Bank->GetGroup(Params.GroupId);
}

ssd::Bank* ssd::Entry::GetBank() const
{
	return Bank;
}
