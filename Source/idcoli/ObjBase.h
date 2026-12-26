#pragma once

#include "idcoli.h"

#include "Obj.h"
#include "Primitive.h"
#include "Tree.h"

MM_NAMESPACE(idcoli)

class ObjBase : public idcoli::Obj
{
public:
	explicit ObjBase(idcoli::Tree* InTree);
	virtual ~ObjBase() override;
	virtual void SizeUpdate();
	void UpdateQueryTree();
	void ReleaseQueryTree();
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetMatrixNow(const mm::Mat44& InMatrix);
	void SetOffMaterialPropertyBitmap(uint32 InBitmap);
	const idcoli::AABB& GetAABB() const;
	idcoli::PrimitiveType GetPrimitiveType() const;
	const idcoli::Primitive& GetPrimitive() const;
	uint32 GetOffMaterialPropertyBitmap() const;

protected:
	idcoli::AABB AABB = { mm::Vec3::One, mm::Vec3(-1.0f) };
	mm::Mat44 Matrix = mm::Mat44::Identity;
	mm::Vec3 Size = mm::Vec3(0.5f, 2.0f, 0.5f);
	idcoli::PrimitiveType BasePrimitiveType = idcoli::PrimitiveType_CharCapsule;
	idcoli::PrimitiveType PrimitiveType = idcoli::PrimitiveType_CharCapsule;
	uint32 OffMaterialPropertyBitmap = 0;
	idcoli::Primitive Primitive;
	idcoli::Tree* Tree = nullptr;
	idcoli::TreeObj TreeObj;
	uint32 TreeCellIndex = NO_INDEX;
};

MM_NAMESPACE_END()
