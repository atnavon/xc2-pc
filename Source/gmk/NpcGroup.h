#pragma once

#include "gmk.h"

#include "gf/GfQuestCommon.h"

MM_NAMESPACE(gmk)

struct NpcGroupParams
{
	uint32 NpcId = 0;
	const bdat::Sheet* Sheet = nullptr;
};

class NpcGroup
{
public:
	NpcGroup();
	~NpcGroup();
	void Create(const gmk::NpcGroupParams& InParams);
	void Dispose();
	void Update(bool bInSpawn);
	void AddNpc(gmk::Npc* InNpc);
	void RemoveNpc(gmk::Npc* InNpc);
	void SetActiveNpc(gmk::Npc* InNpc);
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	uint32 GetNpcId() const;
	GfObjHandle GetGameObjHandle() const;
	GfQuestHandle GetQuestHandle() const;
	gmk::Npc* GetActiveNpc() const;
	bool IsValid() const;

protected:
	gmk::NpcGroupParams Params;
	mm::IntrusiveList<gmk::Npc>* Npcs = nullptr;
	gmk::Npc* ActiveNpc = nullptr;
	GfObjHandle GameObjHandle;
	GfQuestHandle QuestHandle;
	uint16 ShopId = 0;
	uint16 MountPoint = 0;
	uint16 MountObject = 0;
	uint16 MountPoint2 = 0;
	uint16 MountObject2 = 0;
};

MM_NAMESPACE_END()
