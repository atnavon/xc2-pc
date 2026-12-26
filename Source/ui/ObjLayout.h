#pragma once

#include "ui.h"

#include "Obj.h"

MM_NAMESPACE(ui)

class ObjLayout : public ui::Obj
{
public:
	MM_RTTI_CHILD(ui::ObjLayout, ui::Obj);

	static ui::ObjLayout* Create(ui::ObjLayout* InLayoutObj, bool bInPriorityTable, const ui::Name&);

	explicit ObjLayout(layer::Obj* InLayerObj, const ui::Name&);
	virtual ~ObjLayout() override;
	virtual void Initialize() override;
	virtual void Update() override;
	virtual void Apply() override;
	virtual mm::Vec2i16 GetDisplayOffset(bool bInCenter) const override;
	virtual ui::ObjHandle CreateDuplicate(ui::ObjHandle InLayoutHandle) const override;
	void UpdateSize();
	ui::ObjHandle AddChild(ui::Obj* InObj, ui::ObjHandle InParentHandle);
	void RemoveChild(ui::Obj* InObj);
	ui::Obj* SearchChildObj(const ui::Name& InName) const;
	ui::ObjHandle SearchChild(const ui::Name& InName) const;
	ui::Obj* SearchDuplicatedChildObj(const ui::Name& InName, uint32 InDuplicateIndex) const;
	ui::ObjHandle SearchDuplicatedChild(const ui::Name& InName, uint32 InDuplicateIndex) const;
	uint32 CountChildren(ui::NameList InNameList) const;
	void SetLayoutData(ui::LayoutData* InLayoutData);
	void SetViewport(const mm::Recti16& InRect);
	ui::LayoutData* GetLayoutData();
	ui::ObjList& GetObjList();
	bool IsTerminateAll() const;

private:
	ui::ObjList* ObjList = nullptr;
	mm::Ref<ui::LayoutData> LayoutData;
	mm::Vec2i16 DisplayOffset = mm::Vec2i16::Zero;
};

MM_NAMESPACE_END()
