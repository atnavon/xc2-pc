#pragma once

#include "ssd.h"

#include "Actor.h"

MM_NAMESPACE(ssd)

class Actor3D : public ssd::Actor
{
public:
	Actor3D();
	virtual ~Actor3D() override;
	virtual bool Initialize() override;
	virtual void UpdateGameFrame(float InDeltaTime) override;
	void SetListener(ssd::Listener* InListener);
	void SetVolume(float InVolume);
	void SetPosition(const mm::Vec3& InPosition);
	void SetVelocity(const mm::Vec3& InVelocity);
	ssd::Listener* GetListener() const;
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetVelocity() const;

private:
	ssd::Listener* Listener = nullptr;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 PendingPosition = mm::Vec3::Zero;
	bool bPositionChange = false;
	bool bVelocityChange = false;
};

MM_NAMESPACE_END()
