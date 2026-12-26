#include "Str.h"

#include "TextManager.h"

const ui::Str& ui::Str::Null()
{
	static ui::Str NullStr;

	return NullStr;
}

ui::Str::Str()
{
}

ui::Str::Str(const char* InText, bool bInManaged, uint16 InTag)
{
	if (not InText)
	{
		return;
	}

	if (bInManaged)
	{
		InitializeManaged(InText);
	}
	else
	{
		InitializeReference(InText);
	}

	Tag = InTag;
}

ui::Str::Str(const bdat::Sheet* InSheet, uint32 InRowId, uint16 InTag)
{
	InitializeBdat(InSheet, InRowId);

	Tag = InTag;
}

ui::Str::Str(const ui::Str& InOther)
{
	if (InOther.Type == ui::StrType_Bdat)
	{
		Type = ui::StrType_Bdat;
		Bdat = InOther.Bdat;

		ui::TextManager::Get().AddRefTextFile(Bdat.FileHandle);
	}
	else if (InOther.Type == ui::StrType_Reference)
	{
		InitializeReference(InOther.Reference.Str);
	}
	else if (InOther.Type == ui::StrType_Managed)
	{
		InitializeManaged(InOther.Managed.Buffer);
	}

	Tag = InOther.Tag;
}

ui::Str::Str(ui::Str&& InOther)
{
	Type = InOther.Type;

	switch (InOther.Type)
	{
		case ui::StrType_Bdat:
		{
			Bdat = InOther.Bdat;

			InOther.Bdat.FileHandle = 0;
			InOther.Bdat.TextId = 0;

			break;
		}
		case ui::StrType_Reference:
		{
			Reference = InOther.Reference;

			InOther.Reference.Str = nullptr;

			break;
		}
		case ui::StrType_Managed:
		{
			Managed = InOther.Managed;

			InOther.Managed.Buffer = nullptr;
			InOther.Managed.BufferSize = 0;

			break;
		}
	}

	Tag = InOther.Tag;

	InOther.Type = ui::StrType_None;
	InOther.Tag = 0;
}

ui::Str::~Str()
{
	Finalize();
}

void ui::Str::InitializeManaged(const char* InValue)
{
	if (not InValue)
	{
		Finalize();

		return;
	}

	uint32 Length = mm::String::Length(InValue);

	if (not Length)
	{
		Finalize();

		return;
	}

	if (Type != ui::StrType_Managed or Managed.BufferSize < Length + 1)
	{
		Finalize();

		Type = ui::StrType_Managed;
		Managed.BufferSize = mm::Math::AlignUp(Length + 1, 64);
		Managed.Buffer = mm::MallocN<char>(MM_TAG_ALLOC(ui::Mem_Proc), Managed.BufferSize);
	}

	mm::String::Copy(Managed.Buffer, Managed.BufferSize, InValue, Length);
}

void ui::Str::InitializeReference(const char* InValue)
{
	Finalize();

	Type = ui::StrType_Reference;
	Reference.Str = InValue;
}

void ui::Str::InitializeBdat(const bdat::Sheet* InSheet, uint32 InRowId)
{
	Finalize();

	if (InSheet and InRowId)
	{
		Type = ui::StrType_Bdat;
		Bdat.FileHandle = ui::TextManager::Get().RegisterTextFile(InSheet);
		Bdat.TextId = InRowId;
	}
	else
	{
		Type = ui::StrType_None;
	}
}

void ui::Str::DeepCopy(const ui::Str& InOther)
{
	if (InOther.IsValid())
	{
		InitializeManaged(InOther.GetStr());
	}
	else
	{
		Finalize();
	}
}

void ui::Str::Finalize()
{
	if (Type == ui::StrType_Bdat)
	{
		ui::TextManager::Get().ReleaseTextFile(Bdat.FileHandle);

		Bdat.FileHandle = 0;
		Bdat.TextId = 0;
	}
	else if (Type == ui::StrType_Reference)
	{
		Reference.Str = nullptr;
	}
	else if (Type == ui::StrType_Managed)
	{
		mm::SafeFree(ui::Mem_Proc, Managed.Buffer);

		Managed.BufferSize = 0;
	}

	Type = ui::StrType_None;
}

