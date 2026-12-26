#include "DrEnvLightPack.h"

#include "DrCalcClipList.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrEnvLightPackBinary.h"
#include "DrFogManager.h"
#include "DrFogObj.h"
#include "DrLightManager.h"
#include "DrLightObjAmbient.h"
#include "DrLightObjDirectional.h"
#include "DrLightObjPoint.h"
#include "DrLightObjSpot.h"
#include "DrManager.h"
#include "DrPostParams.h"

#include "mm/PackedBufferBuilder.h"

ml::DrEnvLightPack::DrEnvLightPack(const void* InBinData, ml::DrManager* InDrawManager, ml::DrLightManager* InLightManager, ml::DrFogManager* InFogManager, uint8 InViewIndex)
{
	DrawManager = InDrawManager;
	LightManager = InLightManager;
	FogManager = InFogManager;
	ViewIndex = InViewIndex;
	BinData = mm::Cast<ml::bin::DrEnvLightPackData>(InBinData);

	MM_ASSERT(BinData->Magic == ml::bin::DLGT_MAGIC);
	MM_ASSERT(BinData->Version == ml::bin::DLGT_VERSION);
}

ml::DrEnvLightPack::~DrEnvLightPack()
{
	Finalize();
}

void ml::DrEnvLightPack::Initialize()
{
	const ml::bin::DrEnvLightData* BinLightData = mm::Mem::Offset<ml::bin::DrEnvLightData>(BinData, BinData->LightDataOffset);
	const ml::bin::DrEnvLightInstanceData* BinLightInstanceData = mm::Mem::Offset<ml::bin::DrEnvLightInstanceData>(BinData, BinData->LightInstanceDataOffset);
	const ml::bin::DrEnvFogData* BinFogData = mm::Mem::Offset<ml::bin::DrEnvFogData>(BinData, BinData->FogDataOffset);

	mm::PackedBufferBuilder Builder;

	if (BinData->LightDataOffset)
	{
		Builder.Reserve<ml::DrLightObjAmbient>(BinLightData->AmbientLightCount);
		Builder.Reserve<ml::DrLightObjDirectional>(BinLightData->DirectionalLightCount);
		Builder.Reserve<ml::DrLightObjPoint>(BinLightData->PointLightCount);
		Builder.Reserve<ml::DrLightObjSpot>(BinLightData->SpotLightCount);
	}

	if (BinData->FogDataOffset)
	{
		Builder.Reserve<ml::DrFogObj>(BinFogData->FogCount);
	}

	if (BinData->LightDataOffset)
	{
		uint32 AnimDataOffset = BinData->AnimDataOffset;

		if (not AnimDataOffset)
		{
			AnimDataOffset = BinLightData->AnimDataOffset;
		}

		if (AnimDataOffset)
		{
			const ml::bin::DrEnvAnimData* BinAnimData = mm::Mem::Offset<ml::bin::DrEnvAnimData>(BinData, AnimDataOffset);

			Builder.Reserve<float>(BinAnimData->AnimationCount);
		}

		Builder.Reserve<ml::DrEnvLight>(BinLightData->LightCount);
	}

	if (BinData->Flags & ml::bin::DrEnvLightPackFlag_ClipList)
	{
		ml::DrCalcClipList::Reserve(Builder, BinData, BinData->ClipListOffset);
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	if (BinData->LightDataOffset)
	{
		LightCount = BinLightData->LightCount;

		AmbientLights = Builder.AddMany<ml::DrLightObjAmbient>(BinLightData->AmbientLightCount, &DrawManager->GetPixelManager());
		AmbientLightCount = BinLightData->AmbientLightCount;

		DirectionalLights = Builder.AddMany<ml::DrLightObjDirectional>(BinLightData->DirectionalLightCount, &DrawManager->GetPixelManager());
		DirectionalLightCount = BinLightData->DirectionalLightCount;

		PointLights = Builder.AddMany<ml::DrLightObjPoint>(BinLightData->PointLightCount, &DrawManager->GetPixelManager());
		PointLightCount = BinLightData->PointLightCount;

		SpotLights = Builder.AddMany<ml::DrLightObjSpot>(BinLightData->SpotLightCount, &DrawManager->GetPixelManager());
		SpotLightCount = BinLightData->SpotLightCount;
	}

	if (BinData->FogDataOffset)
	{
		Fogs = Builder.AddMany<ml::DrFogObj>(BinFogData->FogCount);
		FogCount = BinFogData->FogCount;

		BinFogs = mm::Mem::Offset<ml::bin::DrEnvFog>(BinData, BinFogData->FogsOffset);

		for (uint32 i = 0; i < FogCount; ++i)
		{
			InitializeFog(&Fogs[i], &BinFogs[i]);
		}
	}

	if (BinData->LightDataOffset)
	{
		uint32 AnimDataOffset = BinData->AnimDataOffset;

		if (not AnimDataOffset)
		{
			AnimDataOffset = BinLightData->AnimDataOffset;
		}

		if (AnimDataOffset)
		{
			const ml::bin::DrEnvAnimData* BinAnimData = mm::Mem::Offset<ml::bin::DrEnvAnimData>(BinData, AnimDataOffset);

			float* AnimationTimes = Builder.AddMany<float>(BinAnimData->AnimationCount);

			Anim.Initialize(BinData, BinAnimData, AnimationTimes);

			AnimationTimeMax = Anim.GetAnimationTimeMax();
		}

		BinLights = mm::Mem::Offset<ml::bin::DrEnvLight>(BinData, BinLightData->LightsOffset);
		BinTreeNodes = mm::Mem::Offset<ml::bin::DrEnvLightTreeNode>(BinData, BinLightInstanceData->TreeNodesOffset);

		Lights = Builder.AddMany<ml::DrEnvLight>(BinLightData->LightCount);

		MM_ASSERT(BinLightInstanceData->InstanceCount == BinLightData->LightCount);

		uint32 AmbientLightIndex = 0;
		uint32 DirectionalLightIndex = 0;
		uint32 PointLightIndex = 0;
		uint32 SpotLightIndex = 0;

		for (uint32 i = 0; i < BinLightInstanceData->InstanceCount; ++i)
		{
			ml::DrEnvLight& Light = Lights[i];

			Light.Index = i;
			Light.BinLight = mm::Mem::Offset<ml::bin::DrEnvLight>(BinData, BinLightData->LightsOffset, i);
			Light.BinLightInstance = mm::Mem::Offset<ml::bin::DrEnvLightInstance>(BinData, BinLightInstanceData->InstancesOffset, i);

			switch (Light.BinLight->Type)
			{
				case ml::bin::DrEnvLightType_Ambient:
					InitializeAmbientLight(Light, &AmbientLights[AmbientLightIndex++]);
					break;
				case ml::bin::DrEnvLightType_Directional:
					InitializeDirectionalLight(Light, &DirectionalLights[DirectionalLightIndex++]);
					break;
				case ml::bin::DrEnvLightType_Point:
					InitializePointLight(Light, &PointLights[PointLightIndex++]);
					break;
				case ml::bin::DrEnvLightType_Spot:
					InitializeSpotLight(Light, &SpotLights[SpotLightIndex++]);
					break;
			}
		}
	}

	if (BinData->Flags & ml::bin::DrEnvLightPackFlag_ClipList)
	{
		ClipList = ml::DrCalcClipList::Create(Builder, BinData, BinData->ClipListOffset);
	}

	if (BinData->TimeDataOffset)
	{
		const ml::bin::DrEnvTimeData* BinTimeData = mm::Mem::Offset<ml::bin::DrEnvTimeData>(BinData, BinData->TimeDataOffset);

		Time.Initialize(BinTimeData);
	}

	if (BinData->ZoneDataOffset)
	{
		const ml::bin::DrEnvZoneData* BinZoneLightData = mm::Mem::Offset<ml::bin::DrEnvZoneData>(BinData, BinData->ZoneDataOffset);

		BinZoneGroups = mm::Mem::Offset<ml::bin::DrEnvZoneGroup>(BinData, BinZoneLightData->GroupsOffset);
		Flags.Set(ml::DrEnvLightPackFlag_Zone);
	}
}

void ml::DrEnvLightPack::Finalize()
{
	mm::SafeDestructN(AmbientLights, AmbientLightCount);
	mm::SafeDestructN(DirectionalLights, DirectionalLightCount);
	mm::SafeDestructN(PointLights, PointLightCount);
	mm::SafeDestructN(SpotLights, SpotLightCount);
	mm::SafeDestructN(Fogs, FogCount);
	mm::SafeFree(DrawManager->GetWorkMem(), WorkBuffer);
}

void ml::DrEnvLightPack::Update()
{
	if (not Flags.Test(ml::DrEnvLightPackFlag_Disabled))
	{
		uint32 PrevZoneId = ZoneId;

		ZoneId = DrawManager->GetPostParams().LightZoneId;
		Time.Update(DrawManager, ViewIndex, ZoneId != PrevZoneId);

		bAmbientColorSet = false;

		UpdateLights();
		UpdateFogs();
	}
}

void ml::DrEnvLightPack::Release()
{
	Flags.Set(ml::DrEnvLightPackFlag_PendingReleaseEven + ml::DrDblNext);
}

void ml::DrEnvLightPack::SetGroup(uint32 InGroup)
{
	Group = InGroup;
}

void ml::DrEnvLightPack::SetGroupEnable(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrEnvLightPackFlag_GroupEnable);
	}
	else
	{
		Flags.Clear(ml::DrEnvLightPackFlag_GroupEnable);
	}
}

