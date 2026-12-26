#include "BdatManager.h"

#include "Language.h"

#include "bdat/Manager.h"

#include "ml/File.h"

#include "mm/Path.h"

bool fw::BdatManager::LoadArchive(uint32 InLayerIndex, mm::MemHandle InMemHandle, const char* InFileName)
{
	return Get().LoadArchiveImpl(InLayerIndex, InMemHandle, InFileName);
}

void fw::BdatManager::LoadArchive(uint32 InLayerIndex, void* InData)
{
	Get().LoadArchiveImpl(InLayerIndex, InData);
}

void fw::BdatManager::UnloadArchive(uint32 InLayerIndex)
{
	Get().UnloadArchiveImpl(InLayerIndex);
}

bool fw::BdatManager::IsArchiveExist(uint32 InLayerIndex)
{
	return Get().IsArchiveExistImpl(InLayerIndex);
}

bool fw::BdatManager::IsArchiveLoaded(uint32 InLayerIndex)
{
	return Get().IsArchiveLoadedImpl(InLayerIndex);
}

const bdat::Sheet* fw::BdatManager::GetSheet(const char* InName)
{
	uint32 NameHash = mm::String::Hash(InName);

	const fw::BdatSheetInfo* SheetInfo = This->SheetInfos.Find(NameHash);

	if (not SheetInfo)
	{
		return nullptr;
	}

	return SheetInfo->Sheet;
}

fw::BdatManager::BdatManager()
{
	SheetInfos.Initialize(fw::Mem_Proc);
}

bool fw::BdatManager::Finalize()
{
	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		UnloadArchiveImpl(i);
	}

	SheetInfos.Finalize();

	return true;
}

void fw::BdatManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		UpdateLayer(i);
	}
}

void fw::BdatManager::UpdateLayer(uint32 InLayerIndex)
{
	fw::BdatLayer& Layer = Layers[InLayerIndex];

	if (not Layer.File and not Layer.Data)
	{
		return;
	}

	if (Layer.State == fw::BdatLayerState_ReadStarted)
	{
		if (Layer.Data or Layer.File->GetData())
		{
			Layer.State = fw::BdatLayerState_ReadComplete;
		}
	}
	else if (Layer.State == fw::BdatLayerState_ReadComplete)
	{
		void* BinData = nullptr;

		if (Layer.File)
		{
			BinData = Layer.File->GetData();
		}
		else
		{
			BinData = Layer.Data;
		}

		bdat::Manager::RegisterArchive(InLayerIndex, BinData);

		uint32 SheetCount = bdat::Manager::GetSheetCount(InLayerIndex);

		for (uint32 i = 0; i < SheetCount; ++i)
		{
			const bdat::Sheet* Sheet = bdat::Manager::GetSheet(InLayerIndex, i);
			const char* SheetName = bdat::Manager::GetSheetName(InLayerIndex, i);
			uint32 SheetHashKey = mm::String::Hash(SheetName);

			if (SheetInfos.Contains(SheetHashKey))
			{
				continue;
			}

			fw::BdatSheetInfo& SheetInfo = SheetInfos[SheetHashKey];

			SheetInfo.FileName = Layer.FileName;
			SheetInfo.Name = SheetName;
			SheetInfo.Sheet = Sheet;
			SheetInfo.LayerIndex = InLayerIndex;
		}

		Layer.State = fw::BdatLayerState_Loaded;
	}
}

bool fw::BdatManager::LoadArchiveImpl(uint32 InLayerIndex, mm::MemHandle InMemHandle, const char* InFileName)
{
	fw::BdatLayer& Layer = Layers[InLayerIndex];

	if (Layer.File or Layer.Data)
	{
		if (Layer.FileName.Equals(InFileName) and Layer.LanguageFolder.Equals(fw::Language::GetTextFolder()))
		{
			return true;
		}

		UnloadArchiveImpl(InLayerIndex);
	}

	mm::Str256 Path = MakePath(InFileName);

	mm::Path::Normalize(Path);

	ml::File* File = mm::New<ml::File>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc);

	if (File)
	{
		if (File->ReadAsync(InMemHandle, Path))
		{
			Layer.State = fw::BdatLayerState_ReadStarted;
			Layer.Path = Path;
			Layer.FileName = InFileName;
			Layer.LanguageFolder = fw::Language::GetTextFolder();
			Layer.FileNameHash = mm::String::Hash(InFileName);
			Layer.Data = nullptr;
			Layer.File = File;
			Layer.MemHandle = InMemHandle;
		}
		else
		{
			mm::SafeRelease(File);
		}
	}

	return File != nullptr;
}

void fw::BdatManager::LoadArchiveImpl(uint32 InLayerIndex, void* InData)
{
	fw::BdatLayer& Layer = Layers[InLayerIndex];

	if (Layer.File or Layer.Data)
	{
		if (Layer.Data == InData)
		{
			return;
		}

		UnloadArchiveImpl(InLayerIndex);
	}

	Layer.State = fw::BdatLayerState_ReadComplete;
	Layer.Data = InData;
	Layer.LanguageFolder = fw::Language::GetTextFolder();

	UpdateLayer(InLayerIndex);
}

void fw::BdatManager::UnloadArchiveImpl(uint32 InLayerIndex)
{
	fw::BdatLayer& Layer = Layers[InLayerIndex];

	if (not Layer.File and not Layer.Data)
	{
		return;
	}

	if (Layer.State == fw::BdatLayerState_Loaded)
	{
		uint32 SheetCount = bdat::Manager::GetSheetCount(InLayerIndex);

		for (uint32 i = 0; i < SheetCount; ++i)
		{
			const char* SheetName = bdat::Manager::GetSheetName(InLayerIndex, i);
			uint32 SheetHashKey = mm::String::Hash(SheetName);

			if (SheetInfos[SheetHashKey].LayerIndex == InLayerIndex)
			{
				SheetInfos.Remove(SheetHashKey);
			}
		}
	}

	bdat::Manager::UnregisterArchive(InLayerIndex);

	mm::SafeRelease(Layer.File);

	Layer = fw::BdatLayer();
}

bool fw::BdatManager::IsArchiveExistImpl(uint32 InLayerIndex) const
{
	const fw::BdatLayer& Layer = Layers[InLayerIndex];

	return Layer.File or Layer.Data;
}

bool fw::BdatManager::IsArchiveLoadedImpl(uint32 InLayerIndex) const
{
	if (not IsArchiveExistImpl(InLayerIndex))
	{
		return false;
	}

	return Layers[InLayerIndex].State == fw::BdatLayerState_Loaded;
}

mm::Str256 fw::BdatManager::MakePath(const char* InFileName) const
{
	mm::Str256 NewPath;

	NewPath.Append("bdat/");

	if (mm::String::Contains(InFileName, "_ms."))
	{
		NewPath.Append(fw::Language::GetTextFolder());
		NewPath.Append('/');
	}

	NewPath.Append(InFileName);

	return NewPath;
}
