#pragma once

#include "idcoli.h"

#include "ObjData.h"

MM_NAMESPACE(idcoli)

static constexpr uint32 SWEEP_AXIS_COUNT = 2;
static constexpr uint32 SWEEP_AABB_AXIS[] = { 0, 2 };

struct SweepIterator
{
	idcoli::ObjChar* SweepNext;
	idcoli::ObjChar* SweepPrev;
	uint32 Axis;
	uint32 AABBAxis;
	float ContactOffset;
};

class ObjChar : public idcoli::ObjData
{
public:
	explicit ObjChar(idcoli::Tree* InTree);
	virtual ~ObjChar() override;
	virtual void Update() override;
	void CreateSphere(float InRadius);
	void CreateCapsule(float InHeight, float InRadius, bool bInInvert);
	void CreateBox(const mm::Vec3& InSize, bool bInInvert);
	void CreateCharacter(float InHeight, float InRadius);
	void SetAdsorption(float InAdsorption);
	float GetAdsorption() const;
	bool TestCheckSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestCheckCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestCheckBox(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestCheckLine(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestResultSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestResultCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestResultLine(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestTypeSphere(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::CheckType InType) const;
	bool TestTypeCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::CheckType InType) const;
	bool TestTypeLine(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::CheckType InType) const;
	bool IsTestValid(const idcoli::Result& InResult, const idcoli::Input& InInput) const;
	void SetSweepPriority(uint32 InPriority);
	bool SweepUpdate();
	bool SweepUpdate(uint32 InAxis);
	void SweepTreeMax(uint32 InAxis);
	void SweepPush(idcoli::ObjChar* InObj);
	void SweepPush(idcoli::ObjChar* InObj, uint32 InAxis);
	void SweepPop();
	void SweepPop(uint32 InAxis);
	idcoli::SweepIterator SweeepIterStart(uint32 InAxis, float InContactOffset);
	idcoli::ObjChar* SweepIterNext(idcoli::SweepIterator& InIter);
	idcoli::ObjChar* GetSweepNext(uint32 InAxis) const;
	idcoli::ObjChar* GetSweepPrev(uint32 InAxis) const;
	bool IsSweepUpdate() const;
	uint32 GetSweepPriority() const;

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(idcoli::ObjChar);
	float Adsorption = 0.05f;
	uint32 SweepPriority = 100;
	float SweepMax[idcoli::SWEEP_AXIS_COUNT] = {};
	idcoli::ObjChar* SweepNext[idcoli::SWEEP_AXIS_COUNT] = {};
	idcoli::ObjChar* SweepPrev[idcoli::SWEEP_AXIS_COUNT] = {};
};

MM_NAMESPACE_END()
