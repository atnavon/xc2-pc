#pragma once

#include "ssd.h"

MM_NAMESPACE(ssd)

enum ObjectType : uint32
{
	ObjectType_None,
	ObjectType_Source,
	ObjectType_Entry,
	ObjectType_Bank,
	ObjectType_Group,
	ObjectType_Listener,
	ObjectType_Sound,
	ObjectType_Actor,
	ObjectType_Actor3D,
	ObjectType_Voice,
	ObjectType_IOStream,
};

class Object : public mm::NoCopy
{
public:
	explicit Object(ssd::ObjectType InType);
	virtual ~Object();
	ssd::ObjectType GetType() const;

private:
	ssd::ObjectType Type = ssd::ObjectType_None;
};

MM_NAMESPACE_END()
