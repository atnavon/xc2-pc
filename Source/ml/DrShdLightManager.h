#pragma once

#include "ml.h"

#include "grlib/ShaderList.h"

MM_NAMESPACE(ml)

enum DrShdLightCategory : uint32
{
	DrShdLightCategory_Clustered,
	DrShdLightCategory_GlobalIBL,
	DrShdLightCategory_Tiled,
	DrShdLightCategory_COUNT,
};

enum DrShdLightClusteredType : uint32
{
	DrShdLightClusteredType_clustered,
	DrShdLightClusteredType_subtractClustered,
};

enum DrShdLightGlobalIBLType : uint32
{
	DrShdLightGlobalIBLType_giblListBack,
	DrShdLightGlobalIBLType_giblListFront,
	DrShdLightGlobalIBLType_giblRenderByList,
	DrShdLightGlobalIBLType_giblDirectFront,
};

enum DrShdLightTiledType : uint32
{
	DrShdLightTiledType_cmdlight,
};

class DrShdLightManager : public mm::NoCopy
{
public:
	explicit DrShdLightManager(ml::DrManager* InDrawManager);
	~DrShdLightManager();
	void CreateShaders();
	void BeginUpdateClustered();
	void EndUpdateClustered();
	void UpdateGlobalIBL();
	void SetActiveView(uint8 InViewIndex);
	void AddView(uint8 InViewIndex);
	void RemoveView(uint8 InViewIndex);
	ml::DrShdLightClustered& GetClustered();
	ml::DrShdLightClustered& GetClusteredSubtract();
	ml::DrShdLightGlobalIBL& GetGlobalIBL();
	ml::DrShdLightShader& GetClusteredShader(ml::DrShdLightClusteredType InType);
	ml::DrShdLightShader& GetGlobalIBLShader(ml::DrShdLightGlobalIBLType InType);

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrShdLightClustered* Clustered = nullptr;
	ml::DrShdLightClustered* ClusteredSubtract = nullptr;
	ml::DrShdLightGlobalIBL* GlobalIBL = nullptr;
	ml::DrShdLightShader* CategoryShaders[ml::DrShdLightCategory_COUNT] = {};
	grlib::ShaderList<ml::DrShdLightShader> ShaderList;
	ml::File* ShaderFile = nullptr;
};

MM_NAMESPACE_END()
