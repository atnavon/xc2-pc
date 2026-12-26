#include "WindManager.h"

#include "CommonResource.h"
#include "ParamList.h"
#include "RenderParam.h"
#include "WindImpulse.h"
#include "WindProbe.h"
#include "WindResource.h"

#include "arc/Data.h"

#include "wnd/World.h"

fw::WindManager::WindManager()
{
}

fw::WindManager::~WindManager()
{
}

bool fw::WindManager::Initialize()
{
	if (not ParamResource)
	{
		ParamResource <<= fw::CommonResource::Request(fw::Mem_Proc, "/param/wind.prm");
	}

	if (not ParamResource->IsLoaded())
	{
		return false;
	}

	arc::ArcData ArcData(ParamResource->GetAssetData());

	ParamList <<= fw::ParamList::Create(ArcData.GetFileAddress("wind.param"));

	return true;
}

void fw::WindManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (World)
	{
		uint32 NewGlobalWindIndex = fw::RenderParam::GetWindIndex(0);

		if (World->GetGlobalWindIndex() != NewGlobalWindIndex)
		{
			SetGlobalWind(NewGlobalWindIndex);
		}
	}

	for (fw::WindProbe* Probe : Probes)
	{
		Probe->Update();
	}

	mm::InlineVector<fw::WindImpulse*, 64> RemoveImpulses;

	for (fw::WindImpulse* Impulse : Impulses)
	{
		if (not Impulse->Update(InUpdateInfo))
		{
			RemoveImpulses.Add(Impulse);
		}
	}

	for (fw::WindImpulse* Impulse : RemoveImpulses)
	{
		mm::SafeRelease(Impulse);
	}

	if (World)
	{
		World->Update(InUpdateInfo.ElapsedGameTime);
	}
}

void fw::WindManager::BuildWorld(const wnd::ResWind* InResWind)
{
	if (not InResWind)
	{
		return;
	}

	if (not ParamList)
	{
		return;
	}

	const wnd::ResCompoundWind* ResGlobalWinds[20];

	for (uint32 i = 0; i < mm::CountOf(ResGlobalWinds); ++i)
	{
		ResGlobalWinds[i] = ParamList->GetParam<wnd::ResCompoundWind>(i);
	}

	World <<= mm::New<wnd::World>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, InResWind, ResGlobalWinds, mm::CountOf(ResGlobalWinds));

	DefaultProbe <<= CreateProbe(0, 0.0f, nullptr, false);
}

void fw::WindManager::DestroyWorld()
{
	fw::WindImpulse* IterImpulse = Impulses.GetHead();

	while (not Impulses.IsEmpty())
	{
		fw::WindImpulse* Impulse = IterImpulse;

		IterImpulse = Impulses.GetNext(IterImpulse);

		Impulse->Release();
	}

	Impulses.Clear();

	mm::SafeRelease(DefaultProbe);
	mm::SafeRelease(World);

	GlobalProbe = nullptr;
}

void fw::WindManager::SetGlobalWind(uint32 InIndex)
{
	if (World)
	{
		World->SetGlobalWindIndex(InIndex);
	}
}

fw::WindResource* fw::WindManager::CreateWindResource(const mm::Vec3& InBoundsMin, const mm::Vec3& InBoundsMax)
{
	fw::WindResource* Resource = mm::New<fw::WindResource>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc);

	Resource->SetAABB(InBoundsMin, InBoundsMax);

	return Resource;
}

fw::WindProbe* fw::WindManager::CreateProbe(uint32 InLocalWindHitCapacity, float InRadius, fw::ReferenceFrame* InFrame, bool bInGlobal)
{
	return mm::New<fw::WindProbe>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, InLocalWindHitCapacity, InRadius, InFrame, bInGlobal);
}

void fw::WindManager::CreateImpulse(const mm::Vec3& InPosition, float InDistanceMax, float InDistanceMin, float InPower, float InDuration)
{
	if (InDuration > FLT_EPSILON)
	{
		mm::New<fw::WindImpulse>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, InPosition, InDistanceMax, InDistanceMin, InPower, InDuration);
	}
}

void fw::WindManager::AddProbe(fw::WindProbe* InProbe)
{
	Probes.Add(InProbe);

	if (World)
	{
		World->AddProbe(InProbe->GetProbe());
	}

	if (InProbe->IsGlobal())
	{
		GlobalProbe = InProbe;
	}
}

void fw::WindManager::RemoveProbe(fw::WindProbe* InProbe)
{
	if (GlobalProbe == InProbe)
	{
		GlobalProbe = nullptr;
	}

	if (World)
	{
		World->RemoveProbe(InProbe->GetProbe());
	}

	Probes.Remove(InProbe);
}

void fw::WindManager::AddImpulse(fw::WindImpulse* InImpulse)
{
	if (World)
	{
		World->AddLocalWind(InImpulse->GetLocalWind());
	}

	Impulses.Add(InImpulse);
}

void fw::WindManager::RemoveImpulse(fw::WindImpulse* InImpulse)
{
	if (World)
	{
		World->RemoveLocalWind(InImpulse->GetLocalWind());
	}

	Impulses.Remove(InImpulse);
}

const mm::Vec3& fw::WindManager::GetGlobalWindPower() const
{
	if (GlobalProbe)
	{
		return GlobalProbe->GetWindForce();
	}

	if (DefaultProbe)
	{
		return DefaultProbe->GetWindForce();
	}

	return mm::Vec3::Zero;
}
