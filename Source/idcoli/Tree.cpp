#include "Tree.h"

#include "AABB.h"

idcoli::Tree::Tree()
{
	Update();
}

idcoli::Tree::~Tree()
{
}

void idcoli::Tree::Begin()
{
	idcoli::AABB::CreateAABB(GridAABB, ObjAABB);

	Update();

	idcoli::AABB::Invalidate(ObjAABB);

	bAnyObj = false;
}

static float SnapMax(float InValue)
{
	return mm::Math::Ceil(mm::Math::FDiv(mm::Math::Trunc(InValue) + 1, 32.0f)) * 32;
}

static float SnapMin(float InValue)
{
	return mm::Math::Floor(mm::Math::FDiv(mm::Math::Trunc(InValue) - 1, 32.0f)) * 32;
}

void idcoli::Tree::End()
{
	if (bAnyObj)
	{
		ObjAABB.Max.X = SnapMax(ObjAABB.Max.X);
		ObjAABB.Max.Y = SnapMax(ObjAABB.Max.Y);
		ObjAABB.Max.Z = SnapMax(ObjAABB.Max.Z);
		ObjAABB.Min.X = SnapMin(ObjAABB.Min.X);
		ObjAABB.Min.Y = SnapMin(ObjAABB.Min.Y);
		ObjAABB.Min.Z = SnapMin(ObjAABB.Min.Z);
		ObjAABB.Max = ObjAABB.Min + mm::Vec3::Max(ObjAABB.Max - ObjAABB.Min, mm::Vec3(idcoli::TREE_GRID_MIN));
	}
	else
	{
		idcoli::AABB::CreateSphere(ObjAABB, mm::Vec3::Zero, idcoli::TREE_GRID_MIN);
	}
}

void idcoli::Tree::Update()
{
	mm::Vec2 BoundsSize = mm::Vec2(GridAABB.Max - GridAABB.Min);

	GridBitmap.Clear();
	GridCellBitmap.Clear();

	for (uint32 i = 0; i < idcoli::TREE_GRID_COUNT; ++i)
	{
		mm::Vec2 CellSize = BoundsSize / mm::Vec2(idcoli::TREE_GRID_SIZES[i]);

		GridCellSizes[i] = CellSize;
		GridCellPadding[i] = GridCellSizes[i] * 0.2f;

		if (mm::Vec2::AllGreaterThan(mm::Vec2::Abs(CellSize), mm::Vec2::One))
		{
			GridCellSizesRcp[i] = mm::Vec2::One / CellSize;
			GridBitmap.Set(i);
		}
		else
		{
			GridCellSizesRcp[i] = mm::Vec2::One;
		}
	}

	mm::Mem::Zero(GridCellLists);
}

static void ListAdd(idcoli::TreeCellList& InList, idcoli::TreeObj* InObj)
{
	if (InList.Tail)
	{
		InObj->Prev = InList.Tail;

		InList.Tail->Next = InObj;
		InList.Tail = InObj;
	}
	else
	{
		InObj->Prev = nullptr;

		InList.Head = InObj;
		InList.Tail = InObj;
	}

	InObj->Next = nullptr;
}

static void ListRemove(idcoli::TreeCellList& InList, idcoli::TreeObj* InObj)
{
	if (InObj->Next)
	{
		InObj->Next->Prev = InObj->Prev;
	}

	if (InObj->Prev)
	{
		InObj->Prev->Next = InObj->Next;
	}

	if (not InObj->Prev)
	{
		InList.Head = InObj->Next;
	}

	if (not InObj->Next)
	{
		InList.Tail = InObj->Prev;
	}

	InObj->Prev = nullptr;
	InObj->Next = nullptr;
}

uint32 idcoli::Tree::Add(idcoli::TreeObj* InObj, const idcoli::AABB& InAABB)
{
	bAnyObj = true;

	idcoli::AABB::AddAABB(ObjAABB, InAABB);

	mm::Vec2 CellMax = mm::Vec2(InAABB.Max - GridAABB.Min);
	mm::Vec2 CellMin = mm::Vec2(InAABB.Min - GridAABB.Min);

	for (uint32 i = idcoli::TREE_GRID_COUNT - 1; i > 0; --i)
	{
		if (GridBitmap.Test(i))
		{
			uint32 CellX = mm::Math::Trunc((CellMin.X + ((CellMax.X - CellMin.X) * 0.5f)) * GridCellSizesRcp[i].X);

			if (CellX >= idcoli::TREE_GRID_SIZES[i])
			{
				continue;
			}

			uint32 CellY = mm::Math::Trunc((CellMin.Y + ((CellMax.Y - CellMin.Y) * 0.5f)) * GridCellSizesRcp[i].Y);

			if (CellY >= idcoli::TREE_GRID_SIZES[i])
			{
				continue;
			}

			uint32 CellIndex = GetCellIndex(i, CellX, CellY);

			ActivateCell(i, CellX, CellY);

			if (mm::Vec2::IsInside(CellMin, CellMax, GridCellBounds[CellIndex].Min, GridCellBounds[CellIndex].Max))
			{
				ListAdd(GridCellLists[CellIndex], InObj);

				return CellIndex;
			}
		}
	}

	ActivateCell(0, 0, 0);

	ListAdd(GridCellLists[0], InObj);

	return 0;
}

