#pragma once

#include "idcoli.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(idcoli)

enum ObjState : uint8
{
	ObjState_CollisionGround,
	ObjState_CollisionChar,
	ObjState_Deactivate,
	ObjState_Slide,
	ObjState_COUNT,
};

enum ObjAttr : uint8
{
	ObjAttr_Landing,
	ObjAttr_OutOfBounds,
	ObjAttr_ContactWall,
	ObjAttr_ContactGround,
	ObjAttr_COUNT,
};

enum ObjType : uint8
{
	ObjType_None,
	ObjType_Character,
	ObjType_Phantom,
	ObjType_Grand,
};

enum ObjFlag : uint8
{
	ObjFlag_PendingReleaseEven,
	ObjFlag_PendingReleaseOdd,
	ObjFlag_PendingMatrixEven,
	ObjFlag_PendingMatrixOdd,
	ObjFlag_Inactive,
	ObjFlag_MultiPart,
	ObjFlag_GrandChar,
	ObjFlag_Invert,
	ObjFlag_PrimitiveUpdate,
	ObjFlag_SweepUpdate,
	ObjFlag_COUNT,
};

MM_ENUM_BITMAP(ObjFlag, ObjFlags);

enum MaterialFlags : uint32
{
	MaterialFlag_None = 0x0,
	MaterialFlag_Force = 0x80,
};

struct Material
{
	uint16 Id = 0;
	uint32 PropertyBitmap = 0;
	idcoli::MaterialFlags Flags = idcoli::MaterialFlag_None;
	uint16 DamageId = 0;
	uint16 EffectId = 0;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 Color = 0;
	void* UserData = nullptr;
};

class Obj : public mm::NoCopy
{
public:
	Obj();
	virtual ~Obj();
	virtual void Release();
	virtual void Update();
	bool IsRelease() const;
	bool IsReleaseAll() const;
	void SetActive(bool bInActive);
	void SetState(idcoli::ObjState InState, bool bInEnable);
	void SetAttr(idcoli::ObjAttr InAttr, bool bInEnable);
	void SetMaterialPropertyBitmap(uint32 InBitmap);
	void SetUserData(void* InUserData);
	bool IsActive() const;
	bool IsInvert() const;
	bool IsState(idcoli::ObjState InState) const;
	bool IsAttr(idcoli::ObjAttr InAttr) const;
	idcoli::ObjType GetType() const;
	const idcoli::Material* GetMaterial() const;
	void* GetUserData() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(idcoli::Obj);
	uint32 StateBitmap = 0;
	uint32 AttrBitmap = 0;
	idcoli::ObjType Type = idcoli::ObjType_None;
	idcoli::ObjFlags Flags;
	idcoli::Material Material;
};

MM_NAMESPACE_END()