void ml::DrEnvLightPack::SetEnabled(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Clear(ml::DrEnvLightPackFlag_Disabled);
	}
	else
	{
		Flags.Set(ml::DrEnvLightPackFlag_Disabled);
	}
}

void ml::DrEnvLightPack::SetOffsetPos(const mm::Vec3& InPos)
{
	OffsetPos = InPos;
}

void ml::DrEnvLightPack::SetOffsetMatrix(bool bInEnable, const mm::Mat44& InMatrix)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrEnvLightPackFlag_OffsetMatrix);
		OffsetMatrix = InMatrix;
	}
	else
	{
		Flags.Clear(ml::DrEnvLightPackFlag_OffsetMatrix);
	}
}

bool ml::DrEnvLightPack::IsZone() const
{
	return Flags.Test(ml::DrEnvLightPackFlag_Zone);
}

bool ml::DrEnvLightPack::IsPendingRelease() const
{
	return Flags.Test(ml::DrEnvLightPackFlag_PendingReleaseEven + ml::DrDblNow);
}

void ml::DrEnvLightPack::InitializeAmbientLight(ml::DrEnvLight& InLight, ml::DrLightObjAmbient* InLightObj)
{
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;

	InLightObj->SetColor(mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity));

	if (InLight.BinLight->ParamsOffset)
	{
		const ml::bin::DrEnvLightParamsAmbient* BinParams = mm::Mem::Offset<ml::bin::DrEnvLightParamsAmbient>(BinData, BinLight->ParamsOffset);

		DrawManager->GetPostParams().ToonAmbientShadowStrength = BinParams->ShadowStrength;
	}

	InLight.LightObj = InLightObj;
}

