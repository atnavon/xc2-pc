#pragma once

#include "idcoli.h"

#include "GrandBinary.h"
#include "Obj.h"
#include "Tree.h"

MM_NAMESPACE(idcoli)

enum GrandMoveObjFlag : uint8
{
	GrandMoveObjFlag_PendingMatrixEven,
	GrandMoveObjFlag_PendingMatrixOdd,
	GrandMoveObjFlag_COUNT,
};

MM_ENUM_BITMAP(GrandMoveObjFlag, GrandMoveObjFlags);

struct GrandPart
{
	mm::Mat44 PendingMatrix_Dbl[2];
	mm::Mat44 Matrix;
	idcoli::bin::InstanceData InstanceData;
	idcoli::bin::InstanceInfo InstanceInfo;
	const idcoli::bin::PartData* Data = nullptr;
	void* UserData = nullptr;
	idcoli::GrandMoveObjFlags Flags;
	idcoli::TreeObj TreeObj_Dbl[2];
	const char* Name = nullptr;
};

struct GrandWork
{
	const idcoli::bin::GrandHeader* BinHeader = nullptr;
	const idcoli::bin::InstanceTree* InstanceTrees = nullptr;
	const idcoli::bin::Poli* Polis = nullptr;
	const idcoli::bin::InstanceData* InstanceDatas = nullptr;
	const idcoli::bin::InstanceInfo* InstanceInfos = nullptr;
	const idcoli::Material* Materials = nullptr;
	const DirectX::XMFLOAT4** PointTables = nullptr;
	const idcoli::bin::Normal** NormalTables = nullptr;
	const DirectX::XMFLOAT3** ForceTables = nullptr;
	uint32* PoliIndexTables = nullptr;
	uint32* InstanceIndexTables = nullptr;
	uint32* TreeNodeIndexTables = nullptr;
	const idcoli::bin::TreeNodeBounds* TreeNodeBounds = nullptr;
	const idcoli::bin::TreeNode* TreeNodes = nullptr;
	idcoli::GrandPart* Parts = nullptr;
	idcoli::Tree* PartTree_Dbl[2] = {};
	uint32 PartCount = 0;
	uint8 PartDblNow = 0;
	const idcoli::bin::SubTree* SubTrees = nullptr;
	uint32 SubTreesCount = 0;
};

class ObjGrand : public idcoli::Obj
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const void* InBinData);

	ObjGrand();
	virtual ~ObjGrand() override;
	virtual void Update() override;
	void Initialize(const void* InBinData);
	void Finalize();
	void Setup(mm::PackedBufferBuilder& InBuilder, const void* InBinData);
	void UpdatePart(idcoli::GrandPart& InPart);
	bool TestSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall = false) const;
	bool TestCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall = false) const;
	bool TestWallSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj) const;
	bool TestWallCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj) const;
	bool TestLine(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	void SetPartMatrix(uint32 InIndex, const mm::Mat44& InMatrix);
	void SetPartUserData(uint32 InIndex, void* InUserData);
	idcoli::AABB GetAABB() const;
	int32 GetPartIndex(const char* InName) const;
	const idcoli::GrandWork& GetWork() const;

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(idcoli::ObjGrand);
	idcoli::GrandWork Work;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
