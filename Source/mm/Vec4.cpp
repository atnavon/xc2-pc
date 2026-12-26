#include "Vec4.h"

static_assert(sizeof(mm::Vec4) == 16);

const mm::Vec4 mm::Vec4::Zero = DirectX::XMVectorZero();
const mm::Vec4 mm::Vec4::One = DirectX::XMVectorSplatOne();
const mm::Vec4 mm::Vec4::Unit = DirectX::XMVector4Normalize(DirectX::XMVectorSplatOne());
const mm::Vec4 mm::Vec4::UnitX = DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
const mm::Vec4 mm::Vec4::UnitY = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
const mm::Vec4 mm::Vec4::UnitZ = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
const mm::Vec4 mm::Vec4::UnitW = DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
