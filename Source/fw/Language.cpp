#include "Language.h"

#include "ml/DeviceFile.h"

#include "mm/InlineString.h"

void fw::Language::Initialize(fw::LanguageType InTextLanguage)
{
	SetTextLanguage(InTextLanguage);

	switch (TextLanguage)
	{
		case fw::LanguageType_JP:
		case fw::LanguageType_CN:
		case fw::LanguageType_KO:
		case fw::LanguageType_TW:
			VoiceLanguage = fw::LanguageType_JP;
			break;
		default:
			VoiceLanguage = fw::LanguageType_GB;
			break;
	}
}

void fw::Language::SetTextLanguage(fw::LanguageType InLanguage)
{
	TextLanguage = IsSupportTextLanguage(InLanguage) ? InLanguage : GetDefaultTextLanguage();
}

void fw::Language::SetVoiceLanguage(fw::LanguageType InLanguage)
{
	VoiceLanguage = InLanguage;
}

fw::LanguageType fw::Language::GetDefaultTextLanguage()
{
	return ml::DeviceFile::CheckSync("bdat/jp.bin") ? fw::LanguageType_JP : fw::LanguageType_US;
}

fw::LanguageType fw::Language::GetTextLanguage()
{
	return TextLanguage;
}

fw::LanguageType fw::Language::GetVoiceLanguage()
{
	return VoiceLanguage;
}

const char* fw::Language::GetTextFolder()
{
	return GetTextFolder(TextLanguage);
}

const char* fw::Language::GetTextFolder(fw::LanguageType InLanguage)
{
	switch (InLanguage)
	{
		case fw::LanguageType_JP:
			return "jp";
		case fw::LanguageType_GB:
		case fw::LanguageType_US:
			return "gb";
		case fw::LanguageType_FR:
			return "fr";
		case fw::LanguageType_DE:
			return "ge";
		case fw::LanguageType_IT:
			return "it";
		case fw::LanguageType_ES:
			return "sp";
		case fw::LanguageType_CN:
			return "cn";
		case fw::LanguageType_KO:
			return "ko";
		case fw::LanguageType_NL:
			return "nl";
		case fw::LanguageType_PT:
			return "pt";
		case fw::LanguageType_RU:
			return "ru";
		case fw::LanguageType_TW:
			return "tw";
	}

	MM_UNREACHABLE();
}

const char* fw::Language::GetVoiceFolder()
{
	switch (VoiceLanguage)
	{
		case fw::LanguageType_JP:
			return "jp";
		case fw::LanguageType_GB:
			return "us";
		case fw::LanguageType_FR:
			return "us";
		case fw::LanguageType_DE:
			return "us";
		case fw::LanguageType_IT:
			return "us";
		case fw::LanguageType_ES:
			return "us";
		case fw::LanguageType_CN:
			return "jp";
		case fw::LanguageType_KO:
			return "jp";
		case fw::LanguageType_NL:
			return "us";
		case fw::LanguageType_PT:
			return "us";
		case fw::LanguageType_RU:
			return "us";
		case fw::LanguageType_TW:
			return "jp";
		case fw::LanguageType_US:
			return "us";
	}

	MM_UNREACHABLE();
}

bool fw::Language::IsSupportTextLanguage(fw::LanguageType InLanguage)
{
	return ml::DeviceFile::CheckSync(mm::Str64::Format("bdat/%s/common_ms.bdat", GetTextFolder(InLanguage)));
}
