#pragma once

#include "idcoli.h"

MM_NAMESPACE(idcoli)

class InputUtil : public mm::NoInstance
{
public:
	static idcoli::Input MakeLine(const mm::Vec3& InStart, const mm::Vec3& InEnd);
	static idcoli::Input MakeLine(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData);
	static idcoli::Input MakeSphere(const mm::Vec3& InCenter, float InRadius);
	static idcoli::Input MakeSphere(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData);
	static idcoli::Input MakeCapsule(const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius);
	static idcoli::Input MakeCapsule(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData);
	static idcoli::Input MakeBox(const idcoli::PrimitiveBox& InBox);
};

MM_NAMESPACE_END()