void ml::DrEnvLightPack::InitializeDirectionalLight(ml::DrEnvLight& InLight, ml::DrLightObjDirectional* InLightObj)
{
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;
	const ml::bin::DrEnvLightParamsDirectional* BinParams = mm::Mem::Offset<ml::bin::DrEnvLightParamsDirectional>(BinData, BinLight->ParamsOffset);

	if (BinParams->ShadowType == 1)
	{
		InLightObj->SetSoftShadow(true);
	}

	InLightObj->SetColor(mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity));
	InLightObj->SetMatrix(BinLightInstance->Matrix);
	InLightObj->SetShadowStrength(BinParams->ShadowStrength);

	InLight.LightObj = InLightObj;
}

void ml::DrEnvLightPack::InitializePointLight(ml::DrEnvLight& InLight, ml::DrLightObjPoint* InLightObj)
{
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;
	const ml::bin::DrEnvLightParamsPoint* BinParams = mm::Mem::Offset<ml::bin::DrEnvLightParamsPoint>(BinData, BinLight->ParamsOffset);

	InLightObj->SetColor(mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity));
	InLightObj->SetMatrix(BinLightInstance->Matrix);
	InLightObj->SetSize(BinLightInstance->Size);
	InLightObj->SetFalloff(BinLight->Falloff);
	InLightObj->SetFalloffStart(BinParams->FalloffStart);
	InLightObj->SetSpecular(BinParams->Specular);

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_Subtract)
	{
		InLightObj->SetSubtract(true);
	}

	InLight.LightObj = InLightObj;
}

void ml::DrEnvLightPack::InitializeSpotLight(ml::DrEnvLight& InLight, ml::DrLightObjSpot* InLightObj)
{
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;
	const ml::bin::DrEnvLightParamsSpot* BinParams = mm::Mem::Offset<ml::bin::DrEnvLightParamsSpot>(BinData, BinLight->ParamsOffset);

	InLightObj->SetColor(mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity));
	InLightObj->SetMatrix(BinLightInstance->Matrix);
	InLightObj->SetSize(BinLightInstance->Size);
	InLightObj->SetAngle(BinParams->Angle);
	InLightObj->SetFalloff(BinLight->Falloff);
	InLightObj->SetFalloffStart(BinParams->FalloffStart);
	InLightObj->SetInnerAngleRatio(BinParams->InnerAngleRatio);
	InLightObj->SetSpecular(BinParams->Specular);

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_Subtract)
	{
		InLightObj->SetSubtract(true);
	}

	InLight.LightObj = InLightObj;
}

void ml::DrEnvLightPack::InitializeFog(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog)
{
	InFogObj->SetColor(InBinFog->Color);
	InFogObj->SetHorizonColor(InBinFog->HorizonColor);
	InFogObj->SetSunColor(InBinFog->SunColor);
	InFogObj->SetSkyIntensity(InBinFog->SkyIntensity);
	InFogObj->SetHorizonFalloff(InBinFog->HorizonFalloff);
	InFogObj->SetSunFalloff(InBinFog->SunFalloff);
	InFogObj->SetNear(InBinFog->Near);
	InFogObj->SetFar(InBinFog->Far);
	InFogObj->SetFalloff(InBinFog->Falloff);
	InFogObj->SetDensity(InBinFog->Density);
	InFogObj->SetGodRayFalloff(InBinFog->GodRayFalloff);
	InFogObj->SetGodRayStrength(InBinFog->GodRayStrength);
}

void ml::DrEnvLightPack::UpdateLights()
{
	if (not LightCount)
	{
		return;
	}

	if (ClipList)
	{
		ClipList->Update(DrawManager->GetCalcManager().GetClipManager());
	}

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	LocalCameraPos = ViewManager.GetCameraPos() - OffsetPos;

	if (Flags.Test(ml::DrEnvLightPackFlag_OffsetMatrix))
	{
		UpdateLightOffsetMatrix();

		for (uint32 i = 0; i < LightCount; ++i)
		{
			UpdateLight(i, ViewManager);
		}
	}
	else
	{
		if (ActiveOffsetPos != OffsetPos)
		{
			ActiveOffsetPos = OffsetPos;

			UpdateLightOffsetPos();
		}

		UpdateLightTreeNode(BinTreeNodes, ViewManager);
	}

	if (bAmbientColorSet)
	{
		LightManager->SetAmbientColor(AmbientColor);
	}
}

