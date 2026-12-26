#include "DrMdoMpfRenderData.h"

#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoMpfAutoData.h"
#include "DrMdoMpfBinary.h"
#include "DrMdoMpfManager.h"
#include "DrMdoPointerAlphaManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/InstanceBuffer2.h"

#include "mm/PackedBufferBuilder.h"

static mm::Quat RotationRandomTable[256];
static bool bRotationRandomTableInit;

static uint8 GetInstanceHash(const ml::bin::DrMdoMpfInstance* InBinInstance)
{
	return InBinInstance->Color >> 24;
}

static uint8 GetPointHash(const ml::DrMdoMpfAutoPoint* InPoint)
{
	uint32 Value = mm::BitCast<uint32>(InPoint);

	return (Value >> 8) + (Value >> 16) + (Value >> 24);
}

void ml::DrMdoMpfRenderData::Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InObjectCount)
{
	InBuilder.Reserve<uint32>(CLUSTER_MAX * 2 * InObjectCount);
	InBuilder.Reserve<uint32>(CLUSTER_MAX * 2 * InObjectCount);

	InBuilder.Reserve<ml::DrMdoMpfObjectRenderData>(InObjectCount);
	InBuilder.Reserve<ml::DrMdoMpfObjectRenderBuffer*>(InObjectCount);
	InBuilder.Reserve<ml::DrMdoMpfObjectAlphaRenderBuffer*>(InObjectCount);
	InBuilder.Reserve<ml::DrMdoMpfObjectAutoRenderBuffer*>(InObjectCount);

	ml::DrMdoPointerAlphaManager::Reserve(InBuilder, 128);
}

ml::DrMdoMpfRenderData::DrMdoMpfRenderData()
{
	if (not bRotationRandomTableInit)
	{
		bRotationRandomTableInit = true;

		constexpr float RotationRange = mm::Math::DegToRad(360.0f) / 256;

		for (uint32 i = 0; i < 256; ++i)
		{
			RotationRandomTable[i] = mm::Quat::NormalAngle(mm::Vec3::UnitY, i * RotationRange);
		}
	}
}

ml::DrMdoMpfRenderData::~DrMdoMpfRenderData()
{
}

void ml::DrMdoMpfRenderData::Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoMpfObject* InBinObjects, uint32 InObjectCount, ml::DrMdoMpfManager* InMpfManager)
{
	MpfManager = InMpfManager;
	ObjectCount = InObjectCount;
	BinObjects = InBinObjects;

	InstanceCounts = InBuilder.AddMany<uint32>(InObjectCount * CLUSTER_MAX * 2);

	uint32* InstanceOffsets = InBuilder.AddMany<uint32>(InObjectCount * CLUSTER_MAX * 2);

	ObjectRenderData = InBuilder.AddMany<ml::DrMdoMpfObjectRenderData>(InObjectCount);

	for (uint32 i = 0; i < InObjectCount; ++i)
	{
		const ml::bin::DrMdoMpfObject* BinObject = &BinObjects[i];
		ml::DrMdoMpfObjectRenderData& ObjectData = ObjectRenderData[i];

		ObjectData.ObjectIndex = i;
		ObjectData.ClusterInstanceCount = InstanceCounts + (i * CLUSTER_MAX * 2);
		ObjectData.ClusterInstanceOffsets = InstanceOffsets + (i * CLUSTER_MAX * 2);
		ObjectData.ClusterAlphaInstanceCount = InstanceCounts + (i * CLUSTER_MAX * 2) + CLUSTER_MAX;
		ObjectData.ClusterAlphaInstanceOffsets = InstanceOffsets + (i * CLUSTER_MAX * 2) + CLUSTER_MAX;
		ObjectData.InstanceCount = 0;
		ObjectData.Flags.Clear();

		if (mm::OneOf(BinObject->Type, ml::bin::DrMdoMpfObjectType_Auto, ml::bin::DrMdoMpfObjectType_Inst))
		{
			ObjectData.Flags.Set(ml::DrMdoMpfObjectRenderDataFlag_NoBillboard);
		}
		else
		{
			ObjectData.Flags.Set(ml::DrMdoMpfObjectRenderDataFlag_Billboard);
		}

		if (BinObject->Flags & ml::bin::DrMdoMpfObjectFlag_Wind)
		{
			ObjectData.Flags.Set(ml::DrMdoMpfObjectRenderDataFlag_Wind);
		}
	}

	BufferHeads = InBuilder.AddMany<ml::DrMdoMpfObjectRenderBuffer*>(InObjectCount);
	AlphaBufferHeads = InBuilder.AddMany<ml::DrMdoMpfObjectAlphaRenderBuffer*>(InObjectCount);
	AutoBufferHeads = InBuilder.AddMany<ml::DrMdoMpfObjectAutoRenderBuffer*>(InObjectCount);

	PointerAlphaManager = ml::DrMdoPointerAlphaManager::Create(InBuilder, 128);
}

