// src/f4staging/f4blk_140cf0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140cf2060
namespace f4m_140cf2060 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern Object2* DAT_1458e2a30;
extern Object3* DAT_1467220e8;
extern __declspec(thread) void* DAT_146a8c8e8;
extern int DAT_1458cd0c8;
extern int DAT_1459d9f40;
extern int DAT_145a7366c;
extern int DAT_1467219a4;
extern unsigned char DAT_1436f0bc9;
extern unsigned char DAT_143789d2c[];
extern unsigned char DAT_1437905d8;
extern unsigned char DAT_1438c4e44;
extern unsigned char DAT_1438c4e45;
extern unsigned char DAT_1458cd0a8[];
extern unsigned char DAT_145a73650[];
extern unsigned char DAT_145a73658[];
extern unsigned char DAT_145aa425c;
extern unsigned char DAT_145b5b6c0[];
extern void* DAT_1458cee90;
extern void* DAT_1458d0780;
extern void* DAT_1458d0888;
extern void* DAT_1458d0898;
extern void* DAT_1458d0ab0;
extern void* DAT_1458d0af0;
extern void* DAT_1458d0af8;
extern void* DAT_1458d3308;
extern void* DAT_1458e0ae8;
extern void* DAT_145a6bda8;
extern void* DAT_145a73640;
extern void* DAT_145a73664;
extern void* DAT_145a73670;
extern void* DAT_145a73680;
extern void* DAT_145aa4288;
extern void* DAT_145ac64f0;

extern "C" {
void* FUN_1400e51e0(void*);
void* FUN_1400f9310(void*);
void* FUN_1400fb180(void*, int, int, int);
void* FUN_14018c340(void*);
void* FUN_1404e1630();
void* FUN_1404e5190();
void* FUN_1406411d0();
void* FUN_140757d30(void*);
void* FUN_1407de530(void*);
void* FUN_1407e5200(void*);
void* FUN_140ae1f80(void*);
void* FUN_140c063e0(void*);
void* FUN_140d58160(void*);
void* FUN_140fe0780(void*, int);
void* FUN_140fe20e0(void*, unsigned char, int, int);
void* FUN_1413732a0(void*);
void* FUN_1413739c0(void*);
void* FUN_141ac9a70();
void* FUN_141aca9c0(void*, int, int);
void* FUN_141b139a0(void*, float, unsigned char);
void* FUN_141b20f60(void*);
void* FUN_142043f30(void*);
void* FUN_1424a4830(void*);
void* FUN_1424a5040(void*, int);
unsigned char FUN_1424a51a0(void*);
void* FUN_1424a51c0(void*);
void* FUN_1424d7c40(void*);
void* FUN_1424d7cf0(void*);
void* FUN_1424d7f40(void*);
void* FUN_142530c50(void*, int);
}

void* FUN_142936bcc(void (*)());
void FUN_142b51850();