void ml::DrEnvLightPack::UpdateFogs()
{
	if (not FogCount)
	{
		return;
	}

	for (uint32 i = 0; i < FogCount; ++i)
	{
		UpdateFog(i);
	}
}

void ml::DrEnvLightPack::UpdateLightOffsetMatrix()
{
	for (uint32 i = 0; i < LightCount; ++i)
	{
		ml::DrEnvLight& Light = Lights[i];

		switch (Light.BinLight->Type)
		{
			case ml::bin::DrEnvLightType_Directional:
				mm::BaseCast<ml::DrLightObjDirectional>(Light.LightObj)->SetMatrix(mm::Mat44::Mul(Light.BinLightInstance->Matrix, OffsetMatrix));
				break;
			case ml::bin::DrEnvLightType_Point:
				mm::BaseCast<ml::DrLightObjPoint>(Light.LightObj)->SetMatrix(mm::Mat44::Mul(Light.BinLightInstance->Matrix, OffsetMatrix));
				break;
			case ml::bin::DrEnvLightType_Spot:
				mm::BaseCast<ml::DrLightObjSpot>(Light.LightObj)->SetMatrix(mm::Mat44::Mul(Light.BinLightInstance->Matrix, OffsetMatrix));
				break;
		}
	}
}

void ml::DrEnvLightPack::UpdateLightOffsetPos()
{
	for (uint32 i = 0; i < LightCount; ++i)
	{
		ml::DrEnvLight& Light = Lights[i];

		switch (Light.BinLight->Type)
		{
			case ml::bin::DrEnvLightType_Point:
				mm::BaseCast<ml::DrLightObjPoint>(Light.LightObj)->SetMatrix(mm::Mat44::Translate(Light.BinLightInstance->Matrix, OffsetPos));
				break;
			case ml::bin::DrEnvLightType_Spot:
				mm::BaseCast<ml::DrLightObjSpot>(Light.LightObj)->SetMatrix(mm::Mat44::Translate(Light.BinLightInstance->Matrix, OffsetPos));
				break;
		}
	}
}

void ml::DrEnvLightPack::UpdateLightTreeNode(const ml::bin::DrEnvLightTreeNode* InNode, const ml::DrCalcViewManager& InViewManager)
{
	for (uint32 i = 0; i < InNode->LightCount; ++i)
	{
		const uint32* BinLightIndex = mm::Mem::Offset<uint32>(BinData, InNode->LightIndicesOffset, i);

		UpdateLight(*BinLightIndex, InViewManager);
	}

	for (uint32 i = 0; i < InNode->ChildNodeCount; ++i)
	{
		const uint16* BinChildNodeIndex = mm::Mem::Offset<uint16>(BinData, InNode->ChildNodeIndicesOffset, i);
		const ml::bin::DrEnvLightTreeNode* BinChildNode = &BinTreeNodes[*BinChildNodeIndex];

		if (mm::Vec3::IsWithin(LocalCameraPos, BinChildNode->BoundsMin, BinChildNode->BoundsMax))
		{
			UpdateLightTreeNode(BinChildNode, InViewManager);
		}
	}
}

void ml::DrEnvLightPack::UpdateLight(uint32 InIndex, const ml::DrCalcViewManager& InViewManager)
{
	ml::DrEnvLight& Light = Lights[InIndex];
	const ml::bin::DrEnvLight* BinLight = Light.BinLight;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_Anim)
	{
		Anim.UpdateAnimationTime(BinLight->AnimIndex, Speed * DrawManager->GetSpeed());
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_ViewSpace)
	{
		Light.Intensity = 1.0f;
	}
	else
	{
		bool bDisp = false;

		switch (BinLight->Type)
		{
			case ml::bin::DrEnvLightType_Ambient:
				bDisp = CheckAmbientLight(Light, InViewManager);
				break;
			case ml::bin::DrEnvLightType_Directional:
				bDisp = CheckDirectionalLight(Light, InViewManager);
				break;
			case ml::bin::DrEnvLightType_Point:
				bDisp = CheckPointLight(Light, InViewManager);
				break;
			case ml::bin::DrEnvLightType_Spot:
				bDisp = CheckSpotLight(Light, InViewManager);
				break;
		}

		if (not bDisp)
		{
			return;
		}
	}

	bool bActive = false;

	switch (BinLight->Type)
	{
		case ml::bin::DrEnvLightType_Ambient:
			bActive = UpdateAmbientLight(Light, InViewManager);
			break;
		case ml::bin::DrEnvLightType_Directional:
			bActive = UpdateDirectionalLight(Light, InViewManager);
			break;
		case ml::bin::DrEnvLightType_Point:
			bActive = UpdatePointLight(Light, InViewManager);
			break;
		case ml::bin::DrEnvLightType_Spot:
			bActive = UpdateSpotLight(Light, InViewManager);
			break;
	}

	if (bActive)
	{
		Light.LightObj->Update(LightManager);
	}
}

void ml::DrEnvLightPack::UpdateFog(uint32 InIndex)
{
	ml::DrFogObj* FogObj = &Fogs[InIndex];
	const ml::bin::DrEnvFog* BinFog = &BinFogs[InIndex];

	switch (BinFog->Type)
	{
		case ml::bin::DrEnvFogType_Global:
			UpdateFogGlobal(FogObj, BinFog);
			break;
	}
}

