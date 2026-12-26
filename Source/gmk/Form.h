#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)

struct FormParams
{
	gmk::Set* Set = nullptr;
	uint32 FormPcIndex = 0;
	bool bEvent = false;
};

class Form : public mm::NoCopy
{
public:
	Form();
	~Form();
	bool Create(const gmk::FormParams& InParams);
	bool Create(const mm::Vec3& InPosition, float InRotation);
	bool Create(gmk::Obj* InFormPcObj, gmk::Type InNpcListType);
	void Dispose();
	void Fill();
	void Apply(float InSnapRange = 4.0f);
	mm::Vec3 GetPosition(uint32 InIndex) const;
	float GetRotation(uint32 InIndex) const;
	uint32 GetSize() const;

private:
	static constexpr uint32 FORM_MAX = 6;

	uint32 Size = 0;
	mm::Vec3 Positions[FORM_MAX] = {};
	float Rotations[FORM_MAX] = {};
};

MM_NAMESPACE_END()
