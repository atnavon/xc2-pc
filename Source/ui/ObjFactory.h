#pragma once

#include "ui.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

enum ObjBuildInfoType : uint8
{
	ObjBuildInfoType_Bdat,
	ObjBuildInfoType_UIO,
};

struct ObjBuildParams
{
	uint8 Priority;
	ui::GroupType GroupType;
	uint16 LayerId;
	ui::ObjBuildInfoType InfoType;
	const char* Name = nullptr;
	ui::Group* Group = nullptr;
};

struct ObjFactoryBuild
{
	ui::ObjBuildParams Params;
	ui::BuildInfo* BuildInfo = nullptr;
	ui::ResourcePack* ResourcePack = nullptr;
	bool bPreload = false;
};

struct ObjFactoryPreloadResource
{
	ui::BuildInfo* BuildInfo = nullptr;
	ui::ResourcePack* ResourcePack = nullptr;
};

class ObjFactory : public mm::PtrSingleton<ui::ObjFactory>
{
public:
	ObjFactory();
	virtual ~ObjFactory() override;
	void Update();
	void AddBuild(const ui::ObjBuildParams& InParams);
	void CreateRootObj(const ui::ObjFactoryBuild& InBuild);
	void SetupChildObjects(ui::ObjHandle InRootObjHandle, const ui::ObjFactoryBuild& InBuild);
	void SetupObjInput(ui::ObjHandle InRootObjHandle, const ui::ObjFactoryBuild& InBuild);
	void AddPreloadResource(ui::ObjBuildInfoType InType, const char* InName);
	void RemovePreloadResource(const char* InName);
	void ClearPreloadResources();
	bool IsLoading() const;

private:
	mm::Vector<ui::ObjFactoryBuild> Builds;
	mm::InlineVector<ui::ObjFactoryPreloadResource, 8> PreloadResources;
};

MM_NAMESPACE_END()
