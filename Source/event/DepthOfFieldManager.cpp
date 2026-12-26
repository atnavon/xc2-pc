#include "DepthOfFieldManager.h"

#include "CameraManager.h"
#include "Chara.h"
#include "Manager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "TextManager.h"

#include "bdat/Sheet.h"

#include "fw/Camera.h"

#include "gf/GfBdat_EVT_dof.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::DepthOfFieldManager::DepthOfFieldManager()
{
}

event::DepthOfFieldManager::~DepthOfFieldManager()
{
}

void event::DepthOfFieldManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Stop();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::DepthOfFieldManager::Update()
{
	if (not Flags.Test(event::DepthOfFieldManagerFlag_Enable))
	{
		return;
	}

	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	if (bAutoFocus)
	{
		SystemAcc.SetDepthOfFieldDistance(0.0f);
		SystemAcc.SetDepthOfFieldRange(0.0f);
		SystemAcc.SetDepthOfFieldAutoFocus(true);
		SystemAcc.SetDepthOfFieldFocusIndex(FocusIndex);
		SystemAcc.SetDepthOfFieldFocusMin(FocusMin);
	}
	else
	{
		if (AxisType == event::DepthOfFieldAxisType_None)
		{
			return;
		}

		if (Flags.Test(event::DepthOfFieldManagerFlag_AutoDistance))
		{
			UpdateDistance();
		}

		SystemAcc.SetDepthOfFieldDistance(Distance);
		SystemAcc.SetDepthOfFieldRange(Range);
		SystemAcc.SetDepthOfFieldAutoFocus(false);
		SystemAcc.SetDepthOfFieldFocusIndex(0);
		SystemAcc.SetDepthOfFieldFocusMin(0.0f);
	}

	SystemAcc.SetDepthOfFieldOverride(true);
	SystemAcc.SetDepthOfFieldEnable(true);
	SystemAcc.SetDepthOfFieldPixelRatio(PixelRatio);
	SystemAcc.SetDepthOfFieldAperture(Aperture);
	SystemAcc.SetDepthOfFieldStrength(Strength);
	SystemAcc.SetDepthOfFieldBlend(Blend);
	SystemAcc.SetDepthOfFieldScaleLevel(ScaleLevel);
	SystemAcc.SetDepthOfFieldHighQuality(bHighQuality);
}

void event::DepthOfFieldManager::Play(event::DepthOfFieldAxisType InAxisType, uint32 InPresetId)
{
	Flags.Clear();
	Flags.Set(event::DepthOfFieldManagerFlag_Enable);
	Flags.Set(event::DepthOfFieldManagerFlag_AutoDistance);
	AxisType = InAxisType;
	AxisDistance = EVT_dof_dist(InPresetId);
	Distance = EVT_dof_dist(InPresetId);
	Range = EVT_dof_range(InPresetId);
	bAutoFocus = false;
	PixelRatio = EVT_dof_pixel(InPresetId);
	Aperture = EVT_dof_lens(InPresetId);
	Strength = EVT_dof_strength(InPresetId);
	Blend = EVT_dof_blend(InPresetId);
	ScaleLevel = EVT_dof_pixelLv(InPresetId);
	bHighQuality = EVT_dof_hlv(InPresetId) > 0;
}

void event::DepthOfFieldManager::Play(event::DepthOfFieldAxisType InAxisType, float InAxisDistance, float InRange, float InPixelRatio, float InAperture, float InStrength, float InBlend, uint32 InScaleLevel, bool bInHighQuality)
{
	Flags.Clear();
	Flags.Set(event::DepthOfFieldManagerFlag_Enable);
	Flags.Set(event::DepthOfFieldManagerFlag_AutoDistance);
	AxisType = InAxisType;
	AxisDistance = InAxisDistance;
	Distance = InAxisDistance;
	Range = InRange;
	bAutoFocus = false;
	PixelRatio = InPixelRatio;
	Aperture = InAperture;
	Strength = InStrength;
	Blend = InBlend;
	ScaleLevel = InScaleLevel;
	bHighQuality = bInHighQuality;
}

