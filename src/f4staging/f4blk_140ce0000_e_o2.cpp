// src/f4staging/f4blk_140ce0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140cee250
namespace f4m_140cee250 {
class BGSSaveLoadManager;
void FUN_140cee250(uint8_t *self);
class BGSSaveLoadManager {
public:
    enum SAVEFILE_CATEGORY {};
public:
    bool SaveGame(char const *, int, unsigned int, bool);
    bool IsSavingAllowed() const;
    void GenerateSaveFileName(char *, bool, BGSSaveLoadManager::SAVEFILE_CATEGORY);
};

extern char DAT_143789c78;
extern uint32_t DAT_143789c90;
extern int64_t DAT_1458cec18;
extern int64_t DAT_145a642f0;
extern uint8_t DAT_145a64390;
int64_t FUN_140a57850(uint8_t *, uint8_t *);

bool FUN_140cfa260(uint8_t *, uint32_t *, uint8_t *);
void FUN_140cfafe0(uint8_t *, uint8_t *);
bool FUN_140cfc200(uint8_t *, uint32_t *, uint8_t *);
uint8_t FUN_140d3cbd0(char *);
uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);

struct Event_FUN_140cee250 {
    uint32_t type;
    bool flag;
};

void FUN_140cee250(uint8_t *self)
{
    bool v1;
    uint8_t *v2;
    char s118 [272];

    FUN_140d3cbd0("SHUTDOWN CLEAN");
    if (DAT_143789c78 == '\0') {
        v1 = ((BGSSaveLoadManager *)(self))->IsSavingAllowed();
        if (v1) {
            ((BGSSaveLoadManager *)(self))->GenerateSaveFileName(s118, false, (BGSSaveLoadManager::SAVEFILE_CATEGORY)(1));
            FUN_140cfa260((uint8_t *)(self + 0xf0),(uint32_t *)(self + 0x38),(uint8_t *)(self + 0xe0));
            v1 = ((BGSSaveLoadManager *)(self))->SaveGame((char const *)(s118), -1, 0, false);
            if (v1) {
                uint64_t name;
                v2 = (uint8_t *)FUN_141b41d40((uint8_t *)&name,s118);
                FUN_140cfc200((uint8_t *)(self + 0xf0),(uint32_t *)(self + 0x38),v2);
                FUN_141b41e60((uint8_t *)&name);
                *(uint32_t *)(self + 0x38) = *(uint32_t *)(self + 0x38) % DAT_143789c90 + 1;
            }
            return;
        }
    }
    {
        Event_FUN_140cee250 event;
        event.type = 8;
        event.flag = true;
        if (DAT_145a642f0 == 0) {
            DAT_145a642f0 = FUN_140a57850 ((uint8_t *)&DAT_145a64390, (uint8_t *)(DAT_1458cec18 + 0x10));
        }
        FUN_140cfafe0((uint8_t *)(DAT_145a642f0 + 0x10), (uint8_t *)&event);
    }
    return;
}
}   // namespace f4m_140cee250

// @f4 0x140cee3a0
namespace f4m_140cee3a0 {
extern "C" void FUN_140ced1d0(void* a, int b, int c, int d, bool e);

void FUN_140cee3a0(void* a) {
    FUN_140ced1d0(a, 0, -1, 0, true);
}
}   // namespace f4m_140cee3a0

