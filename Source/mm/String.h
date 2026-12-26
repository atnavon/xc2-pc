#pragma once

#include "mm.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(String)

uint32 Hash(const char* InStr1);
uint32 Length(const char* InStr1);
const char* NullIfEmpty(const char* InStr);
bool IsNullOrEmpty(const char* InStr);
bool IsEmpty(const char* InStr);
bool Equals(const char* InStr1, const char* InStr2, bool bNoCase = false);
bool Equals(const char* InStr1, const char* InStr2, uint32 Length, bool bNoCase = false);
int32 Compare(const char* InStr1, const char* InStr2, bool bNoCase = false);
int32 Compare(const char* InStr1, const char* InStr2, uint32 Length, bool bNoCase = false);
bool StartsWith(const char* InStr1, const char* InStr2);
bool StartsWith(const char* InStr, const char InChar);
bool EndsWith(const char* InStr1, const char* InStr2);
bool EndsWith(const char* InStr, const char InChar);
bool Contains(const char* InStr, const char* InFindStr);
bool Contains(const char* InStr, char InFindChar);
uint32 FindFront(const char* InStr, const char* InFindStr);
uint32 FindFront(const char* InStr, char InFindChar);
uint32 FindBack(const char* InStr, const char* InFindStr);
uint32 FindBack(const char* InStr, char InFindChar);
char Lower(char InChar);
char Upper(char InChar);
void Copy(char* InDstStr, uint32 InDstLen, const char* InSrcStr);
void Copy(char* InDstStr, uint32 InDstLen, const char* InSrcStr, uint32 InSrcLen);
int32 ToInt(const char* InStr);
float ToFloat(const char* InStr);

MM_NAMESPACE_END()
MM_NAMESPACE_END()
