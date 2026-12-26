#include "Object.h"

event::Object::Object(event::ObjectType InType, const char* InName)
{
	Type = InType;
	Name = InName;
}

event::Object::~Object()
{
	ClearChildren();
}

void event::Object::Clear()
{
}

void event::Object::Start()
{
}

void event::Object::End()
{
}

void event::Object::Update()
{
}

void event::Object::Tail()
{
}

bool event::Object::IsLoading() const
{
	return false;
}

void event::Object::AddChild(event::Object* InObject)
{
	if (FirstChild)
	{
		event::Object* IterObject = FirstChild;

		while (IterObject->NextChild)
		{
			IterObject = IterObject->NextChild;
		}

		IterObject->NextChild = InObject;
	}
	else
	{
		FirstChild = InObject;
	}
}

void event::Object::ClearChildren()
{
	event::Object* IterObject = FirstChild;

	while (IterObject)
	{
		event::Object* NextObject = IterObject->NextChild;

		mm::Delete(event::Mem_System, IterObject);

		IterObject = NextObject;
	}

	FirstChild = nullptr;
}

event::ObjectType event::Object::GetType() const
{
	return Type;
}

const char* event::Object::GetName() const
{
	return Name;
}

event::Object* event::Object::GetChild(uint32 InIndex) const
{
	event::Object* IterObject = FirstChild;

	while (IterObject)
	{
		if (InIndex-- == 0)
		{
			break;
		}

		IterObject = IterObject->NextChild;
	}

	return IterObject;
}

event::Object* event::Object::SearchChildByPath(const char* InPath)
{
	if (not mm::String::StartsWith(InPath, Name))
	{
		return nullptr;
	}

	if (Name.Equals(InPath))
	{
		return this;
	}

	uint32 NextIndex = mm::String::FindFront(InPath, '/');

	if (NextIndex == NO_INDEX)
	{
		return nullptr;
	}

	const char* NextPath = InPath + NextIndex + 1;
	event::Object* IterObject = FirstChild;

	while (IterObject)
	{
		event::Object* FoundObject = IterObject->SearchChildByPath(NextPath);

		if (FoundObject)
		{
			return FoundObject;
		}

		IterObject = IterObject->NextChild;
	}

	return nullptr;
}

event::Object* event::Object::GetFirstChild() const
{
	return FirstChild;
}

event::Object* event::Object::GetNextChild() const
{
	return NextChild;
}