void ui::Str::SetTag(uint16 InTag)
{
	Tag = InTag;
}

bool ui::Str::Equals(const ui::Str& InOther) const
{
	if (not IsValid())
	{
		return false;
	}

	if (not InOther.IsValid())
	{
		return false;
	}

	if (Type == ui::StrType_Bdat and InOther.Type == ui::StrType_Bdat)
	{
		return Bdat.FileHandle == InOther.Bdat.FileHandle and Bdat.TextId == InOther.Bdat.TextId and Tag == InOther.Tag;
	}
	else
	{
		if (Type == ui::StrType_Reference and InOther.Type == ui::StrType_Reference)
		{
			if (Reference.Str == InOther.Reference.Str)
			{
				return true;
			}
		}

		return mm::String::Equals(GetStr(), InOther.GetStr());
	}
}

bool ui::Str::IsValid() const
{
	switch (Type)
	{
		case ui::StrType_Bdat:
			return Bdat.FileHandle and Bdat.TextId;
		case ui::StrType_Reference:
			return Reference.Str;
		case ui::StrType_Managed:
			return Managed.Buffer and Managed.BufferSize;
	}

	return false;
}

const char* ui::Str::GetStr(const char* InDefaultValue) const
{
	if (not IsValid())
	{
		return InDefaultValue;
	}

	if (Type == ui::StrType_Bdat)
	{
		return ui::TextManager::Get().GetText(Bdat.FileHandle, Bdat.TextId);
	}
	else if (Type == ui::StrType_Reference)
	{
		return Reference.Str;
	}
	else if (Type == ui::StrType_Managed)
	{
		return Managed.Buffer;
	}

	return InDefaultValue;
}

uint32 ui::Str::GetLength() const
{
	if (const char* Str = GetStr())
	{
		return mm::String::Length(Str);
	}

	return 0;
}

uint16 ui::Str::GetStyle() const
{
	if (Type == ui::StrType_Bdat and IsValid())
	{
		return ui::TextManager::Get().GetStyle(Bdat.FileHandle, Bdat.TextId);
	}

	return 0;
}

uint16 ui::Str::GetTag() const
{
	return Tag;
}

uint32 ui::Str::GetBdatId() const
{
	if (Type == ui::StrType_Bdat)
	{
		return Bdat.TextId;
	}
	else
	{
		return 0;
	}
}

ui::Str& ui::Str::operator=(const ui::Str& InOther)
{
	if (this == &InOther)
	{
		return *this;
	}

	Finalize();

	if (InOther.Type == ui::StrType_Bdat)
	{
		Type = ui::StrType_Bdat;
		Bdat = InOther.Bdat;

		ui::TextManager::Get().AddRefTextFile(Bdat.FileHandle);
	}
	else if (InOther.Type == ui::StrType_Reference)
	{
		InitializeReference(InOther.Reference.Str);
	}
	else if (InOther.Type == ui::StrType_Managed)
	{
		InitializeManaged(InOther.Managed.Buffer);
	}

	Tag = InOther.Tag;

	return *this;
}

ui::Str& ui::Str::operator=(ui::Str&& InOther)
{
	if (this == &InOther)
	{
		return *this;
	}

	Finalize();

	Type = InOther.Type;

	switch (InOther.Type)
	{
		case ui::StrType_Bdat:
		{
			Bdat = InOther.Bdat;

			InOther.Bdat.FileHandle = 0;
			InOther.Bdat.TextId = 0;

			break;
		}
		case ui::StrType_Reference:
		{
			Reference = InOther.Reference;

			InOther.Reference.Str = nullptr;

			break;
		}
		case ui::StrType_Managed:
		{
			Managed = InOther.Managed;

			InOther.Managed.Buffer = nullptr;
			InOther.Managed.BufferSize = 0;

			break;
		}
	}

	Tag = InOther.Tag;

	InOther.Type = ui::StrType_None;
	InOther.Tag = 0;

	return *this;
}

ui::Str::operator bool() const
{
	return IsValid();
}
