#pragma once

#include "fw.h"

#include "ColiCommon.h"
#include "ColiObjUserData.h"
#include "IColiContactListener.h"

#include "idcoli/Obj.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(fw)

enum ColiObjType : uint32
{
	ColiObjType_Static,
	ColiObjType_Movable,
};

enum ColiObjFlag : uint8
{
	ColiObjFlag_SyncMatrix,
	ColiObjFlag_COUNT,
};

MM_ENUM_BITMAP(ColiObjFlag, ColiObjFlags);

struct ColiCharacterParams
{
	fw::ColiObjType Type = fw::ColiObjType_Static;
	uint32 Priority = 100;
	bool bCollisionGround = true;
	bool bCollisionChar = true;
	fw::ColiMaterialFlags HitMaterialFlags = ~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Kill);
	fw::ColiMaterialFlags MaterialFlags = fw::ColiMaterialFlag_Solid;
	float Scale = 1.0f;
	fw::ColiUserData* UserData = nullptr;
	fw::IColiContactListener* ContactListener = nullptr;
	fw::ContactListenerFlags ContactListenerFlags;
	mm::Mat44 ShapeMatrix = mm::Mat44::Identity;
	fw::ColiShape Shape;
};

struct ColiPhantomParams
{
	fw::ColiObjType Type = fw::ColiObjType_Static;
	fw::ColiMaterialFlags HitMaterialFlags = ~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Kill);
	fw::ColiMaterialFlags MaterialFlags = fw::ColiMaterialFlag_Trigger;
	float Scale = 1.0f;
	fw::ColiUserData* UserData = nullptr;
	mm::Mat44 ShapeMatrix = mm::Mat44::Identity;
	fw::ColiShape Shape;
};

enum ColiObjState : uint8
{
	ColiObjState_CollisionGround,
	ColiObjState_CollisionChar,
	ColiObjState_Deactivate,
	ColiObjState_Slide,
	ColiObjState_COUNT,
};

enum ColiObjAttr : uint8
{
	ColiObjAttr_Landing,
	ColiObjAttr_OutOfBounds,
	ColiObjAttr_ContactWall,
	ColiObjAttr_ContactGround,
	ColiObjAttr_COUNT,
};

class ColiObj : public mm::RefObj
{
public:
	MM_RTTI(fw::ColiObj);

	static fw::ColiObj* CreateCharacter(const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame);
	static fw::ColiObj* CreatePhantom(const fw::ColiPhantomParams& InParams, fw::ReferenceFrame* InFrame);
	static fw::ColiObj* CreateGrand(const void* InBinData);

	ColiObj();
	virtual ~ColiObj() override;
	virtual void Update();
	virtual void PostUpdate();
	void Enter(const fw::ContactEnterInfo& InEnterInfo);
	void Contact(const fw::ContactEnterInfo& InContactInfo);
	void Leave(const fw::ContactLeaveInfo& InLeaveInfo);
	idcoli::Obj* GetIDObj() const;
	idcoli::ObjBase* GetIDObjBase() const;
	idcoli::ObjChar* GetIDObjChar() const;
	idcoli::ObjPhantom* GetIDObjPhantom() const;
	idcoli::ObjGrand* GetIDObjGrand() const;
	void SetupCharacter(const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame);
	void SetupPhantom(const fw::ColiPhantomParams& InParams, fw::ReferenceFrame* InFrame);
	void SetType(fw::ColiObjType InType);
	void SetActivate(bool bInActivate);
	void SetPriority(uint32 InPriority);
	void SetHandle(uint32 InHandle);
	void SetUserData(fw::ColiUserData* InUserData);
	void SetContactListener(fw::IColiContactListener* InListener, fw::ContactListenerFlags InFlags);
	void SetMaterialFlags(fw::ColiMaterialFlags InFlags);
	void SetHitMaterialFlags(fw::ColiMaterialFlags InFlags);
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetMatrixInstantly(const mm::Mat44& InMatrix);
	void SetScale(float InScale);
	void SetShape(const fw::ColiShape& InShape);
	void SetShapeMatrix(const mm::Mat44& InMatrix);
	void SetFrame(fw::ReferenceFrame* InFrame);
	void SetState(fw::ColiObjState InState, bool bInEnable);
	void SetAdsorption(float InAdsorption);
	void ResetSphere(float InRadius);
	void ResetCapsule(float InHeight, float InRadius, bool bInInvert);
	void ResetBox(const mm::Vec3& InSize, bool bInInvert);
	void ResetCharacter(float InHeight, float InRadius);
	void ResetData(const void* InBinData);
	bool TestAttr(fw::ColiObjAttr InAttr) const;
	bool TestState(fw::ColiObjState InState) const;
	fw::ColiObjType GetType() const;
	uint32 GetHandle() const;
	fw::ColiUserData* GetUserData() const;
	const mm::Mat44& GetMatrix() const;
	const fw::ColiShape& GetShape() const;
	fw::ColiMaterialFlags GetHitMaterialFlags() const;
	bool GetAABB(mm::Vec3& OutMin, mm::Vec3& OutMax) const;
	uint32 GetPriority() const;
	float GetScale() const;
	float GetAdsorption() const;
	bool IsActivate() const;
	bool IsCharacter() const;
	bool IsPhantom() const;
	bool IsGrand() const;
	bool IsContactGround() const;
	bool IsContactWall() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(fw::ColiObj);
	idcoli::Obj* IDObj = nullptr;
	mm::Ref<fw::ReferenceFrame> Frame;
	fw::ColiObjType Type = fw::ColiObjType_Static;
	fw::ColiObjFlags Flags;
	fw::ColiUserData* UserData = nullptr;
	fw::IColiContactListener* ContactListener = nullptr;
	fw::ContactListenerFlags ContactListenerFlags;
	fw::ColiObjUserData IDUserData;
	mm::Mat44 ShapeMatrix = mm::Mat44::Identity;
	mm::Mat44 Matrix = mm::Mat44::Identity;
	float Scale = 1.0f;
	fw::ColiShape Shape;
};

MM_NAMESPACE_END()