void ml::DrMdoMpfRenderData::Begin(float InDeltaTime)
{
	for (uint32 i = 0; i < ObjectCount; ++i)
	{
		const ml::bin::DrMdoMpfObject* BinObject = &BinObjects[i];

		BufferHeads[i] = MpfManager->GetTempMemory<ml::DrMdoMpfObjectRenderBuffer>();
		AlphaBufferHeads[i] = MpfManager->GetTempMemory<ml::DrMdoMpfObjectAlphaRenderBuffer>();
		AutoBufferHeads[i] = MpfManager->GetTempMemory<ml::DrMdoMpfObjectAutoRenderBuffer>();

		ml::DrMdoMpfObjectRenderData& ObjectData = ObjectRenderData[i];

		ObjectData.Buffer = BufferHeads[i];
		ObjectData.Buffer->InstanceCount = 0;
		ObjectData.Buffer->Next = nullptr;

		ObjectData.AlphaBuffer = AlphaBufferHeads[i];
		ObjectData.AlphaBuffer->InstanceCount = 0;
		ObjectData.AlphaBuffer->Next = nullptr;

		ObjectData.AutoBuffer = AutoBufferHeads[i];
		ObjectData.AutoBuffer->PointListCount = 0;
		ObjectData.AutoBuffer->Next = nullptr;

		ObjectData.Flags.Clear(ml::DrMdoMpfObjectRenderDataFlag_Alpha);
		ObjectData.InstanceCount = 0;

		if (mm::OneOf(BinObject->Type, ml::bin::DrMdoMpfObjectType_Auto, ml::bin::DrMdoMpfObjectType_AutoBillboard))
		{
			ObjectData.AutoBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_AutoFirst;
		}
		else
		{
			ObjectData.Buffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstFirst;
			ObjectData.AlphaBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstAlphaFirst;
		}
	}

	PointerAlphaManager->Update(InDeltaTime);

	mm::Mem::ZeroN(InstanceCounts, ObjectCount * CLUSTER_MAX * 2);
}

void ml::DrMdoMpfRenderData::AddInstance(uint32 InObjectIndex, const ml::bin::DrMdoMpfInstance* InBinInstance)
{
	ml::DrMdoMpfObjectRenderData& ObjectData = ObjectRenderData[InObjectIndex];

	ObjectData.InstanceCount++;
	ObjectData.ClusterInstanceCount[GetInstanceHash(InBinInstance) & 0xF]++;
	ObjectData.Buffer->Callback(this, InObjectIndex, ObjectData.Buffer, InBinInstance);
}

void ml::DrMdoMpfRenderData::AddInstance(uint32 InObjectIndex, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha)
{
	ml::DrMdoMpfObjectRenderData& ObjectData = ObjectRenderData[InObjectIndex];

	ObjectData.InstanceCount++;
	ObjectData.ClusterAlphaInstanceCount[GetInstanceHash(InBinInstance) & 0xF]++;
	ObjectData.AlphaBuffer->Callback(this, InObjectIndex, ObjectData.AlphaBuffer, InBinInstance, InAlpha);
}

void ml::DrMdoMpfRenderData::AddPointList(uint32 InObjectIndex, ml::DrMdoMpfAutoPointList* InPointList)
{
	ml::DrMdoMpfObjectRenderData& ObjectData = ObjectRenderData[InObjectIndex];

	ObjectData.InstanceCount += InPointList->PointCount;

	for (uint32 i = 0; i < InPointList->PointCount; ++i)
	{
		ObjectData.ClusterAlphaInstanceCount[GetPointHash(InPointList->GetPoint(i)) & 0xF]++;
	}

	ObjectData.AutoBuffer->Callback(this, InObjectIndex, ObjectData.AutoBuffer, InPointList);
}

struct V_Instance
{
	float Matrix[12];
	uint32 Color;
};

struct V_InstanceBill
{
	float Position[3];
	uint32 Color;
	int8 Normal[4];
};

static void SetupInstance(V_Instance* InOutInstance, const mm::Vec3& InPosition, const mm::Quat& InRotation, float InScale, uint32 InColor)
{
	mm::Mat44 Matrix = mm::Mat44::RotationTranslationScaling(InRotation, InPosition, mm::Vec3(InScale));

	InOutInstance->Matrix[0] = Matrix.S.X;
	InOutInstance->Matrix[1] = Matrix.S.Y;
	InOutInstance->Matrix[2] = Matrix.S.Z;
	InOutInstance->Matrix[3] = Matrix.O.X;
	InOutInstance->Matrix[4] = Matrix.U.X;
	InOutInstance->Matrix[5] = Matrix.U.Y;
	InOutInstance->Matrix[6] = Matrix.U.Z;
	InOutInstance->Matrix[7] = Matrix.O.Y;
	InOutInstance->Matrix[8] = Matrix.F.X;
	InOutInstance->Matrix[9] = Matrix.F.Y;
	InOutInstance->Matrix[10] = Matrix.F.Z;
	InOutInstance->Matrix[11] = Matrix.O.Z;
	InOutInstance->Color = InColor;
}

static void SetupInstance(V_InstanceBill* InOutInstance, const mm::Vec3& InPosition, uint32 InColor)
{
	InOutInstance->Position[0] = InPosition.X;
	InOutInstance->Position[1] = InPosition.Y;
	InOutInstance->Position[2] = InPosition.Z;
	InOutInstance->Color = InColor;
	InOutInstance->Normal[0] = 0;
	InOutInstance->Normal[1] = 0;
	InOutInstance->Normal[2] = 0;
	InOutInstance->Normal[3] = 0;
}

static void SetupInstance(V_InstanceBill* InOutInstance, const mm::Vec3& InPosition, const mm::Vec3& InNormal, uint32 InColor)
{
	InOutInstance->Position[0] = InPosition.X;
	InOutInstance->Position[1] = InPosition.Y;
	InOutInstance->Position[2] = InPosition.Z;
	InOutInstance->Color = InColor;
	InOutInstance->Normal[0] = (int8)(InNormal.X * 127.0f);
	InOutInstance->Normal[1] = (int8)(InNormal.Y * 127.0f);
	InOutInstance->Normal[2] = (int8)(InNormal.Z * 127.0f);
	InOutInstance->Normal[3] = 0;
}

