#pragma once

#include "anm.h"

#include "AsmBlender.h"
#include "StateMachine.h"
#include "Transform.h"

#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

class AsmControl : public mm::BinaryRefObj
{
public:
	explicit AsmControl(const anm::AsmData* InAsmData, mm::MemHandle InMemHandle);
	virtual ~AsmControl() override;
	void Update(float InDeltaTime);
	void SetListener(anm::IAsmListener* InListener);
	bool SetVariableFloat(const char* InVariable, float InValue);
	bool SetVariableInt(const char* InVariable, int32 InValue);
	bool GetVariableFloat(const char* InVariable, float& OutValue);
	bool GetVariableInt(const char* InVariable, int32& OutValue);
	const anm::AsmData* GetAsmData() const;
	anm::AsmBlender* GetBlender();
	anm::StateMachine& GetLayer(uint32 InIndex);
	const anm::Transform& GetLocomotionTransform() const;

private:
	static constexpr uint32 LAYER_COUNT = 7;

	const anm::AsmData* AsmData = nullptr;
	anm::AsmBlender Blender;
	mm::Vector<anm::AsmVariable> Variables;
	anm::StateMachine Layers[LAYER_COUNT];
	anm::Transform LocomotionTransform = anm::Transform::Identity;
};

MM_NAMESPACE_END()
