#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ui)

class ObjList : public mm::NoCopy
{
public:
	ObjList();
	~ObjList();
	void Initialize();
	void Update();
	void Apply();
	void Clear();
	ui::ObjHandle RegisterObj(ui::Obj* InObj);
	void ReleaseObj(ui::Obj* InObj);
	void ReleaseObj(const char* InName);
	ui::Obj* SearchObj(const ui::Name& InName);
	ui::ObjHandle Search(const ui::Name& InName);
	ui::Obj* SearchDuplicateObj(const ui::Name& InName, uint32 InDuplicateIndex);
	ui::ObjHandle SearchDuplicate(const ui::Name& InName, uint32 InDuplicateIndex);
	void ClearSizeDirty();
	mm::IntrusiveList<ui::Obj>& GetObjects();
	const mm::IntrusiveList<ui::Obj>& GetObjects() const;
	bool IsSizeDirty() const;
	bool IsTerminateAll() const;

private:
	mm::IntrusiveList<ui::Obj> Objects;
	bool bSizeDirty = false;
	bool bTerminateAll = false;
};

MM_NAMESPACE_END()
