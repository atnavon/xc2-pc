#pragma once

#include "gmk.h"

#include "Acc.h"

#include "mm/Function.h"
#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(gmk)

struct SquadParams
{
	uint32 SetId = 0;
	uint32 LeaderObjIndex = 0;
	uint32 MemberCount = 0;
};

struct SquadMemberInfo
{
	mm::Vec3 Position;
	float Rotation;
	bool bActive = false;
};

class Squad : public mm::RefObj
{
public:
	Squad();
	virtual ~Squad() override;
	void Create(const gmk::SquadParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void UpdatePosRot(bool bInDefault);
	void UpdateMemberPosRotCircle(uint32 InMemberIndex);
	void SetScale(float InScale);
	void AddSquadNavi(gmk::SquadNavi* InSquadNavi);
	void RemoveSquadNavi(gmk::SquadNavi* InSquadNavi);
	void SeqInit(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);
	bool IsValid() const;
	uint32 GetMemberCount() const;
	gmk::ObjSquadLeader* GetSquadLeader() const;
	void GetPosRot(mm::Vec3& OutPosition, float& OutRotation, uint32 InMemberIndex) const;
	bool GetPosRot(mm::Vec3& OutPosition, float& OutRotation, const mm::Mat44& InMatrix, uint32 InMemberIndex) const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::Squad);
	gmk::SquadParams Params;
	float Scale = 1.0f;
	gmk::Acc LeaderAcc;
	uint32 MemberCount = 0;
	mm::IntrusiveList<gmk::SquadNavi> SquadNavis;
	mm::Vector<gmk::SquadMemberInfo> MemberInfos;
	mm::MemberFunction<void(gmk::Squad::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
