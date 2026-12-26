#pragma once

#include "ptlib.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ptlib)

enum ForceType : uint32
{
	ForceType_Directional,
	ForceType_Radial,
	ForceType_Sphere,
	ForceType_Cylinder,
	ForceType_Ground,
	ForceType_Object,
};

struct AddForceParam
{
	ptlib::ForceType Type = ptlib::ForceType_Directional;
	int16 Delay = 0;
	int16 Duration = 0;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Force = mm::Vec3::Zero;
	float Range = 0.0f;
};

struct Force
{
	float ElapsedFrame = 0.0f;
	bool bNewFrame = false;
	ptlib::AddForceParam Params;
};

class ForceManager : public mm::PtrSingleton<ptlib::ForceManager>
{
public:
	static void Create();
	static void Destroy();

	virtual ~ForceManager() override;
	void Update(float InDeltaFrame);
	void MoveForce(ptlib::Particle* InParticle, float InDeltaFrame);
	void AddForce(const ptlib::AddForceParam& InParams);
	bool IsActive() const;

private:
	mm::InlineVector<ptlib::Force*, 128> Forces;
};

MM_NAMESPACE_END()
