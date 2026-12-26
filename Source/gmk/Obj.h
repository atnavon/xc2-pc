#pragma once

#include "gmk.h"

#include "Common.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gmk)

#define GMK_CHILD(type, bin_type) static constexpr gmk::Type StaticType = type; \
	virtual gmk::Type GetType() const override { return type; } \
	const bin_type& GetBinData() const { return GetTypedBinData<bin_type>(); }

struct ObjBaseParams
{
	const gmk::bin::Info* BinInfo = nullptr;
	const gmk::bin::Transform* BinTransform = nullptr;
	gmk::IObjList* List = nullptr;
	uint32 Index = NO_INDEX;
};

struct ObjParams
{
	uint32 Version = 0;
	uint32 Id = 0;
	const void* BinData = nullptr;
};

class Obj
{
public:
	MM_RTTI(GmkObj);

	Obj();
	virtual ~Obj();
	virtual void Create(const gmk::ObjParams& InParams);
	virtual void Dispose();
	virtual void Update(float InDeltaTime);
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle);
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle);
	virtual void SetDisp(bool bInDisp);
	virtual void ApplyDisp();
	virtual gmk::Type GetType() const = 0;
	virtual bool IsValid() const;
	virtual bool IsValidView() const;
	virtual uint32 GetGameObjCount() const;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const;
	void CreateBase(const gmk::ObjBaseParams& InBaseParams);
	void DisposeBase();
	mm::Vec3 GetPositionInShape(bool bInVertical) const;
	float GetSnapToGroundRange() const;
	bool GetPositionSnapToGround(mm::Vec3& OutSnapPosition, const mm::Vec3& InPosition, bool bInIgnoreHeight) const;
	bool IsInsideShape(const mm::Vec3& InPosition, float InRadius) const;
	const char* GetName() const;
	gmk::ShapeType GetShapeType() const;
	const bdat::Sheet* GetSheet() const;
	uint32 GetId() const;
	gmk::IObjList* GetList() const;
	gmk::Set* GetSet() const;
	mm::Vec3 GetPosition() const;
	mm::Vec3 GetRotation() const;
	mm::Vec3 GetScale() const;
	mm::Mat44 GetMatrix(bool bInNoScale) const;
	bool CanCreateGameObj() const;
	bool IsAreaShape() const;

	template <C_Derived<gmk::Obj> TObjType>
	TObjType* As()
	{
		MM_ASSERT_DEBUG(not this or mm::RTTI::IsA<TObjType>(this));

		return mm::BaseCast<TObjType>(this);
	}

	template <C_Derived<gmk::Obj> TObjType>
	TObjType* TryAs()
	{
		return mm::RTTI::Cast<TObjType>(this);
	}

	template <typename TType>
	const TType& GetTypedBinData() const
	{
		return *mm::Cast<TType>(Params.BinData);
	}

protected:
	gmk::ObjBaseParams BaseParams;
	gmk::ObjParams Params;
};

MM_NAMESPACE_END()
