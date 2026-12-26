#pragma once

#include "ssd.h"

#include "Object.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"
#include "mm/Vector.h"

MM_NAMESPACE(ssd)

class Bank : public ssd::Object
{
public:
	Bank();
	virtual ~Bank() override;
	bool Initialize(int32 InId, const char* InName);
	bool Finalize();
	bool Stop(float InFadeTime);
	bool AddEntry(ssd::Entry* InEntry);
	bool RemoveEntry(ssd::Entry* InEntry);
	bool AddGroup(ssd::Group* InGroup);
	uint32 GetId() const;
	ssd::Group* GetGroup(uint32 InId) const;
	uint32 GetRefCount() const;
	uint32 GetEntryCount() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ssd::Bank);
	uint32 Id = NO_INDEX;
	mm::IntrusiveList<ssd::Entry> Entries;
	mm::Vector<ssd::Group*> Groups;
	mm::Str64 Name;
};

MM_NAMESPACE_END()
