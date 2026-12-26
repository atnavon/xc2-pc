#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

enum ContactListenerFlag : uint8
{
	ContactListenerFlag_Enter,
	ContactListenerFlag_Contact,
	ContactListenerFlag_Leave,
	ContactListenerFlag_COUNT,
};

MM_ENUM_BITMAP(ContactListenerFlag, ContactListenerFlags);

struct ContactEnterInfo
{
	fw::ColiObj* ColiObj;
	fw::ColiObj* ContactColiObj;
	mm::Vec3 Position;
	mm::Vec3 Normal;
};

struct ContactLeaveInfo
{
	fw::ColiObj* ColiObj;
	fw::ColiObj* ContactColiObj;
};

class IColiContactListener
{
public:
	virtual ~IColiContactListener() = default;

	virtual void IColiContactListener_Contact(const fw::ContactEnterInfo& InContactInfo)
	{
	}

	virtual void IColiContactListener_Enter(const fw::ContactEnterInfo& InEnterInfo)
	{
	}

	virtual void IColiContactListener_Leave(const fw::ContactLeaveInfo& InLeaveInfo)
	{
	}
};

MM_NAMESPACE_END()
