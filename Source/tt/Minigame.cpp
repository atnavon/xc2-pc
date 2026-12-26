#include "Minigame.h"

#include "Binary.h"
#include "Gpu.h"
#include "Tasks.h"

#include "bdat/Sheet.h"

#include "csvb/Data.h"

#include "fw/SoundManager.h"
#include "fw/SoundResource.h"

#include "gf/GfBdat_BTL_SystemBalance.h"
#include "gf/GfBdat_ITM_EtherCrystal.h"
#include "gf/GfBdat_MIN_TT_Crystal.h"
#include "gf/GfBdat_MIN_TT_Enemy.h"
#include "gf/GfBdat_MIN_TT_PC.h"
#include "gf/GfBdat_MIN_TT_Stage.h"
#include "gf/GfBdat_MIN_TT_Tbox.h"
#include "gf/GfBdat_MIN_TT_Tdef.h"
#include "gf/GfDataManager.h"
#include "gf/GfGameCondition.h"
#include "gf/GfGamePad.h"

#include "mm/Path.h"

#define GAME2DRAW(x) ((x) / 256)
#define GAME2SCROLL(x) ((x) * 256)
#define SCROLL2GAME(x) ((x) / 256)
#define SCROLL2DRAW(x) ((x) / 65536)
#define DRAW2GAME(x) ((x) * 256)
#define DRAW2SCROLL(x) ((x) * 65536)
#define TILE_ID_ENEMY_START 0x10
#define TILE_ID_ENEMY_END (0x10 + tt::ENEMY_MAX)
#define TILE_ID_TREASURE_START 0x40
#define TILE_ID_TREASURE_END (0x40 + tt::TREASURE_BOX_MAX)
#define TILE_ID_CRYSTAL_START 0x60
#define TILE_ID_CRYSTAL_END (0x60 + tt::CRYSTAL_MAX)
#define TILE_ID_WALL_START 0x80
#define TILE_IS_ENEMY(x) ((x) >= TILE_ID_ENEMY_START and (x) < TILE_ID_ENEMY_END)
#define TILE_IS_TREASURE(x) ((x) >= TILE_ID_TREASURE_START and (x) < TILE_ID_TREASURE_END)
#define TILE_IS_CRYSTAL(x) ((x) >= TILE_ID_CRYSTAL_START and (x) < TILE_ID_CRYSTAL_END)
#define TILE_IS_WALL(x) ((x) >= TILE_ID_WALL_START)
#define TILE_ENEMYID(x) ((x) - TILE_ID_ENEMY_START)
#define TILE_TREASUREID(x) ((x) - TILE_ID_TREASURE_START)
#define TILE_CRYSTALID(x) ((x) - TILE_ID_CRYSTAL_START)

template <typename TType>
static const TType* GetArchiveData(const tt::bin::Archive* InBinArchive, uint32 InIndex)
{
	uint64 Offset = mm::Math::AlignUp(InBinArchive->DataOffset + sizeof(tt::bin::Archive), 16);

	if (InIndex > 0)
	{
		Offset += InBinArchive->ResourceOffsets[InIndex - 1];
	}

	return mm::Mem::Offset<TType>(InBinArchive, Offset);
}

static uint32 GetArchiveSize(const tt::bin::Archive* InBinArchive, uint32 InIndex)
{
	return GetArchiveData<uint8>(InBinArchive, InIndex + 1) - GetArchiveData<uint8>(InBinArchive, InIndex);
}

tt::Minigame::Minigame()
{
	Rand.Seed(mm::Time::GetNowTicks());
	Gpu = mm::New<tt::Gpu>(MM_TAG_ALLOC(GfMem_Program));

	uint32 TaskSize = 0;

	TaskSize = mm::Math::Max(TaskSize, sizeof(tt::Player));
	TaskSize = mm::Math::Max(TaskSize, sizeof(tt::Enemy));
	TaskSize = mm::Math::Max(TaskSize, sizeof(tt::Item));
	TaskSize = mm::Math::Max(TaskSize, sizeof(tt::Effect));

	TaskSystem = mm::New<tt::TaskSystem>(MM_TAG_ALLOC(GfMem_Program), TaskSize, tt::TASK_MAX);

	PlayerInfo.Hp = MIN_TT_PC_Hp(0);
	PlayerInfo.HitW = MIN_TT_PC_HitW(0);
	PlayerInfo.HitH = MIN_TT_PC_HitH(0);
	PlayerInfo.AttackW = MIN_TT_PC_AtkW(0);
	PlayerInfo.AttackH = MIN_TT_PC_AtkH(0);
	PlayerInfo.SpeedUp = DRAW2GAME(MIN_TT_PC_SpdU(0)) / 100;
	PlayerInfo.SpeedSide = DRAW2GAME(MIN_TT_PC_SpdLR(0)) / 100;
	PlayerInfo.SpeedDown = DRAW2GAME(MIN_TT_PC_SpdD(0)) / 100;

	uint32 EnemyCount = 0;

	for (uint32 IterEnemyId : MIN_TT_Enemy)
	{
		tt::EnemyInfo& EnemyInfo = EnemyInfos[EnemyCount++];

		EnemyInfo.Name = MIN_TT_Enemy_Name(IterEnemyId);
		EnemyInfo.MoveType = (tt::EnemyMoveType)MIN_TT_Enemy_MoveType(IterEnemyId);
		EnemyInfo.HitType = (tt::EnemyHitType)MIN_TT_Enemy_HitType(IterEnemyId);
		EnemyInfo.HitW = MIN_TT_Enemy_HitW(IterEnemyId);
		EnemyInfo.HitH = MIN_TT_Enemy_HitH(IterEnemyId);
		EnemyInfo.Attack = MIN_TT_Enemy_Atk(IterEnemyId);
		EnemyInfo.Hp = MIN_TT_Enemy_Hp(IterEnemyId);
		EnemyInfo.Speed = DRAW2GAME(MIN_TT_Enemy_Speed(IterEnemyId)) / 100;
		EnemyInfo.Range = MIN_TT_Enemy_Range(IterEnemyId);
		EnemyInfo.Search = MIN_TT_Enemy_Search(IterEnemyId);
		EnemyInfo.ActSpeed = DRAW2GAME(MIN_TT_Enemy_ActSpd(IterEnemyId)) / 100;
		EnemyInfo.BackSpeed = DRAW2GAME(MIN_TT_Enemy_BackSpd(IterEnemyId)) / 100;
		EnemyInfo.BackTime = MIN_TT_Enemy_BackFrm(IterEnemyId);
		EnemyInfo.Score = MIN_TT_Enemy_Score(IterEnemyId);
		EnemyInfo.ResourceId = MIN_TT_Enemy_ResID(IterEnemyId);
	}

	uint32 TreasureBoxCount = 0;

	for (uint32 IterTreasureBoxId : MIN_TT_Tbox)
	{
		tt::TreasureBoxInfo& TreasureBoxInfo = TreasureBoxInfos[TreasureBoxCount++];

		TreasureBoxInfo.Type = (tt::TreasureBoxType)MIN_TT_Tbox_Type(IterTreasureBoxId);

		for (uint32 i = 0; i < MIN_TT_Tbox_tdef_COUNT; ++i)
		{
			TreasureBoxInfo.Rewards[i].RewardId = MIN_TT_Tbox_tdef(IterTreasureBoxId, i);
			TreasureBoxInfo.Rewards[i].ConditionId = MIN_TT_Tbox_cond(IterTreasureBoxId, i);
		}
	}

	uint32 RewardCount = 0;

	for (uint32 IterRewardId : MIN_TT_Tdef)
	{
		tt::RewardInfo& RewardInfo = RewardInfos[RewardCount++];

		for (uint32 i = 0; i < MIN_TT_Tdef_item_COUNT; ++i)
		{
			RewardInfo.Items[i].ItemId = MIN_TT_Tdef_item(IterRewardId, i);
			RewardInfo.Items[i].Rate = MIN_TT_Tdef_rate(IterRewardId, i);
		}
	}

	uint32 CrystalCount = 0;

	for (uint32 IterCrystalId : MIN_TT_Crystal)
	{
		tt::CrystalInfo& CrystalInfo = CrystalInfos[CrystalCount++];

		CrystalInfo.Score = MIN_TT_Crystal_Score(IterCrystalId);
	}

	uint32 StageCount = 0;

	for (uint32 IterStageId : MIN_TT_Stage)
	{
		tt::StageInfo& StageInfo = StageInfos[StageCount++];

		StageInfo.SpeedDown = DRAW2GAME(MIN_TT_Stage_SpdD(IterStageId)) / 100;
		StageInfo.SpeedUp = DRAW2GAME(MIN_TT_Stage_SpdU(IterStageId)) / 100;
		StageInfo.AccelUp = DRAW2GAME(MIN_TT_Stage_AccU(IterStageId) * 4) / 1000;
		StageInfo.SpeedUpMax = DRAW2GAME(MIN_TT_Stage_MaxU(IterStageId)) / 100;
		StageInfo.Scroll = MIN_TT_Stage_Scroll(IterStageId);
		StageInfo.StarRate = MIN_TT_Stage_StarRate(IterStageId);
		StageInfo.BottleRate = MIN_TT_Stage_BotRate(IterStageId);
		StageInfo.BottleValue = MIN_TT_Stage_BotVal(IterStageId);
		StageInfo.BonusTime = MIN_TT_Stage_BonusTime(IterStageId);
		StageInfo.BonusSeaUrchinRate = MIN_TT_Stage_UniRate(IterStageId);
		StageInfo.BonusEtherRate = MIN_TT_Stage_EthRate(IterStageId);
		StageInfo.BonusEntryTime = MIN_TT_Stage_BonusEntry(IterStageId);
		StageInfo.ConditionId = MIN_TT_Stage_Condition(IterStageId);
	}

	uint32 EtherCrystalCount = 0;

	for (uint32 IterCrystalId : ITM_EtherCrystal)
	{
		tt::EtherCrystalInfo& EtherCrystalInfo = EtherCrystalInfos[EtherCrystalCount++];

		EtherCrystalInfo.Score = ITM_EtherCrystal_Score(IterCrystalId);
	}

	EtherBadgeMultiplier = BTL_SystemBalance_Param(GfSystemBalanceId_MinigameEtherBadgeMultiplier);
	HpBadgeMultiplier = BTL_SystemBalance_Param(GfSystemBalanceId_MinigameHpBadgeMultiplier);
	PerfectBadgeMultiplier = BTL_SystemBalance_Param(GfSystemBalanceId_MinigamePerfectBadgeMultiplier);
	NoKillBadgeMultiplier = BTL_SystemBalance_Param(GfSystemBalanceId_MinigameNoKillBadgeMultiplier);

	SaveData = GfDataManager::GetGameData().Minigame;

	if (SaveData.Version != 1)
	{
		mm::Mem::Zero(&SaveData, sizeof(SaveData));

		SaveData.Version = 1;
		SaveData.HighScores[0].Score = 3000;
		mm::String::Copy(SaveData.HighScores[0].Name, 4, "MON");
		SaveData.HighScores[1].Score = 3000;
		mm::String::Copy(SaveData.HighScores[1].Name, 4, "YJM");
		SaveData.HighScores[2].Score = 3000;
		mm::String::Copy(SaveData.HighScores[2].Name, 4, "TNY");
		SaveData.HighScores[3].Score = 3000;
		mm::String::Copy(SaveData.HighScores[3].Name, 4, "KWN");
		SaveData.HighScores[4].Score = 3000;
		mm::String::Copy(SaveData.HighScores[4].Name, 4, "HAG");
	}

	Reset();
}

tt::Minigame::~Minigame()
{
	fw::SoundManager::Get().StopAll(fw::SoundType_Bgm, 0.0f);
	fw::SoundManager::Get().StopAll(fw::SoundType_Se, 0.0f);

	GfDataManager::GetGameData().Minigame = SaveData;

	mm::SafeFree(GfMem_Program, StageData);
	mm::SafeFree(GfMem_Program, StageImage);
	mm::SafeDelete(GfMem_Program, TaskSystem);
	mm::SafeDelete(GfMem_Program, Gpu);
}

void tt::Minigame::Reset()
{
	Gpu->Reset();
	TaskSystem->Reset();

	ObjectCount = 0;

	ClearState();

	FrameCounter = 0;
	Phase = tt::Phase_Boot;
	Step = 0;
	Fade = 0;
	Selection = 0;
	StageIndex = 0;
}

void tt::Minigame::ClearState()
{
	mm::Mem::Zero(&Title, sizeof(Title));
	mm::Mem::Zero(&Select, sizeof(Select));
	mm::Mem::Zero(&Game, sizeof(Game));
	mm::Mem::Zero(&Bonus, sizeof(Bonus));
	mm::Mem::Zero(&Clear, sizeof(Clear));
	mm::Mem::Zero(&Name, sizeof(Name));
}

void tt::Minigame::Update(const void* InBinData, fw::SoundResource* InSoundResource)
{
	BinArchive = mm::Cast<tt::bin::Archive>(InBinData);
	SoundResource = InSoundResource;
	FrameCounter++;

	UpdatePad();

	switch (Phase)
	{
		case tt::Phase_Boot:
		{
			PhaseBoot();

			break;
		}
		case tt::Phase_Title:
		{
			PhaseTitle();

			break;
		}
		case tt::Phase_Select:
		{
			PhaseSelect();

			break;
		}
		case tt::Phase_Game:
		{
			PhaseGame();

			break;
		}
		case tt::Phase_Clear:
		{
			PhaseClear();

			break;
		}
		case tt::Phase_Over:
		{
			PhaseOver();

			break;
		}
		case tt::Phase_Name:
		{
			PhaseName();

			break;
		}
		case tt::Phase_Exit:
		{
			return;
		}
		default:
		{
			Phase = tt::Phase_Exit;

			break;
		}
	}
}

void tt::Minigame::UpdatePad()
{
	const fw::PadData& PadData = GfGamePad::GetPadPlayer();
	ml::PadButtonBitmap NewButtonBitmap = PadData.Button;

	float Alx = PadData.ALX;
	float Aly = PadData.ALY;

	if (mm::Math::Abs(mm::Math::Sqr(Alx) + mm::Math::Sqr(Aly)) > 0.6f)
	{
		float X = mm::Math::Abs(Alx);
		float Y = mm::Math::Abs(Aly);
		uint32 Bitmap = 0;

		if (Alx < 0.0)
		{
			mm::Bit::Set(Bitmap, 0);
		}

		if (Aly < 0.0)
		{
			mm::Bit::Set(Bitmap, 1);
		}

		if (X > Y)
		{
			mm::Bit::Set(Bitmap, 2);
		}

		if ((mm::Math::Min(X, Y) / mm::Math::Max(X, Y)) + 1.0f > mm::Math::Sqrt(2.0f))
		{
			mm::Bit::Set(Bitmap, 3);
		}

		uint8 InputTable[] = { 0x1, 0x1, 0x4, 0x4, 0x2, 0x8, 0x2, 0x8, 0x3, 0x9, 0x6, 0xC, 0x3, 0x9, 0x6, 0xC };
		uint8 InputBitmap = InputTable[Bitmap];

		if (InputBitmap & 0x1)
		{
			NewButtonBitmap.Set(ml::PadButton_Up);
		}

		if (InputBitmap & 0x2)
		{
			NewButtonBitmap.Set(ml::PadButton_Right);
		}

		if (InputBitmap & 0x4)
		{
			NewButtonBitmap.Set(ml::PadButton_Down);
		}

		if (InputBitmap & 0x8)
		{
			NewButtonBitmap.Set(ml::PadButton_Left);
		}
	}

	ButtonDown = NewButtonBitmap.Except(ButtonHold);
	ButtonHold = NewButtonBitmap;
}

static mm::Col3b Palette1[] =
{
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0xFF, 0xFF, 0xFF),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
};

static mm::Col3b Palette2[] =
{
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0xFF, 0xFF, 0xFF),
	mm::Col3b(0x80, 0x00, 0x80),
	mm::Col3b(0x00, 0x80, 0x00),
	mm::Col3b(0x00, 0x80, 0x80),
	mm::Col3b(0x80, 0x80, 0x00),
	mm::Col3b(0x80, 0x80, 0x80),
	mm::Col3b(0xC0, 0xC0, 0xC0),
	mm::Col3b(0x00, 0x00, 0xFF),
	mm::Col3b(0xFF, 0x00, 0x00),
	mm::Col3b(0xFF, 0x00, 0xFF),
	mm::Col3b(0x00, 0xFF, 0x00),
	mm::Col3b(0x00, 0xFF, 0xFF),
	mm::Col3b(0xFF, 0xFF, 0x00),
	mm::Col3b(0xFF, 0xFF, 0xFF),
};

static mm::Col3b Palette3[] =
{
	mm::Col3b(0x10, 0x00, 0x10),
	mm::Col3b(0x00, 0x00, 0x20),
	mm::Col3b(0x20, 0x00, 0x00),
	mm::Col3b(0x20, 0x00, 0x20),
	mm::Col3b(0x00, 0x20, 0x00),
	mm::Col3b(0x00, 0x20, 0x20),
	mm::Col3b(0x20, 0x20, 0x00),
	mm::Col3b(0x20, 0x20, 0x20),
	mm::Col3b(0x30, 0x30, 0x30),
	mm::Col3b(0x00, 0x00, 0x40),
	mm::Col3b(0x40, 0x00, 0x00),
	mm::Col3b(0x40, 0x00, 0x40),
	mm::Col3b(0x00, 0x40, 0x00),
	mm::Col3b(0x00, 0x40, 0x40),
	mm::Col3b(0x40, 0x40, 0x00),
	mm::Col3b(0x40, 0x40, 0x40),
};

static mm::Col3b Palette4[] =
{
	mm::Col3b(0x40, 0x00, 0x40),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0xFF, 0xFF, 0xFF),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x00, 0x00, 0x00),
};

static mm::Col3b Palette5[] =
{
	mm::Col3b(0x00, 0x00, 0x00),
	mm::Col3b(0x11, 0x11, 0x11),
	mm::Col3b(0x22, 0x22, 0x22),
	mm::Col3b(0x33, 0x33, 0x33),
	mm::Col3b(0x44, 0x44, 0x44),
	mm::Col3b(0x55, 0x55, 0x55),
	mm::Col3b(0x66, 0x66, 0x66),
	mm::Col3b(0x77, 0x77, 0x77),
	mm::Col3b(0x88, 0x88, 0x88),
	mm::Col3b(0x99, 0x99, 0x99),
	mm::Col3b(0xAA, 0xAA, 0xAA),
	mm::Col3b(0xBB, 0xBB, 0xBB),
	mm::Col3b(0xCC, 0xCC, 0xCC),
	mm::Col3b(0xDD, 0xDD, 0xDD),
	mm::Col3b(0xEE, 0xEE, 0xEE),
	mm::Col3b(0xFF, 0xFF, 0xFF),
};

#define ___ 0

static uint8 TitleArt[] =
{
	___,___,___,___,0x1,0x1,0x1,0x6,___,0x1,0x6,___,___,0x1,0x1,0x1,0x6,___,0x1,0x1,0x1,0x6,___,0x1,0x1,0x6,___,___,0x1,0x6,___,___,___,___,___,___,___,___,___,___,
	___,___,___,___,___,0x2,0x6,___,___,0x2,0x6,___,0x2,0x6,___,___,___,___,0x2,0x6,___,___,___,0x2,0x6,0x2,0x6,___,0x2,0x6,___,___,___,___,___,___,___,___,___,___,
	___,___,___,___,___,0x3,0x6,___,___,0x3,0x6,___,0x3,0x6,0x3,0x3,0x6,___,0x3,0x3,0x6,___,___,0x3,0x3,0x6,___,___,0x3,0x6,___,___,___,___,___,___,___,___,___,___,
	___,___,___,___,___,0x4,0x6,___,___,0x4,0x6,___,0x4,0x6,___,0x4,0x6,___,0x4,0x6,___,___,___,0x4,0x6,0x4,0x6,___,___,___,___,___,___,___,___,___,___,___,___,___,
	___,___,___,___,___,0x5,0x6,___,___,0x5,0x6,___,___,0x5,0x5,0x6,___,___,0x5,0x5,0x5,0x6,___,0x5,0x6,0x5,0x6,___,0x5,0x6,___,___,___,___,___,___,___,___,___,___,
	___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,
	___,___,___,___,___,___,___,___,___,___,0x7,0x7,0x7,0xC,___,0x7,0xC,___,___,0x7,0x7,0x7,0xC,___,0x7,0x7,0x7,0xC,___,0x7,0x7,0xC,___,___,0x7,0xC,___,___,___,___,
	___,___,___,___,___,___,___,___,___,___,___,0x8,0xC,___,___,0x8,0xC,___,0x8,0xC,___,___,___,___,0x8,0xC,___,___,___,0x8,0xC,0x8,0xC,___,0x8,0xC,___,___,___,___,
	___,___,___,___,___,___,___,___,___,___,___,0x9,0xC,___,___,0x9,0xC,___,0x9,0xC,0x9,0x9,0xC,___,0x9,0x9,0xC,___,___,0x9,0x9,0xC,___,___,0x9,0xC,___,___,___,___,
	___,___,___,___,___,___,___,___,___,___,___,0xA,0xC,___,___,0xA,0xC,___,0xA,0xC,___,0xA,0xC,___,0xA,0xC,___,___,___,0xA,0xC,0xA,0xC,___,___,___,___,___,___,___,
	___,___,___,___,___,___,___,___,___,___,___,0xB,0xC,___,___,0xB,0xC,___,___,0xB,0xB,0xC,___,___,0xB,0xB,0xB,0xC,___,0xB,0xC,0xB,0xC,___,0xB,0xC,___,___,___,___,
	___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,___,
};

static uint8 ClearArt[] =
{
	___,0x1,0x1,0xD,0x1,0x1,0x1,0xD,___,0x1,0xD,___,___,0x1,0x1,0xD,0x1,0x1,0x1,0xD,___,0x7,0x7,0xE,0x7,0xE,___,___,0x7,0x7,0x7,0xE,___,0x7,0xE,___,0x7,0x7,0xE,___,
	0x2,0xD,___,___,___,0x2,0xD,___,0x2,0xD,0x2,0xD,0x2,0xD,___,___,0x2,0xD,___,___,0x8,0xE,___,___,0x8,0xE,___,___,0x8,0xE,___,___,0x8,0xE,0x8,0xE,0x8,0xE,0x8,0xE,
	___,0x3,0xD,___,___,0x3,0xD,___,0x3,0x3,0x3,0xD,0x3,0xD,0x3,0xD,0x3,0x3,0xD,___,0x9,0xE,___,___,0x9,0xE,___,___,0x9,0x9,0xE,___,0x9,0x9,0x9,0xE,0x9,0x9,0xE,___,
	___,___,0x4,0xD,___,0x4,0xD,___,0x4,0xD,0x4,0xD,0x4,0xD,0x4,0xD,0x4,0xD,___,___,0xA,0xE,___,___,0xA,0xE,___,___,0xA,0xE,___,___,0xA,0xE,0xA,0xE,0xA,0xE,0xA,0xE,
	0x5,0x5,0xD,___,___,0x5,0xD,___,0x5,0xD,0x5,0xD,___,0x5,0x5,0xD,0x5,0x5,0x5,0xD,___,0xB,0xB,0xE,0xB,0xB,0xB,0xE,0xB,0xB,0xB,0xE,0xB,0xE,0xB,0xE,0xB,0xE,0xB,0xE,
};

