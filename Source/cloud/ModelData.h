#pragma once

#include "cloud.h"

#include "grlib/Buffer1.h"
#include "grlib/IndexBuffer.h"
#include "grlib/VertexBuffer.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(cloud)

enum ModelDataFlag : uint8
{
	ModelDataFlag_Disp,
	ModelDataFlag_PendingDisp,
	ModelDataFlag_PendingReleaseEven,
	ModelDataFlag_PendingReleaseOdd,
	ModelDataFlag_Release,
	ModelDataFlag_COUNT,
};

MM_ENUM_BITMAP(ModelDataFlag, ModelDataFlags);

class ModelData : public mm::NoCopy
{
public:
	ModelData();
	~ModelData();
	void Initialize(const void* InBinData);
	void Finalize();
	bool Update();
	void Release();
	void Render(uint32 InMeshIndex);
	void SetDisp(bool bInEnable);
	bool IsDisp() const;

private:
	MM_INTRUSIVE_LIST_OBJ(cloud::ModelData);
	const cloud::bin::ModelMesh* BinMeshes = nullptr;
	cloud::Model* Models = nullptr;
	cloud::ModelGeometry* GeometryBuffers = nullptr;
	uint32 ModelCount = 0;
	uint32 GeometryCount = 0;
	cloud::ModelDataFlags Flags;
	grlib::Buffer1 GeometryBuffer;
	void* WorkBuffer;
};

struct ModelGeometry
{
	grlib::VertexBuffer VertexBuffer;
	grlib::IndexBuffer IndexBuffer;
};

MM_NAMESPACE_END()
