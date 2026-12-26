#pragma once

#include "gmk.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

struct SquadNaviParams
{
	gmk::Squad* Squad = nullptr;
	GfObjHandle GameObjHandle;
	float AcceptanceRadius = 0.1f;
	float AcceptanceHeight = 1.0f;
};

class SquadNavi
{
public:
	SquadNavi();
	~SquadNavi();
	void Create(const gmk::SquadNaviParams& InParams);
	void Dispose();
	void Clear();
	void Update(const mm::Vec3& InPosition) const;
	void SetMemberIndex(uint32 InIndex);
	void SetGoalOffset(const mm::Vec3& InOffset);
	bool GetGoalPosRot(mm::Vec3& OutPosition, float& OutRotation) const;
	bool IsValid() const;
	bool IsLeader() const;
	bool IsMember() const;
	bool IsArrived(const mm::Vec3& InPosition) const;
	uint32 GetMemberIndex() const;
	GfObjHandle GetGameObjHandle() const;
	gmk::Squad* GetSquad() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::SquadNavi);
	gmk::SquadNaviParams Params;
	uint32 MemberIndex = NO_INDEX;
	mm::Vec3 GoalOffset = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
