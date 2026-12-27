#include "GfMenuObjDamage.h"

#include "GfBdat_MNU_DamageValue.h"
#include "GfMenuCallManager.h"
#include "GfMenuFieldPositionAdapter.h"
#include "GfMenuManyObjects.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu007_damage.h"

#include "mm/InlineQueue.h"

#include "ui/ObjAcc.h"

struct GfMenuManyObjectsDamageInfo : GfMenuManyObjectsInfo
{
	mm::Vec3 Position;
};

void GfMenuObjDamage::Open(const GfMenuObjDamageOpenParams& InParams)
{
	if (PendingOpenParams.IsFull())
	{
		PendingOpenParams.PopFront();
	}

	PendingOpenParams.PushBack(InParams);
}

void GfMenuObjDamage::OpenDirect(const GfMenuObjDamageOpenParams& InParams)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Damage));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc DamageRootLayAcc(MainLayAcc.DuplicateChild(LAY_damage_root));

	if (not DamageRootLayAcc)
	{
		return;
	}

	GfMenuObjEvent_DamageOpen OpenEvent;

	OpenEvent.Info.Type = InParams.Type;
	OpenEvent.Info.Value = InParams.Value;
	OpenEvent.Info.AttackerType = InParams.AttackerType;
	OpenEvent.Info.DirectType = InParams.DirectType;
	OpenEvent.Info.bCritical = InParams.bCritical;
	OpenEvent.Info.bGuard = InParams.bGuard;
	OpenEvent.Info.bEnhance = InParams.bEnhance;
	OpenEvent.DuplicateIndex = DamageRootLayAcc.GetDuplicateIndex();

	SendEvent(MainLayAcc, OpenEvent);

	mm::Vec3 Position = InParams.Position;

	uint32 QueueCount = GfMenuManyObjects::GetCount<GfMenuManyObjectsDamageInfo>(GfMenuManyObjectsType_Damage);

	for (uint32 i = 0; i < QueueCount; ++i)
	{
		const GfMenuManyObjectsDamageInfo& DamageInfo = GfMenuManyObjects::GetIndex<GfMenuManyObjectsDamageInfo>(GfMenuManyObjectsType_Damage, i);

		if (mm::Vec3::IsNearlyEqual(Position, DamageInfo.Position))
		{
			Position += mm::Vec3(mm::ThreadRand::Int(-3, 3), mm::ThreadRand::Int(-3, 3), mm::ThreadRand::Int(-3, 3)) * mm::Vec3(0.6f, 0.3f, 0.6f);

			break;
		}
	}

	GfMenuFieldPositionAdapter::Create(DamageRootLayAcc[LAY_damage], Position);

	GfMenuManyObjectsDamageInfo ManyObjectsInfo;

	ManyObjectsInfo.ObjHandle = DamageRootLayAcc;
	ManyObjectsInfo.Position = Position;

	GfMenuManyObjects::Add<GfMenuManyObjectsDamageInfo>(GfMenuManyObjectsType_Damage, ManyObjectsInfo, GfMenuObjDamage::Close);
}

void GfMenuObjDamage::Close(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Damage));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc DamageRootLayAcc(InObjHandle);

	if (not DamageRootLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_DamageClose(DamageRootLayAcc.GetDuplicateIndex()));
}

void GfMenuObjDamage::CloseAll()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Damage));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuManyObjects::CloseAll<GfMenuManyObjectsDamageInfo>(GfMenuManyObjectsType_Damage, GfMenuObjDamage::Close);

	PendingOpenParams.Clear();
}

void GfMenuObjDamage::RemoveObject(ui::ObjAcc InObjAcc)
{
	GfMenuManyObjects::Remove<GfMenuManyObjectsDamageInfo>(GfMenuManyObjectsType_Damage, InObjAcc);

	InObjAcc.SetDisp(false);
	InObjAcc.SetTerm();
}

