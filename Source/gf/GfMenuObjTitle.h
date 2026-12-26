#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuSequence.h"

#include "mm/InlineVector.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

enum GfMenuTitleEntry : uint32
{
	GfMenuTitleEntry_NewGame,
	GfMenuTitleEntry_Continue,
	GfMenuTitleEntry_Options,
	GfMenuTitleEntry_EventTheater,
	GfMenuTitleEntry_Quit,
};

enum GfMenuTitleListState : uint32
{
	GfMenuTitleListState_Keywait,
	GfMenuTitleListState_List,
	GfMenuTitleListState_Select,
};

UI_EVENT(GfMenuObjEvent_TitleBack, 257);

class GfMenuObjTitle : public GfMenuObj
{
public:
	static bool Attach(GfMenuCallContext* InCallContext);
	static bool IsEnableNewGame();
	static bool IsEnableContinue();
	static bool IsEnableOptions();
	static bool IsEnableEventTheater();
	static bool IsEnableQuit();

	explicit GfMenuObjTitle(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjTitle() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetInputMode(ui::ObjAcc InLayAcc, GfMenuTitleListState InListState);
	void SetDispMode(ui::ObjAcc InLayAcc, GfMenuTitleListState InListState);
	void MoveCursor(ui::ObjAcc InLayAcc, int32 InIndex);
	bool SeqSelectDifficulty(uint32& InOutState);
	bool SeqTipsDifficulty(uint32& InOutState);
	bool SeqConfirmNewGame(uint32& InOutState);
	bool SeqConfirmAdvancedNewGame(uint32& InOutState);
	bool SeqAocError(uint32& InOutState);

private:
	static inline bool bNoSaveData = false;

	mm::InlineVector<GfMenuTitleEntry, 6> Entries;
	mm::Ref<ui::SelectObjList> EntryObjList;
	GfMenuTitleEntry SelectEntry = GfMenuTitleEntry_NewGame;
	mm::Ref<GfMenuIdList> SelectDifficultyList;
	mm::Ref<GfMenuCallContext> SelectDifficultyCallContext;
	GfMenuSequence<GfMenuObjTitle, 4> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjTitle>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		GfMenuTitleListState State = GfMenuTitleListState_Keywait;
	};
};

MM_NAMESPACE_END()
