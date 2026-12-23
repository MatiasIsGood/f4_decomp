// src/f4staging/f4blk_140ce0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ced100
namespace f4m_140ced100 {
extern "C" void* FUN_14292c110();

typedef void (*VFn_140ced100_vtable_entry)(void* self);

struct VTable_140ced100 {
    uint8_t unk00[0x90];
    VFn_140ced100_vtable_entry func_0x90;
};

extern "C" void FUN_140ced100(void* self)
{
    void* ptr = FUN_14292c110();
    VTable_140ced100* vt = *(VTable_140ced100**)ptr;
    vt->func_0x90(ptr);
}
}   // namespace f4m_140ced100

// @f4 0x140ced120
namespace f4m_140ced120 {
struct Object;
struct Localm128;
struct Type_145a73360;

struct Object
{
	char pad00[0x3c];
	unsigned char u3c;
};

struct Localm128
{
	char pad00[0x110];
	unsigned int u110;
	char pad114[0xc];
};

struct Member320_Type_145a73360
{
	char data[0x10];
};

struct Type_145a73360
{
	char pad00[0x320];
	Member320_Type_145a73360 k320;
	unsigned int u330;
};

extern Type_145a73360* DAT_145a73360;
void FUN_140cda2f0(void*, unsigned __int64, unsigned char, unsigned int);
void FUN_140cda690(void*, unsigned __int64);
void FUN_140cf2b00(Object*, void*);
void FUN_140cde4f0(Type_145a73360*, void*, unsigned int);
void FUN_140ce9f50(void*, unsigned int);
void FUN_140cda3c0(void*);

unsigned int FUN_140ced120(Object* apThis, unsigned __int64 auiArg1)
{
	Localm128 kLocalm128;
	apThis->u3c = 1;
	FUN_140cda2f0(&kLocalm128, auiArg1, 1, 0);
	FUN_140cda690(&kLocalm128, auiArg1);
	unsigned int v0 = DAT_145a73360->u330;
	FUN_140cf2b00(apThis, &kLocalm128);
	FUN_140cde4f0(DAT_145a73360, &kLocalm128, 0);
	apThis->u3c = 0;
	FUN_140ce9f50(&DAT_145a73360->k320, v0);
	unsigned int v1 = kLocalm128.u110;
	FUN_140cda3c0(&kLocalm128);
	return v1;
}
}   // namespace f4m_140ced120

