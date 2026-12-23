// src/f4staging/f4blk_140ce0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>

// @f4 0x140cec070
namespace f4m_140cec070 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cec070(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cec070

// @f4 0x140cec140
namespace f4m_140cec140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cec140(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cec140

// @f4 0x140cec160
namespace f4m_140cec160 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cec160(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cec160

// @f4 0x140cec1b0
namespace f4m_140cec1b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cec1b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cec1b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cec1b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140cec1b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140cec1b0(void* context, Entry140cec1b0** item)
{
    EntryManager140cec1b0* manager = DAT_1438ccfd0;
    Entry140cec1b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cec1b0

// @f4 0x140cec200
namespace f4m_140cec200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cec200(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cec200

// @f4 0x140cec3b0
namespace f4m_140cec3b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cec3b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cec3b0

// @f4 0x140cec400
namespace f4m_140cec400 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cec400(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cec400

// @f4 0x140cec450
namespace f4m_140cec450 {
void FUN_140cec500(char*);
extern void* DAT_142c172a0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cec450(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x50));
    if (value1 != 0) {
        char* m2;
        m2 = arg0;
        uint32_t m3;
        m3 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg1));
        for (;;) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x58));
            uint32_t value5 = m3 | 0xffffffff;
            reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(DAT_142c172a0)(value4, value5, 0);
            FUN_140cec500(arg0);
            uint8_t value8 = *reinterpret_cast<uint8_t*>((arg0 + 0x50));
            if (value8 == 0) {
                break;
            }
            continue;
        }
    }
    return 0;
}
}   // namespace f4m_140cec450

// @f4 0x140cec490
namespace f4m_140cec490 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Waiter_140cec490
{
    virtual void Unknown00();
    virtual bool Poll(void* arg);       // 0x08
};

struct Owner_140cec490
{
    char pad00[0x58];
    void* event;                        // 0x58
    char pad60[0x20];
    Waiter_140cec490 waiter;            // 0x80

    void FUN_140cec490(void* arg);
};

void Owner_140cec490::FUN_140cec490(void* arg)
{
    while (!waiter.Poll(arg))
    {
    }
    SetEvent(event);
}
}   // namespace f4m_140cec490

// @f4 0x140ceca80
namespace f4m_140ceca80 {
struct Object{virtual ~Object();};extern Object* DAT_145a735c8;void FUN_140ceca80(){delete DAT_145a735c8;DAT_145a735c8=0;}
}   // namespace f4m_140ceca80

// @f4 0x140cecab0
namespace f4m_140cecab0 {
extern char DAT_145edb640[];
extern char* DAT_1436d5168;
extern void* DAT_142c17160;
extern void* DAT_142c17918;
extern void* DAT_142c17fe0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cecab0(void* arg0, void* arg1)
{
    reinterpret_cast<void (*)(void*, uint32_t, char*)>(DAT_142c17fe0)(arg1, 0x104, DAT_145edb640);
    char* value2 = DAT_1436d5168;
    reinterpret_cast<void (*)(void*, uint32_t, char*)>(DAT_142c17918)(arg1, 0x104, value2);
    reinterpret_cast<void (*)(void*, uint32_t)>(DAT_142c17160)(arg1, 0);
}
}   // namespace f4m_140cecab0

// @f4 0x140cecb00
namespace f4m_140cecb00 {
void FUN_140cecb00(void* object, const char* source, char* buffer)
{
    strcpy_s(buffer, 0x104, source);
    size_t length = strlen(buffer);
    if (length < 4 || _stricmp(buffer + length - 4, ".fos") != 0)
        strcat_s(buffer, 0x104, ".fos");
}
}   // namespace f4m_140cecb00

