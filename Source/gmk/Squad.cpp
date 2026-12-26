#include "Squad.h"

#include "Binary.h"
#include "ListSquadMember.h"
#include "Manager.h"
#include "ObjSquadLeader.h"
#include "ObjSquadMember.h"
#include "SquadNavi.h"

#include "fw/Transform.h"

#include "gf/GfObjAcc.h"

gmk::Squad::Squad()
	: mm::RefObj(GfMem_Program)
{
}

gmk::Squad::~Squad()
{
	Dispose();
}

void gmk::Squad::Create(const gmk::SquadParams& InParams)
{
	Dispose();

	if (not gmk::Manager::Get().FindSetById(InParams.SetId))
	{
		return;
	}

	Params = InParams;

	gmk::AccParams LeaderAccParams;

	LeaderAccParams.SetId = InParams.SetId;
	LeaderAccParams.Type = gmk::Type_SquadLeader;
	LeaderAccParams.ObjIndex = InParams.LeaderObjIndex;
	LeaderAccParams.bUpdateOnCreate = true;

	LeaderAcc.Create(LeaderAccParams);

	UpdateFunc = &gmk::Squad::SeqInit;

	gmk::SquadManager::Get().AddSquad(this);
}

void gmk::Squad::Dispose()
{
	while (not SquadNavis.IsEmpty())
	{
		SquadNavis.GetHead()->Dispose();
	}

	gmk::SquadManager::Get().RemoveSquad(this);
}

