#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/InlineString.h"
#include "mm/Map.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

enum BdatLayerState : uint32
{
	BdatLayerState_None,
	BdatLayerState_ReadStarted,
	BdatLayerState_ReadComplete,
	BdatLayerState_Loaded,
};

struct BdatLayer
{
	fw::BdatLayerState State = fw::BdatLayerState_None;
	mm::Str256 Path;
	mm::Str32 FileName;
	mm::Str16 LanguageFolder;
	uint32 FileNameHash = 0;
	void* Data = nullptr;
	ml::File* File = nullptr;
	mm::MemHandle MemHandle;
};

struct BdatSheetInfo
{
	mm::Str32 FileName;
	mm::Str64 Name;
	const bdat::Sheet* Sheet;
	uint32 LayerIndex;
};

class BdatManager : public fw::Manager, public mm::PtrSingleton<fw::BdatManager>
{
public:
	static bool LoadArchive(uint32 InLayerIndex, mm::MemHandle InMemHandle, const char* InFileName);
	static void LoadArchive(uint32 InLayerIndex, void* InData);
	static void UnloadArchive(uint32 InLayerIndex);
	static bool IsArchiveExist(uint32 InLayerIndex);
	static bool IsArchiveLoaded(uint32 InLayerIndex);
	static const bdat::Sheet* GetSheet(const char* InName);

	BdatManager();
	virtual bool Finalize() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateLayer(uint32 InLayerIndex);
	bool LoadArchiveImpl(uint32 InLayerIndex, mm::MemHandle InMemHandle, const char* InFileName);
	void LoadArchiveImpl(uint32 InLayerIndex, void* InData);
	void UnloadArchiveImpl(uint32 InLayerIndex);
	bool IsArchiveExistImpl(uint32 InLayerIndex) const;
	bool IsArchiveLoadedImpl(uint32 InLayerIndex) const;
	mm::Str256 MakePath(const char* InFileName) const;

private:
	static constexpr uint32 LAYER_MAX = 16;

	fw::BdatLayer Layers[LAYER_MAX];
	mm::Map<uint32, fw::BdatSheetInfo> SheetInfos;
};

MM_NAMESPACE_END()
