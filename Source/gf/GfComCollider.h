#pragma once

#include "gf.h"

#include "GfComColliderUserData.h"
#include "GfComponent.h"

#include "fw/AnimColiModifier.h"
#include "fw/IColiContactListener.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

class GfComCollider : public GfComponent, public fw::IColiContactListener
{
public:
	MM_RTTI_CHILD(GfComCollider, GfComponent);

	GfComCollider();
	virtual ~GfComCollider() override;
	virtual void IColiContactListener_Contact(const fw::ContactEnterInfo& InContactInfo) override;
	virtual void IColiContactListener_Enter(const fw::ContactEnterInfo& InEnterInfo) override;
	virtual void IColiContactListener_Leave(const fw::ContactLeaveInfo& InLeaveInfo) override;
	virtual void Cleanup() override;
	void Setup();
	void CreateCharacterCollider(uint32 InIndex, const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame, bool bInMove);
	void SetColliderScale(uint32 InIndex, float InScale);
	fw::ColiObj* GetColiObj(uint32 InIndex) const;
	uint32 GetColiCount() const;

private:
	mm::Vector<mm::Ref<fw::ColiObj>> ColiObjs;
	GfComColliderUserData ColliderUserData;
	fw::AnimColiModifier AnimModifier;
};

MM_NAMESPACE_END()
