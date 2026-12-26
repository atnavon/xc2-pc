#pragma once

#include "ml.h"

#include "DrVertexFetch.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(ml)

struct DrShdLightClusteredView
{
	grlib::Buffer2 PointLightBuffer;
	grlib::Buffer2 SpotLightBuffer;
	grlib::Buffer2 ClusterListBuffer;
	grlib::Buffer2 IndexListBuffer;
	grlib::Buffer2 ParamBuffer;
	grlib::Buffer2 DataBuffer;
	uint32 PointLightCount = 0;
	uint32 SpotLightCount = 0;
	uint32 IndexCount = 0;
	float FirstClusterDepth = 0.0f;
	float ClusterDepthMul = 0.0f;
	float* ClusterDepthSplits = nullptr;
};

class DrShdLightClustered : public mm::NoCopy
{
public:
	explicit DrShdLightClustered(ml::DrManager* InDrawManager, bool bInSubtract);
	~DrShdLightClustered();
	void Initialize();
	void BeginUpdate();
	void EndUpdate();
	void SetActiveView(uint8 InViewIndex);
	void AddView(uint8 InViewIndex);
	void RemoveView(uint8 InViewIndex);
	void Render();
	void UpdateClusters();
	void FindClustersContainingSphere(int32& OutStartX, int32& OutEndX, int32& OutStartY, int32& OutEndY, int32& OutStartZ, int32& OutEndZ, const mm::Vec3& InCenter, float InRadius);
	bool TestPlaneCone(const mm::Vec3& InPlanePoint, const mm::Vec3& InPlaneDir, const mm::Vec3& InPos, const mm::Vec3& InDir, float InSize, float InHalfAngle);
	void RegisterPointLight(const ml::DrLightObjPoint* InLightObj);
	void RegisterSpotLight(const ml::DrLightObjSpot* InLightObj);
	const ml::DrShdLightClusteredParams& GetClusterParams(uint8 InViewIndex);
	grlib::Buffer2* GetPointLightBuffer(uint8 InViewIndex);
	grlib::Buffer2* GetSpotLightBuffer(uint8 InViewIndex);
	grlib::Buffer2* GetClusterListBuffer(uint8 InViewIndex);
	grlib::Buffer2* GetIndexListBuffer(uint8 InViewIndex);
	grlib::Buffer2* GetParamBuffer(uint8 InViewIndex);

private:
	static constexpr uint32 POINT_LIGHT_BUFFER_ITEM_SIZE = 48;
	static constexpr uint32 SPOT_LIGHT_BUFFER_ITEM_SIZE = 64;
	static constexpr uint32 CLUSTER_LIST_BUFFER_ITEM_SIZE = 8;
	static constexpr uint32 INDEX_LIST_BUFFER_ITEM_SIZE = 1;
	static constexpr uint32 PARAM_BUFFER_SIZE = 48;

	ml::DrManager* DrawManager = nullptr;
	bool bSubtract = false;
	uint8 ActiveViewIndex = 0;
	ml::DrShdLightClusteredView Views[ml::RENDER_VIEW_MAX];
	ml::DrShdLightClusteredLightNode** PointLightListHeads = nullptr;
	ml::DrShdLightClusteredLightNode** SpotLightListHeads = nullptr;
	ml::DrShdLightClusteredLightNode* LightListNodeBuffer = nullptr;
	uint32 LightListNodeCount = 0;
	uint32 LightListNodeMax = 0;
	void* PointLightBufferCursor = nullptr;
	void* SpotLightBufferCursor = nullptr;
	ml::DrVertexFetch VertexFetch;
	void* WorkBuffer = nullptr;
};

struct DrShdLightClusteredParams
{
	uint32 WidthClusterCount;
	uint32 HeightClusterCount;
	uint32 DepthClusterCount;
	uint32 ClusterLightMax;
	uint32 LightMax;
};

struct DrShdLightClusteredLightNode
{
	ml::DrShdLightClusteredLightNode* Next;
	uint16 LightIndex;
};

MM_NAMESPACE_END()
