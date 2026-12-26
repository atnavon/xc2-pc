#pragma once

#include "event.h"

#include "IManager.h"
#include "PosAxis.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum SeamlessManagerFlag : uint8
{
	SeamlessManagerFlag_First,
	SeamlessManagerFlag_Frame,
	SeamlessManagerFlag_Reading,
	SeamlessManagerFlag_COUNT,
};

MM_ENUM_BITMAP(SeamlessManagerFlag, SeamlessManagerFlags);

struct SeamlessFirstPoint
{
	mm::Str16 SceneName;
	event::PosAxis PosAxis;
	mm::Vec3 Pos;
};

struct SeamlessFramePoint
{
	float Frame;
	mm::Vec3 Pos;
};

class SeamlessManager : public event::IManager, public mm::Singleton<event::SeamlessManager>
{
public:
	SeamlessManager();
	virtual ~SeamlessManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void AddFirstPoint(const char* InSceneName, const event::PosAxis& InPosAxis);
	void AddFramePoint(float InFrame, const event::PosAxis& InPosAxis);
	void ReadFirstPoint(const char* InSceneName);
	void ReadNextPoint(const char* InSceneName);
	void SetReadEnable(bool bInEnable, const mm::Vec3& InReadPos);
	bool IsFramePointActive() const;

private:
	event::SeamlessManagerFlags Flags;
	mm::InlineVector<event::SeamlessFirstPoint, 16> FirstPoints;
	mm::InlineVector<event::SeamlessFramePoint, 256> FramePoints;
	mm::Vec3 FirstReadPos = mm::Vec3::Zero;
	mm::Vec3 FrameReadPos = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
