// src/f4staging/f4blk_140d30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"

// @f4 0x140d3e1c0
namespace f4m_140d3e1c0 {
struct SystemA;
struct SystemB;
struct SystemC;
struct SystemD;
struct SystemE;

extern SystemA* DAT_145a54488;
extern SystemC* DAT_145aa4288;
extern SystemD* DAT_1458d32f0;
extern SystemE* DAT_1458d0aa8;

void FUN_140cbcfe0();
void FUN_1407c2490(SystemA* system, bool first, bool second);
SystemB* FUN_140128cb0();
void FUN_140651ae0(SystemB* system);
void FUN_1400fd350(SystemC* system);
void FUN_1400fd740(SystemC* system);
void FUN_1400fd940(SystemC* system);
void FUN_1405dd3f0();
void FUN_1405d9430();
void FUN_140d69b30();
void FUN_1400f70a0(SystemC* system);
void FUN_140fc9740(SystemD* system);
void FUN_1427adec0(SystemE* system);
void FUN_1427af6c0(SystemE* system, uint32_t flags);

// Resets a fixed series of global systems in order.
void FUN_140d3e1c0()
{
    FUN_140cbcfe0();
    if (DAT_145a54488)
        FUN_1407c2490(DAT_145a54488, true, true);
    FUN_140651ae0(FUN_140128cb0());
    FUN_1400fd350(DAT_145aa4288);
    FUN_1400fd740(DAT_145aa4288);
    FUN_1400fd940(DAT_145aa4288);
    FUN_1405dd3f0();
    FUN_1405d9430();
    FUN_140d69b30();
    if (DAT_145aa4288)
        FUN_1400f70a0(DAT_145aa4288);
    FUN_140fc9740(DAT_1458d32f0);
    FUN_1427adec0(DAT_1458d0aa8);
    FUN_1427af6c0(DAT_1458d0aa8, 0);
}
}   // namespace f4m_140d3e1c0

// @f4 0x140d3e270
namespace f4m_140d3e270 {
struct GameState
{
	char unk000[0x248];
	bool unk248;
	bool unk249;
	bool unk24A;
};

struct RenderTarget
{
	void* unk00;
	bool unk08;
};

struct RenderContext
{
	char unk00[0x68];
	RenderTarget* unk68;
};

struct RenderManager
{
	char unk00[0x18];
	RenderContext* unk18;
};

struct Pair16
{
	void* first;
	void* second;
};

extern void* DAT_145a62f40;
extern GameState* DAT_1458d0898;
extern bool DAT_145aa42ac;
extern bool DAT_145aa467d;
extern bool DAT_1438c5200;
extern Pair16 DAT_146733108;
extern RenderManager* DAT_1467220e8;
extern char DAT_1461e0900;

bool FUN_140a510c0(void* source, Pair16* out);
bool FUN_1420422e0(GameState* state);
void FUN_1420437b0(GameState* state);
void FUN_14284d9d0();
void FUN_1428570d0();
void FUN_142857700();
void FUN_142857710();
void FUN_142857bc0();
void FUN_141b63170(int mode);
void FUN_141b63210(int a, int b);
bool FUN_140cbce70(int mode);
void FUN_141d0b3b0(void* lock);
void FUN_141d0b390(void* lock);
void FUN_140d3e480(void* owner);
void FUN_1427da0d0(RenderManager* manager, int a, int b, int c, void* d);
void FUN_1427da8f0(int a, int b);

bool FUN_140d3e270(void* owner)
{
	Pair16 value;
	value.first = 0;
	value.second = 0;
	if (FUN_140a510c0(DAT_145a62f40, &value) && DAT_1458d0898->unk248 && !DAT_145aa42ac)
	{
		memcpy_s(&DAT_146733108, sizeof(Pair16), &value, sizeof(Pair16));
		DAT_1467220e8->unk18->unk68->unk08 = true;
	}
	else
	{
		memset(&DAT_146733108, 0, sizeof(Pair16));
		DAT_1467220e8->unk18->unk68->unk08 = false;
	}

	bool result = FUN_1420422e0(DAT_1458d0898);
	if (result)
	{
		FUN_14284d9d0();
		if (!DAT_145aa467d)
		{
			DAT_1438c5200 = false;
			DAT_145aa467d = true;
		}
		FUN_1428570d0();
		FUN_141b63170(5);
		if (DAT_145aa467d && !DAT_1458d0898->unk24A)
		{
			FUN_140d3e480(owner);
			FUN_142857700();
			FUN_142857710();
			FUN_142857bc0();
			FUN_1427da0d0(DAT_1467220e8, 9, 1, 1, 0);
			FUN_1427da8f0(1, 0x36);
			DAT_1458d0898->unk24A = true;
			return result;
		}
		FUN_1427da8f0(0x36, 1);
		FUN_1428570d0();
		if (FUN_140cbce70(1))
		{
			FUN_141d0b3b0(&DAT_1461e0900);
			FUN_141b63210(0, 1);
			FUN_141d0b390(&DAT_1461e0900);
		}
		FUN_1420437b0(DAT_1458d0898);
		FUN_142857700();
		FUN_142857710();
	}
	else if (DAT_145aa467d)
	{
		bool saved = DAT_1438c5200;
		if (DAT_1458d0898->unk24A)
			saved = true;
		DAT_145aa467d = false;
		DAT_1438c5200 = saved;
		DAT_1458d0898->unk24A = false;
	}
	return result;
}
}   // namespace f4m_140d3e270

