#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

class ColiCharacterProxy : public mm::NoCopy
{
public:
	explicit ColiCharacterProxy(fw::ColiObj* InColiObj);
	~ColiCharacterProxy();
	void SetFloor(float InFloor);
	bool Integrate(const mm::Vec3& InMoveVector, const mm::Vec3& InGravity, mm::Vec3& OutMoveVector);

private:
	fw::ColiObj* ColiObj = nullptr;
	float Floor = 0.4f;
};

MM_NAMESPACE_END()
