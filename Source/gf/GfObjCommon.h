#pragma once

#include "gf.h"

#include "GfAppendInfo.h"

#include "fw/Transform.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

enum GfObjType : uint8
{
	GfObjType_None,
	GfObjType_Map,
	GfObjType_MapPart,
	GfObjType_Driver,
	GfObjType_Blade,
	GfObjType_Enemy,
	GfObjType_Npc,
	GfObjType_Mob,
	GfObjType_Gimmick,
	GfObjType_FieldObj,
	GfObjType_DriverWeapon,
	GfObjType_EventObj,
	GfObjType_EnemyWeapon,
	GfObjType_Belonging,
	GfObjType_Extra,
	GfObjType_UI,
	GfObjType_COUNT,
};

enum GfObjUse : uint8
{
	GfObjUse_None,
	GfObjUse_Party,
	GfObjUse_PartyMomo,
	GfObjUse_Event,
	GfObjUse_EventCutscene,
	GfObjUse_Enemy,
	GfObjUse_EnemyBlade,
	GfObjUse_UI,
	GfObjUse_ChainAttack,
	GfObjUse_TrinityAttack,
	GfObjUse_Salvage,
};

MM_FORCEINLINE bool GfObjUseIsParty(GfObjUse InUse)
{
	return InUse == GfObjUse_Party;
}

MM_FORCEINLINE bool GfObjUseIsPartyMomo(GfObjUse InUse)
{
	return InUse == GfObjUse_PartyMomo;
}

MM_FORCEINLINE bool GfObjUseIsEnemy(GfObjUse InUse)
{
	return InUse == GfObjUse_Enemy;
}

MM_FORCEINLINE bool GfObjUseIsEnemyBlade(GfObjUse InUse)
{
	return InUse == GfObjUse_EnemyBlade;
}

MM_FORCEINLINE bool GfObjUseIsChainAttack(GfObjUse InUse)
{
	return InUse == GfObjUse_ChainAttack;
}

MM_FORCEINLINE bool GfObjUseIsTrinityAttack(GfObjUse InUse)
{
	return InUse == GfObjUse_TrinityAttack;
}

MM_FORCEINLINE bool GfObjUseIsEvent(GfObjUse InUse)
{
	return mm::OneOf(InUse, GfObjUse_Event, GfObjUse_EventCutscene);
}

MM_FORCEINLINE bool GfObjUseIsUI(GfObjUse InUse)
{
	return mm::OneOf(InUse, GfObjUse_UI, GfObjUse_ChainAttack);
}

MM_FORCEINLINE bool GfObjUseIsSalvage(GfObjUse InUse)
{
	return mm::OneOf(InUse, GfObjUse_Salvage);
}

enum GfObjLayer : uint8
{
	GfObjLayer_Field,
	GfObjLayer_Stop1,
	GfObjLayer_Stop2,
	GfObjLayer_Stop3,
	GfObjLayer_Game1,
	GfObjLayer_Game2,
	GfObjLayer_Game3,
	GfObjLayer_Event1,
	GfObjLayer_Event2,
	GfObjLayer_Event3,
	GfObjLayer_UI1,
	GfObjLayer_UI2,
	GfObjLayer_UI3,
	GfObjLayer_COUNT,
};

enum GfObjState : uint16
{
	GfObjState_None,
	GfObjState_Load,
	GfObjState_Update,
	GfObjState_Destroy,
};

enum GfObjComponentType : uint8
{
	GfObjComponentType_Transform,
	GfObjComponentType_Model,
	GfObjComponentType_Animation,
	GfObjComponentType_IK,
	GfObjComponentType_Collision,
	GfObjComponentType_Property,
	GfObjComponentType_Behavior,
	GfObjComponentType_Effect,
	GfObjComponentType_Dynamics,
	GfObjComponentType_Wind,
	GfObjComponentType_Sound,
	GfObjComponentType_Sensor,
	GfObjComponentType_COUNT,
};

enum GfObjFlag : uint8
{
	GfObjFlag_Destroy,
	GfObjFlag_UpdateDisp,
	GfObjFlag_Clip,
	GfObjFlag_GpuClip,
	GfObjFlag_ForceUpdate,
	GfObjFlag_Rebuild,
	GfObjFlag_Stay,
	GfObjFlag_Staying,
	GfObjFlag_CameraFade,
	GfObjFlag_CameraFadeDisableForEvent,
	GfObjFlag_CameraFadeDisableForBattle,
	GfObjFlag_CameraFadeUpdate,
	GfObjFlag_Enable,
	GfObjFlag_In,
	GfObjFlag_Waiting,
	GfObjFlag_Out,
	GfObjFlag_Party,
	GfObjFlag_First,
	GfObjFlag_VolumeFadeControl,
	GfObjFlag_Talking,
	GfObjFlag_ModelCameraFade,
	GfObjFlag_ModelCameraClip,
	GfObjFlag_COUNT,
};

