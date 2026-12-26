#include "Object.h"

ssd::Object::Object(ssd::ObjectType InType)
	: Type(InType)
{
}

ssd::Object::~Object()
{
}

ssd::ObjectType ssd::Object::GetType() const
{
	return Type;
}
