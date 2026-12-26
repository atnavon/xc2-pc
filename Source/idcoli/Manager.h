#pragma once

#include "idcoli.h"

#include "AABB.h"

#include "mm/Bitmap.h"
#include "mm/IntrusiveList.h"
#include "mm/Lock.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(idcoli)

class Manager : public mm::PtrSingleton<idcoli::Manager>
{
public:
	explicit Manager(mm::MemHandle InMemHandle, uint32 InMemSize);
	virtual ~Manager() override;
	void Update();
	void Tail();
	void PostUpdate();
	idcoli::ObjChar* CreateCharacter();
	idcoli::ObjPhantom* CreatePhantom();
	idcoli::ObjGrand* CreateGrand(const void* InBinData);
	idcoli::ObjGrandChar* CreateGrandChar(const void* InBinData, idcoli::ObjData* InParentObj);
	idcoli::Tree* GetCharacterTree();
	idcoli::Tree* GetPhantomTree();
	bool GetGrandAABB(idcoli::AABB& OutAABB);
	void SetPartIdHide(uint16 InId, bool bInEnable);
	void SetSubTreeConditionId(uint32 InId);
	const mm::IntrusiveList<idcoli::ObjGrand>& GetGrandObjects() const;
	const mm::IntrusiveList<idcoli::ObjGrandChar>& GetGrandCharObjects() const;
	bool IsHidePartId(uint32 InId);
	bool IsSubTreeConditionId(uint32 InId);

private:
	mm::Lock Lock;
	mm::IntrusiveList<idcoli::ObjChar> CharObjects;
	mm::IntrusiveList<idcoli::ObjPhantom> PhantomObjects;
	mm::IntrusiveList<idcoli::ObjGrand> GrandObjects;
	mm::IntrusiveList<idcoli::ObjGrandChar> GrandCharObjects;
	mm::IntrusiveList<idcoli::ObjChar> PendingAddCharObjects_Dbl[2];
	mm::IntrusiveList<idcoli::ObjPhantom> PendingAddPhantomObjects_Dbl[2];
	mm::IntrusiveList<idcoli::ObjGrand> PendingAddGrandObjects_Dbl[2];
	mm::IntrusiveList<idcoli::ObjGrandChar> PendingAddGrandCharObjects_Dbl[2];
	idcoli::Tree* CharacterTree = nullptr;
	idcoli::Tree* PhantomTree = nullptr;
	mm::Bitmap32 HidePartIdBitmap;
	uint32 SubTreeConditionId = 0;
};

MM_NAMESPACE_END()