static uint8 OverArt[] =
{
	___,___,___,___,___,0x1,0x1,0xD,___,0x1,0xD,___,0x1,0xD,0x1,0xD,0x1,0x1,0x1,0xD,___,0x7,0xE,___,0x7,0xE,0x7,0xE,0x7,0x7,0x7,0xE,0x7,0x7,0xE,___,___,___,___,___,
	___,___,___,___,0x2,0xD,___,___,0x2,0xD,0x2,0xD,0x2,0x2,0x2,0xD,0x2,0xD,___,___,0x8,0xE,0x8,0xE,0x8,0xE,0x8,0xE,0x8,0xE,___,___,0x8,0xE,0x8,0xE,___,___,___,___,
	___,___,___,___,0x3,0xD,0x3,0xD,0x3,0x3,0x3,0xD,0x3,0xD,0x3,0xD,0x3,0x3,0xD,___,0x9,0xE,0x9,0xE,0x9,0xE,0x9,0xE,0x9,0x9,0xE,___,0x9,0x9,0xE,___,___,___,___,___,
	___,___,___,___,0x4,0xD,0x4,0xD,0x4,0xD,0x4,0xD,0x4,0xD,0x4,0xD,0x4,0xD,___,___,0xA,0xE,0xA,0xE,0xA,0xE,0xA,0xE,0xA,0xE,___,___,0xA,0xE,0xA,0xE,___,___,___,___,
	___,___,___,___,___,0x5,0x5,0xD,0x5,0xD,0x5,0xD,0x5,0xD,0x5,0xD,0x5,0x5,0x5,0xD,___,0xB,0xE,___,___,0xB,0xE,___,0xB,0xB,0xB,0xE,0xB,0xE,0xB,0xE,___,___,___,___,
};

#undef ___

void tt::Minigame::PhaseBoot()
{
	switch (Step)
	{
		case tt::BootStep_Init:
		{
			Gpu->ClearState();
			Gpu->ClearFront();
			Gpu->ClearBack();

			const uint8* BinTextTileStream = GetArchiveData<uint8>(BinArchive, tt::FILE_FONT);

			for (uint32 i = 0; i < 128; ++i)
			{
				for (uint32 j = 0; j < tt::TILE_SIZE_PIXELS; ++j)
				{
					uint8 Value = *BinTextTileStream++;
					uint32 TileRow = 0;

					for (uint32 k = 0; k < tt::TILE_SIZE_PIXELS; ++k)
					{
						TileRow |= ((Value & (1U << k)) ? 2 : 1) << (tt::BPP * k);
					}

					Gpu->SetTile(i, j, TileRow);
				}
			}

			for (uint32 i = 0; i < tt::TILE_SIZE_PIXELS; ++i)
			{
				Gpu->SetTile(0, i, 0);
			}

			Gpu->SetPalette(0, Palette1);
			Gpu->SetPalette(1, Palette2);

			SetFade(UINT8_MAX);

			DrawFrontText(4, 4, 0, "TIGER! TIGER!");
			DrawFrontText(4, 8, 0, "ROM CHECK :");
			DrawFrontText(4, 10, 0, "RAM CHECK :");
			DrawFrontText(4, 12, 0, "BACKUP    :");

			mm::DateTime Now = mm::Time::GetNowDateTime();
			uint32 Time = Now.Second + 3600 * Now.Hour + 60 * Now.Minute + 86400 * Now.DayOfYear;

			if (Time > SaveData.LastTime)
			{
				SaveData.Credits = mm::Math::Min(SaveData.Credits + (Time - SaveData.LastTime) / 300, 3);
			}

			SaveData.LastTime = Time;
			Selection = 0;
			Step = tt::BootStep_RomCheck;

			break;
		}
		case tt::BootStep_RomCheck:
		{
			if (SoundResource and SoundResource->GetPack())
			{
				DrawFrontText(16, 8, 0, "OK");

				Step = tt::BootStep_RamCheck;
			}

			break;
		}
		case tt::BootStep_RamCheck:
		{
			if (Selection < 16)
			{
				char HexChar = "0123456789ABCDEF"[Selection];

				DrawFront(16, 10, 1, HexChar);
				DrawFront(17, 10, 1, HexChar);

				Selection++;
			}
			else
			{
				DrawFrontText(16, 10, 0, "OK");

				Selection = 0;
				Step = tt::BootStep_Backup;
			}

			break;
		}
		case tt::BootStep_Backup:
		{
			if (Selection < 8)
			{
				Selection++;
			}
			else
			{
				DrawFrontText(16, 12, 0, "OK");

				Selection = 0;
				Step = tt::BootStep_Ready;
			}

			break;
		}
		case tt::BootStep_Ready:
		{
			if (Selection < 16)
			{
				Selection++;
			}
			else
			{
				PlayBgm(0);

				Phase = tt::Phase_Title;
				Step = tt::TitleStep_Init;
			}

			break;
		}
	}
}

void tt::Minigame::PhaseTitle()
{
	switch (Step)
	{
		case tt::TitleStep_Init:
		{
			ClearState();

			Title.Credits = SaveData.Credits;

			Gpu->ClearState();
			Gpu->ClearFront();
			Gpu->SetObjPaletteStart(16);

			LoadSprite(0x80, 0, tt::FILE_IMAGE_TITLE);

			Gpu->SetPalette(0, 0, mm::Col3b(0, 0, 0));

			for (uint32 y = 0; y < 12; ++y)
			{
				for (uint32 x = 0; x < 40; ++x)
				{
					DrawFront(x, 2 + y, 0, 0x80 + TitleArt[mm::Math::Index2D(y, x, 40)]);
				}
			}

			DrawFrontText(12, 27, 1, "*2017 MONOLITHSOFT");
			DrawFrontText(12, 27, 1, "\x18");
			DrawFrontText(2, 29, 1, "CREDIT");

			uint32 TileIndex = 0x1E0;

			TileIndex += LoadSprite(TileIndex, 16, tt::FILE_IMAGE_TORA);
			TileIndex += LoadSprite(TileIndex, 17, tt::FILE_IMAGE_AIR_BUBBLE);
			TileIndex += LoadSprite(TileIndex, 18, tt::FILE_IMAGE_ITEMS);
			TileIndex += LoadSprite(TileIndex, 19, tt::FILE_IMAGE_ETHER);
			TileIndex += LoadSprite(TileIndex, 20, tt::FILE_IMAGE_SHARK);
			TileIndex += LoadSprite(TileIndex, 21, tt::FILE_IMAGE_SEA_URCHIN);
			TileIndex += LoadSprite(TileIndex, 22, tt::FILE_IMAGE_TURTLE);
			TileIndex += LoadSprite(TileIndex, 23, tt::FILE_IMAGE_JELLYFISH);
			TileIndex += LoadSprite(TileIndex, 24, tt::FILE_IMAGE_SEA_SLUG);
			TileIndex += LoadSprite(TileIndex, 25, tt::FILE_IMAGE_MONKFISH);
			TileIndex += LoadSprite(TileIndex, 29, tt::FILE_IMAGE_SHARK_RED);

			Gpu->SetPalette(3, Palette3);

			SetFade(0);

			for (uint32 i = 0; i < mm::CountOf(Title.VmObjects); ++i)
			{
				Title.VmObjects[i].FileIndex = 0;
			}

			Title.VmStreamIndex = 0;
			Title.BinVmStreamStart = nullptr;
			Title.BinVmStream = nullptr;
			StageIndex = NO_INDEX;
			Step = tt::TitleStep_FadeIn;

			break;
		}
		case tt::TitleStep_FadeIn:
		{
			if (FadeIn())
			{
				Selection = 0;
				Step = tt::TitleStep_Title;
			}

			break;
		}
		case tt::TitleStep_Title:
		{
			if (not Title.BinVmStream)
			{
				const tt::bin::Archive* BinTitleVmArchive = GetArchiveData<tt::bin::Archive>(BinArchive, tt::FILE_TITLE_VM);

				Title.BinVmStreamStart = GetArchiveData<uint8>(BinTitleVmArchive, Title.VmStreamIndex);
				Title.BinVmStream = Title.BinVmStreamStart;
				Title.VmStreamIndex = (Title.VmStreamIndex + 1) % 3;
			}

			int8 NewSelection = Selection;

			if (ButtonDown.Test(ml::PadButton_Down))
			{
				NewSelection++;
			}
			else if (ButtonDown.Test(ml::PadButton_Up))
			{
				NewSelection--;
			}

			NewSelection = mm::Math::Clamp(NewSelection, 0, 2);

			if (NewSelection == 2 and not SaveData.TotalPlay)
			{
				NewSelection = 1;
			}

			if (Selection != NewSelection)
			{
				Selection = NewSelection;

				PlaySe(10);
			}

			if (Selection == 0)
			{
				DrawFrontText(16, 21, 1, ">");
			}
			else
			{
				ClearFront(16, 21);
			}

			DrawFrontText(18, 21, 1, "NORMAL");

			if (Selection == 1)
			{
				DrawFrontText(16, 23, 1, ">");
			}
			else
			{
				ClearFront(16, 23);
			}

			DrawFrontText(18, 23, 1, "EASY");

			if (SaveData.TotalPlay)
			{
				if (Selection == 2)
				{
					DrawFrontText(16, 25, 1, ">");
				}
				else
				{
					ClearFront(16, 25);
				}

				DrawFrontText(18, 25, 1, "END");
			}

			if (ButtonDown.Test(ml::PadButton_A))
			{
				if (Selection > 1 or Title.Credits > 0)
				{
					PlaySe(11);

					if (Selection < 2)
					{
						Title.Credits--;
						SaveData.Credits = Title.Credits;
					}

					Step = tt::TitleStep_FadeOut;
				}
				else
				{
					PlaySe(12);
				}
			}

			break;
		}
		case tt::TitleStep_FadeOut:
		{
			if (FadeOut())
			{
				if (Selection == 2)
				{
					Phase = tt::Phase_Exit;
				}
				else
				{
					if (StageIndex != NO_INDEX)
					{
						Phase = tt::Phase_Game;
						Step = tt::GameStep_Init;
					}
					else
					{
						Phase = tt::Phase_Select;
						Step = tt::SelectStep_Init;
					}

					if (Selection == 1)
					{
						Game.bEasyMode = true;
					}
					else
					{
						Game.bEasyMode = false;
					}
				}
			}

			break;
		}
	}

	if (Title.Credits > 1)
	{
		DrawFrontText(8, 29, 1, "S");
	}
	else
	{
		ClearFront(8, 29);
	}

	DrawFront(10, 29, 1, '0' + Title.Credits);

	UpdateTitleVm();
	ClearObjects();

	for (uint32 i = 0; i < mm::CountOf(Title.VmObjects); ++i)
	{
		const tt::TitleVmObj& TitleVmObj = Title.VmObjects[i];

		if (TitleVmObj.FileIndex != 0)
		{
			DrawObject(TitleVmObj.FileIndex, TitleVmObj.SpriteIndex, TitleVmObj.X >> 6, TitleVmObj.Y >> 6, TitleVmObj.Flip, TitleVmObj.Priority);
		}
	}
}

void tt::Minigame::PhaseSelect()
{
	switch (Step)
	{
		case tt::SelectStep_Init:
		{
			Gpu->ClearState();

			const tt::bin::Image* BinSelectImage = GetArchiveData<tt::bin::Image>(BinArchive, tt::FILE_IMAGE_STAGE_MAP);

			LoadData(0x300, mm::Mem::Offset<uint32>(BinSelectImage, sizeof(tt::bin::Image) + BinSelectImage->PaletteSize), 128, 128);
			LoadPalette(2, BinSelectImage);

			Gpu->SetPalette(1, Palette1);

			uint32 TileIndex = 0x140;

			TileIndex += LoadSprite(TileIndex, 3, tt::FILE_IMAGE_STAGE_MARKER);
			TileIndex += LoadSprite(TileIndex, 4, tt::FILE_IMAGE_TORA);

			DrawFront(0, 0, 2, 0, tt::FRONT_SIZE_TILES, tt::FRONT_SIZE_TILES);
			DrawBack(0, 0, 2, 0, tt::FRONT_SIZE_TILES, tt::FRONT_SIZE_TILES);

			for (uint32 y = 0; y < 16; ++y)
			{
				for (uint32 x = 0; x < 16; ++x)
				{
					DrawFront(12 + x, 7 + y, 2, 0x300 + mm::Math::Index2D(x, y, 16));
				}
			}

			DrawFrontText(14, 2, 1, "STAGE SELECT");
			DrawFrontText(17, 25, 1, "STAGE");

			SetFade(0);

			Selection = 0;
			StageIndex = NO_INDEX;
			Select.StageCount = 1;

			for (uint32 i = 1; i < tt::STAGE_MAX; ++i)
			{
				if (StageInfos[i].ConditionId and GfGameCondition::IsCondition(StageInfos[i].ConditionId))
				{
					Select.StageCount++;
				}
				else
				{
					break;
				}
			}

			csvb::Data Csvb;

			Csvb.Initialize(GfMem_Program, GetArchiveData<void>(BinArchive, tt::FILE_CSVB_STAGE_SELECT), GetArchiveSize(BinArchive, tt::FILE_CSVB_STAGE_SELECT));

			for (uint32 i = 0; i < Csvb.GetRowCount(); ++i)
			{
				Select.StageMarkerPos[i].X = Csvb.GetInt(i, 0);
				Select.StageMarkerPos[i].Y = Csvb.GetInt(i, 1);
			}

			Select.ToraPos = mm::Vec2i16(64, 144);

			Step = tt::SelectStep_FadeIn;

			break;
		}
		case tt::SelectStep_FadeIn:
		{
			if (FadeIn())
			{
				Selection = 0;
				Step = tt::SelectStep_Select;
			}

			break;
		}
		case tt::SelectStep_Select:
		{
			uint32 Input = 0;

			if (ButtonDown.Test(ml::PadButton_Right))
			{
				Input = 4;
			}
			else if (ButtonDown.Test(ml::PadButton_Left))
			{
				Input = 3;
			}
			else if (ButtonDown.Test(ml::PadButton_Down))
			{
				Input = 2;
			}
			else if (ButtonDown.Test(ml::PadButton_Up))
			{
				Input = 1;
			}

			if (Input)
			{
				int32 BestStageIndex = NO_INDEX;
				int32 BestDistance = 999;

				for (uint32 i = 0; i < Select.StageCount; ++i)
				{
					int32 Distance = 0;

					switch (Input)
					{
						case 1:
							Distance = Select.StageMarkerPos[Selection].Y - Select.StageMarkerPos[i].Y;
							break;
						case 2:
							Distance = Select.StageMarkerPos[i].Y - Select.StageMarkerPos[Selection].Y;
							break;
						case 3:
							Distance = Select.StageMarkerPos[Selection].X - Select.StageMarkerPos[i].X;
							break;
						case 4:
							Distance = Select.StageMarkerPos[i].X - Select.StageMarkerPos[Selection].X;
							break;
					}

					if (Selection != i and Distance >= 0 and Distance < BestDistance)
					{
						BestStageIndex = i;
						BestDistance = Distance;
					}
				}

				if (BestStageIndex != NO_INDEX)
				{
					Selection = BestStageIndex;

					PlaySe(10);
				}
			}

			if (ButtonDown.Test(ml::PadButton_A))
			{
				PlaySe(11);

				Step = tt::SelectStep_FadeOut;
			}

			break;
		}
		case tt::SelectStep_FadeOut:
		{
			if (FadeOut())
			{
				StageIndex = Selection;
				Phase = tt::Phase_Game;
				Step = tt::GameStep_Init;
			}

			break;
		}
	}

	DrawFront(23, 25, 1, '1' + Selection);

	Gpu->SetObjScrollX(96);
	Gpu->SetObjScrollY(56);

	ClearObjects();

	for (uint32 i = 0; i < Select.StageCount; ++i)
	{
		DrawObject(tt::FILE_IMAGE_STAGE_MARKER, 0, Select.StageMarkerPos[i].X, Select.StageMarkerPos[i].Y, 0, tt::SPRITE_PRIO_FRONT);
	}

	mm::Vec2i16 Move;

	Move.X = Select.StageMarkerPos[Selection].X - Select.ToraPos.X;
	Move.Y = Select.StageMarkerPos[Selection].Y - 20 - Select.ToraPos.Y;

	if (mm::Math::Abs(Move.X) > 2)
	{
		Move.X = mm::Math::Sign(Move.X) * mm::Math::Abs(Move.X) / 2;
	}

	if (mm::Math::Abs(Move.Y) > 2)
	{
		Move.Y = mm::Math::Sign(Move.Y) * mm::Math::Abs(Move.Y) / 2;
	}

	Select.ToraPos += Move;

	DrawObject(tt::FILE_IMAGE_TORA, 2 + ((FrameCounter / 16) & 0x1), Select.ToraPos.X, Select.ToraPos.Y, 0, tt::SPRITE_PRIO_FRONT + 0x10);
}

