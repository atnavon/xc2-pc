#pragma once

#include "idcoli.h"

#include "AABB.h"

#include "mm/InlineBitmap.h"

MM_NAMESPACE(idcoli)

static constexpr float TREE_GRID_MIN = 64.0f;
static constexpr uint32 TREE_GRID_SIZES[] = { 1, 2, 4, 8, 16 };
static constexpr uint32 TREE_GRID_OFFSETS[] = { 0, 1, 5, 21, 85 };
static constexpr uint32 TREE_GRID_COUNT = 5;
static constexpr uint32 TREE_GRID_CELL_COUNT = 341;

struct TreeObj
{
	idcoli::TreeObj* Next = nullptr;
	idcoli::TreeObj* Prev = nullptr;
	void* Data = nullptr;
};

struct TreeCellList
{
	idcoli::TreeObj* Head = nullptr;
	idcoli::TreeObj* Tail = nullptr;
};

struct TreeCellBounds
{
	mm::Vec2 Max;
	mm::Vec2 Min;
};

struct GridIterator
{
	uint32 X;
	uint32 Y;
	uint32 StartX;
	uint32 StartY;
	uint32 EndX;
	uint32 EndY;
	idcoli::TreeObj* Obj;
};

struct TreeIterator
{
	uint32 GridIndex = 0;
	idcoli::GridIterator Grids[idcoli::TREE_GRID_COUNT];
};

class Tree : public mm::NoCopy
{
public:
	Tree();
	~Tree();
	void Begin();
	void End();
	void Update();
	uint32 Add(idcoli::TreeObj* InObj, const idcoli::AABB& InAABB);
	void Remove(idcoli::TreeObj* InObj, uint32 InCellIndex);
	void ActivateCell(uint32 InGridIndex, uint32 InX, uint32 InY);
	idcoli::TreeIterator IterStart(const idcoli::AABB& InAABB);
	void* IterNext(idcoli::TreeIterator& InIter);
	uint32 GetCellIndex(uint32 InGridIndex, uint32 InX, uint32 InY) const;

	template <typename TType>
	TType* IterNext(idcoli::TreeIterator& InIter)
	{
		return mm::Cast<TType>(IterNext(InIter));
	}

private:
	bool bAnyObj = false;
	idcoli::AABB ObjAABB = { mm::Vec3(idcoli::TREE_GRID_MIN), mm::Vec3(-idcoli::TREE_GRID_MIN) };
	idcoli::AABB GridAABB = { mm::Vec3(idcoli::TREE_GRID_MIN), mm::Vec3(-idcoli::TREE_GRID_MIN) };
	mm::Vec2 GridCellSizes[idcoli::TREE_GRID_COUNT];
	mm::Vec2 GridCellSizesRcp[idcoli::TREE_GRID_COUNT];
	mm::Vec2 GridCellPadding[idcoli::TREE_GRID_COUNT];
	mm::InlineBitmap<idcoli::TREE_GRID_COUNT> GridBitmap;
	mm::InlineBitmap<idcoli::TREE_GRID_CELL_COUNT> GridCellBitmap;
	idcoli::TreeCellList GridCellLists[idcoli::TREE_GRID_CELL_COUNT];
	idcoli::TreeCellBounds GridCellBounds[idcoli::TREE_GRID_CELL_COUNT];
};

MM_NAMESPACE_END()
