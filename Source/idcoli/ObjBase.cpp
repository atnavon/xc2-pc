#include "ObjBase.h"

idcoli::ObjBase::ObjBase(idcoli::Tree* InTree)
{
	Tree = InTree;
	TreeObj.Data = this;
}

idcoli::ObjBase::~ObjBase()
{
}

void idcoli::ObjBase::SizeUpdate()
{
	idcoli::Primitive::CreateBase(BasePrimitiveType, PrimitiveType, Primitive, Matrix, Size);
	idcoli::AABB::Invalidate(AABB);
	idcoli::Primitive::AddBounds(AABB, PrimitiveType, Primitive);
}

void idcoli::ObjBase::UpdateQueryTree()
{
	if (IsActive())
	{
		TreeCellIndex = Tree->Add(&TreeObj, AABB);
	}
	else
	{
		TreeCellIndex = NO_INDEX;
	}
}

void idcoli::ObjBase::ReleaseQueryTree()
{
	if (TreeCellIndex != NO_INDEX)
	{
		Tree->Remove(&TreeObj, TreeCellIndex);
	}
}

void idcoli::ObjBase::SetMatrix(const mm::Mat44& InMatrix)
{
	Matrix = InMatrix;
	Flags.Set(idcoli::ObjFlag_PendingMatrixEven + idcoli::DblNext);
}

void idcoli::ObjBase::SetMatrixNow(const mm::Mat44& InMatrix)
{
	SetMatrix(InMatrix);
	SizeUpdate();
}

void idcoli::ObjBase::SetOffMaterialPropertyBitmap(uint32 InBitmap)
{
	OffMaterialPropertyBitmap = InBitmap;
}

const idcoli::AABB& idcoli::ObjBase::GetAABB() const
{
	return AABB;
}

idcoli::PrimitiveType idcoli::ObjBase::GetPrimitiveType() const
{
	return PrimitiveType;
}

const idcoli::Primitive& idcoli::ObjBase::GetPrimitive() const
{
	return Primitive;
}

uint32 idcoli::ObjBase::GetOffMaterialPropertyBitmap() const
{
	return OffMaterialPropertyBitmap;
}