bool ml::DrEnvLightPack::CheckAmbientLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_DistanceFade)
	{
		float CameraDistanceSqr = mm::Vec3::DistanceSqr(LocalCameraPos, BinLightInstance->FadePosition);

		if (CameraDistanceSqr > mm::Math::Sqr(BinLightInstance->FadeDistance))
		{
			return false;
		}
	}

	InLight.Intensity = 1.0f;

	if (BinLight->Group and Flags.Test(ml::DrEnvLightPackFlag_GroupEnable) and Group != BinLight->Group)
	{
		return false;
	}

	return true;
}

bool ml::DrEnvLightPack::CheckDirectionalLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_DistanceFade)
	{
		float CameraDistanceSqr = mm::Vec3::DistanceSqr(LocalCameraPos, BinLightInstance->FadePosition);

		if (CameraDistanceSqr > mm::Math::Sqr(BinLightInstance->FadeDistance))
		{
			return false;
		}
	}

	InLight.Intensity = 1.0f;

	if (BinLight->Group and Flags.Test(ml::DrEnvLightPackFlag_GroupEnable) and Group != BinLight->Group)
	{
		return false;
	}

	return true;
}

bool ml::DrEnvLightPack::CheckPointLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	ml::DrLightObjPoint* LightObj = mm::BaseCast<ml::DrLightObjPoint>(InLight.LightObj);
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;

	if (BinLightInstance->ClipListIndex != 0 and ClipList->IsGroupActive(BinLightInstance->ClipListIndex - 1))
	{
		return false;
	}

	if (DrawManager->IsPartIdHide(BinLightInstance->PartId))
	{
		return false;
	}

	InLight.Intensity = 1.0f;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_DistanceFade)
	{
		float CameraDistanceSqr = mm::Vec3::DistanceSqr(LocalCameraPos, BinLightInstance->FadePosition);
		float FadeEndDistance = BinLightInstance->Size + BinLightInstance->FadeDistance;

		if (CameraDistanceSqr > mm::Math::Sqr(FadeEndDistance))
		{
			return false;
		}

		float FadeStartDistance = FadeEndDistance * 0.75f;

		if (CameraDistanceSqr > mm::Math::Sqr(FadeStartDistance))
		{
			InLight.Intensity -= ((mm::Math::Sqrt(CameraDistanceSqr) - FadeStartDistance) / (FadeEndDistance - FadeStartDistance));
		}
	}

	if (BinLight->Group and Flags.Test(ml::DrEnvLightPackFlag_GroupEnable) and Group != BinLight->Group)
	{
		return false;
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_AnimPosition)
	{
		Anim.UpdatePositionPointLight(LightObj, BinLight, OffsetPos);
	}

	if (not InViewManager.GetFrustumClipper().ClipTestSphere(LightObj->GetPosition(), BinLightInstance->Size))
	{
		return false;
	}

	return true;
}

bool ml::DrEnvLightPack::CheckSpotLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	ml::DrLightObjSpot* LightObj = mm::BaseCast<ml::DrLightObjSpot>(InLight.LightObj);
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;

	if (BinLightInstance->ClipListIndex != 0 and ClipList->IsGroupActive(BinLightInstance->ClipListIndex - 1))
	{
		return false;
	}

	if (DrawManager->IsPartIdHide(BinLightInstance->PartId))
	{
		return false;
	}

	InLight.Intensity = 1.0f;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_DistanceFade)
	{
		float CameraDistanceSqr = mm::Vec3::DistanceSqr(LocalCameraPos, BinLightInstance->FadePosition);
		float FadeEndDistance = BinLightInstance->Size + BinLightInstance->FadeDistance;

		if (CameraDistanceSqr > mm::Math::Sqr(FadeEndDistance))
		{
			return false;
		}

		float FadeStartDistance = FadeEndDistance * 0.75f;

		if (CameraDistanceSqr > mm::Math::Sqr(FadeStartDistance))
		{
			InLight.Intensity -= ((mm::Math::Sqrt(CameraDistanceSqr) - FadeStartDistance) / (FadeEndDistance - FadeStartDistance));
		}
	}

	if (BinLight->Group and Flags.Test(ml::DrEnvLightPackFlag_GroupEnable) and Group != BinLight->Group)
	{
		return false;
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_AnimPosition)
	{
		Anim.UpdatePositionSpotLight(LightObj, BinLight, OffsetPos);
	}

	if (not InViewManager.GetFrustumClipper().ClipTestSphere(LightObj->GetPosition(), BinLightInstance->Size))
	{
		return false;
	}

	return true;
}

