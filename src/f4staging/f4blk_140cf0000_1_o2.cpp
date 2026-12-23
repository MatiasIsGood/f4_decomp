// src/f4staging/f4blk_140cf0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x140cf1220
namespace f4m_140cf1220 {
extern "C" int DAT_145adbe00;
extern "C" float DAT_145adbe04;
extern "C" float DAT_145adbe08;
extern "C" void* DAT_145a642f0;
extern "C" char* DAT_1458cec18;
extern "C" char DAT_145a64390[16];
extern "C" const char DAT_142c4bb83[];

extern "C" void* FUN_14292c110();
extern "C" bool FUN_14292c1c0(void* self);
extern "C" void FUN_140cda6b0(void* self, const char* name, int flags);
extern "C" void FUN_140ce9160(void* file, void* entry);
extern "C" void FUN_140cdad80(void* entry);
extern "C" int FUN_140cdaa30(void* entry);
extern "C" void FUN_140cda780(void* entry);
extern "C" bool FUN_140cee3d0(void* self);
extern "C" bool FUN_140cee590(void* self);
extern "C" void* FUN_140a57850(void* self, void* p);
extern "C" void FUN_140cfafe0(void* self, void* msg);

struct FileEntry140cf1220
{
    char pad0[0x3c];
    float f1;
    float f2;
    char pad1[0x20];
    unsigned char flag;
};

struct Manager140cf1220
{
    char pad0[0x40];
    unsigned int flags;
    unsigned int state;
    char pad1[0xe8];
    void* file;
    void QueueTask(unsigned int task);
};

struct EventMsg140cf1220
{
    int type;
    unsigned char flag;
};

// src: PC_PDB_2019 0x140cf1220
void Manager140cf1220::QueueTask(unsigned int task)
{
    Manager140cf1220* self = this;
    EventMsg140cf1220 msg;
    if (task == 0x80)
    {
        if (self->file)
        {
            void* util = FUN_14292c110();
            if (FUN_14292c1c0(util))
            {
                FileEntry140cf1220 entry;
                FUN_140cda6b0(&entry, DAT_142c4bb83, 0);
                FUN_140ce9160(self->file, &entry);
                entry.flag = 1;
                FUN_140cdad80(&entry);
                float f2 = entry.f2;
                float f1 = entry.f1;
                DAT_145adbe00 = FUN_140cdaa30(&entry);
                DAT_145adbe04 = f1;
                DAT_145adbe08 = f2;
                self->flags &= 0xfffffffe;
                self->state = 0;
                FUN_140cda780(&entry);
            }
        }
    }
    else if (task == 1)
    {
        if (FUN_140cee3d0(self))
            self->state = 3;
    }
    else if (task == 0x10)
    {
        if (FUN_140cee590(self))
        {
            msg.type = 2;
            msg.flag = 1;
            void* src = DAT_145a642f0;
            if (!src)
            {
                src = FUN_140a57850(DAT_145a64390, DAT_1458cec18 + 0x10);
                DAT_145a642f0 = src;
            }
            FUN_140cfafe0((char*)src + 0x10, &msg);
        }
    }
    self->flags |= task;
}
}   // namespace f4m_140cf1220

// @f4 0x140cf1390
namespace f4m_140cf1390 {
struct Queue {
    virtual void v0();
    virtual bool Push(void* msg);
};

struct Message {
    uint32_t type;
    uint64_t a;
    uint64_t b;
    BSFixedString str;
};

struct Worker {
    uint8_t pad0[0x40];
    uint32_t flags;
    uint8_t pad1[0x258 - 0x44];
    void* event;
    uint8_t pad2[0x280 - 0x260];
    Queue queue;
};

extern int (__stdcall *DAT_142c17500)(void* h);

void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);

void FUN_140cf1390(Worker* worker, void* arg)
{
    worker->flags |= 0x1000;
    Message msg;
    msg.type = 0;
    msg.a = 0;
    msg.b = 0;
    FUN_141b41ca0(&msg.str);
    msg.a = 0;
    msg.type = 4;
    msg.b = (uint64_t)arg;
    while (!worker->queue.Push(&msg))
    {
    }
    DAT_142c17500(worker->event);
    FUN_141b41e60(&msg.str);
}
}   // namespace f4m_140cf1390

