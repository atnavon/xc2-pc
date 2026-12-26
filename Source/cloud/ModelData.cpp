#include "ModelData.h"

#include "Manager.h"
#include "Model.h"
#include "ModelDataBinary.h"
#include "ModelManager.h"
#include "ObjManager.h"

#include "mm/PackedBufferBuilder.h"

cloud::ModelData::ModelData()
{
}

cloud::ModelData::~ModelData()
{
	Finalize();
}

void cloud::ModelData::Initialize(const void* InBinData)
{
	cloud::Manager& CloudManager = cloud::Manager::Get();

	const cloud::bin::ModelData* BinData = mm::Cast<cloud::bin::ModelData>(InBinData);

	MM_ASSERT(BinData->Magic == cloud::bin::CMLD_MAGIC);

	const cloud::bin::ModelGeometryData* BinGeometryData = mm::Mem::Offset<cloud::bin::ModelGeometryData>(InBinData, BinData->GeometryDataOffset);

	ModelCount = BinData->ModelCount;
	GeometryCount = BinGeometryData->BuffersCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<cloud::Model>(ModelCount);
	Builder.Reserve<cloud::ModelGeometry>(GeometryCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(cloud::Mem_Work));

	Models = Builder.AddMany<cloud::Model>(ModelCount);
	GeometryBuffers = Builder.AddMany<cloud::ModelGeometry>(GeometryCount);

	GeometryBuffer.Initialize(mm::Mem::Offset(InBinData, BinGeometryData->RawDataOffset), BinGeometryData->RawDataSize, grlib::BufferUsageFlag_Vertex | grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_None);

	constexpr uint32 VertexSize = sizeof(float) * 3;
	constexpr uint32 IndexSize = sizeof(uint16);

	for (uint32 i = 0; i < GeometryCount; ++i)
	{
		const cloud::bin::ModelGeometryBuffer* BinGeometryBuffer = mm::Mem::Offset<cloud::bin::ModelGeometryBuffer>(InBinData, BinGeometryData->BuffersOffset, i);

		GeometryBuffers[i].VertexBuffer.Initialize(&GeometryBuffer, BinGeometryBuffer->VertexDataOffset, BinGeometryBuffer->VertexDataSize / VertexSize, VertexSize);
		GeometryBuffers[i].IndexBuffer.Initialize(&GeometryBuffer, BinGeometryBuffer->IndexDataOffset, BinGeometryBuffer->IndexDataSize / IndexSize, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int16);
	}

	BinMeshes = mm::Mem::Offset< cloud::bin::ModelMesh>(InBinData, BinData->MeshesOffset);

	cloud::ModelManager& ModelManager = CloudManager.GetObjManager().GetModelManager();

	for (uint32 i = 0; i < ModelCount; ++i)
	{
		const cloud::bin::Model* BinModel = mm::Mem::Offset<cloud::bin::Model>(InBinData, BinData->ModelsOffset, i);

		Models[i].Initialize(this, InBinData, BinModel);

		ModelManager.AddModel(&Models[i]);
	}
}

void cloud::ModelData::Finalize()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();

	for (uint32 i = 0; i < GeometryCount; ++i)
	{
		GeometryBuffers[i].VertexBuffer.Finalize();
		GeometryBuffers[i].IndexBuffer.Finalize();
	}

	cloud::ModelManager& ModelManager = CloudManager.GetObjManager().GetModelManager();

	for (uint32 i = 0; i < ModelCount; ++i)
	{
		ModelManager.RemoveModel(&Models[i]);
	}

	GeometryBuffer.Finalize();

	mm::SafeDestructN(GeometryBuffers, GeometryCount);
	mm::SafeDestructN(Models, ModelCount);
	mm::SafeFree(cloud::Mem_Work, WorkBuffer);
}

bool cloud::ModelData::Update()
{
	if (Flags.Test(cloud::ModelDataFlag_Release))
	{
		return false;
	}

	if (Flags.Test(cloud::ModelDataFlag_PendingDisp))
	{
		Flags.Set(cloud::ModelDataFlag_Disp);
		Flags.Clear(cloud::ModelDataFlag_PendingDisp);
	}
	else
	{
		Flags.Clear(cloud::ModelDataFlag_Disp);
	}

	if (Flags.Test(cloud::ModelDataFlag_PendingReleaseEven + ml::DrDblNow))
	{
		Flags.Set(cloud::ModelDataFlag_Release);
		Flags.Clear(cloud::ModelDataFlag_Disp);
	}

	return true;
}

void cloud::ModelData::Release()
{
	Flags.Set(cloud::ModelDataFlag_PendingReleaseEven + ml::DrDblNext);
}

void cloud::ModelData::Render(uint32 InMeshIndex)
{
	const cloud::bin::ModelMesh* BinMesh = &BinMeshes[InMeshIndex];

	GeometryBuffers[BinMesh->GeometryBufferIndex].VertexBuffer.BindVertexBuffer(0, 0);
	GeometryBuffers[BinMesh->GeometryBufferIndex].IndexBuffer.Draw(BinMesh->FirstIndex, BinMesh->IndexCount);
}

void cloud::ModelData::SetDisp(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(cloud::ModelDataFlag_PendingDisp);
	}
	else
	{
		Flags.Clear(cloud::ModelDataFlag_Disp);
		Flags.Clear(cloud::ModelDataFlag_PendingDisp);
	}
}

bool cloud::ModelData::IsDisp() const
{
	return Flags.Test(cloud::ModelDataFlag_Disp);
}