bool ml::DrEnvLightPack::UpdateAmbientLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	ml::DrLightObjAmbient* LightObj = mm::BaseCast<ml::DrLightObjAmbient>(InLight.LightObj);
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_Zone)
	{
		const ml::bin::DrEnvZoneGroup* BinZoneGroup = &BinZoneGroups[BinLight->ZoneGroupIndex];

		if (BinZoneGroup->ZoneId != ZoneId)
		{
			for (uint32 i = 0; i < BinZoneGroup->AlternativeCount; ++i)
			{
				const ml::bin::DrEnvZoneAlternative* BinAlternative = mm::Mem::Offset<ml::bin::DrEnvZoneAlternative>(BinData, BinZoneGroup->AlternativesOffset, i);

				if (BinAlternative->ZoneId == ZoneId)
				{
					BinLight = &BinLights[BinAlternative->Index];

					break;
				}
			}
		}
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_NoWeatherFade)
	{
		if (BinLight->Flags & ml::bin::DrEnvLightFlag_Anim)
		{
			Anim.UpdateAmbientLight(LightObj, BinLight, InLight.Intensity);
		}
		else
		{
			mm::Col3 Color = mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity * InLight.Intensity);

			LightObj->SetColor(Color);
		}
	}
	else
	{
		if (BinLight->Flags & ml::bin::DrEnvLightFlag_DayTime)
		{
			mm::Col3 Color;
			float ShadowStrength;

			Time.UpdateLight(Color, ShadowStrength, BinLight->TimeGroupIndex, InLight.Intensity);

			if (Time.IsWeatherFade())
			{
				Color = mm::Col3::Lerp(LightObj->GetColor(), Color, Time.GetWeatherFadeAlpha());
			}

			LightObj->SetColor(Color);

			DrawManager->GetPostParams().ToonAmbientShadowStrength = ShadowStrength;
		}
		else if (BinLight->Flags & ml::bin::DrEnvLightFlag_Anim)
		{
			Anim.UpdateAmbientLight(LightObj, BinLight, InLight.Intensity);
		}
		else
		{
			mm::Col3 Color = mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity * InLight.Intensity);

			if (Time.IsWeatherFade())
			{
				Color = mm::Col3::Lerp(LightObj->GetColor(), Color, Time.GetWeatherFadeAlpha());
			}

			LightObj->SetColor(Color);
		}
	}

	if (not bAmbientColorSet)
	{
		bAmbientColorSet = true;
		AmbientColor = LightObj->GetColor();
	}

	return true;
}

bool ml::DrEnvLightPack::UpdateDirectionalLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	ml::DrLightObjDirectional* LightObj = mm::BaseCast<ml::DrLightObjDirectional>(InLight.LightObj);
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_Zone)
	{
		const ml::bin::DrEnvZoneGroup* BinZoneGroup = &BinZoneGroups[BinLight->ZoneGroupIndex];

		if (BinZoneGroup->ZoneId != ZoneId)
		{
			for (uint32 i = 0; i < BinZoneGroup->AlternativeCount; ++i)
			{
				const ml::bin::DrEnvZoneAlternative* BinAlternative = mm::Mem::Offset<ml::bin::DrEnvZoneAlternative>(BinData, BinZoneGroup->AlternativesOffset, i);

				if (BinAlternative->ZoneId == ZoneId)
				{
					BinLight = &BinLights[BinAlternative->Index];

					break;
				}
			}
		}
	}

	const ml::bin::DrEnvLightParamsDirectional* BinParams = mm::Mem::Offset<ml::bin::DrEnvLightParamsDirectional>(BinData, BinLight->ParamsOffset);

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_NoWeatherFade)
	{
		if (BinLight->Flags & ml::bin::DrEnvLightFlag_Anim)
		{
			Anim.UpdateDirectionalLight(LightObj, BinLight, InLight.Intensity);
		}
		else
		{
			mm::Col3 Color = mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity * InLight.Intensity);
			float ShadowStrength = BinParams->ShadowStrength;

			LightObj->SetColor(Color);
			LightObj->SetShadowStrength(ShadowStrength);
		}
	}
	else
	{
		if (BinLight->Flags & ml::bin::DrEnvLightFlag_DayTime)
		{
			mm::Col3 Color;
			float ShadowStrength;

			Time.UpdateLight(Color, ShadowStrength, BinLight->TimeGroupIndex, InLight.Intensity);

			if (Time.IsWeatherFade())
			{
				Color = mm::Col3::Lerp(LightObj->GetColor(), Color, Time.GetWeatherFadeAlpha());

				if (ShadowStrength <= LightObj->GetShadowStrength())
				{
					ShadowStrength = mm::Math::Lerp(LightObj->GetShadowStrength(), ShadowStrength, mm::Math::RateAlpha(mm::Math::Sqr(1.0f / Time.GetWeatherFadeRemaining()), DrawManager->GetSpeed()));
				}
				else
				{
					ShadowStrength = mm::Math::Lerp(LightObj->GetShadowStrength(), ShadowStrength, mm::Math::RateAlpha(mm::Math::Sqrt(1.0f / Time.GetWeatherFadeRemaining()), DrawManager->GetSpeed()));
				}
			}

			LightObj->SetColor(Color);
			LightObj->SetShadowStrength(ShadowStrength);
		}
		else if (BinLight->Flags & ml::bin::DrEnvLightFlag_Anim)
		{
			Anim.UpdateDirectionalLight(LightObj, BinLight, InLight.Intensity);
		}
		else
		{
			mm::Col3 Color = mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity * InLight.Intensity);
			float ShadowStrength = BinParams->ShadowStrength;

			if (Time.IsWeatherFade())
			{
				Color = mm::Col3::Lerp(LightObj->GetColor(), Color, Time.GetWeatherFadeAlpha());

				if (ShadowStrength <= LightObj->GetShadowStrength())
				{
					ShadowStrength = mm::Math::Lerp(LightObj->GetShadowStrength(), ShadowStrength, mm::Math::RateAlpha(mm::Math::Sqr(1.0f / Time.GetWeatherFadeRemaining()), DrawManager->GetSpeed()));
				}
				else
				{
					ShadowStrength = mm::Math::Lerp(LightObj->GetShadowStrength(), ShadowStrength, mm::Math::RateAlpha(mm::Math::Sqrt(1.0f / Time.GetWeatherFadeRemaining()), DrawManager->GetSpeed()));
				}
			}

			LightObj->SetColor(Color);
			LightObj->SetShadowStrength(ShadowStrength);
		}
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_Shadow)
	{
		uint32 Quality = DrawManager->GetPostParams().ShadowCharacterQuality;

		if (not LightObj->IsShadow() or LightObj->GetShadowQuality() != Quality)
		{
			LightObj->SetShadow(true, Quality);
			LightObj->SetCharShadow(true);

			if (ViewIndex == 0)
			{
				LightObj->SetCacheShadow(true);
			}
		}
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_ViewSpace)
	{
		LightObj->SetMatrix(mm::Mat44::Mul(BinLightInstance->Matrix, InViewManager.GetInvViewMatrix()));
	}

	LightManager->RegisterDirectionalLight(LightObj);

	return true;
}