// @f4 0x140d3e480
namespace f4m_140d3e480 {
extern void* DAT_1458d0898;
extern unsigned char DAT_1461e0900[];

uint8_t FUN_140cbce70(uint32_t);
void FUN_141b63210(int, uint32_t);
void FUN_141d0b390(void*);
void FUN_141d0b3b0(void*);
void FUN_1420437b0(void*);

void FUN_140d3e480()
{
    if (FUN_140cbce70(1) != 0) {
        FUN_141d0b3b0(DAT_1461e0900);
        FUN_141b63210(0, 1);
        FUN_141d0b390(DAT_1461e0900);
    }
    FUN_1420437b0(DAT_1458d0898);
}
}   // namespace f4m_140d3e480

// @f4 0x140d3e4d0
namespace f4m_140d3e4d0 {
struct MenuManager;

extern MenuManager* DAT_1458d0898;

void FUN_142043a80(MenuManager* manager);
void FUN_142043af0(MenuManager* manager);

void FUN_140d3e4d0()
{
    FUN_142043a80(DAT_1458d0898);
    return FUN_142043af0(DAT_1458d0898);
}
}   // namespace f4m_140d3e4d0

// @f4 0x140d3e500
namespace f4m_140d3e500 {
extern void* DAT_1458d0898;
extern unsigned char DAT_1461e0900[];

uint8_t FUN_140cbce70(uint32_t);
void FUN_141b63210(int, uint32_t);
void FUN_141d0b390(void*);
void FUN_141d0b3b0(void*);
void FUN_1420437b0(void*);
void FUN_142857700();

void FUN_140d3e500()
{
    if (FUN_140cbce70(1) != 0) {
        FUN_141d0b3b0(DAT_1461e0900);
        FUN_141b63210(0, 1);
        FUN_141d0b390(DAT_1461e0900);
    }
    FUN_1420437b0(DAT_1458d0898);
    FUN_142857700();
}
}   // namespace f4m_140d3e500

// @f4 0x140d3e560
namespace f4m_140d3e560 {
void* FUN_140d52290(void*);
void FUN_140d52950(void*, void*);

void FUN_140d3e560(void* object)
{
    if (object != 0) {
        FUN_140d52950(FUN_140d52290(object), object);
    }
}
}   // namespace f4m_140d3e560

// @f4 0x140d3e590
namespace f4m_140d3e590 {
void* FUN_140d52290(void*);
void FUN_140d53930(void*, void*);

void FUN_140d3e590(void* object)
{
    if (object != 0) {
        FUN_140d53930(FUN_140d52290(object), object);
    }
}
}   // namespace f4m_140d3e590

// @f4 0x140d3e5e0
namespace f4m_140d3e5e0 {
extern unsigned char DAT_1461e0900[];
void FUN_141b63210(int, int);
void FUN_141d0b390(void*);
void FUN_141d0b3b0(void*);

void FUN_140d3e5e0()
{
    FUN_141d0b3b0(DAT_1461e0900);
    FUN_141b63210(0, 1);
    FUN_141d0b390(DAT_1461e0900);
}
}   // namespace f4m_140d3e5e0

