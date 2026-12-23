// src/f4staging/f4blk_140cf0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x140cf3050
namespace f4m_140cf3050 {
extern "C" void* DAT_145a642f0;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a64390;
extern "C" void* FUN_140a57850(void* a, void* b);
extern "C" void FUN_140cfafe0(void* self, void* arg);

extern "C" void FUN_140cf3050(void* self, uint32_t value)
{
    struct {
        uint32_t value;
        uint8_t flag;
    } arg;
    arg.value = value;
    arg.flag = 1;
    void* p = DAT_145a642f0;
    if (p == nullptr) {
        p = FUN_140a57850(&DAT_145a64390, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a642f0 = p;
    }
    FUN_140cfafe0(static_cast<uint8_t*>(p) + 0x10, &arg);
}
}   // namespace f4m_140cf3050

// @f4 0x140cf30a0
namespace f4m_140cf30a0 {
// src: reasoned from the save and load cleanup, callback, and completion flag.
struct SaveLoadState {
    // Unidentified state preceding the completion fields.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    bool cleanupComplete;
    void (*completionCallback)(uint32_t result, const void* context);

    // Unidentified state between the callback and the buffer fields.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    uint32_t bufferCount;
    uint32_t : 32;
    uint64_t : 64;
    void* buffer;
};

// src: reasoned from the two values passed with the notification.
struct SaveLoadNotification {
    uint32_t kind;
    bool completed;
};

// src: reasoned from the embedded objects passed to initialization and dispatch.
struct SaveLoadNotificationSource {
    uint64_t : 64;
};

struct SaveLoadNotificationContext {
    uint64_t : 64;
};

struct SaveLoadNotificationRegistration {
    uint64_t : 64;
};

struct SaveLoadNotificationOwner {
    uint64_t : 64;
    uint64_t : 64;
    SaveLoadNotificationSource source;
};

struct SaveLoadContextOwner {
    uint64_t : 64;
    uint64_t : 64;
    SaveLoadNotificationContext context;
};

extern SaveLoadState* DAT_145a735c8;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern SaveLoadNotificationOwner* DAT_145a642f0;
extern SaveLoadContextOwner* DAT_1458cec18;
extern SaveLoadNotificationRegistration DAT_145a64390;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_140cf1de0(SaveLoadState* state);
void* FUN_1414813f0();
void FUN_14292c7d0(void* object, bool enabled);
SaveLoadNotificationOwner* FUN_140a57850(SaveLoadNotificationRegistration* registration,
                                        SaveLoadNotificationContext* context);
void FUN_140cfafe0(SaveLoadNotificationSource* source, const SaveLoadNotification* notification);

// src: reasoned from the buffer cleanup and completion notification.
void FUN_140cf30a0(uint32_t result, const void* context)
{
    DAT_145a735c8->bufferCount = 0;
    void* buffer = DAT_145a735c8->buffer;
    if (buffer) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(buffer, false);
        DAT_145a735c8->buffer = 0;
    }

    FUN_140cf1de0(DAT_145a735c8);
    FUN_14292c7d0(FUN_1414813f0(), false);

    if (DAT_145a735c8 && DAT_145a735c8->completionCallback) {
        DAT_145a735c8->completionCallback(result, context);
    }

    if (DAT_145a735c8) {
        DAT_145a735c8->cleanupComplete = true;
    }

    SaveLoadNotification notification = {3, true};
    if (!DAT_145a642f0) {
        DAT_145a642f0 = FUN_140a57850(&DAT_145a64390, &DAT_1458cec18->context);
    }
    FUN_140cfafe0(&DAT_145a642f0->source, &notification);
}
}   // namespace f4m_140cf30a0

