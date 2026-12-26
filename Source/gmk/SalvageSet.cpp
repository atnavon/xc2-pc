#include "SalvageSet.h"

#include "ListEnemy.h"
#include "ListFormNpc.h"
#include "ListFormPc.h"
#include "ListSalvageLocator.h"
#include "Manager.h"

#include "gf/GfBdat_RSC_GmkSetList.h"

gmk::SalvageSet::SalvageSet()
{
}

gmk::SalvageSet::~SalvageSet()
{
}

void gmk::SalvageSet::CreateLists(uint32 InId)
{
	DisposeLists();

	const char* SalvageFileName = RSC_GmkSetList_salvage(InId);

	if (mm::String::IsNullOrEmpty(SalvageFileName))
	{
		return;
	}

	Lists[gmk::Type_Enemy] = mm::New<gmk::ListEnemy>(MM_TAG_ALLOC(fw::Mem_Proc), 0);
	Lists[gmk::Type_FormPc] = mm::New<gmk::ListFormPc>(MM_TAG_ALLOC(fw::Mem_Proc), 0);
	Lists[gmk::Type_FormNpc] = mm::New<gmk::ListFormNpc>(MM_TAG_ALLOC(fw::Mem_Proc), 0);
	Lists[gmk::Type_SalvageLocator] = mm::New<gmk::ListSalvageLocator>(MM_TAG_ALLOC(fw::Mem_Proc), 0);

	for (uint32 i = 0; i < gmk::Type_COUNT; ++i)
	{
		if (Lists[i])
		{
			gmk::ListParams ListParams;

			ListParams.MemHandle = Params.MemHandle;
			ListParams.Set = this;
			ListParams.ResourcePath.Append("gmk/");
			ListParams.ResourcePath.Append(SalvageFileName);
			ListParams.ResourcePath.Append(".lvb");

			if (const char* SheetName = gmk::Manager::Get().GetSheetNameByType(InId, (gmk::Type)i))
			{
				ListParams.SheetName = SheetName;
			}

			Lists[i]->Create(ListParams);
		}
	}
}
