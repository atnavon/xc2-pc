#pragma once

#include "gmk.h"

#include "NpcGroup.h"

#include "mm/Vector.h"

MM_NAMESPACE(gmk)

class NpcManager : public mm::NoCopy
{
public:
	explicit NpcManager(uint32 InFrameUpdateCount);
	~NpcManager();
	void Create();
	void Dispose();
	void Update();
	void UpdateImmediate();
	void SetFrameUpdateCount(uint32 InCount);
	void SetSpawnNpc(bool bInEnable);
	void AddNpc(gmk::Npc* InNpc);
	void RemoveNpc(gmk::Npc* InNpc);
	gmk::NpcGroup& GetGroup(uint32 InIndex);
	gmk::NpcGroup& GetGroupById(uint32 InNpcId);
	uint32 GetGroupCount() const;

private:
	uint32 FirstNpcId = 0;
	uint32 FrameUpdateCount = 0;
	uint32 UpdateIndex = 0;
	bool bSpawn = true;
	mm::Vector<gmk::NpcGroup> Groups;
};

MM_NAMESPACE_END()
