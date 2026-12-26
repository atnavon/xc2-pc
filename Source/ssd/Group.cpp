#include "Group.h"

ssd::Group::Group()
	: ssd::Object(ssd::ObjectType_Group)
{
}

ssd::Group::~Group()
{
}

void ssd::Group::Initialize(uint32 InId, uint32 InSoundMax)
{
	Id = InId;
	SoundMax = InSoundMax;
}

uint32 ssd::Group::GetId() const
{
	return Id;
}
