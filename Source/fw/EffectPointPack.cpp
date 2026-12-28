#include "EffectPointPack.h"

#include "ModelObj.h"

#include "csvb/Data.h"

#include "ml/SceneAccNode.h"
#include "ml/SceneObjModel.h"

fw::EffectPointPack::EffectPointPack(const fw::EffectPointPackParams& InParams)
	: mm::RefObj(fw::Mem_Proc)
{
	ModelObj = InParams.ModelObj;
	CreateBoneFrameDelegate = InParams.CreateBoneFrameDelegate;
	DestroyBoneFrameDelegate = InParams.DestroyBoneFrameDelegate;

	csvb::Data CsvbData;

	if (InParams.BinData)
	{
		CsvbData.Initialize(InParams.MemHandle, InParams.BinData, InParams.BinSize);

		Points.Initialize(fw::Mem_Proc, CsvbData.GetRowCount());
		Matrices.Initialize(fw::Mem_Proc, CsvbData.GetRowCount());

		for (uint32 i = 0; i < CsvbData.GetRowCount(); ++i)
		{
			if (CsvbData.GetColumnCount(i) == 8)
			{
				fw::EffectPoint& Param = Points.Add();

				Param.bDirty = false;
				Param.Name = CsvbData.GetString(i, 0);
				Param.NameHash = mm::String::Hash(Param.Name);
				Param.BoneName = CsvbData.GetString(i, 1);
				Param.BoneFrame = CreateBoneFrame(Param.BoneName);

				float PosX = CsvbData.GetFloat(i, 2);
				float PosY = CsvbData.GetFloat(i, 3);
				float PosZ = CsvbData.GetFloat(i, 4);
				float RotX = mm::Math::DegToRad(CsvbData.GetFloat(i, 5));
				float RotY = mm::Math::DegToRad(CsvbData.GetFloat(i, 6));
				float RotZ = mm::Math::DegToRad(CsvbData.GetFloat(i, 7));

				Param.Offset = mm::Mat44::YawPitchRollTranslation(mm::Vec3(RotX, RotY, RotZ), mm::Vec3(PosX, PosY, PosZ) * InParams.Scale);
				Param.Scale = mm::Vec3::Zero;

				if (ModelObj)
				{
					ml::SceneAccNode NodeAcc(ModelObj->GetSceneObj());

					Param.BoneIndex = NodeAcc.GetNodeIndex(Param.BoneName);
				}

				Matrices.Add(Param.Offset);
			}
		}
	}
	else
	{
		Points.Finalize();
		Matrices.Finalize();
	}
}

fw::EffectPointPack::~EffectPointPack()
{
	Finalize();
}

void fw::EffectPointPack::Finalize()
{
	for (const fw::EffectPoint& Point : Points)
	{
		DestroyBoneFrame(Point.BoneName);
	}

	Points.Clear();
	CreateBoneFrameDelegate = nullptr;
	DestroyBoneFrameDelegate = nullptr;
	ModelObj = nullptr;
}

void fw::EffectPointPack::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < Points.GetSize(); ++i)
	{
		fw::EffectPoint& Point = Points[i];

		if (Point.bDirty)
		{
			UpdatePoint(Point, Matrices[i]);
		}
	}
}

void fw::EffectPointPack::UpdatePoint(fw::EffectPoint& InOutPoint, mm::Mat44& OutMatrix)
{
	if (not InOutPoint.BoneFrame)
	{
		return;
	}

	const fw::Transform& BoneTransform = InOutPoint.BoneFrame->GetSyncedLocalTransform();

	mm::Vec3 BoneScale = InOutPoint.BoneFrame->GetScale();
	mm::Vec3 ModelScale = mm::Vec3::One;

	if (ModelObj)
	{
		if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
		{
			ModelScale = SceneObj->GetRenderInfo(true).Transform.GetScale();
		}
	}

	mm::Mat44 BoneMatrix = mm::Mat44::RotationTranslation(BoneTransform.Rotation, BoneTransform.Position);
	mm::Quat PointRotation = mm::Quat::RotationMatrix(InOutPoint.Offset);
	mm::Quat BoneRotation = mm::Quat::RotationMatrix(BoneMatrix);
	mm::Quat Rotation = mm::Quat::Mul(PointRotation, BoneRotation);
	mm::Vec3 Position = mm::Mat44::TransformPos(BoneMatrix, mm::Mat44::GetTranslation(InOutPoint.Offset) * ModelScale * BoneScale);

	OutMatrix = mm::Mat44::RotationTranslation(Rotation, Position);
	InOutPoint.Scale = BoneScale;
}

void fw::EffectPointPack::SetDirty(bool bInDirty)
{
	for (uint32 i = 0; i < Points.GetSize(); ++i)
	{
		Points[i].bDirty = bInDirty;
	}
}

void fw::EffectPointPack::SetDirty(uint32 InIndex, bool bInDirty)
{
	if (InIndex >= Points.GetSize())
	{
		return;
	}

	Points[InIndex].bDirty = bInDirty;
}

bool fw::EffectPointPack::IsDirty(uint32 InIndex) const
{
	return Points[InIndex].bDirty;
}

fw::ReferenceFrame* fw::EffectPointPack::CreateBoneFrame(const char* InBoneName)
{
	return CreateBoneFrameDelegate(InBoneName);
}

void fw::EffectPointPack::DestroyBoneFrame(const char* InBoneName)
{
	if (DestroyBoneFrameDelegate)
	{
		DestroyBoneFrameDelegate(InBoneName);
	}
}

uint32 fw::EffectPointPack::GetCount() const
{
	return Points.GetSize();
}

uint32 fw::EffectPointPack::GetIndex(const char* InName) const
{
	if (Points.IsEmpty())
	{
		return NO_INDEX;
	}

	uint32 NameHash = mm::String::Hash(InName);

	for (uint32 i = 0; i < Points.GetSize(); ++i)
	{
		if (Points[i].NameHash == NameHash and Points[i].Name.Equals(InName))
		{
			return i;
		}
	}

	return NO_INDEX;
}

const char* fw::EffectPointPack::GetName(uint32 InIndex) const
{
	if (InIndex == NO_INDEX)
	{
		return nullptr;
	}

	if (InIndex >= Points.GetSize())
	{
		return nullptr;
	}

	return Points[InIndex].Name;
}

const char* fw::EffectPointPack::GetBoneName(uint32 InIndex) const
{
	if (InIndex == NO_INDEX)
	{
		return nullptr;
	}

	if (InIndex >= Points.GetSize())
	{
		return nullptr;
	}

	return Points[InIndex].BoneName;
}

const mm::Mat44& fw::EffectPointPack::GetOffset(uint32 InIndex) const
{
	if (InIndex == NO_INDEX)
	{
		return mm::Mat44::Identity;
	}

	if (InIndex >= Points.GetSize())
	{
		return mm::Mat44::Identity;
	}

	return Points[InIndex].Offset;
}

const mm::Mat44& fw::EffectPointPack::GetMatrix(uint32 InIndex) const
{
	if (InIndex == NO_INDEX)
	{
		return mm::Mat44::Identity;
	}

	if (InIndex >= Points.GetSize())
	{
		return mm::Mat44::Identity;
	}

	return Matrices[InIndex];
}

const mm::Vec3& fw::EffectPointPack::GetScale(uint32 InIndex) const
{
	if (InIndex == NO_INDEX)
	{
		return mm::Vec3::One;
	}

	if (InIndex >= Points.GetSize())
	{
		return mm::Vec3::One;
	}

	return Points[InIndex].Scale;
}
