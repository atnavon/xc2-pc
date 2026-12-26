#pragma once

#include "mm/mm.h"
#include "gf/gf.h"
#include "ui/ui.h"

MM_NAMESPACE(tt)

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(tt)
enum BootStep : uint8;
enum ClearStep : uint8;
enum ColorMode : uint8;
enum EnemyHitType : uint8;
enum EnemyMoveDir : uint8;
enum EnemyMoveType : uint8;
enum GameStep : uint8;
enum HitFlags : uint8;
enum ItemState : uint8;
enum NameStep : uint8;
enum OverStep : uint8;
enum Phase : uint8;
enum PlayerMoveDir : uint8;
enum PlayerMoveType : uint8;
enum SelectStep : uint8;
enum TitleStep : uint8;
enum TitleVmOp : uint8;
enum TreasureBoxType : uint8;
struct CrystalInfo;
struct Effect;
struct Enemy;
struct EnemyInfo;
struct Entity;
struct EtherCrystalInfo;
struct Item;
struct ObjAttr;
struct Object;
struct Player;
struct PlayerInfo;
struct Result;
struct ResultItem;
struct RewardInfo;
struct RewardItemInfo;
struct SpritePack;
struct StageInfo;
struct StageObj;
struct StateBonus;
struct StateClear;
struct StateGame;
struct StateName;
struct StateSelect;
struct StateTitle;
struct TaskBase;
struct TentacleSegment;
struct TileAttr;
struct TitleVmObj;
struct TreasureBox;
struct TreasureBoxInfo;
struct TreasureBoxRewardInfo;
class Gpu;
class Minigame;
class MinigameObj;
class TaskSystem;
MM_NAMESPACE(bin)
struct Archive;
struct Image;
struct Sprite;
struct Stage;
struct StageFile;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
