#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum ObjectType : uint32
{
	ObjectType_None,
	ObjectType_Tree,
	ObjectType_Character,
	ObjectType_Camera,
	ObjectType_Effect,
	ObjectType_Light,
};

class Object : public mm::NoCopy
{
public:
	explicit Object(event::ObjectType InType, const char* InName);
	virtual ~Object();
	virtual void Clear();
	virtual void Start();
	virtual void End();
	virtual void Update();
	virtual void Tail();
	virtual bool IsLoading() const;
	void AddChild(event::Object* InObject);
	void ClearChildren();
	event::ObjectType GetType() const;
	const char* GetName() const;
	event::Object* GetChild(uint32 InIndex) const;
	event::Object* SearchChildByPath(const char* InPath);
	event::Object* GetFirstChild() const;
	event::Object* GetNextChild() const;

protected:
	event::ObjectType Type = event::ObjectType_None;
	event::Object* FirstChild = nullptr;
	event::Object* NextChild = nullptr;
	mm::Str64 Name;
};

MM_NAMESPACE_END()
