#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <uint32 TSize>
class InlineString
{
public:
	MM_NODISCARD static InlineString Concat(const char* InStr1, const char* InStr2)
	{
		InlineString Str;

		Str.Append(InStr1);
		Str.Append(InStr2);

		return Str;
	}

	MM_NODISCARD static InlineString Concat(const char* InStr1, const char* InStr2, const char* InStr3)
	{
		InlineString Str;

		Str.Append(InStr1);
		Str.Append(InStr2);
		Str.Append(InStr3);

		return Str;
	}

	MM_NODISCARD static InlineString Format(const char* InFormat, ...)
	{
		va_list Va;

		va_start(Va, InFormat);

		InlineString Str;
		int32 NewLength = vsnprintf_s(Str.Text, TSize, _TRUNCATE, InFormat, Va);

		MM_ASSERT(NewLength >= 0);

		Str.Length = NewLength;

		va_end(Va);

		return Str;
	}

	MM_NODISCARD static InlineString Replace(const char* InStr, const char* InSearchStr, const char* InReplaceStr)
	{
		uint32 StrLength = mm::String::Length(InStr);
		uint32 SearchLength = mm::String::Length(InSearchStr);

		if (not StrLength or not SearchLength or SearchLength > StrLength)
		{
			return InStr;
		}

		InlineString Str;
		uint32 Cursor = 0;

		while (Cursor <= StrLength - SearchLength)
		{
			if (not ::memcmp(InStr + Cursor, InSearchStr, SearchLength))
			{
				Str.Append(InReplaceStr);
				Cursor += SearchLength;
			}
			else
			{
				Str.Append(InStr[Cursor]);
				Cursor++;
			}
		}

		if (Cursor < StrLength)
		{
			Str.Append(InStr + Cursor);
		}

		return Str;
	}

	MM_FORCEINLINE InlineString()
	{
		Text[0] = '\0';
	}

	MM_FORCEINLINE InlineString(nullptr_t) = delete;

	MM_FORCEINLINE InlineString(const char* InStr)
		: InlineString(InStr, mm::String::Length(InStr))
	{
	}

	MM_FORCEINLINE InlineString(const char* InStr, int32 InLength)
	{
		MM_ASSERT(InStr);
		MM_ASSERT(InLength < TSize);

		Length = InLength;

		mm::String::Copy(Text, TSize, InStr, InLength);
	}

	template <uint32 TOtherLength>
	MM_FORCEINLINE InlineString(const InlineString<TOtherLength>& InStr)
		: InlineString(InStr, InStr.GetLength())
	{
	}

	MM_FORCEINLINE uint32 GetLength() const
	{
		return Length;
	}

	MM_FORCEINLINE bool IsEmpty() const
	{
		return Length == 0;
	}

	MM_FORCEINLINE void Clear()
	{
		Text[0] = '\0';
		Length = 0;
	}

	MM_FORCEINLINE void Truncate(uint32 InLength)
	{
		if (InLength >= Length)
		{
			return;
		}

		Text[InLength] = '\0';
		Length = InLength;
	}

	MM_FORCEINLINE mm::InlineString<TSize> Lower()
	{
		mm::InlineString<TSize> Str = *this;

		Str.MakeLower();

		return Str;
	}

	MM_FORCEINLINE mm::InlineString<TSize> Upper()
	{
		mm::InlineString<TSize> Str = *this;

		Str.MakeUpper();

		return Str;
	}

	MM_FORCEINLINE void MakeLower()
	{
		for (uint32 i = 0; i < Length; ++i)
		{
			Text[i] = mm::String::Lower(Text[i]);
		}
	}

	MM_FORCEINLINE void MakeUpper()
	{
		for (uint32 i = 0; i < Length; ++i)
		{
			Text[i] = mm::String::Upper(Text[i]);
		}
	}

	template <uint32 TLength>
	MM_FORCEINLINE mm::InlineString<TLength + 1> Substring(uint32 InIndex)
	{
		MM_ASSERT((InIndex + TLength) <= Length);

		return mm::InlineString<TLength + 1>(&Text[InIndex], TLength);
	}

