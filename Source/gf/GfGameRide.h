#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"

#include "fw/MessageObj.h"

MM_NAMESPACE(gf)

enum GfGameRideEventType : uint32
{
	GfGameRideEventType_RideOn,
	GfGameRideEventType_Battle,
	GfGameRideEventType_GetDown,
};

class GfGameRide : public GfSingleton<GfGameRide>, public IGfEvent, public fw::MessageObj
{
public:
	static void SetRideOn(bool bInEnable);
	static bool TestRideOn();
	static bool IsRideOnPair();
	static bool IsVehicle(GfObjHandle InObjHandle);
	static bool IsRider(GfObjHandle InObjHandle);
	static GfObjHandle GetVehicle();
	static GfObjHandle GetRider();

	GfGameRide();
	virtual ~GfGameRide() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void IGfEvent_PartyReturnFieldState(uint32 InPartyIndex) override;
	void RideOn();
	void GetDown(GfObjHandle InPartyLeaderObjHandle);
	void ProcMsgGameRideEvent(fw::MessageObj* InSender, GfMsgGameRideEvent& InMsg);

private:
	GfObjHandle VehicleObjHandle;
	GfObjHandle RiderObjHandle;
};

MM_NAMESPACE_END()
