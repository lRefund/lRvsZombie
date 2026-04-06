#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <sstream>
#include "offsets.h"
#define RST "\033[0m"
#define C1 "\033[38;2;255;50;50m"
#define C2 "\033[38;2;180;20;20m"
#define C3 "\033[38;2;255;140;50m"
#define C4 "\033[38;2;100;30;30m"
#define C5 "\033[38;2;230;70;50m"
#define C6 "\033[38;2;200;200;200m"
#define C7 "\033[38;2;50;230;50m"
#define C8 "\033[38;2;160;30;30m"
#define C9 "\033[38;2;255;255;255m"
#define CA "\033[38;2;255;200;80m"
#define CB "\033[38;2;140;10;10m"
#define CC "\033[38;2;255;60;60m"
inline void Pr(int n,const char*l){printf(C6 "  [%3d] %s" RST "\n",n,l);}
inline void Pv(int n,const char*l,const char*h){printf(C6 "  [%3d] %s " C4 "(%s)" RST "\n",n,l,h);}
inline void Pt(int n,const char*l,bool v){printf(C6 "  [%3d] %s %s" RST "\n",n,l,v? C7 "[ON]": C8 "[OFF]");}
inline void Ph(const char*t){printf(C5 "  --- %s ---" RST "\n",t);}
static DWORD FindProcess(const wchar_t*name){
    HANDLE snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(snap==INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W pe={}; pe.dwSize=sizeof(pe); DWORD pid=0;
    if(Process32FirstW(snap,&pe)) do {
        if(_wcsicmp(pe.szExeFile,name)==0){pid=pe.th32ProcessID;break;}
    } while(Process32NextW(snap,&pe));
    CloseHandle(snap); return pid;
}
static bool InjectDll(DWORD pid,const wchar_t*dllPath){
    HANDLE hp=OpenProcess(PROCESS_ALL_ACCESS,FALSE,pid);
    if(!hp) return false;
    size_t sz=(wcslen(dllPath)+1)*sizeof(wchar_t);
    void*mem=VirtualAllocEx(hp,nullptr,sz,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
    if(!mem){CloseHandle(hp);return false;}
    WriteProcessMemory(hp,mem,dllPath,sz,nullptr);
    HANDLE ht=CreateRemoteThread(hp,nullptr,0,
        (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"LoadLibraryW"),
        mem,0,nullptr);
    if(!ht){VirtualFreeEx(hp,mem,0,MEM_RELEASE);CloseHandle(hp);return false;}
    WaitForSingleObject(ht,10000);
    VirtualFreeEx(hp,mem,0,MEM_RELEASE);
    CloseHandle(ht); CloseHandle(hp); return true;
}
static bool ProcessHasModule(DWORD pid, const wchar_t*mod){
    HANDLE snap=CreateToolhelp32Snapshot(TH32CS_SNAPMODULE|TH32CS_SNAPMODULE32,pid);
    if(snap==INVALID_HANDLE_VALUE) return false;
    MODULEENTRY32W me={}; me.dwSize=sizeof(me); bool found=false;
    if(Module32FirstW(snap,&me)) do {
        if(_wcsicmp(me.szModule,mod)==0){found=true;break;}
    } while(Module32NextW(snap,&me));
    CloseHandle(snap); return found;
}
static std::wstring GetDllPath(){
    wchar_t buf[MAX_PATH]={};
    GetModuleFileNameW(nullptr,buf,MAX_PATH);
    std::wstring p(buf);
    auto pos=p.find_last_of(L'\\');
    if(pos!=std::wstring::npos) p=p.substr(0,pos+1);
    p+=L"lRvsZombie.dll";
    return p;
}
class PipeClient {
    HANDLE h=INVALID_HANDLE_VALUE;
public:
    bool Connect() {
        h=CreateFileW(PIPE_NAME,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,0,nullptr);
        if(h==INVALID_HANDLE_VALUE) return false;
        DWORD m=PIPE_READMODE_MESSAGE;
        SetNamedPipeHandleState(h,&m,nullptr,nullptr);
        return true;
    }
    void Close(){if(h!=INVALID_HANDLE_VALUE){CloseHandle(h);h=INVALID_HANDLE_VALUE;}}
    ResponsePacket Send(const CommandPacket&c){
        ResponsePacket r={}; if(h==INVALID_HANDLE_VALUE) return r;
        DWORD bw=0,br=0;
        if(!WriteFile(h,&c,sizeof(c),&bw,nullptr)) return r;
        ReadFile(h,&r,sizeof(r),&br,nullptr); return r;
    }
    ToggleState State(){CommandPacket c={TAB_SYSTEM,SYS_GET_STATE,0,0};return Send(c).state;}
};
static int tab=0;
static void DrawZ(const ToggleState&s){
    Ph("Combat");
    Pr(1,"Kill All"); Pv(2,"Freeze","sec"); Pv(3,"Slow","sec"); Pr(4,"Hypnotize");
    Pt(5,"One Hit Kill",s.oneHitKill); Pr(7,"Remove Armor");
    Pv(8,"Stun","sec"); Pv(9,"Poison","sec"); Pv(10,"Knock Back","dist");
    Pr(23,"Explode"); Pr(24,"Char"); Pr(29,"Scare");
    Pv(60,"Damage All","dmg"); Pv(61,"Kill Type","type"); Pv(22,"Kill Row","row");
    Ph("Stats");
    Pv(6,"Set Speed","f"); Pv(13,"Set HP","hp"); Pv(14,"Set Max HP","hp");
    Pv(15,"Set Damage","dmg"); Pv(16,"HP Multiplier","x"); Pv(17,"Dmg Multiplier","x");
    Pv(18,"Speed Multiplier","x"); Pv(27,"Base Speed","f"); Pv(28,"Reduce Damage","f");
    Ph("Armor");
    Pv(40,"Armor1 HP","hp"); Pv(41,"Armor2 HP","hp"); Pr(42,"Max Armor");
    Ph("Status");
    Pt(19,"Show HP",s.showZombieHP); Pr(20,"Stop All"); Pr(21,"Resume");
    Pr(11,"Gold All"); Pv(12,"Shrink","scale");
    Pv(25,"Freeze Level","lvl"); Pv(26,"Poison Level","lvl");
    Pv(43,"Award Level","lvl"); Pv(44,"Status Level","lvl");
    Pr(45,"Toggle Water"); Pr(46,"Split"); Pr(47,"Unsplit");
    Pr(48,"Blow"); Pr(49,"Ember"); Pr(50,"Doom"); Pr(51,"Portal");
    Pv(52,"Revive","hp"); Pv(31,"Recover","amt");
    Ph("Timers");
    Pv(34,"Cold Timer","sec"); Pv(35,"Poison Timer","sec"); Pv(36,"Butter Timer","sec");
    Pv(37,"Grab Timer","sec"); Pv(38,"Scared Timer","sec"); Pv(39,"Exist Time","sec");
    Pr(54,"Clear Timers"); Pv(59,"Freeze Timer","sec");
    Ph("Speed");
    Pv(53,"Cold Speed","f"); Pv(55,"Garlic Speed","f"); Pv(56,"Unique Speed","f");
    Pv(57,"Hole Speed","f"); Pv(58,"Freeze Speed","f");
    Ph("Position");
    Pv(32,"Set Row","row"); Pv(33,"Target Row","row");
    Ph("Auto");
    Pt(62,"Auto Hypnotize",s.autoHypnotize);
    Pt(63,"Explode on Death",s.zombieExplodeOnDeath);
    Pt(64,"Instant Kill New",s.instantKillNew);
    Ph("Wave"); Pv(65,"Wave CD","sec");
    Ph("Info"); Pr(30,"Get Info");
}
static void DrawP(const ToggleState&s){
    Ph("Combat");
    Pt(1,"God Mode",s.godMode); Pv(2,"Set HP","hp"); Pv(3,"Set Max HP","hp");
    Pv(4,"Set Damage","dmg"); Pt(5,"Instant Attack",s.instantAttack);
    Pt(6,"Instant Produce",s.instantProduce); Pr(7,"Heal All"); Pr(8,"Kill All");
    Ph("Level");
    Pr(9,"Max Level"); Pv(10,"Set Level","lvl"); Pr(11,"Super Skill"); Pv(12,"Upgrade","lvl");
    Ph("Display");
    Pt(13,"Show HP",s.showPlantHP); Pv(29,"Brightness","f"); Pr(46,"Rainbow");
    Ph("Attack");
    Pt(15,"Keep Shooting",s.keepShooting); Pv(14,"Attack Bonus","f");
    Pv(16,"Defence","f"); Pv(17,"Move Speed","f"); Pv(20,"Shoot Level","lvl");
    Pv(23,"Attack Interval","sec"); Pv(24,"Produce Interval","sec");
    Pv(39,"Attack CD","sec"); Pv(38,"Produce CD","sec");
    Ph("Shield");
    Pv(19,"Shield HP","hp"); Pt(21,"Infinite Shield",s.infiniteShield);
    Pr(52,"Max Shield"); Pv(44,"Grant Shield","hp");
    Ph("Status");
    Pr(18,"Reset Disable"); Pv(22,"Set Stage","n"); Pr(25,"Disable All");
    Pr(26,"Enable All"); Pt(30,"Ghost Mode",s.ghostPlants);
    Pv(31,"Crash","lvl"); Pr(40,"Toggle Fall"); Pv(42,"Set Status","n");
    Ph("Special");
    Pv(27,"Kill Count","n"); Pv(32,"Wheat Time","sec"); Pv(33,"Attribute CD","sec");
    Pv(34,"Attribute Speed","f"); Pv(35,"Attribute Count","n"); Pv(36,"Magnet Count","n");
    Pv(37,"Plant Speed","f"); Pv(41,"Base Layer","n"); Pr(45,"Search Target");
    Pv(50,"Wheat Type","type");
    Ph("Auto");
    Pt(47,"Auto Super Skill",s.autoSuperSkill); Pt(48,"Auto Heal",s.autoHeal);
    Pt(49,"Inf Attack Speed",s.infiniteAttackSpeed); Pt(55,"Insta Kill",s.instaKillPlants);
    Ph("Mass");
    Pv(43,"Recover All","amt"); Pr(51,"Reset Cooldowns"); Pv(53,"Disable Count","n");
    Pr(54,"Max Shoot Level"); Pv(56,"Kill Row","row"); Pv(57,"Kill Column","col");
    Pv(58,"Dmg Multiplier","x"); Pr(52,"Max Shield");
    Ph("Info"); Pr(28,"Get Info");
}
static void DrawM(const ToggleState&s){
    Ph("Resources");
    Pv(1,"Set Sun","n"); Pt(2,"Infinite Sun",s.infiniteSun);
    Pv(3,"Set Money","n"); Pt(4,"Infinite Money",s.infiniteMoney);
    Pv(13,"Silver Coins","n"); Pv(14,"Gold Coins","n"); Pv(15,"Diamonds","n");
    Pv(16,"Fertilizer","n"); Pv(17,"Bug Spray","n"); Pv(35,"Extra Sun","n");
    Ph("Game");
    Pt(5,"No Cooldown",s.noCooldown); Pt(6,"Free Planting",s.freePlanting);
    Pv(7,"Game Speed","x"); Pt(8,"Developer Mode",s.developerMode);
    Pv(9,"Difficulty","n"); Pv(10,"Set Wave","n"); Pr(11,"Final Wave");
    Pr(12,"Clear Board"); Pr(31,"Next Round"); Pt(32,"Game Over",s.gameOver);
    Pv(33,"Lock Difficulty","n"); Pv(34,"Set Time","sec"); Pr(26,"Instant Cooldowns");
    Ph("Board");
    Pv(36,"Points","f"); Pv(37,"Combo","n"); Pv(38,"Kill Count","n");
    Pv(39,"Plant Count","n"); Pv(40,"Enemy Count","n"); Pv(41,"Z Total HP","f");
    Pv(42,"Z Current HP","f"); Pv(43,"Rows","n"); Pv(44,"Columns","n");
    Pv(45,"More Multiplier","x"); Pv(46,"Max Wave","n"); Pv(47,"Survival Round","n");
    Pv(48,"Max Round","n"); Pv(49,"Red Line","col");
    Ph("Spawn");
    Pt(18,"Sun Falling",s.sunFalling); Pt(19,"Card Selectable",s.cardSelectable);
    Pt(20,"Zombie Spawn",s.zombieSpawn); Pt(50,"Random Card",s.randomCard);
    Pt(51,"Auto Plant",s.autoPlant); Pt(52,"Happy Card",s.happyRandomCard);
    Pt(53,"Card Bank",s.cardBank); Pt(54,"Gold Hypno",s.goldHypnoAward);
    Pt(55,"More Zombies",s.moreZombiesComing);
    Pv(56,"Wave CD","sec"); Pv(57,"Hold Time","sec"); Pv(58,"Punish Time","sec");
    Pv(59,"Ice Doom","sec"); Pv(60,"Solar CD","sec");
    Ph("Audio");
    Pv(24,"Music Volume","0-1"); Pv(25,"Sound Volume","0-1");
    Ph("Progress");
    Pv(21,"Adventure Level","n"); Pv(22,"Adventure Chapter","n");
    Pv(23,"Tower Level","n"); Pv(89,"Abyss Level","n"); Pv(90,"Board Level","n");
    Pv(91,"Game Status","n"); Pv(92,"Board Type","n");
    Ph("Bullet");
    Pv(27,"Bullet Damage","n"); Pv(28,"Bullet Penetration","n"); Pv(29,"Bullet Speed","f");
    Pv(30,"Max Plants","n"); Pv(93,"Bullet Hits","n"); Pv(94,"Bullet Track","f");
    Pt(95,"Bullet Accelerate",s.bulletAccelerate); Pt(96,"Bullet Melon",s.bulletMelon);
    Pt(97,"Bullet Gold",s.bulletGold); Pv(98,"Bullet Vy","f");
    Ph("Mower");
    Pr(63,"Mowers Go"); Pr(64,"Mowers Die"); Pv(65,"Mower Speed","f");
    Ph("Hammer");
    Pv(66,"Hammer CD","sec"); Pv(67,"Hammer Full CD","sec");
    Pt(68,"Hammer Available",s.hammerAvailable);
    Ph("Light");
    Pv(61,"Add Light","lvl"); Pv(62,"Temp Light","sec");
    Ph("Abyss");
    Pv(69,"Abyss Damage","f"); Pv(70,"Abyss Attack","f"); Pv(71,"Abyss Steal","f");
    Pv(72,"Abyss Strike Rate","f"); Pv(73,"Abyss Strike Dmg","f"); Pv(74,"Abyss HP","f");
    Pv(75,"Abyss Recover","n"); Pv(76,"Abyss Glove","f"); Pv(77,"Abyss Card","f");
    Pv(78,"Abyss Hammer","f"); Pv(79,"Abyss Money","n"); Pv(80,"Abyss Sun","n");
    Pv(81,"Abyss Cost","n"); Pv(82,"Abyss Super","n"); Pv(83,"Abyss Ulti","n");
    Pv(84,"Abyss Max","n");
    Ph("Extended Misc");
    Pv(103,"Spawn Zombie","row type"); Pv(104,"Spawn Hypno Z","row type");
    Pv(105,"Unlock Card","plantType"); Pr(106,"Unlock All Cards"); Pv(107,"Card CD","sec");
    Pv(108,"Card Cost","n"); Pv(109,"Card Durability","n"); Pr(110,"Clear Card CDs");
    Pr(113,"Enable All Cards"); Pr(114,"Jalaed All Z"); Pr(115,"Ember All Z");
    Pr(119,"FireFly All Z"); Pr(124,"Start Next Round"); Pr(126,"Set Doom");
    Pv(132,"Player Speed","f"); Pv(133,"Player HP","n"); Pv(134,"Player Dmg","n");
    Pr(141,"Clear Grid"); Pr(142,"Clear Ice Roads"); Pv(143,"Force Wave","n");
    Pv(147,"Spawn Next Wave","n"); Pr(178,"Kill Flags"); Pr(179,"Kill Gargantuars");
    Pr(180,"Kill Boss"); Pr(181,"Scare All Z"); Pv(182,"Revive All Z","hp");
    Pr(183,"Hypno All Z"); Pr(184,"Explode All Z"); Pr(185,"Gold All Z"); Pr(186,"Shrink All Z");
    Pv(192,"Upgrade All P","lvl"); Pv(193,"Shield All P","hp"); Pr(194,"Disable All P");
    Pr(195,"Enable All P"); Pr(197,"Fire All Rows"); Pr(198,"Mowers Go"); Pr(199,"Abyss Max");
    Ph("Spawn CD");
    Pv(86,"Spawn Wave","sec"); Pv(87,"Spawn Huge","sec"); Pv(88,"Spawn Next","sec");
    Ph("Camera"); Pv(85,"Camera Speed","f");
    Ph("Fire"); Pv(99,"Fire Line","row");
    Ph("Info"); Pr(100,"Board Info"); Pr(101,"Bullet Info"); Pr(200,"Cards Info"); Pr(201,"Mowers Info"); Pr(202,"Abyss Info"); Pr(203,"GameApp Info");
}
static void DrawMgr(){
    Ph("Overview");
    Pr(1,"Overview (counts+wave)");
    Ph("Zombie List (ip=page)");
    Pv(2,"List Zombies","page"); Pv(4,"Zombie Info","idx");
    Ph("Zombie by Index [fn] [idx] [value]");
    Pv(10,"Z Set HP","idx val"); Pv(11,"Z Set MaxHP","idx val"); Pv(12,"Z Set Speed","idx val");
    Pv(13,"Z Set Dmg","idx val"); Pv(14,"Z Kill","idx"); Pv(15,"Z Hypnotize","idx");
    Pv(16,"Z Freeze","idx sec"); Pv(17,"Z Gold","idx"); Pv(18,"Z Shrink","idx");
    Pv(19,"Z Explode","idx"); Pv(20,"Z Revive","idx hp"); Pv(21,"Z Stop","idx");
    Pv(22,"Z Resume","idx"); Pv(23,"Z Set Row","idx row"); Pv(24,"Z Poison","idx sec");
    Pv(25,"Z KnockBack","idx dist"); Pv(26,"Z Scare","idx"); Pv(27,"Z Armor","idx hp");
    Pv(28,"Z ExistTime","idx sec"); Pv(29,"Z FreezeLevel","idx lvl");
    Ph("Plant List (ip=page)");
    Pv(3,"List Plants","page"); Pv(5,"Plant Info","idx");
    Ph("Plant by Index [fn] [idx] [value]");
    Pv(30,"P Set HP","idx val"); Pv(31,"P Set MaxHP","idx val"); Pv(32,"P Set Dmg","idx val");
    Pv(33,"P Set Speed","idx val"); Pv(34,"P Kill","idx"); Pv(35,"P Heal","idx");
    Pv(36,"P Max Level","idx"); Pv(37,"P Set Level","idx lvl"); Pv(38,"P Super","idx");
    Pv(39,"P Invincible","idx 0/1"); Pv(40,"P Shield","idx hp"); Pv(41,"P Set Row","idx row");
    Pv(42,"P Set Col","idx col"); Pv(43,"P Reset CD","idx"); Pv(44,"P Ghost","idx 0/1");
    Pv(45,"P Shoot Lvl","idx lvl"); Pv(46,"P Stage","idx n");
    Ph("Spawn [fn] [row] [type]");
    Pv(50,"Spawn Zombie","row type"); Pv(51,"Spawn Hypno Z","row type");
    Ph("Mass Ops");
    Pr(60,"Hypno All Z"); Pr(61,"Kill All Z"); Pv(62,"Revive All Z","hp");
    Pv(63,"All Z HP","n"); Pv(64,"All Z Speed","f"); Pv(65,"All Z Dmg","n");
    Pr(66,"Freeze All Z"); Pr(67,"Stop All Z"); Pr(68,"Gold All Z"); Pr(69,"Shrink All Z");
    Pv(70,"All P MaxHP","n"); Pv(71,"All P Dmg","n"); Pr(72,"All P Invincible");
    Pv(73,"All P Level","n"); Pr(74,"All P Super"); Pr(75,"All P Heal");
    Pr(76,"Kill All P"); Pv(77,"All P Shield","hp");
}
static void DrawHeader(){
    const char*tabs[]={"ZOMBIE","PLANT","MISC","MANAGER"};
    printf(" ");
    for(int i=0;i<4;i++) printf("%s [%s] ",i==tab?C3:C4,tabs[i]);
    printf(RST "\n\n");
}
int main(){
    SetConsoleTitleW(L"lRvsZombie");
    HANDLE hOut=GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode; GetConsoleMode(hOut,&mode);
    SetConsoleMode(hOut,mode|ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    HWND hwnd=GetConsoleWindow();
    LONG style=GetWindowLong(hwnd,GWL_STYLE);
    SetWindowLong(hwnd,GWL_STYLE,style&~WS_MAXIMIZEBOX);
    SetWindowPos(hwnd,NULL,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);
    LONG exStyle=GetWindowLong(hwnd,GWL_EXSTYLE);
    SetWindowLong(hwnd,GWL_EXSTYLE,exStyle|WS_EX_LAYERED);
    SetLayeredWindowAttributes(hwnd,0,(BYTE)(255*0.9f),LWA_ALPHA);
    PipeClient pipe;
    printf(C1 " Searching for PlantsVsZombiesRH.exe..." RST "\n");
    DWORD pid=0;
    while(!(pid=FindProcess(L"PlantsVsZombiesRH.exe"))){Sleep(1000);printf(C4 "." RST);}
    printf(C7 " Found! PID: %lu" RST "\n",pid);
    printf(C1 " Waiting for game to fully load..." RST "\n");
    while(!ProcessHasModule(pid,L"GameAssembly.dll")){Sleep(1000);printf(C4 "." RST);}
    Sleep(3000);
    printf(C7 " Game loaded!" RST "\n");
    std::wstring dllPath=GetDllPath();
    printf(C1 " Injecting DLL..." RST "\n");
    if(!InjectDll(pid,dllPath.c_str())){
        printf(C1 " Injection failed! Run as admin." RST "\n");
        system("pause"); return 1;
    }
    printf(C7 " Injected!" RST "\n");
    printf(C1 " Connecting to pipe..." RST "\n");
    while(!pipe.Connect()){Sleep(500);printf(C4 "." RST);}
    printf(C7 " Connected!\n" RST);
    ToggleState state=pipe.State();
    while(true){
        system("cls");
        DrawHeader();
        switch(tab){case 0:DrawZ(state);break;case 1:DrawP(state);break;case 2:DrawM(state);break;case 3:DrawMgr();break;}
        printf("\n" C4 " [z/p/m/a] Switch Tab  [q] Quit" RST "\n");
        printf(C9 " > " RST);
        char buf[256]={};
        if(!fgets(buf,sizeof(buf),stdin)) break;
        buf[strcspn(buf,"\r\n")]=0;
        if(!buf[0]) continue;
        if(buf[0]=='q'||buf[0]=='Q') break;
        if(buf[0]=='z'||buf[0]=='Z'){tab=0;continue;}
        if(buf[0]=='p'||buf[0]=='P'){tab=1;continue;}
        if(buf[0]=='m'||buf[0]=='M'){tab=2;continue;}
        if(buf[0]=='a'||buf[0]=='A'){tab=3;continue;}
        int fn=0; float fv=0; int iv=0;
        std::istringstream iss(buf);
        iss>>fn;
        if(fn<=0) continue;
        std::string val;
        if(iss>>val){
            if(val.find('.')!=std::string::npos){fv=std::stof(val);iv=(int)fv;}
            else{iv=std::stoi(val);fv=(float)iv;}
        }
        CommandPacket cmd={};
        cmd.tab=(uint32_t)tab; cmd.function=(uint32_t)fn;
        cmd.intParam=iv; cmd.floatParam=fv;
        ResponsePacket r=pipe.Send(cmd);
        state=r.state;
        if(r.message[0]){
            printf(CA " %s" RST "\n",r.message);
            if(strlen(r.message)>50){
                printf(C4 " Press Enter..." RST);
                fgets(buf,sizeof(buf),stdin);
            }
        }
    }
    CommandPacket quit={TAB_SYSTEM,SYS_EXIT,0,0};
    pipe.Send(quit);
    pipe.Close();
    return 0;
}