// @f4 0x140d3e910
namespace f4m_140d3e910 {
// The memory-context save slot used by the setup scopes below.
struct MemContextScope
{
    explicit MemContextScope(int context)
        : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    int saved;
};

struct BSTEventSinkBase
{
    void* vtable;
};

struct PlayerCharacter
{
    char pad_0000[0x578];
    char positionPlayerEventSource[0x58];   // 0x578: BSTEventSource<PositionPlayerEvent>
    char pickRefUpdateEventSource[0x58];    // 0x5d0: BSTEventSource<PickRefUpdateEvent>
};
extern PlayerCharacter* DAT_145aa4388;

extern void* DAT_145aa4278;   // appMain

struct TES
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8: BSTEventSink<PositionPlayerEvent>
};
extern TES* DAT_145aa4288;

struct MainRoot
{
    char pad_0000[0x140];
    void* spCamera;   // 0x140
};
extern MainRoot* DAT_145aa4358;

struct MenuTopicManager
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8
};
extern MenuTopicManager* DAT_1458ceb30;

struct GameVM
{
    char pad_0000[0x20];
    BSTEventSinkBase positionPlayerEventSink;   // 0x20
};
extern GameVM* DAT_1458d3308;

struct MultiActivateManager
{
    char pad_0000[8];
    BSTEventSinkBase pickRefUpdateEventSink;   // 8
};
extern MultiActivateManager* DAT_145a65b00;

struct Pathing
{
    char pad_0000[0x40];
    BSTEventSinkBase cellAttachDetachEventSink;   // 0x40
};
extern Pathing* DAT_1458cd038;

struct StaticAvoidNodeManager
{
    char pad_0000[8];
    BSTEventSinkBase cellAttachDetachEventSink;   // 8
};
extern StaticAvoidNodeManager* DAT_145a5cd60;

extern void* DAT_1458cee98;   // ProcessLists singleton
extern void* DAT_1458cf080;   // TESDataHandler singleton

struct BSFaceGenManager
{
    char pad_0000[0x34a8];
    void* pWorldCamera;   // 0x34a8
};
extern BSFaceGenManager* DAT_1458d0880;

struct AttractionObjectLOSManager
{
    char pad_0000[4];
};
extern AttractionObjectLOSManager* DAT_145a59110;
extern unsigned char DAT_145ab3980[];   // static buffer the manager is built in

extern unsigned __int64 DAT_14378e5a0;   // sFaceEmotionalIdlesAsset (BSFixedString)

extern unsigned char DAT_14378f2a0[];
extern unsigned char DAT_14378f2a8[];
extern unsigned char DAT_14378f2b0[];
extern unsigned char DAT_14378f2b8[];
extern unsigned char DAT_14378f2c0[];
extern unsigned char DAT_14378f2c8[];
extern unsigned char DAT_14378f2d0[];
extern unsigned char DAT_14378f2d8[];
extern unsigned char DAT_14378f2e0[];
extern unsigned char DAT_14378f2e8[];
extern unsigned char DAT_14378f2f0[];
extern unsigned char DAT_14378f2f8[];
extern unsigned char DAT_14378f300[];

void FUN_14073d4e0(void* apSource, void* apSink);
void FUN_1402498d0(void* apSource, void* apSink);
void FUN_140d24950(void* apSource);
void FUN_140437560(void* apSink);
void FUN_140437660(void* apSink);
void FUN_140437f60(void* apSink);
void FUN_140437ff0(void* apSink);
void FUN_140436ad0(void* apSink);
void FUN_140100da0(void* apSink);
void FUN_140633450();
void FUN_1400c6990();
void FUN_140f5fa80();
void* FUN_140834ec0(void* apBuffer);
void FUN_1401e1120();
void FUN_140d65bf0();
void FUN_1409c1640();
void FUN_1409c2bd0(unsigned __int64 aFilename);
void FUN_1409dd2e0();
void FUN_1409c43d0();
void FUN_1409bf960();
void FUN_140e613c0();
void FUN_1401e4f10();
void FUN_1428192e0();
void FUN_141b5ca90();
void FUN_14010efa0(void* apDataHandler);

