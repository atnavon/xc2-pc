#pragma once

#include "idcoli.h"

#include "ObjBase.h"

MM_NAMESPACE(idcoli)

struct DataPart
{
	idcoli::Primitive Primitive;
	idcoli::PrimitiveType PrimitiveType;
};

class ObjData : public idcoli::ObjBase
{
public:
	explicit ObjData(idcoli::Tree* InTree);
	virtual ~ObjData() override;
	virtual void Release() override;
	virtual void SizeUpdate() override;
	bool CreateData(const void* InBinData);
	void DestroyData();
	void UpdatePrimitives();
	mm::Mat44 CalcNodeMatrix(const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	mm::Mat44 CalcLinkNodeMatrix(const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitive(idcoli::bin::PrimitiveType InType, idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitiveSphere(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitiveCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitiveBoneCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitiveBox(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitiveBase(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitivePoli(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetPrimitiveSubBase(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo);
	void SetBoneMatrix(uint32 InIndex, const mm::Mat44& InMatrix);
	const idcoli::bin::ColliderHeader* GetBinData() const;
	const idcoli::bin::Collider* GetBinCollider() const;
	const idcoli::DataPart& GetPart(uint32 InIndex) const;
	const char* GetBoneName(uint32 InIndex) const;
	uint32 GetBoneCount() const;
	bool IsMultiPart() const;

protected:
	MM_INTRUSIVE_LIST_OBJ_CHILD(idcoli::ObjData);
	uint32 PartCount = 0;
	uint32 BoneCount = 0;
	const idcoli::bin::ColliderHeader* BinData = nullptr;
	const idcoli::bin::Collider* BinCollider = nullptr;
	const idcoli::bin::PrimitivePartData* BinPartDatas = nullptr;
	const idcoli::bin::PrimitivePartInfo* BinPartInfos = nullptr;
	const idcoli::bin::ColliderBone* BinBones = nullptr;
	mm::Mat44* BoneMatrices = nullptr;
	idcoli::DataPart* Parts = nullptr;
	idcoli::ObjGrandChar* GrandCharObj = nullptr;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
