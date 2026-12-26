#include "Vec3.h"

static_assert(sizeof(mm::Vec3) == 16);

const mm::Vec3 mm::Vec3::Zero = DirectX::XMVectorZero();
const mm::Vec3 mm::Vec3::One = DirectX::XMVectorSplatOne();
const mm::Vec3 mm::Vec3::Unit = DirectX::XMVector3Normalize(DirectX::XMVectorSplatOne());
const mm::Vec3 mm::Vec3::UnitX = DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
const mm::Vec3 mm::Vec3::UnitY = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
const mm::Vec3 mm::Vec3::UnitZ = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);

mm::Vec3::Vec3(const mm::Vec4& InVec)
	: XV(InVec.XV)
{
}
