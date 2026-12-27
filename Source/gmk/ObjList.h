#pragma once

#include "gmk.h"

#include "AccManager.h"
#include "Binary.h"
#include "GameObjListener.h"
#include "IObjList.h"
#include "Obj.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"
#include "fw/CommonResource.h"

#include "mm/Function.h"
#include "mm/Vector.h"

MM_NAMESPACE(gmk)

template <typename TObjType, uint32 TBlockMagic, uint32 TBlockVersion>
class ObjList : public gmk::IObjList
{
public:
	explicit ObjList(uint32 InFrameUpdateCount)
	{
		FrameUpdateCount = InFrameUpdateCount;

		gmk::GameObjListener::CreateInstance();
	}

	virtual ~ObjList() override
	{
		ObjList::Dispose();

		gmk::GameObjListener::DisposeInstance();
	}

	virtual void Create(const gmk::ListParams& InParams) override
	{
		Dispose();

		Params = InParams;
		Resource = fw::CommonResource::Request(InParams.MemHandle, InParams.ResourcePath, ml::FILE_PRIO_DEFAULT - 1);
		UpdateFunc = &ObjList::SeqWaitResourceLoaded;

		if (not InParams.SheetName.IsEmpty())
		{
			Sheet = fw::BdatManager::GetSheet(InParams.SheetName);

			if (not Sheet)
			{
				Dispose();
			}
		}
	}

	virtual void Dispose() override
	{
		if (gmk::AccManager* AccManager = gmk::AccManager::GetPtr())
		{
			AccManager->Invalidate(this);
		}

		UpdateFunc = nullptr;

		DisposeObjs();

		mm::SafeRelease(Resource);

		Params = gmk::ListParams();
	}

	virtual void Update(float InDeltaTime) override
	{
		UpdateFunc.TryInvoke(this, InDeltaTime);
	}

	virtual void UpdateImmediate() override
	{
		uint32 PrevFrameUpdateCount = FrameUpdateCount;
		uint32 PrevUpdateRountRobinIndex = UpdateIndex;

		FrameUpdateCount = GetObjCount();
		UpdateIndex = 0;

		Update(0.0f);

		FrameUpdateCount = PrevFrameUpdateCount;
		UpdateIndex = PrevUpdateRountRobinIndex;
	}

	virtual void CreateObjs(void* InBinData) override
	{
		if (not InBinData)
		{
			return;
		}

		gmk::bin::BlockHeader* BinHeader = mm::Cast<gmk::bin::BlockHeader>(InBinData);

		if (BinHeader->Magic != 'BLVL' or BinHeader->Version != 3)
		{
			Dispose();

			return;
		}

		uint32 Cursor = sizeof(gmk::bin::BlockHeader);

		while (Cursor < BinHeader->Size)
		{
			gmk::bin::BlockHeader* BlockHeader = mm::Mem::Offset<gmk::bin::BlockHeader>(InBinData, Cursor);

			switch (BlockHeader->Magic)
			{
				case 'OFNI':
				{
					BinInfoHeader = BlockHeader;

					if (BlockHeader->Version != 4)
					{
						Dispose();

						return;
					}

					BinInfos = mm::Mem::Offset<gmk::bin::Info>(BlockHeader, sizeof(gmk::bin::BlockHeader));

					break;
				}
				case 'MRFX':
				{
					BinTransformHeader = BlockHeader;

					if (BlockHeader->Version != 2)
					{
						Dispose();

						return;
					}

					BinTransforms = mm::Mem::Offset<gmk::bin::Transform>(BlockHeader, sizeof(gmk::bin::BlockHeader));

					break;
				}
				case 'GRTS':
				{
					BinStringData = mm::Mem::Offset<char>(BlockHeader, sizeof(gmk::bin::BlockHeader));

					break;
				}
				case TBlockMagic:
				{
					BinObjsHeader = BlockHeader;

					if (BlockHeader->Version != TBlockVersion)
					{
						Dispose();

						return;
					}

					BinObjs = mm::Mem::Offset(BlockHeader, sizeof(gmk::bin::BlockHeader));

					break;
				}
			}

			Cursor += BlockHeader->Size;
		}

		if (not BinObjsHeader)
		{
			Dispose();

			return;
		}

		if (BinStringData)
		{
			if (not (BinHeader->Stride & 0x1))
			{
				BinHeader->Stride |= 0x1;

				if (BinInfos)
				{
					for (uint32 i = 0; i < BinInfoHeader->Count; ++i)
					{
						BinInfos[i].Name = mm::Mem::Offset<char>(BinStringData, uint64(BinInfos[i].Name));
					}
				}

				for (uint32 i = 0; i < GetStringOffsetCount(); ++i)
				{
					uint32 Offset = GetStringOffset(i);

					for (uint32 j = 0; j < BinObjsHeader->Count; ++j)
					{
						const char** StringPtr = mm::Mem::OffsetStride<const char*>(BinObjs, Offset, BinObjsHeader->Stride, j);

						*StringPtr = mm::Mem::Offset<char>(BinStringData, uint64(*StringPtr));
					}
				}
			}
		}

		BinRootHeader = BinHeader;

		Objs.Initialize(fw::Mem_Proc);
		Objs.Resize(BinObjsHeader->Count);

		const bdat::Property* NameProperty = Sheet ? Sheet->GetProperty("name") : nullptr;

		for (uint32 i = 0; i < BinObjsHeader->Count; ++i)
		{
			TObjType& Obj = Objs[i];

			gmk::ObjBaseParams ObjBaseParams;

			ObjBaseParams.List = this;
			ObjBaseParams.Index = i;

			if (not (BinObjsHeader->Flags & gmk::bin::BlockFlag_NoData))
			{
				ObjBaseParams.BinInfo = &BinInfos[BinObjsHeader->FirstInfoIndex + i];
				ObjBaseParams.BinTransform = &BinTransforms[ObjBaseParams.BinInfo->TransformIndex];
			}

			Obj.CreateBase(ObjBaseParams);

			gmk::ObjParams ObjParams;

			ObjParams.Version = BinObjsHeader->Version;
			ObjParams.BinData = mm::Mem::Stride(BinObjs, BinObjsHeader->Stride, i);

			if (not (BinObjsHeader->Flags & gmk::bin::BlockFlag_NoData))
			{
				if (not Params.SheetName.IsEmpty())
				{
					if (const char* ObjName = mm::String::NullIfEmpty(Obj.GetName()))
					{
						for (uint32 IterBdatId : Sheet)
						{
							if (const char* Name = Sheet->GetStringCheck(NameProperty, IterBdatId))
							{
								if (mm::String::Equals(Name, ObjName))
								{
									ObjParams.Id = IterBdatId;
								}
							}
						}
					}
				}
			}

			Obj.Create(ObjParams);
		}
	}

