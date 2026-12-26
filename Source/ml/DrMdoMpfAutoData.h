#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

static constexpr uint32 MPF_LAYER_MAX = 5;
static constexpr uint32 MPF_LAYER_POINT_MAX = 48;

enum DrMdoMpfAutoPointListFlag : uint8
{
	DrMdoMpfAutoPointListFlag_Initialized,
	DrMdoMpfAutoPointListFlag_InUse,
	DrMdoMpfAutoPointListFlag_FadingOut,
	DrMdoMpfAutoPointListFlag_AllLevels,
	DrMdoMpfAutoPointListFlag_RangeMedium,
	DrMdoMpfAutoPointListFlag_RangeLong,
	DrMdoMpfAutoPointListFlag_Fading,
	DrMdoMpfAutoPointListFlag_Release,
	DrMdoMpfAutoPointListFlag_RangeShort,
	DrMdoMpfAutoPointListFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoMpfAutoPointListFlag, DrMdoMpfAutoPointListFlags);

enum DrMdoMpfAutoDataFlag : uint8
{
	DrMdoMpfAutoDataFlag_RangeShort,
	DrMdoMpfAutoDataFlag_RangeMedium,
	DrMdoMpfAutoDataFlag_RangeLong,
	DrMdoMpfAutoDataFlag_Update,
	DrMdoMpfAutoDataFlag_ReadingPoliLists,
	DrMdoMpfAutoDataFlag_Reset,
	DrMdoMpfAutoDataFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoMpfAutoDataFlag, DrMdoMpfAutoDataFlags);

class DrMdoMpfAutoData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoMpfAutoData* InBinData);

	DrMdoMpfAutoData();
	~DrMdoMpfAutoData();
	void Initialize(mm::PackedBufferBuilder& InBuilder, const void* InBinBase, const ml::bin::DrMdoMpfAutoData* InBinData);
	void Finalize();
	void ReleasePointLists();
	void UpdateRenderList(const ml::DrCalcViewManager& InViewManager, ml::DrMdoMpfRenderData* InRenderData, ml::DrMdoMpfManager* InMpfManager);
	void UpdatePointLists(uint32 InUnchangedGroupBitmap);
	bool UpdatePoliGroup(int32 InDensity, float InRange, const mm::Vec3& InCameraPos, mm::Vec3& InOutPrevCameraPos);
	bool CheckPoliGrid(float InMinX, float InMaxX, float InMinY, float InMaxY);
	bool CheckPoliTree(const ml::bin::DrMdoMpfAutoPoliTreeNode* InBinNode);
	bool CheckSubTree(const ml::bin::DrMdoMpfAutoSubTreeNode* InBinNode);
	bool GeneratePoliPoints();
	void AddTempPoint();
	bool AddPoliPoint();
	bool AddPoliPointLayer(uint32 InGroupIndex);
	bool AddEmptyPoliPointLayer(bool bInAllLevels);
	void AddPointList(ml::DrMdoMpfAutoPointList* InPointList);
	void GeneratePoliTree(const ml::bin::DrMdoMpfAutoPoliTreeNode* InBinNode);
	bool GeneratePoli(const ml::bin::DrMdoMpfAutoPoli* InBinPoli);
	void GenerateSubTree(const ml::bin::DrMdoMpfAutoSubTreeNode* InBinNode);
	void GenerateSubPoliTree(const ml::bin::DrMdoMpfAutoSubPoliTreeNode* InBinNode);
	bool GenerateSubPoli(const ml::bin::DrMdoMpfAutoSubPoli* InBinPoli);
	void AdvanceGroup();
	void SetPoliLists(ml::DrMdoMpfAutoPoliList** InPoliLists, uint32 InPoliListCount);
	void ResetCache();
	void SetReadingPoliLists(bool bInReading);
	const ml::bin::DrMdoMpfAutoData* GetBinAutoData();