void event::DepthOfFieldManager::PlaySimple(uint32 InFocusIndex, uint32 InPresetId)
{
	Flags.Clear();
	Flags.Set(event::DepthOfFieldManagerFlag_Enable);
	bAutoFocus = true;
	FocusIndex = InFocusIndex;
	FocusMin = EVT_dof_foMin(InPresetId);
	PixelRatio = EVT_dof_pixel(InPresetId);
	Aperture = EVT_dof_lens(InPresetId);
	Strength = EVT_dof_strength(InPresetId);
	Blend = EVT_dof_blend(InPresetId);
	ScaleLevel = EVT_dof_pixelLv(InPresetId);
	bHighQuality = EVT_dof_hlv(InPresetId) > 0;
}

void event::DepthOfFieldManager::PlaySimple(uint32 InFocusIndex, float InFocusMin, float InPixelRatio, float InAperture, float InStrength, float InBlend, uint32 InScaleLevel, bool bInHighQuality)
{
	Flags.Clear();
	Flags.Set(event::DepthOfFieldManagerFlag_Enable);
	bAutoFocus = true;
	FocusIndex = InFocusIndex;
	FocusMin = InFocusMin;
	PixelRatio = InPixelRatio;
	Aperture = InAperture;
	Strength = InStrength;
	Blend = InBlend;
	ScaleLevel = InScaleLevel;
	bHighQuality = bInHighQuality;
}

void event::DepthOfFieldManager::Stop()
{
	uint32 DefaultId = EVT_dof->GetFirstRowId();

	Flags.Clear();
	AxisType = event::DepthOfFieldAxisType_Pos;
	AxisDistance = EVT_dof_dist(DefaultId);
	Distance = EVT_dof_dist(DefaultId);
	Range = EVT_dof_range(DefaultId);
	bAutoFocus = false;
	FocusIndex = 0;
	FocusMin = 0.1f;
	PixelRatio = EVT_dof_pixel(DefaultId);
	Aperture = EVT_dof_lens(DefaultId);
	Strength = EVT_dof_strength(DefaultId);
	Blend = EVT_dof_blend(DefaultId);
	ScaleLevel = EVT_dof_pixelLv(DefaultId);
	bHighQuality = EVT_dof_hlv(DefaultId) > 0;

	if (ml::Scene* Scene = event::Manager::Get().GetScene())
	{
		ml::SceneAccSystem SystemAcc(Scene->GetRenderer(), 0);

		SystemAcc.SetDepthOfFieldOverride(false);
		SystemAcc.SetDepthOfFieldEnable(false);
		SystemAcc.SetDepthOfFieldDistance(Distance);
		SystemAcc.SetDepthOfFieldRange(Range);
		SystemAcc.SetDepthOfFieldAutoFocus(bAutoFocus);
		SystemAcc.SetDepthOfFieldFocusIndex(FocusIndex);
		SystemAcc.SetDepthOfFieldFocusMin(FocusMin);
		SystemAcc.SetDepthOfFieldPixelRatio(PixelRatio);
		SystemAcc.SetDepthOfFieldAperture(Aperture);
		SystemAcc.SetDepthOfFieldStrength(Strength);
		SystemAcc.SetDepthOfFieldBlend(Blend);
		SystemAcc.SetDepthOfFieldScaleLevel(ScaleLevel);
		SystemAcc.SetDepthOfFieldHighQuality(bHighQuality);
	}
}

void event::DepthOfFieldManager::UpdateDistance()
{
	event::Chara* Character = nullptr;

	if (AxisType >= event::DepthOfFieldAxisType_CharaStart)
	{
		uint32 CharacterIndex = AxisType - event::DepthOfFieldAxisType_CharaStart;

		if (CharacterIndex < event::ObjectManager::Get().GetCharacterCount())
		{
			if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetCharacter(CharacterIndex))
			{
				Character = CharacterObject->GetCharacter();
			}
		}
	}
	else if (AxisType == event::DepthOfFieldAxisType_Say)
	{
		Character = event::TextManager::Get().GetTalkerCharacter();
	}

	if (Character)
	{
		fw::Camera* Camera = event::CameraManager::Get().GetViewCamera(0);

		float DistanceToCharacter;
		mm::Vec3 EyeToAt = mm::Vec3::Normalize(Camera->GetAt() - Camera->GetEye());
		mm::Vec3 EyeToCharacter = mm::Vec3::Normalize(Character->GetEyePosition() - Camera->GetEye(), DistanceToCharacter);

		Distance = DistanceToCharacter * mm::Vec3::Dot(EyeToCharacter, EyeToAt);
	}
}
