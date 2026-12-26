#pragma once

#include "gmk.h"

#include "Obj.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

struct AccParams
{
	uint16 SetId = 0;
	gmk::Type Type = gmk::Type_COUNT;
	uint16 ObjId = 0;
	uint16 ObjIndex = 0;
	bool bUpdateOnCreate = true;
};

class Acc
{
public:
	Acc();
	explicit Acc(const gmk::Acc& InOther);
	~Acc();
	void Create(const gmk::AccParams& InParams);
	void Create(gmk::Obj* InObj);
	void Dispose();
	void Update();
	void Invalidate();
	gmk::Obj* GetObj() const;
	bool IsValid() const;
	bool IsCreate() const;

	template <typename TObjType>
	TObjType* GetObj() const
	{
		return GetObj()->As<TObjType>();
	}

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::Acc);
	gmk::AccParams Params;
	gmk::Obj* Obj = nullptr;
};

MM_NAMESPACE_END()
