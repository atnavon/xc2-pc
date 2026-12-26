#pragma once

#include "ml.h"

#include "Input.h"
#include "IWorkCpuCallback.h"
#include "WorkObj.h"

#include "mm/InlineBitmap.h"
#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

class DeviceKeyboard : public ml::WorkObj, public mm::PtrSingleton<ml::DeviceKeyboard>
{
public:
	static bool IsInitialized();
	static bool IsButtonDown(ml::KeyboardButton InButton);
	static bool IsButtonUp(ml::KeyboardButton InButton);
	static bool IsButtonHold(ml::KeyboardButton InButton);
	static uint32 GetCharDownCount();
	static char GetCharDown(uint32 InIndex);

	explicit DeviceKeyboard(const char* InName, ml::WorkObj* InParent);
	virtual ~DeviceKeyboard() override;
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	void Begin();
	void Deactivate();
	void AddCharDown(char InChar);
	void SetButtonDown(ml::KeyboardButton InButton);
	void SetButtonUp(ml::KeyboardButton InButton);
	void SetEnable(bool bInEnable);
	bool IsEnable() const;

private:
	ml::KeyboardButtonBitmap ButtonDown;
	ml::KeyboardButtonBitmap ButtonUp;
	ml::KeyboardButtonBitmap ButtonHold;
	mm::InlineVector<char, 32> CharDown;
	uint32 MessageHandlerId = 0;
	bool bEnable = true;
};

MM_NAMESPACE_END()
