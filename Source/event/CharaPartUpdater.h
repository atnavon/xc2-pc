#pragma once

#include "event.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

enum CharaPartRequestType : uint32
{
	CharaPartRequestType_PartAlpha,
	CharaPartRequestType_WeaponPartAlpha,
	CharaPartRequestType_EtcParam,
};

struct CharaPartRequest
{
	const char* Name;
	event::CharaPartRequestType Type;
	float Param;
};

class CharaPartUpdater : public mm::NoCopy
{
public:
	CharaPartUpdater();
	~CharaPartUpdater();
	void Update();
	void Setup(GfObjHandle InGameObjHandle, GfEventModel* InGameModel);
	void Cleanup();
	void SetDispPart(const char* InName, bool bInEnable);
	void SetDispWeaponPart(const char* InName, bool bInEnable);
	void SetEtcParam(const char* InName, float InParam);
	void EraseRequest(event::CharaPartRequestType InType, const char* InName);

private:
	GfObjHandle GameObjHandle;
	GfEventModel* GameModel = nullptr;
	mm::InlineVector<event::CharaPartRequest, 8> Requests;
};

MM_NAMESPACE_END()
