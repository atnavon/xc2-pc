#pragma once

#include "fw.h"

#include "Manager.h"
#include "Resource.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

struct SafeObjInfo
{
	mm::RefObj* RefObj;
	fw::ResourceType ResourceType;
	uint16 Counter;
};

class ResourceManager : public fw::Manager, public mm::PtrSingleton<fw::ResourceManager>
{
public:
	explicit ResourceManager(uint32 InCapacity);
	virtual ~ResourceManager() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateSafeRelease();
	void AddResource(fw::Resource* InResource);
	void RemoveResource(fw::Resource* InResource);
	fw::Resource* SearchResource(fw::ResourceType InType, mm::MemHandle InMemHandle, const char* InPath);
	void AddSafeObj(mm::RefObj* InRefObj, fw::ResourceType InType);
	void ReleaseSafeObj(mm::RefObj* InRefObj);
	bool IsLoaded() const;

private:
	mm::Vector<fw::Resource*> Resources[fw::ResourceType_COUNT];
	mm::InlineVector<fw::SafeObjInfo, 1024> SafeObjects;
	mm::InlineVector<fw::SafeObjInfo, 1024> PendingReleaseSafeObjects;
};

MM_NAMESPACE_END()
