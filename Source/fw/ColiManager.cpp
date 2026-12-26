#include "ColiManager.h"

#include "ColiObj.h"
#include "ColiQuery.h"

#include "idcoli/Manager.h"

fw::ColiManager::ColiManager(uint32 InCapacity)
{
	PointerMap.Initialize(fw::Mem_Proc, InCapacity);
	PointerMap.SetHandleBitCount(31);
}

fw::ColiManager::~ColiManager()
{
}

bool fw::ColiManager::Initialize()
{
	if (not IDManager)
	{
		IDManager = mm::New<idcoli::Manager>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, 0x80000);
	}

	return true;
}

bool fw::ColiManager::Finalize()
{
	for (fw::ColiContactListInfo& ListInfo : ContactLists)
	{
		mm::Delete(fw::Mem_Proc, ListInfo.ContactList);
	}

	ContactLists.Clear();

	fw::ColiObj* ColiObj = ColiObjs.GetHead();

	while (ColiObj)
	{
		fw::ColiObj* NextColiObj = ColiObjs.GetNext(ColiObj);

		if (ColiObj->GetRefCount() == 1)
		{
			mm::Release(ColiObj);
		}

		ColiObj = NextColiObj;
	}

	GrandColiObj = nullptr;

	mm::SafeDelete(fw::Mem_Proc, IDManager);

	return true;
}

void fw::ColiManager::Update()
{
	if (IDManager)
	{
		IDManager->Update();

		ContactFrameCounter++;

		UpdateContacts();
		SendContactEvents();
	}

	for (fw::ColiObj* ColiObj : ColiObjs)
	{
		ColiObj->Update();
	}
}

void fw::ColiManager::PostUpdate()
{
	if (IsFinalized())
	{
		return;
	}

	fw::ColiObj* IterColiObj = ColiObjs.GetHead();

	while (IterColiObj)
	{
		fw::ColiObj* NextColiObj = ColiObjs.GetNext(IterColiObj);

		if (IterColiObj->GetRefCount() == 1)
		{
			IterColiObj->Release();
		}

		IterColiObj = NextColiObj;
	}

	for (fw::ColiObj* ColiObj : ColiObjs)
	{
		ColiObj->PostUpdate();
	}

	if (IDManager)
	{
		IDManager->PostUpdate();
	}
}

void fw::ColiManager::Tail()
{
	if (IsFinalized())
	{
		return;
	}

	if (IDManager)
	{
		IDManager->Tail();
	}
}

void fw::ColiManager::SetPartIdHide(uint16 InId, bool bInEnable)
{
	if (IDManager)
	{
		IDManager->SetPartIdHide(InId, bInEnable);
	}
}

void fw::ColiManager::UpdateContacts()
{
	fw::ColiQueryResult QueryResult;

	for (fw::ColiObj* ColiObj : ColiObjs)
	{
		if (ColiObj->IsCharacter())
		{
			mm::List<fw::ColiContact>* ContactList = GetContactList(ColiObj->GetHandle());

			if (ColiObj->GetRefCount() == 1)
			{
				for (fw::ColiContact& Contact : *ContactList)
				{
					if (Contact.Flags.Test(fw::ColiContactFlag_PrevContact))
					{
						Contact.Flags.Set(fw::ColiContactFlag_Leave);
					}

					Contact.Flags.Clear(fw::ColiContactFlag_Contact);
					Contact.Flags.Clear(fw::ColiContactFlag_PrevContact);
				}
			}
			else
			{
				fw::ColiQueryParams QueryParams;

				QueryParams.Type = fw::ColiQueryType_ResultMany;
				QueryParams.Flags = fw::ColiQueryFlag_Char;
				QueryParams.MaterialFlags = ~fw::ColiMaterialFlag_Trigger;
				QueryParams.ContactOffset = 0.1f;

				QueryResult = fw::ColiQueryResult();

				if (fw::ColiQuery::TestObjectChar(QueryResult, ColiObj, QueryParams))
				{
					MakeContactList(ColiObj, QueryResult, ContactList);
				}

				QueryResult = fw::ColiQueryResult();

				if (fw::ColiQuery::TestObjectPhantom(QueryResult, ColiObj, QueryParams))
				{
					MakeContactList(ColiObj, QueryResult, ContactList);
				}
			}
		}
	}
}