// @f4 0x140cf1430
namespace f4m_140cf1430 {
struct Queue {
    virtual void v0();
    virtual bool Push(void* msg);
};

struct Message {
    uint32_t type;
    uint64_t a;
    uint64_t b;
    BSFixedString str;
};

struct Worker {
    uint8_t pad0[0x40];
    uint32_t flags;
    uint8_t pad1[0x258 - 0x44];
    void* event;
    uint8_t pad2[0x280 - 0x260];
    Queue queue;
};

extern "C" __declspec(dllimport) unsigned long __stdcall SetEvent(void* h);

void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);

void FUN_140cf1430(Worker* worker)
{
    Message request;
    request.type = 0;
    request.a = 0;
    request.b = 0;
    FUN_141b41ca0(&request.str);
    request.a = 0;
    request.type = 8;
    request.b = 0;
    while (!worker->queue.Push(&request))
    {
    }
    SetEvent(worker->event);
    FUN_141b41e60(&request.str);
}
}   // namespace f4m_140cf1430

// @f4 0x140cf18c0
namespace f4m_140cf18c0 {
uint32_t FUN_140ceeb90(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cf18c0(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x7C));
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x80));
    if (value1 == value2) {
        return FUN_140ceeb90(arg0, 0);
    }
    return value1;
}
}   // namespace f4m_140cf18c0

// @f4 0x140cf18e0
namespace f4m_140cf18e0 {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedSlot {
    uint64_t unk00;
    BSFixedString name;
    void* value;
};

void FUN_140cfacd0(NamedSlot* slot, BSFixedString* name);

struct SlotTable {
    uint8_t unk00[0x7c];
    uint32_t count;
    uint32_t first;
    uint32_t second;
    uint8_t unk88[0x10];
    NamedSlot* slots;

    void FUN_140cf18e0();
};

// Releases every filled slot, then resets the two cursors to the slot count.
void SlotTable::FUN_140cf18e0() {
    NamedSlot* slot = slots;
    if (slot) {
        uint32_t remaining = count;
        if (remaining) {
            do {
                --remaining;
                if (slot->value) {
                    FUN_140cfacd0(slot, &slot->name);
                    slot->value = 0;
                    slot->name.~BSFixedString();
                }
                ++slot;
            } while (remaining);
        }
    } else {
        count = 0;
    }
    first = count;
    second = count;
}
}   // namespace f4m_140cf18e0

// @f4 0x140cf1980
namespace f4m_140cf1980 {
extern "C" void* FUN_14292c110(void* self);

extern "C" void FUN_140cf1980(void* self, void* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<void**>(p + 0xD0) != value) {
        *reinterpret_cast<void**>(p + 0xD0) = value;
        if (*reinterpret_cast<void**>(p + 0x30) != value) {
            *reinterpret_cast<uint32_t*>(p + 0x28) = 0;
            *reinterpret_cast<uint32_t*>(p + 0x38) = 0;
        }
    }
    if (value != *reinterpret_cast<void**>(p + 0xD8)) {
        *reinterpret_cast<void**>(p + 0xD8) = value;
        void* result = FUN_14292c110(self);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x18) = value;
    }
}
}   // namespace f4m_140cf1980

// @f4 0x140cf19d0
namespace f4m_140cf19d0 {
struct InputManager;
struct ProcessLists;
struct ControlState;
extern InputManager* DAT_1458cf080;
extern ProcessLists* DAT_145aa4388;
extern uint32_t DAT_143789b18;
extern uint32_t DAT_143789b1c;

bool FUN_140117d00(InputManager* manager, bool flag);
int32_t FUN_140eb06b0(ProcessLists* lists);
ControlState* FUN_14292c110();

struct ControlState {
    uint8_t unk00[0x18];
    uint64_t mask;
};

struct ControlMap {
    void FUN_140cf19d0(bool notify);
    void FUN_140ceeb90(uint64_t mask);

