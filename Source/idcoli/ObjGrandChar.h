#pragma once

#include "idcoli.h"

#include "AABB.h"
#include "GrandBinary.h"
#include "Obj.h"

MM_NAMESPACE(idcoli)

struct ObjGrandCharPart
{
	idcoli::bin::InstanceData InstanceData;
	idcoli::ObjGrand* GrandObj;
	const idcoli::bin::GrandPartData* BinPartData;
	const idcoli::bin::GrandPartInfo* BinPartInfo;
	const void* BinGrandData;
};

class ObjGrandChar : public idcoli::Obj
{
public:
	ObjGrandChar();
	virtual ~ObjGrandChar() override;
	virtual void Update() override;
	void Initialize(const void* InBinData, idcoli::ObjData* InParentObj);
	void Finalize();
	idcoli::ObjData* GetParentObj() const;
	idcoli::ObjGrandCharPart* GetPart(uint32 InIndex);
	bool TestSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestLine(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestWallSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestWallCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool IsTestValid(const idcoli::Result& InResult, const idcoli::Input& InInput) const;

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(idcoli::ObjGrandChar);
	idcoli::AABB AABB = { mm::Vec3::One, mm::Vec3(-1.0f) };
	uint32 PartCount = 0;
	idcoli::ObjGrandCharPart* Parts = nullptr;
	idcoli::ObjData* ParentObj = nullptr;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