GfMenuObjDamage::GfMenuObjDamage(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjDamage::~GfMenuObjDamage()
{
	GfMenuManyObjects::DestroyType<GfMenuManyObjectsDamageInfo>(GfMenuManyObjectsType_Damage);
}

void GfMenuObjDamage::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Damage, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	RootAcc.SetTerm();

	GfMenuManyObjects::CreateType<GfMenuManyObjectsDamageInfo>(GfMenuManyObjectsType_Damage, 32);

	PendingOpenParams.Clear();

	MainLayAcc[LAY_damage].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

void GfMenuObjDamage::Update()
{
	for (const GfMenuObjDamageOpenParams& Params : PendingOpenParams)
	{
		OpenDirect(Params);
	}

	PendingOpenParams.Clear();
}

union ControlParamUnion
{
	struct
	{
		uint32 Step : 8;
		uint32 Top : 8;
		uint32 DuplicateIndex : 16;
	};
	int32 Value;
};

void GfMenuObjDamage::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param)
			{
				ControlParamUnion Param;

				Param.Value = Event.Param;

				if (ui::ObjAcc DamageRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_damage_root, Param.DuplicateIndex)))
				{
					if (Param.Step == 1)
					{
						ControlParamUnion NextParam;

						NextParam.Step = 4;
						NextParam.Top = Param.Top;
						NextParam.DuplicateIndex = Param.DuplicateIndex;

						GfMenuControlBuilder ControlBuilder;

						ControlBuilder.Duration(0.25f);

						if (Param.Top)
						{
							ControlBuilder.PosAddTop(15).FadeOut();
						}
						else
						{
							ControlBuilder.PosAddBottom(15).FadeOut();
						}

						ControlBuilder.EventObj(MainLayAcc);
						ControlBuilder.EventParam(NextParam.Value);

						if (not StartControl(DamageRootLayAcc, ControlBuilder))
						{
							RemoveObject(DamageRootLayAcc);
						}
					}
					else if (Param.Step == 2)
					{
						ControlParamUnion NextParam;

						NextParam.Step = 3;
						NextParam.Top = Param.Top;
						NextParam.DuplicateIndex = Param.DuplicateIndex;

						if (not StartControl(DamageRootLayAcc, GfMenuControlBuilder()
							.Duration(0.25f)
							.EventObj(MainLayAcc)
							.EventParam(NextParam.Value)))
						{
							RemoveObject(DamageRootLayAcc);
						}
					}
					else if (Param.Step == 3)
					{
						ControlParamUnion NextParam;

						NextParam.Step = 4;
						NextParam.Top = Param.Top;
						NextParam.DuplicateIndex = Param.DuplicateIndex;

						if (not StartControl(DamageRootLayAcc, GfMenuControlBuilder()
							.Duration(0.25f)
							.FadeOut()
							.EventObj(MainLayAcc)
							.EventParam(NextParam.Value)))
						{
							RemoveObject(DamageRootLayAcc);
						}
					}
					else if (Param.Step == 4)
					{
						RemoveObject(DamageRootLayAcc);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_DamageOpen::EventType:
		{
			const GfMenuObjEvent_DamageOpen& Event = InEvent.As<GfMenuObjEvent_DamageOpen>();

			if (ui::ObjAcc DamageRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_damage_root, Event.DuplicateIndex)))
			{
				DamageRootLayAcc.SetDisp(true);

				ui::ObjAcc DamageLayAcc = DamageRootLayAcc[LAY_damage];
				ui::ObjAcc NumTxtAcc = DamageRootLayAcc[TXT_num];
				ui::ObjAcc MissTxtAcc = DamageRootLayAcc[TXT_miss];
				ui::ObjAcc EvadeTxtAcc = DamageRootLayAcc[TXT_evade];
				ui::ObjAcc LevelupTxtAcc = DamageRootLayAcc[TXT_levelup];
				ui::Name ShadowObjName;

				switch (Event.Info.Type)
				{
					case GfMenuObjDamageType_Damage:
					{
						uint32 DamageValueId;

						if (Event.Info.AttackerType == GfMenuObjDamageAttackerType_Player)
						{
							NumTxtAcc.SetColor("txt_player_dmg");

							DamageValueId = 3;
						}
						else if (Event.Info.AttackerType == GfMenuObjDamageAttackerType_Party)
						{
							NumTxtAcc.SetColor("txt_party_dmg");

							DamageValueId = 2;
						}
						else
						{
							NumTxtAcc.SetColor("txt_enemy_dmg");

							DamageValueId = 1;
						}

						switch (Event.Info.DirectType)
						{
							case 1:
								DamageValueId = 4;
								break;
							case 2:
								DamageValueId = 5;
								break;
							case 3:
								DamageValueId = 6;
								break;
						}

						float Scale = MNU_DamageValue_value(DamageValueId);

						if (Event.Info.bCritical)
						{
							Scale *= MNU_DamageValue_value(7);
						}

						if (Event.Info.DirectType)
						{
							DamageLayAcc.SetScale(mm::Vec2(Scale));
						}
						else
						{
							NumTxtAcc.SetScale(mm::Vec2(Scale));
						}

						ShadowObjName = TXT_num;

						break;
					}
					case GfMenuObjDamageType_Heal:
					{
						if (Event.Info.AttackerType == GfMenuObjDamageAttackerType_Enemy)
						{
							NumTxtAcc.SetColor("txt_enemy_heal");
						}
						else
						{
							NumTxtAcc.SetColor("txt_party_heal");
						}

						float Scale = 1.0f;

						if (Event.Info.bCritical)
						{
							Scale = 2.0f;
						}

						NumTxtAcc.SetScale(mm::Vec2(Scale));

						ShadowObjName = TXT_num;

						break;
					}
					case GfMenuObjDamageType_Miss:
					{
						ShadowObjName = TXT_miss;

						break;
					}
					case GfMenuObjDamageType_Spike:
					{
						NumTxtAcc.SetColor("txt_spikedmg");

						ShadowObjName = TXT_num;

						break;
					}
					case GfMenuObjDamageType_Dot:
					{
						NumTxtAcc.SetColor("txt_dotdmg");

						ShadowObjName = TXT_num;

						break;
					}
					case GfMenuObjDamageType_Evade:
					{
						ShadowObjName = TXT_evade;

						break;
					}
					case GfMenuObjDamageType_Levelup:
					{
						ShadowObjName = TXT_levelup;

						break;
					}
				}

				if (mm::OneOf(Event.Info.Type, GfMenuObjDamageType_Damage, GfMenuObjDamageType_Heal, GfMenuObjDamageType_Spike, GfMenuObjDamageType_Dot))
				{
					NumTxtAcc.SetDisp(true);
					NumTxtAcc.SetText(ui::Str(mm::Str128::Format("%d", Event.Info.Value), true));
				}
				else
				{
					NumTxtAcc.SetDisp(false);
				}

				MissTxtAcc.SetDisp(Event.Info.Type == GfMenuObjDamageType_Miss);
				EvadeTxtAcc.SetDisp(Event.Info.Type == GfMenuObjDamageType_Evade);
				LevelupTxtAcc.SetDisp(Event.Info.Type == GfMenuObjDamageType_Levelup);

				if (ShadowObjName)
				{
					ui::ObjAcc ShadowObjAcc(DamageLayAcc.DuplicateChild(ShadowObjName));

					GfMenuObjUtil::AddPos(ShadowObjAcc, 3, 3);

					ShadowObjAcc.SetColorMul("black");
					ShadowObjAcc.SetIgnoreSize(true);
					ShadowObjAcc.SetPriority(ShadowObjAcc.GetPriority() - 1);
					ShadowObjAcc.SetBorderWeight(-0.5f);
				}

				ui::ObjAcc SpBgImgAcc = DamageRootLayAcc[IMG_spbg];

				if (Event.Info.bEnhance)
				{
					SpBgImgAcc.SetDisp(true);
					SpBgImgAcc.StartAnimation("fadein");
				}
				else
				{
					SpBgImgAcc.SetDisp(false);
				}

				ControlParamUnion OpenParam;

				OpenParam.Step = Event.Info.DirectType ? 2 : 1;
				OpenParam.Top = not Event.Info.bGuard;
				OpenParam.DuplicateIndex = Event.DuplicateIndex;

				GfMenuControlBuilder ControlBuilder;
				ui::ObjHandle ControlObjHandle;

				if (OpenParam.Step == 1)
				{
					ControlObjHandle = DamageRootLayAcc;

					ControlBuilder.Duration(0.5f);

					if (OpenParam.Top)
					{
						ControlBuilder.PosAddTop(60);
					}
					else
					{
						ControlBuilder.PosAddBottom(60);
					}
				}
				else
				{
					ControlObjHandle = DamageLayAcc;

					ControlBuilder.Duration(0.3f);
					ControlBuilder.Scale(DamageLayAcc.GetScale().X);

					DamageLayAcc.SetScale(mm::Vec2::Zero);
				}

				ControlBuilder.EventObj(MainLayAcc);
				ControlBuilder.EventParam(OpenParam.Value);

				if (not StartControl(ControlObjHandle, ControlBuilder))
				{
					RemoveObject(DamageRootLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_DamageClose::EventType:
		{
			const GfMenuObjEvent_DamageClose& Event = InEvent.As<GfMenuObjEvent_DamageClose>();

			if (ui::ObjAcc DamageRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_damage_root, Event.DuplicateIndex)))
			{
				RemoveObject(DamageRootLayAcc);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