// @f4 0x140ced400
namespace f4m_140ced400 {
// FUN_140ced400: BGSSaveLoadManager::SaveGameOnMemory  // src: PC_PDB_2019 0x140ced400

extern const char DAT_142ca6ee8[];   // "Autosave"
extern const char DAT_142ce30e8[];   // "Exitsave"
extern const char DAT_142ce3118[];   // "Quicksave"
extern unsigned __int64 DAT_145a73360;  // pSaveLoadGame
extern unsigned __int64 DAT_145aa4388;  // pPlayer.m_pObject

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

void FUN_140cdd220(unsigned __int64);                     // BGSSaveLoadGame::CleanupExpiredData
void FUN_140cde4f0(unsigned __int64, __int64, bool);      // BGSSaveLoadGame::SaveGame
void FUN_140ce9f50(unsigned __int64, unsigned int);       // BGSSaveLoadHistory::Rewind
void FUN_140cecb70(__int64, const char*, char*, bool);    // BGSSaveLoadManager::GetFullPath
void FUN_140cef520(__int64, char*, bool, int);            // BGSSaveLoadManager::GenerateSaveFileName
void FUN_140cf0060(__int64, const char*, int);            // BGSSaveLoadManager::SetMostRecentSaveGame
void FUN_140cf1e50(__int64);                              // BGSSaveLoadManager::StartSaveGame
void FUN_140cf1fa0(__int64);                              // BGSSaveLoadManager::EndSaveGame
void FUN_140cf2b00(__int64, __int64);                     // BGSSaveLoadManager::SaveGameHeader
void* FUN_140cf2e10(__int64, void*, int);                 // BGSSaveLoadManager::AddSaveGame
void FUN_140cf8470(void*);                                // SavefileMetadata::~SavefileMetadata
void FUN_140cf97d0(void*, const char*);                   // SavefileMetadata::FillDataFromFileName
void FUN_140cffc70(const char*, unsigned int);            // BGSSaveLoadStatsMap::OutputSaveLoadStats
void FUN_140d96fc0(unsigned __int64);                     // Actor::FadeIn
void FUN_142936d38(__int64, int, int);                    // memset_0

struct BGSSaveLoadFile
{
    char pSaveFileName[260];  // 0x0
};

struct BGSSaveLoadManager
{
    char pad00[0x20];                        // 0x00
    bool bIsSaveListBuilt;                   // 0x20
    char pad21[3];                           // 0x21
    unsigned int iSaveGameCount;             // 0x24
    unsigned int iCurrentSaveGameNumber;     // 0x28
    char pad2c[4];                           // 0x2c
    unsigned __int64 SaveGameListBuildID;    // 0x30
    unsigned int uiCurrentAutoSaveNumber;    // 0x38
    bool bSimulatedMode;                     // 0x3c
    bool bAutosaveDisabledForDiskspace;      // 0x3d
    char pad3e[2];                           // 0x3e
    unsigned int uiQueuedTasks;              // 0x40
    unsigned int SaveOperationDelayCounter;  // 0x44
    void* pQueuedEntryToLoad;                // 0x48
    unsigned __int64 uiLastSaveTime;         // 0x50
    bool bSavingAllowed;                     // 0x58
    char pad59[7];                           // 0x59
    char* pMostRecentSaveGame;               // 0x60
    int iMostRecentSaveGameDeviceID;         // 0x68
    char pad6c[0xc4];                        // 0x6c
    BGSSaveLoadFile* pSaveLoadFile;          // 0x130
};

struct SavefileMetadataString  // BSStringT<char,-1,DynamicMemoryManagementPol>
{
    char* pString;             // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xa
};

struct SavefileMetadata
{
    char FileNameA[260];                 // 0x000
    struct
    {
        unsigned int dwLowDateTime;      // 0x104  (_FILETIME)
        unsigned int dwHighDateTime;     // 0x108
    } CreationTimestamp;
    unsigned int pad_10c;               // 0x10c
    unsigned __int64 PlayerLevel;        // 0x110
    unsigned int FilenameVersion;        // 0x118
    unsigned int SaveGameNumber;         // 0x11c
    unsigned __int64 PlayerID;           // 0x120
    SavefileMetadataString PlayerName;   // 0x128
    SavefileMetadataString PlayerLocID;  // 0x138
    SavefileMetadataString PlayTime;     // 0x148
    bool IsValid;                        // 0x158
    bool HasSaveNumber;                  // 0x159
    bool NeedsSync;                      // 0x15a
    bool Modded;                         // 0x15b
    bool Survival;                       // 0x15c
};

extern "C" bool FUN_140ced400(BGSSaveLoadManager* apThis, BGSSaveLoadFile* apFile,
                              int aiDeviceID, unsigned int auiOutputStats, bool abCompress)
{
    BGSSaveLoadFile* file = apFile;
    bool isAutoSave = apFile != nullptr && _strnicmp(apFile->pSaveFileName, DAT_142ca6ee8, 8) == 0;
    bool isQuickSave = apFile != nullptr && _strnicmp(apFile->pSaveFileName, DAT_142ce3118, 9) == 0;
    bool isExitSave = apFile != nullptr && _strnicmp(apFile->pSaveFileName, DAT_142ce30e8, 8) == 0;
    bool clearDiskspaceFlag = isAutoSave || (apThis->uiQueuedTasks & 2) != 0;

    FUN_140d96fc0(DAT_145aa4388);

    char pgeneratedFileName[272];
    if (apFile == nullptr)
    {
        FUN_140cef520((__int64)apThis, pgeneratedFileName, false, 0);
        file = (BGSSaveLoadFile*)pgeneratedFileName;
    }

    char pfileNameCopy[272];
    strcpy_s(pfileNameCopy, 0x104, file->pSaveFileName);

    unsigned int notesSize = *(unsigned int*)(DAT_145a73360 + 0x330);
    FUN_140cf1e50((__int64)apThis);
    FUN_140cdd220(DAT_145a73360);

    if (apFile == nullptr)
    {
        FUN_140cf1fa0((__int64)apThis);
        return false;
    }

    if (clearDiskspaceFlag)
        apThis->bAutosaveDisabledForDiskspace = false;
    FUN_140cf2b00((__int64)apThis, (__int64)apFile);
    FUN_140cde4f0(DAT_145a73360, (__int64)apFile, abCompress);
    FUN_140cf1fa0((__int64)apThis);

    if (auiOutputStats != 0)
    {
        char pfullFileName[272];
        FUN_140cecb70((__int64)apThis, file->pSaveFileName, pfullFileName, false);
        FUN_140cffc70(pfullFileName, auiOutputStats);
    }

    FUN_140ce9f50(DAT_145a73360 + 0x320, notesSize);

    if (apFile != apThis->pSaveLoadFile && apThis->bIsSaveListBuilt)
    {
        SavefileMetadata nameParser;
        nameParser.PlayerLevel = 0;
        nameParser.FilenameVersion = 0;
        nameParser.SaveGameNumber = 0;
        nameParser.PlayerID = 0;
        nameParser.PlayerName.pString = nullptr;
        nameParser.PlayerName.sLen = 0;
        nameParser.PlayerName.sMaxLen = 0;
        nameParser.PlayerLocID.pString = nullptr;
        nameParser.PlayerLocID.sLen = 0;
        nameParser.PlayerLocID.sMaxLen = 0;
        nameParser.PlayTime.pString = nullptr;
        nameParser.PlayTime.sLen = 0;
        nameParser.PlayTime.sMaxLen = 0;
        nameParser.IsValid = false;
        nameParser.HasSaveNumber = false;
        nameParser.NeedsSync = false;
        nameParser.Modded = false;
        nameParser.Survival = false;
        FUN_142936d38((__int64)nameParser.FileNameA, 0, 0x104);
        FUN_140cf97d0(&nameParser, pfileNameCopy);
        FUN_140cf2e10((__int64)apThis, &nameParser, aiDeviceID);
        FUN_140cf8470(&nameParser);
    }

    if (!isQuickSave && !isAutoSave && !isExitSave)
        ++apThis->iCurrentSaveGameNumber;

    FUN_140cf0060((__int64)apThis, pfileNameCopy, aiDeviceID);
    apThis->uiLastSaveTime = GetTickCount64();
    return true;
}
}   // namespace f4m_140ced400