// @f4 0x140cee3d0
namespace f4m_140cee3d0 {
namespace {
struct ExtraDataList;
struct BGSSynchronizedAnimationManager;
struct UI;
struct UIMessageQueue;

struct TESObjectCELL
{
    uint8_t pad00[0x10];
    uint32_t iFormFlags; // src: PDB 1.10.155
};

struct ActorState
{
    void* vftable;
    uint32_t nMoveMode : 14;         // src: PDB 1.10.155
    uint32_t nFlyState : 3;          // src: PDB 1.10.155
    uint32_t nLifeState : 4;         // src: PDB 1.10.155
    uint32_t nKnockState : 4;        // src: PDB 1.10.155
    uint32_t nMeleeAttackState : 3;  // src: PDB 1.10.155
    uint32_t bTalkingToPlayer : 1;   // src: PDB 1.10.155
    uint32_t bForceRun : 1;          // src: PDB 1.10.155
    uint32_t bForceSneak : 1;        // src: PDB 1.10.155
    uint32_t bHeadTracking : 1;      // src: PDB 1.10.155
    uint32_t bReanimating : 1;       // src: PDB 1.10.155
    uint32_t nWeaponState : 3;       // src: PDB 1.10.155
    uint32_t bWantBlocking : 1;      // src: PDB 1.10.155
    uint32_t bFlightBlocked : 1;     // src: PDB 1.10.155
    uint32_t nRecoil : 2;            // src: PDB 1.10.155
    uint32_t bAllowFlying : 1;       // src: PDB 1.10.155
    uint32_t bStaggered : 1;         // src: PDB 1.10.155
    uint32_t bInWrongProcessLevel : 1; // src: PDB 1.10.155
    uint32_t nStance : 3;            // src: PDB 1.10.155
    uint32_t nGunState : 4;          // src: PDB 1.10.155
    uint32_t nInteractingState : 2;  // src: PDB 1.10.155
    uint32_t bHeadTrackRotation : 1; // src: PDB 1.10.155
    uint32_t bInSyncAnim : 1;        // src: PDB 1.10.155
};

template <class T>
struct BSTSmartPointer
{
    T* pPtr;
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

struct PlayerCharacter
{
    uint8_t pad00[0xb8];
    TESObjectCELL* pParentCell; // src: PDB 1.10.155
    uint8_t padC0[0x40];
    BSTSmartPointer<ExtraDataList> spExtraList; // src: PDB 1.10.155
    uint8_t pad108[0x20];
    ActorState actorState;      // src: PDB 1.10.155
    uint8_t pad138[0x304];
    uint32_t uiFlags;           // src: PDB 1.10.155
    uint8_t pad440[0x8b2];
    uint8_t byCharGenFlag;      // src: PDB 1.10.155

    uint32_t GetLifeState() const { return actorState.nLifeState; }
};

template <class T>
struct NiPointer
{
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct VATS
{
    uint8_t pad00[0x40];
    uint32_t eMode; // src: PDB 1.10.155
};

struct PipboyManager
{
    uint8_t pad00[0x1a8];
    uint32_t eLoweringReason; // src: PDB 1.10.155
    uint8_t pad1AC[0x1a];
    bool bPipboyOpening;      // src: PDB 1.10.155
    bool bPipboyClosing;      // src: PDB 1.10.155
};

struct BGSSaveLoadThread
{
    uint8_t pad00[0x51];
    bool IsBusy; // src: PDB 1.10.155
};

class BGSSaveLoadManager
{
public:
    uint8_t pad00[0x58];
    bool bSavingAllowed; // src: PDB 1.10.155
    uint8_t pad59[0x1a7];
    BGSSaveLoadThread SaveLoadTasksThread; // src: PDB 1.10.155

    bool IsSavingAllowed() const; // src: PC_PDB_2019 0x140cee3d0
};
}

namespace {
extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern uint32_t DAT_145aa4390;
extern VATS* DAT_1458e2a30;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern PipboyManager* DAT_1459d9dd0;
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;

bool FUN_140eb0450(PlayerCharacter* player, bool* outInBorderRegion);
bool FUN_140811870(BGSSynchronizedAnimationManager* mgr, const uint32_t* refHandle);
bool FUN_140eb1d80(PlayerCharacter* player);
bool FUN_140ead9f0(PlayerCharacter* player);
bool FUN_14042d1e0(PlayerCharacter* ref, uint8_t extraType);
uint8_t FUN_140099c90(ExtraDataList* extraList);
bool FUN_142042300(UI* ui);
const BSFixedString* FUN_14204ba90();
bool FUN_14204cc90(UIMessageQueue* queue, const BSFixedString* msgName, uint32_t msgType);
}

bool FUN_140cee3d0(const BGSSaveLoadManager* self) // src: PC_PDB_2019 0x140cee3d0
{
    if (DAT_145aa4388.m_pObject == NULL)
        return false;
    if (!FUN_140eb0450(DAT_145aa4388, NULL))
        return false;
    if (!self->bSavingAllowed)
        return false;
    switch (DAT_145aa4388->GetLifeState())
    {
    case 1:
    case 2:
        return false;
    }
    if ((DAT_145aa4388->byCharGenFlag & 1) != 0)
        return false;
    if (DAT_1458e2a30->eMode != 0)
        return false;
    if ((uint8_t)(DAT_145aa4388->uiFlags >> 3) & 1)
        return false;

    uint32_t ahRef = DAT_145aa4390;
    if (FUN_140811870(DAT_1459d7608, &ahRef) != 0
        || DAT_1459d9dd0->bPipboyOpening
        || DAT_1459d9dd0->bPipboyClosing
        || DAT_1459d9dd0->eLoweringReason != 0
        || FUN_140eb1d80(DAT_145aa4388)
        || FUN_140ead9f0(DAT_145aa4388)
        || ((DAT_145aa4388->actorState.nInteractingState - 1) & 0xFFFFFFFD) == 0
        || (FUN_14042d1e0(DAT_145aa4388, 0xBB)
            && FUN_140099c90(DAT_145aa4388->spExtraList) != 2))
    {
        return false;
    }

    TESObjectCELL* pParentCell = DAT_145aa4388->pParentCell;
    if (pParentCell == NULL
        || ((uint8_t)(pParentCell->iFormFlags >> 4) & 1)
        || !FUN_142042300(DAT_1458d0898)
        || self->SaveLoadTasksThread.IsBusy)
    {
        return false;
    }

    UIMessageQueue* queue = DAT_1458d0ac8;
    const BSFixedString* msg = FUN_14204ba90();
    return !FUN_14204cc90(queue, msg, 1);
}
}   // namespace f4m_140cee3d0

// @f4 0x140cee580
namespace f4m_140cee580 {
// Always true (a trivial override).
bool FUN_140cee580()
{
    return true;
}
}   // namespace f4m_140cee580

// @f4 0x140cee590
namespace f4m_140cee590 {
extern "C" bool FUN_141b20ce0(void* self, int size);
extern "C" void* DAT_1458d0780;
extern "C" void* DAT_1459d9dd0;

struct Cls_140cee590 {
    uint8_t unk00[0x44];
    uint32_t unk44;
};

extern "C" bool FUN_140cee590(Cls_140cee590* self)
{
    bool result = true;
    if (!FUN_141b20ce0(DAT_1458d0780, 8)) {
        return false;
    }
    uint8_t* p = static_cast<uint8_t*>(DAT_1459d9dd0);
    if (p[0x1c6] != 0 || p[0x1c7] != 0 || *reinterpret_cast<uint32_t*>(p + 0x1a8) != 0) {
        return false;
    }
    if (self->unk44 != 0) {
        result = false;
    }
    return result;
}
}   // namespace f4m_140cee590

// @f4 0x140cee610
namespace f4m_140cee610 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

extern const float DAT_143789d08;
extern const float DAT_142d38474;

struct Timer_140cee610
{
    bool FUN_140cee610() const; // expired

