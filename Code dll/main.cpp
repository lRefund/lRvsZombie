#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <thread>
#include <atomic>
#include <sstream>
#include <iomanip>
#include "offsets.h"
using namespace Offsets;
typedef void* (*il2cpp_domain_get_t)();
typedef void** (*il2cpp_domain_get_assemblies_t)(void*, size_t*);
typedef void* (*il2cpp_assembly_get_image_t)(void*);
typedef const char* (*il2cpp_image_get_name_t)(void*);
typedef void* (*il2cpp_class_from_name_t)(void*, const char*, const char*);
typedef void* (*il2cpp_class_get_field_from_name_t)(void*, const char*);
typedef void (*il2cpp_field_static_get_value_t)(void*, void*);
typedef void (*il2cpp_field_static_set_value_t)(void*, void*);
typedef void* (*il2cpp_thread_attach_t)(void*);
namespace Il2Cpp {
inline uintptr_t Base = 0;
inline il2cpp_domain_get_t domain_get = nullptr;
inline il2cpp_domain_get_assemblies_t domain_get_assemblies = nullptr;
inline il2cpp_assembly_get_image_t assembly_get_image = nullptr;
inline il2cpp_image_get_name_t image_get_name = nullptr;
inline il2cpp_class_from_name_t class_from_name = nullptr;
inline il2cpp_class_get_field_from_name_t class_get_field = nullptr;
inline il2cpp_field_static_get_value_t field_get = nullptr;
inline il2cpp_field_static_set_value_t field_set = nullptr;
inline il2cpp_thread_attach_t thread_attach = nullptr;
inline void* GameImage = nullptr;
template<typename T> T Read(uintptr_t a) { __try { return *(T*)a; } __except(1) { return T{}; } }
template<typename T> void Write(uintptr_t a, T v) { __try { *(T*)a = v; } __except(1) {} }
inline bool Valid(uintptr_t p) { __try { volatile char c = *(char*)p; (void)c; return p != 0; } __except(1) { return false; } }
bool Init() {
    HMODULE h = GetModuleHandleA("GameAssembly.dll");
    if (!h) return false;
    Base = (uintptr_t)h;
#define R(n) n = (il2cpp_##n##_t)GetProcAddress(h, "il2cpp_" #n); if(!n) return false
    R(domain_get); R(domain_get_assemblies); R(assembly_get_image); R(image_get_name);
    R(class_from_name); R(thread_attach);
#undef R
    class_get_field = (il2cpp_class_get_field_from_name_t)GetProcAddress(h, "il2cpp_class_get_field_from_name");
    field_get = (il2cpp_field_static_get_value_t)GetProcAddress(h, "il2cpp_field_static_get_value");
    field_set = (il2cpp_field_static_set_value_t)GetProcAddress(h, "il2cpp_field_static_set_value");
    if (!class_get_field || !field_get || !field_set) return false;
    auto dom = domain_get(); if (!dom) return false;
    thread_attach(dom);
    size_t cnt = 0;
    auto asms = domain_get_assemblies(dom, &cnt);
    if (!asms) return false;
    for (size_t i = 0; i < cnt; i++) {
        auto img = assembly_get_image(asms[i]); if (!img) continue;
        auto nm = image_get_name(img);
        if (nm && strcmp(nm, "Assembly-CSharp.dll") == 0) { GameImage = img; break; }
    }
    return GameImage != nullptr;
}
void* FindClass(const char* ns, const char* name) { return GameImage ? class_from_name(GameImage, ns, name) : nullptr; }
template<typename T> T GetStatic(void* cls, const char* f) {
    if (!cls) return T{}; auto fld = class_get_field(cls, f); if (!fld) return T{};
    T v{}; field_get(fld, &v); return v;
}
template<typename T> void SetStatic(void* cls, const char* f, T v) {
    if (!cls) return; auto fld = class_get_field(cls, f); if (!fld) return;
    field_set(fld, &v);
}
int ListCount(uintptr_t l) { if (!Valid(l)) return 0; return Read<int>(l + 0x18); }
uintptr_t ListItem(uintptr_t l, int i) {
    if (!Valid(l)) return 0; uintptr_t items = Read<uintptr_t>(l + 0x10);
    if (!Valid(items)) return 0; if (i < 0 || i >= Read<int>(l + 0x18)) return 0;
    return Read<uintptr_t>(items + 0x20 + (uintptr_t)i * 8);
}
}
using namespace Il2Cpp;
static void* g_board = nullptr;
static void* g_gapp = nullptr;
struct State {
    bool godMode=0,infiniteSun=0,infiniteMoney=0,oneHitKill=0,noCooldown=0,freePlanting=0;
    bool instantAttack=0,instantProduce=0,keepShooting=0,infiniteShield=0;
    bool showZombieHP=0,showPlantHP=0,sunFalling=0,cardSelectable=0,zombieSpawn=1,gameOver=0,developerMode=0;
    bool autoHypnotize=0,zombieExplodeOnDeath=0,instantKillNew=0,ghostPlants=0;
    bool autoSuperSkill=0,autoHeal=0,infiniteAttackSpeed=0,instaKillPlants=0;
    bool randomCard=0,autoPlant=0,happyRandomCard=0,cardBank=0,goldHypnoAward=0,moreZombiesComing=0;
    bool hammerAvailable=0,bulletAccelerate=0,bulletMelon=0,bulletGold=0;
};
static State& S() { static State s; return s; }
static bool GameInit() {
    if (!Il2Cpp::Init()) return false;
    g_board = Il2Cpp::FindClass("", "Board");
    g_gapp = Il2Cpp::FindClass("", "GameAPP");
    return g_board && g_gapp;
}
static uintptr_t GetBoard() { return g_board ? (uintptr_t)GetStatic<void*>(g_board, "Instance") : 0; }
template<typename F> static void ForZ(F fn) {
    uintptr_t b = GetBoard(); if (!b) return;
    uintptr_t l = Read<uintptr_t>(b + Board::ZombieArray);
    int c = ListCount(l);
    for (int i = 0; i < c; i++) { uintptr_t z = ListItem(l, i); if (z && Valid(z)) fn(z); }
}
template<typename F> static void ForP(F fn) {
    uintptr_t b = GetBoard(); if (!b) return;
    uintptr_t l = Read<uintptr_t>(b + Board::PlantArray);
    int c = ListCount(l);
    for (int i = 0; i < c; i++) { uintptr_t p = ListItem(l, i); if (p && Valid(p)) fn(p); }
}
template<typename F> static void ForB(F fn) {
    uintptr_t b = GetBoard(); if (!b) return;
    uintptr_t l = Read<uintptr_t>(b + Board::BulletArray);
    int c = ListCount(l);
    for (int i = 0; i < c; i++) { uintptr_t x = ListItem(l, i); if (x && Valid(x)) fn(x); }
}
template<typename F> static void ForM(F fn) {
    uintptr_t b = GetBoard(); if (!b) return;
    uintptr_t l = Read<uintptr_t>(b + Board::MowerArray);
    int c = ListCount(l);
    for (int i = 0; i < c; i++) { uintptr_t m = ListItem(l, i); if (m && Valid(m)) fn(m); }
}
static int ZCount() { uintptr_t b=GetBoard(); return b ? ListCount(Read<uintptr_t>(b+Board::ZombieArray)) : 0; }
static int PCount() { uintptr_t b=GetBoard(); return b ? ListCount(Read<uintptr_t>(b+Board::PlantArray)) : 0; }
static int BCount() { uintptr_t b=GetBoard(); return b ? ListCount(Read<uintptr_t>(b+Board::BulletArray)) : 0; }
static uintptr_t ZAt(int i) { uintptr_t b=GetBoard(); return b ? ListItem(Read<uintptr_t>(b+Board::ZombieArray),i) : 0; }
static uintptr_t PAt(int i) { uintptr_t b=GetBoard(); return b ? ListItem(Read<uintptr_t>(b+Board::PlantArray),i) : 0; }
static uintptr_t BAt(int i) { uintptr_t b=GetBoard(); return b ? ListItem(Read<uintptr_t>(b+Board::BulletArray),i) : 0; }
static uintptr_t GetAbyss() {
    void* c = FindClass("", "AbyssManager"); if (!c) return 0;
    return (uintptr_t)GetStatic<void*>(c, "_instance");
}
static void Z_KillAll() { ForZ([](uintptr_t z) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); }); }
static void Z_Freeze(float t) { ForZ([t](uintptr_t z) { ((void(*)(void*,float,int,void*))(Base+RVA::Zombie::SetFreeze))((void*)z,t,3,nullptr); }); }
static void Z_Slow(float t) { ForZ([t](uintptr_t z) { ((void(*)(void*,float,int,bool,void*))(Base+RVA::Zombie::SetCold))((void*)z,t,2,false,nullptr); }); }
static void Z_Hypnotize() { ForZ([](uintptr_t z) { ((void(*)(void*,int,void*))(Base+RVA::Zombie::SetMindControl))((void*)z,0,nullptr); }); }
static void Z_SetSpeed(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::Speed,s); Write<float>(z+Zombie::OriginSpeed,s); }); }
static void Z_RemoveArmor() { ForZ([](uintptr_t z) { Write<int>(z+Zombie::FirstArmorHealth,0); Write<int>(z+Zombie::SecondArmorHealth,0); Write<int>(z+Zombie::FirstArmorMaxHealth,0); Write<int>(z+Zombie::SecondArmorMaxHealth,0); }); }
static void Z_Stun(float t) { ForZ([t](uintptr_t z) { ((void(*)(void*,float,bool,void*))(Base+RVA::Zombie::Buttered))((void*)z,t,true,nullptr); }); }
static void Z_Poison(float t) { ForZ([t](uintptr_t z) { ((void(*)(void*,float,void*))(Base+RVA::Zombie::SetPoison))((void*)z,t,nullptr); }); }
static void Z_KnockBack(float d) { ForZ([d](uintptr_t z) { ((void(*)(void*,float,int,void*))(Base+RVA::Zombie::KnockBack))((void*)z,d,0,nullptr); }); }
static void Z_Gold() { ForZ([](uintptr_t z) { ((void(*)(void*,void*))(Base+RVA::Zombie::SetGold))((void*)z,nullptr); }); }
static void Z_Shrink(float s) { ForZ([s](uintptr_t z) { ((void(*)(void*,float,void*))(Base+RVA::Zombie::BeSmall))((void*)z,s,nullptr); }); }
static void Z_SetHP(int h) { ForZ([h](uintptr_t z) { Write<int>(z+Zombie::Health,h); }); }
static void Z_SetMaxHP(int h) { ForZ([h](uintptr_t z) { Write<int>(z+Zombie::MaxHealth,h); Write<int>(z+Zombie::Health,h); }); }
static void Z_SetDmg(int d) { ForZ([d](uintptr_t z) { Write<int>(z+Zombie::AttackDamage,d); }); }
static void Z_HPMult(float m) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieHealthAdder,m); }
static void Z_DmgMult(float m) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieDamageAdder,m); }
static void Z_SpdMult(float m) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieSpeedAdder,m); }
static void Z_ShowHP() { auto& s=S(); s.showZombieHP=!s.showZombieHP; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::ShowZombieHealth,s.showZombieHP); }
static void Z_Stop() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsStopped,true); Write<float>(z+Zombie::Speed,0); }); }
static void Z_Resume() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsStopped,false); Write<float>(z+Zombie::Speed,Read<float>(z+Zombie::OriginSpeed)); }); }
static void Z_KillRow(int r) { ForZ([r](uintptr_t z) { if(Read<int>(z+Zombie::ZombieRow)==r) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); } }); }
static void Z_Explode() { ForZ([](uintptr_t z) { ((void(*)(void*,bool,int,void*))(Base+RVA::Zombie::JalaedExplode))((void*)z,true,1800,nullptr); }); }
static void Z_Charred() { ForZ([](uintptr_t z) { ((void(*)(void*,int,bool,int,void*))(Base+RVA::Zombie::Charred))((void*)z,1800,false,12,nullptr); }); }
static void Z_FreezeLevel(int l) { ForZ([l](uintptr_t z) { Write<int>(z+Zombie::FreezeLevel,l); }); }
static void Z_PoisonLevel(int l) { ForZ([l](uintptr_t z) { Write<int>(z+Zombie::PoisonLevel,l); }); }
static void Z_BaseSpeed(float s) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieBasicSpeed,s); }
static void Z_ReduceDmg(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieReduceDamage,v); }
static void Z_Scare() { ForZ([](uintptr_t z) { ((void(*)(void*,void*))(Base+RVA::Zombie::Scared))((void*)z,nullptr); }); }
static void Z_Recover(float a) { ForZ([a](uintptr_t z) { ((void(*)(void*,float,void*))(Base+RVA::Zombie::Recover))((void*)z,a,nullptr); }); }
static void Z_SetRow(int r) { ForZ([r](uintptr_t z) { Write<int>(z+Zombie::ZombieRow,r); }); }
static void Z_SetTargetRow(int r) { ForZ([r](uintptr_t z) { Write<int>(z+Zombie::TargetRow,r); }); }
static void Z_ColdTimer(float t) { ForZ([t](uintptr_t z) { Write<float>(z+Zombie::ColdTimer,t); }); }
static void Z_PoisonTimer(float t) { ForZ([t](uintptr_t z) { Write<float>(z+Zombie::PoisonTimer,t); }); }
static void Z_ButterTimer(float t) { ForZ([t](uintptr_t z) { Write<float>(z+Zombie::ButterTimer,t); }); }
static void Z_GrabTimer(float t) { ForZ([t](uintptr_t z) { Write<float>(z+Zombie::GrabTimer,t); }); }
static void Z_ScaredTimer(float t) { ForZ([t](uintptr_t z) { Write<float>(z+Zombie::ScaredTimer,t); }); }
static void Z_ExistTime(float t) { ForZ([t](uintptr_t z) { Write<float>(z+Zombie::ExistTime,t); }); }
static void Z_Armor1(int h) { ForZ([h](uintptr_t z) { Write<int>(z+Zombie::FirstArmorHealth,h); Write<int>(z+Zombie::FirstArmorMaxHealth,h); }); }
static void Z_Armor2(int h) { ForZ([h](uintptr_t z) { Write<int>(z+Zombie::SecondArmorHealth,h); Write<int>(z+Zombie::SecondArmorMaxHealth,h); }); }
static void Z_MaxArmor() { ForZ([](uintptr_t z) { Write<int>(z+Zombie::FirstArmorHealth,Read<int>(z+Zombie::FirstArmorMaxHealth)); Write<int>(z+Zombie::SecondArmorHealth,Read<int>(z+Zombie::SecondArmorMaxHealth)); }); }
static void Z_AwardLvl(int l) { ForZ([l](uintptr_t z) { Write<int>(z+Zombie::AwardLevel,l); }); }
static void Z_StatusLvl(int l) { ForZ([l](uintptr_t z) { Write<int>(z+Zombie::StatusLevel,l); }); }
static void Z_Water() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::InWater,!Read<bool>(z+Zombie::InWater)); }); }
static void Z_Split() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsSplited,true); }); }
static void Z_Unsplit() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsSplited,false); }); }
static void Z_Blow() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsBlowed,true); }); }
static void Z_Ember() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsEmbered,true); }); }
static void Z_Doom() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsDoom,true); }); }
static void Z_Portal() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsPortaled,true); }); }
static void Z_Revive(int hp) { ForZ([hp](uintptr_t z) { if(Read<int>(z+Zombie::Health)<=0) { Write<int>(z+Zombie::Health,hp); Write<bool>(z+Zombie::BeforeDying,false); } }); }
static void Z_ColdSpd(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::ColdSpeed,s); }); }
static void Z_ClearTimers() { ForZ([](uintptr_t z) { Write<float>(z+Zombie::FreezeTimer,0); Write<float>(z+Zombie::ColdTimer,0); Write<float>(z+Zombie::ButterTimer,0); Write<float>(z+Zombie::GrabTimer,0); Write<float>(z+Zombie::ScaredTimer,0); Write<float>(z+Zombie::PoisonTimer,0); }); }
static void Z_GarlicSpd(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::GarlicSpeed,s); }); }
static void Z_UniqueSpd(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::UniqueSpeed,s); }); }
static void Z_HoleSpd(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::HoleSpeed,s); }); }
static void Z_FreezeSpd(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::FreezeSpeed,s); }); }
static void Z_FreezeTime(float t) { ForZ([t](uintptr_t z) { Write<float>(z+Zombie::FreezeTimer,t); }); }
static void Z_DmgAll(int d) { ForZ([d](uintptr_t z) { int h=Read<int>(z+Zombie::Health); Write<int>(z+Zombie::Health,h>d?h-d:0); }); }
static void Z_KillType(int t) { ForZ([t](uintptr_t z) { if(Read<int>(z+Zombie::ZombieType)==t) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); } }); }
static void Z_WaveCD(float t) { uintptr_t b=GetBoard(); if(b) { Write<float>(b+Board::NewZombieWaveCD,t); Write<float>(b+Board::NextZombieWaveCD,t); } }
static void P_God() { auto& s=S(); s.godMode=!s.godMode; ForP([&s](uintptr_t p) { Write<bool>(p+Plant::Invincible,s.godMode); }); }
static void P_SetHP(int h) { ForP([h](uintptr_t p) { Write<int>(p+Plant::Health,h); }); }
static void P_SetMaxHP(int h) { ForP([h](uintptr_t p) { Write<int>(p+Plant::MaxHealth,h); Write<int>(p+Plant::Health,h); }); }
static void P_SetDmg(int d) { ForP([d](uintptr_t p) { Write<int>(p+Plant::AttackDamage,d); }); }
static void P_Heal(float a=9999) { ForP([a](uintptr_t p) { ((void(*)(void*,float,int,void*))(Base+RVA::Plant::Recover))((void*)p,a,0,nullptr); }); }
static void P_KillAll() { ForP([](uintptr_t p) { ((void(*)(void*,int,void*))(Base+RVA::Plant::Die))((void*)p,0,nullptr); }); }
static void P_MaxLevel() { ForP([](uintptr_t p) { Write<int>(p+Plant::Level,20); }); }
static void P_SetLevel(int l) { ForP([l](uintptr_t p) { Write<int>(p+Plant::Level,l); }); }
static void P_Super() { ForP([](uintptr_t p) { ((bool(*)(void*,void*))(Base+RVA::Plant::SuperSkill))((void*)p,nullptr); }); }
static void P_Upgrade(int l) { ForP([l](uintptr_t p) { ((bool(*)(void*,int,bool,void*))(Base+RVA::Plant::Upgrade))((void*)p,l,true,nullptr); }); }
static void P_ShowHP() { auto& s=S(); s.showPlantHP=!s.showPlantHP; uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::ShowPlantHealth,s.showPlantHP?1:0); }
static void P_AtkBonus(float b) { ForP([b](uintptr_t p) { Write<float>(p+Plant::AttackSpeedAdder,b); }); }
static void P_KeepShoot() { auto& s=S(); s.keepShooting=!s.keepShooting; ForP([&s](uintptr_t p) { Write<bool>(p+Plant::KeepShooting,s.keepShooting); }); }
static void P_Def(float d) { ForP([d](uintptr_t p) { Write<float>(p+Plant::Defence,d); }); }
static void P_MoveSpd(float s) { ForP([s](uintptr_t p) { Write<float>(p+Plant::MoveSpeed,s); }); }
static void P_ResetDisable() { ForP([](uintptr_t p) { Write<int>(p+Plant::DisableCount,0); }); }
static void P_Shield(int h) { ForP([h](uintptr_t p) { Write<int>(p+Plant::ShieldHealth,h); }); }
static void P_ShootLvl(int l) { ForP([l](uintptr_t p) { Write<int>(p+Plant::ShootingLevel,l); }); }
static void P_InfShield() { auto& s=S(); s.infiniteShield=!s.infiniteShield; }
static void P_Stage(int s) { ForP([s](uintptr_t p) { Write<int>(p+Plant::PlantStage,s); }); }
static void P_AtkInt(float i) { ForP([i](uintptr_t p) { Write<float>(p+Plant::AttackInterval,i); }); }
static void P_ProdInt(float i) { ForP([i](uintptr_t p) { Write<float>(p+Plant::ProduceInterval,i); }); }
static void P_Disable() { ForP([](uintptr_t p) { ((void(*)(void*,float,void*))(Base+RVA::Plant::TryBeDisable))((void*)p,999,nullptr); }); }
static void P_Enable() { ForP([](uintptr_t p) { Write<int>(p+Plant::DisableCount,0); ((void(*)(void*,void*))(Base+RVA::Plant::TryBeActive))((void*)p,nullptr); }); }
static void P_Kills(int c) { ForP([c](uintptr_t p) { Write<int>(p+Plant::KillCount,c); }); }
static void P_Bright(float v) { ForP([v](uintptr_t p) { Write<float>(p+Plant::Brightness,v); }); }
static void P_Ghost() { auto& s=S(); s.ghostPlants=!s.ghostPlants; ForP([&s](uintptr_t p) { Write<bool>(p+Plant::IsGhost,s.ghostPlants); }); }
static void P_Crash(int l) { ForP([l](uintptr_t p) { ((void(*)(void*,int,int,void*,void*))(Base+RVA::Plant::Crashed))((void*)p,l,0,nullptr,nullptr); }); }
static void P_Wheat(float t) { ForP([t](uintptr_t p) { Write<float>(p+Plant::WheatTime,t); }); }
static void P_AttrCD(float t) { ForP([t](uintptr_t p) { Write<float>(p+Plant::AttributeCountdown,t); }); }
static void P_AttrSpd(float s) { ForP([s](uintptr_t p) { Write<float>(p+Plant::AttributeSpeed,s); }); }
static void P_AttrCnt(int c) { ForP([c](uintptr_t p) { Write<int>(p+Plant::AttributeCount,c); }); }
static void P_Magnet(int c) { ForP([c](uintptr_t p) { Write<int>(p+Plant::MagnetCount,c); }); }
static void P_Speed(float s) { ForP([s](uintptr_t p) { Write<float>(p+Plant::PlantSpeed,s); }); }
static void P_ProdCD(float c) { ForP([c](uintptr_t p) { Write<float>(p+Plant::ProduceCountDown,c); }); }
static void P_AtkCD(float c) { ForP([c](uintptr_t p) { Write<float>(p+Plant::AttackCountDown,c); }); }
static void P_Fall() { ForP([](uintptr_t p) { Write<bool>(p+Plant::Falling,!Read<bool>(p+Plant::Falling)); }); }
static void P_Layer(int l) { ForP([l](uintptr_t p) { Write<int>(p+Plant::BaseLayer,l); }); }
static void P_Status(int s) { ForP([s](uintptr_t p) { Write<int>(p+Plant::PlantStatus,s); }); }
static void P_RecoverAll(float a) { ForP([a](uintptr_t p) { ((void(*)(void*,float,int,void*))(Base+RVA::Plant::Recover))((void*)p,a,0,nullptr); }); }
static void P_GetShield(int v) { ForP([v](uintptr_t p) { ((void(*)(void*,int,void*))(Base+RVA::Plant::GetShield))((void*)p,v,nullptr); }); }
static void P_Search() { ForP([](uintptr_t p) { ((void*(*)(void*,void*))(Base+RVA::Plant::SearchZombie))((void*)p,nullptr); }); }
static void P_Rainbow() { int i=0; ForP([&i](uintptr_t p) { Write<float>(p+Plant::Brightness,(float)(i%10)/10.f); i++; }); }
static void P_WheatType(int t) { ForP([t](uintptr_t p) { Write<int>(p+Plant::WheatType,t); }); }
static void P_ResetCD() { ForP([](uintptr_t p) { Write<float>(p+Plant::AttackCountDown,0); Write<float>(p+Plant::ProduceCountDown,0); Write<float>(p+Plant::AttributeCountdown,0); }); }
static void P_MaxShield() { ForP([](uintptr_t p) { Write<int>(p+Plant::ShieldHealth,99999); }); }
static void P_DisableCnt(int c) { ForP([c](uintptr_t p) { Write<int>(p+Plant::DisableCount,c); }); }
static void P_MaxShootLvl() { ForP([](uintptr_t p) { Write<int>(p+Plant::ShootingLevel,20); }); }
static void P_KillRow(int r) { ForP([r](uintptr_t p) { if(Read<int>(p+Plant::Row)==r) ((void(*)(void*,int,void*))(Base+RVA::Plant::Die))((void*)p,0,nullptr); }); }
static void P_KillCol(int c) { ForP([c](uintptr_t p) { if(Read<int>(p+Plant::Column)==c) ((void(*)(void*,int,void*))(Base+RVA::Plant::Die))((void*)p,0,nullptr); }); }
static void P_DmgMult(float m) { ForP([m](uintptr_t p) { Write<int>(p+Plant::AttackDamage,(int)(Read<int>(p+Plant::AttackDamage)*m)); }); }
static void M_Sun(int a) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::Sun,a); }
static void M_Money(int a) { SetStatic<long long>(g_gapp,"theMoneyCount",(long long)a); }
static void M_NoCD() { auto& s=S(); s.noCooldown=!s.noCooldown; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::FreeCD,s.noCooldown); }
static void M_Free() { auto& s=S(); s.freePlanting=!s.freePlanting; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::FreeSet,s.freePlanting); }
static void M_Speed(float s) { SetStatic<float>(g_gapp,"gameSpeed",s); }
static void M_Dev() { auto& st=S(); st.developerMode=!st.developerMode; SetStatic<bool>(g_gapp,"developerMode",st.developerMode); }
static void M_Diff(int d) { SetStatic<int>(g_gapp,"difficulty",d); }
static void M_Wave(int w) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::Wave,w); }
static void M_FinalWave() { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::Wave,Read<int>(b+Board::MaxWave)); }
static void M_Clear() { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,void*))(Base+RVA::Board::ClearTheBoard))((void*)b,nullptr); }
static void M_Silver(int c) { SetStatic<int>(g_gapp,"silverCoinCount",c); }
static void M_Gold(int c) { SetStatic<int>(g_gapp,"goldCoinCount",c); }
static void M_Diamond(int c) { SetStatic<int>(g_gapp,"diamondCount",c); }
static void M_Fert(int c) { SetStatic<int>(g_gapp,"fertizeCount",c); }
static void M_Bug(int c) { SetStatic<int>(g_gapp,"bugSprayCount",c); }
static void M_SunFall() { auto& s=S(); s.sunFalling=!s.sunFalling; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::FallSun,s.sunFalling); }
static void M_CardSel() { auto& s=S(); s.cardSelectable=!s.cardSelectable; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::CardSelectable,s.cardSelectable); }
static void M_ZSpawn() { auto& s=S(); s.zombieSpawn=!s.zombieSpawn; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::AllowSummonZombie,s.zombieSpawn); }
static void M_AdvLvl(int l) { SetStatic<int>(g_gapp,"advantureLevel",l); }
static void M_AdvCh(int c) { SetStatic<int>(g_gapp,"advantureZhouMu",c); }
static void M_Tower(int l) { SetStatic<int>(g_gapp,"towerLevel",l); }
static void M_MusVol(float v) { SetStatic<float>(g_gapp,"gameMusicVolume",v); }
static void M_SndVol(float v) { SetStatic<float>(g_gapp,"gameSoundVolume",v); }
static void M_InstantCD() { uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::FreeCD,true); }
static void M_BulDmg(int d) { ForB([d](uintptr_t b) { Write<int>(b+Bullet::Damage,d); }); }
static void M_BulPen(int p) { ForB([p](uintptr_t b) { Write<int>(b+Bullet::PenetrationTimes,p); }); }
static void M_BulSpd(float s) { ForB([s](uintptr_t b) { Write<float>(b+Bullet::NormalSpeed,s); Write<float>(b+Bullet::Vx,s); }); }
static void M_MaxPlant(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::LimPlantCount,c); }
static void M_NextRound() { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,void*))(Base+RVA::Board::EnterNextRound))((void*)b,nullptr); }
static void M_GameOver() { auto& s=S(); s.gameOver=!s.gameOver; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::Over,s.gameOver); }
static void M_LockDiff(int d) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::LockedDifficulty,d); }
static void M_Time(float t) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::Time,t); }
static void M_ExtraSun(int a) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::ExtraSun,a); }
static void M_Points(float p) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::Points,p); }
static void M_Combo(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::Combo,c); }
static void M_KillCnt(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::KillZombieCount,c); }
static void M_PlantCnt(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::PlantedCount,c); }
static void M_EnemyCnt(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::EnemyCount,c); }
static void M_ZTotalHP(float h) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieTotalHealth,h); }
static void M_ZCurHP(float h) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieCurrentHealth,h); }
static void M_Rows(int r) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::RowNum,r); }
static void M_Cols(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::ColumnNum,c); }
static void M_MoreMult(float m) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::MoreMultiplier,m); }
static void M_MaxWave(int w) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::MaxWave,w); }
static void M_SurvRound(int r) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::CurrentSurvivalRound,r); }
static void M_MaxRound(int r) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::SurvivalMaxRound,r); }
static void M_RedLine(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::RedLineColumn,c); }
static void M_RandCard() { auto& s=S(); s.randomCard=!s.randomCard; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::RandomCard,s.randomCard); }
static void M_AutoPlant() { auto& s=S(); s.autoPlant=!s.autoPlant; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::AutoPlant,s.autoPlant); }
static void M_HappyCard() { auto& s=S(); s.happyRandomCard=!s.happyRandomCard; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::HappyRandomCard,s.happyRandomCard); }
static void M_CardBank() { auto& s=S(); s.cardBank=!s.cardBank; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::CardBank,s.cardBank); }
static void M_GoldHypno() { auto& s=S(); s.goldHypnoAward=!s.goldHypnoAward; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::GoldHypnoAward,s.goldHypnoAward); }
static void M_MoreZ() { auto& s=S(); s.moreZombiesComing=!s.moreZombiesComing; uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::MoreZombiesComing,s.moreZombiesComing); }
static void M_WaveCD(float c) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::NewZombieWaveCD,c); }
static void M_HoldOn(float t) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::HoldOnTime,t); }
static void M_Punish(float t) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::PunishTime,t); }
static void M_IceDoom(float t) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::IceDoomFreezeTime,t); }
static void M_SolarCD(float c) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::SolarCountDown,c); }
static void M_Light(int l) { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,int,void*))(Base+RVA::Board::AddLightLevel))((void*)b,l,nullptr); }
static void M_TempLight(float t) { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,float,void*))(Base+RVA::Board::TempAddLightLevel))((void*)b,t,nullptr); }
static void M_MowerGo() { ForM([](uintptr_t m) { if(!Read<bool>(m+Mower::Started)) ((void(*)(void*,void*))(Base+RVA::Mower::StartMove))((void*)m,nullptr); }); }
static void M_MowerDie() { ForM([](uintptr_t m) { ((void(*)(void*,void*))(Base+RVA::Mower::Die))((void*)m,nullptr); }); }
static void M_MowerSpd(float s) { ForM([s](uintptr_t m) { Write<float>(m+Mower::Speed,s); }); }
static void M_HamCD(float c) { void* cl=FindClass("","HammerMgr"); if(!cl) return; uintptr_t i=(uintptr_t)GetStatic<void*>(cl,"Instance"); if(i) Write<float>(i+HammerMgr::CD,c); }
static void M_HamFull(float c) { void* cl=FindClass("","HammerMgr"); if(!cl) return; uintptr_t i=(uintptr_t)GetStatic<void*>(cl,"Instance"); if(i) Write<float>(i+HammerMgr::FullCD,c); }
static void M_HamAvail() { auto& s=S(); s.hammerAvailable=!s.hammerAvailable; void* cl=FindClass("","HammerMgr"); if(!cl) return; uintptr_t i=(uintptr_t)GetStatic<void*>(cl,"Instance"); if(i) Write<bool>(i+HammerMgr::Available,s.hammerAvailable); }
static void M_AbsDmg(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::Damage,v); }
static void M_AbsAtk(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::AttackSpeed,v); }
static void M_AbsSteal(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::StealHealth,v); }
static void M_AbsStrikeR(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::StrikeRate,v); }
static void M_AbsStrikeD(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::StrikeDmg,v); }
static void M_AbsHP(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::MoreHealth,v); }
static void M_AbsRecover(int c) { uintptr_t a=GetAbyss(); if(a) Write<int>(a+AbyssManager::RecoverCount,c); }
static void M_AbsGlove(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::GloveSpeed,v); }
static void M_AbsCard(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::CardSpeed,v); }
static void M_AbsHammer(float v) { uintptr_t a=GetAbyss(); if(a) Write<float>(a+AbyssManager::HammerSpeed,v); }
static void M_AbsMoney(int v) { uintptr_t a=GetAbyss(); if(a) Write<int>(a+AbyssManager::Money,v); }
static void M_AbsSun(int v) { uintptr_t a=GetAbyss(); if(a) Write<int>(a+AbyssManager::ExtraSun,v); }
static void M_AbsCost(int v) { uintptr_t a=GetAbyss(); if(a) Write<int>(a+AbyssManager::CardLessCost,v); }
static void M_AbsSuper(int v) { uintptr_t a=GetAbyss(); if(a) Write<int>(a+AbyssManager::SuperPlantCount,v); }
static void M_AbsUlti(int v) { uintptr_t a=GetAbyss(); if(a) Write<int>(a+AbyssManager::UltiPlantCount,v); }
static void M_AbsMax(int v) { uintptr_t a=GetAbyss(); if(a) Write<int>(a+AbyssManager::MaxPlantCount,v); }
static void M_CamSpd(float s) { void* c=FindClass("","CamaraFollowMouse"); if(!c) return; uintptr_t i=(uintptr_t)GetStatic<void*>(c,"Instance"); if(i) Write<float>(i+CamaraFollowMouse::MoveSpeed,s); }
static void M_SpawnWave(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::NewZombieWaveCD,v); }
static void M_SpawnHuge(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::NewZombieWaveCD,v); }
static void M_SpawnNext(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::NextZombieWaveCD,v); }
static void M_AbsLvl(int l) { SetStatic<int>(g_gapp,"abyssLevel",l); }
static void M_BoardLvl(int l) { SetStatic<int>(g_gapp,"boardLevel",l); }
static void M_GStat(int s) { SetStatic<int>(g_gapp,"gameStatus",s); }
static void M_BType(int t) { SetStatic<int>(g_gapp,"boardType",t); }
static void M_BulHit(int h) { ForB([h](uintptr_t b) { Write<int>(b+Bullet::HitTimes,h); }); }
static void M_BulTrack(float s) { ForB([s](uintptr_t b) { Write<float>(b+Bullet::TrackSpeed,s); }); }
static void M_BulAccel() { auto& s=S(); s.bulletAccelerate=!s.bulletAccelerate; ForB([&s](uintptr_t b) { Write<bool>(b+Bullet::Accelerate,s.bulletAccelerate); }); }
static void M_BulMelon() { auto& s=S(); s.bulletMelon=!s.bulletMelon; ForB([&s](uintptr_t b) { Write<bool>(b+Bullet::MelonSputter,s.bulletMelon); }); }
static void M_BulGold() { auto& s=S(); s.bulletGold=!s.bulletGold; ForB([&s](uintptr_t b) { Write<bool>(b+Bullet::GoldMagneted,s.bulletGold); }); }
static void M_BulVy(float v) { ForB([v](uintptr_t b) { Write<float>(b+Bullet::Vy,v); }); }
static void M_FireLine(int r) { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,int,int,bool,bool,bool,void*,void*))(Base+RVA::Board::CreateFireLine))((void*)b,r,1800,false,false,true,nullptr,nullptr); }
static void M_ClearPlantType(int t) { void*lw=FindClass("","Lawnf"); if(lw) ((void(*)(void*,int,void*))(Base+RVA::Lawnf::ClearPlant))((void*)GetBoard(),t,nullptr); }
static void M_SpawnZombieRow(int row, int type) {
    void* cz=FindClass("","CreateZombie"); if(!cz) return;
    uintptr_t inst=(uintptr_t)GetStatic<void*>(cz,"Instance"); if(!inst) return;
    ((void(*)(void*,int,int,float,bool,void*))(Base+RVA::CreateZombie::SetZombie))((void*)inst,row,type,9.9f,false,nullptr);
}
static void M_SpawnZombieHypno(int row, int type) {
    void* cz=FindClass("","CreateZombie"); if(!cz) return;
    uintptr_t inst=(uintptr_t)GetStatic<void*>(cz,"Instance"); if(!inst) return;
    ((void(*)(void*,int,int,float,bool,void*))(Base+RVA::CreateZombie::SetZombieWithMindControl))((void*)inst,row,type,9.9f,false,nullptr);
}
static void M_UnlockCard(int plantType) {
    void* igui=FindClass("","InGameUI"); if(!igui) return;
    uintptr_t inst=(uintptr_t)GetStatic<void*>(igui,"Instance"); if(!inst) return;
    ((void(*)(void*,int,void*))(Base+RVA::InGameUI::UnlockCard))((void*)inst,plantType,nullptr);
}
static void M_UnlockAllCards() {
    void* igui=FindClass("","InGameUI"); if(!igui) return;
    uintptr_t inst=(uintptr_t)GetStatic<void*>(igui,"Instance"); if(!inst) return;
    int plants[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40};
    for(int pt:plants) ((void(*)(void*,int,void*))(Base+RVA::InGameUI::UnlockCard))((void*)inst,pt,nullptr);
}
static void M_CardCD(float cd) {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return;
    int cnt=ListCount(pool);
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(c) Write<float>(c+CardUI::CD,cd); }
}
static void M_CardCost(int cost) {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return;
    int cnt=ListCount(pool);
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(c) Write<int>(c+CardUI::SeedCost,cost); }
}
static void M_CardMaxDurability(int v) {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return;
    int cnt=ListCount(pool);
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(c) { Write<int>(c+CardUI::MaxDurability,v); Write<int>(c+CardUI::Durability,v); } }
}
static void M_CardFullCD() {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return;
    int cnt=ListCount(pool);
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(c) Write<float>(c+CardUI::FullCD,0); }
}
static void M_SelectAllCards() {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return;
    int cnt=ListCount(pool);
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(c) Write<bool>(c+CardUI::IsSelected,true); }
}
static void M_CardUsedTimes(int v) {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return;
    int cnt=ListCount(pool);
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(c) Write<int>(c+CardUI::UsedTimes,v); }
}
static void M_EnableAllCards() {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return;
    int cnt=ListCount(pool);
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(c) { Write<bool>(c+CardUI::Disabled,false); Write<bool>(c+CardUI::IsAvailable,true); } }
}
static void Z_JalaedAll() { ForZ([](uintptr_t z) { ((void(*)(void*,void*))(Base+RVA::ZombieExtra::SetJalaed))((void*)z,nullptr); }); }
static void Z_EmberAll() { ForZ([](uintptr_t z) { ((void(*)(void*,void*))(Base+RVA::ZombieExtra::SetEmbered))((void*)z,nullptr); }); }
static void Z_PortalAll(float t) { ForZ([t](uintptr_t z) { ((void(*)(void*,float,void*))(Base+RVA::ZombieExtra::SetPortaled))((void*)z,t,nullptr); }); }
static void Z_GrapAll(float t) { ForZ([t](uintptr_t z) { ((void(*)(void*,float,bool,void*))(Base+RVA::ZombieExtra::SetGrap))((void*)z,t,true,nullptr); }); }
static void Z_ChangeRow(int row, float x) { ForZ([row,x](uintptr_t z) { ((void(*)(void*,int,float,void*))(Base+RVA::ZombieExtra::ChangeRowAndMove))((void*)z,row,x,nullptr); }); }
static void Z_FireFly() { ForZ([](uintptr_t z) { ((void(*)(void*,void*))(Base+RVA::ZombieExtra::FireFlyed))((void*)z,nullptr); }); }
static void P_MoveBox(int col, int row) { ForP([col,row](uintptr_t p) { ((void(*)(void*,int,int,void*))(Base+RVA::PlantExtra::MoveBox))((void*)p,col,row,nullptr); }); }
static void P_AdjustDmgMult(float m) { ForP([m](uintptr_t p) { ((void(*)(void*,float,void*))(Base+RVA::PlantExtra::AdjustDamage))((void*)p,m,nullptr); }); }
static void M_ZombieExplodePos(float x, float y) { uintptr_t b=GetBoard(); if(b) ((void(*)(float,float,void*,float,int,bool,void*))(Base+RVA::Lawnf::ZombieExplode))(x,y,(void*)b,100,1800,true,nullptr); }
static void M_CameraFollow(bool on) { void* c=FindClass("","CamaraFollowMouse"); if(!c) return; uintptr_t i=(uintptr_t)GetStatic<void*>(c,"Instance"); if(i) Write<bool>(i+CamaraFollowMouse::IsFollowing,on); }
static void M_StartNextRound() { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,void*))(Base+RVA::Board::StartNextRound))((void*)b,nullptr); }
static void M_TravelNextRound() { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,void*))(Base+RVA::Board::TravelNextRound))((void*)b,nullptr); }
static void M_SetDoom() { uintptr_t b=GetBoard(); if(b) ((void(*)(void*,void*))(Base+RVA::Board::SetDoom))((void*)b,nullptr); }
static void M_DrawCardUp(int plantType) { void* d=FindClass("","DrawCardManager"); if(!d) return; uintptr_t i=(uintptr_t)GetStatic<void*>(d,"Instance"); if(i) Write<int>(i+DrawCardManager::UpPlantType,plantType); }
static void M_DrawCardPullCount(int c) { void* d=FindClass("","DrawCardManager"); if(!d) return; uintptr_t i=(uintptr_t)GetStatic<void*>(d,"Instance"); if(i) Write<int>(i+DrawCardManager::PullCountSinceUlti,c); }
static void M_DrawCardLastUlti(bool v) { void* d=FindClass("","DrawCardManager"); if(!d) return; uintptr_t i=(uintptr_t)GetStatic<void*>(d,"Instance"); if(i) Write<bool>(i+DrawCardManager::LastPullWasUlti,v); }
static void M_MouseCol(int c) { void* mc=FindClass("","Mouse"); if(!mc) return; uintptr_t i=(uintptr_t)GetStatic<void*>(mc,"Instance"); if(i) Write<int>(i+Mouse::MouseColumn,c); }
static void M_MouseRow(int r) { void* mc=FindClass("","Mouse"); if(!mc) return; uintptr_t i=(uintptr_t)GetStatic<void*>(mc,"Instance"); if(i) Write<int>(i+Mouse::MouseRow,r); }
static void M_PlayerSpd(float s) { void* pc=FindClass("","Player"); if(!pc) return; uintptr_t i=(uintptr_t)GetStatic<void*>(pc,"Instance"); if(i) Write<float>(i+Player::MoveSpeed,s); }
static void M_PlayerHP(int h) { void* pc=FindClass("","Player"); if(!pc) return; uintptr_t i=(uintptr_t)GetStatic<void*>(pc,"Instance"); if(i) { Write<int>(i+Player::CurrentHP,h); Write<int>(i+Player::MaxHP,h); } }
static void M_PlayerDmg(int d) { void* pc=FindClass("","Player"); if(!pc) return; uintptr_t i=(uintptr_t)GetStatic<void*>(pc,"Instance"); if(i) Write<int>(i+Player::BasicDamage,d); }
static void M_PlayerDef(int d) { void* pc=FindClass("","Player"); if(!pc) return; uintptr_t i=(uintptr_t)GetStatic<void*>(pc,"Instance"); if(i) Write<int>(i+Player::Defence,d); }
static void M_PlayerLvl(int l) { void* pc=FindClass("","Player"); if(!pc) return; uintptr_t i=(uintptr_t)GetStatic<void*>(pc,"Instance"); if(i) Write<int>(i+Player::Level,l); }
static void M_BulletDmgRow(int row, int dmg) { ForB([row,dmg](uintptr_t b) { if(Read<int>(b+Bullet::Row)==row) Write<int>(b+Bullet::Damage,dmg); }); }
static void M_BulletKillRow(int row) { ForB([row](uintptr_t b) { if(Read<int>(b+Bullet::Row)==row) Write<int>(b+Bullet::PenetrationTimes,9999); }); }
static void M_BulletZombie(bool v) { ForB([v](uintptr_t b) { Write<bool>(b+Bullet::IsZombieBullet,v); }); }
static void M_BulletHit(bool v) { ForB([v](uintptr_t b) { Write<bool>(b+Bullet::Hit,v); }); }
static void M_GridItems() {
    uintptr_t b=GetBoard(); if(!b) return;
    uintptr_t l=Read<uintptr_t>(b+Board::GridItemArray); int c=ListCount(l);
    for(int i=0;i<c;i++) { uintptr_t gi=ListItem(l,i); if(!gi) continue;
        Write<int>(gi+GridItem::ItemType,0);
    }
}
static void M_ClearIceRoads() { uintptr_t b=GetBoard(); if(b) { uintptr_t ir=Read<uintptr_t>(b+Board::IceRoads); if(ir) Write<int>(ir+0x18,0); } }
static void M_ForceWave(int w) { uintptr_t b=GetBoard(); if(b) { Write<int>(b+Board::Wave,w); Write<float>(b+Board::NewZombieWaveCD,0); Write<float>(b+Board::NextZombieWaveCD,0); } }
static void M_MaxCombo(int c) { uintptr_t b=GetBoard(); if(b) { Write<int>(b+Board::Combo,c); Write<int>(b+Board::MaxMatchCount,c); } }
static void M_TotalCoins(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::TotalCoins,c); }
static void M_ZombieHealthUpdater(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieHealthUpdater,v); }
static void M_SpawnNextWave() { uintptr_t b=GetBoard(); if(b) { Write<float>(b+Board::NewZombieWaveCD,0.01f); Write<bool>(b+Board::AllowSummonZombie,true); } }
static void M_NoZombies() { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::TotalZombies,0); }
static void M_MaxZombies() { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::TotalZombies,9999); }
static void M_PlantVision(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::PlantMaxVisionX,v); }
static void M_BoardMaxY(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::BoardMaxY,v); }
static void M_BoardMinY(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::BoardMinY,v); }
static void M_BoardMaxX(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::BoardMaxX,v); }
static void M_BoardMinX(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::BoardMinX,v); }
static void M_ZombieMaxX(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieMaxX,v); }
static void M_ZombieMinX(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::ZombieMinX,v); }
static void M_SolarMax(float v) { uintptr_t b=GetBoard(); if(b) Write<float>(b+Board::SolarMaxTime,v); }
static void M_SceneType(int t) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::SceneType,t); }
static void M_MusicType(int t) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::MusicType,t); }
static void M_StartMove() { uintptr_t b=GetBoard(); if(b) Write<bool>(b+Board::StartMove,true); }
static void M_IZDrops(int c) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::IZDropCount,c); }
static void M_SaveID(int id) { uintptr_t b=GetBoard(); if(b) Write<int>(b+Board::SavedID,id); }
static void M_AllZombieHP(int hp) { ForZ([hp](uintptr_t z) { Write<int>(z+Zombie::Health,hp); Write<int>(z+Zombie::MaxHealth,hp); }); }
static void M_AllZombieSpeed(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::Speed,s); Write<float>(z+Zombie::OriginSpeed,s); }); }
static void M_AllZombieDmg(int d) { ForZ([d](uintptr_t z) { Write<int>(z+Zombie::AttackDamage,d); }); }
static void M_AllPlantAtkCD(float v) { ForP([v](uintptr_t p) { Write<float>(p+Plant::AttackCountDown,v); Write<float>(p+Plant::ProduceCountDown,v); }); }
static void M_AllPlantMaxHP(int h) { ForP([h](uintptr_t p) { Write<int>(p+Plant::MaxHealth,h); Write<int>(p+Plant::Health,h); }); }
static void M_AllPlantDmg(int d) { ForP([d](uintptr_t p) { Write<int>(p+Plant::AttackDamage,d); }); }
static void M_AllPlantInvincible(bool v) { ForP([v](uintptr_t p) { Write<bool>(p+Plant::Invincible,v); }); }
static void M_AllPlantLevel(int l) { ForP([l](uintptr_t p) { Write<int>(p+Plant::Level,l); }); }
static void M_AllPlantKills(int k) { ForP([k](uintptr_t p) { Write<int>(p+Plant::KillCount,k); }); }
static void M_AllPlantShoot(int l) { ForP([l](uintptr_t p) { Write<int>(p+Plant::ShootingLevel,l); }); }
static void M_KillZombieArmor() { ForZ([](uintptr_t z) { Write<int>(z+Zombie::FirstArmorHealth,0); Write<int>(z+Zombie::SecondArmorHealth,0); Write<int>(z+Zombie::UniqueItemType,0); }); }
static void M_FreezeAllZombies() { ForZ([](uintptr_t z) { Write<float>(z+Zombie::FreezeTimer,9999); Write<float>(z+Zombie::Speed,0); }); }
static void M_BurnAllZombies() { ForZ([](uintptr_t z) { ((void(*)(void*,int,bool,int,void*))(Base+RVA::Zombie::Charred))((void*)z,9999,false,12,nullptr); }); }
static void M_SlowAllZombies(float s) { ForZ([s](uintptr_t z) { Write<float>(z+Zombie::ColdSpeed,s); Write<float>(z+Zombie::ColdTimer,9999); }); }
static void M_StopAllZombies() { ForZ([](uintptr_t z) { Write<bool>(z+Zombie::IsStopped,true); Write<float>(z+Zombie::Speed,0); Write<float>(z+Zombie::OriginSpeed,0); }); }
static void M_KillFlag() { ForZ([](uintptr_t z) { if(Read<int>(z+Zombie::ZombieType)==1) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); } }); }
static void M_KillGarg() { ForZ([](uintptr_t z) { int t=Read<int>(z+Zombie::ZombieType); if(t==35||t==36||t==38||t==39||t==43) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); } }); }
static void M_KillBoss() { ForZ([](uintptr_t z) { int t=Read<int>(z+Zombie::ZombieType); if(t==44||t==46) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); } }); }
static void M_ScareAll() { ForZ([](uintptr_t z) { ((void(*)(void*,void*))(Base+RVA::Zombie::Scared))((void*)z,nullptr); }); }
static void M_ReviveAll(int hp) { ForZ([hp](uintptr_t z) { Write<int>(z+Zombie::Health,hp); Write<bool>(z+Zombie::BeforeDying,false); }); }
static void M_HypnoAll() { ForZ([](uintptr_t z) { ((void(*)(void*,int,void*))(Base+RVA::Zombie::SetMindControl))((void*)z,0,nullptr); }); }
static void M_ExplodeAll() { ForZ([](uintptr_t z) { ((void(*)(void*,bool,int,void*))(Base+RVA::Zombie::JalaedExplode))((void*)z,true,9999,nullptr); }); }
static void M_GoldAll() { ForZ([](uintptr_t z) { ((void(*)(void*,void*))(Base+RVA::Zombie::SetGold))((void*)z,nullptr); }); }
static void M_ShrinkAll() { ForZ([](uintptr_t z) { ((void(*)(void*,float,void*))(Base+RVA::Zombie::BeSmall))((void*)z,0.3f,nullptr); }); }
static void M_PoisonAll(float t) { ForZ([t](uintptr_t z) { ((void(*)(void*,float,void*))(Base+RVA::Zombie::SetPoison))((void*)z,t,nullptr); }); }
static void M_KnockAll(float d) { ForZ([d](uintptr_t z) { ((void(*)(void*,float,int,void*))(Base+RVA::Zombie::KnockBack))((void*)z,d,0,nullptr); }); }
static void M_SuperSkillAll() { ForP([](uintptr_t p) { ((bool(*)(void*,void*))(Base+RVA::Plant::SuperSkill))((void*)p,nullptr); }); }
static void M_HealAll() { ForP([](uintptr_t p) { ((void(*)(void*,float,int,void*))(Base+RVA::Plant::Recover))((void*)p,99999,0,nullptr); }); }
static void M_KillAllPlants() { ForP([](uintptr_t p) { ((void(*)(void*,int,void*))(Base+RVA::Plant::Die))((void*)p,0,nullptr); }); }
static void M_UpgradeAll(int l) { ForP([l](uintptr_t p) { ((bool(*)(void*,int,bool,void*))(Base+RVA::Plant::Upgrade))((void*)p,l,true,nullptr); }); }
static void M_ShieldAll(int h) { ForP([h](uintptr_t p) { ((void(*)(void*,int,void*))(Base+RVA::Plant::GetShield))((void*)p,h,nullptr); }); }
static void M_DisableAll() { ForP([](uintptr_t p) { ((void(*)(void*,float,void*))(Base+RVA::Plant::TryBeDisable))((void*)p,9999,nullptr); }); }
static void M_EnableAll() { ForP([](uintptr_t p) { Write<int>(p+Plant::DisableCount,0); ((void(*)(void*,void*))(Base+RVA::Plant::TryBeActive))((void*)p,nullptr); }); }
static void M_CrashAll(int l) { ForP([l](uintptr_t p) { ((void(*)(void*,int,int,void*,void*))(Base+RVA::Plant::Crashed))((void*)p,l,0,nullptr,nullptr); }); }
static void M_FireLineAll() { uintptr_t b=GetBoard(); if(!b) return; int rows=Read<int>(b+Board::RowNum); for(int r=0;r<rows;r++) ((void(*)(void*,int,int,bool,bool,bool,void*,void*))(Base+RVA::Board::CreateFireLine))((void*)b,r,9999,false,false,true,nullptr,nullptr); }
static void M_MowerAllGo() { ForM([](uintptr_t m) { ((void(*)(void*,void*))(Base+RVA::Mower::StartMove))((void*)m,nullptr); }); }
static void M_AbyssFullBuff() { uintptr_t a=GetAbyss(); if(!a) return; Write<float>(a+AbyssManager::Damage,999); Write<float>(a+AbyssManager::AttackSpeed,10); Write<float>(a+AbyssManager::StealHealth,999); Write<float>(a+AbyssManager::StrikeRate,1); Write<float>(a+AbyssManager::StrikeDmg,999); Write<float>(a+AbyssManager::MoreHealth,999); Write<int>(a+AbyssManager::Money,999999); Write<int>(a+AbyssManager::ExtraSun,9999); Write<int>(a+AbyssManager::CardLessCost,100); }
static std::string FmtCards() {
    uintptr_t b=GetBoard(); if(!b) return "No board";
    uintptr_t pool=Read<uintptr_t>(b+Board::SeedPool); if(!pool) return "No seed pool";
    int cnt=ListCount(pool); std::ostringstream ss;
    ss<<"\n  === Cards ("<<cnt<<") ===\n";
    for(int i=0;i<cnt;i++) { uintptr_t c=ListItem(pool,i); if(!c) continue;
        ss<<"  ["<<i<<"] T:"<<Read<int>(c+CardUI::PlantType)<<" Cost:"<<Read<int>(c+CardUI::SeedCost)
          <<" CD:"<<std::fixed<<std::setprecision(0)<<Read<float>(c+CardUI::CD)<<"/"<<Read<float>(c+CardUI::FullCD)
          <<" Uses:"<<Read<int>(c+CardUI::UsedTimes)<<(Read<bool>(c+CardUI::Disabled)?" [OFF]":" [ON]")<<"\n";
    }
    return ss.str();
}
static std::string FmtMowers() {
    uintptr_t b=GetBoard(); if(!b) return "No board";
    uintptr_t l=Read<uintptr_t>(b+Board::MowerArray); if(!l) return "No mowers";
    int cnt=ListCount(l); std::ostringstream ss;
    ss<<"\n  === Mowers ("<<cnt<<") ===\n";
    for(int i=0;i<cnt;i++) { uintptr_t m=ListItem(l,i); if(!m) continue;
        ss<<"  ["<<i<<"] Row:"<<Read<int>(m+Mower::Row)<<" Type:"<<Read<int>(m+Mower::MowerType)
          <<" Spd:"<<std::fixed<<std::setprecision(1)<<Read<float>(m+Mower::Speed)<<(Read<bool>(m+Mower::Started)?" [GO]":" [WAIT]")<<"\n";
    }
    return ss.str();
}
static std::string FmtAbyss() {
    uintptr_t a=GetAbyss(); if(!a) return "No abyss";
    std::ostringstream ss;
    ss<<"\n  === Abyss ===\n"
      <<"  Dmg:"<<std::fixed<<std::setprecision(1)<<Read<float>(a+AbyssManager::Damage)
      <<" Atk:"<<Read<float>(a+AbyssManager::AttackSpeed)<<" Steal:"<<Read<float>(a+AbyssManager::StealHealth)<<"\n"
      <<"  StrikeR:"<<Read<float>(a+AbyssManager::StrikeRate)<<" StrikeD:"<<Read<float>(a+AbyssManager::StrikeDmg)
      <<" HP:"<<Read<float>(a+AbyssManager::MoreHealth)<<"\n"
      <<"  Money:"<<Read<int>(a+AbyssManager::Money)<<" Sun:"<<Read<int>(a+AbyssManager::ExtraSun)
      <<" Cost:"<<Read<int>(a+AbyssManager::CardLessCost)<<"\n"
      <<"  Super:"<<Read<int>(a+AbyssManager::SuperPlantCount)<<" Ulti:"<<Read<int>(a+AbyssManager::UltiPlantCount)
      <<" Max:"<<Read<int>(a+AbyssManager::MaxPlantCount)<<"\n";
    return ss.str();
}
static std::string FmtGameApp() {
    if(!g_gapp) return "No gapp";
    uintptr_t ga=(uintptr_t)GetStatic<void*>(g_gapp,"Instance"); if(!ga) return "No instance";
    std::ostringstream ss;
    ss<<"\n  === GameAPP ===\n"
      <<"  Speed:"<<std::fixed<<std::setprecision(2)<<Read<float>(ga+GameAPP::GameSpeed)
      <<" Diff:"<<Read<int>(ga+GameAPP::Difficulty)<<" Dev:"<<(int)Read<bool>(ga+GameAPP::DeveloperMode)<<"\n"
      <<"  AdvLvl:"<<Read<int>(ga+GameAPP::AdventureLevel)<<" TowerLvl:"<<Read<int>(ga+GameAPP::TowerLevel)
      <<" AbyssLvl:"<<Read<int>(ga+GameAPP::AbyssLevel)<<"\n"
      <<"  GSpeed:"<<Read<float>(ga+GameAPP::GameSpeed)<<" MusicVol:"<<Read<float>(ga+GameAPP::MusicVolume)
      <<" SndVol:"<<Read<float>(ga+GameAPP::SoundVolume)<<"\n";
    return ss.str();
}
static void M_KillAll_Wrapper() { ForZ([](uintptr_t z) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); }); }
static uintptr_t MgrZ_unused(int idx) { return ZAt(idx); }
static uintptr_t MgrP_unused(int idx) { return PAt(idx); }
static const char* ZTypeStr(int t) {
    switch(t) {
    case 0: return "Normal"; case 1: return "Flag"; case 2: return "Cone"; case 3: return "PoleVault";
    case 4: return "Bucket"; case 5: return "Paper"; case 8: return "Door"; case 9: return "Football";
    case 10: return "Jackson"; case 11: return "Duck"; case 14: return "Submarine"; case 16: return "Driver";
    case 17: return "Snorkle"; case 19: return "DolphinRider"; case 20: return "Drown";
    case 24: return "Jackbox"; case 25: return "Balloon"; case 26: return "Kirov";
    case 28: return "Miner"; case 31: return "Catapult"; case 32: return "Pogo"; case 33: return "Ladder";
    case 35: return "Gargantuar"; case 36: return "RedGarg"; case 37: return "Imp"; case 38: return "IronGarg";
    case 39: return "IronRedGarg"; case 43: return "SuperGarg"; case 44: return "Boss"; case 45: return "Bungi";
    case 46: return "Boss2"; case 47: return "Snow"; case 48: return "NewYear"; case 49: return "SnowGun";
    case 50: return "SnowShield"; case 52: return "Portal"; case 53: return "Levitation"; case 54: return "TrainingDummy";
    case 55: return "Ice"; case 56: return "SnowMonster"; case 57: return "SuperSnowMonster";
    case 58: return "Pickaxe"; case 63: return "GoldBungi"; case 65: return "StoneDancer";
    case 68: return "ChickenImp"; case 69: return "Horse"; case 70: return "SuperHorse";
    default: { static char buf[16]; snprintf(buf,sizeof(buf),"Z#%d",t); return buf; }
    }
}
static const char* PTypeStr(int t) {
    switch(t) {
    case 0: return "Peashooter"; case 1: return "Sunflower"; case 2: return "CherryBomb"; case 3: return "WallNut";
    case 4: return "PotatoMine"; case 5: return "Chomper"; case 6: return "Repeater"; case 7: return "PuffShroom";
    case 8: return "SunShroom"; case 9: return "FumeShroom"; case 10: return "GraveBuster"; case 11: return "HypnoShroom";
    case 12: return "ScaredyShroom"; case 13: return "IceShroom"; case 14: return "Doom"; case 15: return "Squash";
    case 16: return "Threepeater"; case 17: return "TangleKelp"; case 18: return "Jalapeno"; case 19: return "Spikeweed";
    case 20: return "Torchwood"; case 21: return "TallNut"; case 22: return "SeaShroom"; case 23: return "Plantern";
    case 24: return "Cactus"; case 25: return "Blover"; case 26: return "SplitPea"; case 27: return "Starfruit";
    case 28: return "Pumpkin"; case 29: return "MagnetShroom"; case 30: return "CabbagePult"; case 31: return "FlowerPot";
    case 32: return "KernelPult"; case 33: return "CoffeBean"; case 34: return "Garlic"; case 35: return "UmbrellaLeaf";
    case 36: return "Marigold"; case 37: return "MelonPult"; case 39: return "Bamboo"; case 229: return "LuckyBlover";
    case 245: return "Imitater"; case 253: return "Wheat"; case 255: return "BigWallNut";
    case 1032: return "GatlingPea"; case 1027: return "TallNut2"; case 1070: return "GloomShroom";
    case 1116: return "WinterMelon"; case 1120: return "CobCannon"; case 1129: return "MachineNut";
    default: { static char buf[16]; snprintf(buf,sizeof(buf),"P#%d",t); return buf; }
    }
}
static std::string MgrZInfo(int idx) {
    uintptr_t z=ZAt(idx); if(!z) return "Not found";
    std::ostringstream ss;
    int type=Read<int>(z+Zombie::ZombieType);
    ss<<"[Z"<<idx<<"] "<<ZTypeStr(type)<<"(#"<<type<<")"
      <<" HP:"<<Read<int>(z+Zombie::Health)<<"/"<<Read<int>(z+Zombie::MaxHealth)
      <<" Spd:"<<std::fixed<<std::setprecision(1)<<Read<float>(z+Zombie::Speed)
      <<" Dmg:"<<Read<int>(z+Zombie::AttackDamage)<<" Row:"<<Read<int>(z+Zombie::ZombieRow)
      <<" A1:"<<Read<int>(z+Zombie::FirstArmorHealth)<<"/"<<Read<int>(z+Zombie::FirstArmorMaxHealth)
      <<" A2:"<<Read<int>(z+Zombie::SecondArmorHealth)<<"/"<<Read<int>(z+Zombie::SecondArmorMaxHealth)
      <<(Read<bool>(z+Zombie::IsMindControlled)?" [HYPNO]":"")
      <<(Read<bool>(z+Zombie::IsGold)?" [GOLD]":"")
      <<(Read<bool>(z+Zombie::IsStopped)?" [STOP]":"")
      <<(Read<bool>(z+Zombie::BeforeDying)?" [DYING]":"");
    return ss.str();
}
static std::string MgrPInfo(int idx) {
    uintptr_t p=PAt(idx); if(!p) return "Not found";
    std::ostringstream ss;
    int type=Read<int>(p+Plant::PlantType);
    ss<<"[P"<<idx<<"] "<<PTypeStr(type)<<"(#"<<type<<")"
      <<" HP:"<<Read<int>(p+Plant::Health)<<"/"<<Read<int>(p+Plant::MaxHealth)
      <<" Dmg:"<<Read<int>(p+Plant::AttackDamage)<<" Lvl:"<<Read<int>(p+Plant::Level)
      <<" ("<<Read<int>(p+Plant::Column)<<","<<Read<int>(p+Plant::Row)<<")"
      <<" Shd:"<<Read<int>(p+Plant::ShieldHealth)<<" Shoot:"<<Read<int>(p+Plant::ShootingLevel)
      <<(Read<bool>(p+Plant::Invincible)?" [GOD]":"")
      <<(Read<bool>(p+Plant::IsGhost)?" [GHOST]":"")
      <<(Read<bool>(p+Plant::Dying)?" [DYING]":"");
    return ss.str();
}
static std::string MgrListZombies(int page) {
    int total=ZCount(); std::ostringstream ss;
    ss<<"\n  === Zombies ("<<total<<") ===\n";
    int start=page*10, end=start+10; if(end>total) end=total;
    for(int i=start;i<end;i++) ss<<"  "<<MgrZInfo(i)<<"\n";
    if(total>end) ss<<"  ... "<<(total-end)<<" more (page "<<(page+1)<<"/"<<((total+9)/10)<<")\n";
    return ss.str();
}
static std::string MgrListPlants(int page) {
    int total=PCount(); std::ostringstream ss;
    ss<<"\n  === Plants ("<<total<<") ===\n";
    int start=page*10, end=start+10; if(end>total) end=total;
    for(int i=start;i<end;i++) ss<<"  "<<MgrPInfo(i)<<"\n";
    if(total>end) ss<<"  ... "<<(total-end)<<" more (page "<<(page+1)<<"/"<<((total+9)/10)<<")\n";
    return ss.str();
}
static void MgrZ_SetHP(int idx, int v) { uintptr_t z=ZAt(idx); if(z) Write<int>(z+Zombie::Health,v); }
static void MgrZ_SetMaxHP(int idx, int v) { uintptr_t z=ZAt(idx); if(z) { Write<int>(z+Zombie::MaxHealth,v); Write<int>(z+Zombie::Health,v); } }
static void MgrZ_SetSpd(int idx, float v) { uintptr_t z=ZAt(idx); if(z) { Write<float>(z+Zombie::Speed,v); Write<float>(z+Zombie::OriginSpeed,v); } }
static void MgrZ_SetDmg(int idx, int v) { uintptr_t z=ZAt(idx); if(z) Write<int>(z+Zombie::AttackDamage,v); }
static void MgrZ_Kill(int idx) { uintptr_t z=ZAt(idx); if(z) { Write<int>(z+Zombie::Health,0); ((void(*)(void*,int,void*))(Base+RVA::Zombie::Die))((void*)z,0,nullptr); } }
static void MgrZ_Hypno(int idx) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,int,void*))(Base+RVA::Zombie::SetMindControl))((void*)z,0,nullptr); }
static void MgrZ_Freeze(int idx, float t) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,float,int,void*))(Base+RVA::Zombie::SetFreeze))((void*)z,t,3,nullptr); }
static void MgrZ_Gold(int idx) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,void*))(Base+RVA::Zombie::SetGold))((void*)z,nullptr); }
static void MgrZ_Shrink(int idx) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,float,void*))(Base+RVA::Zombie::BeSmall))((void*)z,0.3f,nullptr); }
static void MgrZ_Explode(int idx) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,bool,int,void*))(Base+RVA::Zombie::JalaedExplode))((void*)z,true,9999,nullptr); }
static void MgrZ_Revive(int idx, int hp) { uintptr_t z=ZAt(idx); if(z) { Write<int>(z+Zombie::Health,hp); Write<bool>(z+Zombie::BeforeDying,false); } }
static void MgrZ_Stop(int idx) { uintptr_t z=ZAt(idx); if(z) { Write<bool>(z+Zombie::IsStopped,true); Write<float>(z+Zombie::Speed,0); } }
static void MgrZ_Resume(int idx) { uintptr_t z=ZAt(idx); if(z) { Write<bool>(z+Zombie::IsStopped,false); Write<float>(z+Zombie::Speed,Read<float>(z+Zombie::OriginSpeed)); } }
static void MgrZ_SetRow(int idx, int r) { uintptr_t z=ZAt(idx); if(z) Write<int>(z+Zombie::ZombieRow,r); }
static void MgrZ_Poison(int idx, float t) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,float,void*))(Base+RVA::Zombie::SetPoison))((void*)z,t,nullptr); }
static void MgrZ_KnockBack(int idx, float d) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,float,int,void*))(Base+RVA::Zombie::KnockBack))((void*)z,d,0,nullptr); }
static void MgrZ_Scare(int idx) { uintptr_t z=ZAt(idx); if(z) ((void(*)(void*,void*))(Base+RVA::Zombie::Scared))((void*)z,nullptr); }
static void MgrZ_Armor(int idx, int h) { uintptr_t z=ZAt(idx); if(z) { Write<int>(z+Zombie::FirstArmorHealth,h); Write<int>(z+Zombie::FirstArmorMaxHealth,h); } }
static void MgrZ_ExistTime(int idx, float t) { uintptr_t z=ZAt(idx); if(z) Write<float>(z+Zombie::ExistTime,t); }
static void MgrZ_FreezeLevel(int idx, int l) { uintptr_t z=ZAt(idx); if(z) Write<int>(z+Zombie::FreezeLevel,l); }
static void MgrP_SetHP(int idx, int v) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::Health,v); }
static void MgrP_SetMaxHP(int idx, int v) { uintptr_t p=PAt(idx); if(p) { Write<int>(p+Plant::MaxHealth,v); Write<int>(p+Plant::Health,v); } }
static void MgrP_SetDmg(int idx, int v) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::AttackDamage,v); }
static void MgrP_SetSpd(int idx, float v) { uintptr_t p=PAt(idx); if(p) Write<float>(p+Plant::PlantSpeed,v); }
static void MgrP_Kill(int idx) { uintptr_t p=PAt(idx); if(p) ((void(*)(void*,int,void*))(Base+RVA::Plant::Die))((void*)p,0,nullptr); }
static void MgrP_Heal(int idx) { uintptr_t p=PAt(idx); if(p) ((void(*)(void*,float,int,void*))(Base+RVA::Plant::Recover))((void*)p,99999,0,nullptr); }
static void MgrP_MaxLevel(int idx) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::Level,20); }
static void MgrP_SetLevel(int idx, int l) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::Level,l); }
static void MgrP_Super(int idx) { uintptr_t p=PAt(idx); if(p) ((bool(*)(void*,void*))(Base+RVA::Plant::SuperSkill))((void*)p,nullptr); }
static void MgrP_Invincible(int idx, bool v) { uintptr_t p=PAt(idx); if(p) Write<bool>(p+Plant::Invincible,v); }
static void MgrP_Shield(int idx, int h) { uintptr_t p=PAt(idx); if(p) ((void(*)(void*,int,void*))(Base+RVA::Plant::GetShield))((void*)p,h,nullptr); }
static void MgrP_SetRow(int idx, int r) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::Row,r); }
static void MgrP_SetCol(int idx, int c) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::Column,c); }
static void MgrP_ResetCD(int idx) { uintptr_t p=PAt(idx); if(p) { Write<float>(p+Plant::AttackCountDown,0); Write<float>(p+Plant::ProduceCountDown,0); Write<float>(p+Plant::AttributeCountdown,0); } }
static void MgrP_Ghost(int idx, bool v) { uintptr_t p=PAt(idx); if(p) Write<bool>(p+Plant::IsGhost,v); }
static void MgrP_ShootLvl(int idx, int l) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::ShootingLevel,l); }
static void MgrP_Stage(int idx, int s) { uintptr_t p=PAt(idx); if(p) Write<int>(p+Plant::PlantStage,s); }
static void MgrP_MoveBox(int idx, int col, int row) { uintptr_t p=PAt(idx); if(p) ((void(*)(void*,int,int,void*))(Base+RVA::PlantExtra::MoveBox))((void*)p,col,row,nullptr); }
static std::string MgrInfo() {
    std::ostringstream ss;
    ss<<"\n  === Manager Overview ===\n"
      <<"  Zombies: "<<ZCount()<<" | Plants: "<<PCount()<<" | Bullets: "<<BCount()<<"\n";
    uintptr_t b=GetBoard();
    if(b) ss<<"  Wave:"<<Read<int>(b+Board::Wave)<<"/"<<Read<int>(b+Board::MaxWave)
            <<" Sun:"<<Read<int>(b+Board::Sun)<<" Kills:"<<Read<int>(b+Board::KillZombieCount)<<"\n";
    return ss.str();
}
static ToggleState BuildState();
static ResponsePacket Ok(const char* m="");
static ResponsePacket HandleMgr(uint32_t fn, int ip, float fp) {
    switch(fn) {
    case 1: return Ok(MgrInfo().c_str());
    case 2: return Ok(MgrListZombies(ip).c_str());
    case 3: return Ok(MgrListPlants(ip).c_str());
    case 4: return Ok(MgrZInfo(ip).c_str());
    case 5: return Ok(MgrPInfo(ip).c_str());
    case 10: MgrZ_SetHP(ip,(int)fp); return Ok("Z HP set");
    case 11: MgrZ_SetMaxHP(ip,(int)fp); return Ok("Z MaxHP set");
    case 12: MgrZ_SetSpd(ip,fp); return Ok("Z Speed set");
    case 13: MgrZ_SetDmg(ip,(int)fp); return Ok("Z Dmg set");
    case 14: MgrZ_Kill(ip); return Ok("Z killed");
    case 15: MgrZ_Hypno(ip); return Ok("Z hypnotized");
    case 16: MgrZ_Freeze(ip,fp); return Ok("Z frozen");
    case 17: MgrZ_Gold(ip); return Ok("Z gold");
    case 18: MgrZ_Shrink(ip); return Ok("Z shrunk");
    case 19: MgrZ_Explode(ip); return Ok("Z exploded");
    case 20: MgrZ_Revive(ip,(int)fp); return Ok("Z revived");
    case 21: MgrZ_Stop(ip); return Ok("Z stopped");
    case 22: MgrZ_Resume(ip); return Ok("Z resumed");
    case 23: MgrZ_SetRow(ip,(int)fp); return Ok("Z row set");
    case 24: MgrZ_Poison(ip,fp); return Ok("Z poisoned");
    case 25: MgrZ_KnockBack(ip,fp); return Ok("Z knocked");
    case 26: MgrZ_Scare(ip); return Ok("Z scared");
    case 27: MgrZ_Armor(ip,(int)fp); return Ok("Z armor set");
    case 28: MgrZ_ExistTime(ip,fp); return Ok("Z exist time set");
    case 29: MgrZ_FreezeLevel(ip,(int)fp); return Ok("Z freeze lvl set");
    case 30: MgrP_SetHP(ip,(int)fp); return Ok("P HP set");
    case 31: MgrP_SetMaxHP(ip,(int)fp); return Ok("P MaxHP set");
    case 32: MgrP_SetDmg(ip,(int)fp); return Ok("P Dmg set");
    case 33: MgrP_SetSpd(ip,fp); return Ok("P speed set");
    case 34: MgrP_Kill(ip); return Ok("P killed");
    case 35: MgrP_Heal(ip); return Ok("P healed");
    case 36: MgrP_MaxLevel(ip); return Ok("P max level");
    case 37: MgrP_SetLevel(ip,(int)fp); return Ok("P level set");
    case 38: MgrP_Super(ip); return Ok("P super skill");
    case 39: MgrP_Invincible(ip,(bool)(int)fp); return Ok("P invincible set");
    case 40: MgrP_Shield(ip,(int)fp); return Ok("P shield set");
    case 41: MgrP_SetRow(ip,(int)fp); return Ok("P row set");
    case 42: MgrP_SetCol(ip,(int)fp); return Ok("P col set");
    case 43: MgrP_ResetCD(ip); return Ok("P CD reset");
    case 44: MgrP_Ghost(ip,(bool)(int)fp); return Ok("P ghost set");
    case 45: MgrP_ShootLvl(ip,(int)fp); return Ok("P shoot lvl set");
    case 46: MgrP_Stage(ip,(int)fp); return Ok("P stage set");
    case 47: MgrP_MoveBox(ip,(int)fp,(int)fp); return Ok("P moved");
    case 50: M_SpawnZombieRow(ip,(int)fp); return Ok("Z spawned");
    case 51: M_SpawnZombieHypno(ip,(int)fp); return Ok("Hypno Z spawned");
    case 60: M_HypnoAll(); return Ok("All hypno");
    case 61: M_KillAll_Wrapper(); return Ok("All Z killed");
    case 62: M_ReviveAll(ip?ip:100); return Ok("All Z revived");
    case 63: M_AllZombieHP(ip); return Ok("All Z HP set");
    case 64: M_AllZombieSpeed(fp); return Ok("All Z speed set");
    case 65: M_AllZombieDmg(ip); return Ok("All Z dmg set");
    case 66: M_FreezeAllZombies(); return Ok("All Z frozen");
    case 67: M_StopAllZombies(); return Ok("All Z stopped");
    case 68: M_GoldAll(); return Ok("All Z gold");
    case 69: M_ShrinkAll(); return Ok("All Z shrunk");
    case 70: M_AllPlantMaxHP(ip); return Ok("All P MaxHP set");
    case 71: M_AllPlantDmg(ip); return Ok("All P dmg set");
    case 72: M_AllPlantInvincible(true); return Ok("All P invincible");
    case 73: M_AllPlantLevel(ip); return Ok("All P level set");
    case 74: M_SuperSkillAll(); return Ok("All P super");
    case 75: M_HealAll(); return Ok("All P healed");
    case 76: M_KillAllPlants(); return Ok("All P killed");
    case 77: M_ShieldAll(ip); return Ok("All P shielded");
    default: return Ok("Unknown Mgr cmd");
    }
}
static ToggleState BuildState() {
    auto& s=S(); ToggleState t={};
    t.godMode=s.godMode; t.infiniteSun=s.infiniteSun; t.infiniteMoney=s.infiniteMoney;
    t.oneHitKill=s.oneHitKill; t.noCooldown=s.noCooldown; t.freePlanting=s.freePlanting;
    t.instantAttack=s.instantAttack; t.instantProduce=s.instantProduce;
    t.keepShooting=s.keepShooting; t.infiniteShield=s.infiniteShield;
    t.showZombieHP=s.showZombieHP; t.showPlantHP=s.showPlantHP;
    t.sunFalling=s.sunFalling; t.cardSelectable=s.cardSelectable;
    t.zombieSpawn=s.zombieSpawn; t.gameOver=s.gameOver; t.developerMode=s.developerMode;
    t.autoHypnotize=s.autoHypnotize; t.zombieExplodeOnDeath=s.zombieExplodeOnDeath;
    t.instantKillNew=s.instantKillNew; t.ghostPlants=s.ghostPlants;
    t.autoSuperSkill=s.autoSuperSkill; t.autoHeal=s.autoHeal;
    t.infiniteAttackSpeed=s.infiniteAttackSpeed; t.instaKillPlants=s.instaKillPlants;
    t.randomCard=s.randomCard; t.autoPlant=s.autoPlant;
    t.happyRandomCard=s.happyRandomCard; t.cardBank=s.cardBank;
    t.goldHypnoAward=s.goldHypnoAward; t.moreZombiesComing=s.moreZombiesComing;
    t.hammerAvailable=s.hammerAvailable; t.bulletAccelerate=s.bulletAccelerate;
    t.bulletMelon=s.bulletMelon; t.bulletGold=s.bulletGold;
    return t;
}
static ResponsePacket Ok(const char* m) {
    ResponsePacket r={}; r.success=1; r.state=BuildState();
    strncpy_s(r.message,m,RESPONSE_MSG_SIZE-1); return r;
}
static std::string FmtZombie() {
    int c=ZCount(); std::ostringstream ss;
    ss<<"\n  === Zombie Info ("<<c<<") ===\n";
    int lim=c<20?c:20;
    for(int i=0;i<lim;i++) { uintptr_t z=ZAt(i); if(!z) continue;
        ss<<"  ["<<i<<"] T:"<<Read<int>(z+Zombie::ZombieType)<<" HP:"<<Read<int>(z+Zombie::Health)<<"/"<<Read<int>(z+Zombie::MaxHealth)
          <<" R:"<<Read<int>(z+Zombie::ZombieRow)<<" S:"<<std::fixed<<std::setprecision(1)<<Read<float>(z+Zombie::Speed)
          <<" D:"<<Read<int>(z+Zombie::AttackDamage)<<(Read<bool>(z+Zombie::IsMindControlled)?" [H]":"")<<(Read<bool>(z+Zombie::IsGold)?" [G]":"")<<"\n";
    }
    if(c>20) ss<<"  ..."<<(c-20)<<" more\n";
    return ss.str();
}
static std::string FmtPlant() {
    int c=PCount(); std::ostringstream ss;
    ss<<"\n  === Plant Info ("<<c<<") ===\n";
    int lim=c<20?c:20;
    for(int i=0;i<lim;i++) { uintptr_t p=PAt(i); if(!p) continue;
        ss<<"  ["<<i<<"] T:"<<Read<int>(p+Plant::PlantType)<<" HP:"<<Read<int>(p+Plant::Health)<<"/"<<Read<int>(p+Plant::MaxHealth)
          <<" ("<<Read<int>(p+Plant::Column)<<","<<Read<int>(p+Plant::Row)<<") D:"<<Read<int>(p+Plant::AttackDamage)
          <<" L:"<<Read<int>(p+Plant::Level)<<(Read<bool>(p+Plant::Invincible)?" [G]":"")<<"\n";
    }
    if(c>20) ss<<"  ..."<<(c-20)<<" more\n";
    return ss.str();
}
static std::string FmtBoard() {
    uintptr_t b=GetBoard(); if(!b) return "No board";
    std::ostringstream ss;
    ss<<"\n  === Board ===\n"
      <<"  Sun:"<<Read<int>(b+Board::Sun)<<" Money:"<<Read<int>(b+Board::Money)
      <<" Wave:"<<Read<int>(b+Board::Wave)<<"/"<<Read<int>(b+Board::MaxWave)<<"\n"
      <<"  Z:"<<Read<int>(b+Board::TotalZombies)<<" P:"<<Read<int>(b+Board::TotalPlants)
      <<" Kills:"<<Read<int>(b+Board::KillZombieCount)<<" Rows:"<<Read<int>(b+Board::RowNum)
      <<" Cols:"<<Read<int>(b+Board::ColumnNum)<<"\n"
      <<"  Surv:"<<Read<int>(b+Board::CurrentSurvivalRound)<<"/"<<Read<int>(b+Board::SurvivalMaxRound)
      <<" Plants:"<<Read<int>(b+Board::CurrentPlantCount)<<"/"<<Read<int>(b+Board::LimPlantCount)
      <<" Combo:"<<Read<int>(b+Board::Combo)<<"\n";
    return ss.str();
}
static std::string FmtBullet() {
    int c=BCount(); std::ostringstream ss;
    ss<<"\n  === Bullet Info ("<<c<<") ===\n";
    int lim=c<20?c:20;
    for(int i=0;i<lim;i++) { uintptr_t b=BAt(i); if(!b) continue;
        ss<<"  ["<<i<<"] T:"<<Read<int>(b+Bullet::BulletType)<<" D:"<<Read<int>(b+Bullet::Damage)
          <<" P:"<<Read<int>(b+Bullet::PenetrationTimes)<<" R:"<<Read<int>(b+Bullet::Row)
          <<" S:"<<std::fixed<<std::setprecision(1)<<Read<float>(b+Bullet::NormalSpeed)
          <<(Read<bool>(b+Bullet::Accelerate)?" [A]":"")<<"\n";
    }
    if(c>20) ss<<"  ..."<<(c-20)<<" more\n";
    return ss.str();
}
static ResponsePacket HandleZ(uint32_t fn, int ip, float fp) {
    switch(fn) {
    case 1: Z_KillAll(); return Ok("Killed all");
    case 2: Z_Freeze(fp); return Ok("Frozen");
    case 3: Z_Slow(fp); return Ok("Slowed");
    case 4: Z_Hypnotize(); return Ok("Hypnotized");
    case 5: { auto& s=S(); s.oneHitKill=!s.oneHitKill; return Ok("One Hit Kill toggled"); }
    case 6: Z_SetSpeed(fp); return Ok("Speed set");
    case 7: Z_RemoveArmor(); return Ok("Armor removed");
    case 8: Z_Stun(fp); return Ok("Stunned");
    case 9: Z_Poison(fp); return Ok("Poisoned");
    case 10: Z_KnockBack(fp); return Ok("Knocked back");
    case 11: Z_Gold(); return Ok("Gold");
    case 12: Z_Shrink(fp); return Ok("Shrunk");
    case 13: Z_SetHP(ip); return Ok("HP set");
    case 14: Z_SetMaxHP(ip); return Ok("MaxHP set");
    case 15: Z_SetDmg(ip); return Ok("Dmg set");
    case 16: Z_HPMult(fp); return Ok("HP mult set");
    case 17: Z_DmgMult(fp); return Ok("Dmg mult set");
    case 18: Z_SpdMult(fp); return Ok("Spd mult set");
    case 19: Z_ShowHP(); return Ok("Show HP toggled");
    case 20: Z_Stop(); return Ok("Stopped");
    case 21: Z_Resume(); return Ok("Resumed");
    case 22: Z_KillRow(ip); return Ok("Row killed");
    case 23: Z_Explode(); return Ok("Exploded");
    case 24: Z_Charred(); return Ok("Charred");
    case 25: Z_FreezeLevel(ip); return Ok("Freeze lvl set");
    case 26: Z_PoisonLevel(ip); return Ok("Poison lvl set");
    case 27: Z_BaseSpeed(fp); return Ok("Base speed set");
    case 28: Z_ReduceDmg(fp); return Ok("Dmg reduce set");
    case 29: Z_Scare(); return Ok("Scared");
    case 30: return Ok(FmtZombie().c_str());
    case 31: Z_Recover(fp); return Ok("Recovered");
    case 32: Z_SetRow(ip); return Ok("Row set");
    case 33: Z_SetTargetRow(ip); return Ok("Target row set");
    case 34: Z_ColdTimer(fp); return Ok("Cold timer set");
    case 35: Z_PoisonTimer(fp); return Ok("Poison timer set");
    case 36: Z_ButterTimer(fp); return Ok("Butter timer set");
    case 37: Z_GrabTimer(fp); return Ok("Grab timer set");
    case 38: Z_ScaredTimer(fp); return Ok("Scared timer set");
    case 39: Z_ExistTime(fp); return Ok("Exist time set");
    case 40: Z_Armor1(ip); return Ok("Armor1 set");
    case 41: Z_Armor2(ip); return Ok("Armor2 set");
    case 42: Z_MaxArmor(); return Ok("Max armor");
    case 43: Z_AwardLvl(ip); return Ok("Award lvl set");
    case 44: Z_StatusLvl(ip); return Ok("Status lvl set");
    case 45: Z_Water(); return Ok("Water toggled");
    case 46: Z_Split(); return Ok("Split");
    case 47: Z_Unsplit(); return Ok("Unsplit");
    case 48: Z_Blow(); return Ok("Blown");
    case 49: Z_Ember(); return Ok("Embered");
    case 50: Z_Doom(); return Ok("Doomed");
    case 51: Z_Portal(); return Ok("Portaled");
    case 52: Z_Revive(ip); return Ok("Revived");
    case 53: Z_ColdSpd(fp); return Ok("Cold spd set");
    case 54: Z_ClearTimers(); return Ok("Timers cleared");
    case 55: Z_GarlicSpd(fp); return Ok("Garlic spd set");
    case 56: Z_UniqueSpd(fp); return Ok("Unique spd set");
    case 57: Z_HoleSpd(fp); return Ok("Hole spd set");
    case 58: Z_FreezeSpd(fp); return Ok("Freeze spd set");
    case 59: Z_FreezeTime(fp); return Ok("Freeze timer set");
    case 60: Z_DmgAll(ip); return Ok("Damaged all");
    case 61: Z_KillType(ip); return Ok("Type killed");
    case 62: { auto& s=S(); s.autoHypnotize=!s.autoHypnotize; return Ok("Auto Hypno toggled"); }
    case 63: { auto& s=S(); s.zombieExplodeOnDeath=!s.zombieExplodeOnDeath; return Ok("Explode death toggled"); }
    case 64: { auto& s=S(); s.instantKillNew=!s.instantKillNew; return Ok("Instant kill new toggled"); }
    case 65: Z_WaveCD(fp); return Ok("Wave CD set");
    default: return Ok("Unknown");
    }
}
static ResponsePacket HandleP(uint32_t fn, int ip, float fp) {
    switch(fn) {
    case 1: P_God(); return Ok("God Mode toggled");
    case 2: P_SetHP(ip); return Ok("HP set");
    case 3: P_SetMaxHP(ip); return Ok("MaxHP set");
    case 4: P_SetDmg(ip); return Ok("Dmg set");
    case 5: { auto& s=S(); s.instantAttack=!s.instantAttack; return Ok("Instant Atk toggled"); }
    case 6: { auto& s=S(); s.instantProduce=!s.instantProduce; return Ok("Instant Prod toggled"); }
    case 7: P_Heal(); return Ok("Healed");
    case 8: P_KillAll(); return Ok("Killed all");
    case 9: P_MaxLevel(); return Ok("Max level");
    case 10: P_SetLevel(ip); return Ok("Level set");
    case 11: P_Super(); return Ok("Super skill");
    case 12: P_Upgrade(ip); return Ok("Upgraded");
    case 13: P_ShowHP(); return Ok("Show HP toggled");
    case 14: P_AtkBonus(fp); return Ok("Atk bonus set");
    case 15: P_KeepShoot(); return Ok("Keep shoot toggled");
    case 16: P_Def(fp); return Ok("Defence set");
    case 17: P_MoveSpd(fp); return Ok("Move speed set");
    case 18: P_ResetDisable(); return Ok("Disable reset");
    case 19: P_Shield(ip); return Ok("Shield set");
    case 20: P_ShootLvl(ip); return Ok("Shoot lvl set");
    case 21: P_InfShield(); return Ok("Inf Shield toggled");
    case 22: P_Stage(ip); return Ok("Stage set");
    case 23: P_AtkInt(fp); return Ok("Atk interval set");
    case 24: P_ProdInt(fp); return Ok("Prod interval set");
    case 25: P_Disable(); return Ok("Disabled all");
    case 26: P_Enable(); return Ok("Enabled all");
    case 27: P_Kills(ip); return Ok("Kill count set");
    case 28: return Ok(FmtPlant().c_str());
    case 29: P_Bright(fp); return Ok("Brightness set");
    case 30: P_Ghost(); return Ok("Ghost toggled");
    case 31: P_Crash(ip); return Ok("Crashed");
    case 32: P_Wheat(fp); return Ok("Wheat time set");
    case 33: P_AttrCD(fp); return Ok("Attr CD set");
    case 34: P_AttrSpd(fp); return Ok("Attr speed set");
    case 35: P_AttrCnt(ip); return Ok("Attr count set");
    case 36: P_Magnet(ip); return Ok("Magnet set");
    case 37: P_Speed(fp); return Ok("Speed set");
    case 38: P_ProdCD(fp); return Ok("Prod CD set");
    case 39: P_AtkCD(fp); return Ok("Atk CD set");
    case 40: P_Fall(); return Ok("Fall toggled");
    case 41: P_Layer(ip); return Ok("Layer set");
    case 42: P_Status(ip); return Ok("Status set");
    case 43: P_RecoverAll(fp); return Ok("Recovered");
    case 44: P_GetShield(ip); return Ok("Shield granted");
    case 45: P_Search(); return Ok("Searching");
    case 46: P_Rainbow(); return Ok("Rainbow");
    case 47: { auto& s=S(); s.autoSuperSkill=!s.autoSuperSkill; return Ok("Auto Super toggled"); }
    case 48: { auto& s=S(); s.autoHeal=!s.autoHeal; return Ok("Auto Heal toggled"); }
    case 49: { auto& s=S(); s.infiniteAttackSpeed=!s.infiniteAttackSpeed; return Ok("Inf Atk Spd toggled"); }
    case 50: P_WheatType(ip); return Ok("Wheat type set");
    case 51: P_ResetCD(); return Ok("CDs reset");
    case 52: P_MaxShield(); return Ok("Max shield");
    case 53: P_DisableCnt(ip); return Ok("Disable cnt set");
    case 54: P_MaxShootLvl(); return Ok("Max shoot lvl");
    case 55: { auto& s=S(); s.instaKillPlants=!s.instaKillPlants; return Ok("Insta kill toggled"); }
    case 56: P_KillRow(ip); return Ok("Row killed");
    case 57: P_KillCol(ip); return Ok("Col killed");
    case 58: P_DmgMult(fp); return Ok("Dmg mult applied");
    default: return Ok("Unknown");
    }
}
static ResponsePacket HandleM(uint32_t fn, int ip, float fp) {
    switch(fn) {
    case 1: M_Sun(ip); return Ok("Sun set");
    case 2: { auto& s=S(); s.infiniteSun=!s.infiniteSun; return Ok("Inf Sun toggled"); }
    case 3: M_Money(ip); return Ok("Money set");
    case 4: { auto& s=S(); s.infiniteMoney=!s.infiniteMoney; return Ok("Inf Money toggled"); }
    case 5: M_NoCD(); return Ok("No CD toggled");
    case 6: M_Free(); return Ok("Free plant toggled");
    case 7: M_Speed(fp); return Ok("Speed set");
    case 8: M_Dev(); return Ok("Dev mode toggled");
    case 9: M_Diff(ip); return Ok("Diff set");
    case 10: M_Wave(ip); return Ok("Wave set");
    case 11: M_FinalWave(); return Ok("Final wave");
    case 12: M_Clear(); return Ok("Cleared");
    case 13: M_Silver(ip); return Ok("Silver set");
    case 14: M_Gold(ip); return Ok("Gold set");
    case 15: M_Diamond(ip); return Ok("Diamond set");
    case 16: M_Fert(ip); return Ok("Fert set");
    case 17: M_Bug(ip); return Ok("Bug spray set");
    case 18: M_SunFall(); return Ok("Sun fall toggled");
    case 19: M_CardSel(); return Ok("Card sel toggled");
    case 20: M_ZSpawn(); return Ok("Z spawn toggled");
    case 21: M_AdvLvl(ip); return Ok("Adv lvl set");
    case 22: M_AdvCh(ip); return Ok("Adv chapter set");
    case 23: M_Tower(ip); return Ok("Tower set");
    case 24: M_MusVol(fp); return Ok("Music vol set");
    case 25: M_SndVol(fp); return Ok("Sound vol set");
    case 26: M_InstantCD(); return Ok("CDs instant");
    case 27: M_BulDmg(ip); return Ok("Bul dmg set");
    case 28: M_BulPen(ip); return Ok("Bul pen set");
    case 29: M_BulSpd(fp); return Ok("Bul spd set");
    case 30: M_MaxPlant(ip); return Ok("Max plant set");
    case 31: M_NextRound(); return Ok("Next round");
    case 32: M_GameOver(); return Ok("Game over toggled");
    case 33: M_LockDiff(ip); return Ok("Lock diff set");
    case 34: M_Time(fp); return Ok("Time set");
    case 35: M_ExtraSun(ip); return Ok("Extra sun set");
    case 36: M_Points(fp); return Ok("Points set");
    case 37: M_Combo(ip); return Ok("Combo set");
    case 38: M_KillCnt(ip); return Ok("Kill cnt set");
    case 39: M_PlantCnt(ip); return Ok("Plant cnt set");
    case 40: M_EnemyCnt(ip); return Ok("Enemy cnt set");
    case 41: M_ZTotalHP(fp); return Ok("Z total HP set");
    case 42: M_ZCurHP(fp); return Ok("Z cur HP set");
    case 43: M_Rows(ip); return Ok("Rows set");
    case 44: M_Cols(ip); return Ok("Cols set");
    case 45: M_MoreMult(fp); return Ok("Multiplier set");
    case 46: M_MaxWave(ip); return Ok("Max wave set");
    case 47: M_SurvRound(ip); return Ok("Surv round set");
    case 48: M_MaxRound(ip); return Ok("Max round set");
    case 49: M_RedLine(ip); return Ok("Red line set");
    case 50: M_RandCard(); return Ok("Rand card toggled");
    case 51: M_AutoPlant(); return Ok("Auto plant toggled");
    case 52: M_HappyCard(); return Ok("Happy card toggled");
    case 53: M_CardBank(); return Ok("Card bank toggled");
    case 54: M_GoldHypno(); return Ok("Gold hypno toggled");
    case 55: M_MoreZ(); return Ok("More Z toggled");
    case 56: M_WaveCD(fp); return Ok("Wave CD set");
    case 57: M_HoldOn(fp); return Ok("Hold time set");
    case 58: M_Punish(fp); return Ok("Punish set");
    case 59: M_IceDoom(fp); return Ok("Ice doom set");
    case 60: M_SolarCD(fp); return Ok("Solar CD set");
    case 61: M_Light(ip); return Ok("Light added");
    case 62: M_TempLight(fp); return Ok("Temp light");
    case 63: M_MowerGo(); return Ok("Mowers go");
    case 64: M_MowerDie(); return Ok("Mowers dead");
    case 65: M_MowerSpd(fp); return Ok("Mower spd set");
    case 66: M_HamCD(fp); return Ok("Ham CD set");
    case 67: M_HamFull(fp); return Ok("Ham full CD set");
    case 68: M_HamAvail(); return Ok("Ham avail toggled");
    case 69: M_AbsDmg(fp); return Ok("Abyss dmg set");
    case 70: M_AbsAtk(fp); return Ok("Abyss atk set");
    case 71: M_AbsSteal(fp); return Ok("Abyss steal set");
    case 72: M_AbsStrikeR(fp); return Ok("Abyss rate set");
    case 73: M_AbsStrikeD(fp); return Ok("Abyss strike set");
    case 74: M_AbsHP(fp); return Ok("Abyss HP set");
    case 75: M_AbsRecover(ip); return Ok("Abyss recover set");
    case 76: M_AbsGlove(fp); return Ok("Abyss glove set");
    case 77: M_AbsCard(fp); return Ok("Abyss card set");
    case 78: M_AbsHammer(fp); return Ok("Abyss hammer set");
    case 79: M_AbsMoney(ip); return Ok("Abyss money set");
    case 80: M_AbsSun(ip); return Ok("Abyss sun set");
    case 81: M_AbsCost(ip); return Ok("Abyss cost set");
    case 82: M_AbsSuper(ip); return Ok("Abyss super set");
    case 83: M_AbsUlti(ip); return Ok("Abyss ulti set");
    case 84: M_AbsMax(ip); return Ok("Abyss max set");
    case 85: M_CamSpd(fp); return Ok("Cam spd set");
    case 86: M_SpawnWave(fp); return Ok("Spawn wave set");
    case 87: M_SpawnHuge(fp); return Ok("Spawn huge set");
    case 88: M_SpawnNext(fp); return Ok("Spawn next set");
    case 89: M_AbsLvl(ip); return Ok("Abyss lvl set");
    case 90: M_BoardLvl(ip); return Ok("Board lvl set");
    case 91: M_GStat(ip); return Ok("Game status set");
    case 92: M_BType(ip); return Ok("Board type set");
    case 93: M_BulHit(ip); return Ok("Bul hits set");
    case 94: M_BulTrack(fp); return Ok("Bul track set");
    case 95: M_BulAccel(); return Ok("Bul accel toggled");
    case 96: M_BulMelon(); return Ok("Bul melon toggled");
    case 97: M_BulGold(); return Ok("Bul gold toggled");
    case 98: M_BulVy(fp); return Ok("Bul Vy set");
                // lR
    case 99: M_FireLine(ip); return Ok("Fire line");
    case 100: return Ok(FmtBoard().c_str());
    case 101: return Ok(FmtBullet().c_str());
    case 102: M_ClearPlantType(ip); return Ok("Plant type cleared");
    case 103: M_SpawnZombieRow(ip,(int)fp); return Ok("Zombie spawned");
    case 104: M_SpawnZombieHypno(ip,(int)fp); return Ok("Hypno zombie");
    case 105: M_UnlockCard(ip); return Ok("Card unlocked");
    case 106: M_UnlockAllCards(); return Ok("All cards unlocked");
    case 107: M_CardCD(fp); return Ok("Card CD set");
    case 108: M_CardCost(ip); return Ok("Card cost set");
    case 109: M_CardMaxDurability(ip); return Ok("Card durability set");
    case 110: M_CardFullCD(); return Ok("Cards full CD cleared");
    case 111: M_SelectAllCards(); return Ok("All cards selected");
    case 112: M_CardUsedTimes(ip); return Ok("Used times set");
    case 113: M_EnableAllCards(); return Ok("All cards enabled");
    case 114: Z_JalaedAll(); return Ok("All Z jalaed");
    case 115: Z_EmberAll(); return Ok("All Z embered");
    case 116: Z_PortalAll(fp); return Ok("All Z portaled");
    case 117: Z_GrapAll(fp); return Ok("All Z grappled");
    case 118: Z_ChangeRow((int)fp,fp); return Ok("Z row changed");
    case 119: Z_FireFly(); return Ok("Z fireflied");
    case 120: P_MoveBox(ip,(int)fp); return Ok("Plants moved");
    case 121: P_AdjustDmgMult(fp); return Ok("Plant dmg adj");
    case 122: M_ZombieExplodePos(fp,fp); return Ok("Explosion at pos");
    case 123: M_CameraFollow((bool)ip); return Ok("Camera follow set");
    case 124: M_StartNextRound(); return Ok("Next round started");
    case 125: M_TravelNextRound(); return Ok("Travelled next round");
    case 126: M_SetDoom(); return Ok("Doom set");
    case 127: M_DrawCardUp(ip); return Ok("DrawCard up set");
    case 128: M_DrawCardPullCount(ip); return Ok("Pull count set");
    case 129: M_DrawCardLastUlti((bool)ip); return Ok("Last ulti set");
    case 130: M_MouseCol(ip); return Ok("Mouse col set");
    case 131: M_MouseRow(ip); return Ok("Mouse row set");
    case 132: M_PlayerSpd(fp); return Ok("Player spd set");
    case 133: M_PlayerHP(ip); return Ok("Player HP set");
    case 134: M_PlayerDmg(ip); return Ok("Player dmg set");
    case 135: M_PlayerDef(ip); return Ok("Player def set");
    case 136: M_PlayerLvl(ip); return Ok("Player lvl set");
    case 137: M_BulletDmgRow(ip,(int)fp); return Ok("Row bul dmg set");
    case 138: M_BulletKillRow(ip); return Ok("Row bul kill");
    case 139: M_BulletZombie((bool)ip); return Ok("Bul zombie flag");
    case 140: M_BulletHit((bool)ip); return Ok("Bul hit set");
    case 141: M_GridItems(); return Ok("Grid items cleared");
    case 142: M_ClearIceRoads(); return Ok("Ice roads cleared");
    case 143: M_ForceWave(ip); return Ok("Wave forced");
    case 144: M_MaxCombo(ip); return Ok("Combo maxed");
    case 145: M_TotalCoins(ip); return Ok("Coins set");
    case 146: M_ZombieHealthUpdater(fp); return Ok("Z health updater set");
    case 147: M_SpawnNextWave(); return Ok("Wave spawned");
    case 148: M_NoZombies(); return Ok("Zombies cleared");
    case 149: M_MaxZombies(); return Ok("Max zombies");
    case 150: M_PlantVision(fp); return Ok("Plant vision set");
    case 151: M_BoardMaxY(fp); return Ok("Board maxY set");
    case 152: M_BoardMinY(fp); return Ok("Board minY set");
    case 153: M_BoardMaxX(fp); return Ok("Board maxX set");
    case 154: M_BoardMinX(fp); return Ok("Board minX set");
    case 155: M_ZombieMaxX(fp); return Ok("Z maxX set");
    case 156: M_ZombieMinX(fp); return Ok("Z minX set");
    case 157: M_SolarMax(fp); return Ok("Solar max set");
    case 158: M_SceneType(ip); return Ok("Scene type set");
    case 159: M_MusicType(ip); return Ok("Music type set");
    case 160: M_StartMove(); return Ok("Start move");
    case 161: M_IZDrops(ip); return Ok("IZ drops set");
    case 162: M_SaveID(ip); return Ok("Save ID set");
    case 163: M_AllZombieHP(ip); return Ok("All Z HP set");
    case 164: M_AllZombieSpeed(fp); return Ok("All Z spd set");
    case 165: M_AllZombieDmg(ip); return Ok("All Z dmg set");
    case 166: M_AllPlantAtkCD(fp); return Ok("All P atkCD set");
    case 167: M_AllPlantMaxHP(ip); return Ok("All P MaxHP set");
    case 168: M_AllPlantDmg(ip); return Ok("All P dmg set");
    case 169: M_AllPlantInvincible((bool)ip); return Ok("All P invincible");
    case 170: M_AllPlantLevel(ip); return Ok("All P level set");
    case 171: M_AllPlantKills(ip); return Ok("All P kills set");
    case 172: M_AllPlantShoot(ip); return Ok("All P shoot set");
    case 173: M_KillZombieArmor(); return Ok("Z armor killed");
    case 174: M_FreezeAllZombies(); return Ok("All Z frozen");
    case 175: M_BurnAllZombies(); return Ok("All Z burned");
    case 176: M_SlowAllZombies(fp); return Ok("All Z slowed");
    case 177: M_StopAllZombies(); return Ok("All Z stopped");
    case 178: M_KillFlag(); return Ok("Flags killed");
    case 179: M_KillGarg(); return Ok("Gargantuars killed");
    case 180: M_KillBoss(); return Ok("Boss killed");
    case 181: M_ScareAll(); return Ok("All Z scared");
    case 182: M_ReviveAll(ip?ip:100); return Ok("All Z revived");
    case 183: M_HypnoAll(); return Ok("All Z hypno");
    case 184: M_ExplodeAll(); return Ok("All Z explode");
    case 185: M_GoldAll(); return Ok("All Z gold");
    case 186: M_ShrinkAll(); return Ok("All Z shrunk");
    case 187: M_PoisonAll(fp); return Ok("All Z poisoned");
    case 188: M_KnockAll(fp); return Ok("All Z knocked");
    case 189: M_SuperSkillAll(); return Ok("All P super");
    case 190: M_HealAll(); return Ok("All P healed");
    case 191: M_KillAllPlants(); return Ok("All P killed");
    case 192: M_UpgradeAll(ip); return Ok("All P upgraded");
    case 193: M_ShieldAll(ip); return Ok("All P shielded");
    case 194: M_DisableAll(); return Ok("All P disabled");
    case 195: M_EnableAll(); return Ok("All P enabled");
    case 196: M_CrashAll(ip); return Ok("All P crashed");
    case 197: M_FireLineAll(); return Ok("Fire on all rows");
    case 198: M_MowerAllGo(); return Ok("All mowers go");
    case 199: M_AbyssFullBuff(); return Ok("Abyss max buff");
    case 200: return Ok(FmtCards().c_str());
    case 201: return Ok(FmtMowers().c_str());
    case 202: return Ok(FmtAbyss().c_str());
    case 203: return Ok(FmtGameApp().c_str());
    default: return Ok("Unknown");
    }
}
static ResponsePacket Execute(const CommandPacket& cmd) {
    switch((CommandTab)cmd.tab) {
    case TAB_ZOMBIE: return HandleZ(cmd.function,cmd.intParam,cmd.floatParam);
    case TAB_PLANT: return HandleP(cmd.function,cmd.intParam,cmd.floatParam);
    case TAB_MISC: return HandleM(cmd.function,cmd.intParam,cmd.floatParam);
    case TAB_MANAGER: return HandleMgr(cmd.function,cmd.intParam,cmd.floatParam);
    case TAB_SYSTEM:
        switch((SystemCmd)cmd.function) {
        case SYS_GET_STATE: return Ok("");
        case SYS_PING: return Ok("pong");
        case SYS_EXIT: return Ok("bye");
        default: return Ok("Unknown sys");
        }
    default: return Ok("Unknown tab");
    }
}
static std::atomic<bool> g_run{true};
static void PipeServer() {
    while(g_run) {
        HANDLE hp = CreateNamedPipeW(PIPE_NAME,PIPE_ACCESS_DUPLEX,
            PIPE_TYPE_MESSAGE|PIPE_READMODE_MESSAGE|PIPE_WAIT,1,
            sizeof(ResponsePacket),sizeof(CommandPacket),0,nullptr);
        if(hp==INVALID_HANDLE_VALUE) { Sleep(1000); continue; }
        BOOL conn = ConnectNamedPipe(hp,nullptr) ? TRUE : (GetLastError()==ERROR_PIPE_CONNECTED);
        if(conn) {
            while(g_run) {
                CommandPacket cmd={}; DWORD br=0;
                if(!ReadFile(hp,&cmd,sizeof(cmd),&br,nullptr)||br!=sizeof(cmd)) break;
                if(cmd.tab==TAB_SYSTEM&&cmd.function==SYS_EXIT) {
                    auto r=Execute(cmd); DWORD bw=0;
                    WriteFile(hp,&r,sizeof(r),&bw,nullptr); FlushFileBuffers(hp); break;
                }
                auto r=Execute(cmd); DWORD bw=0;
                if(!WriteFile(hp,&r,sizeof(r),&bw,nullptr)) break;
                FlushFileBuffers(hp);
            }
        }
        DisconnectNamedPipe(hp); CloseHandle(hp);
    }
}
static void UpdateLoop() {
    while(true) {
        Sleep(100);
        auto& s=S(); uintptr_t b=GetBoard();
        if(s.infiniteSun&&b) Write<int>(b+Board::Sun,999999);
        if(s.infiniteMoney) SetStatic<long long>(g_gapp,"theMoneyCount",999999999LL);
        if(s.oneHitKill) ForZ([](uintptr_t z) { if(Read<int>(z+Zombie::Health)>1) Write<int>(z+Zombie::Health,1); Write<int>(z+Zombie::FirstArmorHealth,0); Write<int>(z+Zombie::SecondArmorHealth,0); });
        if(s.godMode) ForP([](uintptr_t p) { Write<bool>(p+Plant::Invincible,true); Write<int>(p+Plant::Health,Read<int>(p+Plant::MaxHealth)); });
        if(s.noCooldown&&b) Write<bool>(b+Board::FreeCD,true);
        if(s.freePlanting&&b) Write<bool>(b+Board::FreeSet,true);
        if(s.instantAttack) ForP([](uintptr_t p) { Write<float>(p+Plant::AttackCountDown,0); });
        if(s.instantProduce) ForP([](uintptr_t p) { Write<float>(p+Plant::ProduceCountDown,0); });
        if(s.keepShooting) ForP([](uintptr_t p) { Write<bool>(p+Plant::KeepShooting,true); });
        if(s.infiniteShield) ForP([](uintptr_t p) { Write<int>(p+Plant::ShieldHealth,99999); });
        if(s.autoHypnotize) ForZ([](uintptr_t z) { if(!Read<bool>(z+Zombie::IsMindControlled)) ((void(*)(void*,int,void*))(Base+RVA::Zombie::SetMindControl))((void*)z,0,nullptr); });
        if(s.zombieExplodeOnDeath) ForZ([](uintptr_t z) { if(Read<int>(z+Zombie::Health)<=0) Write<bool>(z+Zombie::IsJalaed,true); });
        if(s.instantKillNew) ForZ([](uintptr_t z) { if(Read<float>(z+Zombie::ExistTime)<1.f) Write<int>(z+Zombie::Health,0); });
        if(s.ghostPlants) ForP([](uintptr_t p) { Write<bool>(p+Plant::IsGhost,true); });
        if(s.autoSuperSkill) ForP([](uintptr_t p) { ((bool(*)(void*,void*))(Base+RVA::Plant::SuperSkill))((void*)p,nullptr); });
        if(s.autoHeal) ForP([](uintptr_t p) { int h=Read<int>(p+Plant::Health),m=Read<int>(p+Plant::MaxHealth); if(h<m) Write<int>(p+Plant::Health,m); });
        if(s.infiniteAttackSpeed) ForP([](uintptr_t p) { Write<float>(p+Plant::AttackCountDown,0); Write<float>(p+Plant::AttackSpeedAdder,100); });
        if(s.instaKillPlants) ForP([](uintptr_t p) { if(Read<int>(p+Plant::AttackDamage)<99999) Write<int>(p+Plant::AttackDamage,99999); });
    }
}
static DWORD WINAPI MainThread(LPVOID hMod) {
    int w=0;
    while(!GetModuleHandleA("GameAssembly.dll")) { Sleep(500); if(++w>60) { FreeLibraryAndExitThread((HMODULE)hMod,0); return 0; } }
    Sleep(2000);
    if(!GameInit()) { FreeLibraryAndExitThread((HMODULE)hMod,0); return 0; }
    std::thread(UpdateLoop).detach();
    PipeServer();
    FreeLibraryAndExitThread((HMODULE)hMod,0);
    return 0;
}
BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if(reason==DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hMod);
        HANDLE h=CreateThread(nullptr,0,MainThread,hMod,0,nullptr);
        if(h) CloseHandle(h);
    }
    return TRUE;
}