void tt::Minigame::PhaseGame()
{
	switch (Step)
	{
		case tt::GameStep_Init:
		{
			Gpu->ClearState();
			Gpu->ClearFront();
			Gpu->SetObjPaletteStart(16);

			StageData = (tt::bin::Stage*)mm::Malloc(MM_TAG_ALLOC(GfMem_Program), 0x10000);
			StageImage = (tt::bin::Image*)mm::Malloc(MM_TAG_ALLOC(GfMem_Program), 0x100000);

			const tt::bin::Archive* BinStageArchive = GetArchiveData<tt::bin::Archive>(BinArchive, tt::FILE_ARCHIVE_STAGE + StageIndex);
			csvb::Data StageCsvb;

			StageCsvb.Initialize(GfMem_Program, GetArchiveData<void>(BinStageArchive, 0), GetArchiveSize(BinStageArchive, 0));

			uint32 StageDataCursor = 0;
			uint32 StageImageCursor = 0;

			StageData->Height = 0;
			StageImage->TileCount = 0;

			for (uint32 i = 0; i < StageCsvb.GetRowCount(); ++i)
			{
				int8 ChanceVal = Rand.IntExc(100);
				const char* PartName = nullptr;

				for (uint32 j = 0; j < StageCsvb.GetColumnCount(i); j += 2)
				{
					ChanceVal -= StageCsvb.GetInt(i, j + 1);

					if (ChanceVal < 0)
					{
						PartName = StageCsvb.GetString(i, j);

						break;
					}
				}

				if (PartName)
				{
					uint32 PartIndex = 1;

					while (true)
					{
						if (mm::Path::GetFileNameWithoutExtension(GetArchiveData<tt::bin::StageFile>(BinStageArchive, PartIndex)->FileName).Equals(PartName))
						{
							break;
						}

						PartIndex += 2;
					}

					const tt::bin::StageFile* BinPartFile = GetArchiveData<tt::bin::StageFile>(BinStageArchive, PartIndex);
					const tt::bin::Image* BinPartImage = GetArchiveData<tt::bin::Image>(BinStageArchive, PartIndex + 1);
					uint32 PartFileSize = GetArchiveSize(BinStageArchive, PartIndex);
					uint32 PartImageSize = GetArchiveSize(BinStageArchive, PartIndex + 1);
					uint32 PartDataOffset;
					uint32 PartImageOffset;

					if (i == 0)
					{
						PartDataOffset = 0;
						PartImageOffset = 0;
					}
					else
					{
						PartDataOffset = sizeof(tt::bin::Stage);
						PartImageOffset = sizeof(tt::bin::Image) + BinPartImage->PaletteSize;
					}

					const tt::bin::Stage* BinPartData = mm::Mem::Offset<tt::bin::Stage>(BinPartFile, sizeof(tt::bin::StageFile));
					uint32 PartDataSize = PartFileSize - sizeof(tt::bin::StageFile);

					mm::Mem::Copy(mm::Mem::Offset(StageData, StageDataCursor), mm::Mem::Offset(BinPartData, PartDataOffset), PartDataSize - PartDataOffset);
					mm::Mem::Copy(mm::Mem::Offset(StageImage, StageImageCursor), mm::Mem::Offset(BinPartImage, PartImageOffset), PartImageSize - PartImageOffset);

					StageDataCursor += PartDataSize - PartDataOffset;
					StageImageCursor += PartImageSize - PartImageOffset;

					if (i != 0)
					{
						StageData->Height += BinPartData->Height;
						StageImage->TileCount += BinPartImage->TileCount;
					}
				}
			}

			const tt::StageInfo& StageInfo = StageInfos[StageIndex];

			Game.ScrollSpeedDown = GAME2SCROLL(StageInfo.SpeedDown);
			Game.ScrollSpeedUp = GAME2SCROLL(-StageInfo.SpeedUp);
			Game.ScrollAccelUp = GAME2SCROLL(-StageInfo.AccelUp) / 4;
			Game.ScrollSpeedUpMax = GAME2SCROLL(-StageInfo.SpeedUpMax);
			Game.ScrollThreshold = StageInfo.Scroll;
			Game.StarRate = StageInfo.StarRate;
			Game.BottleRate = StageInfo.BottleRate;
			Game.BottleValue = StageInfo.BottleValue;
			Game.BonusTime = StageInfo.BonusTime;
			Game.BonusSeaUrchinRate = StageInfo.BonusSeaUrchinRate;
			Game.BonusEtherRate = StageInfo.BonusEtherRate;
			Game.BonusEntryTime = StageInfo.BonusEntryTime;
			Game.ScrollSpeed = Game.ScrollSpeedDown;
			Game.ScrollY = 0;
			Game.ScrollYMax = DRAW2SCROLL((StageData->Height * 16) - tt::SCREEN_HEIGHT);
			Game.TotalTreasureBoxCount = 0;
			Game.TotalEtherCount = 0;

			const tt::bin::Image* BinBgImage = GetArchiveData<tt::bin::Image>(BinArchive, tt::FILE_IMAGE_STAGE_BACKGROUND + (StageIndex % 5));

			LoadData(0x180, mm::Mem::Offset<uint32>(BinBgImage, sizeof(tt::bin::Image) + BinBgImage->PaletteSize), 64, 64);
			LoadPalette(3, BinBgImage);

			uint32 TileIndex = 0x1E0;

			TileIndex += LoadSprite(TileIndex, 4, tt::FILE_IMAGE_UI);
			TileIndex += LoadSprite(TileIndex, 16, tt::FILE_IMAGE_TORA);
			TileIndex += LoadSprite(TileIndex, 17, tt::FILE_IMAGE_AIR_BUBBLE);
			TileIndex += LoadSprite(TileIndex, 18, tt::FILE_IMAGE_ITEMS);
			TileIndex += LoadSprite(TileIndex, 19, tt::FILE_IMAGE_ETHER);
			TileIndex += LoadSprite(TileIndex, 20, tt::FILE_IMAGE_SHARK);
			TileIndex += LoadSprite(TileIndex, 21, tt::FILE_IMAGE_SEA_URCHIN);
			TileIndex += LoadSprite(TileIndex, 22, tt::FILE_IMAGE_TURTLE);
			TileIndex += LoadSprite(TileIndex, 23, tt::FILE_IMAGE_JELLYFISH);
			TileIndex += LoadSprite(TileIndex, 24, tt::FILE_IMAGE_SEA_SLUG);
			TileIndex += LoadSprite(TileIndex, 25, tt::FILE_IMAGE_MONKFISH);
			TileIndex += LoadSprite(TileIndex, 26, tt::FILE_IMAGE_EEL);
			TileIndex += LoadSprite(TileIndex, 27, tt::FILE_IMAGE_CRAB);
			TileIndex += LoadSprite(TileIndex, 28, tt::FILE_IMAGE_TENTACLE);
			TileIndex += LoadSprite(TileIndex, 29, tt::FILE_IMAGE_BONUS);
			TileIndex += LoadSprite(TileIndex, 30, tt::FILE_IMAGE_SHARK_RED);

			Gpu->SetPalette(0, Palette4);
			Gpu->SetPalette(1, Palette2);
			Gpu->SetPalette(2, Palette5);
			Gpu->SetFade(UINT8_MAX);
			Gpu->SetOverlay(mm::Mem::Offset(StageImage, sizeof(tt::bin::Image) + StageImage->PaletteSize), mm::Mem::Offset<mm::Col3b>(StageImage, sizeof(tt::bin::Image)), tt::PLAY_AREA_WIDTH);

			for (uint32 y = 0; y < tt::BACK_SIZE_TILES; ++y)
			{
				for (uint32 x = 0; x < tt::BACK_SIZE_TILES; ++x)
				{
					DrawBack(x, y, 3, 0x180 + mm::Math::Index2D(x % 8, y % 8, 8));
				}
			}

			DrawUi(0, 0, 0, 0x20, tt::UI_WIDTH_TILES, tt::UI_HEIGHT_TILES);

			DrawUiText(33, 1, 1, "SCORE");
			DrawUiText(33, 4, 1, "ETHER");
			DrawUiText(33, 7, 1, "AIR");

			DrawUiSprite(32, 8, tt::FILE_IMAGE_UI, 10);
			DrawUiSprite(33, 8, tt::FILE_IMAGE_UI, 8, 6);
			DrawUiSprite(39, 8, tt::FILE_IMAGE_UI, 9);

			DrawUiSprite(33, 16, tt::FILE_IMAGE_UI, 13, 6);
			DrawUiSprite(33, 28, tt::FILE_IMAGE_UI, 13 | tt::UI_FLIP_Y, 6);
			DrawUiSprite(32, 17, tt::FILE_IMAGE_UI, 14, 1, 11);
			DrawUiSprite(39, 17, tt::FILE_IMAGE_UI, 14 | tt::UI_FLIP_X, 1, 11);
			DrawUiSprite(32, 16, tt::FILE_IMAGE_UI, 15);
			DrawUiSprite(39, 16, tt::FILE_IMAGE_UI, 15 | tt::UI_FLIP_X);
			DrawUiSprite(32, 28, tt::FILE_IMAGE_UI, 15 | tt::UI_FLIP_Y);
			DrawUiSprite(39, 28, tt::FILE_IMAGE_UI, 15 | tt::UI_FLIP_X | tt::UI_FLIP_Y);

			Gpu->SetUiSizeX(-8);
			Gpu->SetUiSizeY(0);

			ClearObjects();

			tt::Player* Player = mm::BaseCast<tt::Player>(AddTask());

			Player->MoveCallback.Bind(this, &tt::Minigame::MovePlayer);
			Player->DrawCallback.Bind(this, &tt::Minigame::DrawPlayer);
			Player->Name = "tora";
			Player->Flip = 0;
			Player->X = DRAW2GAME(128);
			Player->Y = DRAW2GAME(64);
			Player->HitFlags = tt::HitFlag_All;
			Player->HitByFlags = tt::HitFlag_None;
			Player->HitX = -PlayerInfo.HitW;
			Player->HitY = -PlayerInfo.HitH;
			Player->HitW = PlayerInfo.HitW * 2;
			Player->HitH = PlayerInfo.HitH * 2;
			Player->MoveType = tt::PlayerMoveType_Down;
			Player->DamageCounter = 0;
			Player->SpriteIndex = 2;
			Player->Counter = 0;
			Player->bScroll = false;
			Player->AttackCounter = 0;
			Player->bAttackCancel = false;
			Player->InvincibleCounter = 0;
			Player->bWeaponItemPick = false;
			Player->MoveDir = tt::PlayerMoveDir_Down;
			Player->SpeedUp = PlayerInfo.SpeedUp;
			Player->SpeedSide = PlayerInfo.SpeedSide;
			Player->SpeedDown = PlayerInfo.SpeedDown;
			Player->ScrollThreshold = Game.ScrollThreshold;
			Player->AttackX = 0;
			Player->AttackY = 0;
			Player->AttackW = PlayerInfo.AttackW;
			Player->AttackH = PlayerInfo.AttackH;

			Game.Player = Player;

			uint32 StageObjCount = 0;

			for (uint32 y = 0; y < StageData->Height; ++y)
			{
				for (uint32 x = 0; x < StageData->Width; ++x)
				{
					if (uint8 Tile = GetStageTile(x, y))
					{
						if (TILE_IS_ENEMY(Tile) or TILE_IS_TREASURE(Tile) or TILE_IS_CRYSTAL(Tile))
						{
							tt::StageObj& StageObj = Game.StageObjects[StageObjCount++];

							StageObj.Tile = Tile;
							StageObj.X = (x * 16) + 8;
							StageObj.Y = (y * 16) + 8;

							if (TILE_IS_TREASURE(Tile))
							{
								if (TreasureBoxInfos[TILE_TREASUREID(Tile)].Type != tt::TreasureBoxType_WeaponUpgrade)
								{
									Game.TotalTreasureBoxCount++;
								}
							}
							else if (TILE_IS_CRYSTAL(Tile))
							{
								Game.TotalEtherCount++;
							}
						}
					}
				}
			}

			Game.StageObjects[StageObjCount].Tile = 0;
			Game.EndTreasureBox = nullptr;

			for (uint32 i = 0; i < tt::STAGE_OBJECT_MAX; ++i)
			{
				const tt::StageObj& StageObj = Game.StageObjects[i];

				if (not StageObj.Tile)
				{
					break;
				}

				if (tt::TaskBase* Task = AddTask())
				{
					if (TILE_IS_ENEMY(StageObj.Tile))
					{
						const tt::EnemyInfo& EnemyInfo = EnemyInfos[TILE_ENEMYID(StageObj.Tile)];
						tt::Enemy* Enemy = mm::BaseCast<tt::Enemy>(Task);

						Enemy->MoveCallback.Bind(this, &tt::Minigame::MoveEnemy);
						Enemy->DrawCallback.Bind(this, &tt::Minigame::DrawEnemy);
						Enemy->Name = EnemyInfo.Name;
						Enemy->X = DRAW2GAME(1024);
						Enemy->Y = DRAW2GAME(0);
						Enemy->Flip = 0;
						Enemy->HitFlags = tt::HitFlag_Enemy;
						Enemy->HitByFlags = tt::HitFlag_None;
						Enemy->HitX = -EnemyInfo.HitW;
						Enemy->HitY = -EnemyInfo.HitH;
						Enemy->HitW = EnemyInfo.HitW * 2;
						Enemy->HitH = EnemyInfo.HitH * 2;
						Enemy->Tile = StageObj.Tile;
						Enemy->Counter = 0;
						Enemy->MoveDir = tt::EnemyMoveDir_None;
						Enemy->MoveCounter = Rand.Int(UINT8_MAX);
						Enemy->DamageCounter = 0;
						Enemy->AbsX = DRAW2GAME(StageObj.X);
						Enemy->AbsY = DRAW2GAME(StageObj.Y);
						Enemy->SpeedX = 0;
						Enemy->SpeedY = 0;
						Enemy->StartX = Enemy->AbsX;
						Enemy->StartY = Enemy->AbsY;
						Enemy->Speed = EnemyInfo.Speed;
						Enemy->Range = EnemyInfo.Range;
						Enemy->Search = EnemyInfo.Search;
						Enemy->ActSpeed = EnemyInfo.ActSpeed;
						Enemy->Hp = EnemyInfo.Hp;
						Enemy->BackSpeed = EnemyInfo.BackSpeed;
						Enemy->BackTime = EnemyInfo.BackTime;
						Enemy->Attack = EnemyInfo.Attack;
						Enemy->Score = EnemyInfo.Score;
						Enemy->MoveType = EnemyInfo.MoveType;
						Enemy->HitType = EnemyInfo.HitType;

						static uint8 FileTable[] =
						{
							tt::FILE_IMAGE_SHARK,
							tt::FILE_IMAGE_SEA_URCHIN,
							tt::FILE_IMAGE_TURTLE,
							tt::FILE_IMAGE_JELLYFISH,
							tt::FILE_IMAGE_SEA_SLUG,
							tt::FILE_IMAGE_MONKFISH,
							tt::FILE_IMAGE_EEL,
							tt::FILE_IMAGE_CRAB,
							tt::FILE_IMAGE_TENTACLE,
							tt::FILE_IMAGE_BONUS,
							tt::FILE_IMAGE_SHARK_RED,
							tt::FILE_MAX,
						};

						Enemy->FileIndex = FileTable[EnemyInfo.ResourceId];

						if (Enemy->MoveType == tt::EnemyMoveType_Tentacle)
						{
							mm::Mem::Zero(&Enemy->Tentacle, sizeof(Enemy->Tentacle));

							Enemy->Tentacle.Segments[1].X = 16;
							Enemy->Tentacle.Segments[2].X = 32;
							Enemy->Tentacle.Segments[3].X = 48;
						}
					}
					else if (TILE_IS_TREASURE(StageObj.Tile) or TILE_IS_CRYSTAL(StageObj.Tile))
					{
						tt::Item* Item = mm::BaseCast<tt::Item>(Task);

						Item->MoveCallback.Bind(this, &tt::Minigame::MoveItem);
						Item->DrawCallback.Bind(this, &tt::Minigame::DrawItem);
						Item->Name = "item";
						Item->X = DRAW2GAME(1024);
						Item->Y = DRAW2GAME(0);
						Item->Flip = 0;
						Item->HitFlags = tt::HitFlag_Item;
						Item->HitByFlags = tt::HitFlag_None;
						Item->HitX = -10;
						Item->HitY = -10;
						Item->HitW = 20;
						Item->HitH = 20;
						Item->Tile = StageObj.Tile;
						Item->State = tt::ItemState_Spawn;
						Item->Counter = 0;
						Item->AbsX = DRAW2GAME(StageObj.X);
						Item->AbsY = DRAW2GAME(StageObj.Y);

						if (TILE_IS_TREASURE(StageObj.Tile))
						{
							Item->Score = 0;

							if (TreasureBoxInfos[TILE_TREASUREID(StageObj.Tile)].Type == tt::TreasureBoxType_Big)
							{
								Game.EndTreasureBox = Item;

								Item->HitW = 36;
								Item->HitH = 36;
							}
						}
						else if (TILE_IS_CRYSTAL(StageObj.Tile))
						{
							Item->Score = CrystalInfos[TILE_CRYSTALID(StageObj.Tile)].Score;
						}
					}
				}
			}

			SaveData.TotalPlay++;

			Game.HpAnimCounter = 0;
			Game.ScoreAnimCounter = 0;
			Game.Hp = PlayerInfo.Hp;
			Game.HpAnim = PlayerInfo.Hp;
			Game.Ether = 0;
			Game.BonusEther = 0;
			Game.Score = 0;
			Game.ScoreAnim = 0;

			for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
			{
				Game.CollectedTreasureBoxes[i].TreasureBoxId = NO_INDEX;
			}

			Game.WeaponUpgrade = nullptr;
			Game.Counter = 60;
			Step = tt::GameStep_StartDescent;

			PlayBgm(1);

			break;
		}
		case tt::GameStep_Descent:
		case tt::GameStep_StartAscent:
		case tt::GameStep_Ascent:
		case tt::GameStep_StartDescent:
		{
			if (not Game.Hp)
			{
				Step = tt::GameStep_Over;
				Game.Counter = 60;
				Game.Player->HitFlags = tt::HitFlag_None;
			}
			else
			{
				switch (Step)
				{
					case tt::GameStep_Descent:
					{
						if (Game.ScrollThreshold)
						{
							if (Game.Player->bScroll)
							{
								Game.PlayerScrollTime = mm::Math::Min(Game.PlayerScrollTime + 1, 8);
							}
							else
							{
								Game.PlayerScrollTime = mm::Math::Max(Game.PlayerScrollTime - 1, 0);
							}

							Game.ScrollSpeed = ((Game.PlayerScrollTime * Game.Player->SpeedDown) & 0xFFFFFF) << 5;
						}

						Game.ScrollY += Game.ScrollSpeed;

						if (Game.ScrollY >= Game.ScrollYMax)
						{
							Game.Player->ScrollThreshold = 0;

							Game.ScrollY = Game.ScrollYMax;

							if (not Game.EndTreasureBox or Game.EndTreasureBox->State != tt::ItemState_Spawn)
							{
								Game.Player->SpriteIndex = 8;
								Game.Player->Flip = 0;
								Game.Player->MoveType = tt::PlayerMoveType_Up;
								Game.Counter = 60;
								Step = tt::GameStep_StartAscent;
							}
						}

						break;
					}
					case tt::GameStep_StartAscent:
					{
						Game.Counter--;

						if (Game.Counter == 1)
						{
							Game.ScrollSpeed = Game.ScrollSpeedUp;
							Step = tt::GameStep_Ascent;

							PlayBgm(2);
						}

						break;
					}
					case tt::GameStep_Ascent:
					{
						Game.ScrollY += Game.ScrollSpeed;
						Game.ScrollSpeed = mm::Math::Max(Game.ScrollSpeed + Game.ScrollAccelUp, Game.ScrollSpeedUpMax);

						if (Game.ScrollY < 0)
						{
							PlaySe(15);

							Game.Player->SpriteIndex = 8;
							Game.Player->Flip = 0;
							Game.Player->MoveType = tt::PlayerMoveType_Float;
							Game.Player->HitFlags = tt::HitFlag_None;
							Game.ScrollY = 0;
							Game.Counter = 60;
							Step = tt::GameStep_Clear;
						}

						break;
					}
					case tt::GameStep_StartDescent:
					{
						Game.Counter--;

						if (Game.Counter == 1)
						{
							Game.ScrollSpeed = Game.ScrollSpeedDown;
							Step = tt::GameStep_Descent;
						}

						break;
					}
				}

				Gpu->SetFrontScrollY(SCROLL2DRAW(Game.ScrollY));
				Gpu->SetBackScrollY(SCROLL2DRAW(Game.ScrollY / 2));

				MoveGame();
			}

			break;
		}
		case tt::GameStep_Over:
		case tt::GameStep_Clear:
		{
			if (Step == tt::GameStep_Clear)
			{
				Game.Player->Y -= DRAW2GAME(4);
			}

			Game.Counter--;

			if (not Game.Counter)
			{
				Step = tt::GameStep_FadeOut;
			}

			MoveGame();

			break;
		}
		case tt::GameStep_FadeOut:
		{
			MoveGame();

			if (FadeOut())
			{
				TaskSystem->Reset();

				mm::SafeFree(GfMem_Program, StageData);
				mm::SafeFree(GfMem_Program, StageImage);

				Gpu->ClearOverlay();

				if (Game.Hp)
				{
					Phase = tt::Phase_Clear;
					Step = tt::ClearStep_Init;
					Selection = Rand.IntExc(0, 4);
				}
				else
				{
					Phase = tt::Phase_Over;
					Step = tt::OverStep_Init;
					Selection = Rand.IntExc(4, 8);
				}
			}

			break;
		}
		case tt::GameStep_BonusEnter:
		{
			MoveGame();

			if (FadeOut())
			{
				Step = tt::GameStep_Bonus;
				Bonus.Time = Game.BonusTime;
				Bonus.bForceEnd = false;
				Bonus.SavedX = GAME2DRAW(Game.Player->X);
				Bonus.SavedY = GAME2DRAW(Game.Player->Y);
				Bonus.SavedScrollThreshold = Game.Player->ScrollThreshold;
				Game.Player->X = DRAW2GAME(tt::BONUS_AREA_OFFSET + (tt::PLAY_AREA_WIDTH / 2));
				Game.Player->Y = DRAW2GAME(128);
				Game.Player->ScrollThreshold = 0;
				Game.Player->InvincibleCounter = 0;

				Gpu->SetObjScrollX(-tt::BONUS_AREA_OFFSET);
				Gpu->SetOverlayEnable(false);

				if (tt::Enemy* BonusEnemy = mm::BaseCast<tt::Enemy>(AddTask()))
				{
					BonusEnemy->MoveCallback.Bind(this, &tt::Minigame::MoveEnemy);
					BonusEnemy->DrawCallback.Bind(this, &tt::Minigame::DrawEnemy);
					BonusEnemy->Name = "senzo";
					BonusEnemy->X = DRAW2GAME(tt::BONUS_AREA_OFFSET);
					BonusEnemy->Y = DRAW2GAME(0);
					BonusEnemy->Flip = 0;
					BonusEnemy->HitFlags = tt::HitFlag_Enemy;
					BonusEnemy->HitByFlags = tt::HitFlag_None;
					BonusEnemy->HitX = -8;
					BonusEnemy->HitY = -8;
					BonusEnemy->HitW = 16;
					BonusEnemy->HitH = 16;
					BonusEnemy->Tile = TILE_ID_ENEMY_END - 1;
					BonusEnemy->Counter = 0;
					BonusEnemy->MoveType = tt::EnemyMoveType_None;
					BonusEnemy->MoveDir = tt::EnemyMoveDir_None;
					BonusEnemy->MoveCounter = Rand.Int(UINT8_MAX);
					BonusEnemy->DamageCounter = 0;
					BonusEnemy->AbsX = DRAW2GAME(tt::BONUS_AREA_OFFSET + (tt::PLAY_AREA_WIDTH / 2));
					BonusEnemy->AbsY = SCROLL2GAME(Game.ScrollY) + DRAW2GAME(32);
					BonusEnemy->SpeedX = 0;
					BonusEnemy->SpeedY = 0;
					BonusEnemy->StartX = BonusEnemy->AbsX;
					BonusEnemy->StartY = BonusEnemy->AbsY;
					BonusEnemy->Speed = 0;
					BonusEnemy->Range = 0;
					BonusEnemy->Search = 0;
					BonusEnemy->ActSpeed = 0;
					BonusEnemy->HitType = tt::EnemyHitType_Never;
					BonusEnemy->Score = 0;
					BonusEnemy->FileIndex = tt::FILE_IMAGE_BONUS;
				}
			}

			break;
		}
		case tt::GameStep_Bonus:
		{
			if (Bonus.Time > 90 and not (Bonus.Time & 0x3))
			{
				if (tt::Enemy* BonusEnemy = mm::BaseCast<tt::Enemy>(AddTask()))
				{
					BonusEnemy->MoveCallback.Bind(this, &tt::Minigame::MoveEnemy);
					BonusEnemy->DrawCallback.Bind(this, &tt::Minigame::DrawEnemy);
					BonusEnemy->Name = "bonus";
					BonusEnemy->X = DRAW2GAME(tt::BONUS_AREA_OFFSET);
					BonusEnemy->Y = DRAW2GAME(0);
					BonusEnemy->Flip = 0;
					BonusEnemy->HitFlags = tt::HitFlag_Enemy;
					BonusEnemy->HitByFlags = tt::HitFlag_None;
					BonusEnemy->HitX = -8;
					BonusEnemy->HitY = -8;
					BonusEnemy->HitW = 16;
					BonusEnemy->HitH = 16;
					BonusEnemy->Tile = TILE_ID_ENEMY_END - 1;
					BonusEnemy->Counter = 0;
					BonusEnemy->MoveType = tt::EnemyMoveType_BonusSpawn;
					BonusEnemy->MoveDir = tt::EnemyMoveDir_BonusSpawn;
					BonusEnemy->MoveCounter = Rand.Int(UINT8_MAX);
					BonusEnemy->DamageCounter = 0;
					BonusEnemy->AbsX = DRAW2GAME(tt::BONUS_AREA_OFFSET + (tt::PLAY_AREA_WIDTH / 2));
					BonusEnemy->AbsY = SCROLL2GAME(Game.ScrollY) + DRAW2GAME(32);
					BonusEnemy->SpeedX = Rand.Int(-512, 512);
					BonusEnemy->SpeedY = -1024;
					BonusEnemy->StartX = BonusEnemy->AbsX;
					BonusEnemy->StartY = BonusEnemy->AbsY;
					BonusEnemy->Speed = 64;
					BonusEnemy->Range = 0;
					BonusEnemy->Search = 0;
					BonusEnemy->ActSpeed = 0;
					BonusEnemy->HitType = tt::EnemyHitType_Never;

					if (Rand.IntExc(10000) < Game.BonusSeaUrchinRate)
					{
						BonusEnemy->Score = 0;
						BonusEnemy->FileIndex = tt::FILE_IMAGE_SEA_URCHIN;
					}
					else
					{
						BonusEnemy->Score = Game.BonusEtherRate;
						BonusEnemy->FileIndex = tt::FILE_IMAGE_ETHER;
					}
				}
			}

			Bonus.Time--;

			if (not Bonus.Time or Bonus.bForceEnd)
			{
				Step = tt::GameStep_BonusExitStart;
				Game.Player->HitFlags = tt::HitFlag_None;
			}

			MoveGame();
			FadeIn();

			break;
		}
		case tt::GameStep_BonusExitStart:
		{
			MoveGame();

			if (FadeOut())
			{
				Step = tt::GameStep_BonusExitEnd;
				Game.Player->X = DRAW2GAME(Bonus.SavedX);
				Game.Player->Y = DRAW2GAME(Bonus.SavedY);
				Game.Player->ScrollThreshold = Bonus.SavedScrollThreshold;

				Gpu->SetObjScrollX(0);
				Gpu->SetOverlayEnable(true);
			}

			break;
		}
		case tt::GameStep_BonusExitEnd:
		{
			MoveGame();

			if (FadeIn())
			{
				Step = Bonus.SavedStep;
				Game.Player->InvincibleCounter = 90;
				Game.Player->HitFlags = tt::HitFlag_All;
			}

			break;
		}
	}

	if (Game.ScoreAnimCounter)
	{
		Game.ScoreAnim += (Game.ScoreAnimCounter + Game.Score - 1 - Game.ScoreAnim) / Game.ScoreAnimCounter;
		Game.ScoreAnimCounter--;
	}

	Game.ScoreAnim = mm::Math::Min(Game.ScoreAnim, 999999);

	DrawUiNumber(33, 2, 1, Game.ScoreAnim, Game.bEasyMode);
	DrawUiNumber(33, 5, 1, Game.Ether + Game.BonusEther);

	if (Game.HpAnimCounter)
	{
		Game.HpAnim += (Game.HpAnimCounter + Game.Hp - 1 - Game.HpAnim) / Game.HpAnimCounter;
		Game.HpAnimCounter--;
	}

	uint32 Hp = mm::Math::Min(Game.Hp, PlayerInfo.Hp);
	uint32 HpAnim = mm::Math::Clamp(Game.HpAnim, Game.Hp, PlayerInfo.Hp);
	int32 HpRatio = 48 * Hp / PlayerInfo.Hp;
	int32 HpAnimRatio = 48 * HpAnim / PlayerInfo.Hp;

	if (Hp > 0 and HpRatio == 0)
	{
		HpRatio++;
	}
	else if (Hp < PlayerInfo.Hp and HpRatio == 48)
	{
		HpRatio--;
	}

	if (HpAnim > 0 and HpAnimRatio == 0)
	{
		HpAnimRatio++;
	}
	else if (HpAnim < PlayerInfo.Hp and HpAnimRatio == 48)
	{
		HpAnimRatio--;
	}

	for (uint32 i = 0; i < 6; ++i)
	{
		int32 Row = mm::Math::Clamp(HpRatio, 0, 8);
		int32 Col = mm::Math::Clamp(HpAnimRatio - HpRatio, 0, 8 - Row);

		static constexpr uint8 SpriteTable[][9] =
		{
			{  8, 23, 22, 21, 20, 19, 18, 17, 16 },
			{  7, 30, 29, 28, 27, 26, 25, 24,  0 },
			{  6, 36, 35, 34, 33, 32, 31,  0,  0 },
			{  5, 41, 40, 39, 38, 37,  0,  0,  0 },
			{  4, 45, 44, 43, 42,  0,  0,  0,  0 },
			{  3, 48, 47, 46,  0,  0,  0,  0,  0 },
			{  2, 50, 49,  0,  0,  0,  0,  0,  0 },
			{  1, 51,  0,  0,  0,  0,  0,  0,  0 },
			{  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		};

		DrawUiSprite(33 + i, 8, tt::FILE_IMAGE_UI, SpriteTable[Row][Col]);

		HpRatio = mm::Math::Max(HpRatio, 8) - 8;
		HpAnimRatio = mm::Math::Max(HpAnimRatio, 8) - 8;
	}

	float Pitch;

	if (Game.Hp and Game.Hp < (PlayerInfo.Hp / 10))
	{
		Pitch = 1.5f;
	}
	else
	{
		Pitch = 1.0f;
	}

	fw::SoundManager::Get().SetPitch(BgmHandle, Pitch, 0.0f);

	ClearObjects();

	TaskSystem->Draw();
}

void tt::Minigame::PhaseClear()
{
	switch (Step)
	{
		case tt::ClearStep_Init:
		{
			Gpu->ClearState();
			Gpu->ClearFront();
			Gpu->ClearBack();

			PlayBgm(3);

			LoadSprite(0x1E0, 7, tt::FILE_IMAGE_REWARDS);

			Gpu->SetPalette(1, Palette2);

			SetupCellAnime(Selection);
			LoadPalette(2, CellAnimeImage);
			LoadSprite(0x80, 0, tt::FILE_IMAGE_TITLE);

			Gpu->SetPalette(0, 0, mm::Col3b(0, 0, 0));

			for (uint32 y = 0; y < 5; ++y)
			{
				for (uint32 x = 0; x < 40; ++x)
				{
					DrawFront(x, 1 + y, 0, 0x80 + ClearArt[mm::Math::Index2D(y, x, 40)]);
				}
			}

			for (uint32 y = 0; y < 8; ++y)
			{
				for (uint32 x = 0; x < 8; ++x)
				{
					DrawFront(2 + x, 9 + y, 2, 0x140 + mm::Math::Index2D(x, y, 8));
				}
			}

			SetFade(0);

			SaveData.TotalClear++;

			mm::Mem::Zero(Clear.BadgeStates);

			Clear.bHpBadge = Game.Hp == PlayerInfo.Hp;
			Clear.bEtherBadge = Game.Ether == Game.TotalEtherCount;
			Game.Ether += Game.BonusEther;

			uint32 TreasureBoxCount = 0;

			for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
			{
				if (Game.CollectedTreasureBoxes[i].TreasureBoxId != NO_INDEX)
				{
					TreasureBoxCount++;
				}
			}

			Clear.bTreasureBadge = TreasureBoxCount == Game.TotalTreasureBoxCount;
			Clear.bPerfectBadge = Clear.bHpBadge and Clear.bEtherBadge and Clear.bTreasureBadge;
			Clear.bNoKillBadge = not Game.Kills;
			Clear.EtherCrystalItemId = 0;

			for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
			{
				Clear.TreasureBoxIds[i] = NO_INDEX;
				Clear.TreasureBoxStates[i] = 0;
			}

			uint32 Index = 1;

			for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
			{
				uint8 TreasureBoxId = Game.CollectedTreasureBoxes[i].TreasureBoxId;

				if (TreasureBoxId != NO_INDEX)
				{
					if (TreasureBoxInfos[TreasureBoxId].Type == tt::TreasureBoxType_Small)
					{
						Clear.TreasureBoxIds[Index++] = TreasureBoxId;
					}
					else
					{
						Clear.TreasureBoxIds[0] = TreasureBoxId;
					}
				}
			}

			for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
			{
				if (Clear.TreasureBoxIds[i] != NO_INDEX)
				{
					Clear.TreasureBoxStates[i] = 1;
				}
			}

			Step = tt::ClearStep_FadeIn;

			break;
		}
		case tt::ClearStep_FadeIn:
		{
			if (FadeIn())
			{
				Clear.Index = 0;
				Clear.Counter = 30;
				Step = tt::ClearStep_Score;
			}

			break;
		}
		case tt::ClearStep_Score:
		{
			if (Clear.Counter)
			{
				Clear.Counter--;

				DrawFrontText(14, 12, 1, "SCORE:");
				DrawFrontNumber(20, 12, 1, Game.Score, Game.bEasyMode);
			}
			else
			{
				if (Clear.bHpBadge)
				{
					PlaySe(6);

					Clear.BadgeStates[0] = 1;
					Clear.ScoreAnim = HpBadgeMultiplier * Game.Score / 100;
					Clear.Index = 0;
					Clear.Counter = 30;
					Step = tt::ClearStep_HpBadge;
				}
				else
				{
					Clear.Counter = 30;
					Step = tt::ClearStep_Ether;
				}
			}

			break;
		}
		case tt::ClearStep_HpBadge:
		{
			if (Clear.Index < 99)
			{
				if (Clear.Counter)
				{
					Clear.Counter--;
				}
				else
				{
					if (Clear.Index == 2)
					{
						Clear.Index = 99;
					}

					Clear.Index++;
					Clear.Counter = 30;
				}

				if (Clear.Index == 1)
				{
					uint32 ScoreAdd = (Clear.ScoreAnim + Clear.Counter) / (Clear.Counter + 1);

					Game.Score += ScoreAdd;
					Clear.ScoreAnim -= ScoreAdd;

					PlaySe(10);
				}

				DrawFrontNumber(20, 12, 1, Game.Score, Game.bEasyMode);
				DrawFrontText(27, 12, 1, "+");
				DrawFrontNumber(28, 12, 1, Clear.ScoreAnim);
				DrawFrontText(29, 13, 1, "NO DAMAGE");
			}
			else
			{
				ClearFront(27, 12, 13, 2);

				Clear.Counter = 30;
				Step = tt::ClearStep_Ether;
			}

			break;
		}
		case tt::ClearStep_Ether:
		{
			if (Clear.Counter)
			{
				Clear.Counter--;

				DrawFrontText(14, 15, 1, "ETHER:");
				DrawFrontNumber(20, 15, 1, Game.Ether);
			}
			else
			{
				if (Clear.bEtherBadge)
				{
					PlaySe(6);

					Clear.BadgeStates[1] = 1;
					Clear.EtherAnim = EtherBadgeMultiplier * Game.Ether / 100;
					Clear.Index = 0;
					Clear.Counter = 30;
					Step = tt::ClearStep_EtherBadge;
				}
				else
				{
					Clear.EtherAnim = 0;
					Clear.Index = 0;
					Clear.Counter = 30;
					Step = tt::ClearStep_Treasure1;
				}
			}

			break;
		}
		case tt::ClearStep_EtherBadge:
		{
			if (Clear.Index < 99)
			{
				if (Clear.Counter)
				{
					Clear.Counter--;
				}
				else
				{
					if (Clear.Index == 2)
					{
						Clear.Index = 99;
					}

					Clear.Index++;
					Clear.Counter = 30;
				}

				if (Clear.Index == 1)
				{
					uint32 EtherAdd = (Clear.EtherAnim + Clear.Counter) / (Clear.Counter + 1);

					Game.Ether += EtherAdd;
					Clear.EtherAnim -= EtherAdd;

					PlaySe(10);
				}

				DrawFrontNumber(20, 15, 1, Game.Ether);
				DrawFrontText(27, 15, 1, "+");
				DrawFrontNumber(28, 15, 1, Clear.EtherAnim);
				DrawFrontText(29, 16, 1, "COMPLETE");
			}
			else
			{
				ClearFront(27, 15, 13, 2);

				Clear.EtherAnim = 0;
				Clear.Index = 0;
				Clear.Counter = 30;
				Step = tt::ClearStep_Treasure1;
			}

			break;
		}
		case tt::ClearStep_Treasure1:
		{
			if (Clear.Counter)
			{
				Clear.Counter--;

				if (not Clear.Counter)
				{
					Clear.Counter = 6;

					if (Clear.Index == 0 and Clear.TreasureBoxIds[0] == NO_INDEX and Clear.TreasureBoxIds[1] != NO_INDEX)
					{
						Clear.Index = 1;
					}

					if (Clear.TreasureBoxIds[Clear.Index] != NO_INDEX)
					{
						PlaySe(8);

						Clear.TreasureBoxStates[Clear.Index] = 2;
						Clear.Index++;
					}
					else
					{
						if (Clear.bTreasureBadge)
						{
							Clear.BadgeStates[2] = 1;

							DrawFrontText(10, 20, 1, "TREASURE COMPLETE !!");

							if (Clear.TreasureBoxIds[0] != NO_INDEX)
							{
								uint16 DummyItemId;

								RedeemTreasureBox(Clear.TreasureBoxIds[0], DummyItemId, &Clear.EtherCrystalItemId);

								Clear.EtherAnim = EtherCrystalInfos[Clear.EtherCrystalItemId - GfHanaCrystalItemId_START].Score;

								if (Clear.EtherCrystalItemId)
								{
									DrawFrontText(27, 15, 1, "+");
									DrawFrontNumber(28, 15, 1, Clear.EtherAnim);
									DrawFrontText(29, 16, 1, "TREASURE");
								}
							}
							else
							{
								Clear.EtherCrystalItemId = 0;
							}
						}

						Clear.Index = 0;
						Clear.Counter = 30;
						Step = tt::ClearStep_Treasure2;
					}
				}
			}

			break;
		}
		case tt::ClearStep_Treasure2:
		{
			if (Clear.Counter)
			{
				Clear.Counter--;

				if (not Clear.Counter)
				{
					Clear.Counter = 10;

					if (Clear.Index == 0 and Clear.TreasureBoxIds[0] == NO_INDEX and Clear.TreasureBoxIds[1] != NO_INDEX)
					{
						Clear.Index = 1;
					}

					if (Clear.TreasureBoxIds[Clear.Index] != NO_INDEX)
					{
						PlaySe(6);

						uint16 ItemId;
						uint16 DummyEtherCrystalItemId;

						RedeemTreasureBox(Clear.TreasureBoxIds[Clear.Index], ItemId, Clear.bPerfectBadge ? &DummyEtherCrystalItemId : nullptr);

						if (not ItemId)
						{
							Clear.TreasureBoxStates[Clear.Index] = 1;
						}
						else if (mm::Math::IsWithin(ItemId, GfHanaCrystalItemId_START, GfHanaCrystalItemId_END))
						{
							Clear.EtherAnim += EtherCrystalInfos[ItemId - GfHanaCrystalItemId_START].Score;
							Clear.TreasureBoxStates[Clear.Index] = 3;
						}
						else
						{
							if (mm::Math::IsWithin(ItemId, GfCoreCrystalItemId_START, GfCoreCrystalItemId_END))
							{
								Clear.TreasureBoxStates[Clear.Index] = 13;
							}
							else
							{
								Clear.TreasureBoxStates[Clear.Index] = 4;
							}

							bool bFound = false;

							for (uint32 i = 0; i < Clear.ResultItems.GetSize(); ++i)
							{
								if (Clear.ResultItems[i].ItemId == ItemId)
								{
									Clear.ResultItems[i].Count++;

									bFound = true;

									break;
								}
							}

							if (not bFound and not Clear.ResultItems.IsFull())
							{
								tt::ResultItem& Item = Clear.ResultItems.Add();

								Item.ItemId = ItemId;
								Item.Count = 1;
							}
						}

						Clear.Index++;
					}
					else
					{
						Clear.Index = 0;
						Clear.Counter = 30;
						Step = tt::ClearStep_Treasure3;
					}
				}
			}

			DrawFrontNumber(20, 15, 1, Game.Ether);
			DrawFrontText(27, 15, 1, "+");
			DrawFrontNumber(28, 15, 1, Clear.EtherAnim);
			DrawFrontText(29, 16, 1, "TREASURE");

			break;
		}
		case tt::ClearStep_Treasure3:
		{
			if (Clear.Index < 99)
			{
				if (Clear.Counter)
				{
					Clear.Counter--;
				}
				else
				{
					if (Clear.Index == 2)
					{
						Clear.Index = 99;
					}

					Clear.Index++;
					Clear.Counter = 30;
				}

				if (Clear.Index == 1)
				{
					uint32 EtherAdd = (Clear.EtherAnim + Clear.Counter) / (Clear.Counter + 1);

					Game.Ether += EtherAdd;
					Clear.EtherAnim -= EtherAdd;

					PlaySe(10);
				}

				DrawFrontNumber(20, 15, 1, Game.Ether);
				DrawFrontText(27, 15, 1, "+");
				DrawFrontNumber(28, 15, 1, Clear.EtherAnim);
				DrawFrontText(29, 16, 1, "TREASURE");
			}
			else
			{
				ClearFront(27, 15, 13, 2);

				if (Clear.bPerfectBadge)
				{
					PlaySe(6);

					Clear.BadgeStates[3] = 1;
					Clear.ScoreAnim = PerfectBadgeMultiplier * Game.Score / 100;
					Clear.EtherAnim = EtherCrystalInfos[GfHanaCrystalItemId_Perfect - GfHanaCrystalItemId_START].Score;
					Clear.Index = 0;
					Clear.Counter = 30;
					Step = tt::ClearStep_PerfectBadge;
				}
				else
				{
					Clear.Index = 0;
					Clear.Counter = 30;
					Step = tt::ClearStep_NoKillCheck;
				}
			}

			break;
		}
		case tt::ClearStep_PerfectBadge:
		{
			if (Clear.Index < 99)
			{
				if (Clear.Counter)
				{
					Clear.Counter--;
				}
				else
				{
					if (Clear.Index == 2)
					{
						Clear.Index = 99;
					}

					Clear.Index++;
					Clear.Counter = 30;
				}

				if (Clear.Index == 1)
				{
					uint32 ScoreAdd = (Clear.ScoreAnim + Clear.Counter) / (Clear.Counter + 1);
					uint32 EtherAdd = (Clear.EtherAnim + Clear.Counter) / (Clear.Counter + 1);

					Game.Score += ScoreAdd;
					Game.Ether += EtherAdd;
					Clear.ScoreAnim -= ScoreAdd;
					Clear.EtherAnim -= EtherAdd;

					PlaySe(10);
				}

				DrawFrontNumber(20, 12, 1, Game.Score, Game.bEasyMode);
				DrawFrontText(27, 12, 1, "+");
				DrawFrontNumber(28, 12, 1, Clear.ScoreAnim);
				DrawFrontText(29, 13, 1, "PERFECT");
				DrawFrontNumber(20, 15, 1, Game.Ether);
				DrawFrontText(27, 15, 1, "+");
				DrawFrontNumber(28, 15, 1, Clear.EtherAnim);
				DrawFrontText(29, 16, 1, "PERFECT");
			}
			else
			{
				ClearFront(27, 12, 13, 5);

				Clear.Index = 0;
				Clear.Counter = 30;
				Step = tt::ClearStep_NoKillCheck;
			}

			break;
		}
		case tt::ClearStep_NoKillCheck:
		{
			if (Clear.bNoKillBadge)
			{
				PlaySe(6);

				Clear.BadgeStates[4] = 1;
				Clear.ScoreAnim = NoKillBadgeMultiplier * Game.Score / 100;
				Clear.Index = 0;
				Clear.Counter = 30;
				Step = tt::ClearStep_NoKillBadge;
			}
			else
			{
				Clear.Index = 0;
				Clear.Counter = 30;
				Step = tt::ClearStep_WaitInput;
			}

			break;
		}
		case tt::ClearStep_NoKillBadge:
		{
			if (Clear.Index < 99)
			{
				if (Clear.Counter)
				{
					Clear.Counter--;
				}
				else
				{
					if (Clear.Index == 2)
					{
						Clear.Index = 99;
					}

					Clear.Index++;
					Clear.Counter = 30;
				}

				if (Clear.Index == 1)
				{
					uint32 ScoreAdd = (Clear.ScoreAnim + Clear.Counter) / (Clear.Counter + 1);

					Game.Score += ScoreAdd;
					Clear.ScoreAnim -= ScoreAdd;

					PlaySe(10);
				}

				DrawFrontNumber(20, 12, 1, Game.Score, Game.bEasyMode);
				DrawFrontText(27, 12, 1, "+");
				DrawFrontNumber(28, 12, 1, Clear.ScoreAnim);
				DrawFrontText(29, 13, 1, "NO KILL");
			}
			else
			{
				ClearFront(27, 12, 13, 2);

				Clear.Counter = 30;
				Step = tt::ClearStep_WaitInput;
			}

			break;
		}
		case tt::ClearStep_WaitInput:
		{
			if (ButtonDown.Test(ml::PadButton_A))
			{
				PlaySe(11);

				Step = tt::ClearStep_FadeOut;
			}

			break;
		}
		case tt::ClearStep_FadeOut:
		{
			if (FadeOut())
			{
				Phase = tt::Phase_Name;
				Step = tt::NameStep_Init;
			}

			break;
		}
	}

	UpdateCellAnime();
	ClearObjects();

	for (uint32 i = 0; i < 4; ++i)
	{
		uint32 SpriteIndex = 4;

		if (Clear.BadgeStates[i])
		{
			SpriteIndex = 5 + i;
		}

		DrawObject(tt::FILE_IMAGE_REWARDS, SpriteIndex, 112 + (48 * i), 72, 0, tt::SPRITE_PRIO_FRONT);
	}

	if (Clear.BadgeStates[4])
	{
		DrawObject(tt::FILE_IMAGE_REWARDS, 9, 304, 72, 0, tt::SPRITE_PRIO_FRONT);
	}

	for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
	{
		if (uint8 ItemState = Clear.TreasureBoxStates[i])
		{
			uint32 SpriteIndex = ItemState;

			if (i == 0 and ItemState < 3)
			{
				SpriteIndex += 10;
			}

			static constexpr uint8 TreasurePosTable[][2] =
			{
				{  28, 102 },
				{  58,  94 },
				{  84,  94 },
				{ 110,  94 },
				{ 136,  94 },
				{  58, 110 },
				{  84, 110 },
				{ 110, 110 },
				{ 136, 110 },
				{  17,  94 },
				{  17,  94 },
				{  17,  94 },
				{  17,  94 },
				{  17,  94 },
				{  17,  94 },
				{  17,  94 },
			};

			DrawObject(tt::FILE_IMAGE_REWARDS, SpriteIndex - 1, TreasurePosTable[i][0] * 2, TreasurePosTable[i][1] * 2, 0, tt::SPRITE_PRIO_FRONT);
		}
	}

	if (Clear.EtherCrystalItemId)
	{
		DrawObject(tt::FILE_IMAGE_REWARDS, 2, 256, 160, 0, tt::SPRITE_PRIO_FRONT);
	}

	TaskSystem->Draw();
}

void tt::Minigame::PhaseOver()
{
	switch (Step)
	{
		case tt::OverStep_Init:
		{
			Gpu->ClearState();
			Gpu->ClearFront();
			Gpu->ClearBack();

			PlayBgm(3);

			Gpu->SetPalette(1, Palette2);

			SetupCellAnime(Selection);
			LoadPalette(2, CellAnimeImage);
			LoadSprite(0x80, 0, tt::FILE_IMAGE_TITLE);

			Gpu->SetPalette(0, 0, mm::Col3b(0, 0, 0));

			for (uint32 y = 0; y < 5; ++y)
			{
				for (uint32 x = 0; x < 40; ++x)
				{
					DrawFront(x, 1 + y, 0, 0x80 + OverArt[mm::Math::Index2D(y, x, 40)]);
				}
			}

			for (uint32 y = 0; y < 8; ++y)
			{
				for (uint32 x = 0; x < 8; ++x)
				{
					DrawFront(16 + x, 7 + y, 2, 0x140 + mm::Math::Index2D(x, y, 8));
				}
			}

			DrawFrontText(14, 16, 1, "SCORE:");
			DrawFrontNumber(20, 16, 1, Game.Score, Game.bEasyMode);

			Game.Ether += Game.BonusEther;

			DrawFrontText(14, 18, 1, "ETHER:");
			DrawFrontNumber(20, 18, 1, Game.Ether);

			SetFade(0);

			SaveData.TotalOver++;

			Step = tt::OverStep_FadeIn;

			break;
		}
		case tt::OverStep_FadeIn:
		{
			if (FadeIn())
			{
				Step = tt::OverStep_WaitInput;
			}

			break;
		}
		case tt::OverStep_WaitInput:
		{
			if (ButtonDown.Test(ml::PadButton_A))
			{
				PlaySe(11);

				Step = tt::OverStep_FadeOut;
			}

			break;
		}
		case tt::OverStep_FadeOut:
		{
			if (FadeOut())
			{
				Phase = tt::Phase_Name;
				Step = tt::NameStep_Init;
			}

			break;
		}
	}

	UpdateCellAnime();
	ClearObjects();

	TaskSystem->Draw();
}

void tt::Minigame::PhaseName()
{
	switch (Step)
	{
		case tt::NameStep_Init:
		{
			Gpu->ClearState();
			Gpu->ClearFront();
			Gpu->ClearBack();

			Name.bHighScore = Game.Score >= (SaveData.HighScores[StageIndex].Score & ~tt::EASY_MODE_MASK);

			if (Name.bHighScore)
			{
				SaveData.HighScores[StageIndex].Score = Game.Score;

				if (Game.bEasyMode)
				{
					SaveData.HighScores[StageIndex].Score |= tt::EASY_MODE_MASK;
				}

				mm::String::Copy(SaveData.HighScores[StageIndex].Name, 4, "   ");

				DrawFrontText(10, 4, 0, "ENTER YOUR INITIALS!");
				DrawFrontText(12, 7, 0, "SCORE       NAME");
				DrawFrontNumber(11, 9, 0, Game.Score, Game.bEasyMode);
			}
			else
			{
				DrawFrontText(15, 4, 0, "YOUR SCORE");
				DrawFrontNumber(16, 6, 0, Game.Score, Game.bEasyMode);
				DrawFrontText(15, 12, 0, "TOP PLAYERS");
			}

			DrawFrontText(17, 15, 0, "SCORE      NAME");

			for (uint32 i = 0; i < mm::CountOf(SaveData.HighScores); ++i)
			{
				uint32 Y = 17 + (2 * i);
				uint32 PaletteIndex = i == StageIndex ? 2 : 0;

				DrawFrontText(7, Y, PaletteIndex, "STAGE");
				DrawFront(13, Y, PaletteIndex, '1' + i);
				DrawFrontNumber(16, Y, PaletteIndex, SaveData.HighScores[i].Score);
				DrawFrontText(29, Y, PaletteIndex, SaveData.HighScores[i].Name);
			}

			Gpu->SetPalette(2, 0, mm::Col3b(0, 0, 0));
			Gpu->SetPalette(2, 1, mm::Col3b(0, 0, 0));
			Gpu->SetPalette(2, 2, mm::Col3b(UINT8_MAX, 0, 0));

			SetFade(0);

			Step = tt::NameStep_FadeIn;

			break;
		}
		case tt::NameStep_FadeIn:
		{
			if (FadeIn())
			{
				if (Name.bHighScore)
				{
					Name.Counter = 0;
					Name.IndexSelect = 0;
					Name.CharSelect = 0;
					mm::String::Copy(Name.Name, 4, "A  ");

					Step = tt::NameStep_Input;
				}
				else
				{
					Step = tt::NameStep_WaitInput;
				}
			}

			break;
		}
		case tt::NameStep_Input:
		{
			static constexpr char CharTable[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ!?&-. ";
			int32 Change = 0;

			if (ButtonDown.Test(ml::PadButton_Down))
			{
				Change = -1;
			}
			else if (ButtonDown.Test(ml::PadButton_Up))
			{
				Change = 1;
			}

			if (Change)
			{
				Name.Counter = 0;

				PlaySe(10);

				Name.CharSelect = mm::Math::WrapExc(Name.CharSelect + Change, 0, mm::CountOf(CharTable) - 1);
			}

			if (ButtonDown.Test(ml::PadButton_A))
			{
				Name.Name[Name.IndexSelect] = CharTable[Name.CharSelect];
				Name.Counter = 0;

				PlaySe(11);

				if (Name.IndexSelect == 2)
				{
					Step = tt::NameStep_Wait;
				}
				else
				{
					Name.IndexSelect++;
				}
			}
			else if (ButtonDown.Test(ml::PadButton_B))
			{
				if (Name.IndexSelect > 0)
				{
					Name.Name[Name.IndexSelect] = ' ';
					Name.Counter = 0;
					Name.IndexSelect--;

					for (uint32 i = 0; i < mm::CountOf(CharTable); ++i)
					{
						if (CharTable[i] == Name.Name[Name.IndexSelect])
						{
							Name.CharSelect = i;

							break;
						}
					}
				}
			}

			mm::String::Copy(SaveData.HighScores[StageIndex].Name, 4, Name.Name, 4);

			Name.Counter++;

			if ((Name.Counter / 16) & 0x1)
			{
				Name.Name[Name.IndexSelect] = ' ';
			}
			else
			{
				Name.Name[Name.IndexSelect] = CharTable[Name.CharSelect];
			}

			DrawFrontText(25, 9, 2, Name.Name);

			break;
		}
		case tt::NameStep_WaitInput:
		{
			if (ButtonDown.Test(ml::PadButton_A))
			{
				PlaySe(11);

				Step = tt::NameStep_FadeOut;
			}

			break;
		}
		case tt::NameStep_Wait:
		{
			Name.Counter++;

			if (Name.Counter > 32)
			{
				Step = tt::NameStep_FadeOut;
			}

			break;
		}
		case tt::NameStep_FadeOut:
		{
			if (FadeOut())
			{
				if (Title.Credits > 0)
				{
					Phase = tt::Phase_Title;
				}
				else
				{
					Phase = tt::Phase_Exit;
				}

				Step = 0;
			}

			break;
		}
	}

	ClearObjects();

	TaskSystem->Draw();
}

void tt::Minigame::Draw(void* InDrawBuffer)
{
	Gpu->Flush(InDrawBuffer);

	if (bDebugHit)
	{
		tt::Entity* Entity = (tt::Entity*)TaskSystem->EnumTask(nullptr);

		while (Entity)
		{
			if (Entity->HitFlags)
			{
				int32 EntityMinX = GAME2DRAW(Entity->X) + Entity->HitX;
				int32 EntityMinY = GAME2DRAW(Entity->Y) + Entity->HitY;
				int32 EntityMaxX = EntityMinX + Entity->HitW;
				int32 EntityMaxY = EntityMinY + Entity->HitH;

				EntityMinX = mm::Math::ClampExc(EntityMinX, 0, tt::SCREEN_WIDTH);
				EntityMinY = mm::Math::ClampExc(EntityMinY, 0, tt::SCREEN_HEIGHT);
				EntityMaxX = mm::Math::ClampExc(EntityMaxX, 0, tt::SCREEN_WIDTH);
				EntityMaxY = mm::Math::ClampExc(EntityMaxY, 0, tt::SCREEN_HEIGHT);

				for (int32 y = EntityMinY; y < EntityMaxY; ++y)
				{
					for (int32 x = EntityMinX; x < EntityMaxX; ++x)
					{
						if (x == EntityMinX or y == EntityMinY or x == EntityMaxX - 1 or y == EntityMaxY - 1)
						{
							mm::Cast<mm::Col3b>(InDrawBuffer)[mm::Math::Index2D(y, x, tt::SCREEN_WIDTH)] = mm::Col3b(255, 0, 0);
						}
					}
				}
			}

			Entity = (tt::Entity*)TaskSystem->EnumTask(Entity);
		}

		if (tt::Player* Player = Game.Player)
		{
			int32 AttackMinX = GAME2DRAW(Player->X) + Player->AttackX - Player->AttackW;
			int32 AttackMinY = GAME2DRAW(Player->Y) + Player->AttackY - Player->AttackH;
			int32 AttackMaxX = AttackMinX + (Player->AttackW * 2);
			int32 AttackMaxY = AttackMinY + (Player->AttackH * 2);

			AttackMinX = mm::Math::ClampExc(AttackMinX, 0, tt::SCREEN_WIDTH);
			AttackMinY = mm::Math::ClampExc(AttackMinY, 0, tt::SCREEN_HEIGHT);
			AttackMaxX = mm::Math::ClampExc(AttackMaxX, 0, tt::SCREEN_WIDTH);
			AttackMaxY = mm::Math::ClampExc(AttackMaxY, 0, tt::SCREEN_HEIGHT);

			for (int32 y = AttackMinY; y < AttackMaxY; ++y)
			{
				for (int32 x = AttackMinX; x < AttackMaxX; ++x)
				{
					if (x == AttackMinX or y == AttackMinY or x == AttackMaxX - 1 or y == AttackMaxY - 1)
					{
						mm::Cast<mm::Col3b>(InDrawBuffer)[mm::Math::Index2D(y, x, tt::SCREEN_WIDTH)] = mm::Col3b(0, 255, 0);
					}
				}
			}
		}
	}
}

void tt::Minigame::MoveGame()
{
	if (not (FrameCounter & 0xF))
	{
		tt::Effect* AirBubble = CreateAirBubble();

		AirBubble->X = Rand.Int(UINT16_MAX);
		AirBubble->Y = DRAW2GAME(tt::SCREEN_HEIGHT);
	}

	TaskSystem->Move();
}

void tt::Minigame::MovePlayer(tt::TaskBase* InTask)
{
	tt::Player* Player = mm::BaseCast<tt::Player>(InTask);

	Player->Counter++;

	if (Player->InvincibleCounter)
	{
		Player->InvincibleCounter--;
	}

	uint8 MapHitBitmap = 0;
	tt::Entity* HitEntity = CheckHit(MapHitBitmap);

	if (Player->DamageCounter)
	{
		Player->DamageCounter--;

		if (Player->HitByFlags & tt::HitFlag_Enemy)
		{
			if (tt::Enemy* HitEnemy = (tt::Enemy*)HitEntity)
			{
				if (HitEnemy->HitType == tt::EnemyHitType_Touch)
				{
					DamageEnemy(HitEnemy, Player->MoveDir);
				}
			}
		}
	}
	else
	{
		int32 HpLoss = 0;

		if (Player->HitByFlags & (tt::HitFlag_Enemy | tt::HitFlag_Map))
		{
			if (tt::Enemy* HitEnemy = (tt::Enemy*)HitEntity)
			{
				if (HitEnemy->HitType == tt::EnemyHitType_Touch)
				{
					DamageEnemy(HitEnemy, Player->MoveDir);
				}
				else
				{
					HpLoss = HitEnemy->Attack;
				}
			}
			else
			{
				if (not Game.bEasyMode)
				{
					HpLoss = PlayerInfo.Hp / 4;
				}
			}
		}

		if (HpLoss and not Player->InvincibleCounter)
		{
			Player->DamageCounter = 32;

			PlaySe(1);
			AddHp(-HpLoss);

			if (Game.WeaponUpgrade)
			{
				Game.WeaponUpgrade->State = tt::ItemState_Lost;
				Game.WeaponUpgrade = nullptr;
			}
			else
			{
				int32 BigTreasureIndex = NO_INDEX;
				int32 SmallTreasureIndex = NO_INDEX;

				for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
				{
					uint8 TreasureBoxId = Game.CollectedTreasureBoxes[i].TreasureBoxId;

					if (TreasureBoxId != NO_INDEX)
					{
						if (TreasureBoxInfos[TreasureBoxId].Type == tt::TreasureBoxType_Big)
						{
							BigTreasureIndex = i;
						}
						else
						{
							SmallTreasureIndex = i;
						}
					}
				}

				int32 ItemIndex = NO_INDEX;

				if (SmallTreasureIndex != NO_INDEX)
				{
					ItemIndex = SmallTreasureIndex;
				}
				else if (BigTreasureIndex != NO_INDEX)
				{
					ItemIndex = BigTreasureIndex;
				}

				if (ItemIndex != NO_INDEX)
				{
					Game.CollectedTreasureBoxes[ItemIndex].Item->State = tt::ItemState_Lost;
					Game.CollectedTreasureBoxes[ItemIndex].TreasureBoxId = NO_INDEX;
					Game.CollectedTreasureBoxes[ItemIndex].Item = nullptr;
				}
			}
		}
	}

	Player->HitByFlags = tt::HitFlag_None;

	if (Player->MoveType == tt::PlayerMoveType_Down and not Player->bAttackCancel)
	{
		bool bCancel = false;

		if (tt::Enemy* Enemy = CheckAttack())
		{
			if (Enemy->HitType == tt::EnemyHitType_Always)
			{
			}
			else if (Enemy->HitType == tt::EnemyHitType_Top and mm::OneOf(Player->MoveDir, tt::PlayerMoveDir_Down, tt::PlayerMoveDir_LeftDown, tt::PlayerMoveDir_RightDown))
			{
			}
			else if (Enemy->HitType == tt::EnemyHitType_Bottom and mm::OneOf(Player->MoveDir, tt::PlayerMoveDir_Up, tt::PlayerMoveDir_LeftUp, tt::PlayerMoveDir_RightUp))
			{
			}
			else
			{
				bCancel = true;
			}

			if (not bCancel)
			{
				DamageEnemy(Enemy, Player->MoveDir);
			}
		}
		else if (Player->AttackW)
		{
			if (TILE_IS_WALL(CheckMapAttack(GAME2DRAW(Player->X) + Player->AttackX, GAME2DRAW(Player->Y) + SCROLL2DRAW(Game.ScrollY) + Player->AttackY)))
			{
				bCancel = true;
			}
		}

		if (bCancel)
		{
			PlaySe(17);

			Player->AttackCounter = mm::Math::Max(Player->AttackCounter, 15 - Player->AttackCounter);
			Player->bAttackCancel = true;
		}
	}

	if (Player->DamageCounter > 24)
	{
		tt::Effect* AirBubble = CreateAirBubble();

		AirBubble->LifeCounter = Rand.Int(16, 48);
		AirBubble->SpeedX = Rand.Int(-256, 256);
		AirBubble->X = Player->X + DRAW2GAME(Rand.Int(-2, 2));
		AirBubble->Y = Player->Y + DRAW2GAME(Rand.Int(-2, 2));
	}

	int32 NewX = Player->X;
	int32 NewY = Player->Y;

	if (Player->MoveType != tt::PlayerMoveType_Float)
	{
		static constexpr uint8 MapHitDepenTable[] =
		{
			0x0, 0xA, 0x9, 0x8, 0x6, 0x2, 0x0, 0xA, 0x5, 0x0, 0x1, 0x9, 0x4, 0x6, 0x5, 0x0,
		};

		uint8 MapHitDepenVal = MapHitDepenTable[MapHitBitmap];

		if (mm::Bit::Test(MapHitDepenVal, 0))
		{
			NewX -= DRAW2GAME(8);
		}

		if (mm::Bit::Test(MapHitDepenVal, 1))
		{
			NewX += DRAW2GAME(8);
		}

		if (mm::Bit::Test(MapHitDepenVal, 2))
		{
			NewY -= DRAW2GAME(8);
		}

		if (mm::Bit::Test(MapHitDepenVal, 3))
		{
			NewY += DRAW2GAME(8);
		}
	}

	if (Player->HitFlags)
	{
		uint32 InputDir = 0;

		if (ButtonHold.Test(ml::PadButton_Right))
		{
			mm::Bit::Set(InputDir, 3);
		}

		if (ButtonHold.Test(ml::PadButton_Left))
		{
			mm::Bit::Set(InputDir, 2);
		}

		if (ButtonHold.Test(ml::PadButton_Down))
		{
			mm::Bit::Set(InputDir, 1);
		}

		if (ButtonHold.Test(ml::PadButton_Up))
		{
			mm::Bit::Set(InputDir, 0);
		}

		static constexpr int8 MoveSpeedTable[][2] =
		{
			{   0,   0 },
			{   0, -64 },
			{   0,  64 },
			{   0,   0 },
			{ -64,   0 },
			{ -45, -45 },
			{ -45,  45 },
			{   0,   0 },
			{  64,   0 },
			{  45, -45 },
			{  45,  45 },
			{   0,   0 },
			{   0,   0 },
			{   0,   0 },
			{   0,   0 },
			{   0,   0 },
		};

		NewX += (Player->SpeedSide * MoveSpeedTable[InputDir][0]) / 64;
		NewY += ((mm::Bit::Test(InputDir, 0) ? Player->SpeedUp : Player->SpeedDown) * MoveSpeedTable[InputDir][1]) / 64;

		if (Player->MoveType == tt::PlayerMoveType_Down and not Player->AttackCounter)
		{
			if (InputDir)
			{
				if (Game.WeaponUpgrade)
				{
					static constexpr tt::PlayerMoveDir MoveDirTable[] =
					{
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Up,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Left,
						tt::PlayerMoveDir_LeftUp,
						tt::PlayerMoveDir_LeftDown,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Right,
						tt::PlayerMoveDir_RightUp,
						tt::PlayerMoveDir_RightDown,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
					};

					Player->MoveDir = MoveDirTable[InputDir];
				}
				else
				{
					static constexpr tt::PlayerMoveDir MoveDirTable[] =
					{
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Up,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Left,
						tt::PlayerMoveDir_Up,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Right,
						tt::PlayerMoveDir_Up,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
						tt::PlayerMoveDir_Down,
					};

					Player->MoveDir = MoveDirTable[InputDir];
				}

				static constexpr uint8 MoveSpriteTable[][2] =
				{
					{ 0, 0 },
					{ 2, 2 },
					{ 2, 0 },
					{ 6, 0 },
					{ 4, 2 },
					{ 4, 0 },
					{ 6, 1 },
					{ 4, 3 },
					{ 4, 1 },
				};

				Player->SpriteIndex = MoveSpriteTable[Player->MoveDir][0];
				Player->Flip = MoveSpriteTable[Player->MoveDir][1];
			}

			if (NewX < DRAW2GAME(512))
			{
				if (ButtonDown.Test(ml::PadButton_A))
				{
					PlaySe(16);

					Player->AttackCounter = 1;
					Player->bAttackCancel = false;
				}
			}
		}

		if (NewX < DRAW2GAME(512))
		{
			NewX = mm::Math::Clamp(NewX, DRAW2GAME(8), DRAW2GAME(tt::PLAY_AREA_WIDTH - 8));
		}
		else
		{
			NewX = mm::Math::Clamp(NewX, DRAW2GAME(tt::BONUS_AREA_OFFSET + 8), DRAW2GAME(tt::BONUS_AREA_OFFSET + tt::PLAY_AREA_WIDTH - 8));
		}

		NewY = mm::Math::Clamp(NewY, DRAW2GAME(8), DRAW2GAME(tt::PLAY_AREA_HEIGHT - 8));
	}

	if (Player->MoveType == tt::PlayerMoveType_Down)
	{
		Player->bScroll = false;

		if (Player->ScrollThreshold)
		{
			int32 ScrollY = DRAW2GAME(Player->ScrollThreshold);

			if (NewY > ScrollY)
			{
				NewY = ScrollY;

				Player->bScroll = true;
			}
		}

		if (Player->AttackCounter)
		{
			if (Player->AttackCounter < 15)
			{
				Player->AttackCounter++;
			}
			else
			{
				Player->AttackCounter = 0;
			}
		}
	}

	Player->X = NewX;
	Player->Y = NewY;
}

void tt::Minigame::MoveEnemy(tt::TaskBase* InTask)
{
	tt::Enemy* Enemy = mm::BaseCast<tt::Enemy>(InTask);
	bool bCheckMapHit = true;

	if (Enemy->DamageCounter)
	{
		Enemy->DamageCounter--;

		if (Enemy->DamageCounter)
		{
			if (Enemy->Hp > 1)
			{
				int8 BackSpeedTable[][2] =
				{
					{   0,   0, },
					{   0, -16, },
					{   0,  16, },
					{ -16,   0, },
					{ -11, -11, },
					{ -11,  11, },
					{  16,   0, },
					{  11, -11, },
					{  11,  11, },
				};

				Enemy->AbsX += (Enemy->BackSpeed * BackSpeedTable[Enemy->DamageDir][0]) / 16;
				Enemy->AbsY += (Enemy->BackSpeed * BackSpeedTable[Enemy->DamageDir][1]) / 16;
			}
		}
		else
		{
			if (Enemy->Hp > 1)
			{
				Enemy->Hp--;
			}
			else
			{
				return TaskSystem->RemoveTask(Enemy);
			}
		}
	}

	if (not Enemy->DamageCounter)
	{
		switch (Enemy->MoveDir)
		{
			case tt::EnemyMoveDir_None:
			{
				Enemy->SpeedX = 0;
				Enemy->SpeedY = 0;

				break;
			}
			case tt::EnemyMoveDir_Right:
			{
				Enemy->SpeedX = Enemy->Speed;
				Enemy->AbsX += Enemy->SpeedX;
				Enemy->Flip = tt::SPRITE_FLIP_X;

				if ((Enemy->AbsX - Enemy->StartX) >= DRAW2GAME(Enemy->Range))
				{
					Enemy->MoveDir = tt::EnemyMoveDir_Left;
				}

				break;
			}
			case tt::EnemyMoveDir_Left:
			{
				Enemy->SpeedX = -Enemy->Speed;
				Enemy->AbsX += Enemy->SpeedX;
				Enemy->Flip = 0;

				if ((Enemy->StartX - Enemy->AbsX) >= DRAW2GAME(Enemy->Range))
				{
					Enemy->MoveDir = tt::EnemyMoveDir_Right;
				}

				break;
			}
			case tt::EnemyMoveDir_Down:
			{
				Enemy->SpeedY = Enemy->Speed;
				Enemy->AbsY += Enemy->SpeedY;

				if ((Enemy->AbsY - Enemy->StartY) >= DRAW2GAME(Enemy->Range))
				{
					Enemy->MoveDir = tt::EnemyMoveDir_Up;
				}

				break;
			}
			case tt::EnemyMoveDir_Up:
			{
				Enemy->SpeedY = -Enemy->Speed;
				Enemy->AbsY += Enemy->SpeedY;

				if ((Enemy->StartY - Enemy->AbsY) >= DRAW2GAME(Enemy->Range))
				{
					Enemy->MoveDir = tt::EnemyMoveDir_Down;
				}

				break;
			}
			case tt::EnemyMoveDir_Chase:
			{
				GetPlayerVxVy(Enemy->AbsX, Enemy->AbsY, Enemy->ActSpeed, Enemy->SpeedX, Enemy->SpeedY);

				Enemy->AbsX += Enemy->SpeedX;
				Enemy->AbsY += Enemy->SpeedY;
				Enemy->Flip = (Enemy->SpeedX >= 0) ? tt::SPRITE_FLIP_X : 0;

				break;
			}
			case tt::EnemyMoveDir_Dash:
			{
				Enemy->AbsX += Enemy->SpeedX;
				Enemy->AbsY += Enemy->SpeedY;
				Enemy->Flip = (Enemy->SpeedX >= 0) ? tt::SPRITE_FLIP_X : 0;

				if (not mm::Math::IsWithin(Enemy->X, DRAW2GAME(-64), DRAW2GAME(tt::SCREEN_WIDTH + 64)) or not mm::Math::IsWithin(Enemy->Y, DRAW2GAME(-64), DRAW2GAME(tt::SCREEN_HEIGHT + 64)))
				{
					return TaskSystem->RemoveTask(Enemy);
				}

				break;
			}
			case tt::EnemyMoveDir_Return:
			{
				if (Enemy->MoveCounter)
				{
					Enemy->MoveCounter--;
					Enemy->SpeedX = 0;
					Enemy->SpeedY = 0;
				}
				else
				{
					if (GetVxVy(Enemy->AbsX - Enemy->StartX, Enemy->AbsY - Enemy->StartY, Enemy->Speed, Enemy->SpeedX, Enemy->SpeedY))
					{
						Enemy->AbsX += Enemy->SpeedX;
						Enemy->AbsY += Enemy->SpeedY;
						Enemy->Flip = (Enemy->SpeedX >= 0) ? tt::SPRITE_FLIP_X : 0;
					}
					else
					{
						Enemy->MoveDir = tt::EnemyMoveDir_None;
						Enemy->AbsX = Enemy->StartX;
						Enemy->AbsY = Enemy->StartY;
					}
				}

				break;
			}
			case tt::EnemyMoveDir_BonusSpawn:
			{
				if (Bonus.bForceEnd)
				{
					Enemy->SpeedX = 0;
					Enemy->SpeedY = 0;

					if (Step == tt::GameStep_BonusExitEnd)
					{
						Enemy->Y = DRAW2GAME(384);
					}
				}
				else
				{
					Enemy->SpeedY += Enemy->Speed;
					Enemy->AbsX += Enemy->SpeedX;
					Enemy->AbsY += Enemy->SpeedY;
					Enemy->Flip = (Enemy->SpeedX >= 0) ? tt::SPRITE_FLIP_X : 0;
				}

				if (Enemy->Y > DRAW2GAME(320))
				{
					return TaskSystem->RemoveTask(Enemy);
				}

				bCheckMapHit = false;

				break;
			}
		}

		switch (Enemy->MoveType)
		{
			case tt::EnemyMoveType_LeftRight:
			{
				if (Enemy->MoveDir == tt::EnemyMoveDir_None)
				{
					Enemy->MoveDir = tt::EnemyMoveDir_Right;
				}
				else if (Enemy->MoveDir == tt::EnemyMoveDir_Right)
				{
					if ((Enemy->AbsX - Enemy->StartX) >= DRAW2GAME(Enemy->Range))
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Left;
					}
				}
				else if (Enemy->MoveDir == tt::EnemyMoveDir_Left)
				{
					if ((Enemy->StartX - Enemy->AbsX) >= DRAW2GAME(Enemy->Range))
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Right;
					}
				}

				break;
			}
			case tt::EnemyMoveType_UpDown:
			{
				if (Enemy->MoveDir == tt::EnemyMoveDir_None)
				{
					Enemy->MoveDir = tt::EnemyMoveDir_Down;
				}
				else if (Enemy->MoveDir == tt::EnemyMoveDir_Down)
				{
					if ((Enemy->AbsY - Enemy->StartY) >= DRAW2GAME(Enemy->Range))
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Up;
					}
				}
				else if (Enemy->MoveDir == tt::EnemyMoveDir_Up)
				{
					if ((Enemy->StartY - Enemy->AbsY) >= DRAW2GAME(Enemy->Range))
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Down;
					}
				}

				break;
			}
			case tt::EnemyMoveType_Chase:
			case tt::EnemyMoveType_Escape:
			{
				if (Enemy->MoveDir == tt::EnemyMoveDir_None)
				{
					Enemy->StartX = Enemy->AbsX;
					Enemy->StartY = Enemy->AbsY;
				}

				if (GetPlayerDist(Enemy->AbsX, Enemy->AbsY) < Enemy->Search)
				{
					if (Enemy->MoveType == tt::EnemyMoveType_Chase)
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Chase;
					}
					else
					{
						if (Enemy->MoveDir != tt::EnemyMoveDir_Dash)
						{
							GetPlayerVxVy(Enemy->AbsX, Enemy->AbsY, -Enemy->ActSpeed, Enemy->SpeedX, Enemy->SpeedY);
						}

						Enemy->MoveDir = tt::EnemyMoveDir_Dash;
					}
				}
				else
				{
					if (mm::OneOf(Enemy->MoveDir, tt::EnemyMoveDir_Chase, tt::EnemyMoveDir_Dash))
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Return;
						Enemy->MoveCounter = 30;
					}
					else
					{
						if (Enemy->MoveDir == tt::EnemyMoveDir_None)
						{
							Enemy->MoveDir = tt::EnemyMoveDir_Right;
						}
						else if (Enemy->MoveDir == tt::EnemyMoveDir_Right)
						{
							if ((Enemy->AbsX - Enemy->StartX) >= DRAW2GAME(Enemy->Range))
							{
								Enemy->MoveDir = tt::EnemyMoveDir_Left;
							}
						}
						else if (Enemy->MoveDir == tt::EnemyMoveDir_Left)
						{
							if ((Enemy->StartX - Enemy->AbsX) >= DRAW2GAME(Enemy->Range))
							{
								Enemy->MoveDir = tt::EnemyMoveDir_Right;
							}
						}
					}
				}

				break;
			}
			case tt::EnemyMoveType_AmbushLeftRight:
			{
				int32 PlayerDx;
				int32 PlayerDy;

				GetPlayerDxDy(Enemy->AbsX, Enemy->AbsY, PlayerDx, PlayerDy);

				if (Enemy->MoveDir == tt::EnemyMoveDir_None)
				{
					Enemy->Flip = (PlayerDx < 0) ? tt::SPRITE_FLIP_X : 0;
				}

				if (GetPlayerDist(Enemy->StartX, Enemy->StartY) < Enemy->Search)
				{
					if (Enemy->MoveDir == tt::EnemyMoveDir_Dash)
					{
						if (Enemy->SpeedX < 0)
						{
							if (GAME2DRAW(PlayerDx) < 8)
							{
								Enemy->MoveDir = tt::EnemyMoveDir_Return;
								Enemy->MoveCounter = 30;
							}
						}
						else
						{
							if (GAME2DRAW(PlayerDx) > -8)
							{
								Enemy->MoveDir = tt::EnemyMoveDir_Return;
								Enemy->MoveCounter = 30;
							}
						}
					}
					else if (Enemy->MoveDir == tt::EnemyMoveDir_None)
					{
						Enemy->SpeedX = -Enemy->ActSpeed * mm::Math::Sign(PlayerDx);
						Enemy->MoveDir = tt::EnemyMoveDir_Dash;

						PlaySe(14);
					}
				}
				else
				{
					if (Enemy->MoveDir == tt::EnemyMoveDir_Dash)
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Return;
						Enemy->MoveCounter = 30;
					}
				}

				bCheckMapHit = false;

				break;
			}
			case tt::EnemyMoveType_AmbushUp:
			case tt::EnemyMoveType_AmbushDown:
			case tt::EnemyMoveType_AmbushUpDown:
			{
				if (GetPlayerDist(Enemy->AbsX, Enemy->AbsY) < Enemy->Search)
				{
					int32 PlayerDx;
					int32 PlayerDy;

					GetPlayerDxDy(Enemy->AbsX, Enemy->AbsY, PlayerDx, PlayerDy);

					if (Enemy->MoveDir == tt::EnemyMoveDir_Dash)
					{
						if (Enemy->SpeedY < 0)
						{
							if (GAME2DRAW(PlayerDy) < 8)
							{
								Enemy->MoveDir = tt::EnemyMoveDir_Return;
								Enemy->MoveCounter = 30;
							}
						}
						else
						{
							if (GAME2DRAW(PlayerDy) >= -8)
							{
								Enemy->MoveDir = tt::EnemyMoveDir_Return;
								Enemy->MoveCounter = 30;
							}
						}
					}
					else if (Enemy->MoveDir == tt::EnemyMoveDir_None)
					{
						if (mm::Math::Abs(GAME2DRAW(PlayerDx)) < 8)
						{
							if (PlayerDy < 0)
							{
								if (mm::OneOf(Enemy->MoveType, tt::EnemyMoveType_AmbushDown, tt::EnemyMoveType_AmbushUpDown))
								{
									Enemy->SpeedY = Enemy->ActSpeed;
									Enemy->MoveDir = tt::EnemyMoveDir_Dash;
								}
							}
							else
							{
								if (mm::OneOf(Enemy->MoveType, tt::EnemyMoveType_AmbushUp, tt::EnemyMoveType_AmbushUpDown))
								{
									Enemy->SpeedY = -Enemy->ActSpeed;
									Enemy->MoveDir = tt::EnemyMoveDir_Dash;
								}
							}
						}
					}
				}
				else
				{
					if (Enemy->MoveDir == tt::EnemyMoveDir_Dash)
					{
						Enemy->MoveDir = tt::EnemyMoveDir_Return;
						Enemy->MoveCounter = 30;
					}
				}

				bCheckMapHit = false;

				break;
			}
			case tt::EnemyMoveType_Tentacle:
			{
				uint8 SegmentIndex = Enemy->Tentacle.SegmentIndex;

				if (SegmentIndex > 0)
				{
					if (tt::Enemy* Parent = Enemy->Tentacle.Parent)
					{
						Enemy->AbsX = Parent->AbsX + DRAW2GAME(Parent->Tentacle.Segments[SegmentIndex - 1].X);
						Enemy->AbsY = Parent->AbsY + DRAW2GAME(Parent->Tentacle.Segments[SegmentIndex - 1].Y);
					}
				}
				else
				{
					if (not Enemy->Tentacle.bSpawned)
					{
						for (uint32 i = 0; i < 4; ++i)
						{
							static constexpr int8 HitTable[][4] =
							{
								{ -6, -6, 12, 12 },
								{ -6, -6, 12, 12 },
								{ -4, -4, 8, 8 },
								{ -3, -3, 6, 6 },
							};

							if (tt::Enemy* Child = mm::BaseCast<tt::Enemy>(AddTask()))
							{
								Child->MoveCallback.Bind(this, &tt::Minigame::MoveEnemy);
								Child->DrawCallback.Bind(this, &tt::Minigame::DrawEnemy);
								Child->Name = Enemy->Name;
								Child->X = Enemy->X;
								Child->Y = Enemy->Y;
								Child->Flip = Enemy->Flip;
								Child->HitFlags = Enemy->HitFlags;
								Child->HitByFlags = Enemy->HitByFlags;
								Child->HitX = HitTable[i][0];
								Child->HitY = HitTable[i][1];
								Child->HitW = HitTable[i][2];
								Child->HitH = HitTable[i][3];
								Child->Tile = Enemy->Tile;
								Child->Counter = Enemy->Counter;
								Child->MoveDir = Enemy->MoveDir;
								Child->MoveCounter = Enemy->MoveCounter;
								Child->DamageCounter = Enemy->DamageCounter;
								Child->AbsX = Enemy->AbsX;
								Child->AbsY = Enemy->AbsY;
								Child->SpeedX = Enemy->SpeedX;
								Child->SpeedY = Enemy->SpeedY;
								Child->StartX = Enemy->StartX;
								Child->StartY = Enemy->StartY;
								Child->Speed = Enemy->Speed;
								Child->Range = Enemy->Range;
								Child->Search = Enemy->Search;
								Child->ActSpeed = Enemy->ActSpeed;
								Child->Hp = Enemy->Hp;
								Child->BackSpeed = Enemy->BackSpeed;
								Child->BackTime = Enemy->BackTime;
								Child->Attack = Enemy->Attack;
								Child->Score = Enemy->Score;
								Child->MoveType = Enemy->MoveType;
								Child->HitType = Enemy->HitType;
								Child->FileIndex = Enemy->FileIndex;
								Child->Tentacle.SegmentIndex = i + 1;
								Child->Tentacle.Parent = Enemy;
							}
						}

						Enemy->Tentacle.bSpawned = true;
					}

					Enemy->MoveCounter++;

					for (uint32 i = 0; i < 4; ++i)
					{
						uint32 ChildIndex = 4 - i - 1;

						tt::TentacleSegment& Segment = Enemy->Tentacle.Segments[ChildIndex];
						int8 ParentX;
						int8 ParentY;

						if (ChildIndex != 0)
						{
							tt::TentacleSegment& ParentSegment = Enemy->Tentacle.Segments[ChildIndex - 1];

							Segment.Rotation = ParentSegment.DelayLine[11];

							for (uint32 j = 0; j < 11; ++j)
							{
								ParentSegment.DelayLine[11 - j] = ParentSegment.DelayLine[10 - j];
							}

							ParentSegment.DelayLine[0] = ParentSegment.Rotation;

							ParentX = ParentSegment.X;
							ParentY = ParentSegment.Y;
						}
						else
						{
							int32 PlayerDx;
							int32 PlayerDy;

							GetPlayerDxDy(Enemy->StartX, Enemy->StartY, PlayerDx, PlayerDy);

							int32 TargetRotation = mm::Math::Trunc(((mm::Math::ATan2(PlayerDy, PlayerDx) + (mm::Math::Sin(Enemy->MoveCounter * 0.05f) * 0.7f)) / MM_PI2) * 256.0f);

							Segment.Rotation += mm::Math::SignZero(mm::Math::Wrap(TargetRotation + 128 - Segment.Rotation, -128, 127));

							ParentX = 0;
							ParentY = 0;
						}

						float Angle = (Segment.Rotation * MM_PI2) / 256.0f;

						Segment.X = ParentX + mm::Math::Trunc(mm::Math::Cos(Angle) * 16.0f);
						Segment.Y = ParentY + mm::Math::Trunc(mm::Math::Sin(Angle) * 16.0f);
					}
				}

				bCheckMapHit = false;

				break;
			}
			case tt::EnemyMoveType_Bonus:
			{
				if (Enemy->HitByFlags and ButtonHold.TestAny(ml::PadButton_Left, ml::PadButton_Right))
				{
					Enemy->MoveCounter++;

					if (Enemy->MoveCounter > Game.BonusEntryTime)
					{
						Bonus.SavedStep = Step;
						Step = tt::GameStep_BonusEnter;

						return TaskSystem->RemoveTask(Enemy);
					}
				}
				else
				{
					Enemy->MoveCounter = 0;

					if (Enemy->AbsX > DRAW2GAME(tt::PLAY_AREA_WIDTH / 2))
					{
						Enemy->AbsX = DRAW2GAME(tt::PLAY_AREA_WIDTH - 8);
					}
					else
					{
						Enemy->AbsX = DRAW2GAME(8);
					}
				}

				bCheckMapHit = false;

				break;
			}
			case tt::EnemyMoveType_BonusSpawn:
			{
				if (Enemy->HitByFlags)
				{
					if (Enemy->Score)
					{
						AddBonusEther(Enemy->Score);
						PlaySe(3);

						return TaskSystem->RemoveTask(Enemy);
					}
					else
					{
						Bonus.bForceEnd = true;

						PlaySe(1);
					}
				}

				bCheckMapHit = false;

				break;
			}
		}

		Enemy->Counter++;
		Enemy->HitByFlags = tt::HitFlag_None;
	}

	if (bCheckMapHit)
	{
		int32 HitMinX = GAME2DRAW(Enemy->AbsX) + Enemy->HitX;
		int32 HitMinY = GAME2DRAW(Enemy->AbsY) + Enemy->HitY;
		int32 HitMaxX = HitMinX + Enemy->HitW - 1;
		int32 HitMaxY = HitMinY + Enemy->HitH - 1;

		HitMinX = mm::Math::ClampExc(HitMinX, 0, tt::PLAY_AREA_WIDTH);
		HitMinY = mm::Math::ClampExc(HitMinY, 0, tt::PLAY_AREA_HEIGHT + SCROLL2DRAW(Game.ScrollYMax));
		HitMaxX = mm::Math::ClampExc(HitMaxX, 0, tt::PLAY_AREA_WIDTH);
		HitMaxY = mm::Math::ClampExc(HitMaxY, 0, tt::PLAY_AREA_HEIGHT + SCROLL2DRAW(Game.ScrollYMax));

		int32 TileMinX = HitMinX / 16;
		int32 TileMinY = HitMinY / 16;
		int32 TileMaxX = HitMaxX / 16;
		int32 TileMaxY = HitMaxY / 16;
		int32 SubMinX = -HitMinX & 0xF;
		int32 SubMinY = -HitMinY & 0xF;
		int32 SubMaxX = -HitMaxX & 0xF;
		int32 SubMaxY = -HitMaxY & 0xF;
		int32 DepenX = 0;
		int32 DepenY = 0;

		if (TILE_IS_WALL(GetStageTile(TileMinX, TileMinY)))
		{
			if (SubMinX >= SubMinY)
			{
				DepenY = SubMinY;
			}
			else
			{
				DepenX = SubMinX;
			}
		}

		if (TILE_IS_WALL(GetStageTile(TileMaxX, TileMinY)))
		{
			if (SubMaxX >= SubMinY)
			{
				DepenY = SubMinY;
			}
			else
			{
				DepenX = -SubMaxX;
			}
		}

		if (TILE_IS_WALL(GetStageTile(TileMinX, TileMaxY)))
		{
			if (SubMinX >= SubMaxY)
			{
				DepenY = -SubMaxY;
			}
			else
			{
				DepenX = SubMinX;
			}
		}

		if (TILE_IS_WALL(GetStageTile(TileMaxX, TileMaxY)))
		{
			if (SubMaxX >= SubMaxY)
			{
				DepenY = -SubMaxY;
			}
			else
			{
				DepenX = -SubMaxX;
			}
		}

		Enemy->AbsX += DRAW2GAME(DepenX);
		Enemy->AbsY += DRAW2GAME(DepenY);
	}

	Enemy->X = Enemy->AbsX;
	Enemy->Y = Enemy->AbsY - SCROLL2GAME(Game.ScrollY);
}