    uint8_t unk00[0x28];
    uint32_t pressed;
    uint32_t unk2c;
    uint64_t lastMask;
    uint32_t held;
    uint8_t unk3c[0x94];
    uint64_t mask;
    uint64_t sentMask;
};

// Refreshes the gamepad and combat bits of the control mask.
void ControlMap::FUN_140cf19d0(bool notify) {
    uint64_t current = mask;
    if (!current) {
        return;
    }
    if (FUN_140117d00(DAT_1458cf080, true)) {
        current |= static_cast<uint64_t>(DAT_143789b18) << 32;
    } else {
        current &= ~(static_cast<uint64_t>(DAT_143789b18) << 32);
    }
    if (FUN_140eb06b0(DAT_145aa4388) == 6) {
        current |= static_cast<uint64_t>(DAT_143789b1c) << 32;
    } else {
        current &= ~(static_cast<uint64_t>(DAT_143789b1c) << 32);
    }
    if (current != mask) {
        mask = current;
        if (lastMask != current) {
            pressed = 0;
            held = 0;
        }
        if (current != sentMask) {
            sentMask = current;
            FUN_14292c110()->mask = current;
        }
        if (notify) {
            FUN_140ceeb90(current);
        }
    }
}
}   // namespace f4m_140cf19d0

// @f4 0x140cf1ab0
namespace f4m_140cf1ab0 {
struct Member140cf1ab0 {
    uint64_t value;
};
struct Owner140cf1ab0 {
    uint8_t pad00[0x78];
    Member140cf1ab0 member;   // 78
};
void FUN_140cfa300(Member140cf1ab0* member, void* const* item);

void FUN_140cf1ab0(Owner140cf1ab0* owner, void* item)
{
    if (item != NULL)
    {
        FUN_140cfa300(&owner->member, &item);
    }
}
}   // namespace f4m_140cf1ab0

// @f4 0x140cf1ae0
namespace f4m_140cf1ae0 {
char* FUN_14292c110();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cf1ae0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xD8));
    if (arg1 != value1) {
        *reinterpret_cast<char**>((arg0 + 0xD8)) = arg1;
        char* result2 = FUN_14292c110();
        *reinterpret_cast<char**>((result2 + 0x18)) = arg1;
    }
}
}   // namespace f4m_140cf1ae0

// @f4 0x140cf1b10
namespace f4m_140cf1b10 {
extern "C" uint32_t FUN_141b12cf0();
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);
extern "C" void* FUN_14292c110();

struct SaveFileEntry
{
    uint64_t key;
    uint8_t gap1[0x8];
    uint64_t next;
};

struct SaveFileEntryTable
{
    SaveFileEntry* find(uint64_t key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        SaveFileEntry* result = 0;
        if (entries) {
            uint32_t capacity = *(uint32_t*)((uint8_t*)this + 0xc);
            uint32_t mask = capacity - 1;
            SaveFileEntry* e = &entries[mask & hash];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = (SaveFileEntry*)e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    uint8_t pad70[0x88u - 0x70u];
    void* sentinel;
    uint8_t pad90[0x98u - 0x90u];
    SaveFileEntry* entries;
};

struct SaveManager
{
    void FUN_140cf19d0(char flag);

    uint8_t pad0[0x28u];
    int32_t saveCount;
    uint8_t pad2c[0x30u - 0x2cu];
    uint64_t saveNumber;
    uint32_t autoSaveNumber;
    uint8_t pad3c[0x70u - 0x3cu];
    SaveFileEntryTable table;
    uint8_t padA0[0xd0u - 0xa0u];
    uint64_t currentPlayerID;
    uint64_t displayPlayerID;
};

void FUN_140cf1b10(SaveManager* self)
{
    uint64_t id = FUN_141b12cf0();
    while (self->table.find(id))
        id = FUN_141b12cf0();

    if (self->currentPlayerID != id) {
        self->currentPlayerID = id;
        if (self->saveNumber != id) {
            self->saveCount = 0;
            self->autoSaveNumber = 0;
        }
    }

    if (id != self->displayPlayerID) {
        self->displayPlayerID = id;
        *(uint64_t*)((uint8_t*)FUN_14292c110() + 0x18) = id;
    }

    self->FUN_140cf19d0(false);
    self->displayPlayerID = 0;
}
}   // namespace f4m_140cf1b10

// @f4 0x140cf1be0
namespace f4m_140cf1be0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed) throw();
}

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    Entry* pEntries;
};

