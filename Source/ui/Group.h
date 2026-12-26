#pragma once

#include "ui.h"

#include "mm/InlineString.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

enum GroupFlag : uint8
{
	GroupFlag_SuspendUpdate,
	GroupFlag_SuspendApply,
	GroupFlag_Hide,
	GroupFlag_COUNT,
};

MM_ENUM_BITMAP(GroupFlag, GroupFlags);

struct GroupRoot
{
	ui::ObjHandle ObjHandle;
	uint16 LayerId = 0;
	ui::ResourcePack* ResourcePack = nullptr;
	int16 ReleaseFrameCounter = 0;
	bool bTerminate = false;
	bool bRelease = false;
	bool bCacheDisp = false;
	mm::Str64 Name;
};

struct GroupInput
{
	ui::ObjHandle ObjHandle;
	ui::InputHandle InputHandle;
	mm::Ref<ui::InputLayer> InputLayer;
};

class Group : public mm::NoCopy
{
public:
	Group();
	~Group();
	void Initialize(uint32 InCapacity);
	void Finalize();
	void Suspend(bool bInSuspendApply);
	void Resume();
	void Update();
	void Apply();
	void TerminateAll(bool bInRelease);
	void SetDisp(bool bInDisp);
	ui::ObjHandle SearchObj(const char* InName) const;
	void ReadyTerminate(ui::ObjHandle InObjHandle);
	bool IsAssignedLayer(const char* InName, uint16 InLayerId) const;
	ui::ObjHandle RegisterObj(ui::Obj* InObj, const char* InName, uint16 InLayerId, ui::ResourcePack* InResourcePack);
	void TerminateObj(const char* InName, bool bInRelease);
	void ReleaseObj(const char* InName);
	void AttachInput(const char* InName, ui::InputLayer* InInputLayer);
	void ReleaseInput(ui::ObjHandle InObjHandle);
	const ui::ObjList& GetObjList() const;
	bool IsTerminating(const char* InName) const;
	bool IsActiveLayer(uint16 InLayerId) const;
	bool IsTerminated() const;

private:
	ui::GroupFlags Flags;
	ui::ObjList* ObjList = nullptr;
	mm::Vector<ui::GroupRoot> Roots;
	mm::Vector<ui::GroupInput> Inputs;
};

MM_NAMESPACE_END()