void gmk::Squad::Update(float InDeltaTime)
{
	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::Squad::UpdatePosRot(bool bInDefault)
{
	if (not IsValid())
	{
		return;
	}

	if (SquadNavis.IsEmpty())
	{
		return;
	}

	gmk::SquadNavi* LeaderSquadNavi = SquadNavis.GetHead();
	GfObjAcc LeaderGameObjAcc(LeaderSquadNavi->GetGameObjHandle());

	if (not LeaderGameObjAcc.IsValidTransform())
	{
		return;
	}

	gmk::ObjSquadLeader* LeaderObj = LeaderAcc.GetObj<gmk::ObjSquadLeader>();
	const gmk::bin::ObjSquadLeader& BinLeader = LeaderObj->GetBinData();
	const fw::Transform& LeaderTransform = LeaderGameObjAcc.GetWorldTransform();
	gmk::SquadMemberInfo& LeaderInfo = MemberInfos[0];
	mm::Vec3 PrevLeaderPosition = LeaderInfo.Position;

	LeaderInfo.Position = LeaderTransform.Position;

	mm::Vec3 LeaderForward = mm::Quat::Rotate(LeaderTransform.Rotation, mm::Vec3::UnitZ);

	if (mm::Vec3::IsNearlyZero(LeaderForward))
	{
		return;
	}

	LeaderInfo.Rotation = mm::Math::ATan2(LeaderForward.X, LeaderForward.Z);

	if (BinLeader.Type == gmk::bin::SquadType_Formation)
	{
		gmk::ListSquadMember* MemberList = LeaderObj->GetMemberList();

		if (bInDefault)
		{
			for (uint32 i = 1; i < MemberCount; ++i)
			{
				gmk::SquadMemberInfo& MemberInfo = MemberInfos[i];

				if (gmk::ObjSquadMember* MemberObj = MemberList->GetObj(BinLeader.FirstMemberIndex + i - 1))
				{
					const gmk::bin::ObjSquadMember& BinMember = MemberObj->GetBinData();

					MemberInfo.Position = LeaderInfo.Position + mm::Quat::Rotate(LeaderTransform.Rotation, mm::Vec3(BinMember.Translation) * Scale);
					MemberInfo.Rotation = mm::Math::NormalizeRotation(LeaderInfo.Rotation + BinMember.Rotation);
				}
			}
		}
		else
		{
			for (gmk::SquadNavi* SquadNavi : SquadNavis)
			{
				if (SquadNavi->IsMember())
				{
					uint32 MemberIndex = SquadNavi->GetMemberIndex();

					if (gmk::ObjSquadMember* MemberObj = MemberList->GetObj(BinLeader.FirstMemberIndex + MemberIndex - 1))
					{
						gmk::SquadMemberInfo& MemberInfo = MemberInfos[MemberIndex];
						const gmk::bin::ObjSquadMember& BinMember = MemberObj->GetBinData();

						MemberInfo.Position = LeaderInfo.Position + mm::Quat::Rotate(LeaderTransform.Rotation, mm::Vec3(BinMember.Translation) * Scale);
						MemberInfo.Rotation = mm::Math::NormalizeRotation(LeaderInfo.Rotation + BinMember.Rotation);
					}
				}
			}
		}
	}
	else if (BinLeader.Type == gmk::bin::SquadType_Circle)
	{
		if (bInDefault)
		{
			for (uint32 i = 1; i < MemberCount; ++i)
			{
				UpdateMemberPosRotCircle(i);
			}
		}
		else
		{
			for (uint32 i = 1; i < MemberCount; ++i)
			{
				gmk::SquadMemberInfo& MemberInfo = MemberInfos[i];

				MemberInfo.Position += (LeaderInfo.Position - PrevLeaderPosition);
			}
		}
	}
}

void gmk::Squad::UpdateMemberPosRotCircle(uint32 InMemberIndex)
{
	gmk::ObjSquadLeader* LeaderObj = LeaderAcc.GetObj<gmk::ObjSquadLeader>();
	const gmk::bin::ObjSquadLeader& BinLeader = LeaderObj->GetBinData();
	gmk::SquadMemberInfo& LeaderInfo = MemberInfos[0];
	gmk::SquadMemberInfo& MemberInfo = MemberInfos[InMemberIndex];

	mm::Vec3 MemberOffset = mm::Quat::Rotate(mm::Quat::Yaw(mm::ThreadRand::Float(0.0f, MM_PI2)), mm::Vec3::UnitZ) * (BinLeader.Size * Scale * mm::ThreadRand::Float(0.5f, 1.0f));

	MemberInfo.Rotation = LeaderInfo.Rotation;
	MemberInfo.Position = LeaderInfo.Position + MemberOffset;
}

void gmk::Squad::SetScale(float InScale)
{
	Scale = InScale;
}

void gmk::Squad::AddSquadNavi(gmk::SquadNavi* InSquadNavi)
{
	if (SquadNavis.Contains(InSquadNavi))
	{
		return;
	}

	uint32 MemberIndex = NO_INDEX;

	for (uint32 i = 0; i < MemberInfos.GetSize(); ++i)
	{
		if (not MemberInfos[i].bActive)
		{
			MemberIndex = i;

			break;
		}
	}

	if (MemberIndex == NO_INDEX)
	{
		return;
	}

	gmk::SquadMemberInfo& MemberInfo = MemberInfos[MemberIndex];

	MemberInfo.bActive = true;

	InSquadNavi->SetMemberIndex(MemberIndex);

	SquadNavis.InsertWhere([MemberIndex](const gmk::SquadNavi* IterSquadNavi)
	{
		return MemberIndex <= IterSquadNavi->GetMemberIndex();
	}, InSquadNavi);

	if (InSquadNavi->IsLeader())
	{
		UpdatePosRot(true);
	}
}

void gmk::Squad::RemoveSquadNavi(gmk::SquadNavi* InSquadNavi)
{
	if (InSquadNavi and SquadNavis.Contains(InSquadNavi))
	{
		MemberInfos[InSquadNavi->GetMemberIndex()].bActive = false;

		SquadNavis.Remove(InSquadNavi);

		InSquadNavi->Clear();
	}
}

void gmk::Squad::SeqInit(float InDeltaTime)
{
	if (not LeaderAcc.IsValid())
	{
		return;
	}

	gmk::ObjSquadLeader* LeaderObj = LeaderAcc.GetObj<gmk::ObjSquadLeader>();
	gmk::IObjList* MemberList = LeaderObj->GetMemberList();

	if (not MemberList)
	{
		return;
	}

	if (not MemberList->GetObjCount())
	{
		return;
	}

	const gmk::bin::ObjSquadLeader& BinLeader = LeaderObj->GetBinData();

	if (BinLeader.Type == gmk::bin::SquadType_Formation)
	{
		MemberCount = (BinLeader.LastMemberIndex - BinLeader.FirstMemberIndex) + 1;
	}
	else if (BinLeader.Type == gmk::bin::SquadType_Circle)
	{
		MemberCount = Params.MemberCount;
	}
	else
	{
		MM_UNREACHABLE();
	}

	MemberInfos.Initialize(fw::Mem_Proc, MemberCount);
	MemberInfos.Resize(MemberCount);

	UpdatePosRot(false);

	UpdateFunc = &gmk::Squad::SeqUpdate;
}

void gmk::Squad::SeqUpdate(float InDeltaTime)
{
	if (IsValid())
	{
		UpdatePosRot(false);
	}
	else
	{
		UpdateFunc = &gmk::Squad::SeqInit;
	}
}

bool gmk::Squad::IsValid() const
{
	if (not MemberCount)
	{
		return false;
	}

	if (not LeaderAcc.IsValid())
	{
		return false;
	}

	gmk::ObjSquadLeader* LeaderObj = LeaderAcc.GetObj<gmk::ObjSquadLeader>();
	gmk::IObjList* MemberList = LeaderObj->GetMemberList();

	if (not MemberList)
	{
		return false;
	}

	if (not MemberList->GetObjCount())
	{
		return false;
	}

	return true;
}

uint32 gmk::Squad::GetMemberCount() const
{
	return MemberCount;
}

gmk::ObjSquadLeader* gmk::Squad::GetSquadLeader() const
{
	if (not IsValid())
	{
		return nullptr;
	}

	return LeaderAcc.GetObj<gmk::ObjSquadLeader>();
}

void gmk::Squad::GetPosRot(mm::Vec3& OutPosition, float& OutRotation, uint32 InMemberIndex) const
{
	const gmk::SquadMemberInfo& MemberInfo = MemberInfos[InMemberIndex];

	OutPosition = MemberInfo.Position;
	OutRotation = MemberInfo.Rotation;
}

bool gmk::Squad::GetPosRot(mm::Vec3& OutPosition, float& OutRotation, const mm::Mat44& InMatrix, uint32 InMemberIndex) const
{
	if (not IsValid())
	{
		return false;
	}

	gmk::ObjSquadLeader* LeaderObj = LeaderAcc.GetObj<gmk::ObjSquadLeader>();
	const gmk::bin::ObjSquadLeader& BinLeader = LeaderObj->GetBinData();

	if (BinLeader.Type == gmk::bin::SquadType_Formation)
	{
		gmk::ListSquadMember* MemberList = LeaderObj->GetMemberList();
		uint32 MemberObjIndex = BinLeader.FirstMemberIndex + InMemberIndex - 1;

		if (MemberObjIndex >= MemberList->GetObjCount())
		{
			return false;
		}

		gmk::ObjSquadMember* MemberObj = MemberList->GetObj(MemberObjIndex);

		if (not MemberObj)
		{
			return false;
		}

		const gmk::bin::ObjSquadMember& BinMember = MemberObj->GetBinData();

		OutPosition = mm::Mat44::TransformPos(InMatrix, mm::Vec3(BinMember.Translation) * Scale);
		OutRotation = mm::Math::NormalizeRotation(BinMember.Rotation + MemberInfos[0].Rotation);
	}
	else if (BinLeader.Type == gmk::bin::SquadType_Circle)
	{
		OutPosition = mm::Mat44::GetTranslation(InMatrix);
		OutRotation = -mm::Math::ASin(mm::Math::Clamp(InMatrix.S.Z, -1.0f, 1.0f));
	}

	return true;
}