bool ml::DrEnvLightPack::UpdatePointLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	ml::DrLightObjPoint* LightObj = mm::BaseCast<ml::DrLightObjPoint>(InLight.LightObj);
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_DayTime)
	{
		mm::Col3 Color;
		float ShadowStrength;

		Time.UpdateLight(Color, ShadowStrength, BinLight->TimeGroupIndex, InLight.Intensity);

		if (LightObj->IsSubtract())
		{
			if (Color.R >= 1.0f and Color.G >= 1.0f and Color.B >= 1.0f)
			{
				return false;
			}
		}
		else
		{
			if (Color.R <= 0.0f and Color.G <= 0.0f and Color.B <= 0.0f)
			{
				return false;
			}
		}

		if (Time.IsWeatherFade())
		{
			Color = mm::Col3::Lerp(LightObj->GetColor(), Color, Time.GetWeatherFadeAlpha());
		}

		LightObj->SetColor(Color);
	}
	else if (BinLight->Flags & ml::bin::DrEnvLightFlag_Anim)
	{
		Anim.UpdatePointLight(LightObj, BinLight, InLight.Intensity);
	}
	else
	{
		mm::Col3 Color = mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity * InLight.Intensity);

		LightObj->SetColor(Color);
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_ViewSpace)
	{
		LightObj->SetMatrix(mm::Mat44::Mul(BinLightInstance->Matrix, InViewManager.GetInvViewMatrix()));
	}

	LightManager->RegisterPointLight(LightObj);

	return true;
}

bool ml::DrEnvLightPack::UpdateSpotLight(ml::DrEnvLight& InLight, const ml::DrCalcViewManager& InViewManager)
{
	ml::DrLightObjSpot* LightObj = mm::BaseCast<ml::DrLightObjSpot>(InLight.LightObj);
	const ml::bin::DrEnvLight* BinLight = InLight.BinLight;
	const ml::bin::DrEnvLightInstance* BinLightInstance = InLight.BinLightInstance;

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_DayTime)
	{
		mm::Col3 Color;
		float ShadowStrength;

		Time.UpdateLight(Color, ShadowStrength, BinLight->TimeGroupIndex, InLight.Intensity);

		if (LightObj->IsSubtract())
		{
			if (Color.R >= 1.0f and Color.G >= 1.0f and Color.B >= 1.0f)
			{
				return false;
			}
		}
		else
		{
			if (Color.R <= 0.0f and Color.G <= 0.0f and Color.B <= 0.0f)
			{
				return false;
			}
		}

		if (Time.IsWeatherFade())
		{
			Color = mm::Col3::Lerp(LightObj->GetColor(), Color, Time.GetWeatherFadeAlpha());
		}

		LightObj->SetColor(Color);
	}
	else if (BinLight->Flags & ml::bin::DrEnvLightFlag_Anim)
	{
		Anim.UpdateSpotLight(LightObj, BinLight, InLight.Intensity);
	}
	else
	{
		mm::Col3 Color = mm::Col3(BinLight->Color) * mm::Col3(BinLight->Intensity * InLight.Intensity);

		LightObj->SetColor(Color);
	}

	if (BinLight->Flags & ml::bin::DrEnvLightFlag_ViewSpace)
	{
		LightObj->SetMatrix(mm::Mat44::Mul(BinLightInstance->Matrix, InViewManager.GetInvViewMatrix()));
	}

	LightManager->RegisterSpotLight(LightObj);

	return true;
}

