#pragma once

#include "fw.h"

#include "IAnimAfterModifier.h"

#include "mm/Vector.h"

MM_NAMESPACE(fw)

class AnimColiModifier : public fw::IAnimAfterModifier
{
public:
	AnimColiModifier();
	virtual ~AnimColiModifier() override;
	virtual void IAnimAfterModifier_Apply() override;
	void Bind(fw::ModelObj* InModelObj, fw::ColiObj* InColiObj, mm::MemHandle InMemHandle);
	void Unbind();
	bool IsBound() const;

private:
	fw::ModelObj* ModelObj = nullptr;
	fw::ColiObj* ColiObj = nullptr;
	mm::Vector<uint16> NodeIndices;
};

MM_NAMESPACE_END()
