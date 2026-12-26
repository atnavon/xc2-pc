#pragma once

#include "wnd.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(wnd)

enum ObjectType : uint32
{
	ObjectType_LocalWind,
	ObjectType_Probe,
	ObjectType_AreaWind,
};

enum ObjectFilter : uint32
{
	ObjectFilter_Static,
	ObjectFilter_Dynamic,
};

struct ObjectParams
{
	const wnd::Transform* Transform = nullptr;
	wnd::Shape* Shape = nullptr;
	wnd::ObjectFilter Filter = wnd::ObjectFilter_Static;
};

class Object : public mm::RefObj
{
public:
	explicit Object(mm::MemHandle InMemHandle, wnd::ObjectType InType, const wnd::ObjectParams& InParams);
	virtual ~Object() override;
	void SetProxy(wnd::BroadphaseProxy* InProxy);
	void SetTransform(const wnd::Transform& InTransform);
	void ClearTransformDirty();
	const wnd::Transform& GetTransform() const;
	wnd::ObjectType GetType() const;
	wnd::ObjectFilter GetFilter() const;
	wnd::Shape* GetShape() const;
	wnd::BroadphaseProxy* GetProxy() const;
	bool IsTransformDirty() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(wnd::Object);
	wnd::ObjectType Type;
	wnd::ObjectFilter Filter;
	wnd::Transform Transform;
	mm::Ref<wnd::Shape> Shape;
	wnd::BroadphaseProxy* Proxy = nullptr;
	bool bTransformDirty = false;
};

MM_NAMESPACE_END()
