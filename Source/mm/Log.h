#pragma once

#include "mm.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(Log)

void Print(const char* InCategory, uint32 InSeverity, const char* InMessage);
void Clear();
void Debug(const char* InCategory, const char* InFormat, ...);
void Info(const char* InCategory, const char* InFormat, ...);
void Warning(const char* InCategory, const char* InFormat, ...);
void Error(const char* InCategory, const char* InFormat, ...);
void Fatal(const char* InCategory, const char* InFormat, ...);

MM_NAMESPACE_END()
MM_NAMESPACE_END()