// @f4 0x140cf31d0
namespace f4m_140cf31d0 {
extern "C" void FUN_140cf1de0(void* self);
extern "C" void* FUN_1414813f0();
extern "C" void FUN_14292c7d0(void* owner, uint8_t mode);
extern "C" void* DAT_145a735c8;

struct Cls_140cf31d0 {
    uint8_t unk00[0x58];
    uint8_t unk58;
    uint8_t unk59[0xd7];
    void* unk130;
    uint8_t unk138;
    uint8_t unk139;
    uint8_t unk13a[0xe];
    void (*unk148)(int, void*);
};

struct Sub_140cf31d0 {
    uint8_t unk00[0x108];
    void* unk108;
};

struct Inner_140cf31d0 {
    uint8_t unk00[0xa80];
    uint8_t unk_a80;
};

extern "C" void FUN_140cf31d0(int mode, void* arg)
{
    if (mode != 0) {
        void* p = DAT_145a735c8;
        if (p != nullptr) {
            FUN_140cf1de0(p);
        }
    } else {
        Cls_140cf31d0* p = static_cast<Cls_140cf31d0*>(DAT_145a735c8);
        if (p != nullptr) {
            p->unk139 = 1;
            Cls_140cf31d0* q = static_cast<Cls_140cf31d0*>(DAT_145a735c8);
            void* r = q->unk130;
            if (r != nullptr) {
                Sub_140cf31d0* s = static_cast<Sub_140cf31d0*>(r);
                void* t = s->unk108;
                if (t != nullptr) {
                    Inner_140cf31d0* u = static_cast<Inner_140cf31d0*>(t);
                    q->unk58 = u->unk_a80;
                }
            }
        }
    }
    void* owner = FUN_1414813f0();
    FUN_14292c7d0(owner, 0);
    Cls_140cf31d0* p = static_cast<Cls_140cf31d0*>(DAT_145a735c8);
    if (p != nullptr) {
        void (*cb)(int, void*) = p->unk148;
        if (cb != nullptr) {
            cb(mode, arg);
            p = static_cast<Cls_140cf31d0*>(DAT_145a735c8);
        }
        if (p != nullptr) {
            p->unk138 = 1;
        }
    }
}
}   // namespace f4m_140cf31d0

// @f4 0x140cf3290
namespace f4m_140cf3290 {
char* FUN_14292c110();
extern char* DAT_145a735c8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cf3290()
{
    char* result1 = FUN_14292c110();
    char* value2 = *reinterpret_cast<char**>(result1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*, const char*, uint32_t, uint32_t)>(result1))[5](result1, "-SAVE-", 0, 0);
    char* value4 = DAT_145a735c8;
    bool value5 = result3 != 0;
    *reinterpret_cast<uint8_t*>((value4 + 0x128)) = value5;
}
}   // namespace f4m_140cf3290

// @f4 0x140cf32d0
namespace f4m_140cf32d0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140cf32d0: notify the optional object, then report success.
int FUN_140cf32d0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140cf32d0

