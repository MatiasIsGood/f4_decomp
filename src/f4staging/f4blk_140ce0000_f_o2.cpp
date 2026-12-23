// src/f4staging/f4blk_140ce0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140cef260
namespace f4m_140cef260 {
uint64_t FUN_140ceeb90();
uint64_t FUN_140cf4f10(uint64_t, uint8_t);

uint64_t FUN_140cef260(uint64_t arg1)
{
    FUN_140ceeb90();
    const uint64_t callResult2 = FUN_140cf4f10(arg1 + 0x8, 1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    return callResult2;
}
}   // namespace f4m_140cef260

// @f4 0x140cef290
namespace f4m_140cef290 {
// The Win32 string and file APIs used here.  src: reasoned name
extern "C" {
__declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t count, const char* source);
__declspec(dllimport) int __cdecl strcat_s(char* dest, size_t count, const char* source);
__declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* security);
__declspec(dllimport) void* __stdcall FindFirstFileA(const char* pattern, void* findData);
__declspec(dllimport) int __stdcall FindClose(void* handle);
}

// The base folder the save path is built from.  src: reasoned name
extern "C" char DAT_145edb640[];

// The save-folder name ("Saves\\").  src: reasoned name
extern "C" char* DAT_1436d5168;

// The file wildcard ("*").  src: reasoned name
extern "C" char DAT_142c4be78[];

// The Win32 find data record.  src: reasoned name
struct FindData {
    char bytes[0x140];
};

// Creates the save folder if needed and reports whether it holds a save file.
// src: reasoned name
bool HasSaveFile()
{
    char path[0x104];
    strcpy_s(path, 0x104, DAT_145edb640);
    strcat_s(path, 0x104, DAT_1436d5168);
    CreateDirectoryA(path, NULL);
    strcat_s(path, 0x104, DAT_142c4be78);
    strcat_s(path, 0x104, ".fos");

    FindData findData;
    void* handle = FindFirstFileA(path, &findData);
    FindClose(handle);
    return handle != (void*)-1;
}
}   // namespace f4m_140cef290

// @f4 0x140cef340
namespace f4m_140cef340 {
uint64_t FUN_140cf4f10(uint64_t, uint8_t);

uint64_t FUN_140cef340(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_140cf4f10((arg1 + 8), 1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    return callResult1;
}
}   // namespace f4m_140cef340

// @f4 0x140cef370
namespace f4m_140cef370 {
struct BGSSaveLoadFileEntry {  // src: PDB 1.10.155
    char* pFileName;
};

extern "C" {
extern const char DAT_142d38020[];  // "-_"
void FUN_142936d38(void*, int, unsigned __int64);
void FUN_140cf97d0(void*, const char*);
void FUN_140cf8470(void*);
unsigned __int64 FUN_140cf3350(const char*);
void FUN_140cf5f60(void*, BGSSaveLoadFileEntry**);
void FUN_140ceeb90(void*, unsigned __int64);
void FUN_140cf1be0(void*, unsigned __int64);
}

// SavefileMetadata  // src: PDB 1.10.155
struct __declspec(align(4)) SavefileMetadata {
    char FileNameA[260];
    unsigned int CreationTimestampLow;
    unsigned int CreationTimestampHigh;
    unsigned __int64 PlayerLevel;
    unsigned int FilenameVersion;
    unsigned int SaveGameNumber;
    unsigned __int64 PlayerID;
    char* PlayerNameString;
    unsigned short PlayerNameLength;
    unsigned short PlayerNameCapacity;
    unsigned char PlayerNamePadding[4];
    char* PlayerLocIdString;
    unsigned short PlayerLocIdLength;
    unsigned short PlayerLocIdCapacity;
    unsigned char PlayerLocIdPadding[4];
    char* PlayTimeString;
    unsigned short PlayTimeLength;
    unsigned short PlayTimeCapacity;
    unsigned char PlayTimePadding[4];
    bool IsValid;
    bool HasSaveNumber;
    bool NeedsSync;
    bool Modded;
    bool Survival;

