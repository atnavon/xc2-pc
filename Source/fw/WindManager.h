#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class WindManager : public fw::Manager, public mm::PtrSingleton<fw::WindManager>
{
public:
	WindManager();
	virtual ~WindManager() override;
	virtual bool Initialize() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void BuildWorld(const wnd::ResWind* InResWind);
	void DestroyWorld();
	void SetGlobalWind(uint32 InIndex);
	fw::WindResource* CreateWindResource(const mm::Vec3& InBoundsMin, const mm::Vec3& InBoundsMax);
	fw::WindProbe* CreateProbe(uint32 InLocalWindHitCapacity, float InRadius, fw::ReferenceFrame* InFrame, bool bInGlobal);
	void CreateImpulse(const mm::Vec3& InPosition, float InDistanceMax, float InDistanceMin, float InPower, float InDuration);
	void AddProbe(fw::WindProbe* InProbe);
	void RemoveProbe(fw::WindProbe* InProbe);
	void AddImpulse(fw::WindImpulse* InImpulse);
	void RemoveImpulse(fw::WindImpulse* InImpulse);
	const mm::Vec3& GetGlobalWindPower() const;

private:
	mm::Ref<fw::CommonResource> ParamResource;
	mm::Ref<const fw::ParamList> ParamList;
	mm::Ref<wnd::World> World;
	mm::Ref<fw::WindProbe> DefaultProbe;
	fw::WindProbe* GlobalProbe = nullptr;
	mm::IntrusiveList<fw::WindProbe> Probes;
	mm::IntrusiveList<fw::WindImpulse> Impulses;
};

MM_NAMESPACE_END()
