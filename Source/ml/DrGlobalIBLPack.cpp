#include "DrGlobalIBLPack.h"

#include "DrGlobalIBLPackBinary.h"
#include "DrLightObjGlobalIBL.h"
#include "DrManager.h"
#include "DrShdLightGlobalIBL.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"

ml::DrGlobalIBLPack::DrGlobalIBLPack(const ml::bin::DrMdoGlobalIBLPackData* InBinData, uint8 InViewIndex)
{
	BinData = InBinData;
	ViewIndex = InViewIndex;

	MM_ASSERT(InBinData->Version == ml::bin::GIBL_VERSION);
}

ml::DrGlobalIBLPack::~DrGlobalIBLPack()
{
	for (ml::DrLightObjGlobalIBL* LightObj : LightObjs)
	{
		mm::Delete(ml::DrManager::Get().GetClassMem(), LightObj);
	}
}

void ml::DrGlobalIBLPack::Initialize()
{
	MeshDataBuffer.Initialize(mm::Mem::Offset(BinData, BinData->MeshDataOffset), BinData->MeshDataSize, grlib::BufferUsageFlag_Vertex | grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_None);

	ml::DrManager& DrawManager = ml::DrManager::Get();

	LightObjs.Initialize(DrawManager.GetClassMem(), BinData->LightCount);
	LightObjs.Resize(BinData->LightCount);

	ml::DrShdLightGlobalIBL& ShaderGlobalIBL = DrawManager.GetShaderManager().GetLightManager().GetGlobalIBL();

	for (uint32 i = 0; i < BinData->LightCount; ++i)
	{
		const ml::bin::DrMdoGlobalIBLPackLight* BinLight = mm::Mem::Offset<ml::bin::DrMdoGlobalIBLPackLight>(BinData, BinData->LightsOffset, i);

		ml::DrLightObjGlobalIBL* LightObj = mm::New<ml::DrLightObjGlobalIBL>(MM_TAG_ALLOC(DrawManager.GetClassMem()));

		LightObj->Initialize(BinData, BinLight, i, this);

		LightObjs[i] = LightObj;

		ShaderGlobalIBL.RegisterLight(LightObj, ViewIndex);
	}
}

void ml::DrGlobalIBLPack::Finalize()
{
	ml::DrShdLightGlobalIBL& ShaderGlobalIBL = ml::DrManager::Get().GetShaderManager().GetLightManager().GetGlobalIBL();

	for (ml::DrLightObjGlobalIBL* LightObj : LightObjs)
	{
		ShaderGlobalIBL.UnregisterLight(LightObj, ViewIndex);
	}
}

void ml::DrGlobalIBLPack::Update()
{
	if (Flags.Test(ml::DrGlobalIBLPackFlag_Disabled) != PrevFlags.Test(ml::DrGlobalIBLPackFlag_Disabled))
	{
		ml::DrShdLightGlobalIBL& ShaderGlobalIBL = ml::DrManager::Get().GetShaderManager().GetLightManager().GetGlobalIBL();

		if (Flags.Test(ml::DrGlobalIBLPackFlag_Disabled))
		{
			for (ml::DrLightObjGlobalIBL* LightObj : LightObjs)
			{
				ShaderGlobalIBL.UnregisterLight(LightObj, ViewIndex);
			}
		}
		else
		{
			for (ml::DrLightObjGlobalIBL* LightObj : LightObjs)
			{
				ShaderGlobalIBL.RegisterLight(LightObj, ViewIndex);
			}
		}
	}

	if (not Flags.Test(ml::DrGlobalIBLPackFlag_Disabled))
	{
		for (ml::DrLightObjGlobalIBL* LightObj : LightObjs)
		{
			LightObj->Update();
		}
	}

	PrevFlags = Flags;
}

void ml::DrGlobalIBLPack::Release()
{
	Flags.Set(ml::DrGlobalIBLPackFlag_PendingReleaseEven + ml::DrDblNext);
}

void ml::DrGlobalIBLPack::SetEnabled(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Clear(ml::DrGlobalIBLPackFlag_Disabled);
	}
	else
	{
		Flags.Set(ml::DrGlobalIBLPackFlag_Disabled);
	}
}

bool ml::DrGlobalIBLPack::IsPendingRelease() const
{
	return Flags.Test(ml::DrGlobalIBLPackFlag_PendingReleaseEven + ml::DrDblNow);
}

grlib::Buffer1* ml::DrGlobalIBLPack::GetMeshDataBuffer()
{
	return &MeshDataBuffer;
}
