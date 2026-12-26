#pragma once

#include "event.h"

#include "IResourceListener.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum ModelType : uint32
{
	ModelType_Model,
	ModelType_Stream,
	ModelType_GameObj,
	ModelType_Ghost,
};

enum ModelGameObjType : uint32
{
	ModelGameObjType_None,
	ModelGameObjType_Driver,
	ModelGameObjType_Blade,
	ModelGameObjType_Npc,
	ModelGameObjType_Enemy,
	ModelGameObjType_Weapon,
};

struct ModelGameObjParams
{
	bool bUseHood = false;
	uint8 WeaponHand = GF_HAND_RIGHT;
	uint32 BladeId = 0;
};

enum ModelFlag : uint8
{
	ModelFlag_Cutscene,
	ModelFlag_Ghost,
	ModelFlag_LoadingModel,
	ModelFlag_LoadingArchive,
	ModelFlag_COUNT,
};

MM_ENUM_BITMAP(ModelFlag, ModelFlags);

struct ModelFileInfo
{
	mm::Str64 ModelPath;
	void* ModelData = nullptr;
	uint32 ModelSize = 0;
	mm::Str64 ArchivePath;
	void* ArchiveData = nullptr;
	uint32 ArchiveSize = 0;
};

class Model : public mm::NoCopy, public IResourceListener
{
public:
	Model();
	explicit Model(const char* InPath, bool bInCutscene, uint32 InViewIndex);
	explicit Model(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex);
	explicit Model(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex);
	virtual ~Model() override;
	virtual void IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams) override;
	void Update();
	void SetReuseIndex(int32 InIndex, bool bInEnable);
	void SetupModel(const event::ModelFileInfo& InFileInfo);
	void SetupModel(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams);
	event::ModelGameObjType GetGameObjType() const;
	uint32 GetGameObjId() const;
	GfEventModel* GetGameModel() const;
	GfObjHandle GetGameObjHandle() const;
	uint8 GetWeaponHand() const;
	bool IsCutscene() const;
	bool IsLoading() const;
	bool IsBusy() const;
	bool IsReserve(int32 InReuseIndex = NO_INDEX) const;
	bool IsSame();
	bool IsSame(const char* InPath, bool bInCutscene, uint32 InViewIndex);
	bool IsSame(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex);
	bool IsSame(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex);

private:
	event::ModelType Type = event::ModelType_Model;
	event::ModelFlags Flags;
	uint32 ViewIndex = 0;
	uint32 ReuseBitmap = 0;
	event::ModelGameObjType GameObjType = event::ModelGameObjType_None;
	uint32 GameObjId = 0;
	event::ModelGameObjParams GameObjParams;
	ml::DrMdoStreamObj* StreamObj = nullptr;
	GfObjHandle GameObjHandle;
	GfEventModel* GameModel = nullptr;
	int32 GameModelBusyFrameCounter = 0;
	event::ModelFileInfo FileInfo;
	mm::Str64 Path;
};

MM_NAMESPACE_END()
