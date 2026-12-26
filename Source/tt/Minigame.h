#pragma once

#include "tt.h"

#include "Tasks.h"

#include "gf/GfSaveData.h"

#include "ml/Input.h"

MM_NAMESPACE(tt)

static constexpr int32 PLAY_AREA_WIDTH = 256;
static constexpr int32 PLAY_AREA_HEIGHT = 240;
static constexpr int32 BONUS_AREA_OFFSET = 1024;
static constexpr uint32 ENEMY_MAX = 32;
static constexpr uint32 TREASURE_BOX_MAX = 16;
static constexpr uint32 TREASURE_BOX_REWARD_MAX = 10;
static constexpr uint32 RESULT_ITEM_MAX = 128;
static constexpr uint32 REWARD_ITEM_MAX = 12;
static constexpr uint32 CRYSTAL_MAX = 4;
static constexpr uint32 ETHER_CRYSTAL_MAX = 8;
static constexpr uint32 STAGE_MAX = 8;
static constexpr uint32 STAGE_OBJECT_MAX = 256;
static constexpr uint32 COLLECTED_TREASURE_BOX_MAX = 16;
static constexpr uint32 TASK_MAX = 256;

static constexpr uint8 FILE_MAX = 64;
static constexpr uint8 FILE_FONT = 0;
static constexpr uint8 FILE_IMAGE_UI = 1;
static constexpr uint8 FILE_IMAGE_TITLE = 2;
static constexpr uint8 FILE_TITLE_VM = 6;
static constexpr uint8 FILE_CSVB_CELL_ANIME = 7;
static constexpr uint8 FILE_IMAGE_CELL_ANIME = 8;
static constexpr uint8 FILE_IMAGE_STAGE_MAP = 16;
static constexpr uint8 FILE_IMAGE_STAGE_MARKER = 17;
static constexpr uint8 FILE_CSVB_STAGE_SELECT = 18;
static constexpr uint8 FILE_IMAGE_STAGE_BACKGROUND = 24;
static constexpr uint8 FILE_ARCHIVE_STAGE = 32;
static constexpr uint8 FILE_IMAGE_ETHER = 48;
static constexpr uint8 FILE_IMAGE_ITEMS = 49;
static constexpr uint8 FILE_IMAGE_AIR_BUBBLE = 50;
static constexpr uint8 FILE_IMAGE_TORA = 51;
static constexpr uint8 FILE_IMAGE_SHARK = 52;
static constexpr uint8 FILE_IMAGE_SEA_URCHIN = 53;
static constexpr uint8 FILE_IMAGE_TURTLE = 54;
static constexpr uint8 FILE_IMAGE_JELLYFISH = 55;
static constexpr uint8 FILE_IMAGE_REWARDS = 56;
static constexpr uint8 FILE_IMAGE_SEA_SLUG = 57;
static constexpr uint8 FILE_IMAGE_MONKFISH = 58;
static constexpr uint8 FILE_IMAGE_EEL = 59;
static constexpr uint8 FILE_IMAGE_CRAB = 60;
static constexpr uint8 FILE_IMAGE_TENTACLE = 61;
static constexpr uint8 FILE_IMAGE_BONUS = 62;
static constexpr uint8 FILE_IMAGE_SHARK_RED = 63;

static constexpr uint32 EASY_MODE_MASK = 0x80000000;

enum Phase : uint8
{
	Phase_Boot,
	Phase_Title,
	Phase_Select,
	Phase_Game,
	Phase_Clear,
	Phase_Over,
	Phase_Name,
	Phase_Exit,
};

enum BootStep : uint8
{
	BootStep_Init,
	BootStep_RomCheck,
	BootStep_RamCheck,
	BootStep_Backup,
	BootStep_Ready,
};

enum TitleStep : uint8
{
	TitleStep_Init,
	TitleStep_FadeIn,
	TitleStep_Title,
	TitleStep_FadeOut,
};

enum SelectStep : uint8
{
	SelectStep_Init,
	SelectStep_FadeIn,
	SelectStep_Select,
	SelectStep_FadeOut,
};