// @f4 0x140ced6a0
namespace f4m_140ced6a0 {
struct Item;

// src: reasoned name
struct Owner {
    char unknown000[0x130];
    Item* current;

    bool FUN_140ced6a0(Item* item);
};

void FUN_140cecd40(Owner* owner, Item* item, bool notify);

// Switches to the item unless it is already current.
bool Owner::FUN_140ced6a0(Item* item)
{
    if (item != current)
        FUN_140cecd40(this, item, true);
    return true;
}
}   // namespace f4m_140ced6a0

// @f4 0x140ced6d0
namespace f4m_140ced6d0 {
void FUN_140cf3a70(void* first, void* second, void* third, void* fourth, bool fifth, bool sixth);

// Forwards all six arguments unchanged to the shared routine.
void FUN_140ced6d0(void* first, void* second, void* third, void* fourth, bool fifth, bool sixth)
{
    FUN_140cf3a70(first, second, third, fourth, fifth, sixth);
}
}   // namespace f4m_140ced6d0

// @f4 0x140cedf20
namespace f4m_140cedf20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0;
    uint8_t pade1[0x37];
    unsigned char m118;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct StackObj158
{
    int m0;
    unsigned char m4;
};

extern Object2* DAT_1458cec18;
extern unsigned char DAT_145a64390[];
extern void* DAT_145a642f0;
void* FUN_140a57850(void*, void*);
unsigned char FUN_140ced1d0(void*, void*, int, int, unsigned char);
unsigned char FUN_140cee3d0(void*);
void* FUN_140cef520(void*, void*, int, int);
void* FUN_140cfafe0(void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_141b41fc0(void*, void*);

void FUN_140cedf20(Object* apArg1)
{
    unsigned char tmp[272];
    StackObj158 tmp2;
    unsigned char result = FUN_140cee3d0(apArg1);
    if (result != 0)
    {
        FUN_140cef520(apArg1, tmp, 0, 2);
        FUN_141b41ed0(&apArg1->me0, &apArg1->m118);
        unsigned char result4 = FUN_140ced1d0(apArg1, tmp, -1, 0, 0);
        if (result4 != 0)
        {
            void* result5 = FUN_141b41d40(&tmp2, tmp);
            FUN_141b41fc0(&apArg1->m118, result5);
            FUN_141b41e60(&tmp2);
        }
        return;
    }
    tmp2.m0 = 7;
    tmp2.m4 = 1;
    if (DAT_145a642f0 == 0)
    {
        void* result8 = FUN_140a57850(DAT_145a64390, &DAT_1458cec18->m10);
        DAT_145a642f0 = result8;
    }
    void* HOLE_e3 = (uint8_t*)DAT_145a642f0 + 0x10;
    FUN_140cfafe0(HOLE_e3, &tmp2);
}
}   // namespace f4m_140cedf20