	virtual void DisposeObjs() override
	{
		Objs.Finalize();
		BinStringData = nullptr;
		BinObjs = nullptr;
		BinObjsHeader = nullptr;
		BinInfos = nullptr;
		BinInfoHeader = nullptr;
		BinTransforms = nullptr;
		BinTransformHeader = nullptr;
		BinRootHeader = nullptr;
	}

	virtual void SetFrameUpdateCount(uint32 InCount) override
	{
		FrameUpdateCount = InCount;
	}

	virtual void OnResetUpdateIndex() override
	{
	}

	virtual gmk::Type GetType() const override
	{
		return TObjType::StaticType;
	}

	virtual const gmk::ListParams& GetParams() const override
	{
		return Params;
	}

	virtual const bdat::Sheet* GetSheet() const override
	{
		return Sheet;
	}

	virtual uint32 GetFrameUpdateCount() const override
	{
		return FrameUpdateCount;
	}

	virtual uint32 GetObjCount() const override
	{
		return Objs.GetSize();
	}

	virtual TObjType* GetObj(uint32 InIndex) override
	{
		return &Objs[InIndex];
	}

	virtual bool IsValid() const override
	{
		if (not BinRootHeader)
		{
			return false;
		}

		if (not Params.SheetName.IsEmpty() and not Sheet)
		{
			return false;
		}

		if (not BinObjsHeader)
		{
			return false;
		}

		if (BinObjsHeader->Magic != TBlockMagic)
		{
			return false;
		}

		return true;
	}

	virtual bool IsEmpty() const override
	{
		return not Params.MemHandle or Params.ResourcePath.IsEmpty();
	}

	virtual uint32 GetStringOffsetCount() const
	{
		return 0;
	}

	virtual uint32 GetStringOffset(uint32 InIndex) const
	{
		return NO_INDEX;
	}

	void SeqWaitResourceLoaded(float InDeltaTime)
	{
		if (Resource->IsLoaded())
		{
			if (void* BinData = Resource->GetAssetData())
			{
				CreateObjs(BinData);

				UpdateFunc = &ObjList::SeqUpdate;
			}
			else
			{
				Dispose();
			}
		}
	}

	void SeqUpdate(float InDeltaTime)
	{
		if (not IsValid())
		{
			return;
		}

		if (not FrameUpdateCount)
		{
			return;
		}

		if (Objs.IsEmpty())
		{
			return;
		}

		if (UpdateIndex >= Objs.GetSize())
		{
			UpdateIndex = 0;

			OnResetUpdateIndex();
		}

		uint32 UpdateCount = mm::Math::Min(FrameUpdateCount, Objs.GetSize());
		float AdjustedDeltaTime = InDeltaTime * mm::Math::DivRoundUp(Objs.GetSize(), UpdateCount);

		for (uint32 i = 0; i < UpdateCount; ++i)
		{
			Objs[UpdateIndex].Update(AdjustedDeltaTime);

			UpdateIndex++;

			if (UpdateIndex >= Objs.GetSize())
			{
				UpdateIndex = 0;

				OnResetUpdateIndex();

				break;
			}
		}
	}

protected:
	gmk::ListParams Params;
	const bdat::Sheet* Sheet = nullptr;
	fw::CommonResource* Resource = nullptr;
	gmk::bin::BlockHeader* BinRootHeader = nullptr;
	gmk::bin::BlockHeader* BinTransformHeader = nullptr;
	gmk::bin::Transform* BinTransforms = nullptr;
	gmk::bin::BlockHeader* BinInfoHeader = nullptr;
	gmk::bin::Info* BinInfos = nullptr;
	gmk::bin::BlockHeader* BinObjsHeader = nullptr;
	void* BinObjs = nullptr;
	const char* BinStringData = nullptr;
	mm::MemberFunction<void(ObjList::*)(float)> UpdateFunc;
	mm::Vector<TObjType> Objs;
	uint32 FrameUpdateCount = 0;
	uint32 UpdateIndex = 0;
};

MM_NAMESPACE_END()