void fw::ColiManager::SendContactEvents()
{
	for (fw::ColiContactListInfo& ListInfo : ContactLists)
	{
		fw::ColiObj* ColiObj = GetColiObj(ListInfo.ColiObjHandle);

		for (auto Iter = ListInfo.ContactList->Iter(); Iter; ++Iter)
		{
			fw::ColiContact& Contact = *Iter;

			if (fw::ColiObj* ContactoliObj = GetColiObj(Contact.ContactHandle))
			{
				if (Contact.Flags.Test(fw::ColiContactFlag_Enter) and not Contact.Flags.Test(fw::ColiContactFlag_Leave))
				{
					Contact.Flags.Set(fw::ColiContactFlag_Keep);
				}

				if (Contact.Flags.TestAll(fw::ColiContactFlag_PrevContact, fw::ColiContactFlag_Keep) and not Contact.Flags.Test(fw::ColiContactFlag_Contact))
				{
					Contact.Flags.Set(fw::ColiContactFlag_Leave);
				}

				if (Contact.Flags.Test(fw::ColiContactFlag_Enter))
				{
					fw::ContactEnterInfo EnterInfo;

					EnterInfo.ColiObj = ColiObj;
					EnterInfo.ContactColiObj = ContactoliObj;
					EnterInfo.Position = Contact.Position;
					EnterInfo.Normal = Contact.Normal;

					ColiObj->Enter(EnterInfo);

					if (not ContactoliObj->IsCharacter())
					{
						EnterInfo.ColiObj = ContactoliObj;
						EnterInfo.ContactColiObj = ColiObj;

						ContactoliObj->Enter(EnterInfo);
					}
				}

				if (Contact.Flags.Test(fw::ColiContactFlag_Contact))
				{
					fw::ContactEnterInfo EnterInfo;

					EnterInfo.ColiObj = ColiObj;
					EnterInfo.ContactColiObj = ContactoliObj;
					EnterInfo.Position = Contact.Position;
					EnterInfo.Normal = Contact.Normal;

					ColiObj->Contact(EnterInfo);

					if (not ContactoliObj->IsCharacter())
					{
						EnterInfo.ColiObj = ContactoliObj;
						EnterInfo.ContactColiObj = ColiObj;

						ContactoliObj->Contact(EnterInfo);
					}
				}

				if (Contact.Flags.Test(fw::ColiContactFlag_Leave))
				{
					fw::ContactLeaveInfo LeaveInfo;

					LeaveInfo.ColiObj = ColiObj;
					LeaveInfo.ContactColiObj = ContactoliObj;

					ColiObj->Leave(LeaveInfo);

					if (not ContactoliObj->IsCharacter())
					{
						LeaveInfo.ColiObj = ContactoliObj;
						LeaveInfo.ContactColiObj = ColiObj;

						ContactoliObj->Leave(LeaveInfo);
					}
				}

				if (Contact.Flags.Test(fw::ColiContactFlag_Contact))
				{
					Contact.Flags.Set(fw::ColiContactFlag_PrevContact);
				}
				else
				{
					Contact.Flags.Clear(fw::ColiContactFlag_PrevContact);
				}

				if (Contact.Flags.Test(fw::ColiContactFlag_Leave))
				{
					Iter.RemoveCurrent();
				}
				else
				{
					Contact.Flags.Clear(fw::ColiContactFlag_Enter);
					Contact.Flags.Clear(fw::ColiContactFlag_Contact);
					Contact.Flags.Clear(fw::ColiContactFlag_Leave);
				}
			}
			else
			{
				Iter.RemoveCurrent();
			}
		}
	}
}

void fw::ColiManager::MakeContactList(fw::ColiObj* InColiObj, const fw::ColiQueryResult& InQueryResult, mm::List<fw::ColiContact>* InContactList)
{
	uint32 Handle = InColiObj->GetHandle();

	for (uint32 i = 0; i < InQueryResult.HitCount; ++i)
	{
		const fw::ColiQueryHit& Hit = InQueryResult.Hits[i];
		uint32 ContactHandle = Hit.ColiObj ? Hit.ColiObj->GetHandle() : 0;
		fw::ColiObj* ContactColiObj = GetColiObj(ContactHandle);

		if (ContactColiObj and ContactColiObj != InColiObj and ContactColiObj->GetRefCount() != 1)
		{
			bool bEnter = true;

			for (fw::ColiContact& IterContact : *InContactList)
			{
				if (IterContact.ContactHandle == ContactHandle)
				{
					if (IterContact.FrameIndex != ContactFrameCounter)
					{
						IterContact.Flags.Set(fw::ColiContactFlag_Contact);
						IterContact.Position = Hit.Position;
						IterContact.Normal = Hit.Normal;
						IterContact.FrameIndex = ContactFrameCounter;

						AddContactList(ContactColiObj, InColiObj, IterContact);
					}

					bEnter = false;

					break;
				}
			}

			if (bEnter)
			{
				fw::ColiContact& Contact = InContactList->Add();

				Contact.Handle = Handle;
				Contact.ContactHandle = ContactHandle;
				Contact.Position = Hit.Position;
				Contact.Normal = Hit.Normal;
				Contact.FrameIndex = ContactFrameCounter;
				Contact.Flags.Set(fw::ColiContactFlag_Enter);
				Contact.Flags.Set(fw::ColiContactFlag_Contact);

				AddContactList(ContactColiObj, InColiObj, Contact);
			}
		}
	}
}

