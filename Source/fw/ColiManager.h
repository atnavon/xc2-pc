#pragma once

#include "fw.h"

#include "Manager.h"
#include "PointerMap.h"

#include "mm/InlineList.h"
#include "mm/IntrusiveList.h"
#include "mm/List.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

enum ColiContactFlag : uint8
{
	ColiContactFlag_Enter,
	ColiContactFlag_Contact,
	ColiContactFlag_Leave,
	ColiContactFlag_PrevContact,
	ColiContactFlag_Keep,
	ColiContactFlag_COUNT,
};

MM_ENUM_BITMAP(ColiContactFlag, ColiContactFlags);

struct ColiContact
{
	mm::Vec3 Position;
	mm::Vec3 Normal;
	uint32 FrameIndex;
	uint32 Handle;
	uint32 ContactHandle;
	fw::ColiContactFlags Flags;
};

struct ColiContactListInfo
{
	uint32 ColiObjHandle = 0;
	mm::List<fw::ColiContact>* ContactList = nullptr;
};

class ColiManager : public fw::Manager, public mm::PtrSingleton<fw::ColiManager>
{
public:
	explicit ColiManager(uint32 InCapacity);
	virtual ~ColiManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	void Update();
	void PostUpdate();
	void Tail();
	void SetPartIdHide(uint16 InId, bool bInEnable);
	void UpdateContacts();
	void SendContactEvents();
	void MakeContactList(fw::ColiObj* InColiObj, const fw::ColiQueryResult& InQueryResult, mm::List<fw::ColiContact>* InContactList);
	void AddContactList(fw::ColiObj* InColiObj, fw::ColiObj* InContactColiObj, const fw::ColiContact& InContact);
	void RegisterColiObj(fw::ColiObj* InColiObj);
	void UnregisterColiObj(fw::ColiObj* InColiObj);
	fw::ColiObj* GetColiObj(uint32 InHandle);
	mm::List<fw::ColiContact>* GetContactList(uint32 InHandle);

private:
	idcoli::Manager* IDManager = nullptr;
	mm::IntrusiveList<fw::ColiObj> ColiObjs;
	fw::ColiObj* GrandColiObj = nullptr;
	fw::PointerMap PointerMap;
	uint32 ContactFrameCounter = 1;
	mm::InlineList<fw::ColiContactListInfo, 512> ContactLists;
};

MM_NAMESPACE_END()