enum GameStep : uint8
{
	GameStep_Init,
	GameStep_Descent,
	GameStep_StartAscent,
	GameStep_Ascent,
	GameStep_StartDescent,
	GameStep_Over,
	GameStep_Clear,
	GameStep_FadeOut,
	GameStep_BonusEnter,
	GameStep_Bonus,
	GameStep_BonusExitStart,
	GameStep_BonusExitEnd,
};

enum OverStep : uint8
{
	OverStep_Init,
	OverStep_FadeIn,
	OverStep_WaitInput,
	OverStep_FadeOut,
};

enum ClearStep : uint8
{
	ClearStep_Init,
	ClearStep_FadeIn,
	ClearStep_Score,
	ClearStep_HpBadge,
	ClearStep_Ether,
	ClearStep_EtherBadge,
	ClearStep_Treasure1,
	ClearStep_Treasure2,
	ClearStep_Treasure3,
	ClearStep_PerfectBadge,
	ClearStep_NoKillCheck,
	ClearStep_NoKillBadge,
	ClearStep_WaitInput,
	ClearStep_FadeOut,
};

enum NameStep : uint8
{
	NameStep_Init,
	NameStep_FadeIn,
	NameStep_Input,
	NameStep_WaitInput,
	NameStep_Wait,
	NameStep_FadeOut,
};

enum TitleVmOp : uint8
{
	TitleVmOp_ConstantMask = 0x1,
	TitleVmOp_Set = 16,
	TitleVmOp_Add = 18,
	TitleVmOp_And = 20,
	TitleVmOp_Or = 22,
	TitleVmOp_Xor = 24,
	TitleVmOp_Lsh = 26,
	TitleVmOp_Rsh = 28,
	TitleVmOp_Mul = 32,
	TitleVmOp_Div = 34,
	TitleVmOp_Mod = 36,
	TitleVmOp_Jeq = 48,
	TitleVmOp_Jne = 50,
	TitleVmOp_Jl = 52,
	TitleVmOp_ObjInit = 64,
	TitleVmOp_ObjClear = 65,
	TitleVmOp_ObjSet = 66,
	TitleVmOp_ObjAdd = 67,
	TitleVmOp_ObjAnim = 68,
	TitleVmOp_Jump = 253,
	TitleVmOp_Wait = 254,
	TitleVmOp_Clear = 255,
};

struct TitleVmObj
{
	uint8 FileIndex = 0;
	uint8 SpriteIndex = 0;
	int16 X = 0;
	int16 Y = 0;
	uint8 Flip = 0;
	uint8 Priority = 0;
	uint8 AnimWait = 0;
	uint8 AnimCursor = 0;
	const uint8* BinAnimData = nullptr;
};

struct SpritePack
{
	uint16 SpriteCount = 0;
	uint16 TileIndex = 0;
	uint8 PaletteIndex = 0;
	const tt::bin::Sprite* BinSprites = nullptr;
};

struct TreasureBox
{
	uint8 TreasureBoxId;
	tt::Item* Item;
};

struct ResultItem
{
	uint16 ItemId = 0;
	uint16 Count = 0;
};

struct Result
{
	uint32 Score = 0;
	uint32 ClearStageIndex = 0;
	uint32 Ether = 0;
	mm::InlineVector<tt::ResultItem, tt::RESULT_ITEM_MAX> Items;
};

struct StageObj
{
	uint8 Tile = 0;
	uint16 X = 0;
	uint16 Y = 0;
};

enum HitFlags : uint8
{
	HitFlag_None = 0x0,
	HitFlag_Enemy = 0x2,
	HitFlag_Item = 0x4,
	HitFlag_Map = 0x80,
	HitFlag_All = 0xFF,
};

struct Entity : tt::TaskBase
{
	const char* Name;
	uint8 Flip;
	int32 X;
	int32 Y;
	tt::HitFlags HitFlags;
	tt::HitFlags HitByFlags;
	int16 HitX;
	int16 HitY;
	uint8 HitW;
	uint8 HitH;
};

enum PlayerMoveType : uint8
{
	PlayerMoveType_Down,
	PlayerMoveType_Up,
	PlayerMoveType_Float,
};

