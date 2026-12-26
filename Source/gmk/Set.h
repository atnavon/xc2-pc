#pragma once

#include "gmk.h"

#include "Common.h"
#include "IObjList.h"
#include "NpcManager.h"
#include "Obj.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

struct SetParams
{
	mm::MemHandle MemHandle;
	uint32 Id = 0;
	bool bQueryOnly = false;
};

class Set : public mm::NoCopy
{
public:
	Set();
	virtual ~Set();
	virtual void CreateLists(uint32 InId);
	void Create(const gmk::SetParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	bool UpdateImmediate();
	void DisposeLists();
	gmk::Obj* FindObjByIndex(gmk::Type InType, uint32 InIndex);
	gmk::Obj* FindObjById(gmk::Type InType, uint32 InId);
	void SeqWaitMapReady(float InDeltaTime);
	void SeqCreateMapSet(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);
	const gmk::SetParams& GetParams() const;
	gmk::NpcManager& GetNpcManager();
	gmk::IObjList* GetList(gmk::Type InType) const;
	uint32 GetId() const;
	bool IsValid() const;
	bool IsValidView() const;
	bool IsListsCreated() const;
	bool CanCreateGameObj() const;

	template <C_Invocable<bool, gmk::Obj*> TFunction>
	bool TraverseObj(gmk::Type InType, const TFunction& InFunction)
	{
		if (gmk::IObjList* List = GetList(InType))
		{
			uint32 ObjCount = List->GetObjCount();

			for (uint32 i = 0; i < ObjCount; ++i)
			{
				if (gmk::Obj* Obj = List->GetObj(i))
				{
					if (Obj->IsValid())
					{
						if (InFunction(Obj))
						{
							return true;
						}
					}
				}
			}
		}

		return false;
	}

	template <typename TObjType, C_Invocable<bool, TObjType*> TFunction>
	bool TraverseObj(const TFunction& InFunction)
	{
		if (gmk::IObjList* List = GetList(TObjType::StaticType))
		{
			uint32 ObjCount = List->GetObjCount();

			for (uint32 i = 0; i < ObjCount; ++i)
			{
				if (gmk::Obj* Obj = List->GetObj(i))
				{
					if (Obj->IsValid())
					{
						if (InFunction((TObjType*)Obj))
						{
							return true;
						}
					}
				}
			}
		}

		return false;
	}

	template <C_Invocable<void, GfObjHandle> TFunction>
	void TraverseGameObjHandle(gmk::Type InType, const TFunction& InFunction)
	{
		if (gmk::IObjList* List = GetList(InType))
		{
			uint32 ObjCount = List->GetObjCount();

			for (uint32 i = 0; i < ObjCount; ++i)
			{
				if (gmk::Obj* Obj = List->GetObj(i))
				{
					if (Obj->IsValid())
					{
						uint32 GameObjCount = Obj->GetGameObjCount();

						for (uint32 j = 0; j < GameObjCount; ++j)
						{
							if (GfObjHandle GameObjHandle = Obj->GetGameObjHandle(j))
							{
								InFunction(GameObjHandle);
							}
						}
					}
				}
			}
		}
	}

protected:
	gmk::SetParams Params;
	mm::MemberFunction<void(gmk::Set::*)(float)> UpdateFunc;
	gmk::IObjList* Lists[gmk::Type_COUNT] = {};
	gmk::NpcManager NpcManager;
};

MM_NAMESPACE_END()