void fw::ColiManager::AddContactList(fw::ColiObj* InColiObj, fw::ColiObj* InContactColiObj, const fw::ColiContact& InContact)
{
	if (InColiObj->IsCharacter() and InContactColiObj->IsCharacter())
	{
		uint32 Handle = InColiObj->GetHandle();
		uint32 ContactHandle = InContactColiObj->GetHandle();
		mm::List<fw::ColiContact>* ContactList = GetContactList(Handle);

		bool bEnter = true;

		for (fw::ColiContact& IterContact : *ContactList)
		{
			if (IterContact.ContactHandle == ContactHandle)
			{
				if (IterContact.FrameIndex != ContactFrameCounter)
				{
					IterContact.Flags.Set(fw::ColiContactFlag_Contact);
					IterContact.Position = InContact.Position;
					IterContact.Normal = InContact.Normal;
					IterContact.FrameIndex = ContactFrameCounter;
				}

				bEnter = false;

				break;
			}
		}

		if (bEnter)
		{
			fw::ColiContact& Contact = ContactList->Add();

			Contact.Handle = Handle;
			Contact.ContactHandle = ContactHandle;
			Contact.Position = InContact.Position;
			Contact.Normal = InContact.Normal;
			Contact.FrameIndex = ContactFrameCounter;
			Contact.Flags.Set(fw::ColiContactFlag_Enter);
			Contact.Flags.Set(fw::ColiContactFlag_Contact);
		}
	}
}

void fw::ColiManager::RegisterColiObj(fw::ColiObj* InColiObj)
{
	InColiObj->SetHandle(PointerMap.Add(InColiObj));
	InColiObj->AddRef();

	ColiObjs.Add(InColiObj);

	if (InColiObj->IsGrand())
	{
		GrandColiObj = InColiObj;
	}

	if (InColiObj->IsCharacter())
	{
		fw::ColiContactListInfo& ListInfo = ContactLists.Add();

		ListInfo.ColiObjHandle = InColiObj->GetHandle();
		ListInfo.ContactList = mm::New<mm::List<fw::ColiContact>>(MM_TAG_ALLOC(fw::Mem_Proc));
		ListInfo.ContactList->Initialize(fw::Mem_Proc);
	}
}

void fw::ColiManager::UnregisterColiObj(fw::ColiObj* InColiObj)
{
	for (auto Iter = ContactLists.Iter(); Iter; ++Iter)
	{
		fw::ColiContactListInfo& ListInfo = *Iter;

		if (ListInfo.ColiObjHandle == InColiObj->GetHandle())
		{
			mm::SafeDelete(fw::Mem_Proc, ListInfo.ContactList);

			Iter.RemoveCurrent();

			break;
		}
	}

	if (uint32 Handle = InColiObj->GetHandle())
	{
		PointerMap.Remove(Handle);
	}

	ColiObjs.Remove(InColiObj);

	if (GrandColiObj == InColiObj)
	{
		GrandColiObj = nullptr;
	}
}

fw::ColiObj* fw::ColiManager::GetColiObj(uint32 InHandle)
{
	if (PointerMap.IsValid(InHandle))
	{
		return PointerMap.GetValue<fw::ColiObj>(InHandle);
	}
	else
	{
		return nullptr;
	}
}

mm::List<fw::ColiContact>* fw::ColiManager::GetContactList(uint32 InHandle)
{
	for (const fw::ColiContactListInfo& ListInfo : ContactLists)
	{
		if (ListInfo.ColiObjHandle == InHandle)
		{
			return ListInfo.ContactList;
		}
	}

	return nullptr;
}