// @f4 0x140cf3300
namespace f4m_140cf3300 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140cf3300(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140cf3300

// @f4 0x140cf3350
namespace f4m_140cf3350 {
extern unsigned int DAT_143789b18; // src: PC_PDB_2019 ModdedSaveFlag
extern unsigned int DAT_143789b1c; // src: PC_PDB_2019 SurvivalSaveFlag

namespace
{
// src: PC_PDB_2019 0x140cf3350
unsigned __int64 TranslateFileIDToPlayerID(const char* apFileID)
{
    unsigned __int64 playerID = 0;
    if (apFileID && *apFileID)
    {
        char* pend = nullptr;
        playerID = _strtoui64(apFileID, &pend, 16);
        if (pend - apFileID != 8)
            playerID = 0;
        else if (pend)
        {
            if (*pend == 'S')
            {
                playerID |= static_cast<unsigned __int64>(DAT_143789b1c) << 32;
                ++pend;
            }
            if (*pend == 'M')
                playerID |= static_cast<unsigned __int64>(DAT_143789b18) << 32;
        }
    }
    return playerID;
}
}
}   // namespace f4m_140cf3350

// @f4 0x140cf3520
namespace f4m_140cf3520 {
struct OwnedObject;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern const char DAT_142c4bb83[];
extern const char DAT_142c4c170[];
extern const char DAT_142c55330[];
extern void* DAT_145a735c8;
extern void* DAT_1458cf080;
extern void* DAT_145aa4388;

struct SaveString_140cf3520 {
    uint8_t data[0x108];                  
};

struct SaveFileEntry_140cf3520 {
    uint8_t unk00[0x18];                  
    char* name;                           
    uint8_t unk20[0x44];                  
    uint8_t flag;                         
    uint8_t unk65[0x0b];                  
    SaveString_140cf3520 metadata;        
    void* unk178;                         
    uint32_t unk180;                      
};

struct SaveFile_140cf3520 {
    char name[0x100];                     
};

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

void FUN_140cda6b0(SaveFileEntry_140cf3520* entry, const char* name, int flags);
void FUN_140ce9160(SaveFile_140cf3520* file, SaveFileEntry_140cf3520* entry);
bool FUN_140cefcc0(void* manager, const char* name);
const char* FUN_140cdaa00(SaveFileEntry_140cf3520* entry);
void FUN_1400395c0(SaveString_140cf3520* str, const char* text);
void FUN_140cdad80(SaveFileEntry_140cf3520* entry);
const char* FUN_140cdaa60(SaveFileEntry_140cf3520* entry);
bool FUN_140117d00(void* handler, bool checkAll);
int FUN_140eb06b0(void* player);
void FUN_140cda780(SaveFileEntry_140cf3520* entry);

void FUN_140cf3520(SaveFile_140cf3520* file)
{
    SaveFileEntry_140cf3520 entry;
    FUN_140cda6b0(&entry, DAT_142c4bb83, 0);
    FUN_140ce9160(file, &entry);

    if (FUN_140cefcc0(DAT_145a735c8, file->name)) {
        size_t length = strlen(file->name);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        char* copy = (char*)FUN_141b0efd0(&DAT_1438cc980, length + 1, 0, false);
        strcpy_s(copy, length + 1, file->name);
        char* oldName = entry.name;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)oldName, 0);
        entry.name = copy;
    }

    entry.flag = 1;
    entry.unk178 = 0;
    entry.unk180 = 0;

    const char* playerName = FUN_140cdaa00(&entry);
    FUN_1400395c0(&entry.metadata, "name");
    FUN_1400395c0(&entry.metadata, DAT_142c4c170);
    FUN_1400395c0(&entry.metadata, playerName);
    FUN_1400395c0(&entry.metadata, DAT_142c55330);

    char* currentName = entry.name;
    if (!currentName)
        FUN_140cdad80(&entry);
    currentName = entry.name;

    FUN_1400395c0(&entry.metadata, "location");
    FUN_1400395c0(&entry.metadata, DAT_142c4c170);
    FUN_1400395c0(&entry.metadata, currentName);
    FUN_1400395c0(&entry.metadata, DAT_142c55330);

    const char* playtime = FUN_140cdaa60(&entry);
    FUN_1400395c0(&entry.metadata, "playtime");
    FUN_1400395c0(&entry.metadata, DAT_142c4c170);
    FUN_1400395c0(&entry.metadata, playtime);
    FUN_1400395c0(&entry.metadata, DAT_142c55330);

    if (FUN_140117d00(DAT_1458cf080, true)) {
        FUN_1400395c0(&entry.metadata, "modded");
        FUN_1400395c0(&entry.metadata, DAT_142c4c170);
        FUN_1400395c0(&entry.metadata, "true");
        FUN_1400395c0(&entry.metadata, DAT_142c55330);
    }

    if (FUN_140eb06b0(DAT_145aa4388) == 6) {
        FUN_1400395c0(&entry.metadata, "survival");
        FUN_1400395c0(&entry.metadata, DAT_142c4c170);
        FUN_1400395c0(&entry.metadata, "true");
        FUN_1400395c0(&entry.metadata, DAT_142c55330);
    }

    entry.unk178 = 0;
    FUN_140cda780(&entry);
}
}   // namespace f4m_140cf3520

// @f4 0x140cf3800
namespace f4m_140cf3800 {
extern "C" void FUN_1400395c0(void* self, void* arg);
extern "C" void* DAT_142c4c170;
extern "C" void* DAT_142c55330;

struct Cls_140cf3800 {
    void* ptr;
};

extern "C" void FUN_140cf3800(Cls_140cf3800* self, void* a2, void* a3)
{
    FUN_1400395c0(self->ptr, a2);
    FUN_1400395c0(self->ptr, &DAT_142c4c170);
    FUN_1400395c0(self->ptr, a3);
    FUN_1400395c0(self->ptr, &DAT_142c55330);
}
}   // namespace f4m_140cf3800

