#include "SceneObj.h"

ml::SceneObj::SceneObj(ml::Scene* InScene, ml::SceneObjType InType)
{
	Scene = InScene;
	Type = InType;
}

ml::SceneObj::~SceneObj()
{
}

void ml::SceneObj::Update()
{
}

void ml::SceneObj::Tail()
{
}

void ml::SceneObj::Release()
{
	bRelease = true;
}

ml::SceneObjType ml::SceneObj::GetType() const
{
	return Type;
}

bool ml::SceneObj::IsRelease() const
{
	return bRelease;
}