private:
	static constexpr uint32 TEMP_POINT_MAX = 10;

	const ml::bin::DrMdoMpfAutoData* BinData = nullptr;
	const ml::bin::DrMdoMpfAutoGroup* BinGroups = nullptr;
	const ml::bin::DrMdoMpfAutoSubPoliTreeNode* BinSubPoliTreeNodes = nullptr;
	const ml::bin::DrMdoMpfAutoSubPoli* BinSubPolis = nullptr;
	const DirectX::XMFLOAT4* BinSubPoliPoints = nullptr;
	const DirectX::XMFLOAT4* BinSubPoliNormals = nullptr;
	const uint32* BinSubPoliColors = nullptr;
	const uint32* BinSubPoliTreeIndices = nullptr;
	ml::DrMdoMpfManager* MpfManager = nullptr;
	ml::DrMdoMpfAutoPoliList** PoliLists = nullptr;
	uint32 PoliListCount = 0;
	uint32 GroupCount = 0;
	uint32 RoundRobinGroupIndex = 0;
	ml::DrMdoMpfAutoDataFlags Flags;
	uint32 NoUpdateFrameCounter = 0;
	float DistanceScale = 1.0f;
	ml::DrMdoMpfAutoPoliList* CurPoliList = nullptr;
	const ml::bin::DrMdoMpfAutoGroup* CurBinGroup = nullptr;
	const ml::bin::DrMdoMpfAutoSubPoliTree* CurBinSubTree = nullptr;
	uint32 CurGroupIndex = 0;
	uint32 CurObjectIndex = 0;
	uint32 CurCellCoordX = 0;
	uint32 CurCellCoordY = 0;
	uint32 CurCellLevel = 0;
	float CurCellCenterX = 0.0f;
	float CurCellCenterY = 0.0f;
	float CurCellMinX = 0.0f;
	float CurCellMaxX = 0.0f;
	float CurCellMinY = 0.0f;
	float CurCellMaxY = 0.0f;
	float CurCellSize = 0.0f;
	float CurRange = 0.0f;
	mm::Vec3 CurSubTreePos = mm::Vec3::Zero;
	mm::Vec3 CurPointPos = mm::Vec3::Zero;
	mm::Vec3 CurPointNormal = mm::Vec3::Zero;
	mm::Col4b CurPointColor = 0;
	ml::DrMdoMpfAutoTempPoint* TempPoints = nullptr;
	uint32 TempPointCount = 0;
	uint32 PointCount = 0;
	uint32 LayerCount = 0;
	ml::DrMdoMpfAutoPoint* LayerPoints[ml::MPF_LAYER_MAX] = {};
	uint32 LayerPointCount[ml::MPF_LAYER_MAX] = {};
	float LayerHeights[ml::MPF_LAYER_MAX] = {};
	mm::Vec3* GroupPrevCameraPos = nullptr;
	mm::IntrusiveList<ml::DrMdoMpfAutoPointList>* PointLists = nullptr;
	mm::Rand Rand;
};

struct DrMdoMpfAutoPoliList
{
	mm::Vec2 BoundsMin;
	mm::Vec2 BoundsMax;
	const ml::bin::DrMdoMpfAutoPoli* BinPolis;
	const DirectX::XMFLOAT2* BinPoints;
	const DirectX::XMFLOAT3* BinHeights;
	const DirectX::XMFLOAT3* BinNormals;
	const uint32* BinColors;
	const ml::bin::DrMdoMpfAutoPoliTreeNode* BinTreeNodes;
	const uint32* BinPoliIndices;
	const int32* BinChildIndices;
	const DirectX::XMFLOAT2* BinCellData;
	const ml::bin::DrMdoMpfAutoSubPoliTree* BinSubTrees;
	const ml::bin::DrMdoMpfAutoSubTreeNode* BinSubTreeNodes;
	const uint32* BinSubIndices;
};

struct DrMdoMpfAutoTempPoint
{
	float Height;
	mm::Col4b Color;
	mm::Vec3 Normal;
};

struct DrMdoMpfAutoPoint
{
	DirectX::XMFLOAT3 Position;
	mm::Col4b Color;
	DirectX::XMFLOAT3 Normal;
	float Alpha;
};

struct DrMdoMpfAutoPointList
{
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoMpfAutoPointList);
	ml::DrMdoMpfAutoPointList* SplitNext = nullptr;
	ml::DrMdoMpfAutoPointList* SplitPrev = nullptr;
	uint32 Size = 0;
	uint16 CellCoordX;
	uint16 CellCoordY;
	uint16 PointCount;
	uint8 CellLevel;
	ml::DrMdoMpfAutoPointListFlags Flags;
	DirectX::XMFLOAT3 Position;
	float Alpha;
	float Range;

	MM_FORCEINLINE ml::DrMdoMpfAutoPoint* GetPoint(uint32 InIndex)
	{
		return mm::Mem::Offset<ml::DrMdoMpfAutoPoint>(&this[1], 0, InIndex);
	}
};

MM_NAMESPACE_END()
