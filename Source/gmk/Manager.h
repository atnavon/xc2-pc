#pragma once

#include "gmk.h"

#include "ActiveList.h"
#include "AntiBladeAreaManager.h"
#include "Bdat.h"
#include "BgmManager.h"
#include "Common.h"
#include "IObjList.h"
#include "LandmarkManager.h"
#include "ObjEvent.h"
#include "ObjPrecious.h"
#include "ObjSe.h"
#include "ObjSeLine.h"
#include "ObjTutorial.h"
#include "PhantomManager.h"
#include "Set.h"
#include "SquadManager.h"

#include "mm/Function.h"
#include "mm/InlineString.h"
#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(gmk)

struct ManagerParams
{
	mm::MemHandle BdatMemHandle;
	mm::Str32 BdatPath;
	uint32 SetCapacity = 1;
};

class Manager : public mm::PtrSingleton<gmk::Manager>
{
public:
	Manager();
	virtual ~Manager() override;
	void Create(const gmk::ManagerParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	bool UpdateImmediate();
	void CreateSet(mm::MemHandle InMemHandle, uint32 InId);
	void DisposeSet(uint32 InId);
	void SeqWaitBdatValid(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);
	gmk::Obj* FindObjByIndex(uint32 InSetId, gmk::Type InType, uint32 InIndex);
	gmk::Obj* FindObjByIndex(gmk::Type InType, uint32 InIndex);
	gmk::Obj* FindObjById(uint32 InSetId, gmk::Type InType, uint32 InId);
	gmk::Obj* FindObjById(gmk::Type InType, uint32 InId);
	uint32 FindSetIdByMapId(uint32 InMapId) const;
	uint32 FindSetIdByObjId(gmk::Type InType, uint32 InId) const;
	gmk::InterestPosType GetInterestPosType() const;
	uint32 GetSetCount() const;
	gmk::Set* GetSet(uint32 InIndex) const;
	gmk::Set* FindSetById(uint32 InSetId) const;
	uint32 GetSetMapId(uint32 InSetId) const;
	bool IsObjInSet(uint32 InSetId, gmk::Type InType, uint32 InId) const;
	const char* GetFileNameByType(uint32 InSetId, gmk::Type InType) const;
	const char* GetSheetNameByType(uint32 InSetId, gmk::Type InType) const;
	bool IsValid() const;
	bool IsValidView() const;
	bool IsSetsReady() const;

	template <C_Invocable<bool, gmk::Obj*> TFunction>
	bool TraverseObj(gmk::Type InType, const TFunction& InFunction)
	{
		if (not IsSetsReady())
		{
			return false;
		}

		for (gmk::Set* Set : Sets)
		{
			if (Set)
			{
				if (Set->TraverseObj(InType, InFunction))
				{
					return true;
				}
			}
		}

		return false;
	}

	template <typename TObjType, C_Invocable<bool, TObjType*> TFunction>
	bool TraverseObj(const TFunction& InFunction)
	{
		if (not IsSetsReady())
		{
			return false;
		}

		for (gmk::Set* Set : Sets)
		{
			if (Set)
			{
				if (Set->TraverseObj<TObjType>(InFunction))
				{
					return true;
				}
			}
		}

		return false;
	}

	template <C_Invocable<void, GfObjHandle> TFunction>
	void TraverseGameObjHandle(gmk::Type InType, const TFunction& InCallback)
	{
		for (gmk::Set* Set : Sets)
		{
			if (Set)
			{
				Set->TraverseGameObjHandle(InType, InCallback);
			}
		}
	}

private:
	gmk::ManagerParams Params;
	gmk::InterestPosType InterestPosType = gmk::InterestPosType_Player;
	gmk::Bdat Bdat;
	gmk::PhantomManager PhantomManager;
	gmk::LandmarkManager LandmarkManager;
	gmk::BgmManager BgmManager;
	gmk::SquadManager SquadManager;
	gmk::AntiBladeAreaManager AntiBladeAreaManager;
	GmkActiveList<gmk::ObjPrecious> ActiveListPrecious;
	GmkActiveList<gmk::ObjSe> ActiveListSe;
	GmkActiveList<gmk::ObjSeLine> ActiveListSeLine;
	GmkActiveList<gmk::ObjEvent> ActiveListEvent;
	GmkActiveList<gmk::ObjTutorial> ActiveListTutorial;
	mm::Vector<gmk::Set*> Sets;
	mm::MemberFunction<void(gmk::Manager::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