// @f4 0x140cecb70
namespace f4m_140cecb70 {
extern "C" {
__declspec(dllimport) errno_t strcpy_s(char* dst, size_t count, const char* src);
__declspec(dllimport) errno_t strcat_s(char* dst, size_t count, const char* src);
__declspec(dllimport) int _stricmp(const char* lhs, const char* rhs);
__declspec(dllimport) int CreateDirectoryA(const char* path, void* security);
}

extern char DAT_145edb640[];
extern char* DAT_1436d5168;

class BGSSaveLoadManager {
public:
    void GetFullPath(char const* apFileName, char* apFullPath, bool abWrite);
};

// Builds the complete save-file path from a file name and the saves directory.
// src: PC_PDB_2019 0x140cecb70
void BGSSaveLoadManager::GetFullPath(char const* apFileName, char* apFullPath, bool abWrite)
{
    char pfileName[260];
    char psavesDirectory[260];

    strcpy_s(pfileName, sizeof(pfileName), apFileName);
    size_t nameLength = strlen(pfileName);
    if (nameLength < 4 || _stricmp(pfileName + nameLength - 4, ".fos") != 0)
        strcat_s(pfileName, sizeof(pfileName), ".fos");

    strcpy_s(psavesDirectory, sizeof(psavesDirectory), DAT_145edb640);
    strcat_s(psavesDirectory, sizeof(psavesDirectory), DAT_1436d5168);
    CreateDirectoryA(psavesDirectory, nullptr);

    strcpy_s(apFullPath, sizeof(psavesDirectory), psavesDirectory);
    strcat_s(apFullPath, sizeof(psavesDirectory), pfileName);
    if (abWrite)
        strcat_s(apFullPath, sizeof(psavesDirectory), ".tmp");
}
}   // namespace f4m_140cecb70

// @f4 0x140cecc80
namespace f4m_140cecc80 {
extern "C" __declspec(dllimport) int _access(const char*,int);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char*);
struct File{void FUN_140cda690(const char*);void FUN_140cda490();};
File* FUN_140cda5d0(const char*,bool,unsigned);
struct Manager{void FUN_140cecb70(const char*,char*,bool);File* FUN_140cecc80(const char*,bool,int,int);};
File* Manager::FUN_140cecc80(const char* name,bool write,int bufferType,int device){char fullPath[260];FUN_140cecb70(name,fullPath,write);unsigned bufferSize;if(bufferType==0)bufferSize=0x10000;else if(bufferType==1)bufferSize=0x200000;else bufferSize=0x10000;if(write){if(_access(fullPath,0)!=-1)DeleteFileA(fullPath);}File* file=FUN_140cda5d0(fullPath,write,bufferSize);if(file){file->FUN_140cda690(name);file->FUN_140cda490();}return file;}
}   // namespace f4m_140cecc80

// @f4 0x140cecd40
#pragma push_macro("FILE_ATTRIBUTE_READONLY")
#pragma push_macro("MAX_PATH")
namespace f4m_140cecd40 {
// Save-file backup rotation: before a save is written, the existing file and its
// older ".bak", ".bak.bak", ... copies are shifted one step down the chain.

#define MAX_PATH 260
#define FILE_ATTRIBUTE_READONLY 0x00000001

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char* fileName);
extern "C" __declspec(dllimport) int __stdcall SetFileAttributesA(const char* fileName, unsigned long attributes);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* fileName);

struct MemoryManager;
struct SaveLoadManager;

extern MemoryManager DAT_1438cc980;  // the game heap
extern int DAT_1438cce00;            // heap init state (2 = ready)
extern int DAT_143789bd0;            // number of backup copies to keep

void FUN_140cda3c0(char* fileName);
void FUN_141b0f450(MemoryManager* heap, int* initState);
void FUN_141b0f2e0(MemoryManager* heap, void* block, bool aligned);
void FUN_140cecb70(SaveLoadManager* manager, const char* fileName, char* fullPath, bool forSave);

