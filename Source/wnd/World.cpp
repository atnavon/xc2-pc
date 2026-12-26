#include "World.h"

#include "AreaWind.h"
#include "BoxShape.h"
#include "BroadphaseOctree.h"
#include "CompoundWind.h"
#include "LocalWind.h"
#include "Probe.h"
#include "ResWind.h"
#include "SphereShape.h"

#include "mm/BinaryArray.h"

static bool SphereSphereCollision(wnd::Object* InObject1, wnd::Object* InObject2, float& OutDistance)
{
	mm::Vec3 Vector = InObject1->GetTransform().Position - InObject2->GetTransform().Position;
	float DistanceSqr = mm::Vec3::LengthSqr(Vector);
	wnd::SphereShape* Sphere1 = mm::BaseCast<wnd::SphereShape>(InObject1->GetShape());
	wnd::SphereShape* Sphere2 = mm::BaseCast<wnd::SphereShape>(InObject2->GetShape());

	if (DistanceSqr >= mm::Math::Sqr(Sphere1->GetRadius() + Sphere2->GetRadius()))
	{
		return false;
	}

	OutDistance = mm::Math::Sqrt(DistanceSqr);

	return true;
}

static bool SphereBoxCollision(wnd::Object* InObject1, wnd::Object* InObject2, float& OutDistance)
{
	mm::Vec3 Vector = InObject1->GetTransform().Position - InObject2->GetTransform().Position;
	mm::Vec3 LocalVector = mm::Quat::InverseRotate(InObject2->GetTransform().Rotation, Vector);
	wnd::SphereShape* Sphere = mm::BaseCast<wnd::SphereShape>(InObject1->GetShape());
	wnd::BoxShape* Box = mm::BaseCast<wnd::BoxShape>(InObject2->GetShape());
	mm::Vec3 LocalExtent = Box->GetSize() + mm::Vec3(Sphere->GetRadius());

	if (not mm::Vec3::IsWithin(LocalVector, -LocalExtent, LocalExtent))
	{
		return false;
	}

	OutDistance = mm::Vec3::Length(Vector);

	return true;
}

wnd::World::World(mm::MemHandle InMemHandle, const wnd::ResWind* InResWind, const wnd::ResCompoundWind** InResGlobalWinds, uint32 InGlobalWindCount)
	: mm::RefObj(InMemHandle)
{
	Broadphase <<= mm::New<wnd::BroadphaseOctree>(MM_TAG_ALLOC(InMemHandle), InMemHandle, InResWind);

	for (uint32 i = 0; i < InResWind->AreaWinds.GetSize(); ++i)
	{
		const wnd::ResAreaWind* ResAreaWind = &InResWind->AreaWinds[i];
		wnd::AreaWindParams AreaWindParams;

		AreaWindParams.ResCompoundWind = InResGlobalWinds[ResAreaWind->GlobalWindIndex];

		if (ResAreaWind->ResShape->Type == wnd::ShapeType_Sphere)
		{
			AreaWindParams.Shape = mm::New<wnd::SphereShape>(MM_TAG_ALLOC(InMemHandle), InMemHandle, ResAreaWind->ResShape->Radius);
		}
		else if (ResAreaWind->ResShape->Type == wnd::ShapeType_Box)
		{
			AreaWindParams.Shape = mm::New<wnd::BoxShape>(MM_TAG_ALLOC(InMemHandle), InMemHandle, ResAreaWind->ResShape->Size);
		}

		AreaWindParams.Transform = &ResAreaWind->Transform;
		AreaWindParams.BlendDuration = ResAreaWind->BlendDuration;

		wnd::AreaWind* AreaWind = mm::New<wnd::AreaWind>(MM_TAG_ALLOC(InMemHandle), InMemHandle, AreaWindParams);

		AddAreaWind(AreaWind);

		mm::SafeRelease(AreaWindParams.Shape);
		mm::SafeRelease(AreaWind);
	}

	GlobalWindNodes.Initialize(InMemHandle, InGlobalWindCount);

	for (uint32 i = 0; i < GlobalWindNodes.GetSize(); ++i)
	{
		GlobalWindNodes[i].SetResCompoundWind(InResGlobalWinds[i]);
	}

	CollisionFuncs[wnd::ShapeType_Sphere][wnd::ShapeType_Sphere] = SphereSphereCollision;
	CollisionFuncs[wnd::ShapeType_Sphere][wnd::ShapeType_Box] = SphereBoxCollision;
}

wnd::World::~World()
{
	while (not LocalWinds.IsEmpty())
	{
		RemoveLocalWind(LocalWinds.GetHead());
	}

	while (not AreaWinds.IsEmpty())
	{
		RemoveAreaWind(AreaWinds.GetHead());
	}

	while (not Probes.IsEmpty())
	{
		RemoveProbe(Probes.GetHead());
	}

	DelayRelease();
}