	MM_FORCEINLINE mm::InlineString<TSize> Substring(uint32 InIndex, uint32 InLength)
	{
		MM_ASSERT((InIndex + InLength) <= Length);

		return mm::InlineString<TSize>(&Text[InIndex], InLength);
	}

	MM_FORCEINLINE void Append(char InChar)
	{
		MM_ASSERT(Length + 1 < TSize);

		Text[Length++] = InChar;
		Text[Length] = '\0';
	}

	MM_FORCEINLINE void Append(const char* InStr)
	{
		uint32 StrLength = mm::String::Length(InStr);

		MM_ASSERT(Length + StrLength < TSize);

		mm::String::Copy(Text + Length, TSize - Length, InStr, StrLength);

		Length += StrLength;
	}

	MM_FORCEINLINE void Append(const char* InStr, uint32 InLength)
	{
		mm::String::Copy(Text + Length, TSize - Length, InStr, InLength);

		Length += InLength;
		Text[Length] = '\0';
	}

	MM_FORCEINLINE void AppendFormat(const char* InFormat, ...)
	{
		va_list Va;

		va_start(Va, InFormat);

		int32 NewLength = vsprintf_s(Text + Length, TSize - Length, InFormat, Va);

		MM_ASSERT(NewLength >= 0);

		Length += NewLength;

		va_end(Va);
	}

	MM_FORCEINLINE void Insert(uint32 InIndex, char InChar)
	{
		MM_ASSERT(Length + 1 < TSize);
		MM_ASSERT(InIndex <= Length);

		if (InIndex == Length)
		{
			Append(InChar);
		}
		else
		{
			mm::Mem::Move(Text + InIndex + 1, Text + InIndex, Length - InIndex + 1);

			Text[InIndex] = InChar;
			Length++;
		}
	}

	MM_FORCEINLINE void Insert(uint32 InIndex, const char* InStr)
	{
		int32 StrLength = mm::String::Length(InStr);

		MM_ASSERT(Length + StrLength < TSize);
		MM_ASSERT(InIndex <= Length);

		if (InIndex == Length)
		{
			Append(InStr);
		}
		else
		{
			mm::Mem::Move(Text + InIndex + StrLength, Text + InIndex, Length - InIndex + 1);
			mm::Mem::Copy(Text + InIndex, InStr, StrLength);

			Length += StrLength;
		}
	}

	MM_FORCEINLINE void Remove(uint32 InIndex, uint32 InLength)
	{
		MM_ASSERT(InIndex < Length);
		MM_ASSERT(InIndex + InLength <= Length);

		memmove(Text + InIndex, Text + InIndex + InLength, Length - InIndex - InLength + 1);

		Length -= InLength;
	}

	MM_FORCEINLINE void RemoveSingle(const char* InStr)
	{
		uint32 Index = FindFront(InStr);

		if (Index != NO_INDEX)
		{
			Remove(Index, mm::String::Length(InStr));
		}
	}

	MM_FORCEINLINE bool Equals(const char* InStr) const
	{
		return mm::String::Equals(Text, InStr);
	}

	template <uint32 TOtherLength>
	MM_FORCEINLINE bool Equals(const InlineString<TOtherLength>& InStr) const
	{
		if (Length != InStr.Length)
		{
			return false;
		}

		return mm::String::Equals(Text, InStr.Text, Length);
	}

	MM_FORCEINLINE bool StartsWith(char InChar) const
	{
		return Length > 0 and Text[0] == InChar;
	}

	MM_FORCEINLINE bool StartsWith(const char* InStr) const
	{
		return mm::String::StartsWith(Text, InStr);
	}

	MM_FORCEINLINE bool EndsWith(char InChar) const
	{
		return Length > 0 and Text[Length - 1] == InChar;
	}

	MM_FORCEINLINE bool EndsWith(const char* InStr) const
	{
		return mm::String::EndsWith(Text, InStr);
	}

	MM_FORCEINLINE bool Contains(char InChar)
	{
		return mm::String::Contains(Text, InChar);
	}