    uint8_t  unk00[0x50];
    uint64_t start; // 0x50
};

bool Timer_140cee610::FUN_140cee610() const
{
    return (float)(GetTickCount64() - start) > DAT_142d38474 * DAT_143789d08;
}
}   // namespace f4m_140cee610

// @f4 0x140ceea50
namespace f4m_140ceea50 {
// mov eax, dword ptr [rip -> DAT_142d37540]. // src: reasoned name

extern "C" { extern int DAT_142d37540; }

int FUN_140ceea50(void)
{
    return DAT_142d37540;
}
}   // namespace f4m_140ceea50

// @f4 0x140ceea60
namespace f4m_140ceea60 {
extern uint8_t DAT_142d37544;

int FUN_140ceea60() { return DAT_142d37544; }
}   // namespace f4m_140ceea60

// @f4 0x140ceea70
namespace f4m_140ceea70 {
// src: PC_PDB_2019 0x140ceea70
// Builds a username + local date/time string and writes the version info line into the output buffer.

struct SYSTEMTIME {
	unsigned short wYear;
	unsigned short wMonth;
	unsigned short wDayOfWeek;
	unsigned short wDay;
	unsigned short wHour;
	unsigned short wMinute;
	unsigned short wSecond;
	unsigned short wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall GetUserNameA(char* lpBuffer, unsigned long* pcbBuffer);
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME* lpSystemTime);

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern int g_142d37540;
extern unsigned char g_142d37544;
extern const char g_142c5d6f8[];

// Q5: private type the shared headers lack.
class BGSSaveLoadManager {
public:
	void GetVersionInfo(char* apVersionInfo, unsigned int aiSize);
};

void BGSSaveLoadManager::GetVersionInfo(char* apVersionInfo, unsigned int aiSize)
{
	char userName[0x104];
	char dateString[0x104];
	SYSTEMTIME localTime;
	unsigned long ilength;

	userName[0] = 0;
	memset(userName + 1, 0, 0x103);
	dateString[0] = 0;
	memset(dateString + 1, 0, 0x103);

	ilength = 0x104;
	GetUserNameA(userName, &ilength);
	GetLocalTime(&localTime);

	FormatTextBuffer(
		dateString,
		0x104,
		"%u/%u/%02u %02u:%02u:%02u",
		localTime.wMonth,
		localTime.wDay,
		localTime.wYear,
		localTime.wHour,
		localTime.wMinute,
		localTime.wSecond);

	FormatTextBuffer(
		apVersionInfo,
		aiSize,
		"%s - %s, EXE Version: %s, Save Version %i.%u",
		userName,
		dateString,
		g_142c5d6f8,
		g_142d37540,
		g_142d37544);
}
}   // namespace f4m_140ceea70
