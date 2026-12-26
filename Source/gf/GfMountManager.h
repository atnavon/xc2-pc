#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfObjListener.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"

MM_NAMESPACE(gf)

struct GfMountInfo
{
	GfMountHandle Handle;
	GfGameMount* Mount = nullptr;
};

class GfMountManager : public GfSingleton<GfMountManager>, public IGfObjListener
{
public:
	static void Event_GameObjEnter(GfObjHandle InObjHandle);
	static void Event_GameObjLeave(GfObjHandle InObjHandle);
	static GfMountHandle CreateMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType);
	static GfMountHandle CreateMount(GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType);
	static void AddMountHandle(GfObjHandle InObjHandle, GfMountHandle InMountHandle);
	static void RemoveMountHandle(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static void ExecMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType);
	static void ExecAttachMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static void ExecDetachMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static void ResetMountType(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static void SetMountType(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType);
	static void SetMountAlpha(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, float InAlpha);
	static GfGameMount* GetMount(GfMountHandle InHandle);
	static GfObjHandle GetObjHandle(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType);
	static GfObjHandle GetWeaponObjHandle(GfObjHandle InObjHandle, uint8 InHand);
	static GfAppendHandles* GetAppendHandles(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static GfObjMountType GetMountType(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static void ReceiveMessage(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, fw::MessageObj* InSender, fw::Message& InMessage);

	GfMountManager();
	virtual ~GfMountManager() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;

private:
	mm::InlineList<GfMountInfo, 256> MountInfos;
	mm::FixedCounter<uint64, 1, UINT64_MAX> HandleCounter;
};

MM_NAMESPACE_END()