void tt::Minigame::MoveItem(tt::TaskBase* InTask)
{
	tt::Item* Item = mm::BaseCast<tt::Item>(InTask);

	switch (Item->State)
	{
		case tt::ItemState_Spawn:
		{
			Item->Counter++;
			Item->X = Item->AbsX;
			Item->Y = Item->AbsY - SCROLL2GAME(Game.ScrollY);

			if (not Item->HitByFlags)
			{
				break;
			}

			Item->CollectX = Item->X;
			Item->CollectY = Item->Y;
			Item->State = tt::ItemState_Collect;

			if (TILE_IS_TREASURE(Item->Tile))
			{
				int32 SlotIndex = CollectItem(TILE_TREASUREID(Item->Tile), Item);

				if (SlotIndex == NO_INDEX)
				{
					return TaskSystem->RemoveTask(Item);
				}

				Item->AnimDuration = 30;

				switch (TreasureBoxInfos[TILE_TREASUREID(Item->Tile)].Type)
				{
					case tt::TreasureBoxType_Small:
					{
						static constexpr uint16 ItemSlotTable[][2] =
						{
							{ 276, 144 },
							{ 300, 144 },
							{ 276, 168 },
							{ 300, 168 },
							{ 276, 192 },
							{ 300, 192 },
							{ 276, 216 },
							{ 300, 216 },
							{ 276, 144 },
							{ 276, 144 },
							{ 276, 144 },
							{ 276, 144 },
							{ 276, 144 },
							{ 276, 144 },
							{ 276, 144 },
							{ 276, 144 },
						};

						Item->CollectAnimX = DRAW2GAME(ItemSlotTable[SlotIndex][0]);
						Item->CollectAnimY = DRAW2GAME(ItemSlotTable[SlotIndex][1]);

						break;
					}
					case tt::TreasureBoxType_Big:
					{
						Item->CollectAnimX = DRAW2GAME(268);
						Item->CollectAnimY = DRAW2GAME(92);

						break;
					}
					case tt::TreasureBoxType_WeaponUpgrade:
					{
						Item->CollectAnimX = DRAW2GAME(308);
						Item->CollectAnimY = DRAW2GAME(100);

						break;
					}
				}

				PlaySe(4);
			}
			else if (TILE_IS_CRYSTAL(Item->Tile))
			{
				Item->AnimDuration = 30;
				Item->CollectAnimX = DRAW2GAME(304);
				Item->CollectAnimY = DRAW2GAME(40);

				PlaySe(3);
			}

			Item->Counter = 0;
			Item->CollectAnimX -= Item->CollectX;
			Item->CollectAnimY -= Item->CollectY;

			break;
		}
		case tt::ItemState_Collect:
		{
			if (Item->Counter < Item->AnimDuration)
			{
				Item->Counter++;
				Item->X = Item->CollectX + ((Item->CollectAnimX * Item->Counter) / Item->AnimDuration);
				Item->Y = Item->CollectY + ((Item->CollectAnimY * Item->Counter) / Item->AnimDuration);
				Item->Y += mm::Math::Trunc(DRAW2GAME(mm::Math::Sin((Item->Counter * MM_PI) / Item->AnimDuration) * 64.0f));
			}
			else
			{
				AddScore(Item->Score);

				if (TILE_IS_TREASURE(Item->Tile))
				{
					Item->X = Item->CollectX + Item->CollectAnimX;
					Item->Y = Item->CollectY + Item->CollectAnimY;
					Item->State = tt::ItemState_Collected;
				}
				else if (TILE_IS_CRYSTAL(Item->Tile))
				{
					AddEther(1);

					return TaskSystem->RemoveTask(Item);
				}
			}

			break;
		}
		case tt::ItemState_Lost:
		{
			Item->Y += DRAW2GAME(4);

			if (Item->Y > DRAW2GAME(tt::SCREEN_HEIGHT))
			{
				return TaskSystem->RemoveTask(Item);
			}

			break;
		}
		case tt::ItemState_EnemyDrop:
		{
			if (Item->Counter)
			{
				Item->Counter--;
				Item->X = Item->AbsX;
				Item->Y = Item->AbsY - SCROLL2GAME(Game.ScrollY);

				if (Item->HitByFlags)
				{
					PlaySe(4);

					if (Item->Tile)
					{
						AddHp(Game.BottleValue);
					}
					else
					{
						Game.Player->InvincibleCounter = 360;
					}

					return TaskSystem->RemoveTask(Item);
				}
			}
			else
			{
				return TaskSystem->RemoveTask(Item);
			}

			break;
		}
	}
}

