#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

enum LanguageType : uint32
{
	LanguageType_JP,
	LanguageType_GB,
	LanguageType_FR,
	LanguageType_DE,
	LanguageType_IT,
	LanguageType_ES,
	LanguageType_CN,
	LanguageType_KO,
	LanguageType_NL,
	LanguageType_PT,
	LanguageType_RU,
	LanguageType_TW,
	LanguageType_US,
	LanguageType_COUNT,
};

class Language : public mm::NoInstance
{
public:
	static void Initialize(fw::LanguageType InTextLanguage);
	static void SetTextLanguage(fw::LanguageType InLanguage);
	static void SetVoiceLanguage(fw::LanguageType InLanguage);
	static fw::LanguageType GetDefaultTextLanguage();
	static fw::LanguageType GetTextLanguage();
	static fw::LanguageType GetVoiceLanguage();
	static const char* GetTextFolder();
	static const char* GetTextFolder(fw::LanguageType InLanguage);
	static const char* GetVoiceFolder();
	static bool IsSupportTextLanguage(fw::LanguageType InLanguage);

private:
	static inline fw::LanguageType TextLanguage;
	static inline fw::LanguageType VoiceLanguage;
};

MM_NAMESPACE_END()
