#pragma once

#include "ml.h"

#include "Input.h"
#include "WorkObj.h"

#include "mm/InlineBitmap.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

class DeviceMouse : public ml::WorkObj, public mm::PtrSingleton<ml::DeviceMouse>
{
public:
	static bool IsInitialized();
	static bool IsButtonDown(ml::MouseButton InButton);
	static bool IsButtonUp(ml::MouseButton InButton);
	static bool IsButtonHold(ml::MouseButton InButton);
	static void SetLock(bool bInEnable);
	static void SetDisp(bool bInEnable);

	explicit DeviceMouse(const char* InName, ml::WorkObj* InParent);
	virtual ~DeviceMouse() override;
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	void Begin();
	void End();
	void Deactivate();
	void SetPosition(int32 InX, int32 InY);
	void SetButtonDown(ml::MouseButton InButton);
	void SetButtonUp(ml::MouseButton InButton);
	void SetEnable(bool bInEnable);
	const mm::Vec2i32& GetPosition() const;
	const mm::Vec2i32& GetMove() const;
	mm::Vec2 GetMoveNDC() const;
	bool IsEnable() const;

private:
	mm::Vec2i32 Position = mm::Vec2i32::Zero;
	mm::Vec2i32 LockPosition = mm::Vec2i32::Zero;
	mm::Vec2i32 Move = mm::Vec2i32::Zero;
	ml::MouseButtonBitmap ButtonDown;
	ml::MouseButtonBitmap ButtonUp;
	ml::MouseButtonBitmap ButtonHold;
	uint32 MessageHandlerId = 0;
	bool bLock = false;
	bool bDisp = true;
	bool bEnable = true;
};

MM_NAMESPACE_END()