void tt::Minigame::MoveEffect(tt::TaskBase* InTask)
{
	tt::Effect* Effect = mm::BaseCast<tt::Effect>(InTask);

	if (Effect->bPause)
	{
		return;
	}

	Effect->Counter++;
	Effect->X += Effect->SpeedX + mm::Math::Trunc(DRAW2GAME(mm::Math::Sin(Effect->Counter * 0.2f)));
	Effect->Y += Effect->SpeedY - SCROLL2GAME(Game.ScrollSpeed);

	if (Effect->Y < 0)
	{
		return TaskSystem->RemoveTask(Effect);
	}

	if (Effect->LifeCounter)
	{
		Effect->LifeCounter--;

		if (not Effect->LifeCounter)
		{
			return TaskSystem->RemoveTask(Effect);
		}
	}
}

void tt::Minigame::DrawPlayer(tt::TaskBase* InTask)
{
	tt::Player* Player = mm::BaseCast<tt::Player>(InTask);

	if (Player->DamageCounter)
	{
		if (Player->DamageCounter & 0x1)
		{
			return;
		}
	}
	else if (Player->InvincibleCounter)
	{
		if (Player->InvincibleCounter > 90)
		{
			if (Player->InvincibleCounter & 0x1)
			{
				return;
			}
		}
		else
		{
			if ((Player->InvincibleCounter & 0x3) == 3)
			{
				return;
			}
		}
	}

	uint8 SpriteIndex = Player->SpriteIndex;

	if (not ((Player->Counter / 16) & 0x1))
	{
		SpriteIndex++;
	}

	int32 OffsetX = 0;
	int32 OffsetY = 0;

	switch (Player->SpriteIndex)
	{
		case 2:
			OffsetY = -4;
			break;
		case 4:
			OffsetX = 5;
			OffsetY = -2;
			break;
		case 6:
			OffsetX = 8;
			break;
	}

	if (OffsetX)
	{
		if (Player->Flip & tt::SPRITE_FLIP_X)
		{
			OffsetX = -OffsetX;
		}
	}

	if (OffsetY)
	{
		if (Player->Flip & tt::SPRITE_FLIP_Y)
		{
			OffsetY = -OffsetY;
		}
	}

	DrawObject(tt::FILE_IMAGE_TORA, SpriteIndex, Player, OffsetX, OffsetY, tt::SPRITE_PRIO_BACK + 0x20);

	if (Player->MoveType == tt::PlayerMoveType_Down and Player->MoveDir != tt::PlayerMoveDir_None)
	{
		int8 AttackLength;

		if (Player->AttackCounter < 8)
		{
			AttackLength = Player->AttackCounter;
		}
		else
		{
			AttackLength = 15 - Player->AttackCounter;
		}

		struct AttackInfo
		{
			int8 X;
			int8 Y;
			int8 W;
			int8 H;
			uint8 SpriteIndex;
			uint8 Flip;
			uint8 Priority;
		};

		static constexpr AttackInfo AttackTable[] =
		{
			{   0,   0,   0,   0, 0, 0, 0 },
			{  -8, -16,   0, -16, 10, 2, 1 },
			{  -8,   8,   0,  16, 10, 0, 1 },
			{ -20,   0, -16,   0, 16, 0, 1 },
			{ -15, -12, -11, -11, 13, 2, 1 },
			{ -15,  12, -11,  11, 13, 0, 1 },
			{  12,   0,  16,   0, 16, 1, 1 },
			{  15, -12,  11, -11, 13, 3, 1 },
			{  15,  12,  11,  11, 13, 1, 1 },
		};

		const AttackInfo& AttackInfo = AttackTable[Player->MoveDir];
		int32 X = GAME2DRAW(Player->X) + AttackInfo.X + OffsetX;
		int32 Y = GAME2DRAW(Player->Y) + AttackInfo.Y + OffsetY;
		uint8 Priority = tt::SPRITE_PRIO_BACK + 0x20 + AttackInfo.Priority;

		if (AttackLength)
		{
			Player->AttackX = AttackInfo.W * 8 * AttackLength / 16;
			Player->AttackY = AttackInfo.H * 8 * AttackLength / 16;
			Player->AttackW = 12;
			Player->AttackH = 12;

			DrawObject(tt::FILE_IMAGE_TORA, AttackInfo.SpriteIndex + 1, X + Player->AttackX, Y + Player->AttackY, AttackInfo.Flip, Priority);

			for (int8 i = 0; i < AttackLength; ++i)
			{
				DrawObject(tt::FILE_IMAGE_TORA, AttackInfo.SpriteIndex + 2, X + (i * AttackInfo.W / 2), Y + (i * AttackInfo.H / 2), AttackInfo.Flip, Priority);
			}
		}
		else
		{
			DrawObject(tt::FILE_IMAGE_TORA, AttackInfo.SpriteIndex, X, Y, AttackInfo.Flip, Priority);

			Player->AttackW = 0;
			Player->AttackH = 0;
		}
	}
}