// src: PC_PDB_2019 (BSTScatterTableTraits)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Size>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Hands the removed entry's value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        mapped_type* pValue;
    };

    template <class F>
    __declspec(noalias) bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor) throw();

    // Removes the key and hands back its value; false when it is not there.
    bool GetAndRemove(const key_type& akKey, mapped_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        AlwaysMatchExtractValueFunctor kFunctor = { &arValue };
        return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
    }

    unsigned int uiPad00[3];
    unsigned int uiCapacity;      // 0x0c
    unsigned int uiFree;          // 0x10
    unsigned int uiGood;          // 0x14
    const entry_type* pSentinel;  // 0x18
    typename Traits::allocator_type kAllocator;   // 0x20
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSFixedString>: the table kernel at 0x8)
class PlayerIDNameMap
{
public:
    typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned __int64>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8> >
        Kernel;

    bool GetAndRemove(const unsigned __int64& akKey, BSFixedString& arValue) { return kKernel.GetAndRemove(akKey, arValue); }

    void* pUnknown00;
    Kernel kKernel;   // 0x08
};

// src: PC_PDB_2019 (BSSaveDataSystemUtility)
class BSSaveDataSystemUtility
{
public:
    static BSSaveDataSystemUtility& QInstance() throw();

    char cData00[0x18];
    unsigned __int64 uiPlayerID;   // 0x18 (name assumed)
};

// src: PC_PDB_2019 (BGSSaveLoadManager, 0x980 bytes; the fields used here)
class BGSSaveLoadManager
{
public:
    void RemovePlayerID(unsigned __int64 aID);

    char cData00[0x20];
    bool bIsSaveListBuilt;                  // 0x20
    char cData21[0x70 - 0x21];
    PlayerIDNameMap PlayerIDNameMap;        // 0x70
    char EditorIdLocationMap[0x30];         // 0xa0: BSTHashMap<BSFixedString, BSFixedString>
    unsigned __int64 CurrentPlayerID;       // 0xd0
    unsigned __int64 DisplayPlayerID;       // 0xd8
};

// Forgets a player ID (and its name); when it is the one on display, nothing is shown any more and the save list is rebuilt.
// src: PC_PDB_2019 0x140cf1be0
void BGSSaveLoadManager::RemovePlayerID(unsigned __int64 aID)
{
    BSFixedString sName;
    const unsigned __int64 uiID = aID;
    PlayerIDNameMap.GetAndRemove(aID, sName);
    if (uiID == DisplayPlayerID)
    {
        if (DisplayPlayerID)
        {
            DisplayPlayerID = 0;
            BSSaveDataSystemUtility::QInstance().uiPlayerID = 0;
        }
        bIsSaveListBuilt = false;
    }
}
}   // namespace f4m_140cf1be0

// @f4 0x140cf1de0
namespace f4m_140cf1de0 {
struct SceneCache;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern void FUN_140cda3c0(SceneCache* cache);
extern void FUN_141b0f450(MemoryManager* manager, int32_t* state);
extern void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct SceneCacheOwner {
    void FUN_140cf1de0();

    unsigned char ownerState[0x130];
    SceneCache* cache;
};

void SceneCacheOwner::FUN_140cf1de0()
{
    SceneCache* oldCache = cache;
    if (oldCache) {
        FUN_140cda3c0(oldCache);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldCache, false);
        cache = 0;
    }
}
}   // namespace f4m_140cf1de0

