#include "GfMenuTagHomuriName.h"

#include "GfBdat_MSG_cmm_homuri_name_ms.h"
#include "GfDataBlade.h"

#include "bdat/Sheet.h"

#include "mm/InlineVector.h"
#include "mm/Pair.h"

const char* GfMenuTagHomuriName::GetTag() const
{
	return "ML:HomuriName";
}

const char* GfMenuTagHomuriName::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	if (not cmm_homuri_name_ms)
	{
		return nullptr;
	}

	return cmm_homuri_name_ms_name(cmm_homuri_name_ms->GetFirstRowId() + (GfDataBlade::IsPneumaNameHikari() ? 1 : 0));
}