void FUN_140cf2060(Object* apArg1)
{
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    void* result15;
    void* result16;
    void* result17;
    void* result18;
    void* result19;
    unsigned char result20;
    void* result21;
    void* result22;
    void* result23;
    void* result24;
    void* result25;
    void* result26;
    void* result27;
    void* result28;
    void* result29;
    void* result30;
    void* result31;
    void* result32;
    void* result33;
    void* result34;
    void* result35;
    DAT_1438c4e44 = 0;
    DAT_1438c4e45 = 0;
    DAT_1467219a4 = 0;
    result = FUN_140ae1f80(apArg1);
    result2 = FUN_140c063e0(DAT_1458d0af0);
    result3 = FUN_140d58160(DAT_145ac64f0);
    DAT_1437905d8 = 0;
    DAT_145aa425c = 1;
    result4 = FUN_1413732a0(DAT_1458d3308);
    result5 = FUN_1400f9310(DAT_145aa4288);
    result6 = FUN_1400e51e0(DAT_1458cee90);
    DAT_1436f0bc9 = 0xff;
    DAT_1459d9f40 = 0;
    result7 = FUN_1404e5190();
    result8 = FUN_1404e1630();
    result9 = FUN_141ac9a70();
    result10 = FUN_141aca9c0(result9, 0, 0x3e8);
    result11 = FUN_1407de530(DAT_1458d0ab0);
    result12 = FUN_1406411d0();
    int flags = apArg1->m40;
    if ((((((signed char)flags) >= 0 && (flags & 0x40) == 0) && (flags & 4) == 0) && (flags & 0x100) == 0) && (flags & 0x8000) == 0)
    {
        result13 = FUN_142043f30(DAT_1458d0898);
    }
    else
    {
        result14 = FUN_1400fb180(DAT_145aa4288, 0, 0, 0);
    }
    if (DAT_1458e2a30->m40 != 0)
    {
        result15 = FUN_140fe20e0(DAT_1458e2a30, 1, 0, 0);
        result16 = FUN_140fe0780(DAT_1458e2a30, 0);
        result17 = FUN_141b139a0(DAT_145b5b6c0, 1.0f, 1);
    }
    do
    {
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
            result18 = FUN_1424a4830(DAT_1458cd0a8);
            result19 = FUN_142936bcc(FUN_142b51850);
        }
        result20 = FUN_1424a51a0(DAT_1458cd0a8);
        if (result20 != 0)
        {
            goto L_1c1;
        }
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
            result21 = FUN_1424a4830(DAT_1458cd0a8);
            result22 = FUN_142936bcc(FUN_142b51850);
        }
        result23 = FUN_1424a5040(DAT_1458cd0a8, 0);
        result24 = FUN_140757d30(DAT_1458d0af8);
        result25 = FUN_1424d7cf0(DAT_1458e0ae8);
    } while (1);
    L_1c1: ;
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
        result26 = FUN_1424a4830(DAT_1458cd0a8);
        result27 = FUN_142936bcc(FUN_142b51850);
    }
    result28 = FUN_1424a51c0(DAT_1458cd0a8);
    result29 = FUN_1424d7c40(DAT_1458e0ae8);
    result30 = FUN_1424d7f40(DAT_1458e0ae8);
    result31 = FUN_142530c50(DAT_145a6bda8, 0);
    result32 = FUN_14018c340(DAT_1458d0888);
    if (DAT_145a73640 == 0)
    {
        DAT_145a73670 = DAT_143789d2c;
        DAT_145a73664 = 0;
        DAT_145a7366c = 0;
        DAT_146a8c8e8 = DAT_145a73658;
        DAT_145a73680 = 0;
        DAT_145a73640 = DAT_145a73650;
    }
    result33 = FUN_1413739c0(DAT_1458d3308);
    result34 = FUN_141b20f60(DAT_1458d0780);
    if (DAT_1467220e8->m18->m30 != 0)
    {
        result35 = FUN_1407e5200(DAT_1467220e8->m18->m30);
    }
}
}   // namespace f4m_140cf2060

// @f4 0x140cf2b00
namespace f4m_140cf2b00 {
struct RefCounted_140cf2b00 {
    char pad[8];
    volatile long count;
};

struct Owner_140cf2b00 {
    char pad[0x198];
    RefCounted_140cf2b00* ref;
};

struct GlobalState_140cf2b00 {
    char pad[0x248];
    uint8_t flag;
};

struct GlobalBits_140cf2b00 {
    char pad[0x360];
    uint32_t bits;
};

extern GlobalBits_140cf2b00* DAT_145a73360;
extern GlobalState_140cf2b00* DAT_1458d0898;
extern void* DAT_145aa4278;
extern uint8_t DAT_1461e0900;

extern "C" long _InterlockedIncrement(volatile long*);

extern void* FUN_14204b1f0(Owner_140cf2b00*, void*);
extern bool FUN_142042160(GlobalState_140cf2b00*, void*);
extern void FUN_140ae5bb0(bool);
extern void FUN_140ae5bb0(bool, GlobalState_140cf2b00*);
extern void FUN_140d38700(void*);
extern void FUN_141b63100();
extern void FUN_140cf1130(Owner_140cf2b00*);
extern void FUN_140ce8d40(void*, RefCounted_140cf2b00**);

void FUN_140cf2b00(Owner_140cf2b00* owner, void* arg)
{
    DAT_145a73360->bits |= 4;

    GlobalState_140cf2b00* state = DAT_1458d0898;
    void* result = FUN_14204b1f0(owner, arg);
    if (FUN_142042160(state, result)) {
        GlobalState_140cf2b00* s = DAT_1458d0898;
        s->flag = (s->flag == 0);
        FUN_140ae5bb0(DAT_1458d0898->flag == 0, s);

        DAT_1461e0900 = 1;
        FUN_140d38700(DAT_145aa4278);
        FUN_141b63100();
        FUN_140cf1130(owner);

        DAT_1458d0898->flag = (DAT_1458d0898->flag == 0);
        FUN_140ae5bb0(DAT_1458d0898->flag == 0);
    }

    RefCounted_140cf2b00* ref = owner->ref;
    RefCounted_140cf2b00* tmp = ref;
    if (ref) {
        _InterlockedIncrement(&ref->count);
    }
    tmp = ref;
    FUN_140ce8d40(arg, &tmp);
}
}   // namespace f4m_140cf2b00

