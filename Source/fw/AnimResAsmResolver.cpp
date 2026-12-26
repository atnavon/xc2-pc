#include "AnimResAsmResolver.h"

#include "anm/Binding.h"
#include "anm/Factory.h"
#include "anm/MirrorMapper.h"
#include "anm/ResAsmStateArray.h"
#include "anm/RetargetMapper.h"
#include "anm/Skeleton.h"

#include "mm/InlineString.h"

fw::AnimResAsmResolver::AnimResAsmResolver(mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;
	PackFiles.Initialize(InMemHandle);
}

fw::AnimResAsmResolver::~AnimResAsmResolver()
{
	mm::Release(RetargetMapper);
	mm::Release(MirrorMapper);
}

anm::Binding* fw::AnimResAsmResolver::ImportBinding(const char* InFileName, uint32 InPackIndex)
{
	if (not InFileName)
	{
		return nullptr;
	}

	if (InPackIndex >= PackFiles.GetSize())
	{
		return nullptr;
	}

	if (not PackFiles[InPackIndex].IsValid())
	{
		return nullptr;
	}

	const void* BinData = PackFiles[InPackIndex].GetFileAddress(InFileName);

	if (not BinData)
	{
		return nullptr;
	}

	return anm::Binding::Import(BinData);
}

anm::Skeleton* fw::AnimResAsmResolver::GetSkeleton()
{
	return Skeleton;
}

anm::RetargetMapper* fw::AnimResAsmResolver::GetRetargetMapper()
{
	return RetargetMapper;
}

anm::MirrorMapper* fw::AnimResAsmResolver::GetMirrorMapper()
{
	return MirrorMapper;
}

void fw::AnimResAsmResolver::ResolvePackFiles(anm::ResAsmStateArray* InResStateArray, uint32 InPackFileCount, arc::ArcData* InPackFiles)
{
	const mm::BinaryArray<const char*>& PackFilePaths = InResStateArray->GetPackFilePaths();

	PackFiles.Resize(PackFilePaths.GetSize());

	for (uint32 i = 0; i < InPackFileCount; ++i)
	{
		const arc::ArcData& PackFile = InPackFiles[i];

		if (not PackFile.IsValid())
		{
			continue;
		}

		uint32 Index = PackFilePaths.IndexOfWhere([PackPath = PackFile.GetPath()](const char* IterStr)
		{
			return mm::String::Equals(IterStr, PackPath);
		});

		if (Index != NO_INDEX)
		{
			PackFiles[Index] = PackFile;
		}
	}
}

void fw::AnimResAsmResolver::BindSkeleton(anm::Skeleton* InSkeleton, anm::Skeleton* InRetargetSkeleton)
{
	Skeleton = InSkeleton;

	mm::Vector<uint16> MirrorBoneTable;

	MirrorBoneTable.Initialize(MemHandle, InSkeleton->GetBoneCount());
	MirrorBoneTable.Resize(InSkeleton->GetBoneCount());

	for (uint32 i = 0; i < InSkeleton->GetBoneCount(); ++i)
	{
		const anm::SkeletonBone& Bone = InSkeleton->GetBones()[i];
		uint16 MirrorBoneIndex;

		if (mm::String::StartsWith(Bone.Name, "DJ_"))
		{
			MirrorBoneIndex = NO_INDEX;
		}
		else if (mm::String::StartsWith(Bone.Name, "EX_") and not mm::String::Equals(Bone.Name, "EX_ride"))
		{
			MirrorBoneIndex = NO_INDEX;
		}
		else if (Bone.Flags & anm::SkeletonBoneFlag_NoMirror)
		{
			MirrorBoneIndex = NO_INDEX;
		}
		else
		{
			mm::Str64 MirrorBoneName = Bone.Name;
			uint32 LeftIndex = MirrorBoneName.FindFront("_L");
			uint32 RightIndex = MirrorBoneName.FindFront("_R");

			if (LeftIndex != NO_INDEX)
			{
				MirrorBoneName.Remove(LeftIndex, 2);
				MirrorBoneName.Insert(LeftIndex, "_R");
			}

			if (RightIndex != NO_INDEX)
			{
				MirrorBoneName.Remove(RightIndex, 2);
				MirrorBoneName.Insert(RightIndex, "_L");
			}

			MirrorBoneIndex = i;

			for (uint32 j = 0; j < InSkeleton->GetBoneCount(); ++j)
			{
				if (MirrorBoneName.Equals(InSkeleton->GetBones()[j].Name))
				{
					MirrorBoneIndex = j;

					break;
				}
			}
		}

		MirrorBoneTable[i] = MirrorBoneIndex;
	}

	MirrorMapper = anm::Factory::CreateMirrorMapper(InSkeleton, MirrorBoneTable.GetData(), MemHandle);

	if (InRetargetSkeleton)
	{
		RetargetMapper = anm::Factory::CreateRetargetMapper(InRetargetSkeleton, InSkeleton, MemHandle);
	}
}