void ml::DrMdoMpfRenderData::CreateInstRenderList(uint32 InObjectIndex, grlib::InstanceBuffer2* InInstanceBuffer)
{
	float Scale = BinObjects[InObjectIndex].Scale / 100.0f;
	ml::DrMdoMpfObjectRenderData& ObjectData = ObjectRenderData[InObjectIndex];

	if (ObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_NoBillboard))
	{
		CreateInstRenderList(ObjectData, InInstanceBuffer, Scale, BufferHeads[InObjectIndex], AlphaBufferHeads[InObjectIndex]);
	}
	else
	{
		CreateInstBillboardRenderList(ObjectData, InInstanceBuffer, Scale, BufferHeads[InObjectIndex], AlphaBufferHeads[InObjectIndex]);
	}
}

void ml::DrMdoMpfRenderData::CreateInstRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectRenderBuffer* InBufferHead, ml::DrMdoMpfObjectAlphaRenderBuffer* InAlphaBufferHead)
{
	if (not InObjectData.InstanceCount)
	{
		return;
	}

	bool bAnyAlpha = false;
	float ScaleRange = InScale / 16;
	uint32 BaseOffset;
	void* BaseAddress = InInstanceBuffer->BeginWrite(&BaseOffset, 32);
	V_Instance* ClusterInstances[CLUSTER_MAX];
	V_Instance* ClusterAlphaInstances[CLUSTER_MAX];
	uint32 ClusterInstanceCount[CLUSTER_MAX];
	uint32 ClusterAlphaInstanceCount[CLUSTER_MAX];
	uint32 ClusterListStride = 0;
	bool bSingleCluster = true;

	if (InObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Wind))
	{
		ClusterListStride += sizeof(uint32);
		bSingleCluster = false;
	}

	uint32 ClusterListSize = ClusterListStride * CLUSTER_MAX;
	uint32 InstancesCursor = ClusterListSize;

	InObjectData.ClusterCount = 0;
	InObjectData.ClusterListStride = ClusterListStride;
	InObjectData.ClusterListSize = ClusterListSize;
	InObjectData.ClusterListOffset = BaseOffset;

	if (bSingleCluster)
	{
		ClusterInstanceCount[0] = 0;
		ClusterAlphaInstanceCount[0] = 0;

		uint32 InstanceCount = 0;
		uint32 AlphaInstanceCount = 0;

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			InstanceCount += InObjectData.ClusterInstanceCount[i];
			AlphaInstanceCount += InObjectData.ClusterAlphaInstanceCount[i];
		}

		ClusterInstances[0] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

		InObjectData.ClusterInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterInstanceCount[0] = InstanceCount;

		InstancesCursor += InstanceCount * sizeof(V_Instance);

		ClusterAlphaInstances[0] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

		InObjectData.ClusterAlphaInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterAlphaInstanceCount[0] = AlphaInstanceCount;

		InstancesCursor += AlphaInstanceCount * sizeof(V_Instance);

		InObjectData.ClusterCount = 1;
	}
	else
	{
		grlib::BufferWriter ClusterWriter(BaseAddress);

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			ClusterInstanceCount[i] = 0;
			ClusterAlphaInstanceCount[i] = 0;

			uint32 InstanceCount = InObjectData.ClusterInstanceCount[i];
			uint32 AlphaInstanceCount = InObjectData.ClusterAlphaInstanceCount[i];

			if (not InstanceCount and not AlphaInstanceCount)
			{
				continue;
			}

			ClusterInstances[i] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

			InObjectData.ClusterInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterInstanceCount[InObjectData.ClusterCount] = InstanceCount;

			InstancesCursor += InstanceCount * sizeof(V_Instance);

			ClusterAlphaInstances[i] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

			InObjectData.ClusterAlphaInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterAlphaInstanceCount[InObjectData.ClusterCount] = AlphaInstanceCount;

			InstancesCursor += AlphaInstanceCount * sizeof(V_Instance);

			ClusterWriter.UInt32(i * 2);

			InObjectData.ClusterCount++;
		}
	}

	ml::DrMdoMpfObjectRenderBuffer* Buffer = InBufferHead;

	while (Buffer)
	{
		for (uint32 i = 0; i < Buffer->InstanceCount; ++i)
		{
			const ml::bin::DrMdoMpfInstance* BinInstance = Buffer->InstanceList[i];

			uint8 InstanceHash = GetInstanceHash(BinInstance);
			uint32 ClusterIndex = bSingleCluster ? 0 : (InstanceHash & 0xF);
			uint32 ClusterCount = ClusterInstanceCount[ClusterIndex]++;
			V_Instance* Instance = &ClusterInstances[ClusterIndex][ClusterCount];

			float Scale = ((InstanceHash & 0xF) * ScaleRange) - InScale + 1.0f;

			SetupInstance(Instance, BinInstance->Position, RotationRandomTable[InstanceHash], Scale, BinInstance->Color);
		}

		Buffer = Buffer->Next;
	}

	ml::DrMdoMpfObjectAlphaRenderBuffer* AlphaBuffer = InAlphaBufferHead;

	while (AlphaBuffer)
	{
		for (uint32 i = 0; i < AlphaBuffer->InstanceCount; ++i)
		{
			const ml::bin::DrMdoMpfInstance* BinInstance = AlphaBuffer->InstanceList[i];
			uint8 Alpha = AlphaBuffer->AlphaList[i];
			uint8 InstanceHash = GetInstanceHash(BinInstance);
			uint32 ClusterIndex = bSingleCluster ? 0 : (InstanceHash & 0xF);
			uint32 ClusterCount = ClusterAlphaInstanceCount[ClusterIndex]++;
			V_Instance* Instance = &ClusterAlphaInstances[ClusterIndex][ClusterCount];

			float Scale = ((InstanceHash & 0xF) * ScaleRange) - InScale + 1.0f;

			SetupInstance(Instance, BinInstance->Position, RotationRandomTable[InstanceHash], Scale, (BinInstance->Color & 0xFFFFFF) | (Alpha << 24));
		}

		bAnyAlpha |= AlphaBuffer->InstanceCount > 0;
		AlphaBuffer = AlphaBuffer->Next;
	}

	if (bAnyAlpha)
	{
		InObjectData.Flags.Set(ml::DrMdoMpfObjectRenderDataFlag_Alpha);
	}

	InInstanceBuffer->EndWrite(InstancesCursor);
}

