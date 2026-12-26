#pragma once

#include "event.h"

#include "Object.h"

MM_NAMESPACE(event)

class ObjectTree : public event::Object
{
public:
	explicit ObjectTree(const char* InName);
	virtual ~ObjectTree() override;

private:
};

MM_NAMESPACE_END()
