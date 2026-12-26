#pragma once

#include "ui.h"

#include "Group.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

struct ActiveLayer
{
	ui::GroupType GroupType;
	uint16 LayerId;
};

class Manager : public mm::PtrSingleton<ui::Manager>
{
public:
	explicit Manager(mm::MemHandle InMemHandle, ui::IPadRead* InPadRead);
	virtual ~Manager() override;
	void Update(float InDeltaTime);
	void Terminate();
	void SetGameEventListener(ui::IGameEventListener* InListener);
	void SetUpdateCallback(ui::IUpdateCallback* InCallback);
	void ResetData();
	void ClearPreload();
	void SetGroupDisp(ui::GroupType InType, bool bInDisp);
	void PreloadLayer(uint32 InLayerId);
	void PreloadLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet);
	bool CreateLayer(uint32 InLayerId);
	bool CreateLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet, bool bInReopen);
	void TerminateLayer(uint32 InLayerId, bool bInRelease);
	void TerminateLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet, bool bInRelease);
	void ReleaseLayer(uint32 InLayerId);
	void ReleaseLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet);
	void RequestGameEvent(ui::ObjHandle InObjHandle, const ui::GameEvent& InEvent);
	void RequestObjEvent(ui::ObjHandle InObjHandle, const ui::ObjEvent& InEvent, float InDelayTime = 0.0f);
	bool IsLoading() const;
	bool IsTerminated() const;
	ui::IPadRead* GetPadRead() const;

private:
	ui::IPadRead* PadRead = nullptr;
	ui::IUpdateCallback* UpdateCallback = nullptr;
	ui::Group Groups[ui::GroupType_COUNT];
	mm::InlineVector<ui::ActiveLayer, 64> ActiveLayers;
};

MM_NAMESPACE_END()