// @f4 0x140cf1e50
namespace f4m_140cf1e50 {
typedef uint64_t _func_5014(...);

extern __declspec(thread) void* DAT_146a8c8e8;

extern volatile uint64_t DAT_143789d2c;
extern uint64_t DAT_1458cd0a8;
extern int DAT_1458cd0c8;
extern uint64_t DAT_1458cec18;
extern uint64_t DAT_1458d0780;
extern uint64_t DAT_1458d0888;
extern uint64_t DAT_1458d3308;
extern void * DAT_1458e3c50;
extern uint64_t DAT_1458e3c60;
extern uint8_t * __restrict DAT_145a73640;
extern uint64_t DAT_145a73648;
extern uint64_t DAT_145a73650;
extern uint64_t DAT_145a73658;
extern uint64_t DAT_145aa4288;
extern uint64_t DAT_145ac64f0;
extern uint64_t DAT_145fff088;
extern unsigned char DAT_142b51850[];
extern uint64_t DAT_145a73664;
extern int DAT_145a7366c;
extern uint64_t DAT_145a73670;
extern uint64_t DAT_145a73680;

extern "C" {
void FUN_14018c340(void*);
uint64_t FUN_1401d38e0(int64_t a1,char a2);
void* FUN_140341d20(void*, void*);
void FUN_140343220(void*, unsigned char*);
uint64_t FUN_140d58160(int64_t *a1);
void FUN_1412b83f0(int64_t a1);
int FUN_1413732a0(int64_t a1);
void FUN_1413739c0(int64_t a1);
uint64_t FUN_141b20f60(int64_t a1);
void FUN_141ca40a0(int64_t a1);
void* FUN_1424a4830(uint64_t);
void FUN_1424a50e0(uint64_t *a1);
}

void FUN_140cf1e50(uint64_t a1)
{
  FUN_1401d38e0(*(uint64_t *)(DAT_145aa4288 + 0x18),1);
  if ((DAT_1458cd0c8 & 1) == 0) {
    DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
    FUN_1424a4830((uint64_t)(&DAT_1458cd0a8));
    atexit((void (__cdecl *)(void))((_func_5014 *)&DAT_142b51850));
  }
  FUN_1424a50e0(&DAT_1458cd0a8);
  FUN_141ca40a0(DAT_145fff088);
  FUN_1413732a0(DAT_1458d3308);
  FUN_1412b83f0(DAT_145a73648);
  FUN_14018c340((void *)(DAT_1458d0888));
  if (DAT_145a73640 == (uint8_t *)0x0) {
    DAT_145a73664 = 0;
    DAT_145a73670 = (uint64_t)(&DAT_143789d2c);
    DAT_145a7366c = 0;
    DAT_145a73680 = 0;
    DAT_146a8c8e8 = (void*)&DAT_145a73658;
    DAT_145a73640 = (uint8_t *)(&DAT_145a73650);
  }
  FUN_140d58160((int64_t *)(DAT_145ac64f0));
  FUN_1413739c0(DAT_1458d3308);
  FUN_141b20f60(DAT_1458d0780);
  unsigned char eventArg;
  memset(&eventArg, 0, 1);
  if (DAT_1458e3c50 == (void *)0x0) {
    DAT_1458e3c50 = FUN_140341d20(&DAT_1458e3c60,(void *)(DAT_1458cec18 + 0x10));
  }
  FUN_140343220((void *)((int64_t)DAT_1458e3c50 + 0x10), &eventArg);
  return;
}
}   // namespace f4m_140cf1e50

// @f4 0x140cf1fa0
namespace f4m_140cf1fa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object* DAT_145a73640;
extern __declspec(thread) void* DAT_146a8c8e8;
extern int DAT_1458cd0c8;
extern unsigned char DAT_1458cd0a8[];
extern void* DAT_1458d0780;
extern void* DAT_1458d3308;
extern void* DAT_145a73648;
extern void* DAT_145fff088;
void* FUN_140cf7e00(void*, void*);
void* FUN_1412b8400(void*);
void* FUN_141373a00(void*);
void* FUN_141b20fc0(void*);
void* FUN_141ca4100(void*);
void* FUN_1424a4830(void*);
void* FUN_1424a5150(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b51850();

void FUN_140cf1fa0()
{
    FUN_141ca4100(DAT_145fff088);
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
        FUN_1424a4830(DAT_1458cd0a8);
        FUN_142936bcc(FUN_142b51850);
    }
    FUN_1424a5150(DAT_1458cd0a8);
    FUN_1412b8400(DAT_145a73648);
    FUN_141373a00(DAT_1458d3308);
    FUN_141b20fc0(DAT_1458d0780);
    if (DAT_145a73640 != 0)
    {
        DAT_146a8c8e8 = 0;
        FUN_140cf7e00(&DAT_145a73640->m10, DAT_145a73640);
        DAT_145a73640 = 0;
    }
}
}   // namespace f4m_140cf1fa0