void ml::DrMdoMpfRenderData::CreateInstBillboardRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectRenderBuffer* InBufferHead, ml::DrMdoMpfObjectAlphaRenderBuffer* InAlphaBufferHead)
{
	if (not InObjectData.InstanceCount)
	{
		return;
	}

	bool bAnyAlpha = false;
	float ScaleRange = InScale / 16;
	uint32 BaseOffset;
	void* BaseAddress = InInstanceBuffer->BeginWrite(&BaseOffset, 32);
	V_InstanceBill* ClusterInstances[CLUSTER_MAX];
	V_InstanceBill* ClusterAlphaInstances[CLUSTER_MAX];
	uint32 ClusterInstanceCount[CLUSTER_MAX];
	uint32 ClusterAlphaInstanceCount[CLUSTER_MAX];
	uint32 ClusterListStride = 2 * sizeof(float);
	bool bSingleCluster = true;

	if (InObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Wind))
	{
		ClusterListStride += sizeof(uint32);
		bSingleCluster = false;
	}

	if (InScale != 0.0f)
	{
		bSingleCluster = false;
	}

	uint32 ClusterListSize = ClusterListStride * CLUSTER_MAX;
	uint32 InstancesCursor = ClusterListSize;

	InObjectData.ClusterCount = 0;
	InObjectData.ClusterListStride = ClusterListStride;
	InObjectData.ClusterListSize = ClusterListSize;
	InObjectData.ClusterListOffset = BaseOffset;

	if (bSingleCluster)
	{
		grlib::BufferWriter ClusterWriter(BaseAddress);

		ClusterInstanceCount[0] = 0;
		ClusterAlphaInstanceCount[0] = 0;

		uint32 InstanceCount = 0;
		uint32 AlphaInstanceCount = 0;

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			InstanceCount += InObjectData.ClusterInstanceCount[i];
			AlphaInstanceCount += InObjectData.ClusterAlphaInstanceCount[i];
		}

		ClusterInstances[0] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

		InObjectData.ClusterInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterInstanceCount[0] = InstanceCount;

		InstancesCursor += InstanceCount * sizeof(V_InstanceBill);

		ClusterAlphaInstances[0] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

		InObjectData.ClusterAlphaInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterAlphaInstanceCount[0] = AlphaInstanceCount;

		InstancesCursor += AlphaInstanceCount * sizeof(V_InstanceBill);

		ClusterWriter.Float(1.0f);
		ClusterWriter.Float(1.0f);

		InObjectData.ClusterCount = 1;
	}
	else
	{
		grlib::BufferWriter ClusterWriter(BaseAddress);

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			ClusterInstanceCount[i] = 0;
			ClusterAlphaInstanceCount[i] = 0;

			uint32 InstanceCount = InObjectData.ClusterInstanceCount[i];
			uint32 AlphaInstanceCount = InObjectData.ClusterAlphaInstanceCount[i];

			if (not InstanceCount and not AlphaInstanceCount)
			{
				continue;
			}

			ClusterInstances[i] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

			InObjectData.ClusterInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterInstanceCount[InObjectData.ClusterCount] = InstanceCount;

			InstancesCursor += InstanceCount * sizeof(V_InstanceBill);

			ClusterAlphaInstances[i] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

			InObjectData.ClusterAlphaInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterAlphaInstanceCount[InObjectData.ClusterCount] = AlphaInstanceCount;

			InstancesCursor += AlphaInstanceCount * sizeof(V_InstanceBill);

			ClusterWriter.Float(mm::Math::Odd(i) ? 1.0f : -1.0f);
			ClusterWriter.Float((i * ScaleRange) - InScale + 1.0f);

			if (InObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Wind))
			{
				ClusterWriter.UInt32(i * 2);
			}

			InObjectData.ClusterCount++;
		}
	}

	ml::DrMdoMpfObjectRenderBuffer* Buffer = InBufferHead;

	while (Buffer)
	{
		for (uint32 i = 0; i < Buffer->InstanceCount; ++i)
		{
			const ml::bin::DrMdoMpfInstance* BinInstance = Buffer->InstanceList[i];

			uint8 InstanceHash = GetInstanceHash(BinInstance);
			uint32 ClusterIndex = bSingleCluster ? 0 : (InstanceHash & 0xF);
			uint32 ClusterCount = ClusterInstanceCount[ClusterIndex]++;
			V_InstanceBill* Instance = &ClusterInstances[ClusterIndex][ClusterCount];

			SetupInstance(Instance, BinInstance->Position, BinInstance->Color);
		}

		Buffer = Buffer->Next;
	}

	ml::DrMdoMpfObjectAlphaRenderBuffer* AlphaBuffer = InAlphaBufferHead;

	while (AlphaBuffer)
	{
		for (uint32 i = 0; i < AlphaBuffer->InstanceCount; ++i)
		{
			const ml::bin::DrMdoMpfInstance* BinInstance = AlphaBuffer->InstanceList[i];
			uint8 Alpha = AlphaBuffer->AlphaList[i];
			uint8 InstanceHash = GetInstanceHash(BinInstance);
			uint32 ClusterIndex = bSingleCluster ? 0 : (InstanceHash & 0xF);
			uint32 ClusterCount = ClusterAlphaInstanceCount[ClusterIndex]++;
			V_InstanceBill* Instance = &ClusterAlphaInstances[ClusterIndex][ClusterCount];

			SetupInstance(Instance, BinInstance->Position, (BinInstance->Color & 0xFFFFFF) | (Alpha << 24));
		}

		bAnyAlpha |= AlphaBuffer->InstanceCount > 0;
		AlphaBuffer = AlphaBuffer->Next;
	}

	if (bAnyAlpha)
	{
		InObjectData.Flags.Set(ml::DrMdoMpfObjectRenderDataFlag_Alpha);
	}

	InInstanceBuffer->EndWrite(InstancesCursor);
}

