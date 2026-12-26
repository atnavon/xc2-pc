#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

enum StrType : uint8
{
	StrType_None,
	StrType_Bdat,
	StrType_Reference,
	StrType_Managed,
};

class Str
{
public:
	static const ui::Str& Null();

	Str();
	explicit Str(const char* InText, bool bInManaged, uint16 InTag = 0);
	explicit Str(const bdat::Sheet* InSheet, uint32 InRowId, uint16 InTag = 0);
	explicit Str(const ui::Str& InOther);
	explicit Str(ui::Str&& InOther);
	~Str();
	void InitializeManaged(const char* InValue);
	void InitializeReference(const char* InValue);
	void InitializeBdat(const bdat::Sheet* InSheet, uint32 InRowId);
	void DeepCopy(const ui::Str& InOther);
	void Finalize();
	void SetTag(uint16 InTag);
	bool Equals(const ui::Str& InOther) const;
	bool IsValid() const;
	const char* GetStr(const char* InDefaultValue = nullptr) const;
	uint32 GetLength() const;
	uint16 GetStyle() const;
	uint16 GetTag() const;
	uint32 GetBdatId() const;
	ui::Str& operator =(const ui::Str& InOther);
	ui::Str& operator =(ui::Str&& InOther);
	explicit operator bool() const;

private:
	ui::StrType Type = ui::StrType_None;
	uint16 Tag = 0;
	union
	{
		struct
		{
			uint32 FileHandle;
			uint32 TextId;
		} Bdat;
		struct
		{
			const char* Str;
		} Reference;
		struct
		{
			char* Buffer;
			uint32 BufferSize;
		} Managed;
	};
};

MM_NAMESPACE_END()
