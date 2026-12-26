#include "GfMenuObjQuestReward.h"

#include "GfDataQuest.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuMissionAdapter.h"
#include "GfMenuObjUtil.h"
#include "GfMenuQuestAdapter.h"
#include "GfQuestUtil.h"
#include "UIO_mnu020_quest_reward.h"

#include "ui/ObjAcc.h"

void GfMenuObjQuestReward::Create(GfMenuCallContext* InCallContext, const GfMenuObjQuestRewardParams& InParams, bool bInOpenParent)
{
	if (not CheckCallContextStart(InCallContext))
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_QuestReward));

	if (not MainLayAcc)
	{
		return;
	}

	ui::ObjAcc RewardLayAcc = MainLayAcc[LAY_reward];
	ui::ObjAcc DuplicateObjAcc(RewardLayAcc.Duplicate(InParams.LayoutObjHandle));

	CreateListener<RewardListener>(DuplicateObjAcc);

	if (InParams.QuestRef)
	{
		InParams.QuestRef->AddRef();
	}

	if (InParams.MissionRef)
	{
		InParams.MissionRef->AddRef();
	}

	SendEvent(DuplicateObjAcc, GfMenuObjEvent_QuestRewardSetup(InParams.QuestRef, InParams.MissionRef));
	StartCallContext(InCallContext, GfMenuCallContextType_QuestReward, DuplicateObjAcc);

	if (InCallContext and bInOpenParent and CheckCallContextNext(InCallContext, GfMenuCallContextType_QuestReward))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_Open());
	}
}

void GfMenuObjQuestReward::Open(GfMenuCallContext* InCallContext, bool bInFade)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_QuestReward))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_QuestRewardOpen(bInFade));
	}
}

void GfMenuObjQuestReward::Close(GfMenuCallContext* InCallContext, bool bInTerm)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_QuestReward))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_QuestRewardClose(bInTerm));
	}
}

GfMenuObjQuestReward::GfMenuObjQuestReward(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjQuestReward::~GfMenuObjQuestReward()
{
}

void GfMenuObjQuestReward::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_QuestReward, MainLayAcc);

	MainLayAcc.SetSuspend(true);

	GfMenuObj::Initialize();
}

void GfMenuObjQuestReward::RewardListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc RewardLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			RewardLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			mm::SafeRelease(ItemList);

			RewardLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 3)
			{
				mm::SafeRelease(MissionRef);
				mm::SafeRelease(QuestRef);

				RewardLayAcc.SetTerm();
			}

			break;
		}
		case GfMenuObjEvent_QuestRewardOpen::EventType:
		{
			const GfMenuObjEvent_QuestRewardOpen& Event = InEvent.As<GfMenuObjEvent_QuestRewardOpen>();

			bFade = Event.bFade;

			if (MissionRef)
			{
				GfMenuItemListMissionRewardParams ItemListParams;

				ItemListParams.PageRowSize = GF_QUEST_REWARD_ITEM_MAX;
				ItemListParams.MissionId = MissionRef->GetValue();

				ItemList->Clear();
				ItemList->SetupFromMissionReward(ItemListParams);
			}
			else
			{
				GfQuestHandle QuestHandle = GfQuestUtil::GetParent(QuestRef->GetQuestHandle());
				GfMenuItemListQuestRewardParams ItemListParams;

				ItemListParams.PageRowSize = GF_QUEST_REWARD_ITEM_MAX;

				if (not GfQuestUtil::IsComplete(QuestHandle) or GfQuestUtil::GetState(QuestHandle) == GfQuestState_CompleteA)
				{
					ItemListParams.RewardId = GfDataQuest::GetRewardSetA(QuestHandle);
				}
				else
				{
					ItemListParams.RewardId = GfDataQuest::GetRewardSetB(QuestHandle);
				}

				ItemList->Clear();
				ItemList->SetupFromQuestReward(ItemListParams);
			}

			if (bFade)
			{
				StartControl(RewardLayAcc, GfMenuControlBuilder()
					.Duration(0.1f)
					.FadeIn()
					.StartDefault());
			}
			else
			{
				RewardLayAcc.SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_QuestRewardClose::EventType:
		{
			const GfMenuObjEvent_QuestRewardClose& Event = InEvent.As<GfMenuObjEvent_QuestRewardClose>();

			if (bFade)
			{
				StartControl(RewardLayAcc, GfMenuControlBuilder()
					.Duration(0.1f)
					.FadeOut()
					.StartDefault()
					.EndDefault()
					.EndHide()
					.EventParam(Event.bTerm ? 3 : 2));
			}
			else
			{
				RewardLayAcc.SetDisp(false);

				mm::SafeRelease(MissionRef);
				mm::SafeRelease(QuestRef);

				RewardLayAcc.SetTerm();
			}

			break;
		}
		case GfMenuObjEvent_QuestRewardSetup::EventType:
		{
			const GfMenuObjEvent_QuestRewardSetup& Event = InEvent.As<GfMenuObjEvent_QuestRewardSetup>();

			ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
			QuestRef <<= Event.QuestRef;
			MissionRef <<= Event.MissionRef;
			bFade = false;

			if (MissionRef)
			{
				GfMenuMissionAdapter::CreateFromReference(RewardLayAcc[TXT_reward_point_l3_num$01], GfMenuMissionAdapterMode_Num_RewardMoney, MissionRef, false);
				GfMenuMissionAdapter::CreateFromReference(RewardLayAcc[TXT_reward_point_l3_num$02], GfMenuMissionAdapterMode_Num_RewardExp, MissionRef, false);
				GfMenuMissionAdapter::CreateFromReference(RewardLayAcc[TXT_reward_point_l3_num$03], GfMenuMissionAdapterMode_Num_RewardMercPoints, MissionRef, false);

				RewardLayAcc[TXT_reward_point_l3_idx$03].SetDisp(false);
				RewardLayAcc[TXT_reward_point_l3_idx_mer$03].SetDisp(true);
			}
			else
			{
				GfMenuQuestAdapter::CreateFromReference(RewardLayAcc[TXT_reward_point_l3_num$01], GfMenuQuestAdapterMode_Num_RewardMoney, QuestRef, false);
				GfMenuQuestAdapter::CreateFromReference(RewardLayAcc[TXT_reward_point_l3_num$02], GfMenuQuestAdapterMode_Num_RewardExp, QuestRef, false);
				GfMenuQuestAdapter::CreateFromReference(RewardLayAcc[TXT_reward_point_l3_num$03], GfMenuQuestAdapterMode_Num_RewardSp, QuestRef, false);
			}

			RewardLayAcc[LAY_reward_point_l3].SetDisp(true);

			for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
			{
				if (GfMenuItemAdapter* ItemAdapter = GfMenuItemAdapter::CreateFromList(RewardLayAcc[TXT_reward_item_name$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false))
				{
					ItemAdapter->SetLinkDispObjHandle(RewardLayAcc[LAY_reward_item$(i)]);
				}

				GfMenuItemAdapter::CreateFromList(RewardLayAcc[TXT_reward_item_num$(i)], GfMenuItemAdapterMode_Num_Count, ItemList, i, false);
				GfMenuItemAdapter::CreateFromList(RewardLayAcc[IMG_reward_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, ItemList, i, false);
			}

			break;
		}
		default:
		{
			GfMenuListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