void ml::DrMdoMpfRenderData::CreateAutoRenderList(uint32 InObjectIndex, const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer)
{
	float Scale = BinObjects[InObjectIndex].Scale / 100.0f;
	ml::DrMdoMpfObjectRenderData& ObjectData = ObjectRenderData[InObjectIndex];

	if (ObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_NoBillboard))
	{
		CreateAutoRenderList(ObjectData, InViewManager, InInstanceBuffer, Scale, AutoBufferHeads[InObjectIndex]);
	}
	else
	{
		CreateAutoBillboardRenderList(ObjectData, InViewManager, InInstanceBuffer, Scale, AutoBufferHeads[InObjectIndex]);
	}
}

void ml::DrMdoMpfRenderData::CreateAutoRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectAutoRenderBuffer* InBufferHead)
{
	if (not InObjectData.InstanceCount)
	{
		return;
	}

	bool bAnyAlpha = false;
	float AlphaChange = 0.1f * ml::DrManager::Get().GetSpeed();
	float ScaleRange = InScale / 16;
	float FadeInDistSqr = mm::Math::Sqr(BinObjects[InObjectData.ObjectIndex].BoundsRadius);
	uint32 BaseOffset;
	void* BaseAddress = InInstanceBuffer->BeginWrite(&BaseOffset, 32);
	V_Instance* ClusterInstances[CLUSTER_MAX];
	V_Instance* ClusterAlphaInstances[CLUSTER_MAX];
	uint32 ClusterInstanceCount[CLUSTER_MAX];
	uint16 ClusterIndices[CLUSTER_MAX];
	uint32 ClusterListStride = 0;
	bool bSingleCluster = true;

	if (InObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Wind))
	{
		ClusterListStride += sizeof(uint32);
		bSingleCluster = false;
	}

	uint32 ClusterListSize = ClusterListStride * CLUSTER_MAX;
	uint32 InstancesCursor = ClusterListSize;

	InObjectData.ClusterCount = 0;
	InObjectData.ClusterListStride = ClusterListStride;
	InObjectData.ClusterListSize = ClusterListSize;
	InObjectData.ClusterListOffset = BaseOffset;

	if (bSingleCluster)
	{
		ClusterInstanceCount[0] = 0;
		ClusterIndices[0] = 0;

		uint32 InstanceCount = 0;
		uint32 AlphaInstanceCount = 0;

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			InstanceCount += InObjectData.ClusterInstanceCount[i];
			AlphaInstanceCount += InObjectData.ClusterAlphaInstanceCount[i];
		}

		ClusterInstances[0] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

		InObjectData.ClusterInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterInstanceCount[0] = InstanceCount;

		InstancesCursor += (InstanceCount + AlphaInstanceCount) * sizeof(V_Instance);

		ClusterAlphaInstances[0] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

		InObjectData.ClusterAlphaInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterAlphaInstanceCount[0] = 0;

		InObjectData.ClusterCount = 1;
	}
	else
	{
		grlib::BufferWriter ClusterWriter(BaseAddress);

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			ClusterInstanceCount[i] = 0;
			ClusterIndices[i] = 0;

			uint32 InstanceCount = InObjectData.ClusterInstanceCount[i];
			uint32 AlphaInstanceCount = InObjectData.ClusterAlphaInstanceCount[i];

			if (not InstanceCount and not AlphaInstanceCount)
			{
				continue;
			}

			ClusterInstances[i] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

			InObjectData.ClusterInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterInstanceCount[InObjectData.ClusterCount] = InstanceCount;

			InstancesCursor += (InstanceCount + AlphaInstanceCount) * sizeof(V_Instance);

			ClusterAlphaInstances[i] = mm::Mem::Offset<V_Instance>(BaseAddress, InstancesCursor);

			InObjectData.ClusterAlphaInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterAlphaInstanceCount[InObjectData.ClusterCount] = 0;

			ClusterIndices[i] = InObjectData.ClusterCount;

			ClusterWriter.UInt32(i * 2);

			InObjectData.ClusterCount++;
		}
	}

	ml::DrMdoMpfObjectAutoRenderBuffer* Buffer = InBufferHead;

	while (Buffer)
	{
		for (uint32 i = 0; i < Buffer->PointListCount; ++i)
		{
			ml::DrMdoMpfAutoPointList* PointList = Buffer->PointListList[i];
			float RangeSqr = mm::Math::Sqr(PointList->Range);

			for (uint32 j = 0; j < PointList->PointCount; ++j)
			{
				ml::DrMdoMpfAutoPoint* Point = PointList->GetPoint(j);
				uint8 PointHash = GetPointHash(Point);
				uint32 ClusterIndex = bSingleCluster ? 0 : (PointHash & 0xF);
				float CameraDistanceSqr = mm::Vec3::DistanceSqr(Point->Position, InViewManager.GetCameraPos());
				float Alpha = Point->Alpha;

				if (CameraDistanceSqr > FadeInDistSqr and CameraDistanceSqr < RangeSqr)
				{
					if (InViewManager.IsMpfAlphaReset())
					{
						Alpha = 1.0f;
					}
					else
					{
						Alpha = mm::Math::Min(Alpha + AlphaChange, 1.0f);
					}
				}
				else
				{
					if (InViewManager.IsMpfAlphaReset())
					{
						Alpha = 0.0f;
					}
					else
					{
						Alpha = mm::Math::Max(Alpha - AlphaChange, 0.0f);
					}
				}

				Point->Alpha = Alpha;

				if (Alpha == 0.0f)
				{
					continue;
				}

				float Scale = ((PointHash & 0xF) * ScaleRange) - InScale + 1.0f;
				mm::Quat RotationNormal = mm::Quat::NormalNormal(mm::Vec3::UnitY, Point->Normal);
				mm::Quat Rotation = mm::Quat::Mul(RotationNormal, RotationRandomTable[PointHash]);

				if (Alpha >= 1.0f and PointList->Alpha >= 1.0f)
				{
					uint32 ClusterCount = ClusterInstanceCount[ClusterIndex]++;
					V_Instance* Instance = &ClusterInstances[ClusterIndex][ClusterCount];

					SetupInstance(Instance, Point->Position, Rotation, Scale, Point->Color.RGBA);

					InObjectData.ClusterInstanceCount[ClusterIndices[ClusterIndex]]++;
				}
				else
				{
					--ClusterAlphaInstances[ClusterIndex];

					V_Instance* Instance = ClusterAlphaInstances[ClusterIndex];

					SetupInstance(Instance, Point->Position, Rotation, Scale, (Point->Color.RGBA & 0xFFFFFF) | ((uint8)(Alpha * PointList->Alpha * 255.0f) << 24));

					InObjectData.ClusterAlphaInstanceOffsets[ClusterIndices[ClusterIndex]] -= sizeof(V_Instance);
					InObjectData.ClusterAlphaInstanceCount[ClusterIndices[ClusterIndex]]++;

					bAnyAlpha = true;
				}
			}
		}

		Buffer = Buffer->Next;
	}

	if (bAnyAlpha)
	{
		InObjectData.Flags.Set(ml::DrMdoMpfObjectRenderDataFlag_Alpha);
	}

	InInstanceBuffer->EndWrite(InstancesCursor);
}