void tt::Minigame::DrawEnemy(tt::TaskBase* InTask)
{
	tt::Enemy* Enemy = mm::BaseCast<tt::Enemy>(InTask);

	if (Enemy->DamageCounter & 0x1)
	{
		return;
	}

	uint32 FileIndex = Enemy->FileIndex;
	uint32 SpriteIndex = 0;
	uint32 Priority = tt::SPRITE_PRIO_BACK + 0x10;

	switch (Enemy->FileIndex)
	{
		case tt::FILE_IMAGE_SHARK:
		case tt::FILE_IMAGE_SEA_URCHIN:
		case tt::FILE_IMAGE_TURTLE:
		case tt::FILE_IMAGE_JELLYFISH:
		case tt::FILE_IMAGE_SEA_SLUG:
		case tt::FILE_IMAGE_MONKFISH:
		case tt::FILE_IMAGE_EEL:
		case tt::FILE_IMAGE_CRAB:
		case tt::FILE_IMAGE_SHARK_RED:
		{
			SpriteIndex = ((Enemy->Counter / 4) & 0x1) ? 1 : 0;

			break;
		}
		case tt::FILE_IMAGE_TENTACLE:
		{
			static constexpr uint8 SpriteTable[] = { 0, 0, 0, 1, 2, 0, };

			SpriteIndex = SpriteTable[Enemy->Tentacle.SegmentIndex];

			break;
		}
		case tt::FILE_IMAGE_BONUS:
		{
			Enemy->Flip = ((Enemy->Counter / 32) & 0x1) ? tt::SPRITE_FLIP_X : 0;

			Priority = tt::SPRITE_PRIO_BACK;

			break;
		}
		case tt::FILE_MAX:
		{
			return;
		}
	}

	DrawObject(FileIndex, SpriteIndex, Enemy, Priority);
}

