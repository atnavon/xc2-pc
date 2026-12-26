#pragma once

#include "ui.h"

#include "ListInfoBase.h"

#include "mm/Vector.h"

MM_NAMESPACE(ui)

template <typename TType>
class ListInfo : public ui::ListInfoBase
{
public:
	explicit ListInfo(mm::MemHandle InMemHandle)
		: ui::ListInfoBase(InMemHandle)
	{
	}

	virtual void Clear() override
	{
		Contents.Clear();

		ui::ListInfoBase::Clear();
	}

	virtual void Initialize(mm::MemHandle InMemHandle, const ui::ListInfoParams& InParams)
	{
		ui::ListInfoBase::Initialize(InParams);

		if (not IsValid())
		{
			return;
		}

		Contents.Initialize(InMemHandle, mm::Math::Min(Params.PageRowSize * Params.PageColumnSize, 8));
	}

	template <typename TFunction>
	void Sort(const TFunction& InFunction)
	{
		if (not Contents.IsEmpty())
		{
			Contents.Sort(InFunction);

			bContentsChange = true;
		}
	}

	void AddContents(const TType& InItem)
	{
		Contents.Add(InItem);

		AddSize(1);

		bContentsChange = true;
	}

	void InsertContents(uint32 InIndex, const TType& InItem)
	{
		Contents.InsertAt(InIndex, InItem);

		AddSize(1);

		bContentsChange = true;
	}

	void RemoveContents(uint32 InIndex)
	{
		Contents.RemoveAt(InIndex);

		SubSize(1);

		bContentsChange = true;
	}

	TType& GetContents(uint32 InIndex)
	{
		if (InIndex >= Count)
		{
			return DefaultValue;
		}

		return Contents[InIndex];
	}

	const TType& GetContents(uint32 InIndex) const
	{
		if (InIndex >= Count)
		{
			return DefaultValue;
		}

		return Contents[InIndex];
	}

	TType& GetContents(uint32 InIndex, bool bInIndexInPage)
	{
		if (InIndex == NO_INDEX)
		{
			InIndex = GetIndex();
		}
		else if (bInIndexInPage)
		{
			InIndex = GetIndexInPage(InIndex);
		}

		return GetContents(InIndex);
	}

	const TType& GetContents(uint32 InIndex, bool bInIndexInPage) const
	{
		if (InIndex == NO_INDEX)
		{
			InIndex = GetIndex();
		}
		else if (bInIndexInPage)
		{
			InIndex = GetIndexInPage(InIndex);
		}

		return GetContents(InIndex);
	}

	TType& GetSelectContents()
	{
		return GetContents(NO_INDEX, false);
	}

	const TType& GetSelectContents() const
	{
		return GetContents(NO_INDEX, false);
	}

	bool IsValidIndex(uint32 InIndex) const
	{
		if (InIndex == NO_INDEX)
		{
			InIndex = GetIndex();
		}

		return InIndex < GetSize();
	}

	bool IsContentsChange() const
	{
		return bContentsChange;
	}

protected:
	mm::Vector<TType> Contents;
	TType DefaultValue = TType();
	bool bContentsChange = false;
};

MM_NAMESPACE_END()