void ml::DrMdoMpfRenderData::CreateAutoBillboardRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectAutoRenderBuffer* InBufferHead)
{
	if (not InObjectData.InstanceCount)
	{
		return;
	}

	bool bAnyAlpha = false;
	float AlphaChange = 0.1f * ml::DrManager::Get().GetSpeed();
	float ScaleRange = InScale / 16;
	float FadeInDistSqr = mm::Math::Sqr(BinObjects[InObjectData.ObjectIndex].BoundsRadius);
	uint32 BaseOffset;
	void* BaseAddress = InInstanceBuffer->BeginWrite(&BaseOffset, 32);
	V_InstanceBill* ClusterInstances[CLUSTER_MAX];
	V_InstanceBill* ClusterAlphaInstances[CLUSTER_MAX];
	uint32 ClusterInstanceCount[CLUSTER_MAX];
	uint16 ClusterIndices[CLUSTER_MAX];
	uint32 ClusterListStride = 2 * sizeof(float);
	bool bSingleCluster = true;

	if (InObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Wind))
	{
		ClusterListStride += sizeof(uint32);
		bSingleCluster = false;
	}

	if (InScale != 0.0f)
	{
		bSingleCluster = false;
	}

	uint32 ClusterListSize = ClusterListStride * CLUSTER_MAX;
	uint32 InstancesCursor = ClusterListSize;

	InObjectData.ClusterCount = 0;
	InObjectData.ClusterListStride = ClusterListStride;
	InObjectData.ClusterListSize = ClusterListSize;
	InObjectData.ClusterListOffset = BaseOffset;

	if (bSingleCluster)
	{
		grlib::BufferWriter ClusterWriter(BaseAddress);

		ClusterInstanceCount[0] = 0;
		ClusterIndices[0] = 0;

		uint32 InstanceCount = 0;
		uint32 AlphaInstanceCount = 0;

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			InstanceCount += InObjectData.ClusterInstanceCount[i];
			AlphaInstanceCount += InObjectData.ClusterAlphaInstanceCount[i];
		}

		ClusterInstances[0] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

		InObjectData.ClusterInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterInstanceCount[0] = InstanceCount;

		InstancesCursor += (InstanceCount + AlphaInstanceCount) * sizeof(V_InstanceBill);

		ClusterAlphaInstances[0] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

		InObjectData.ClusterAlphaInstanceOffsets[0] = BaseOffset + InstancesCursor;
		InObjectData.ClusterAlphaInstanceCount[0] = 0;

		ClusterWriter.Float(1.0f);
		ClusterWriter.Float(1.0f);

		InObjectData.ClusterCount = 1;
	}
	else
	{
		grlib::BufferWriter ClusterWriter(BaseAddress);

		for (uint32 i = 0; i < CLUSTER_MAX; ++i)
		{
			ClusterInstanceCount[i] = 0;
			ClusterIndices[i] = 0;

			uint32 InstanceCount = InObjectData.ClusterInstanceCount[i];
			uint32 AlphaInstanceCount = InObjectData.ClusterAlphaInstanceCount[i];

			if (not InstanceCount and not AlphaInstanceCount)
			{
				continue;
			}

			ClusterInstances[i] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

			InObjectData.ClusterInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterInstanceCount[InObjectData.ClusterCount] = InstanceCount;

			InstancesCursor += (InstanceCount + AlphaInstanceCount) * sizeof(V_InstanceBill);

			ClusterAlphaInstances[i] = mm::Mem::Offset<V_InstanceBill>(BaseAddress, InstancesCursor);

			InObjectData.ClusterAlphaInstanceOffsets[InObjectData.ClusterCount] = BaseOffset + InstancesCursor;
			InObjectData.ClusterAlphaInstanceCount[InObjectData.ClusterCount] = 0;

			ClusterIndices[i] = InObjectData.ClusterCount;

			ClusterWriter.Float((i & 0x1) ? 1.0f : -1.0f);
			ClusterWriter.Float((i * ScaleRange) - InScale + 1.0f);

			if (InObjectData.Flags.Test(ml::DrMdoMpfObjectRenderDataFlag_Wind))
			{
				ClusterWriter.UInt32(i * 2);
			}

			InObjectData.ClusterCount++;
		}
	}

	ml::DrMdoMpfObjectAutoRenderBuffer* Buffer = InBufferHead;

	while (Buffer)
	{
		for (uint32 i = 0; i < Buffer->PointListCount; ++i)
		{
			ml::DrMdoMpfAutoPointList* PointList = Buffer->PointListList[i];
			float RangeSqr = mm::Math::Sqr(PointList->Range);

			for (uint32 j = 0; j < PointList->PointCount; ++j)
			{
				ml::DrMdoMpfAutoPoint* Point = PointList->GetPoint(j);
				uint8 PointHash = GetPointHash(Point);
				uint32 ClusterIndex = bSingleCluster ? 0 : (PointHash & 0xF);
				float CameraDistanceSqr = mm::Vec3::DistanceSqr(Point->Position, InViewManager.GetCameraPos());
				float Alpha = Point->Alpha;

				if (CameraDistanceSqr > FadeInDistSqr and CameraDistanceSqr < RangeSqr)
				{
					if (InViewManager.IsMpfAlphaReset())
					{
						Alpha = 1.0f;
					}
					else
					{
						Alpha = mm::Math::Min(Alpha + AlphaChange, 1.0f);
					}
				}
				else
				{
					if (InViewManager.IsMpfAlphaReset())
					{
						Alpha = 0.0f;
					}
					else
					{
						Alpha = mm::Math::Max(Alpha - AlphaChange, 0.0f);
					}
				}

				Point->Alpha = Alpha;

				if (Alpha == 0.0f)
				{
					continue;
				}

				if (Alpha >= 1.0f and PointList->Alpha >= 1.0f)
				{
					uint32 ClusterCount = ClusterInstanceCount[ClusterIndex]++;
					V_InstanceBill* Instance = &ClusterInstances[ClusterIndex][ClusterCount];

					SetupInstance(Instance, Point->Position, Point->Normal, Point->Color.RGBA);

					InObjectData.ClusterInstanceCount[ClusterIndices[ClusterIndex]]++;
				}
				else
				{
					--ClusterAlphaInstances[ClusterIndex];

					V_InstanceBill* Instance = ClusterAlphaInstances[ClusterIndex];

					SetupInstance(Instance, Point->Position, Point->Normal, (Point->Color.RGBA & 0xFFFFFF) | ((uint8)(Alpha * PointList->Alpha * 255.0f) << 24));

					InObjectData.ClusterAlphaInstanceOffsets[ClusterIndices[ClusterIndex]] -= sizeof(V_InstanceBill);
					InObjectData.ClusterAlphaInstanceCount[ClusterIndices[ClusterIndex]]++;

					bAnyAlpha = true;
				}
			}
		}

		Buffer = Buffer->Next;
	}

	if (bAnyAlpha)
	{
		InObjectData.Flags.Set(ml::DrMdoMpfObjectRenderDataFlag_Alpha);
	}

	InInstanceBuffer->EndWrite(InstancesCursor);
}