void ml::DrEnvLightPack::UpdateFogGlobal(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog)
{
	if (InBinFog->Flags & ml::bin::DrEnvFogFlag_Zone)
	{
		const ml::bin::DrEnvZoneGroup* BinZoneGroup = &BinZoneGroups[InBinFog->ZoneGroupIndex];

		if (BinZoneGroup->ZoneId != ZoneId)
		{
			for (uint32 i = 0; i < BinZoneGroup->AlternativeCount; ++i)
			{
				const ml::bin::DrEnvZoneAlternative* BinAlternative = mm::Mem::Offset<ml::bin::DrEnvZoneAlternative>(BinData, BinZoneGroup->AlternativesOffset, i);

				if (BinAlternative->ZoneId == ZoneId)
				{
					InBinFog = &BinFogs[BinAlternative->Index];

					break;
				}
			}
		}
	}

	if (InBinFog->Flags & ml::bin::DrEnvFogFlag_NoWeatherFade)
	{
		if (InBinFog->Flags & ml::bin::DrEnvFogFlag_Anim)
		{
			Anim.UpdateFog(InFogObj, InBinFog);
		}
		else
		{
			InFogObj->SetColor(InBinFog->Color);
			InFogObj->SetHorizonColor(InBinFog->HorizonColor);
			InFogObj->SetSunColor(InBinFog->SunColor);
			InFogObj->SetSkyIntensity(InBinFog->SkyIntensity);
			InFogObj->SetHorizonFalloff(InBinFog->HorizonFalloff);
			InFogObj->SetSunFalloff(InBinFog->SunFalloff);
			InFogObj->SetNear(InBinFog->Near);
			InFogObj->SetFar(InBinFog->Far);
			InFogObj->SetFalloff(InBinFog->Falloff);
			InFogObj->SetDensity(InBinFog->Density);
			InFogObj->SetGodRayFalloff(InBinFog->GodRayFalloff);
			InFogObj->SetGodRayStrength(InBinFog->GodRayStrength);
		}
	}
	else
	{
		if (InBinFog->Flags & ml::bin::DrEnvFogFlag_DayTime)
		{
			Time.UpdateFog(InFogObj, InBinFog);
		}
		else if (InBinFog->Flags & ml::bin::DrEnvFogFlag_Anim)
		{
			Anim.UpdateFog(InFogObj, InBinFog);
		}
		else
		{
			mm::Col3 Color = InBinFog->Color;
			mm::Col3 HorizonColor = InBinFog->HorizonColor;
			mm::Col3 SunColor = InBinFog->SunColor;
			float SkyIntensity = InBinFog->SkyIntensity;
			float HorizonFalloff = InBinFog->HorizonFalloff;
			float SunFalloff = InBinFog->SunFalloff;
			float Near = InBinFog->Near;
			float Far = InBinFog->Far;
			float Density = InBinFog->Density;
			float Falloff = InBinFog->Falloff;
			float GodRayStrength = InBinFog->GodRayStrength;
			float GodRayFalloff = InBinFog->GodRayFalloff;

			if (Time.IsWeatherFade())
			{
				Color = mm::Col3::Lerp(InFogObj->GetColor(), Color, Time.GetWeatherFadeAlpha());
				HorizonColor = mm::Col3::Lerp(InFogObj->GetHorizonColor(), HorizonColor, Time.GetWeatherFadeAlpha());
				SunColor = mm::Col3::Lerp(InFogObj->GetSunColor(), SunColor, Time.GetWeatherFadeAlpha());
				SkyIntensity = mm::Math::Lerp(InFogObj->GetSkyIntensity(), SkyIntensity, Time.GetWeatherFadeAlpha());
				HorizonFalloff = mm::Math::Lerp(InFogObj->GetHorizonFalloff(), HorizonFalloff, Time.GetWeatherFadeAlpha());
				SunFalloff = mm::Math::Lerp(InFogObj->GetSunFalloff(), SunFalloff, Time.GetWeatherFadeAlpha());
				Near = mm::Math::Lerp(InFogObj->GetNear(), Near, Time.GetWeatherFadeAlpha());
				Far = mm::Math::Lerp(InFogObj->GetFar(), Far, Time.GetWeatherFadeAlpha());
				Falloff = mm::Math::Lerp(InFogObj->GetFalloff(), Falloff, Time.GetWeatherFadeAlpha());
				Density = mm::Math::Lerp(InFogObj->GetDensity(), Density, Time.GetWeatherFadeAlpha());
				GodRayFalloff = mm::Math::Lerp(InFogObj->GetGodRayFalloff(), GodRayFalloff, Time.GetWeatherFadeAlpha());
				GodRayStrength = mm::Math::Lerp(InFogObj->GetGodRayStrength(), GodRayStrength, Time.GetWeatherFadeAlpha());
			}

			InFogObj->SetColor(Color);
			InFogObj->SetHorizonColor(HorizonColor);
			InFogObj->SetSunColor(SunColor);
			InFogObj->SetSkyIntensity(SkyIntensity);
			InFogObj->SetHorizonFalloff(HorizonFalloff);
			InFogObj->SetSunFalloff(SunFalloff);
			InFogObj->SetNear(Near);
			InFogObj->SetFar(Far);
			InFogObj->SetFalloff(Falloff);
			InFogObj->SetDensity(Density);
			InFogObj->SetGodRayFalloff(GodRayFalloff);
			InFogObj->SetGodRayStrength(GodRayStrength);
		}
	}

	FogManager->SetFog(InFogObj);
}