void tt::Minigame::DrawItem(tt::TaskBase* InTask)
{
	tt::Item* Item = mm::BaseCast<tt::Item>(InTask);

	uint32 FileIndex = 0;
	uint32 SpriteIndex = 0;
	uint8 Priority = tt::SPRITE_PRIO_BACK + 0x10;

	if (Item->State == tt::ItemState_EnemyDrop)
	{
		if (Item->Counter < 30)
		{
			return;
		}

		if (Item->Counter & 0x1)
		{
			return;
		}

		FileIndex = tt::FILE_IMAGE_ITEMS;
		SpriteIndex = 3 + Item->Tile;
	}
	else
	{
		if (Item->State != tt::ItemState_Spawn)
		{
			Priority = tt::SPRITE_PRIO_FRONT;
		}

		if (TILE_IS_TREASURE(Item->Tile))
		{
			FileIndex = tt::FILE_IMAGE_ITEMS;
			SpriteIndex = TreasureBoxInfos[TILE_TREASUREID(Item->Tile)].Type;
		}
		else if (TILE_IS_CRYSTAL(Item->Tile))
		{
			FileIndex = tt::FILE_IMAGE_ETHER;

			if ((Item->Counter / 16) & 0x3)
			{
				SpriteIndex = 0;
			}
			else
			{
				SpriteIndex = (Item->Counter / 4) & 0x3;
			}
		}
	}

	DrawObject(FileIndex, SpriteIndex, Item, Priority);
}

void tt::Minigame::DrawEffect(tt::TaskBase* InTask)
{
	tt::Effect* Effect = mm::BaseCast<tt::Effect>(InTask);

	if (Effect->bPause)
	{
		return;
	}

	DrawObject(tt::FILE_IMAGE_AIR_BUBBLE, 0, Effect, tt::SPRITE_PRIO_FRONT);
}

void tt::Minigame::DrawObject(uint32 InFileIndex, uint32 InSpriteIndex, int16 InX, int16 InY, uint8 InFlip, uint8 InPriority)
{
	tt::SpritePack& Sprite = SpritePacks[InFileIndex];

	if (Sprite.SpriteCount)
	{
		uint8 ObjIndex = AddObject();

		if (ObjIndex != NO_INDEX)
		{
			const tt::bin::Sprite* BinSprite = &Sprite.BinSprites[InSpriteIndex];
			tt::TileAttr Attr;

			Attr.TileIndex = Sprite.TileIndex + BinSprite->TileOffset;
			Attr.PaletteIndex = Sprite.PaletteIndex;

			Gpu->SetObj(ObjIndex, InFlip ^ BinSprite->Flip, InPriority, InX + BinSprite->OffsetX, InY + BinSprite->OffsetY, Attr, BinSprite->Width, BinSprite->Height);
		}
	}
}

void tt::Minigame::DrawObject(uint32 InFileIndex, uint32 InSpriteIndex, const tt::Entity* InTask, uint8 InPriority)
{
	DrawObject(InFileIndex, InSpriteIndex, InTask, 0, 0, InPriority);
}

void tt::Minigame::DrawObject(uint32 InFileIndex, uint32 InSpriteIndex, const tt::Entity* InTask, int16 InOffsetX, int16 InOffsetY, uint8 InPriority)
{
	tt::SpritePack& SpritePack = SpritePacks[InFileIndex];

	if (SpritePack.SpriteCount)
	{
		const tt::bin::Sprite* BinSprite = &SpritePack.BinSprites[InSpriteIndex];

		int16 X = GAME2DRAW(InTask->X) + InOffsetX;
		int16 Y = GAME2DRAW(InTask->Y) + InOffsetY;

		if (InTask->Flip & tt::SPRITE_FLIP_X)
		{
			X -= BinSprite->OffsetX + BinSprite->Width;
		}
		else
		{
			X += BinSprite->OffsetX;
		}

		if (InTask->Flip & tt::SPRITE_FLIP_Y)
		{
			Y -= BinSprite->OffsetY + BinSprite->Height;
		}
		else
		{
			Y += BinSprite->OffsetY;
		}

		if (mm::Math::IsWithin(Y, -BinSprite->Height, tt::SCREEN_HEIGHT))
		{
			uint8 ObjIndex = AddObject();

			if (ObjIndex != NO_INDEX)
			{
				tt::TileAttr Attr;

				Attr.TileIndex = SpritePack.TileIndex + BinSprite->TileOffset;
				Attr.PaletteIndex = SpritePack.PaletteIndex;

				Gpu->SetObj(ObjIndex, InTask->Flip ^ BinSprite->Flip, InPriority, X, Y, Attr, BinSprite->Width, BinSprite->Height);
			}
		}
	}
}

void tt::Minigame::DrawFront(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint16 InTileIndex, uint8 InWidth, uint8 InHeight)
{
	for (uint32 y = 0; y < InHeight; ++y)
	{
		for (uint32 x = 0; x < InWidth; ++x)
		{
			Gpu->SetFront(InX + x, InY + y, tt::TileAttr(InTileIndex, InPaletteIndex));
		}
	}
}

void tt::Minigame::DrawFrontText(uint8 InX, uint8 InY, uint8 InPaletteIndex, const char* InText)
{
	uint32 Index = 0;

	while (char c = InText[Index])
	{
		Gpu->SetFront(InX + Index, InY, tt::TileAttr(c, InPaletteIndex));

		Index++;
	}
}

void tt::Minigame::DrawFrontNumber(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint32 InNumber, bool bInTrailingDot)
{
	char Text[8];

	GetNumberText(Text, InNumber, bInTrailingDot);
	DrawFrontText(InX, InY, InPaletteIndex, Text);
}

void tt::Minigame::ClearFront(uint8 InX, uint8 InY, uint8 InWidth, uint8 InHeight)
{
	DrawFront(InX, InY, 0, 0, InWidth, InHeight);
}

void tt::Minigame::DrawBack(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint16 InTileIndex, uint8 InWidth, uint8 InHeight)
{
	for (uint32 y = 0; y < InHeight; ++y)
	{
		for (uint32 x = 0; x < InWidth; ++x)
		{
			Gpu->SetBack(InX + x, InY + y, tt::TileAttr(InTileIndex, InPaletteIndex));
		}
	}
}

void tt::Minigame::DrawBackText(uint8 InX, uint8 InY, uint8 InPaletteIndex, const char* InText)
{
	uint32 Index = 0;

	while (char c = InText[Index])
	{
		Gpu->SetBack(InX + Index, InY, tt::TileAttr(c, InPaletteIndex));

		Index++;
	}
}

void tt::Minigame::DrawBackNumber(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint32 InNumber, bool bInTrailingDot)
{
	char Text[8];

	GetNumberText(Text, InNumber, bInTrailingDot);
	DrawBackText(InX, InY, InPaletteIndex, Text);
}

void tt::Minigame::ClearBack(uint8 InX, uint8 InY, uint8 InWidth, uint8 InHeight)
{
	DrawBack(InX, InY, 0, 0, InWidth, InHeight);
}

void tt::Minigame::DrawUi(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint16 InTileIndex, uint8 InWidth, uint8 InHeight)
{
	for (uint32 y = 0; y < InHeight; ++y)
	{
		for (uint32 x = 0; x < InWidth; ++x)
		{
			Gpu->SetUi(InX + x, InY + y, tt::TileAttr(InTileIndex, InPaletteIndex));
		}
	}
}

void tt::Minigame::DrawUiText(uint8 InX, uint8 InY, uint8 InPaletteIndex, const char* InText)
{
	uint32 Index = 0;

	while (char c = InText[Index])
	{
		Gpu->SetUi(InX + Index, InY, tt::TileAttr(c, InPaletteIndex));

		Index++;
	}
}

void tt::Minigame::DrawUiNumber(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint32 InNumber, bool bInTrailingDot)
{
	char Text[8];

	GetNumberText(Text, InNumber, bInTrailingDot);
	DrawUiText(InX, InY, InPaletteIndex, Text);
}

void tt::Minigame::DrawUiSprite(uint8 InX, uint8 InY, uint8 InFileIndex, uint16 InTileIndex, uint8 InWidth, uint8 InHeight)
{
	DrawUi(InX, InY, SpritePacks[InFileIndex].PaletteIndex, SpritePacks[InFileIndex].TileIndex + InTileIndex, InWidth, InHeight);
}

void tt::Minigame::ClearUi(uint8 InX, uint8 InY, uint8 InWidth, uint8 InHeight)
{
	DrawUi(InX, InY, 0, 0, InWidth, InHeight);
}

bool tt::Minigame::FadeIn()
{
	if (Fade < UINT8_MAX - 16)
	{
		Fade += 16;
	}
	else
	{
		Fade = UINT8_MAX;
	}

	Gpu->SetFade(Fade);

	return Fade == UINT8_MAX;
}

bool tt::Minigame::FadeOut()
{
	if (Fade > 16)
	{
		Fade -= 16;
	}
	else
	{
		Fade = 0;
	}

	Gpu->SetFade(Fade);

	return Fade == 0;
}

void tt::Minigame::SetFade(uint8 InValue)
{
	Fade = InValue;

	Gpu->SetFade(Fade);
}

uint8 tt::Minigame::AddObject()
{
	if (ObjectCount >= tt::OBJECT_MAX)
	{
		return NO_INDEX;
	}

	return ObjectCount++;
}

void tt::Minigame::ClearObjects()
{
	ObjectCount = 0;

	for (uint32 i = 0; i < tt::OBJECT_MAX; ++i)
	{
		Gpu->ClearObj(i);
	}
}

tt::TaskBase* tt::Minigame::AddTask()
{
	if (tt::TaskBase* Task = TaskSystem->AddTask())
	{
		return Task;
	}

	tt::TaskBase* Task = TaskSystem->EnumTask(nullptr);

	while (Task)
	{
		if (Task->MoveCallback == &tt::Minigame::MoveEffect)
		{
			TaskSystem->RemoveTask(Task);

			return TaskSystem->AddTask();
		}

		Task = TaskSystem->EnumTask(Task);
	}

	return nullptr;
}

uint8 tt::Minigame::GetStageTile(uint32 InX, uint32 InY)
{
	return *mm::Mem::Offset<uint8>(StageData, sizeof(tt::bin::Stage), mm::Math::Index2D(InY, InX, StageData->Width));
}

uint32 tt::Minigame::LoadSprite(uint16 InTileIndex, uint8 InPaletteIndex, uint32 InFileIndex)
{
	tt::SpritePack& SpritePack = SpritePacks[InFileIndex];

	SpritePack.TileIndex = InTileIndex;
	SpritePack.PaletteIndex = InPaletteIndex;

	const tt::bin::Image* BinImage = GetArchiveData<tt::bin::Image>(BinArchive, InFileIndex);

	SpritePack.SpriteCount = BinImage->SpriteCount;

	if (SpritePack.SpriteCount)
	{
		uint32 TileCount;

		if (BinImage->Width)
		{
			TileCount = (BinImage->Width * BinImage->Height) / (tt::TILE_SIZE_PIXELS * tt::TILE_SIZE_PIXELS);
		}
		else
		{
			TileCount = BinImage->TileCount;
		}

		SpritePack.BinSprites = mm::Mem::Offset<tt::bin::Sprite>(BinImage, sizeof(tt::bin::Image) + BinImage->PaletteSize + TileCount * tt::TILE_SIZE_PIXELS * sizeof(uint32));
	}
	else
	{
		SpritePack.BinSprites = nullptr;
	}

	LoadPalette(InPaletteIndex, BinImage);

	return LoadImage(InTileIndex, BinImage);
}

uint32 tt::Minigame::LoadImage(uint16 InTileIndex, const tt::bin::Image* InBinImage)
{
	if (not InBinImage)
	{
		return 0;
	}

	const uint32* BinTileData = mm::Mem::Offset<uint32>(InBinImage, sizeof(tt::bin::Image) + InBinImage->PaletteSize);

	if (InBinImage->Width)
	{
		uint32 Stride = ((InBinImage->Width - 1) / tt::TILE_SIZE_PIXELS) + 1;

		for (uint32 y = 0; y < InBinImage->Height; ++y)
		{
			for (uint32 x = 0; x < InBinImage->Width; x += tt::TILE_SIZE_PIXELS)
			{
				Gpu->SetTile(InTileIndex, mm::Math::Index2D(y, x / tt::TILE_SIZE_PIXELS, Stride), mm::Bit::SwapEndian(BinTileData[mm::Math::Index2D(y, x / tt::TILE_SIZE_PIXELS, Stride)]));
			}
		}

		return (InBinImage->Width * InBinImage->Height) / (tt::TILE_SIZE_PIXELS * tt::TILE_SIZE_PIXELS);
	}
	else
	{
		Gpu->SetTile(InTileIndex, BinTileData, InBinImage->TileCount * tt::TILE_SIZE_PIXELS * tt::BPP);

		return InBinImage->TileCount;
	}
}

void tt::Minigame::LoadData(uint16 InTileIndex, const uint32* InData, uint8 InWidth, uint8 InHeight)
{
	uint32 Stride = ((InWidth - 1) / tt::TILE_SIZE_PIXELS) + 1;

	for (uint32 y = 0; y < InHeight; ++y)
	{
		for (uint32 x = 0; x < InWidth; x += tt::TILE_SIZE_PIXELS)
		{
			Gpu->SetTile(InTileIndex, mm::Math::Index2D(x / tt::TILE_SIZE_PIXELS, y, InHeight), mm::Bit::SwapEndian(InData[mm::Math::Index2D(y, x / tt::TILE_SIZE_PIXELS, Stride)]));
		}
	}
}

void tt::Minigame::LoadPalette(uint8 InPaletteIndex, const tt::bin::Image* InBinImage)
{
	if (InBinImage->PaletteSize)
	{
		Gpu->SetPalette(InPaletteIndex, mm::Mem::Offset<mm::Col3b>(InBinImage, sizeof(tt::bin::Image)));
	}
}

template <typename TType>
static TType StreamRead(const void*& InOutStream)
{
	TType Value = *mm::Cast<TType>(InOutStream);

	InOutStream = mm::Mem::Offset(InOutStream, sizeof(TType));

	return Value;
}

void tt::Minigame::UpdateTitleVm()
{
	while (Title.BinVmStream)
	{
		tt::TitleVmOp Op;

		do
		{
			Op = StreamRead<tt::TitleVmOp>(Title.BinVmStream);
		}
		while (not Op);

		if (mm::Math::IsWithin(Op, 16, 63))
		{
			uint8 Register = StreamRead<uint8>(Title.BinVmStream);
			uint8 Value = StreamRead<uint8>(Title.BinVmStream);

			if (not (Op & tt::TitleVmOp_ConstantMask))
			{
				Value = Title.VmRegisters[Value];
			}

			Op &= ~tt::TitleVmOp_ConstantMask;

			switch (Op)
			{
				case tt::TitleVmOp_Set:
				{
					Title.VmRegisters[Register] = Value;

					break;
				}
				case tt::TitleVmOp_Add:
				{
					Title.VmRegisters[Register] += Value;

					break;
				}
				case tt::TitleVmOp_And:
				{
					Title.VmRegisters[Register] &= Value;

					break;
				}
				case tt::TitleVmOp_Or:
				{
					Title.VmRegisters[Register] |= Value;

					break;
				}
				case tt::TitleVmOp_Xor:
				{
					Title.VmRegisters[Register] ^= Value;

					break;
				}
				case tt::TitleVmOp_Lsh:
				{
					Title.VmRegisters[Register] <<= Value;

					break;
				}
				case tt::TitleVmOp_Rsh:
				{
					Title.VmRegisters[Register] >>= Value;

					break;
				}
				case tt::TitleVmOp_Mul:
				{
					Title.VmRegisters[Register] *= Value;

					break;
				}
				case tt::TitleVmOp_Div:
				{
					Title.VmRegisters[Register] /= Value;

					break;
				}
				case tt::TitleVmOp_Mod:
				{
					Title.VmRegisters[Register] %= Value;

					break;
				}
				case tt::TitleVmOp_Jeq:
				{
					uint16 Offset = StreamRead<uint16>(Title.BinVmStream);

					if (Title.VmRegisters[Register] == Value)
					{
						Title.BinVmStream = mm::Mem::Offset(Title.BinVmStreamStart, Offset);
					}

					break;
				}
				case tt::TitleVmOp_Jne:
				{
					uint16 Offset = StreamRead<uint16>(Title.BinVmStream);

					if (Title.VmRegisters[Register] != Value)
					{
						Title.BinVmStream = mm::Mem::Offset(Title.BinVmStreamStart, Offset);
					}

					break;
				}
				case tt::TitleVmOp_Jl:
				{
					uint16 Offset = StreamRead<uint16>(Title.BinVmStream);

					if (Title.VmRegisters[Register] < Value)
					{
						Title.BinVmStream = mm::Mem::Offset(Title.BinVmStreamStart, Offset);
					}

					break;
				}
				default:
				{
					MM_UNREACHABLE();
				}
			}
		}
		else if (mm::Math::IsWithin(Op, tt::TitleVmOp_ObjInit, 78))
		{
			tt::TitleVmObj& TitleVmObj = Title.VmObjects[StreamRead<uint8>(Title.BinVmStream)];

			switch (Op)
			{
				case tt::TitleVmOp_ObjInit:
				{
					TitleVmObj.FileIndex = StreamRead<uint8>(Title.BinVmStream);
					TitleVmObj.SpriteIndex = StreamRead<uint8>(Title.BinVmStream);
					TitleVmObj.X = StreamRead<int8>(Title.BinVmStream) << 8;
					TitleVmObj.Y = StreamRead<int8>(Title.BinVmStream) << 8;
					TitleVmObj.Flip = StreamRead<uint8>(Title.BinVmStream);
					TitleVmObj.Priority = StreamRead<uint8>(Title.BinVmStream);

					if (uint16 AnimOffset = StreamRead<uint16>(Title.BinVmStream))
					{
						TitleVmObj.BinAnimData = mm::Mem::Offset<uint8>(Title.BinVmStreamStart, AnimOffset);
						TitleVmObj.AnimWait = 0;
						TitleVmObj.AnimCursor = 0;
					}
					else
					{
						TitleVmObj.BinAnimData = nullptr;
					}

					break;
				}
				case tt::TitleVmOp_ObjClear:
				{
					TitleVmObj.FileIndex = 0;

					break;
				}
				case tt::TitleVmOp_ObjSet:
				{
					uint8 Flags = StreamRead<uint8>(Title.BinVmStream);

					if (Flags & 0x1)
					{
						TitleVmObj.FileIndex = StreamRead<uint8>(Title.BinVmStream);
					}

					if (Flags & 0x2)
					{
						TitleVmObj.SpriteIndex = StreamRead<uint8>(Title.BinVmStream);
					}

					if (Flags & 0x4)
					{
						TitleVmObj.X = StreamRead<int8>(Title.BinVmStream) << 8;
					}

					if (Flags & 0x8)
					{
						TitleVmObj.Y = StreamRead<int8>(Title.BinVmStream) << 8;
					}

					if (Flags & 0x10)
					{
						TitleVmObj.Flip = StreamRead<uint8>(Title.BinVmStream);
					}

					if (Flags & 0x20)
					{
						TitleVmObj.Priority = StreamRead<uint8>(Title.BinVmStream);
					}

					if (Flags & 0x40)
					{
						if (uint16 AnimOffset = StreamRead<uint16>(Title.BinVmStream))
						{
							TitleVmObj.BinAnimData = mm::Mem::Offset<uint8>(Title.BinVmStreamStart, AnimOffset);
							TitleVmObj.AnimWait = 0;
							TitleVmObj.AnimCursor = 0;
						}
						else
						{
							TitleVmObj.BinAnimData = nullptr;
						}
					}

					break;
				}
				case tt::TitleVmOp_ObjAdd:
				{
					uint8 Flags = StreamRead<uint8>(Title.BinVmStream);

					if (Flags & 0x1)
					{
						TitleVmObj.FileIndex += StreamRead<int8>(Title.BinVmStream);
					}

					if (Flags & 0x2)
					{
						TitleVmObj.SpriteIndex += StreamRead<int8>(Title.BinVmStream);
					}

					if (Flags & 0x4)
					{
						TitleVmObj.X += StreamRead<int8>(Title.BinVmStream) << 6;
					}

					if (Flags & 0x8)
					{
						TitleVmObj.Y += StreamRead<int8>(Title.BinVmStream) << 6;
					}

					if (Flags & 0x10)
					{
						TitleVmObj.Flip += StreamRead<int8>(Title.BinVmStream);
					}

					if (Flags & 0x20)
					{
						TitleVmObj.Priority += StreamRead<int8>(Title.BinVmStream);
					}

					break;
				}
				case tt::TitleVmOp_ObjAnim:
				{
					if (uint16 AnimOffset = StreamRead<uint16>(Title.BinVmStream))
					{
						TitleVmObj.BinAnimData = mm::Mem::Offset<uint8>(Title.BinVmStreamStart, AnimOffset);
						TitleVmObj.AnimWait = 0;
						TitleVmObj.AnimCursor = 0;
					}
					else
					{
						TitleVmObj.BinAnimData = nullptr;
					}

					break;
				}
				default:
				{
					MM_UNREACHABLE();
				}
			}
		}
		else if (Op == tt::TitleVmOp_Jump)
		{
			Title.BinVmStream = mm::Mem::Offset(Title.BinVmStreamStart, StreamRead<uint16>(Title.BinVmStream));
		}
		else if (Op == tt::TitleVmOp_Wait)
		{
			break;
		}
		else if (Op == tt::TitleVmOp_Clear)
		{
			Title.BinVmStream = nullptr;

			for (uint32 i = 0; i < mm::CountOf(Title.VmObjects); ++i)
			{
				Title.VmObjects[i].FileIndex = 0;
			}
		}
		else
		{
			Title.BinVmStream = nullptr;
		}
	}

	for (uint32 i = 0; i < mm::CountOf(Title.VmObjects); ++i)
	{
		tt::TitleVmObj& TitleVmObj = Title.VmObjects[i];

		if (TitleVmObj.FileIndex != 0)
		{
			if (TitleVmObj.BinAnimData)
			{
				if (TitleVmObj.AnimWait)
				{
					TitleVmObj.AnimWait--;
				}
				else
				{
					TitleVmObj.AnimWait = TitleVmObj.BinAnimData[TitleVmObj.AnimCursor] - 1;
					TitleVmObj.SpriteIndex = TitleVmObj.BinAnimData[TitleVmObj.AnimCursor + 1];

					if (TitleVmObj.BinAnimData[TitleVmObj.AnimCursor + 2])
					{
						TitleVmObj.AnimCursor += 2;
					}
					else
					{
						TitleVmObj.AnimCursor = 0;
					}
				}
			}
		}
	}
}