// @f4 0x140cf2c00
namespace f4m_140cf2c00 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct SaveMemoryContext {
    unsigned previous;
    SaveMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x58; }
    ~SaveMemoryContext() { DAT_146a8c9c0 = previous; }
};
class BGSSaveLoadFile {
public:
    char pSaveFileName[260];
};
class BGSSaveLoadFileEntry {
public:
    BGSSaveLoadFileEntry(const char*, int);
    ~BGSSaveLoadFileEntry();
    char *pFileName, *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
    int iVersion;
    unsigned uiSaveGameNumber;
    int iPlayerLevel;
    float fLevelProgress, fLevelThreshold;
    unsigned iScreenshotWidth, iScreenshotHeight, iScreenshotOffset;
    unsigned FileTime[2], SaveTime[2];
    int iDeviceID;
    bool bLoaded, bCorrupt, NeedsSync;
    unsigned GetPlayerLevel();
    unsigned GetScreenShotsSize();
protected:
    void LoadData();
    friend class BGSSaveLoadManager;
};
class BGSSaveLoadHeader {
public:
    static void LoadHeaderData(BGSSaveLoadFile*, BGSSaveLoadFileEntry&);
};
extern unsigned DAT_145adbe00;
extern float DAT_145adbe04, DAT_145adbe08;
extern const int DAT_142d37540, DAT_142d37664;
extern const char DAT_142d380c0[], DAT_142d1aa70[];
extern const char* DAT_143789ca8;
extern int FormatTextBuffer(char*, size_t, const char*, ...);
extern void FUN_140cda570(BGSSaveLoadFile*, int);
struct BSIntrusiveRefCounted {
    unsigned uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned) = 0;
    static void* operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
namespace {
    class ObsoleteSaveCallback : public IMessageBoxCallback {
    public:
        virtual void operator()(unsigned);
    };
}
enum WARNING_TYPES { SaveLoadWarning = 6 };
class MessageMenuManager {
public:
    void Create(const char*, const char*, IMessageBoxCallback*, WARNING_TYPES,
                const char*, const char*, const char*, const char*, bool);
};
extern MessageMenuManager* DAT_1458d0ae8;
class BGSSaveLoadManager {
protected:
    bool LoadGameHeader(BGSSaveLoadFile*, bool) throw();
};

// src: PC_PDB_2019 0x140cf2c00
bool BGSSaveLoadManager::LoadGameHeader(BGSSaveLoadFile* apFile, bool aPushLevelInformationToLoadingMenu) throw() {
    SaveMemoryContext context;
    BGSSaveLoadFileEntry entry(apFile->pSaveFileName, 0);
    BGSSaveLoadHeader::LoadHeaderData(apFile, entry);
    entry.bLoaded = true;
    if (aPushLevelInformationToLoadingMenu) {
        entry.LoadData();
        float threshold = entry.fLevelThreshold;
        float progress = entry.fLevelProgress;
        DAT_145adbe00 = entry.GetPlayerLevel();
        DAT_145adbe04 = progress;
        DAT_145adbe08 = threshold;
    }
    if (entry.iVersion <= DAT_142d37540 && entry.iVersion >= DAT_142d37664) {
        FUN_140cda570(apFile, entry.GetScreenShotsSize());
        return true;
    }
    char pmessage[260];
    if (entry.iVersion < DAT_142d37540)
        FormatTextBuffer(pmessage, sizeof(pmessage), DAT_142d380c0, entry.iVersion, DAT_142d37540);
    else
        strcpy_s(pmessage, sizeof(pmessage), DAT_143789ca8);
    DAT_1458d0ae8->Create("Obsolete Save", pmessage, new ObsoleteSaveCallback, SaveLoadWarning,
                          DAT_142d1aa70, 0, 0, 0, false);
    return false;
}
}   // namespace f4m_140cf2c00