namespace
{

// Registers the listeners and initializes the subsystems that need the loaded game data.
// src: PC_PDB_2019 0x140d3e910
void Main_PostInitTES()
{
    float unusedFloat = 0.0f;
    MemContextScope scope(0x66);

    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2a0);
    FUN_140d24950(DAT_145aa4388 ? &DAT_145aa4388->positionPlayerEventSource : 0);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_145aa4278);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource,
                  DAT_1458ceb30 ? &DAT_1458ceb30->positionPlayerEventSink : 0);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource,
                  DAT_145aa4288 ? &DAT_145aa4288->positionPlayerEventSink : 0);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2a8);
    FUN_140437560(DAT_14378f2b0);
    FUN_140437660(DAT_14378f2b8);
    FUN_140437f60(DAT_14378f2c0);
    FUN_140437ff0(DAT_14378f2c8);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2d0);
    FUN_140437560(DAT_14378f2d8);
    FUN_140437660(DAT_14378f2e0);
    FUN_140437f60(DAT_14378f2e8);
    FUN_140437ff0(DAT_14378f2f0);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2f8);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource,
                  DAT_1458d3308 ? &DAT_1458d3308->positionPlayerEventSink : 0);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_1458cee98);
    FUN_1402498d0(&DAT_145aa4388->pickRefUpdateEventSource,
                  DAT_145a65b00 ? &DAT_145a65b00->pickRefUpdateEventSink : 0);
    FUN_140436ad0(DAT_14378f300);

    DAT_146a8c9c0 = 0x67;

    FUN_140100da0(DAT_1458cd038 ? &DAT_1458cd038->cellAttachDetachEventSink : 0);
    FUN_140100da0(DAT_145a5cd60 ? &DAT_145a5cd60->cellAttachDetachEventSink : 0);

    DAT_146a8c9c0 = scope.saved;

    FUN_140633450();
    FUN_1400c6990();

    DAT_1458d0880->pWorldCamera = DAT_145aa4358->spCamera;

    FUN_140f5fa80();

    if (DAT_145a59110 == 0)
        DAT_145a59110 = (AttractionObjectLOSManager*)FUN_140834ec0(DAT_145ab3980);

    FUN_1401e1120();
    FUN_140d65bf0();

    MemContextScope scope2(0x65);

    FUN_1409c1640();
    FUN_1409c2bd0(DAT_14378e5a0);
    FUN_1409dd2e0();
    FUN_1409c43d0();
    FUN_1409bf960();
    FUN_140e613c0();

    DAT_146a8c9c0 = scope2.saved;

    FUN_1401e4f10();
    FUN_1428192e0();
    FUN_141b5ca90();
    FUN_14010efa0(DAT_1458cf080);
}

}
}   // namespace f4m_140d3e910

// @f4 0x140d3ec60
namespace f4m_140d3ec60 {
extern "C" {
__declspec(dllimport) long SHGetFolderPathA(void*, int, void*, unsigned long, char*);
__declspec(dllimport) int strcat_s(char*, size_t, const char*);
__declspec(dllimport) int strcpy_s(char*, size_t, const char*);
__declspec(dllimport) int _access(const char*, int);
__declspec(dllimport) int CreateDirectoryA(const char*, void*);
__declspec(dllimport) int CopyFileA(const char*, const char*, int);
void FUN_141c952f0(char*);
void FUN_141c95310(char*);
}

int FormatTextBuffer(char*, unsigned __int64, const char*, ...);

extern char* DAT_14378e400;
extern char* DAT_14378e410;
extern char DAT_145edb640[];

void FUN_140d3ec60(char* apPath) // src: PC_PDB_2019 0x140d3ec60
{
    char plocalAppDataPath[0x104];
    char pdefaultiniPath[0x104];

    *apPath = 0;
    SHGetFolderPathA(nullptr, 28, nullptr, 0, plocalAppDataPath);
    FormatTextBuffer(pdefaultiniPath, 0x104, "\\%s\\", DAT_14378e400);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    FUN_141c952f0(plocalAppDataPath);
    SHGetFolderPathA(nullptr, 5, nullptr, 0, plocalAppDataPath);
    strcat_s(plocalAppDataPath, 0x104, "\\My Games\\");
    CreateDirectoryA(plocalAppDataPath, nullptr);
    FormatTextBuffer(pdefaultiniPath, 0x104, "%s\\", DAT_14378e400);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    FUN_141c95310(plocalAppDataPath);
    strcpy_s(apPath, 0x104, DAT_145edb640);
    strcat_s(apPath, 0x104, DAT_14378e410);
    if (_access(apPath, 0) == -1) {
        FormatTextBuffer(pdefaultiniPath, 0x104, "%s_default.ini", DAT_14378e400);
        CopyFileA(pdefaultiniPath, apPath, 1);
    }
}
}   // namespace f4m_140d3ec60