enum PlayerMoveDir : uint8
{
	PlayerMoveDir_None,
	PlayerMoveDir_Up,
	PlayerMoveDir_Down,
	PlayerMoveDir_Left,
	PlayerMoveDir_LeftUp,
	PlayerMoveDir_LeftDown,
	PlayerMoveDir_Right,
	PlayerMoveDir_RightUp,
	PlayerMoveDir_RightDown,
};

struct Player : tt::Entity
{
	tt::PlayerMoveType MoveType;
	uint8 DamageCounter;
	uint8 SpriteIndex;
	uint8 Counter;
	uint8 AttackCounter;
	tt::PlayerMoveDir MoveDir;
	bool bScroll;
	bool bAttackCancel;
	bool bWeaponItemPick;
	uint16 InvincibleCounter;
	uint16 SpeedSide;
	uint16 SpeedDown;
	uint16 SpeedUp;
	uint16 ScrollThreshold;
	int16 AttackX;
	int16 AttackY;
	uint8 AttackW;
	uint8 AttackH;
};

enum EnemyMoveDir : uint8
{
	EnemyMoveDir_None,
	EnemyMoveDir_Right,
	EnemyMoveDir_Left,
	EnemyMoveDir_Down,
	EnemyMoveDir_Up,
	EnemyMoveDir_Chase,
	EnemyMoveDir_Dash,
	EnemyMoveDir_Return,
	EnemyMoveDir_BonusSpawn,
};

enum EnemyMoveType : uint8
{
	EnemyMoveType_None,
	EnemyMoveType_LeftRight,
	EnemyMoveType_UpDown,
	EnemyMoveType_Chase,
	EnemyMoveType_Escape,
	EnemyMoveType_AmbushLeftRight,
	EnemyMoveType_AmbushUp,
	EnemyMoveType_AmbushDown,
	EnemyMoveType_AmbushUpDown,
	EnemyMoveType_Tentacle,
	EnemyMoveType_Bonus,
	EnemyMoveType_BonusSpawn,
};

enum EnemyHitType : uint8
{
	EnemyHitType_Always,
	EnemyHitType_Top,
	EnemyHitType_Bottom,
	EnemyHitType_Never,
	EnemyHitType_Touch,
};

struct TentacleSegment
{
	int8 X;
	int8 Y;
	int8 Rotation;
	int8 DelayLine[12];
};

struct Enemy : tt::Entity
{
	uint8 Tile;
	uint8 Counter;
	tt::EnemyMoveDir MoveDir;
	uint8 MoveCounter;
	uint8 DamageCounter;
	tt::PlayerMoveDir DamageDir;
	int32 AbsX;
	int32 AbsY;
	int32 SpeedX;
	int32 SpeedY;
	int32 StartX;
	int32 StartY;
	uint16 Speed;
	uint16 Range;
	uint16 Search;
	uint16 ActSpeed;
	uint16 BackSpeed;
	uint8 BackTime;
	uint8 Hp;
	uint8 Attack;
	uint16 Score;
	tt::EnemyMoveType MoveType;
	tt::EnemyHitType HitType;
	uint8 FileIndex;
	struct
	{
		tt::Enemy* Parent;
		uint8 SegmentIndex;
		bool bSpawned;
		tt::TentacleSegment Segments[4];
	} Tentacle;
};

enum ItemState : uint8
{
	ItemState_Spawn,
	ItemState_Collect,
	ItemState_Collected,
	ItemState_Lost,
	ItemState_EnemyDrop,
};

struct Item : tt::Entity
{
	uint8 Tile;
	tt::ItemState State;
	uint8 Counter;
	uint8 AnimDuration;
	int32 AbsX;
	int32 AbsY;
	int32 CollectX;
	int32 CollectY;
	int32 CollectAnimX;
	int32 CollectAnimY;
	uint16 Score;
};

struct Effect : tt::Entity
{
	bool bPause;
	uint8 Counter;
	uint8 LifeCounter;
	int32 SpeedX;
	int32 SpeedY;
};

struct PlayerInfo
{
	uint16 Hp = 0;
	uint8 HitW = 0;
	uint8 HitH = 0;
	uint8 AttackW = 0;
	uint8 AttackH = 0;
	uint16 SpeedUp = 0;
	uint16 SpeedSide = 0;
	uint16 SpeedDown = 0;
};

