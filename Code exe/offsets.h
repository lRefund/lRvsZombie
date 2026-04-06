#pragma once
#include <cstdint>
namespace Offsets {
namespace IL2CPP {
constexpr uintptr_t List_Items = 0x10;
constexpr uintptr_t List_Size = 0x18;
constexpr uintptr_t Array_Start = 0x20;
}
namespace Zombie {
constexpr uintptr_t FirstArmorType = 0x48;
constexpr uintptr_t SecondArmorType = 0x4C;
constexpr uintptr_t UniqueItemType = 0x50;
constexpr uintptr_t Status = 0x54;
constexpr uintptr_t Towards = 0x58;
constexpr uintptr_t Health = 0x88;
constexpr uintptr_t MaxHealth = 0x8C;
constexpr uintptr_t FirstArmorHealth = 0x90;
constexpr uintptr_t FirstArmorMaxHealth = 0x94;
constexpr uintptr_t SecondArmorHealth = 0x98;
constexpr uintptr_t SecondArmorMaxHealth = 0x9C;
constexpr uintptr_t AttackDamage = 0xA0;
constexpr uintptr_t ZombieType = 0xE0;
constexpr uintptr_t ZombieRow = 0xE4;
constexpr uintptr_t TargetRow = 0xE8;
constexpr uintptr_t FreezeLevel = 0xEC;
constexpr uintptr_t PoisonLevel = 0xF0;
constexpr uintptr_t StatusLevel = 0xF4;
constexpr uintptr_t Speed = 0xF8;
constexpr uintptr_t OriginSpeed = 0xFC;
constexpr uintptr_t FreezeSpeed = 0x100;
constexpr uintptr_t FreezeTimer = 0x104;
constexpr uintptr_t ColdSpeed = 0x108;
constexpr uintptr_t ColdTimer = 0x10C;
constexpr uintptr_t ButterSpeed = 0x110;
constexpr uintptr_t ButterTimer = 0x114;
constexpr uintptr_t GrapSpeed = 0x118;
constexpr uintptr_t GrabTimer = 0x11C;
constexpr uintptr_t GarlicSpeed = 0x120;
constexpr uintptr_t UniqueSpeed = 0x124;
constexpr uintptr_t HoleSpeed = 0x128;
constexpr uintptr_t ScaredTimer = 0x12C;
constexpr uintptr_t PoisonTimer = 0x130;
constexpr uintptr_t ExistTime = 0x140;
constexpr uintptr_t InWater = 0x148;
constexpr uintptr_t IsStopped = 0x149;
constexpr uintptr_t IsMindControlled = 0x14A;
constexpr uintptr_t IsChangingRow = 0x14B;
constexpr uintptr_t IsMoving = 0x14C;
constexpr uintptr_t IsAttacking = 0x14D;
constexpr uintptr_t IsJalaed = 0x14E;
constexpr uintptr_t IsPortaled = 0x14F;
constexpr uintptr_t IsEmbered = 0x150;
constexpr uintptr_t IsDoom = 0x151;
constexpr uintptr_t IsSmall = 0x152;
constexpr uintptr_t BeforeDying = 0x154;
constexpr uintptr_t IsSplited = 0x155;
constexpr uintptr_t IsGold = 0x156;
constexpr uintptr_t IsBlowed = 0x160;
constexpr uintptr_t AwardLevel = 0x164;
}
namespace Plant {
constexpr uintptr_t MaxHealth = 0x50;
constexpr uintptr_t Health = 0x54;
constexpr uintptr_t ShieldHealth = 0x58;
constexpr uintptr_t AttackDamage = 0x5C;
constexpr uintptr_t AttackInterval = 0x60;
constexpr uintptr_t ProduceInterval = 0x64;
constexpr uintptr_t IsLily = 0x68;
constexpr uintptr_t Invincible = 0x6A;
constexpr uintptr_t IsShort = 0x6B;
constexpr uintptr_t Column = 0x78;
constexpr uintptr_t Row = 0x7C;
constexpr uintptr_t MagnetCount = 0x80;
constexpr uintptr_t Level = 0x84;
constexpr uintptr_t PlantSpeed = 0x88;
constexpr uintptr_t AttackCountDown = 0x8C;
constexpr uintptr_t ProduceCountDown = 0x90;
constexpr uintptr_t AttributeCountdown = 0x94;
constexpr uintptr_t WheatTime = 0xA0;
constexpr uintptr_t Brightness = 0xA4;
constexpr uintptr_t WheatType = 0xB4;
constexpr uintptr_t IsCrashed = 0xB9;
constexpr uintptr_t KeepShooting = 0xBE;
constexpr uintptr_t IsGhost = 0xC0;
constexpr uintptr_t AttackSpeedAdder = 0xD0;
constexpr uintptr_t DisableCount = 0xD4;
constexpr uintptr_t AttributeCount = 0xD8;
constexpr uintptr_t AttributeSpeed = 0xDC;
constexpr uintptr_t ShootingLevel = 0xE4;
constexpr uintptr_t KillCount = 0xE8;
constexpr uintptr_t BaseLayer = 0xF0;
constexpr uintptr_t PlantStage = 0xFC;
constexpr uintptr_t PlantType = 0x100;
constexpr uintptr_t PlantStatus = 0x124;
constexpr uintptr_t Dying = 0x1A1;
constexpr uintptr_t Defence = 0x1CC;
constexpr uintptr_t MoveSpeed = 0x1D0;
constexpr uintptr_t Falling = 0x1D4;
}
namespace Board {
constexpr uintptr_t PlantArray = 0x28;
constexpr uintptr_t HiddenPlants = 0x30;
constexpr uintptr_t BulletArray = 0x48;
constexpr uintptr_t ZombieArray = 0x50;
constexpr uintptr_t GridItemArray = 0x68;
constexpr uintptr_t MowerArray = 0x70;
constexpr uintptr_t IceRoads = 0x88;
constexpr uintptr_t SeedPool = 0xA8;
constexpr uintptr_t PlantMaxVisionX = 0xB0;
constexpr uintptr_t BoardMaxY = 0xB4;
constexpr uintptr_t BoardMinY = 0xB8;
constexpr uintptr_t BoardMaxX = 0xBC;
constexpr uintptr_t BoardMinX = 0xC0;
constexpr uintptr_t ZombieMaxX = 0xC4;
constexpr uintptr_t ZombieMinX = 0xC8;
constexpr uintptr_t Sun = 0xD8;
constexpr uintptr_t ExtraSun = 0xDC;
constexpr uintptr_t UsedSun = 0xE0;
constexpr uintptr_t Money = 0xE4;
constexpr uintptr_t EnemyCount = 0xE8;
constexpr uintptr_t TotalZombies = 0xEC;
constexpr uintptr_t TotalCoins = 0xF0;
constexpr uintptr_t TotalPlants = 0xF4;
constexpr uintptr_t PlantedCount = 0xF8;
constexpr uintptr_t CurrentPlantCount = 0xFC;
constexpr uintptr_t LimPlantCount = 0x100;
constexpr uintptr_t Wave = 0x104;
constexpr uintptr_t MaxWave = 0x108;
constexpr uintptr_t SurvivalMaxRound = 0x10C;
constexpr uintptr_t CurrentSurvivalRound = 0x110;
constexpr uintptr_t CurrentBulletNum = 0x114;
constexpr uintptr_t MusicType = 0x118;
constexpr uintptr_t RowNum = 0x11C;
constexpr uintptr_t ColumnNum = 0x120;
constexpr uintptr_t IZDropCount = 0x124;
constexpr uintptr_t KillZombieCount = 0x128;
constexpr uintptr_t SavedID = 0x12C;
constexpr uintptr_t RedLineColumn = 0x130;
constexpr uintptr_t Points = 0x134;
constexpr uintptr_t CurrentRoundPoint = 0x138;
constexpr uintptr_t ZombieTotalHealth = 0x13C;
constexpr uintptr_t ZombieCurrentHealth = 0x140;
constexpr uintptr_t ZombieHealthUpdater = 0x144;
constexpr uintptr_t HoldOnTime = 0x148;
constexpr uintptr_t IceDoomFreezeTime = 0x14C;
constexpr uintptr_t NewZombieWaveCD = 0x150;
constexpr uintptr_t NextZombieWaveCD = 0x154;
constexpr uintptr_t HappyRandomCardTimer = 0x158;
constexpr uintptr_t HappyRecoverTimer = 0x15C;
constexpr uintptr_t PunishTime = 0x160;
constexpr uintptr_t SolarCountDown = 0x168;
constexpr uintptr_t SolarMaxTime = 0x16C;
constexpr uintptr_t ZombieHealthAdder = 0x184;
constexpr uintptr_t ZombieDamageAdder = 0x188;
constexpr uintptr_t ZombieSpeedAdder = 0x18C;
constexpr uintptr_t ZombieBasicSpeed = 0x190;
constexpr uintptr_t MoreMultiplier = 0x19C;
constexpr uintptr_t RandomPresentTime = 0x198;
constexpr uintptr_t UpdatingTime = 0x1A0;
constexpr uintptr_t IsIZ = 0x1A8;
constexpr uintptr_t Over = 0x1A9;
constexpr uintptr_t FreeCD = 0x1AA;
constexpr uintptr_t AllowSummonZombie = 0x1AB;
constexpr uintptr_t CardSelectable = 0x1AD;
constexpr uintptr_t CardBank = 0x1AE;
constexpr uintptr_t FreeSet = 0x1AF;
constexpr uintptr_t ShowPlantHealth = 0x1B0;
constexpr uintptr_t ShowZombieHealth = 0x1B4;
constexpr uintptr_t MoreZombiesComing = 0x1B6;
constexpr uintptr_t StartMove = 0x1B7;
constexpr uintptr_t FallSun = 0x1B8;
constexpr uintptr_t HappyRandomCard = 0x1B9;
constexpr uintptr_t GoldHypnoAward = 0x1BB;
constexpr uintptr_t RandomCard = 0x1BD;
constexpr uintptr_t AutoPlant = 0x1BE;
constexpr uintptr_t SceneType = 0x25C;
constexpr uintptr_t Time = 0x260;
constexpr uintptr_t EveCurrentTime = 0x274;
constexpr uintptr_t ZombieReduceDamage = 0x27C;
constexpr uintptr_t TipTime = 0x280;
constexpr uintptr_t MaxMatchCount = 0x288;
constexpr uintptr_t MatchCount = 0x28C;
constexpr uintptr_t Combo = 0x298;
constexpr uintptr_t LockedDifficulty = 0x29C;
}
namespace GameAPP {
constexpr uintptr_t MusicVolume = 0x80;
constexpr uintptr_t CurrentMusicVol = 0x84;
constexpr uintptr_t SoundVolume = 0x8C;
constexpr uintptr_t Difficulty = 0x90;
constexpr uintptr_t MoneyCount = 0x98;
constexpr uintptr_t AbyssLevel = 0xD8;
constexpr uintptr_t NewAdvLevel = 0xDC;
constexpr uintptr_t GameSpeed = 0xE8;
constexpr uintptr_t BoardLevel = 0x100;
constexpr uintptr_t BoardType = 0x104;
constexpr uintptr_t GameStatus = 0x110;
constexpr uintptr_t DeveloperMode = 0x114;
constexpr uintptr_t RA2Sound = 0x128;
constexpr uintptr_t AdventureLevel = 0x138;
constexpr uintptr_t AdventureChapter = 0x13C;
constexpr uintptr_t TowerLevel = 0x140;
constexpr uintptr_t FertilizerCount = 0x1C8;
constexpr uintptr_t BugSprayCount = 0x1CC;
constexpr uintptr_t SilverCoinCount = 0x1D0;
constexpr uintptr_t GoldCoinCount = 0x1D4;
constexpr uintptr_t DiamondCount = 0x1D8;
constexpr uintptr_t HardZombie = 0x1EC;
}
namespace Bullet {
constexpr uintptr_t BulletType = 0x54;
constexpr uintptr_t TargetZombie = 0x68;
constexpr uintptr_t TorchWood = 0x80;
constexpr uintptr_t FromPlant = 0x90;
constexpr uintptr_t Status = 0xA0;
constexpr uintptr_t MovingWay = 0xB0;
constexpr uintptr_t Row = 0xB4;
constexpr uintptr_t Damage = 0xB8;
constexpr uintptr_t HitTimes = 0xBC;
constexpr uintptr_t PenetrationTimes = 0xC0;
constexpr uintptr_t Hit = 0xD0;
constexpr uintptr_t IsZombieBullet = 0xD1;
constexpr uintptr_t MelonSputter = 0xD3;
constexpr uintptr_t GoldMagneted = 0xD5;
constexpr uintptr_t GoldThreeTorch = 0xD6;
constexpr uintptr_t Accelerate = 0xD7;
constexpr uintptr_t Vx = 0xD8;
constexpr uintptr_t Vy = 0xDC;
constexpr uintptr_t TrackSpeed = 0xE8;
constexpr uintptr_t NormalSpeed = 0xEC;
}
namespace CardUI {
constexpr uintptr_t SeedType = 0x20;
constexpr uintptr_t SeedCost = 0x24;
constexpr uintptr_t IsSelected = 0x28;
constexpr uintptr_t IsAvailable = 0x40;
constexpr uintptr_t CD = 0x44;
constexpr uintptr_t FullCD = 0x48;
constexpr uintptr_t UsedTimes = 0x4C;
constexpr uintptr_t Disabled = 0x55;
constexpr uintptr_t PlantType = 0x70;
constexpr uintptr_t Durability = 0xAC;
constexpr uintptr_t MaxDurability = 0xB0;
}
namespace CoinSun {
constexpr uintptr_t MoveType = 0x20;
constexpr uintptr_t CoinType = 0x24;
constexpr uintptr_t SunPrice = 0x28;
}
namespace Entity {
constexpr uintptr_t Team = 0x20;
constexpr uintptr_t Anim = 0x28;
constexpr uintptr_t Board = 0x30;
constexpr uintptr_t Axis = 0x38;
}
namespace Player {
constexpr uintptr_t MoveSpeed = 0x70;
constexpr uintptr_t BasicDamage = 0x74;
constexpr uintptr_t Defence = 0x78;
constexpr uintptr_t CurrentHP = 0x7C;
constexpr uintptr_t MaxHP = 0x80;
constexpr uintptr_t Level = 0x84;
}
namespace Mower {
constexpr uintptr_t Row = 0x20;
constexpr uintptr_t MowerType = 0x24;
constexpr uintptr_t Started = 0x30;
constexpr uintptr_t Speed = 0x40;
}
namespace Mouse {
constexpr uintptr_t MouseRow = 0x28;
constexpr uintptr_t MouseColumn = 0x2C;
constexpr uintptr_t PlantTypeOnMouse = 0x38;
constexpr uintptr_t ZombieTypeOnMouse = 0x40;
constexpr uintptr_t MouseItemType = 0x60;
constexpr uintptr_t PlantOnGlove = 0x70;
constexpr uintptr_t ZombieOnGlove = 0x78;
}
namespace GridItem {
constexpr uintptr_t ItemType = 0x20;
constexpr uintptr_t ItemRow = 0x24;
constexpr uintptr_t ItemColumn = 0x28;
constexpr uintptr_t Board = 0x30;
}
namespace HammerMgr {
constexpr uintptr_t HammerEffect = 0x20;
constexpr uintptr_t IsPickUp = 0x24;
constexpr uintptr_t FullCD = 0x30;
constexpr uintptr_t CD = 0x34;
constexpr uintptr_t Available = 0x38;
}
namespace DrawCardManager {
constexpr uintptr_t UpPlantType = 0x30;
constexpr uintptr_t PullCountSinceUlti = 0x60;
constexpr uintptr_t LastPullWasUlti = 0x64;
}
namespace CamaraFollowMouse {
constexpr uintptr_t MoveSpeed = 0x20;
constexpr uintptr_t MinPosition = 0x24;
constexpr uintptr_t MaxPosition = 0x2C;
constexpr uintptr_t IsFollowing = 0x40;
constexpr uintptr_t Camera = 0x48;
}
namespace AbyssManager {
constexpr uintptr_t CurrentBuffCount = 0x20;
constexpr uintptr_t Damage = 0x24;
constexpr uintptr_t StealHealth = 0x28;
constexpr uintptr_t StrikeRate = 0x2C;
constexpr uintptr_t StrikeDmg = 0x30;
constexpr uintptr_t AttackSpeed = 0x34;
constexpr uintptr_t GloveSpeed = 0x38;
constexpr uintptr_t CardSpeed = 0x3C;
constexpr uintptr_t RecoverCount = 0x40;
constexpr uintptr_t MoreHealth = 0x44;
constexpr uintptr_t SuperPlantCount = 0x48;
constexpr uintptr_t UltiPlantCount = 0x4C;
constexpr uintptr_t MaxPlantCount = 0x50;
constexpr uintptr_t ExtraSun = 0x54;
constexpr uintptr_t CardLessCost = 0x58;
constexpr uintptr_t DmgLostHealth = 0x5C;
constexpr uintptr_t DefLoseHealth = 0x60;
constexpr uintptr_t HammerSpeed = 0x64;
constexpr uintptr_t Money = 0x68;
constexpr uintptr_t RefreshCount = 0x6C;
constexpr uintptr_t CurrentBuffs = 0x70;
constexpr uintptr_t CurrentBuffInBag = 0x78;
constexpr uintptr_t PlantLevels = 0x80;
constexpr uintptr_t HardMode = 0xA8;
}
namespace RVA {
namespace Zombie {
constexpr uintptr_t Die = 0x44BF30;
constexpr uintptr_t TakeDamage = 0x457BC0;
constexpr uintptr_t Charred = 0x44AFD0;
constexpr uintptr_t BeSmall = 0x449F80;
constexpr uintptr_t JalaedExplode = 0x452170;
constexpr uintptr_t Buttered = 0x44A800;
constexpr uintptr_t KnockBack = 0x452580;
constexpr uintptr_t SetMindControl = 0x456A40;
constexpr uintptr_t SetFreeze = 0x455EF0;
constexpr uintptr_t SetPoison = 0x457050;
constexpr uintptr_t SetCold = 0x455870;
constexpr uintptr_t SetGold = 0x456520;
constexpr uintptr_t Recover = 0x454980;
constexpr uintptr_t EatGarlic = 0x44F2C0;
constexpr uintptr_t DestoryZombie = 0x44BEB0;
constexpr uintptr_t UpdateSpeed = 0x459220;
constexpr uintptr_t ChangeStatus = 0x44AFC0;
constexpr uintptr_t InitHealth = 0x451E00;
constexpr uintptr_t Scared = 0x454D80;
}
namespace Plant {
constexpr uintptr_t Die = 0x5BD810;
constexpr uintptr_t TakeDamage = 0x5C3370;
constexpr uintptr_t Recover = 0x5C1190;
constexpr uintptr_t SuperSkill = 0x5C2E80;
constexpr uintptr_t Upgrade = 0x5C43A0;
constexpr uintptr_t GetShield = 0x5BEB90;
constexpr uintptr_t TryBeDisable = 0x5C3C10;
constexpr uintptr_t TryBeActive = 0x5C37B0;
constexpr uintptr_t Crashed = 0x5BCAE0;
constexpr uintptr_t SearchZombie = 0x5C21D0;
constexpr uintptr_t SetBrightness = 0x5C2410;
constexpr uintptr_t GetMaxHealth = 0x5BE970;
}
namespace Board {
constexpr uintptr_t GetSun = 0x336380;
constexpr uintptr_t UseSun = 0x3472B0;
constexpr uintptr_t SetSun = 0x3417F0;
constexpr uintptr_t GetMoney = 0x335B00;
constexpr uintptr_t GetPoint = 0x335FF0;
constexpr uintptr_t ClearTheBoard = 0x3317C0;
constexpr uintptr_t EnterNextRound = 0x334810;
constexpr uintptr_t ShowPlantHealth = 0x344770;
constexpr uintptr_t ShowZombieHealth = 0x344940;
constexpr uintptr_t AddLightLevel = 0x330970;
constexpr uintptr_t TempAddLightLevel = 0x3461C0;
constexpr uintptr_t SetDoom = 0x33B750;
constexpr uintptr_t CreateFireLine = 0x332450;
constexpr uintptr_t StartNextRound = 0x344BE0;
constexpr uintptr_t TravelNextRound = 0x346320;
}
namespace Mower {
constexpr uintptr_t Die = 0x5A3E40;
constexpr uintptr_t StartMove = 0x5A4430;
}
namespace Lawnf {
constexpr uintptr_t GetName = 0x509470;
constexpr uintptr_t GetAllPlants = 0x507450;
constexpr uintptr_t GetAllZombies = 0x507620;
constexpr uintptr_t GetPlant = 0x509F50;
constexpr uintptr_t GetNearestZombie = 0x5097D0;
constexpr uintptr_t GetPlantCount = 0x509B50;
constexpr uintptr_t ZombieExplode = 0x50E920;
constexpr uintptr_t ClearPlant = 0x5058D0;
constexpr uintptr_t GetBoxXFromColumn = 0x508250;
constexpr uintptr_t GetBoxYFromRow = 0x508270;
}
namespace CreateZombie {
constexpr uintptr_t SetZombie = 0x5873E0;
constexpr uintptr_t SetZombieWithMindControl = 0x586E50;
}
namespace InGameUI {
constexpr uintptr_t AddCardToBank = 0x3268C0;
constexpr uintptr_t UnlockCard = 0x3295E0;
}
namespace ZombieExtra {
constexpr uintptr_t SetJalaed = 0x456910;
constexpr uintptr_t SetEmbered = 0x455EC0;
constexpr uintptr_t SetPortaled = 0x457160;
constexpr uintptr_t SetGrap = 0x456540;
constexpr uintptr_t ChangeRowAndMove = 0x44AEE0;
constexpr uintptr_t FireFlyed = 0x450540;
}
namespace PlantExtra {
constexpr uintptr_t MoveBox = 0x5BFAB0;
constexpr uintptr_t AdjustDamage = 0x5BBAB0;
constexpr uintptr_t KillZombie = 0x5BFA90;
}
}
}
#define PIPE_NAME L"\\\\.\\pipe\\lRvsZombie"
#define RESPONSE_MSG_SIZE 4096
enum CommandTab : uint32_t { TAB_ZOMBIE = 0, TAB_PLANT = 1, TAB_MISC = 2, TAB_SYSTEM = 3, TAB_MANAGER = 4 };
enum SystemCmd : uint32_t { SYS_GET_STATE = 0, SYS_PING = 1, SYS_EXIT = 2 };
struct CommandPacket {
    uint32_t tab;
    uint32_t function;
    int32_t intParam;
    float floatParam;
};
struct ToggleState {
    bool godMode, infiniteSun, infiniteMoney, oneHitKill, noCooldown, freePlanting;
    bool instantAttack, instantProduce, keepShooting, infiniteShield;
    bool showZombieHP, showPlantHP, sunFalling, cardSelectable, zombieSpawn, gameOver, developerMode;
    bool autoHypnotize, zombieExplodeOnDeath, instantKillNew, ghostPlants;
    bool autoSuperSkill, autoHeal, infiniteAttackSpeed, instaKillPlants;
    bool randomCard, autoPlant, happyRandomCard, cardBank, goldHypnoAward, moreZombiesComing;
    bool hammerAvailable, bulletAccelerate, bulletMelon, bulletGold;
};
struct ResponsePacket {
    uint32_t success;
    ToggleState state;
    char message[RESPONSE_MSG_SIZE];
};