// @f4 0x140d3edf0
namespace f4m_140d3edf0 {
void FUN_141b7cf20(int);
void FUN_141b7d230(const char*);

void FUN_140d3edf0()
{
    FUN_141b7cf20(0);
    FUN_141b7d230("DATA");
}
}   // namespace f4m_140d3edf0

// @f4 0x140d3ee20
namespace f4m_140d3ee20 {
void* FUN_1414813f0();
void FUN_14292c4d0(void*, int, int, int, uint8_t, uint8_t, int64_t, int64_t);

void FUN_140d3ee20()
{
    FUN_14292c4d0(FUN_1414813f0(), 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_140d3ee20

// @f4 0x140d3ee60
namespace f4m_140d3ee60 {
extern "C" uint8_t DAT_14378e660;
extern "C" void* DAT_14378e678;
extern "C" void* DAT_14378e690;
extern "C" void FUN_140d69990();
extern "C" void FUN_140d0cc00(uint8_t flag);
extern "C" void FUN_140d0cc80(void* ptr);

extern "C" void FUN_140d3ee60()
{
    uint8_t flag = DAT_14378e660;
    if (flag == 0) {
        FUN_140d69990();
        flag = DAT_14378e660;
    }
    FUN_140d0cc00(flag);
    FUN_140d0cc80(DAT_14378e678);
    FUN_140d0cc80(DAT_14378e690);
}
}   // namespace f4m_140d3ee60

// @f4 0x140d3eeb0
namespace f4m_140d3eeb0 {
class FUN_140d3eeb0_Manager
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void SetEnabled(bool enabled); // 0x10
};

struct FUN_140d3eeb0_Other;
extern FUN_140d3eeb0_Other* DAT_1458cf080;
FUN_140d3eeb0_Manager* FUN_14292ca40();
void FUN_1401189d0(FUN_140d3eeb0_Other* other);

// Reasoned: enables the manager, then refreshes the other singleton.
void FUN_140d3eeb0()
{
    FUN_14292ca40()->SetEnabled(true);
    FUN_1401189d0(DAT_1458cf080);
}
}   // namespace f4m_140d3eeb0

// @f4 0x140d3eee0
namespace f4m_140d3eee0 {
// src: reasoned name

void FUN_140d3f290();
void* FUN_141caee50();

void* FUN_140d3eee0()
{
    FUN_140d3f290();
    return FUN_141caee50();
}
}   // namespace f4m_140d3eee0

// @f4 0x140d3ef60
namespace f4m_140d3ef60 {
struct Type_1436d51c0;

struct Type_1436d51c0
{
	unsigned char u0;
};

extern unsigned __int64 DAT_14378e798;
extern unsigned __int64 DAT_14378e720;
extern unsigned __int64 DAT_14378e6d8;
extern unsigned char DAT_14378ee58;
extern Type_1436d51c0* DAT_1436d51c0;
extern char DAT_142c5bef8[];
void FUN_141b6f430(unsigned __int64);
void FUN_141b6f410(unsigned __int64);
void FUN_141b7d9d0(unsigned __int64, unsigned int, unsigned int);
void FUN_141b7db30(Type_1436d51c0*, void*, unsigned int);
void FUN_141caee50();
void FUN_141b7da70(void*, void*, unsigned int);

void FUN_140d3ef60()
{
	FUN_141b6f430(DAT_14378e798);
	FUN_141b6f410(DAT_14378e720);
	FUN_141b7d9d0(DAT_14378e6d8, 0, 0);
	if (DAT_14378ee58)
	{
	Type_1436d51c0* v0 = DAT_1436d51c0;
	if (v0)
	{
	if (v0->u0)
	{
	FUN_141b7db30(v0, DAT_142c5bef8, 0);
	FUN_141caee50();
	return;
	}
	}
	FUN_141b7da70(DAT_142c5bef8, DAT_142c5bef8, 0);
	}
	FUN_141caee50();
}
}   // namespace f4m_140d3ef60

// @f4 0x140d3eff0
namespace f4m_140d3eff0 {
// The thread's memory context (thread-local).
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct SaveLoadGame {
    uint8_t Reserved[0x360];
    unsigned int iGlobalFlags;   // +0x360
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned __int64 Run();
    uint8_t unk08[0x48];
};

class VMInitThread : public BSThread {
public:
    virtual ~VMInitThread();
    virtual unsigned __int64 Run();
    void* eventHandle;   // +0x50
};

class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
    virtual void DoInitialize();
    virtual void DoClearAward(int a_id);
    virtual void DoDestroy();
    virtual void DoRegister();
    virtual void DoUnlockAward(int a_id);
};

extern unsigned __int64 DAT_1458cd038;   // Pathing* pinstanceS
extern unsigned char DAT_1458cd0a8[];    // BSPathManager instance
extern unsigned DAT_1458cd0c8;           // BSPathManager::QInstance guard
extern unsigned __int64 DAT_1458d0a98;   // BGSGrassManager* pinstanceS
extern unsigned __int64 DAT_1458d0af8;   // NavMeshObstacleManager* pinstanceS
extern unsigned __int64 DAT_1458e0ae8;   // DynamicNavmesh* pinstanceS
extern unsigned __int64 DAT_145a5cd60;   // StaticAvoidNodeManager* pinstanceS
extern unsigned __int64 DAT_145a6bd98;   // MovementAvoidanceManager* pinstanceS
extern unsigned __int64 DAT_145a6bda8;   // MovementAvoidBoxManager* pinstanceS
extern unsigned __int64 DAT_145a6bdb0;   // MovementNavmeshBoundsManager* pinstanceS
extern SaveLoadGame* DAT_145a73360;      // pSaveLoadGame
extern unsigned char DAT_145aa425d;      // Main::bGameDataLoaded
extern unsigned __int64 DAT_145aa4278;   // appMain
extern VMInitThread* DAT_145aa4280;      // VMInitThread::pInstance
extern unsigned __int64 DAT_145aa4358;   // Main::spWorldRoot.m_pObject
extern unsigned __int64 DAT_145aa4700;   // BSPathEventManager* pinstanceS
extern unsigned __int64 DAT_145aa4720;   // CharacterCollisionHandler* pinstanceS
extern unsigned __int64 DAT_145aa4728;   // MovementControllerSetDescriptions* pinstanceS
extern unsigned char DAT_145aa50b0[];    // DynamicNavmesh cBuffer
extern unsigned char DAT_145aa5150[];    // BSPathEventManager cBuffer
extern unsigned char DAT_145aa51f0[];    // MovementAvoidBoxManager cBuffer
extern unsigned char DAT_145aa5220[];    // MovementNavmeshBoundsManager cBuffer
extern unsigned char DAT_145ab30e0[];    // BGSGrassManager cBuffer
extern unsigned char DAT_145ab3240[];    // NavMeshObstacleManager cBuffer
extern unsigned char DAT_145ab3500[];    // Pathing cBuffer
extern unsigned char DAT_145ab3e10[];    // CharacterCollisionHandler cBuffer
extern unsigned char DAT_145ab3e20[];    // MovementAvoidanceManager cBuffer
extern unsigned char DAT_145ab3e50[];    // MovementControllerSetDescriptions cBuffer
extern unsigned char DAT_145abbfd0[];    // StaticAvoidNodeManager cBuffer

extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

__int64 FUN_14018faf0(__int64);   // BGSGrassManager::BGSGrassManager
__int64 FUN_140756860(__int64);   // NavMeshObstacleManager::NavMeshObstacleManager
__int64 FUN_140767f70(__int64);   // Pathing::Pathing
void FUN_140802eb0();             // AnimationSystemUtils::InitSDM
void FUN_14082fa50(char);         // BGSAudio::SetESMDataReady
void FUN_140d379e0(__int64, __int64);  // Main::InitTES
void FUN_140d3e910();             // anonymous namespace::Main_PostInitTES
void FUN_140d3f290();             // anonymous namespace::Main_RegisterResourceArchives
__int64 FUN_140d45af0(__int64);   // MovementControllerSetDescriptions::MovementControllerSetDescriptions
void FUN_140db0f40();             // Actor::MessageMapInitSDM
__int64 FUN_140f244f0(__int64);   // CharacterCollisionHandler::CharacterCollisionHandler
__int64 FUN_140f24d10(__int64);   // MovementAvoidanceManager::MovementAvoidanceManager
__int64 FUN_140f4d2e0(__int64);   // StaticAvoidNodeManager::StaticAvoidNodeManager
void FUN_140f90350();             // BGSAnimationSystemUtils::InitSDM
void FUN_141371d90();             // GameVM::PostThreadInit
BSAwardsSystemUtility* FUN_141481640();  // BSAwardsSystemUtility::QInstance
void FUN_141caee50();             // BSTextureStreamer::RefreshFromSources
void FUN_1424a4830(__int64);      // BSPathManager::BSPathManager
void FUN_1424a48e0(__int64);      // BSPathManager::Initialize
__int64 FUN_1424d6990(__int64);   // DynamicNavmesh::DynamicNavmesh
__int64 FUN_1425309f0(__int64);   // MovementAvoidBoxManager::MovementAvoidBoxManager
__int64 FUN_142531d60(__int64);   // MovementNavmeshBoundsManager::MovementNavmeshBoundsManager
__int64 FUN_1425329c0(__int64);   // BSPathEventManager::BSPathEventManager
void FUN_142936bcc(__int64);      // atexit
void FUN_142b51850();             // BSPathManager::QInstance dynamic atexit destructor

// src: PC_PDB_2019 0x140d3eff0
namespace {
void Main_InitGameData()
{
    int32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 9;
    FUN_140d3f290();
    FUN_141caee50();

    DAT_146a8c9c0 = 0x20;
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = FUN_14018faf0((__int64)DAT_145ab30e0);
    DAT_146a8c9c0 = saved;

    BSAwardsSystemUtility* awards = FUN_141481640();
    awards->DoDestroy();
    awards->DoInitialize();
    FUN_141481640()->DoRegister();
    FUN_140802eb0();
    FUN_140f90350();

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x47;
    if (!DAT_1458cd038)
        DAT_1458cd038 = FUN_140767f70((__int64)DAT_145ab3500);
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = FUN_1425309f0((__int64)DAT_145aa51f0);
    if (!DAT_145aa4720)
        DAT_145aa4720 = FUN_140f244f0((__int64)DAT_145ab3e10);
    if (!DAT_145aa4700)
        DAT_145aa4700 = FUN_1425329c0((__int64)DAT_145aa5150);
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = FUN_142531d60((__int64)DAT_145aa5220);
    DAT_146a8c9c0 = 0x4c;
    if (!DAT_145aa4728)
        DAT_145aa4728 = FUN_140d45af0((__int64)DAT_145ab3e50);
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = FUN_140f4d2e0((__int64)DAT_145abbfd0);
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = FUN_140f24d10((__int64)DAT_145ab3e20);
    FUN_140db0f40();

    unsigned int guard = DAT_1458cd0c8;
    DAT_146a8c9c0 = 0x4a;
    if ((guard & 1) == 0)
    {
        DAT_1458cd0c8 = guard | 1;
        FUN_1424a4830((__int64)DAT_1458cd0a8);
        FUN_142936bcc((__int64)FUN_142b51850);
    }
    FUN_1424a48e0((__int64)DAT_1458cd0a8);

    DAT_146a8c9c0 = 0x47;
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = FUN_1424d6990((__int64)DAT_145aa50b0);
    DAT_146a8c9c0 = 0x4b;
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = FUN_140756860((__int64)DAT_145ab3240);

    VMInitThread* initThread = DAT_145aa4280;
    DAT_146a8c9c0 = saved;
    if (initThread)
    {
        WaitForSingleObjectEx(initThread->eventHandle, 0xFFFFFFFF, false);
        delete DAT_145aa4280;
        DAT_145aa4280 = nullptr;
    }

    FUN_141371d90();
    FUN_140d379e0(DAT_145aa4278, DAT_145aa4358);
    FUN_140d3e910();
    DAT_145a73360->iGlobalFlags &= ~1u;
    FUN_14082fa50(1);
    DAT_145aa425d = 1;
}
}
}   // namespace f4m_140d3eff0
