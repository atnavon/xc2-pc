#pragma once

#include "gf.h"

#include "GfEnemyCommon.h"
#include "IGfObjListener.h"

#include "gmk/Common.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfRelativeSummonEnemyParams
{
	GfObjHandle OwnerObjHandle;
	uint32 SummonId = 0;
	mm::Vec3 Position = mm::Vec3::Zero;
	bool bAbsolute = false;
};

struct GfRelativeSummonEnemyPopInfo
{
	uint8 Index = 0;
	uint16 ArrangeId = 0;
	GfEnemyActType ActType = GfEnemyActType_Walk;
	float ChestHeight = 0.0f;
	mm::Vec3 Position = mm::Vec3::Zero;
	bool bRequested = false;
};

struct GfRelativeSummonEnemyWaitInfo
{
	GfRelativeSummonEnemyPopInfo* PopInfo = nullptr;
	GfObjHandle ObjHandle;
};

class GfRelativeSummonEnemy : public IGfObjListener
{
public:
	explicit GfRelativeSummonEnemy(const GfRelativeSummonEnemyParams& InParams);
	virtual ~GfRelativeSummonEnemy() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	void Create(const GfRelativeSummonEnemyParams& InParams);
	void Dispose();
	void DisposeEnemies(bool bInFadeOut);
	void DisposeWaitEnemies();
	void Update();
	bool IsOwnerValid() const;
	void UpdatePopEnemy();
	void UpdateDepopEnemy();
	void UpdatePopPosition();
	bool GetPopPosition(mm::Vec3& OutPosition, const GfRelativeSummonEnemyPopInfo& InPopInfo) const;
	void RemoveEnemy(GfObjHandle InObjHandle);
	uint32 GetEnemyCount() const;
	GfObjHandle GetEnemy(uint32 InIndex) const;
	bool IsValid() const;

private:
	GfRelativeSummonEnemyParams Params;
	float Radius = 1.0f;
	float LimitRadius = 5.0f;
	gmk::DistHeightCond DepopCond;
	mm::Vector<GfRelativeSummonEnemyPopInfo> PopInfos;
	mm::Vector<GfRelativeSummonEnemyWaitInfo> WaitEnemies;
	mm::Vector<GfObjHandle> ObjHandles;
};

MM_NAMESPACE_END()
