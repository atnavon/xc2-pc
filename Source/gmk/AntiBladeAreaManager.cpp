#include "AntiBladeAreaManager.h"

gmk::AntiBladeAreaManager::AntiBladeAreaManager()
{
	Objects.Initialize(fw::Mem_Proc);
}

gmk::AntiBladeAreaManager::~AntiBladeAreaManager()
{
	Dispose();
}

void gmk::AntiBladeAreaManager::Dispose()
{
	Objects.Clear();
}

void gmk::AntiBladeAreaManager::AddObj(gmk::ObjAntiBladeArea* InObj)
{
	Objects.InsertAt(0, InObj);
}

void gmk::AntiBladeAreaManager::RemoveObj(gmk::ObjAntiBladeArea* InObj)
{
	Objects.Remove(InObj);
}

gmk::ObjAntiBladeArea* gmk::AntiBladeAreaManager::GetActiveObj() const
{
	if (Objects.IsEmpty())
	{
		return nullptr;
	}

	return Objects[0];
}
