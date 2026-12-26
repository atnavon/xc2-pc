#include "GfFieldLocator.h"

#include "GfGameManager.h"

GfFieldLocator::GfFieldLocator()
{
}

GfFieldLocator::~GfFieldLocator()
{
}

GfQuestHandle GfFieldLocator::GetQuestHandle() const
{
	return QuestHandle;
}

uint32 GfFieldLocator::GetMapId() const
{
	return MapId;
}

uint32 GfFieldLocator::GetIconId() const
{
	return IconId;
}