struct EnemyInfo
{
	const char* Name = nullptr;
	tt::EnemyMoveType MoveType = {};
	tt::EnemyHitType HitType = {};
	uint8 HitW = 0;
	uint8 HitH = 0;
	uint8 Attack = 0;
	uint8 Hp = 0;
	uint8 BackTime = 0;
	uint16 Speed = 0;
	uint16 Range = 0;
	uint16 Search = 0;
	uint16 ActSpeed = 0;
	uint16 BackSpeed = 0;
	uint16 Score = 0;
	uint8 ResourceId = 0;
};

struct TreasureBoxRewardInfo
{
	uint16 RewardId = 0;
	uint16 ConditionId = 0;
};

enum TreasureBoxType : uint8
{
	TreasureBoxType_Small,
	TreasureBoxType_Big,
	TreasureBoxType_WeaponUpgrade,
};

struct TreasureBoxInfo
{
	tt::TreasureBoxType Type = {};
	tt::TreasureBoxRewardInfo Rewards[tt::TREASURE_BOX_REWARD_MAX];
};

struct RewardItemInfo
{
	uint16 ItemId = 0;
	uint8 Rate = 0;
};

struct RewardInfo
{
	tt::RewardItemInfo Items[tt::REWARD_ITEM_MAX];
};

struct CrystalInfo
{
	uint16 Score = 0;
};

struct EtherCrystalInfo
{
	uint16 Score = 0;
};

struct StageInfo
{
	uint16 SpeedDown = 0;
	uint16 SpeedUp = 0;
	uint16 SpeedUpMax = 0;
	uint16 AccelUp = 0;
	uint16 Scroll = 0;
	uint16 StarRate = 0;
	uint16 BottleRate = 0;
	uint16 BottleValue = 0;
	uint16 BonusTime = 0;
	uint16 BonusSeaUrchinRate = 0;
	uint8 BonusEtherRate = 0;
	uint8 BonusEntryTime = 0;
	uint16 ConditionId = 0;
};

struct StateTitle
{
	uint32 Credits;
	uint8 VmStreamIndex;
	const void* BinVmStreamStart;
	const void* BinVmStream;
	uint8 VmRegisters[8];
	tt::TitleVmObj VmObjects[8];
};

struct StateSelect
{
	uint8 StageCount;
	mm::Vec2ui8 StageMarkerPos[tt::STAGE_MAX];
	mm::Vec2i16 ToraPos;
};

struct StateGame
{
	int8 Counter;
	bool bEasyMode;
	uint8 HpAnimCounter;
	uint8 ScoreAnimCounter;
	uint8 Kills;
	uint16 Hp;
	uint16 HpAnim;
	uint32 Score;
	uint32 ScoreAnim;
	uint16 Ether;
	uint16 BonusEther;
	tt::TreasureBox CollectedTreasureBoxes[tt::COLLECTED_TREASURE_BOX_MAX];
	tt::Item* WeaponUpgrade;
	tt::Player* Player;
	tt::Item* EndTreasureBox;
	uint16 StarRate;
	uint16 BottleRate;
	uint16 BottleValue;
	uint16 BonusTime;
	uint16 BonusSeaUrchinRate;
	uint8 BonusEtherRate;
	uint8 BonusEntryTime;
	int16 ScrollThreshold;
	int32 ScrollSpeedDown;
	int32 ScrollAccelUp;
	int32 ScrollSpeedUp;
	int32 ScrollSpeedUpMax;
	int32 ScrollSpeed;
	int32 ScrollY;
	int32 ScrollYMax;
	uint16 TotalTreasureBoxCount;
	uint16 TotalEtherCount;
	int8 PlayerScrollTime;
	tt::StageObj StageObjects[tt::STAGE_OBJECT_MAX];
};

struct StateBonus
{
	uint16 Time;
	bool bForceEnd;
	uint8 SavedStep;
	int16 SavedX;
	int16 SavedY;
	uint16 SavedScrollThreshold;
};