MM_ENUM_BITMAP(GfObjFlag, GfObjFlags);

enum GfObjAttributeFlag : uint8
{
	GfObjAttributeFlag_Access,
	GfObjAttributeFlag_LookAt,
	GfObjAttributeFlag_Target,
	GfObjAttributeFlag_Info,
	GfObjAttributeFlag_COUNT,
};

MM_ENUM_BITMAP(GfObjAttributeFlag, GfObjAttributeFlags);

enum GfObjUserDataType : uint32
{
	GfObjUserDataType_Gimmick,
	GfObjUserDataType_MapPart,
	GfObjUserDataType_FieldObj,
	GfObjUserDataType_COUNT,
};

enum GfObjMountSlot : uint32
{
	GfObjMountSlot_Weapon,
	GfObjMountSlot_Extra,
	GfObjMountSlot_Belonging,
	GfObjMountSlot_TrinityWeapon,
	GfObjMountSlot_COUNT,
};

enum GfObjMountType : uint32
{
	GfObjMountType_None,
	GfObjMountType_Out,
	GfObjMountType_In,
	GfObjMountType_Blade,
	GfObjMountType_INVALID = UINT32_MAX,
};

struct GfObjMountInfo
{
	GfMountHandle MountHandle;
	uint32 MountIndex = NO_INDEX;
	GfAppendInfo AppendInfo;
};

enum GfObjDispFlag : uint8
{
	GfObjDispFlag_Menu,
	GfObjDispFlag_Game,
	GfObjDispFlag_LayerPause,
	GfObjDispFlag_Gimmick,
	GfObjDispFlag_GimmickCamera,
	GfObjDispFlag_KosMosDualWeapon,
	GfObjDispFlag_COUNT,
};

MM_ENUM_BITMAP(GfObjDispFlag, GfObjDispFlags);

struct GfObjInfo
{
	uint8 ViewIndex = 0;
	GfObjLayer Layer = GfObjLayer_Field;
	GfObjState State = GfObjState_None;
	GfObjHandle Handle;
	GfAssetHandle AssetHandle;
	uint32 MultiBindId = 0;
	uint32 DefaultColiPriority = NO_INDEX;
	uint32 UpdatableHandle = 0;
	GfObj* Obj = nullptr;
	GfObjSetup* Setup = nullptr;
	GfObjFlags Flags;
	GfObjFlags PrevFlags;
	GfObjDispFlags HideFlags;
	void* UserData[GfObjUserDataType_COUNT] = {};
	GfObjHandle MasterObjHandle;
	GfObjHandle OwnerObjHandle;
	GfObjProperty* Property = nullptr;
	mm::Vec3 Scale = mm::Vec3::One;
	GfObjMountInfo Mounts[GfObjMountSlot_COUNT];
	GfObjVolumeFade* VolumeFade = nullptr;
	mm::Str32 MountBoneName;
	mm::Str32 DebugName;
};

enum GfObjAlphaType : uint8
{
	GfObjAlphaType_Normal,
	GfObjAlphaType_Fade,
	GfObjAlphaType_Camera,
	GfObjAlphaType_Event,
	GfObjAlphaType_Life,
	GfObjAlphaType_EventGroup,
	GfObjAlphaType_COUNT,
};

enum GfObjVolumeFadeType : uint8
{
	GfObjVolumeFadeType_Normal = 0,
	GfObjVolumeFadeType_Anim = 1,
	GfObjVolumeFadeType_Battle = 4,
	GfObjVolumeFadeType_COUNT,
	GfObjVolumeFadeType_INVALID = UINT8_MAX,
};

enum GfObjTalkActionType : uint32
{
	GfObjTalkActionType_BlendIn,
	GfObjTalkActionType_Play,
	GfObjTalkActionType_BlendOut,
	GfObjTalkActionType_Idle,
};

enum GfObjLipActionType : uint32
{
	GfObjLipActionType_Play,
	GfObjLipActionType_Idle,
};

struct GfObjIdent
{
	GfObjHandle ObjHandle;
	GfObjType ObjType = GfObjType_None;
	uint32 ObjId = 0;

	explicit GfObjIdent()
	{
	}

	explicit GfObjIdent(GfObjHandle InObjHandle)
		: ObjHandle(InObjHandle)
	{
	}

	explicit GfObjIdent(GfObjType InObjType, uint32 InObjId)
		: ObjType(InObjType)
		, ObjId(InObjId)
	{
	}

	bool operator ==(const GfObjIdent& InOther) const
	{
		if (ObjHandle)
		{
			return ObjHandle == InOther.ObjHandle;
		}
		else
		{
			return ObjType == InOther.ObjType and ObjId == InOther.ObjId;
		}
	}

	explicit operator bool() const
	{
		return ObjHandle or ObjId;
	}
};

struct GfObjFadeParams
{
	bool bOut;
	uint32 FrameCount;
};

MM_NAMESPACE_END()