ml::DrMdoPointerAlphaManager& ml::DrMdoMpfRenderData::GetPointerAlphaManager()
{
	return *PointerAlphaManager;
}

uint32 ml::DrMdoMpfRenderData::GetObjectInstanceCount(uint32 InObjectIndex) const
{
	return ObjectRenderData[InObjectIndex].InstanceCount;
}

const ml::DrMdoMpfObjectRenderData& ml::DrMdoMpfRenderData::GetObjectRenderData(uint32 InObjectIndex) const
{
	return ObjectRenderData[InObjectIndex];
}

void ml::DrMdoMpfRenderData::Callback_InstFirst(uint32 InObjectIndex, ml::DrMdoMpfObjectRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance)
{
	InBuffer->InstanceList = mm::Cast<const ml::bin::DrMdoMpfInstance*>(MpfManager->GetTempMemoryBlock(sizeof(ml::bin::DrMdoMpfInstance*) * BUFFER_INSTANCE_COUNT));
	InBuffer->InstanceList[0] = InBinInstance;
	InBuffer->InstanceCount = 1;
	InBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstAdd;
}

void ml::DrMdoMpfRenderData::Callback_InstAdd(uint32 InObjectIndex, ml::DrMdoMpfObjectRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance)
{
	InBuffer->InstanceList[InBuffer->InstanceCount] = InBinInstance;
	InBuffer->InstanceCount++;

	if (InBuffer->InstanceCount >= BUFFER_INSTANCE_COUNT)
	{
		InBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstSwap;
	}
}