    ~SavefileMetadata() { FUN_140cf8470(this); }
};

struct __declspec(align(8)) SaveGameList {  // src: PDB 1.10.155
    BGSSaveLoadFileEntry** pEntries;
    unsigned int uiAllocSize;
    unsigned int pad0c;
    unsigned int iSize;
    unsigned int pad14;
};

struct BGSSaveLoadManager {  // src: PDB 1.10.155
    void* vftable;
    SaveGameList SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    unsigned int pad2c;
    unsigned __int64 SaveGameListBuildID;

    void RemoveSaveGame(BGSSaveLoadFileEntry* apFileEntry);  // src: PDB 1.10.155
};

void BGSSaveLoadManager::RemoveSaveGame(BGSSaveLoadFileEntry* apFileEntry) {  // src: PDB 1.10.155
    if (!this->bIsSaveListBuilt)
        return;

    SavefileMetadata nameParser;
    BGSSaveLoadFileEntry* entry = apFileEntry;

    nameParser.PlayerLevel = 0;
    nameParser.FilenameVersion = 0;
    nameParser.SaveGameNumber = 0;
    nameParser.PlayerID = 0;
    nameParser.PlayerNameString = nullptr;
    nameParser.PlayerNameLength = 0;
    nameParser.PlayerNameCapacity = 0;
    nameParser.PlayerLocIdString = nullptr;
    nameParser.PlayerLocIdLength = 0;
    nameParser.PlayerLocIdCapacity = 0;
    nameParser.PlayTimeString = nullptr;
    nameParser.PlayTimeLength = 0;
    nameParser.PlayTimeCapacity = 0;
    nameParser.IsValid = false;
    nameParser.HasSaveNumber = false;
    nameParser.NeedsSync = false;
    nameParser.Modded = false;
    nameParser.Survival = false;
    FUN_142936d38(&nameParser, 0, 0x104);

    FUN_140cf97d0(&nameParser, entry->pFileName);
    unsigned __int64 playerID = nameParser.PlayerID;
    if (playerID == 0)
    {
        playerID = 0;
        if (nameParser.FileNameA[0] != 0)
        {
            const char* separator = strpbrk(nameParser.FileNameA, DAT_142d38020);
            if (separator != nullptr)
                playerID = FUN_140cf3350(separator + 1);
        }
    }

    FUN_140cf5f60(&this->SaveGameListA, &apFileEntry);

    bool needRebuild = !this->bIsSaveListBuilt;
    unsigned int count = this->SaveGameListA.iSize;
    unsigned __int64 buildID = this->SaveGameListBuildID;
    this->iSaveGameCount = count;
    if (needRebuild || buildID != playerID)
        FUN_140ceeb90(this, playerID);
    if (this->SaveGameListA.iSize == 0)
        FUN_140cf1be0(this, playerID);
    if (playerID != buildID)
        FUN_140ceeb90(this, buildID);
}
}   // namespace f4m_140cef370

// @f4 0x140cef4a0
namespace f4m_140cef4a0 {
// BGSSaveLoadManager  // src: PDB 1.10.155
struct BGSSaveLoadManager
{
    char Reserved0[0x18];          // vtable pointer and SaveGameListA up to iSize
    uint32_t iSize;                // SaveGameListA.iSize  // src: PDB 1.10.155
    char Reserved1C[4];
    bool bIsSaveListBuilt;         // src: PDB 1.10.155
    char Reserved21[0xF];
    uint64_t SaveGameListBuildID;  // src: PDB 1.10.155
};

// BGSSaveLoadManager::BuildSaveGameList  // src: PDB 1.10.155
extern void FUN_140ceeb90(BGSSaveLoadManager* aThis, uint64_t aPlayerID);

// BGSSaveLoadManager::RemovePlayerID  // src: PDB 1.10.155
extern void FUN_140cf1be0(BGSSaveLoadManager* aThis, uint64_t aPlayerID);

// BGSSaveLoadManager::UpdatePlayerIDUsed  // src: PDB 1.10.155
bool FUN_140cef4a0(BGSSaveLoadManager* aThis, uint64_t aPlayerID)
{
    uint64_t buildID = aThis->SaveGameListBuildID;
    bool result = false;
    if (!aThis->bIsSaveListBuilt || buildID != aPlayerID)
        FUN_140ceeb90(aThis, aPlayerID);
    if (aThis->iSize == 0)
    {
        FUN_140cf1be0(aThis, aPlayerID);
        result = true;
    }
    if (aPlayerID != buildID)
        FUN_140ceeb90(aThis, buildID);
    return result;
}
}   // namespace f4m_140cef4a0

// @f4 0x140cefa90
namespace f4m_140cefa90 {
extern char DAT_142d381d8[];

void FUN_140cefa90(void* unused, char* text)
{
    size_t length = strlen(text);
    uint32_t index = 0;
    if (length != 0)
    {
        do
        {
            uint32_t pos = index;
            char current = text[pos];
            if (current < 0)
            {
                text[pos] = ' ';
            }
            else if (strchr(DAT_142d381d8, current) != 0)
            {
                text[pos] = (text[pos] == '"') ? (char)(0x27) : ' ';
            }
            ++index;
        } while ((size_t)index < length);
    }
}
}   // namespace f4m_140cefa90

// @f4 0x140cefb30
namespace f4m_140cefb30 {
extern char DAT_142ce305c[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char FUN_140cefb30(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned int r0 = (unsigned int)_strnicmp((const char*)auiArg0, (const char*)DAT_142ce305c, 4);
	if (!(unsigned int)r0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140cefb30

// @f4 0x140cefb70
namespace f4m_140cefb70 {
extern char DAT_142ca6ee8[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char FUN_140cefb70(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned int r0 = (unsigned int)_strnicmp((const char*)auiArg0, (const char*)DAT_142ca6ee8, 8);
	if (!(unsigned int)r0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140cefb70

// @f4 0x140cefbb0
namespace f4m_140cefbb0 {
extern char DAT_142ce30e8[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char FUN_140cefbb0(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned int r0 = (unsigned int)_strnicmp((const char*)auiArg0, (const char*)DAT_142ce30e8, 8);
	if (!(unsigned int)r0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140cefbb0

// @f4 0x140cefbf0
namespace f4m_140cefbf0 {
extern char DAT_142ce3118[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char FUN_140cefbf0(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned int r0 = (unsigned int)_strnicmp((const char*)auiArg0, (const char*)DAT_142ce3118, 9);
	if (!(unsigned int)r0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140cefbf0

// @f4 0x140cefcc0
namespace f4m_140cefcc0 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);

extern "C" const char DAT_142ce305c[];
extern "C" const char DAT_142ca6ee8[];
extern "C" const char DAT_142ce3118[];
extern "C" const char DAT_142ce30e8[];

extern "C" bool FUN_140cefcc0(void* self, const char* name)
{
    if (name != nullptr) {
        if (_strnicmp(name, DAT_142ce305c, 4) != 0) {
            if (_strnicmp(name, DAT_142ca6ee8, 8) != 0) {
                if (_strnicmp(name, DAT_142ce3118, 9) != 0) {
                    if (_strnicmp(name, DAT_142ce30e8, 8) != 0) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140cefcc0

// @f4 0x140cefd50
namespace f4m_140cefd50 {
char* FUN_1403f6b80(char*);
char* FUN_1401b2e10(char*);
extern char* DAT_145aa4388;
extern void* DAT_142c17fe0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cefd50(char* arg0, char* arg1)
{
    char* value1 = DAT_145aa4388;
    char* result2 = FUN_1403f6b80(value1);
    char* result3 = FUN_1401b2e10(result2);
    reinterpret_cast<void (*)(char*, uint32_t, char*)>(DAT_142c17fe0)(arg1, 0x104, result3);
}
}   // namespace f4m_140cefd50

// @f4 0x140cefd90
namespace f4m_140cefd90 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

extern const char* DAT_143731c78;
extern const char* DAT_143731c90;
extern const char* DAT_143731ca8;
extern const char* DAT_143731cc0;
extern const char* DAT_143731cd8;
extern const char* DAT_143731cf0;

struct PlayTimeHolder
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00;
    uint64_t lastTick;      // C08
    uint64_t playTimeMs;    // C10
    uint64_t unkC18, unkC20, unkC28, unkC30, unkC38, unkC40, unkC48, unkC50;
    uint64_t unkC58, unkC60, unkC68, unkC70, unkC78, unkC80, unkC88, unkC90;
    uint64_t unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8, unkCD0;
    uint64_t unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10;
    uint64_t unkD18, unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50;
    uint64_t unkD58, unkD60, unkD68, unkD70, unkD78, unkD80, unkD88, unkD90;
    uint64_t unkD98, unkDA0, unkDA8, unkDB0, unkDB8, unkDC0, unkDC8, unkDD0;
    uint64_t unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint16_t unkE00;
    uint8_t flagsE02;


    bool IsTimerPaused() const { return (flagsE02 & 0x20) != 0; }

    void ResetTick()
    {
        if (!IsTimerPaused())
            lastTick = GetTickCount64();
    }

    void UpdatePlayTime()
    {
        if (!IsTimerPaused())
        {
            playTimeMs += GetTickCount64() - lastTick;
            ResetTick();
        }
    }
};

extern PlayTimeHolder* DAT_145aa4388;

struct PlayTimeFormatter
{
    void FormatPlayTime(char* buffer);
};

// Writes the accumulated play time as days, hours and minutes.
void PlayTimeFormatter::FormatPlayTime(char* buffer)  // src: reasoned name, formats the accumulated play time
{
    PlayTimeHolder* holder = DAT_145aa4388;
    holder->UpdatePlayTime();

    uint64_t ms = holder->playTimeMs;
    uint64_t days = ms / 86400000;
    ms %= 86400000;
    uint64_t hours = ms / 3600000;
    ms %= 3600000;
    uint64_t minutes = ms / 60000;

    FormatTextBuffer(buffer, 260, "%u%s.%u%s.%u%s.%u%s.%u%s.%u%s",
        (unsigned int)days, DAT_143731c78,
        (unsigned int)hours, DAT_143731c90,
        (unsigned int)minutes, DAT_143731ca8,
        (unsigned int)days, DAT_143731cc0,
        (unsigned int)hours, DAT_143731cd8,
        (unsigned int)minutes, DAT_143731cf0);
}
}   // namespace f4m_140cefd90

// @f4 0x140cefed0
namespace f4m_140cefed0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

struct GameTimer_145aa4388
{
    char pad00[0xc08];
    unsigned __int64 uiLastTick;        // 0xc08
    unsigned __int64 uiPlayTimeMS;      // 0xc10
    char padc18[0xe02 - 0xc18];
    uint8_t ucFlags;                    // 0xe02
};

extern GameTimer_145aa4388* DAT_145aa4388;

class BGSSaveLoadManager
{
public:
    void GetPlayTimeStringNice(char* apPlayTimeString);
};

// src: PC_PDB_2019 0x140cefed0
void BGSSaveLoadManager::GetPlayTimeStringNice(char* apPlayTimeString)
{
    GameTimer_145aa4388* timer = DAT_145aa4388;
    if (!(timer->ucFlags & 0x20))
    {
        timer->uiPlayTimeMS += GetTickCount64() - timer->uiLastTick;
        if (!(timer->ucFlags & 0x20))
            timer->uiLastTick = GetTickCount64();
    }
    unsigned __int64 ms = timer->uiPlayTimeMS;
    unsigned __int64 days = ms / 86400000;
    ms -= days * 86400000;
    unsigned __int64 hours = ms / 3600000;
    ms -= hours * 3600000;
    unsigned __int64 minutes = ms / 60000;
    BSsprintf(apPlayTimeString, 0x104, "%02u%02u%02u", (unsigned int)days, (unsigned int)hours, (unsigned int)minutes);
}
}   // namespace f4m_140cefed0

// @f4 0x140ceffc0
namespace f4m_140ceffc0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct FILETIME_ { uint32_t lo; uint32_t hi; };
struct SYSTEMTIME_ {
    uint16_t wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const FILETIME_*, SYSTEMTIME_*);

void FUN_140ce9630(FILETIME_* out);

void FUN_140ceffc0(void* unused, char* buffer)
{
    FILETIME_ ft;
    SYSTEMTIME_ st;
    FUN_140ce9630(&ft);
    FileTimeToSystemTime(&ft, &st);
    FormatTextBuffer(buffer, 0x104, "%u%02u%02u%02u%02u%02u", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
}
}   // namespace f4m_140ceffc0
