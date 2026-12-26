#include "Plane.h"

const mm::Plane mm::Plane::Zero = DirectX::XMVectorZero();
const mm::Plane mm::Plane::UnitX = DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
const mm::Plane mm::Plane::UnitY = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
const mm::Plane mm::Plane::UnitZ = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
