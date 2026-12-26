#include "RandPlayer.h"

#include "Manager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "RandUtil.h"

#include "gf/GfBdat_FLD_randomTalk.h"

event::RandPlayer::RandPlayer()
{
}

event::RandPlayer::~RandPlayer()
{
}

void event::RandPlayer::Clear()
{
	CmdQueue.Clear();

	Flags.Clear();
}

void event::RandPlayer::Update()
{
	if (Flags.Test(event::RandPlayerFlag_Play))
	{
		CmdQueue.Update();

		if (CmdQueue.IsEmpty())
		{
			Flags.Clear(event::RandPlayerFlag_Play);
		}
	}
}

void event::RandPlayer::Play(uint32 InRandId, bool bInTalkMode)
{
	CmdQueue.Clear();

	mm::Vec3 TargetPositions[3] = {};
	bool bTargets[3] = {};

	uint32 Chara0Id = FLD_randomTalk_talk0(InRandId);
	uint32 Chara1Id = FLD_randomTalk_talk1(InRandId);
	uint32 Text0Id = 0;
	uint32 Text1Id = 0;
	uint32 TargetIndex0 = 0;
	uint32 TargetIndex1 = 0;
	mm::Vec3 PrevTargetPos0 = mm::Vec3::Zero;
	mm::Vec3 PrevTargetPos1 = mm::Vec3::Zero;
	bool bPrevTarget0 = false;
	bool bPrevTarget1 = false;

	if (bInTalkMode)
	{
		if (event::ObjectCharacter* TalkCharaObject = event::ObjectManager::Get().SearchCharacterByHandle(event::Manager::Get().GetTalkNpcObjHandle()))
		{
			TargetPositions[0] = TalkCharaObject->GetEyePosition();
		}

		bTargets[0] = true;
	}

	if (event::ObjectCharacter* CharaObject0 = event::RandUtil::FindCharacter(Chara0Id))
	{
		Text0Id = FLD_randomTalk_text0(InRandId);
		TargetIndex0 = FLD_randomTalk_target0(InRandId);
		PrevTargetPos0 = CharaObject0->GetTarget();
		bPrevTarget0 = CharaObject0->IsTarget();

		TargetPositions[1] = CharaObject0->GetEyePosition();
	}

	bTargets[1] = true;

	if (event::ObjectCharacter* CharaObject1 = event::RandUtil::FindCharacter(Chara1Id))
	{
		Text1Id = FLD_randomTalk_text1(InRandId);
		TargetIndex1 = FLD_randomTalk_target1(InRandId);
		PrevTargetPos1 = CharaObject1->GetTarget();
		bPrevTarget1 = CharaObject1->IsTarget();

		TargetPositions[2] = CharaObject1->GetEyePosition();
	}

	bTargets[2] = true;

	bool bTarget0 = bTargets[TargetIndex0];
	bool bTarget1 = bTargets[TargetIndex1];
	mm::Vec3 TargetPos0 = TargetPositions[TargetIndex0];
	mm::Vec3 TargetPos1 = TargetPositions[TargetIndex1];

	event::CmdParams CmdParams;

	CmdQueue.Add(&CmdWarp, CmdParams);

	if (Chara0Id and Text0Id)
	{
		CmdParams.Args[0].SetInt(Chara0Id);

		CmdQueue.Add(&CmdWait, CmdParams);

		CmdParams.Args[0].SetInt(Chara0Id);
		CmdParams.Args[1].SetInt(Text0Id);
		CmdParams.Args[2].SetBool(bTarget0);
		CmdParams.Args[3].SetFloat(TargetPos0.X);
		CmdParams.Args[4].SetFloat(TargetPos0.Y);
		CmdParams.Args[5].SetFloat(TargetPos0.Z);

		CmdQueue.Add(&CmdReply, CmdParams);
	}

	if (Chara1Id and Text1Id)
	{
		CmdParams.Args[0].SetInt(Chara1Id);

		CmdQueue.Add(&CmdWait, CmdParams);

		CmdParams.Args[0].SetInt(Chara1Id);
		CmdParams.Args[1].SetInt(Text1Id);
		CmdParams.Args[2].SetBool(bTarget1);
		CmdParams.Args[3].SetFloat(TargetPos1.X);
		CmdParams.Args[4].SetFloat(TargetPos1.Y);
		CmdParams.Args[5].SetFloat(TargetPos1.Z);

		CmdQueue.Add(&CmdReply, CmdParams);
	}

	if (Chara0Id and Text0Id and bTarget0)
	{
		CmdParams.Args[0].SetInt(Chara0Id);
		CmdParams.Args[1].SetFloat(PrevTargetPos0.X);
		CmdParams.Args[2].SetFloat(PrevTargetPos0.Y);
		CmdParams.Args[3].SetFloat(PrevTargetPos0.Z);
		CmdParams.Args[4].SetBool(bPrevTarget0);

		CmdQueue.Add(&CmdReset, CmdParams);
	}

	if (Chara1Id and Text1Id and bTarget1)
	{
		CmdParams.Args[0].SetInt(Chara1Id);
		CmdParams.Args[1].SetFloat(PrevTargetPos1.X);
		CmdParams.Args[2].SetFloat(PrevTargetPos1.Y);
		CmdParams.Args[3].SetFloat(PrevTargetPos1.Z);
		CmdParams.Args[4].SetBool(bPrevTarget1);

		CmdQueue.Add(&CmdReset, CmdParams);
	}

	Flags.Set(event::RandPlayerFlag_Play);
}

bool event::RandPlayer::IsPlaying() const
{
	return Flags.Test(event::RandPlayerFlag_Play);
}