void ml::DrMdoMpfRenderData::Callback_InstSwap(uint32 InObjectIndex, ml::DrMdoMpfObjectRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance)
{
	ml::DrMdoMpfObjectRenderBuffer* NewBuffer = MpfManager->GetTempMemory<ml::DrMdoMpfObjectRenderBuffer>();

	NewBuffer->InstanceList = mm::Cast<const ml::bin::DrMdoMpfInstance*>(MpfManager->GetTempMemoryBlock(sizeof(ml::bin::DrMdoMpfInstance*) * BUFFER_INSTANCE_COUNT));
	NewBuffer->InstanceList[0] = InBinInstance;
	NewBuffer->InstanceCount = 1;
	NewBuffer->Next = nullptr;
	NewBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstAdd;

	InBuffer->Next = NewBuffer;

	ObjectRenderData[InObjectIndex].Buffer = NewBuffer;
}

void ml::DrMdoMpfRenderData::Callback_InstAlphaFirst(uint32 InObjectIndex, ml::DrMdoMpfObjectAlphaRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha)
{
	InBuffer->InstanceList = mm::Cast<const ml::bin::DrMdoMpfInstance*>(MpfManager->GetTempMemoryBlock(sizeof(ml::bin::DrMdoMpfInstance*) * BUFFER_ALPHA_INSTANCE_COUNT));
	InBuffer->AlphaList = mm::Cast<uint8>(MpfManager->GetTempMemoryBlock(sizeof(uint8) * BUFFER_ALPHA_INSTANCE_COUNT));
	InBuffer->InstanceList[0] = InBinInstance;
	InBuffer->AlphaList[0] = (uint8)(InAlpha * 255.0f);
	InBuffer->InstanceCount = 1;
	InBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstAlphaAdd;
}

void ml::DrMdoMpfRenderData::Callback_InstAlphaAdd(uint32 InObjectIndex, ml::DrMdoMpfObjectAlphaRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha)
{
	InBuffer->InstanceList[InBuffer->InstanceCount] = InBinInstance;
	InBuffer->AlphaList[InBuffer->InstanceCount] = (uint8)(InAlpha * 255.0f);
	InBuffer->InstanceCount++;

	if (InBuffer->InstanceCount >= BUFFER_ALPHA_INSTANCE_COUNT)
	{
		InBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstAlphaSwap;
	}
}

void ml::DrMdoMpfRenderData::Callback_InstAlphaSwap(uint32 InObjectIndex, ml::DrMdoMpfObjectAlphaRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha)
{
	ml::DrMdoMpfObjectAlphaRenderBuffer* NewBuffer = MpfManager->GetTempMemory<ml::DrMdoMpfObjectAlphaRenderBuffer>();

	NewBuffer->InstanceList = mm::Cast<const ml::bin::DrMdoMpfInstance*>(MpfManager->GetTempMemoryBlock(sizeof(ml::bin::DrMdoMpfInstance*) * BUFFER_ALPHA_INSTANCE_COUNT));
	NewBuffer->AlphaList = mm::Cast<uint8>(MpfManager->GetTempMemoryBlock(sizeof(uint8) * BUFFER_ALPHA_INSTANCE_COUNT));
	NewBuffer->InstanceList[0] = InBinInstance;
	NewBuffer->AlphaList[0] = (uint8)(InAlpha * 255.0f);
	NewBuffer->InstanceCount = 1;
	NewBuffer->Next = nullptr;
	NewBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_InstAlphaAdd;

	InBuffer->Next = NewBuffer;

	ObjectRenderData[InObjectIndex].AlphaBuffer = NewBuffer;
}

void ml::DrMdoMpfRenderData::Callback_AutoFirst(uint32 InObjectIndex, ml::DrMdoMpfObjectAutoRenderBuffer* InBuffer, ml::DrMdoMpfAutoPointList* InPointList)
{
	InBuffer->PointListList = mm::Cast<ml::DrMdoMpfAutoPointList*>(MpfManager->GetTempMemoryBlock(sizeof(ml::DrMdoMpfAutoPointList*) * BUFFER_POINT_LIST_COUNT));
	InBuffer->PointListList[0] = InPointList;
	InBuffer->PointListCount = 1;
	InBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_AutoAdd;
}

void ml::DrMdoMpfRenderData::Callback_AutoAdd(uint32 InObjectIndex, ml::DrMdoMpfObjectAutoRenderBuffer* InBuffer, ml::DrMdoMpfAutoPointList* InPointList)
{
	InBuffer->PointListList[InBuffer->PointListCount] = InPointList;
	InBuffer->PointListCount++;

	if (InBuffer->PointListCount >= BUFFER_POINT_LIST_COUNT)
	{
		InBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_AutoSwap;
	}
}

void ml::DrMdoMpfRenderData::Callback_AutoSwap(uint32 InObjectIndex, ml::DrMdoMpfObjectAutoRenderBuffer* InBuffer, ml::DrMdoMpfAutoPointList* InPointList)
{
	ml::DrMdoMpfObjectAutoRenderBuffer* NewBuffer = MpfManager->GetTempMemory<ml::DrMdoMpfObjectAutoRenderBuffer>();

	NewBuffer->PointListList = mm::Cast<ml::DrMdoMpfAutoPointList*>(MpfManager->GetTempMemoryBlock(sizeof(ml::DrMdoMpfAutoPointList*) * BUFFER_POINT_LIST_COUNT));
	NewBuffer->PointListList[0] = InPointList;
	NewBuffer->PointListCount = 1;
	NewBuffer->Next = nullptr;
	NewBuffer->Callback = &ml::DrMdoMpfRenderData::Callback_AutoAdd;

	InBuffer->Next = NewBuffer;

	ObjectRenderData[InObjectIndex].AutoBuffer = NewBuffer;
}