// @f4 0x140cf3860
namespace f4m_140cf3860 {
extern "C" {
extern const char DAT_142d38020[];
void FUN_142936d38(void*, int, unsigned __int64);
void FUN_140cf97d0(void*, const char*);
void FUN_140cf8470(void*);
unsigned __int64 FUN_140cf3350(const char*);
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

// nsBGSSaveLoadManager::GetPlayerIDFromFileName  // src: PDB 1.10.155
unsigned __int64 nsBGSSaveLoadManager__GetPlayerIDFromFileName(const char* apFilename)
{
    SavefileMetadata nameParser;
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

    FUN_140cf97d0(&nameParser, apFilename);
    unsigned __int64 playerId = nameParser.PlayerID;
    if (playerId == 0)
    {
        playerId = 0;
        if (nameParser.FileNameA[0] != 0)
        {
            const char* separator = strpbrk(nameParser.FileNameA, DAT_142d38020);
            if (separator != nullptr)
            {
                playerId = FUN_140cf3350(separator + 1);
            }
        }
    }
    return playerId;
}
}   // namespace f4m_140cf3860

// @f4 0x140cf3920
namespace f4m_140cf3920 {
// src: reasoned name
struct Part {
    char unknown000[1];
};

// src: reasoned name
struct Manager {
    char unknown000[0x10];
    Part part;
};

// src: reasoned name
struct Heap {
    char unknown000[0x10];
    Part pool;
};

// src: reasoned name
struct Request {
    int kind;
    bool immediate;
};

extern Manager* DAT_145a642f0;
extern Heap* DAT_1458cec18;
extern char DAT_145a64390[];

Manager* FUN_140a57850(char* storage, Part* pool);
void FUN_140cfafe0(Part* part, Request* request);

// Sends a kind-3 request to the manager, creating the manager on first use.
struct Source;
void FUN_140cf3920(Source* source)
{
    Request request = { 3, true };
    Manager* manager = DAT_145a642f0;
    if (!manager) {
        manager = FUN_140a57850(DAT_145a64390, &DAT_1458cec18->pool);
        DAT_145a642f0 = manager;
    }
    FUN_140cfafe0(&manager->part, &request);
}
}   // namespace f4m_140cf3920

// @f4 0x140cf3a20
namespace f4m_140cf3a20 {
uint8_t FUN_140ced6f0(void* source, void* destination, uint32_t count, uint32_t mode, uint8_t primary, uint8_t secondary);

struct Object {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019;
    uint8_t unknown01a;
};

uint8_t FUN_140cf3a20(Object* object)
{
    uint8_t result = FUN_140ced6f0(object->unknown000, object->unknown008, object->unknown010, object->unknown014, object->unknown018, object->unknown019);
    object->unknown01a = result;
    return result;
}
}   // namespace f4m_140cf3a20

// @f4 0x140cf3a70
namespace f4m_140cf3a70 {
extern "C" void FUN_140cf3a20();
extern "C" void FUN_141b503d0(void* self, void* fn, void* args, uint32_t flags);
extern "C" void FUN_141b50500(void* self, uint32_t a, uint32_t b);
extern "C" bool FUN_141b50540(void* self);
extern "C" void FUN_141b50560(void* self);
extern "C" void FUN_140d38de0();

extern "C" uint8_t DAT_145a73618[];

struct Args_140cf3a70 {
    void* p20;
    void* p28;
    uint32_t u30;
    uint32_t u34;
    uint8_t b38;
    uint8_t b39;
    uint8_t b3a;
};

extern "C" uint8_t FUN_140cf3a70(void* a1, void* a2, uint32_t a3, uint32_t a4, uint8_t a5, uint8_t a6)
{
    Args_140cf3a70 args;
    args.p20 = a1;
    args.p28 = a2;
    args.u30 = a3;
    args.u34 = a4;
    args.b38 = a5;
    args.b39 = a6;
    args.b3a = 0;
    FUN_141b503d0(DAT_145a73618, reinterpret_cast<void*>(FUN_140cf3a20), &args, 0);
    FUN_141b50500(DAT_145a73618, 0, 0);
    if (!FUN_141b50540(DAT_145a73618)) {
        do {
            FUN_140d38de0();
        } while (!FUN_141b50540(DAT_145a73618));
    }
    FUN_141b50560(DAT_145a73618);
    return args.b3a;
}
}   // namespace f4m_140cf3a70