	MM_FORCEINLINE bool Contains(const char* InStr)
	{
		return mm::String::Contains(Text, InStr);
	}

	MM_FORCEINLINE uint32 FindFront(char InChar) const
	{
		for (int32 i = 0; i < Length; ++i)
		{
			if (Text[i] == InChar)
			{
				return i;
			}
		}

		return -1;
	}

	MM_FORCEINLINE uint32 FindFront(const char* InStr) const
	{
		return mm::String::FindFront(Text, InStr);
	}

	MM_FORCEINLINE uint32 FindBack(char InChar) const
	{
		for (int32 i = Length - 1; i >= 0; --i)
		{
			if (Text[i] == InChar)
			{
				return i;
			}
		}

		return NO_INDEX;
	}

	MM_FORCEINLINE uint32 FindBack(const char* InStr) const
	{
		return mm::String::FindBack(Text, InStr);
	}

	void Replace(const char InSearchChar, const char InReplaceChar)
	{
		for (uint32 i = 0; i < Length; ++i)
		{
			if (Text[i] == InSearchChar)
			{
				Text[i] = InReplaceChar;
			}
		}
	}

	void Replace(const char* InSearchStr, const char* InReplaceStr)
	{
		*this = Replace(Text, InSearchStr, InReplaceStr);
	}

	void SetLength(uint32 InLength)
	{
		MM_ASSERT(InLength < TSize);

		Length = InLength;
		Text[Length] = '\0';
	}

	InlineString& operator =(const char* InStr)
	{
		int32 StrLength = mm::String::Length(InStr);

		MM_ASSERT(StrLength < TSize);

		Length = StrLength;

		mm::String::Copy(Text, TSize, InStr);

		return *this;
	}

	template <uint32 TOtherLength>
	InlineString& operator =(const InlineString<TOtherLength>& InStr)
	{
		MM_ASSERT(InStr.Length < TSize);

		Length = InStr.Length;

		mm::String::Copy(Text, TSize, InStr.Text, InStr.Length);

		return *this;
	}

	template <uint32 TOtherLength>
	bool operator <(const InlineString<TOtherLength>& InStr) const
	{
		return mm::String::Compare(Text, InStr.Text) < 0;
	}

	template <uint32 TOtherLength>
	bool operator <=(const InlineString<TOtherLength>& InStr) const
	{
		return (*this == InStr) or (*this < InStr);
	}

	template <uint32 TOtherLength>
	bool operator >(const InlineString<TOtherLength>& InStr) const
	{
		return mm::String::Compare(Text, InStr.Text) > 0;
	}

	template <uint32 TOtherLength>
	bool operator >=(const InlineString<TOtherLength>& InStr) const
	{
		return (*this == InStr) or (*this > InStr);
	}

	template <uint32 TOtherLength>
	bool operator ==(const InlineString<TOtherLength>& InStr) const
	{
		if (Length != InStr.Length)
		{
			return false;
		}

		return mm::String::Equals(Text, InStr.Text, Length);
	}

	template <uint32 TOtherLength>
	bool operator !=(const InlineString<TOtherLength>& InStr) const
	{
		return not (*this == InStr);
	}

	MM_FORCEINLINE char& operator[](uint32 InIndex)
	{
		return Text[InIndex];
	}

	MM_FORCEINLINE const char& operator[](uint32 InIndex) const
	{
		return Text[InIndex];
	}

	MM_FORCEINLINE operator const char* () const
	{
		return Text;
	}

private:
	char Text[TSize];
	uint32 Length = 0;

	template<uint32> friend class InlineString;
};

MM_FORWARD_DECL(using Str16 = InlineString<16>);
MM_FORWARD_DECL(using Str32 = InlineString<32>);
MM_FORWARD_DECL(using Str64 = InlineString<64>);
MM_FORWARD_DECL(using Str128 = InlineString<128>);
MM_FORWARD_DECL(using Str256 = InlineString<256>);
MM_FORWARD_DECL(using Str512 = InlineString<512>);

MM_NAMESPACE_END()