void tt::Minigame::SetupCellAnime(uint32 InIndex)
{
	CellAnimeImage = GetArchiveData<tt::bin::Image>(BinArchive, tt::FILE_IMAGE_CELL_ANIME + InIndex);
	CellAnimeIndex = 0;
	CellAnimeWait = 1;

	csvb::Data CellAnimeCsvb;

	CellAnimeCsvb.Initialize(GfMem_Program, GetArchiveData<void>(BinArchive, tt::FILE_CSVB_CELL_ANIME), GetArchiveSize(BinArchive, tt::FILE_CSVB_CELL_ANIME));

	CellAnimeDurations[0] = CellAnimeCsvb.GetInt(InIndex, 0);
	CellAnimeDurations[1] = CellAnimeCsvb.GetInt(InIndex, 1);
}

void tt::Minigame::UpdateCellAnime()
{
	CellAnimeWait--;

	if (CellAnimeWait)
	{
		return;
	}

	CellAnimeIndex = 1 - CellAnimeIndex;
	CellAnimeWait = CellAnimeDurations[CellAnimeIndex];

	LoadData(0x140, mm::Mem::Offset<uint32>(CellAnimeImage, sizeof(tt::bin::Image) + CellAnimeImage->PaletteSize + (CellAnimeIndex << 11)), 64, 64);
}

void tt::Minigame::PlayBgm(uint32 InBgmId)
{
	if (BgmHandle)
	{
		fw::SoundManager::Get().Stop(BgmHandle, 0.0f);
	}

	BgmHandle = fw::SoundManager::Get().PlayBgm(mm::Str256::Format("stream/bgm/m102%c.wav", 'a' + InBgmId), 1.0f, false, fw::SoundCategory_MenuBgm);

	fw::SoundManager::Get().SetPitch(BgmHandle, 1.0f, 0.0f);
}

void tt::Minigame::PlaySe(uint32 InSoundId)
{
	if (InSoundId and SoundResource)
	{
		fw::SoundManager::Get().PlaySe(InSoundId, SoundResource->GetPack(), 1.0f, fw::SoundCategory_System);
	}
}

bool tt::Minigame::GetVxVy(int32 InDx, int32 InDy, int32 InSpeed, int32& OutVx, int32& OutVy)
{
	float Fdx = GAME2DRAW(InDx);
	float Fdy = GAME2DRAW(InDy);
	float Dist = mm::Math::Sqrt(mm::Math::Sqr(Fdx) + mm::Math::Sqr(Fdy));

	if (Dist >= GAME2DRAW(InSpeed))
	{
		float Ratio = -InSpeed / Dist;

		OutVx = mm::Math::Trunc(Fdx * Ratio);
		OutVy = mm::Math::Trunc(Fdy * Ratio);

		return true;
	}
	else
	{
		OutVx = 0;
		OutVy = 0;

		return false;
	}
}

void tt::Minigame::GetPlayerPos(int32& OutX, int32& OutY)
{
	OutX = Game.Player->X;
	OutY = Game.Player->Y + SCROLL2GAME(Game.ScrollY);
}

void tt::Minigame::GetPlayerDxDy(int32 InX, int32 InY, int32& OutDx, int32& OutDy)
{
	int32 X;
	int32 Y;

	GetPlayerPos(X, Y);

	OutDx = InX - X;
	OutDy = InY - Y;
}

uint32 tt::Minigame::GetPlayerDist(int32 InX, int32 InY)
{
	int32 Dx;
	int32 Dy;

	GetPlayerDxDy(InX, InY, Dx, Dy);

	float Fdx = GAME2DRAW(Dx);
	float Fdy = GAME2DRAW(Dy);

	return mm::Math::Trunc(mm::Math::Sqrt(mm::Math::Sqr(Fdx) + mm::Math::Sqr(Fdy)));
}

bool tt::Minigame::GetPlayerVxVy(int32 InX, int32 InY, int32 InSpeed, int32& OutVx, int32& OutVy)
{
	int32 Dx;
	int32 Dy;

	GetPlayerDxDy(InX, InY, Dx, Dy);

	float Fdx = GAME2DRAW(Dx);
	float Fdy = GAME2DRAW(Dy);
	float Dist = mm::Math::Sqrt(mm::Math::Sqr(Fdx) + mm::Math::Sqr(Fdy));

	if (Dist >= 1.0f)
	{
		float Ratio = -InSpeed / Dist;

		OutVx = mm::Math::Trunc(Fdx * Ratio);
		OutVy = mm::Math::Trunc(Fdy * Ratio);

		return true;
	}
	else
	{
		OutVx = 0;
		OutVy = 0;

		return false;
	}
}

tt::Effect* tt::Minigame::CreateAirBubble()
{
	tt::Effect* Effect = mm::BaseCast<tt::Effect>(TaskSystem->AddTask());

	if (Effect)
	{
		Effect->MoveCallback.Bind(this, &tt::Minigame::MoveEffect);
		Effect->DrawCallback.Bind(this, &tt::Minigame::DrawEffect);
		Effect->Name = "awa";
		Effect->Flip = 0;
		Effect->X = DRAW2GAME(1024);
		Effect->Y = DRAW2GAME(0);
		Effect->HitFlags = tt::HitFlag_None;
		Effect->bPause = false;
		Effect->Counter = Rand.Int(UINT8_MAX);
		Effect->LifeCounter = 0;
		Effect->SpeedX = 0;
		Effect->SpeedY = Rand.Int(UINT8_MAX) - 640;
	}

	return Effect;
}

void tt::Minigame::AddHp(int32 InHp)
{
	if (InHp)
	{
		Game.Hp = mm::Math::Clamp(Game.Hp + InHp, 0, PlayerInfo.Hp);
		Game.HpAnimCounter = 7;
	}
}

void tt::Minigame::AddScore(uint32 InScore)
{
	Game.Score += InScore;
	Game.ScoreAnimCounter = 30;
	SaveData.TotalScore += InScore;
}

void tt::Minigame::AddEther(uint32 InEther)
{
	Game.Ether += InEther;
	SaveData.TotalEther += InEther;
}

void tt::Minigame::AddBonusEther(uint32 InEther)
{
	Game.BonusEther += InEther;
	SaveData.TotalEther += InEther;
}

void tt::Minigame::AddKill(uint32 InEnemyId)
{
	Game.Kills += 1;
	SaveData.TotalKills[InEnemyId] += 1;
}

void tt::Minigame::GetNumberText(char* OutBuffer, uint32 InScore, bool bInEasyMode)
{
	if (InScore & tt::EASY_MODE_MASK)
	{
		bInEasyMode = true;
		InScore &= ~tt::EASY_MODE_MASK;
	}

	for (uint32 i = 0; i < 6; ++i)
	{
		if (InScore > 0 or i == 0)
		{
			OutBuffer[5 - i] = '0' + (InScore % 10);
		}
		else
		{
			OutBuffer[5 - i] = ' ';
		}

		InScore /= 10;
	}

	if (bInEasyMode)
	{
		OutBuffer[6] = '.';
		OutBuffer[7] = '\0';
	}
	else
	{
		OutBuffer[6] = '\0';
	}
}

int32 tt::Minigame::CollectItem(uint8 InTreasureBoxId, tt::Item* InItem)
{
	if (TreasureBoxInfos[InTreasureBoxId].Type == tt::TreasureBoxType_WeaponUpgrade)
	{
		if (Game.WeaponUpgrade)
		{
			AddScore(TreasureBoxInfos[InTreasureBoxId].Rewards[0].RewardId);

			return NO_INDEX;
		}
		else
		{
			Game.WeaponUpgrade = InItem;

			return 0;
		}
	}
	else
	{
		int32 SlotIndex = 0;

		for (uint32 i = 0; i < tt::COLLECTED_TREASURE_BOX_MAX; ++i)
		{
			tt::TreasureBox& CollectedItem = Game.CollectedTreasureBoxes[i];

			if (CollectedItem.TreasureBoxId == NO_INDEX)
			{
				CollectedItem.TreasureBoxId = InTreasureBoxId;
				CollectedItem.Item = InItem;

				return SlotIndex;
			}
			else if (TreasureBoxInfos[CollectedItem.TreasureBoxId].Type == tt::TreasureBoxType_Small)
			{
				SlotIndex++;
			}
		}

		return NO_INDEX;
	}
}

void tt::Minigame::RedeemTreasureBox(uint8 InTreasureBoxId, uint16& OutItemId, uint16* OutEtherCrystalItemId)
{
	uint32 RewardCount = 0;
	uint16 RewardIds[tt::TREASURE_BOX_REWARD_MAX];
	const tt::TreasureBoxInfo& TreasureBoxInfo = TreasureBoxInfos[InTreasureBoxId];

	for (uint32 i = 0; i < tt::TREASURE_BOX_REWARD_MAX; ++i)
	{
		const tt::TreasureBoxRewardInfo& RewardInfo = TreasureBoxInfo.Rewards[i];

		if (RewardInfo.RewardId)
		{
			if (not RewardInfo.ConditionId or GfGameCondition::IsCondition(RewardInfo.ConditionId))
			{
				RewardIds[RewardCount++] = RewardInfo.RewardId;
			}
		}
	}

	if (RewardCount == 0)
	{
		for (uint32 i = 0; i < tt::TREASURE_BOX_REWARD_MAX; ++i)
		{
			const tt::TreasureBoxRewardInfo& RewardInfo = TreasureBoxInfo.Rewards[i];

			if (RewardInfo.RewardId)
			{
				RewardIds[RewardCount++] = RewardInfo.RewardId;

				break;
			}
		}
	}

	uint16 RewardId = RewardIds[Rand.IntExc(RewardCount)];
	int8 Rate = Rand.IntExc(100);

	if (OutEtherCrystalItemId)
	{
		const tt::RewardItemInfo& RewardItemInfo = RewardInfos[RewardId].Items[tt::REWARD_ITEM_MAX - 1];

		*OutEtherCrystalItemId = RewardItemInfo.ItemId;

		if (TreasureBoxInfos[InTreasureBoxId].Type == tt::TreasureBoxType_Big)
		{
			Rate -= RewardItemInfo.Rate;
		}
	}

	OutItemId = 0;

	for (uint32 i = 0; i < tt::REWARD_ITEM_MAX; ++i)
	{
		const tt::RewardItemInfo& RewardItemInfo = RewardInfos[RewardId].Items[i];

		Rate -= RewardItemInfo.Rate;

		if (Rate < 0)
		{
			OutItemId = RewardItemInfo.ItemId;

			break;
		}
	}
}

tt::Entity* tt::Minigame::CheckHit(uint8& OutMapHitBitmap)
{
	tt::Player* Player = Game.Player;

	if (not Player->HitFlags or Player->HitByFlags)
	{
		return nullptr;
	}

	if (uint8 MapHitBitmap = CheckMapHit())
	{
		OutMapHitBitmap = MapHitBitmap;

		Player->HitByFlags |= tt::HitFlag_Map;
	}
	else
	{
		tt::Entity* Entity = (tt::Entity*)TaskSystem->EnumTask(nullptr);

		while (Entity)
		{
			int32 PlayerMinX = GAME2DRAW(Player->X) + Player->HitX;
			int32 PlayerMinY = GAME2DRAW(Player->Y) + Player->HitY;
			int32 PlayerMaxX = PlayerMinX + Player->HitW;
			int32 PlayerMaxY = PlayerMinY + Player->HitH;

			if (Entity != Player and not Entity->HitByFlags)
			{
				if (tt::HitFlags HitFlags = (Entity->HitFlags & Player->HitFlags))
				{
					int32 EntityMinX = GAME2DRAW(Entity->X) + Entity->HitX;
					int32 EntityMinY = GAME2DRAW(Entity->Y) + Entity->HitY;
					int32 EntityMaxX = EntityMinX + Entity->HitW;
					int32 EntityMaxY = EntityMinY + Entity->HitH;

					if (EntityMinX < PlayerMaxX and EntityMinY < PlayerMaxY and EntityMaxX > PlayerMinX and EntityMaxY > PlayerMinY)
					{
						Player->HitByFlags |= HitFlags;
						Entity->HitByFlags |= HitFlags;

						return Entity;
					}
				}
			}

			Entity = (tt::Entity*)TaskSystem->EnumTask(Entity);
		}
	}

	return nullptr;
}

uint8 tt::Minigame::CheckMapHit()
{
	tt::Player* Player = Game.Player;

	int32 HitMinX = GAME2DRAW(Player->X) + Player->HitX;

	if (HitMinX > 512)
	{
		return 0;
	}

	int32 HitMinY = GAME2DRAW(Player->Y) + SCROLL2DRAW(Game.ScrollY) + Player->HitY;

	if (HitMinY < 0)
	{
		return 3;
	}

	int32 HitMaxX = HitMinX + Player->HitW - 1;
	int32 HitMaxY = HitMinY + Player->HitH - 1;

	HitMinX = mm::Math::ClampExc(HitMinX, 0, tt::PLAY_AREA_WIDTH);
	HitMinY = mm::Math::ClampExc(HitMinY, 0, tt::PLAY_AREA_HEIGHT + SCROLL2DRAW(Game.ScrollYMax));
	HitMaxX = mm::Math::ClampExc(HitMaxX, 0, tt::PLAY_AREA_WIDTH);
	HitMaxY = mm::Math::ClampExc(HitMaxY, 0, tt::PLAY_AREA_HEIGHT + SCROLL2DRAW(Game.ScrollYMax));

	int32 TileMinX = HitMinX / 16;
	int32 TileMinY = HitMinY / 16;
	int32 TileMaxX = HitMaxX / 16;
	int32 TileMaxY = HitMaxY / 16;

	uint8 HitBitmap = 0;

	if (TILE_IS_WALL(GetStageTile(TileMinX, TileMinY)))
	{
		mm::Bit::Set(HitBitmap, 0);
	}

	if (TILE_IS_WALL(GetStageTile(TileMaxX, TileMinY)))
	{
		mm::Bit::Set(HitBitmap, 1);
	}

	if (TILE_IS_WALL(GetStageTile(TileMinX, TileMaxY)))
	{
		mm::Bit::Set(HitBitmap, 2);
	}

	if (TILE_IS_WALL(GetStageTile(TileMaxX, TileMaxY)))
	{
		mm::Bit::Set(HitBitmap, 3);
	}

	return HitBitmap;
}

tt::Enemy* tt::Minigame::CheckAttack()
{
	tt::Player* Player = Game.Player;

	if (not Player->HitFlags or Player->HitByFlags)
	{
		return nullptr;
	}

	if (not Player->AttackW)
	{
		return nullptr;
	}

	tt::HitFlags PlayerHitFlags = tt::HitFlag_Enemy;

	if (Player->bWeaponItemPick)
	{
		PlayerHitFlags |= tt::HitFlag_Item;
	}

	tt::Entity* Entity = (tt::Entity*)TaskSystem->EnumTask(nullptr);

	while (Entity)
	{
		int32 AttackMinX = GAME2DRAW(Player->X) + Player->AttackX - Player->AttackW;
		int32 AttackMinY = GAME2DRAW(Player->Y) + Player->AttackY - Player->AttackH;
		int32 AttackMaxX = AttackMinX + (Player->AttackW * 2);
		int32 AttackMaxY = AttackMinY + (Player->AttackH * 2);

		if (Entity != Player and not Entity->HitByFlags)
		{
			if (tt::HitFlags HitFlags = (Entity->HitFlags & PlayerHitFlags))
			{
				int32 EntityMinX = GAME2DRAW(Entity->X) + Entity->HitX;
				int32 EntityMinY = GAME2DRAW(Entity->Y) + Entity->HitY;
				int32 EntityMaxX = EntityMinX + Entity->HitW;
				int32 EntityMaxY = EntityMinY + Entity->HitH;

				if (EntityMinX < AttackMaxX and EntityMinY < AttackMaxY and EntityMaxX > AttackMinX and EntityMaxY > AttackMinY)
				{
					Entity->HitByFlags |= HitFlags;

					if (Entity->HitFlags & tt::HitFlag_Enemy)
					{
						return (tt::Enemy*)Entity;
					}
					else
					{
						return nullptr;
					}
				}
			}
		}

		Entity = (tt::Entity*)TaskSystem->EnumTask(Entity);
	}

	return nullptr;
}

uint8 tt::Minigame::CheckMapAttack(int32 InX, int32 InY)
{
	if (StageData)
	{
		if (mm::Math::IsWithinExc(InX, 0, tt::PLAY_AREA_WIDTH) and mm::Math::IsWithinExc(InY, 0, tt::PLAY_AREA_HEIGHT + SCROLL2DRAW(Game.ScrollYMax)))
		{
			return GetStageTile(InX / 16, InY / 16);
		}
	}

	return TILE_ID_WALL_START;
}

void tt::Minigame::DamageEnemy(tt::Enemy* InEnemy, tt::PlayerMoveDir InMoveDir)
{
	PlaySe(2);

	if (not InEnemy->DamageCounter)
	{
		InEnemy->DamageCounter = InEnemy->BackTime;
		InEnemy->DamageDir = InMoveDir;
	}

	if (InEnemy->Hp > 1)
	{
		return;
	}

	AddScore(InEnemy->Score);
	AddKill(TILE_ENEMYID(InEnemy->Tile));

	int32 RandomDrop = Rand.IntExc(10000);

	if (RandomDrop < (Game.StarRate + Game.BottleRate))
	{
		if (tt::Item* Item = mm::BaseCast<tt::Item>(AddTask()))
		{
			Item->MoveCallback.Bind(this, &tt::Minigame::MoveItem);
			Item->DrawCallback.Bind(this, &tt::Minigame::DrawItem);
			Item->Name = "item";
			Item->X = InEnemy->X;
			Item->Y = InEnemy->Y;
			Item->Flip = 0;
			Item->HitX = -10;
			Item->HitY = -10;
			Item->HitW = 20;
			Item->HitH = 20;
			Item->Tile = RandomDrop < Game.StarRate ? 0 : 1;
			Item->State = tt::ItemState_EnemyDrop;
			Item->Counter = 150;
			Item->AnimDuration = 0;
			Item->AbsX = InEnemy->AbsX;
			Item->AbsY = InEnemy->AbsY;
			Item->HitFlags = tt::HitFlag_Item;
			Item->HitByFlags = tt::HitFlag_None;
			Item->Score = 0;
		}
	}
}

void tt::Minigame::GetResult(tt::Result& OutResult) const
{
	uint32 Score = 0;

	for (const GfMinigameHighScoreData& HighScore : SaveData.HighScores)
	{
		Score = mm::Math::Max(Score, HighScore.Score & ~tt::EASY_MODE_MASK);
	}

	OutResult.Score = Score;

	if (Game.Hp)
	{
		OutResult.ClearStageIndex = StageIndex;
	}

	OutResult.Ether = Game.Ether;
	OutResult.Items = Clear.ResultItems;
}

bool tt::Minigame::IsExiting() const
{
	return Phase >= tt::Phase_Exit;
}
