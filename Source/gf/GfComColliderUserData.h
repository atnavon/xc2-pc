#pragma once

#include "gf.h"

#include "fw/ColiUserData.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

class GfComColliderUserData : public fw::ColiUserData
{
public:
	MM_RTTI_CHILD(GfComColliderUserData, fw::ColiUserData);

	explicit GfComColliderUserData(GfComCollider* InColliderComponent);
	GfComCollider* GetCollider() const;

private:
	GfComCollider* ColliderComponent = nullptr;
};

MM_NAMESPACE_END()
