#include "GameObjListener.h"

#include "Obj.h"
#include "Util.h"

#include "gf/GfObjAcc.h"
#include "gf/GfObjManager.h"

static gmk::GameObjListener* Instance;

void gmk::GameObjListener::CreateInstance()
{
	if (not Instance)
	{
		Instance = mm::New<gmk::GameObjListener>(MM_TAG_ALLOC(GfMem_Program));
	}
	else
	{
		Instance->AddRef();
	}
}

void gmk::GameObjListener::DisposeInstance()
{
	if (Instance)
	{
		if (not Instance->Release())
		{
			Instance = nullptr;
		}
	}
}

gmk::GameObjListener::GameObjListener()
	: mm::RefObj(GfMem_Program)
{
	GfObjManager::AddListener(this, GfObjEventType_All);
}

gmk::GameObjListener::~GameObjListener()
{
	GfObjManager::RemoveListener(this);
}

void gmk::GameObjListener::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InGameObjHandle, GfObjType InObjType)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	if (gmk::Obj* Gmk = mm::Cast<gmk::Obj>(GameObjAcc.GetUserData(GfObjUserDataType_Gimmick)))
	{
		Gmk->OnGameObjEvent(InType, InGameObjHandle);
	}
}