struct StateClear
{
	uint8 Index;
	uint8 Counter;
	uint32 ScoreAnim;
	uint32 EtherAnim;
	uint8 BadgeStates[5];
	bool bHpBadge;
	bool bEtherBadge;
	bool bTreasureBadge;
	bool bPerfectBadge;
	bool bNoKillBadge;
	uint16 EtherCrystalItemId;
	uint8 TreasureBoxIds[tt::COLLECTED_TREASURE_BOX_MAX];
	uint8 TreasureBoxStates[tt::COLLECTED_TREASURE_BOX_MAX];
	mm::InlineVector<tt::ResultItem, tt::RESULT_ITEM_MAX> ResultItems;
};

struct StateName
{
	uint8 Counter;
	uint8 IndexSelect;
	uint8 CharSelect;
	bool bHighScore;
	char Name[4];
};

class Minigame : public mm::NoCopy
{
public:
	Minigame();
	~Minigame();
	void Reset();
	void ClearState();
	void Update(const void* InBinData, fw::SoundResource* InSoundResource);
	void UpdatePad();
	void PhaseBoot();
	void PhaseTitle();
	void PhaseSelect();
	void PhaseGame();
	void PhaseClear();
	void PhaseOver();
	void PhaseName();
	void Draw(void* InDrawBuffer);
	void MoveGame();
	void MovePlayer(tt::TaskBase* InTask);
	void MoveEnemy(tt::TaskBase* InTask);
	void MoveItem(tt::TaskBase* InTask);
	void MoveEffect(tt::TaskBase* InTask);
	void DrawPlayer(tt::TaskBase* InTask);
	void DrawEnemy(tt::TaskBase* InTask);
	void DrawItem(tt::TaskBase* InTask);
	void DrawEffect(tt::TaskBase* InTask);
	void DrawObject(uint32 InFileIndex, uint32 InSpriteIndex, int16 InX, int16 InY, uint8 InFlip, uint8 InPriority);
	void DrawObject(uint32 InFileIndex, uint32 InSpriteIndex, const tt::Entity* InTask, uint8 InPriority);
	void DrawObject(uint32 InFileIndex, uint32 InSpriteIndex, const tt::Entity* InTask, int16 InOffsetX, int16 InOffsetY, uint8 InPriority);
	void DrawFront(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint16 InTileIndex, uint8 InWidth = 1, uint8 InHeight = 1);
	void DrawFrontText(uint8 InX, uint8 InY, uint8 InPaletteIndex, const char* InText);
	void DrawFrontNumber(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint32 InNumber, bool bInTrailingDot = false);
	void ClearFront(uint8 InX, uint8 InY, uint8 InWidth = 1, uint8 InHeight = 1);
	void DrawBack(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint16 InTileIndex, uint8 InWidth = 1, uint8 InHeight = 1);
	void DrawBackText(uint8 InX, uint8 InY, uint8 InPaletteIndex, const char* InText);
	void DrawBackNumber(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint32 InNumber, bool bInTrailingDot = false);
	void ClearBack(uint8 InX, uint8 InY, uint8 InWidth = 1, uint8 InHeight = 1);
	void DrawUi(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint16 InTileIndex, uint8 InWidth = 1, uint8 InHeight = 1);
	void DrawUiText(uint8 InX, uint8 InY, uint8 InPaletteIndex, const char* InText);
	void DrawUiNumber(uint8 InX, uint8 InY, uint8 InPaletteIndex, uint32 InNumber, bool bInTrailingDot = false);
	void DrawUiSprite(uint8 InX, uint8 InY, uint8 InFileIndex, uint16 InTileIndex = 0, uint8 InWidth = 1, uint8 InHeight = 1);
	void ClearUi(uint8 InX, uint8 InY, uint8 InWidth = 1, uint8 InHeight = 1);
	bool FadeIn();
	bool FadeOut();
	void SetFade(uint8 InValue);
	uint8 AddObject();
	void ClearObjects();
	tt::TaskBase* AddTask();
	uint8 GetStageTile(uint32 InX, uint32 InY);
	uint32 LoadSprite(uint16 InTileIndex, uint8 InPaletteIndex, uint32 InFileIndex);
	uint32 LoadImage(uint16 InTileIndex, const tt::bin::Image* InBinImage);
	void LoadData(uint16 InTileIndex, const uint32* InData, uint8 InWidth, uint8 InHeight);
	void LoadPalette(uint8 InPaletteIndex, const tt::bin::Image* InBinImage);
	void UpdateTitleVm();
	void SetupCellAnime(uint32 InIndex);
	void UpdateCellAnime();
	void PlayBgm(uint32 InBgmId);
	void PlaySe(uint32 InSoundId);
	bool GetVxVy(int32 InDx, int32 InDy, int32 InSpeed, int32& OutVx, int32& OutVy);
	void GetPlayerPos(int32& OutX, int32& OutY);
	void GetPlayerDxDy(int32 InX, int32 InY, int32& OutDx, int32& OutDy);
	uint32 GetPlayerDist(int32 InX, int32 InY);
	bool GetPlayerVxVy(int32 InX, int32 InY, int32 InSpeed, int32& OutVx, int32& OutVy);
	tt::Effect* CreateAirBubble();
	void AddHp(int32 InHp);
	void AddScore(uint32 InScore);
	void AddEther(uint32 InEther);
	void AddBonusEther(uint32 InEther);
	void AddKill(uint32 InEnemyId);
	void GetNumberText(char* OutBuffer, uint32 InScore, bool bInEasyMode);
	int32 CollectItem(uint8 InTreasureBoxId, tt::Item* InItem);
	void RedeemTreasureBox(uint8 InTreasureBoxId, uint16& OutItemId, uint16* OutEtherCrystalItemId);
	tt::Entity* CheckHit(uint8& OutMapHitBitmap);
	uint8 CheckMapHit();
	tt::Enemy* CheckAttack();
	uint8 CheckMapAttack(int32 InX, int32 InY);
	void DamageEnemy(tt::Enemy* InEnemy, tt::PlayerMoveDir InMoveDir);
	void GetResult(tt::Result& OutResult) const;
	bool IsExiting() const;

private:
	const tt::bin::Archive* BinArchive = nullptr;
	fw::SoundResource* SoundResource = nullptr;
	tt::Gpu* Gpu = nullptr;
	tt::TaskSystem* TaskSystem = nullptr;
	tt::SpritePack SpritePacks[tt::FILE_MAX];
	tt::bin::Stage* StageData = nullptr;
	tt::bin::Image* StageImage = nullptr;
	const tt::bin::Image* CellAnimeImage = nullptr;
	uint8 CellAnimeIndex;
	uint8 CellAnimeWait;
	uint8 CellAnimeDurations[2];
	fw::SoundHandle BgmHandle;
	ml::PadButtonBitmap ButtonHold;
	ml::PadButtonBitmap ButtonDown;
	mm::Rand Rand;
	uint32 FrameCounter;
	tt::Phase Phase;
	uint8 Step;
	uint32 ObjectCount;
	uint32 StageIndex;
	uint8 Fade;
	int8 Selection;
	tt::StageInfo StageInfos[tt::STAGE_MAX];
	tt::StateTitle Title;
	tt::StateSelect Select;
	tt::StateGame Game;
	tt::StateBonus Bonus;
	tt::StateClear Clear;
	tt::StateName Name;
	tt::PlayerInfo PlayerInfo;
	tt::EnemyInfo EnemyInfos[tt::ENEMY_MAX];
	tt::TreasureBoxInfo TreasureBoxInfos[tt::TREASURE_BOX_MAX];
	tt::RewardInfo RewardInfos[tt::RESULT_ITEM_MAX];
	tt::CrystalInfo CrystalInfos[tt::CRYSTAL_MAX];
	tt::EtherCrystalInfo EtherCrystalInfos[tt::ETHER_CRYSTAL_MAX];
	uint16 EtherBadgeMultiplier = 0;
	uint16 HpBadgeMultiplier = 0;
	uint16 PerfectBadgeMultiplier = 0;
	uint16 NoKillBadgeMultiplier = 0;
	GfMinigameData SaveData;
	bool bDebugHit = false;
};

MM_NAMESPACE_END()
