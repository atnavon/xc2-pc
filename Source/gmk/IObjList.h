#pragma once

#include "gmk.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gmk)

struct ListParams
{
	mm::MemHandle MemHandle;
	gmk::Set* Set = nullptr;
	mm::Str256 ResourcePath;
	mm::Str32 SheetName;
};

class IObjList
{
public:
	virtual ~IObjList() = default;
	virtual void Create(const gmk::ListParams& InParams) = 0;
	virtual void Dispose() = 0;
	virtual void Update(float InDeltaTime) = 0;
	virtual void UpdateImmediate() = 0;
	virtual void CreateObjs(void* InBinData) = 0;
	virtual void DisposeObjs() = 0;
	virtual void SetFrameUpdateCount(uint32 InCount) = 0;
	virtual void OnResetUpdateIndex() = 0;
	virtual gmk::Type GetType() const = 0;
	virtual const gmk::ListParams& GetParams() const = 0;
	virtual const bdat::Sheet* GetSheet() const = 0;
	virtual uint32 GetFrameUpdateCount() const = 0;
	virtual uint32 GetObjCount() const = 0;
	virtual gmk::Obj* GetObj(uint32 InIndex) = 0;
	virtual bool IsValid() const = 0;
	virtual bool IsEmpty() const = 0;
};

MM_NAMESPACE_END()
