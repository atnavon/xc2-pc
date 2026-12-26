#pragma once

#include "fw.h"

#include "DynamicsForceCalculator.h"

#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class WindForceCalculator : public fw::DynamicsForceCalculator
{
public:
	MM_RTTI_CHILD(fw::WindForceCalculator, fw::DynamicsForceCalculator);

	static fw::WindForceCalculator* Create();

	explicit WindForceCalculator(mm::MemHandle InMemHandle);
	virtual ~WindForceCalculator() override;
	virtual void AddForces(float InDeltaTime, const skd::Solver& InSolver, mm::Vec3* OutForces) override;
	void BindProbe(fw::WindProbe* InProbe);
	void UnbindProbe();

private:
	mm::Ref<fw::WindProbe> WindProbe;
	float Gain = 1.0f;
};

MM_NAMESPACE_END()
