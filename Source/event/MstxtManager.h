#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

class MstxtManager : public event::IManager, public mm::Singleton<event::MstxtManager>
{
public:
	MstxtManager();
	virtual ~MstxtManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Load(const char* InName);
	void Setup(const char* InName);
	bool IsLoading() const;
	bool IsLoaded() const;
	const bdat::Sheet* GetSheet() const;
	bool IsValidTextId(uint32 InTextId) const;
	uint32 GetTextId(const char* InLabel) const;
	const char* GetText(const char* InLabel) const;

private:
	event::MstxtResource* ActiveResource = nullptr;
	mm::InlineVector<event::MstxtResource*, 16> Resources;
};

MM_NAMESPACE_END()