void wnd::World::Update(float InDeltaTime)
{
	DelayRelease();

	ElapsedTime += InDeltaTime;

	wnd::UpdateInfo UpdateInfo;

	UpdateInfo.DeltaTime = InDeltaTime;
	UpdateInfo.ElapsedTime = ElapsedTime;

	GlobalWind.Update(UpdateInfo);

	for (wnd::AreaWind* AreaWind : AreaWinds)
	{
		AreaWind->Update(UpdateInfo);
	}

	if (not Probes.IsEmpty())
	{
		Broadphase->CalculateOverlapping(Probes);

		for (wnd::Probe* Probe : Probes)
		{
			wnd::OverlappingCache* OverlappingCache = Probe->GetOverlappingCache();
			mm::FixedVector<wnd::LocalWind*>& LocalWindHitCache = Probe->GetLocalWindHitCache();
			wnd::AreaWind* BestAreaWind = nullptr;
			float BestAreaWindDistance = FLT_MAX;

			LocalWindHitCache.Clear();

			for (wnd::Object* Object : OverlappingCache->Objects)
			{
				if (const auto& CollisionFunc = CollisionFuncs[Probe->GetShape()->GetType()][Object->GetShape()->GetType()])
				{
					float Distance;

					if (CollisionFunc(Probe, Object, Distance))
					{
						switch (Object->GetType())
						{
							case wnd::ObjectType_AreaWind:
							{
								if (Distance < BestAreaWindDistance)
								{
									BestAreaWind = mm::BaseCast<wnd::AreaWind>(Object);
									BestAreaWindDistance = Distance;
								}

								break;
							}
							case wnd::ObjectType_LocalWind:
							{
								if (not LocalWindHitCache.IsFull())
								{
									LocalWindHitCache.Add(mm::BaseCast<wnd::LocalWind>(Object));
								}

								break;
							}
						}
					}
				}
			}

			Probe->SetAreaWind(BestAreaWind);
		}

		for (wnd::Probe* Probe : Probes)
		{
			Probe->Update(UpdateInfo);
		}
	}
}

void wnd::World::DelayRelease()
{
	for (auto Iter = PendingReleaseObjects.Iter(); Iter; ++Iter)
	{
		wnd::Object* Object = *Iter;

		Iter.RemoveCurrent();

		mm::SafeRelease(Object);
	}
}

void wnd::World::AddProbe(wnd::Probe* InProbe)
{
	InProbe->AddRef();

	Probes.Add(InProbe);

	CreateOverlappingCache(InProbe);

	Broadphase->CreateProxy(InProbe);

	InProbe->BindGlobalWind(&GlobalWind);
}

void wnd::World::RemoveProbe(wnd::Probe* InProbe)
{
	InProbe->SetAreaWind(nullptr);
	InProbe->UnbindGlobalWind();

	DestroyOverlappingCache(InProbe);

	Broadphase->DestroyProxy(InProbe);

	Probes.Remove(InProbe);
	PendingReleaseObjects.Add(InProbe);
}

void wnd::World::AddAreaWind(wnd::AreaWind* InAreaWind)
{
	if (Broadphase->AddObject(InAreaWind))
	{
		InAreaWind->AddRef();

		AreaWinds.Add(InAreaWind);
	}
}

void wnd::World::RemoveAreaWind(wnd::AreaWind* InAreaWind)
{
	Broadphase->RemoveObject(InAreaWind);

	AreaWinds.Remove(InAreaWind);
	PendingReleaseObjects.Add(InAreaWind);
}

void wnd::World::AddLocalWind(wnd::LocalWind* InLocalWind)
{
	if (Broadphase->AddObject(InLocalWind))
	{
		InLocalWind->AddRef();

		LocalWinds.Add(InLocalWind);
	}
}

void wnd::World::RemoveLocalWind(wnd::LocalWind* InLocalWind)
{
	Broadphase->RemoveObject(InLocalWind);

	LocalWinds.Remove(InLocalWind);
	PendingReleaseObjects.Add(InLocalWind);
}

void wnd::World::CreateOverlappingCache(wnd::Probe* InProbe)
{
	MM_ASSERT(not InProbe->GetOverlappingCache());

	InProbe->SetOverlappingCache(OverlappingCachePool.Allocate());
}

void wnd::World::DestroyOverlappingCache(wnd::Probe* InProbe)
{
	if (wnd::OverlappingCache* Cache = InProbe->GetOverlappingCache())
	{
		OverlappingCachePool.Free(Cache);
	}
}

bool wnd::World::SetGlobalWindIndex(uint32 InIndex)
{
	if (InIndex >= GlobalWindNodes.GetSize())
	{
		return false;
	}

	if (GlobalWindIndex != InIndex)
	{
		GlobalWind.ChangeNode(&GlobalWindNodes[InIndex], 1.0f);
		GlobalWindIndex = InIndex;
	}

	return true;
}

uint32 wnd::World::GetGlobalWindIndex() const
{
	return GlobalWindIndex;
}
