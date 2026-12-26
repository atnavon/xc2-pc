#include "DrPixelShadowCacheObj.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrPixelShadowCacheManager.h"

#include "grlib/State.h"

ml::DrPixelShadowCacheObj::DrPixelShadowCacheObj()
{
}

ml::DrPixelShadowCacheObj::~DrPixelShadowCacheObj()
{
	Finalize();
}

void ml::DrPixelShadowCacheObj::Initialize(uint32 InTableIndex, uint32 InTileIndex, uint32 InTargetSize)
{
	Table = InTableIndex;
	Id = (InTableIndex * ml::SCACHE_TILE_COUNT) + InTileIndex;
	IdFlag = 1ULL << Id;

	DepthTarget.InitializeDepthStencil(InTargetSize, InTargetSize, grlib::Format_DEPTH16, false, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
	DepthTarget.SetDebugName(mm::Str32::Format("Shadow cache %d:%d", InTableIndex, InTileIndex));

	Flags.Clear(ml::DrPixelShadowCacheObjFlag_Clear);
}

void ml::DrPixelShadowCacheObj::Finalize()
{
	DepthTarget.FinalizeDepthStencil();
}

void ml::DrPixelShadowCacheObj::RenderBegin()
{
	if (not Flags.Test(ml::DrPixelShadowCacheObjFlag_Clear))
	{
		DepthTarget.ClearDepthStencil(1.0f, 0);
		Flags.Set(ml::DrPixelShadowCacheObjFlag_Clear);
	}

	grlib::State::SetDepthStencilTargetOnly(&DepthTarget, true);

	ml::DrManager::Get().GetCalcManager().GetViewManager().ShadowBegin(ViewMatrix);
}

void ml::DrPixelShadowCacheObj::RenderEnd()
{
}

void ml::DrPixelShadowCacheObj::AllocateGrid(const mm::Vec3& InLightPos, const mm::Mat44& InViewMatrix, const mm::Mat44& InProjMatrix, int32 InGridPosX, int32 InGridPosY)
{
	LightPos = InLightPos;
	ViewMatrix = InViewMatrix;
	ProjMatrix = InProjMatrix;
	ViewProjMatrix = mm::Mat44::Mul(ViewMatrix, ProjMatrix);
	FrustumClipper.SetMatrix(ViewProjMatrix);

	GridPosX = InGridPosX;
	GridPosY = InGridPosY;
	Flags.Set(ml::DrPixelShadowCacheObjFlag_Grid);
}

void ml::DrPixelShadowCacheObj::SetNewGrid()
{
	Flags.Clear(ml::DrPixelShadowCacheObjFlag_Clear);
	Flags.Clear(ml::DrPixelShadowCacheObjFlag_Grid);
}

void ml::DrPixelShadowCacheObj::SetClear()
{
	Flags.Clear(ml::DrPixelShadowCacheObjFlag_Clear);
}

void ml::DrPixelShadowCacheObj::SetBigMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrPixelShadowCacheObjFlag_BigMode);
	}
	else
	{
		Flags.Clear(ml::DrPixelShadowCacheObjFlag_BigMode);
	}
}

bool ml::DrPixelShadowCacheObj::ClipTest(const mm::Vec3& InCenter, float InRadius) const
{
	return FrustumClipper.ClipTestSphere(InCenter, InRadius);
}

int32 ml::DrPixelShadowCacheObj::GetGridPosX() const
{
	return GridPosX;
}

int32 ml::DrPixelShadowCacheObj::GetGridPosY() const
{
	return GridPosY;
}

uint32 ml::DrPixelShadowCacheObj::GetTableIndex() const
{
	return Table;
}

uint32 ml::DrPixelShadowCacheObj::GetId() const
{
	return Id;
}

uint64 ml::DrPixelShadowCacheObj::GetIdFlag() const
{
	return IdFlag;
}

bool ml::DrPixelShadowCacheObj::IsGrid() const
{
	return Flags.Test(ml::DrPixelShadowCacheObjFlag_Grid);
}

bool ml::DrPixelShadowCacheObj::IsBigMode() const
{
	return Flags.Test(ml::DrPixelShadowCacheObjFlag_BigMode);
}

bool ml::DrPixelShadowCacheObj::IsTwoSided() const
{
	return Flags.Test(ml::DrPixelShadowCacheObjFlag_TwoSided);
}

const mm::Vec3& ml::DrPixelShadowCacheObj::GetLightPos() const
{
	return LightPos;
}

const mm::Mat44& ml::DrPixelShadowCacheObj::GetViewMatrix() const
{
	return ViewMatrix;
}

const mm::Mat44& ml::DrPixelShadowCacheObj::GetProjMatrix() const
{
	return ProjMatrix;
}

const mm::Mat44& ml::DrPixelShadowCacheObj::GetViewProjMatrix() const
{
	return ViewProjMatrix;
}

grlib::DepthStencilTarget* ml::DrPixelShadowCacheObj::GetDepthTarget()
{
	return &DepthTarget;
}