void idcoli::Tree::Remove(idcoli::TreeObj* InObj, uint32 InCellIndex)
{
	if (GridCellBitmap.Test(InCellIndex))
	{
		ListRemove(GridCellLists[InCellIndex], InObj);
	}
}

void idcoli::Tree::ActivateCell(uint32 InGridIndex, uint32 InX, uint32 InY)
{
	uint32 CellIndex = GetCellIndex(InGridIndex, InX, InY);

	if (not GridCellBitmap.Test(CellIndex))
	{
		GridCellBounds[CellIndex].Min = (GridCellSizes[InGridIndex] * mm::Vec2(InX, InY)) - GridCellPadding[InGridIndex];
		GridCellBounds[CellIndex].Max = (GridCellSizes[InGridIndex] * mm::Vec2(InX, InY)) + GridCellSizes[InGridIndex] + GridCellPadding[InGridIndex];

		GridCellBitmap.Set(CellIndex);
	}
}

idcoli::TreeIterator idcoli::Tree::IterStart(const idcoli::AABB& InAABB)
{
	idcoli::TreeIterator Iter;

	Iter.GridIndex = idcoli::TREE_GRID_COUNT;

	mm::Vec2 CellMax = mm::Vec2(InAABB.Max - GridAABB.Min);
	mm::Vec2 CellMin = mm::Vec2(InAABB.Min - GridAABB.Min);

	for (int32 i = idcoli::TREE_GRID_COUNT - 1; i >= 0; --i)
	{
		idcoli::GridIterator& GridIter = Iter.Grids[i];

		GridIter.Obj = nullptr;
		GridIter.StartX = 1;
		GridIter.StartY = 1;
		GridIter.EndX = 0;
		GridIter.EndY = 0;
		GridIter.X = NO_INDEX;
		GridIter.Y = NO_INDEX;

		if (not GridBitmap.Test(i))
		{
			continue;
		}

		int32 GridSize = idcoli::TREE_GRID_SIZES[i];
		int32 StartX = mm::Math::Trunc((CellMin.X - GridCellPadding[i].X) * GridCellSizesRcp[i].X);
		int32 StartY = mm::Math::Trunc((CellMin.Y - GridCellPadding[i].Y) * GridCellSizesRcp[i].Y);

		if (StartX >= GridSize or StartY >= GridSize)
		{
			continue;
		}

		int32 EndX = mm::Math::Trunc((CellMax.X + GridCellPadding[i].X) * GridCellSizesRcp[i].X);
		int32 EndY = mm::Math::Trunc((CellMax.Y + GridCellPadding[i].Y) * GridCellSizesRcp[i].Y);

		if (EndX < 0 or EndY < 0)
		{
			continue;
		}

		Iter.GridIndex = i;

		GridIter.StartX = mm::Math::Max(StartX, 0);
		GridIter.StartY = mm::Math::Max(StartY, 0);
		GridIter.EndX = mm::Math::Min(EndX, GridSize - 1);
		GridIter.EndY = mm::Math::Min(EndY, GridSize - 1);
	}

	return Iter;
}

void* idcoli::Tree::IterNext(idcoli::TreeIterator& InIter)
{
	if (InIter.GridIndex >= idcoli::TREE_GRID_COUNT)
	{
		return nullptr;
	}

	idcoli::GridIterator& GridIter = InIter.Grids[InIter.GridIndex];

	if (GridIter.Obj)
	{
		GridIter.Obj = GridIter.Obj->Next;
	}

	while (not GridIter.Obj)
	{
		if (GridIter.X == NO_INDEX)
		{
			GridIter.X = GridIter.StartX;
			GridIter.Y = GridIter.StartY;

			if (GridIter.StartX > GridIter.EndX or GridIter.StartY > GridIter.EndY)
			{
				InIter.GridIndex++;

				return IterNext(InIter);
			}
		}
		else if (GridIter.X < GridIter.EndX)
		{
			GridIter.X++;
		}
		else if (GridIter.Y < GridIter.EndY)
		{
			GridIter.X = GridIter.StartX;
			GridIter.Y++;
		}
		else
		{
			InIter.GridIndex++;

			return IterNext(InIter);
		}

		GridIter.Obj = GridCellLists[GetCellIndex(InIter.GridIndex, GridIter.X, GridIter.Y)].Head;
	}

	return GridIter.Obj->Data;
}

uint32 idcoli::Tree::GetCellIndex(uint32 InGridIndex, uint32 InX, uint32 InY) const
{
	return idcoli::TREE_GRID_OFFSETS[InGridIndex] + InX + (InY * idcoli::TREE_GRID_SIZES[InGridIndex]);
}
