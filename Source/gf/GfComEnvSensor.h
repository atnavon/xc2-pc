#pragma once

#include "gf.h"

#include "GfComponent.h"
#include "GfEnvSensor.h"

#include "fw/SensorUpdater.h"

#include "mm/UniquePtr.h"

MM_NAMESPACE(gf)

enum GfComEnvSensorFootType : uint32
{
	GfComEnvSensorFootType_None,
	GfComEnvSensorFootType_Fake,
	GfComEnvSensorFootType_Human,
};

struct GfComEnvSensorParams
{
	GfEnvSensorFlags Flags;
	GfComEnvSensorFootType FootType = GfComEnvSensorFootType_None;
	bool bPc = false;
	bool bDamage = false;
	bool bEnemySensor = false;
};

class GfComEnvSensor : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComEnvSensor, GfComponent);

	GfComEnvSensor();
	virtual ~GfComEnvSensor() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual void Cleanup() override;
	void Setup(const GfComEnvSensorParams& InParams);
	void SetEnableSensor(bool bInEnable);
	void ResolveTransform();
	void UpdateRoot();
	void UpdateRootAfterMovement();
	void UpdateFeet();
	void UpdateFakeFeet();
	void UpdateEnv(const fw::Transform& InTransform);
	bool UpdateEnvGroundSingle(GfEnvProperty* InEnvProperty, const mm::Vec3& InPosition, float InUp, float InDown, uint32 InGroundIndex);
	GfEnvSensor& GetSensor();
	const GfEnvSensor& GetSensor() const;
	const GfEnvSensorParams* GetParams() const;
	bool IsPlayerSightBlock() const;

private:
	GfEnvSensor Sensor;
	mm::Ref<const fw::ParamList> ParamList;
	const GfEnvSensorParams* Params = nullptr;
	const GfEnvFootParams* FootParams = nullptr;
	fw::SensorUpdater Updater;
	fw::SensorUpdater FootUpdater;
	uint16 FootBoneIndices[GF_ENV_FOOT_MAX] = {};
	uint16 RootAfterMovementBoneIndex = NO_INDEX;
	bool bEnemySensor = false;
	bool bPlayerSightBlock = false;
};

MM_NAMESPACE_END()
