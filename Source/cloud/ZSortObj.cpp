#include "ZSortObj.h"

#include "Manager.h"

cloud::ZSortObj::ZSortObj(cloud::Manager* InManager)
{
	Manager = InManager;
}

void cloud::ZSortObj::RenderAlpha()
{
	Manager->Render();
}