void FUN_140cecd40(SaveLoadManager* manager, char* fileName, bool rotateBackups)
{
    char nameCopy[MAX_PATH];
    strcpy_s(nameCopy, MAX_PATH, fileName);

    if (fileName) {
        FUN_140cda3c0(fileName);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, fileName, false);
    }

    if (rotateBackups) {
        char fullPath[MAX_PATH];
        FUN_140cecb70(manager, nameCopy, fullPath, rotateBackups);

        // the path without its 4-character extension
        char basePath[MAX_PATH];
        strcpy_s(basePath, MAX_PATH, fullPath);
        basePath[strlen(basePath) - 4] = '\0';

        for (int level = DAT_143789bd0 - 1; level >= 0; --level) {
            char source[MAX_PATH];
            strcpy_s(source, MAX_PATH, basePath);
            for (int i = 0; i < level; ++i) {
                strcat_s(source, MAX_PATH, ".bak");
            }

            char target[MAX_PATH];
            strcpy_s(target, MAX_PATH, source);
            strcat_s(target, MAX_PATH, ".bak");

            if (_access(source, 0) != -1) {
                if (_access(target, 0) != -1) {
                    SetFileAttributesA(target, GetFileAttributesA(target) & ~FILE_ATTRIBUTE_READONLY);
                    DeleteFileA(target);
                }
                rename(source, target);
            }
        }

        rename(fullPath, basePath);
        strcpy_s(fullPath, MAX_PATH, basePath);
    }
}
}   // namespace f4m_140cecd40
#pragma pop_macro("FILE_ATTRIBUTE_READONLY")
#pragma pop_macro("MAX_PATH")

// @f4 0x140cecf50
namespace f4m_140cecf50 {
extern "C" {
__declspec(dllimport) int strcpy_s(char*, size_t, const char*);
__declspec(dllimport) int strcat_s(char*, size_t, const char*);
__declspec(dllimport) int _stricmp(const char*, const char*);
__declspec(dllimport) int CreateDirectoryA(const char*, void*);
__declspec(dllimport) int DeleteFileA(const char*);
}

extern const char DAT_142d38024[];   // "-SAVE-"
extern const char DAT_142d38040[];   // ".fos"
extern char DAT_145edb640[];         // personal path
extern const char* DAT_1436d5168;    // local save path
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char*, unsigned*);
void FUN_141b0f2e0(void*, void*, bool);

struct BSSaveDataSystemUtility
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int GetSaveDataEntries(const char*, void*, int);
};
BSSaveDataSystemUtility* FUN_14292c110(void);

struct BGSSaveLoadManager
{
    char pad00[0x60];
    char* pMostRecentSaveGame;       // 0x60
    char pad68[0xc0];
    bool bHasSaveData;               // 0x128

    void DeleteSaveFile(const char*, int, bool);
};

void BGSSaveLoadManager::DeleteSaveFile(const char* apFileName, int aiDeviceID, bool abSkipRemainingSavesCheck) // src: PC_PDB_2019 0x140cecf50
{
    char Destination[272];
    char PathName[272];
    char pfullFileName[272];

    strcpy_s(Destination, 0x104, apFileName);
    size_t nameLength = strlen(Destination);
    if (nameLength < 4 || _stricmp(Destination + nameLength - 4, DAT_142d38040) != 0)
        strcat_s(Destination, 0x104, DAT_142d38040);

    strcpy_s(PathName, 0x104, DAT_145edb640);
    strcat_s(PathName, 0x104, DAT_1436d5168);
    CreateDirectoryA(PathName, nullptr);

    strcpy_s(pfullFileName, 0x104, PathName);
    strcat_s(pfullFileName, 0x104, Destination);
    DeleteFileA(pfullFileName);

    char* mostRecentSaveGame = pMostRecentSaveGame;
    if (mostRecentSaveGame != nullptr && *mostRecentSaveGame != 0)
    {
        if (strcmp(apFileName, mostRecentSaveGame) == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, mostRecentSaveGame, false);
            pMostRecentSaveGame = nullptr;
        }
    }

    if (!abSkipRemainingSavesCheck)
    {
        BSSaveDataSystemUtility* utility = FUN_14292c110();
        bHasSaveData = utility->GetSaveDataEntries(DAT_142d38024, nullptr, 0) != 0;
    }
}
}   // namespace f4m_140cecf50
