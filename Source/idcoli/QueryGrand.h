#pragma once

#include "idcoli.h"

#include "mm/Function.h"

MM_NAMESPACE(idcoli)

class QueryGrand : public mm::NoCopy
{
public:
	explicit QueryGrand(const idcoli::GrandWork* InGrandWork);
	explicit QueryGrand(const idcoli::GrandWork* InGrandWork, const idcoli::bin::InstanceData* InInstanceData);
	~QueryGrand();
	bool TestSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall);
	bool TestCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall);
	bool TestLine(idcoli::Result& InResult, const idcoli::Input& InInput);
	bool TestWallSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj);
	bool TestWallCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj);
	bool TestCheck();
	bool TestResult();
	bool TestWall(bool bInMoveObj);
	bool InstTreeCheck(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo);
	bool BoundsMinSize(const idcoli::AABB& InBounds);
	bool BoundsLine(const idcoli::AABB& InBounds);
	bool BoundsBounds(const idcoli::AABB& InBounds);
	bool TreeTestCheck(uint32 InIndex);
	bool TreeTestResult(uint32 InIndex);
	bool PoliLine(uint32 InIndex);
	bool PoliSphere(uint32 InIndex);
	bool PoliCapsule(uint32 InIndex);
	bool InstLine(uint32 InIndex);
	bool InstSphere(uint32 InIndex);
	bool InstCapsule(uint32 InIndex);
	bool InstTreeLine(const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo);
	bool InstTreeSphere(const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo);
	bool InstTreeCapsule(const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo);
	bool LengthLine(float InLength);
	bool LengthSphere(float InLength);
	bool LengthWallSphere(float InLength);
	void HitNear(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance);
	void HitNearInst(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance);
	void Hit(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance);
	void HitInst(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance);
	void ForceNo(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli);
	void Force(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli);
	void ForceInst(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli);
	mm::Vec3 UnpackNormal(const idcoli::bin::Normal* InNormal);

private:
	const idcoli::GrandWork* Work = nullptr;
	idcoli::Result* Result = nullptr;
	const idcoli::Input* Input = nullptr;
	const idcoli::bin::InstanceData* InstanceData = nullptr;
	mm::MemberFunction<bool(idcoli::QueryGrand::*)(const idcoli::AABB&)> BoundsCheckFunc;
	mm::MemberFunction<bool(idcoli::QueryGrand::*)(uint32)> TreeCheckFunc;
	mm::MemberFunction<bool(idcoli::QueryGrand::*)(uint32)> PoliCheckFunc;
	mm::MemberFunction<bool(idcoli::QueryGrand::*)(uint32)> InstCheckFunc;
	mm::MemberFunction<bool(idcoli::QueryGrand::*)(const idcoli::bin::InstanceData*, const idcoli::bin::InstanceInfo*)> InstTreeCheckFunc;
	mm::MemberFunction<bool(idcoli::QueryGrand::*)(float)> LengthCheckFunc;
	mm::MemberFunction<bool(idcoli::QueryGrand::*)(float)> LengthCheck2Func;
	mm::MemberFunction<void(idcoli::QueryGrand::*)(idcoli::Hit&, const idcoli::bin::Poli*, float)> HitFunc;
	mm::MemberFunction<void(idcoli::QueryGrand::*)(idcoli::Hit&, const idcoli::bin::Poli*, float)> HitInstFunc;
	mm::MemberFunction<void(idcoli::QueryGrand::*)(idcoli::Hit&, const idcoli::bin::Poli*)> ForceFunc;
	mm::MemberFunction<void(idcoli::QueryGrand::*)(idcoli::Hit&, const idcoli::bin::Poli*)> ForceInstFunc;
};

MM_NAMESPACE_END()
