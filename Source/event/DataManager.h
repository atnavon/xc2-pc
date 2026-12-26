#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

struct DataSceneInfo
{
	mm::Mat44 PosMatrix = mm::Mat44::Identity;
	mm::Mat44 PosMatrixG = mm::Mat44::Identity;
	mm::Vec3 Angle = mm::Vec3::Zero;
	mm::Vec3 AngleG = mm::Vec3::Zero;
	mm::Mat44 SrcMatrix = mm::Mat44::Identity;
	mm::Mat44 DstMatrix = mm::Mat44::Identity;
	mm::Str64 SceneName;
};

class DataManager : public event::IManager, public mm::Singleton<event::DataManager>
{
public:
	DataManager();
	virtual ~DataManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void SetupScene();
	void UpdateActiveScene();
	event::DataSceneInfo* CreateSceneInfo(const char* InName);
	event::DataSceneInfo* GetActiveSceneInfo();
	void SetSrcOffset(const mm::Vec3& InPosition, float InRotation, bool bInGlobal);
	void SetDstOffset(const mm::Vec3& InPosition, float InRotation, bool bInGlobal);
	mm::Vec3 AxisToPosition(event::PosAxisType InType, const mm::Vec3& InPosition) const;
	mm::Vec3 AxisToTarget(event::TarAxisType InType, const mm::Vec3& InTarget, const mm::Vec3& InPosition) const;
	mm::Vec3 AxisToRotation(event::RotAxisType InType, const mm::Vec3& InRotation, const mm::Vec3& InPosition) const;
	mm::Mat44 GetPositionMatrix(event::PosAxisType InType) const;
	mm::Mat44 GetTargetMatrix(event::TarAxisType InType) const;
	float GetYawOffset(event::RotAxisType InType, const mm::Vec3& InPosition) const;

private:
	mm::Str64 PendingSceneName = "default";
	mm::Str64 ActiveSceneName;
	event::DataSceneInfo* ActiveSceneInfo = nullptr;
	mm::InlineVector<event::DataSceneInfo*, 16> SceneInfos;
};

MM_NAMESPACE_END()
