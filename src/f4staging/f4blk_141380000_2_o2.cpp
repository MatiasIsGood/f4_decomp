// src/f4staging/f4blk_141380000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141382070
namespace f4m_141382070 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142d93390[];

void FUN_141b41d40(BSFixedString* message, const char* text);
void FUN_141b41e70(BSFixedString* message, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142b57d10();
void* FUN_140550b00(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* FUN_141b41ed0(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* FUN_141382070(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        FUN_141b41d40(&DAT_1458d4170, text);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        FUN_140550b00(&buffer, DAT_142d93390, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        FUN_141b41e70(&self->name, text);
    }
    return FUN_141b41ed0(name, &self->name);
}
}   // namespace f4m_141382070

// @f4 0x141382140
namespace f4m_141382140 {
struct CachedErrorMessage141382140 {
    void* vtable;
    void* context;
    void* message;
};

extern uint32_t DAT_1458d4178;
extern void* DAT_1458d4170;
extern void DAT_142b57d10();
void FUN_141b41d40(void** str, const char* text);
int FUN_142936bcc(void (*func)());
void FUN_141378dc0(void* context, void** message);
void FUN_141b41ed0(void** out, void** message);

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda> (virtual slot 1): builds the message on first use
// and copies it out.
void CachedErrorMessageImpl_GetErrorMessage(CachedErrorMessage141382140* self, void** out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(DAT_142b57d10);
    }
    if (self->message == DAT_1458d4170) {
        FUN_141378dc0(self->context, &self->message);
    }
    FUN_141b41ed0(out, &self->message);
}
}   // namespace f4m_141382140

// @f4 0x1413821c0
namespace f4m_1413821c0 {
int FUN_1413821c0()
{
    return 0;
}
}   // namespace f4m_1413821c0

// @f4 0x1413821d0
namespace f4m_1413821d0 {
// BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger*>: one slot of the hash table.
struct BSFixedStringBSScript_ErrorLoggerEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_ErrorLoggerEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::ErrorLogger*: the counts of a hash table.
struct BSFixedStringBSScript_ErrorLoggerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_ErrorLoggerEntry* GetNewEntry(BSFixedStringBSScript_ErrorLoggerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_ErrorLoggerEntry* BSFixedStringBSScript_ErrorLoggerEntryKernel::GetNewEntry(BSFixedStringBSScript_ErrorLoggerEntry* entries)
{
    BSFixedStringBSScript_ErrorLoggerEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1413821d0

// @f4 0x141382250
namespace f4m_141382250 {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);

struct SpinLockScope
{
    SpinLock* lock;

    void Enter(SpinLock* acquiredLock)
    {
        lock = acquiredLock;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            const long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct LockedTable
{
    void* vtable;
    SpinLock lock;
    void* allocator;
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
};

uint32_t FUN_141382250(LockedTable* table)
{
    SpinLockScope scope;
    scope.Enter(&table->lock);
    const uint32_t used = table->capacity - table->freeCount;
    scope.Leave();
    return used;
}
}   // namespace f4m_141382250

// @f4 0x1413822b0
namespace f4m_1413822b0 {
// FUN_1413822b0: whether the pointer at +0x30 is set.
// src: reasoned (name unknown)
struct Object_1413822b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    bool FUN_1413822b0();
};

bool Object_1413822b0::FUN_1413822b0()
{
    return value != 0;
}
}   // namespace f4m_1413822b0

// @f4 0x1413822c0
namespace f4m_1413822c0 {
// Always true (a trivial override).
bool FUN_1413822c0()
{
    return true;
}
}   // namespace f4m_1413822c0

// @f4 0x1413822d0
namespace f4m_1413822d0 {
extern "C" uint64_t FUN_1413822d0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1413822d0

// @f4 0x1413822f0
namespace f4m_1413822f0 {
extern "C" uint64_t FUN_1413822f0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1413822f0

// @f4 0x141382310
namespace f4m_141382310 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141382310(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141382310

// @f4 0x141382320
namespace f4m_141382320 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    unsigned char unk18;
};
void FUN_141382320(UnknownRecord* record, unsigned char value)
{
    record->unk18 = value;
}
}   // namespace f4m_141382320

// @f4 0x141382330
namespace f4m_141382330 {
// Free-list node: an eight-byte payload followed by the link to the next node.
struct BSTFreeListElem {
    unsigned char m_payload[8];
    BSTFreeListElem* pNext;
};

// Free-list header: vtable pointer, lock word, padding, head pointer.
struct BSTFreeList {
    void* m_vftable;
    volatile long uiLock;
    unsigned int m_pad0;
    BSTFreeListElem* pFree;
};

// src: PDB 1.10.155  BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Init
void FUN_141382330(BSTFreeList* aThis, unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    aThis->pFree = apElem;

    while (_InterlockedCompareExchange(&aThis->uiLock, 1, 0) != 0)
        ;

    _mm_mfence();

    unsigned int count = auiNumElem - 1;
    if (count != 0)
    {
        unsigned __int64 remaining = count;
        do
        {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }

    apElem->pNext = nullptr;

    _mm_mfence();
    _InterlockedCompareExchange(&aThis->uiLock, 0, 1);
}
}   // namespace f4m_141382330

// @f4 0x141382390
namespace f4m_141382390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcbb0;
extern SingletonSource DAT_145add3e0;
Singleton* FUN_1412ea470(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382390()
{
    if (!DAT_145adcbb0)
        DAT_145adcbb0 = FUN_1412ea470(&DAT_145add3e0);
}
}   // namespace f4m_141382390

// @f4 0x1413823c0
namespace f4m_1413823c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adccc0;
extern SingletonSource DAT_145add4b0;
Singleton* FUN_1413129c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413823c0()
{
    if (!DAT_145adccc0)
        DAT_145adccc0 = FUN_1413129c0(&DAT_145add4b0);
}
}   // namespace f4m_1413823c0

// @f4 0x1413823f0
namespace f4m_1413823f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da220;
extern SingletonSource DAT_145add500;
Singleton* FUN_14147a3c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413823f0()
{
    if (!DAT_1459da220)
        DAT_1459da220 = FUN_14147a3c0(&DAT_145add500);
}
}   // namespace f4m_1413823f0

// @f4 0x141382420
namespace f4m_141382420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da228;
extern SingletonSource DAT_145add540;
Singleton* FUN_14132fda0(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382420()
{
    if (!DAT_1459da228)
        DAT_1459da228 = FUN_14132fda0(&DAT_145add540);
}
}   // namespace f4m_141382420

// @f4 0x141382450
namespace f4m_141382450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf00;
extern SingletonSource DAT_145add580;
Singleton* FUN_141336620(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382450()
{
    if (!DAT_145adcf00)
        DAT_145adcf00 = FUN_141336620(&DAT_145add580);
}
}   // namespace f4m_141382450

// @f4 0x141382480
namespace f4m_141382480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf30;
extern SingletonSource DAT_145add640;
Singleton* FUN_14133fd50(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382480()
{
    if (!DAT_145adcf30)
        DAT_145adcf30 = FUN_14133fd50(&DAT_145add640);
}
}   // namespace f4m_141382480

// @f4 0x1413824b0
namespace f4m_1413824b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add090;
extern SingletonSource DAT_145add690;
Singleton* FUN_141353b60(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413824b0()
{
    if (!DAT_145add090)
        DAT_145add090 = FUN_141353b60(&DAT_145add690);
}
}   // namespace f4m_1413824b0

// @f4 0x1413824e0
namespace f4m_1413824e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c0;
extern SingletonSource DAT_145add6d0;
Singleton* FUN_14146c010(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413824e0()
{
    if (!DAT_145add3c0)
        DAT_145add3c0 = FUN_14146c010(&DAT_145add6d0);
}
}   // namespace f4m_1413824e0

// @f4 0x141382510
namespace f4m_141382510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c8;
extern SingletonSource DAT_145add710;
Singleton* FUN_141474910(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382510()
{
    if (!DAT_145add3c8)
        DAT_145add3c8 = FUN_141474910(&DAT_145add710);
}
}   // namespace f4m_141382510

// @f4 0x141382540
namespace f4m_141382540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3d0;
extern SingletonSource DAT_145add760;
Singleton* FUN_14147f840(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382540()
{
    if (!DAT_145add3d0)
        DAT_145add3d0 = FUN_14147f840(&DAT_145add760);
}
}   // namespace f4m_141382540

// @f4 0x141382570
namespace f4m_141382570 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcbb0;
extern SingletonSource DAT_145add3e0;
Singleton* FUN_1412ea470(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382570()
{
    if (!DAT_145adcbb0)
        DAT_145adcbb0 = FUN_1412ea470(&DAT_145add3e0);
}
}   // namespace f4m_141382570

// @f4 0x1413825a0
namespace f4m_1413825a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adccc0;
extern SingletonSource DAT_145add4b0;
Singleton* FUN_1413129c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413825a0()
{
    if (!DAT_145adccc0)
        DAT_145adccc0 = FUN_1413129c0(&DAT_145add4b0);
}
}   // namespace f4m_1413825a0

// @f4 0x1413825d0
namespace f4m_1413825d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da220;
extern SingletonSource DAT_145add500;
Singleton* FUN_14147a3c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413825d0()
{
    if (!DAT_1459da220)
        DAT_1459da220 = FUN_14147a3c0(&DAT_145add500);
}
}   // namespace f4m_1413825d0

// @f4 0x141382600
namespace f4m_141382600 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da228;
extern SingletonSource DAT_145add540;
Singleton* FUN_14132fda0(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382600()
{
    if (!DAT_1459da228)
        DAT_1459da228 = FUN_14132fda0(&DAT_145add540);
}
}   // namespace f4m_141382600

// @f4 0x141382630
namespace f4m_141382630 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf00;
extern SingletonSource DAT_145add580;
Singleton* FUN_141336620(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382630()
{
    if (!DAT_145adcf00)
        DAT_145adcf00 = FUN_141336620(&DAT_145add580);
}
}   // namespace f4m_141382630

// @f4 0x141382660
namespace f4m_141382660 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf30;
extern SingletonSource DAT_145add640;
Singleton* FUN_14133fd50(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382660()
{
    if (!DAT_145adcf30)
        DAT_145adcf30 = FUN_14133fd50(&DAT_145add640);
}
}   // namespace f4m_141382660

// @f4 0x141382690
namespace f4m_141382690 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add090;
extern SingletonSource DAT_145add690;
Singleton* FUN_141353b60(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382690()
{
    if (!DAT_145add090)
        DAT_145add090 = FUN_141353b60(&DAT_145add690);
}
}   // namespace f4m_141382690

// @f4 0x1413826c0
namespace f4m_1413826c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c0;
extern SingletonSource DAT_145add6d0;
Singleton* FUN_14146c010(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413826c0()
{
    if (!DAT_145add3c0)
        DAT_145add3c0 = FUN_14146c010(&DAT_145add6d0);
}
}   // namespace f4m_1413826c0

// @f4 0x1413826f0
namespace f4m_1413826f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c8;
extern SingletonSource DAT_145add710;
Singleton* FUN_141474910(SingletonSource* source);

// Creates the global object on first use.
void FUN_1413826f0()
{
    if (!DAT_145add3c8)
        DAT_145add3c8 = FUN_141474910(&DAT_145add710);
}
}   // namespace f4m_1413826f0

// @f4 0x141382720
namespace f4m_141382720 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3d0;
extern SingletonSource DAT_145add760;
Singleton* FUN_14147f840(SingletonSource* source);

// Creates the global object on first use.
void FUN_141382720()
{
    if (!DAT_145add3d0)
        DAT_145add3d0 = FUN_14147f840(&DAT_145add760);
}
}   // namespace f4m_141382720

// @f4 0x141382770
namespace f4m_141382770 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145add3b8;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141382770() {
    if (DAT_145add3b8) {
        DAT_145add3b8->Destroy(false);
        DAT_145add3b8 = nullptr;
    }
}
}   // namespace f4m_141382770

// @f4 0x1413827a0
namespace f4m_1413827a0 {
// GameScript::CombatEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CombatEventHandler {
public:
    virtual ~GameScript_CombatEventHandler();
};

extern GameScript_CombatEventHandler* g_145adcbb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_CombatEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CombatEventHandlerSDM::KillSDM()
{
    if (g_145adcbb0) {
        g_145adcbb0->~GameScript_CombatEventHandler();
        g_145adcbb0 = nullptr;
    }
}
}   // namespace f4m_1413827a0

// @f4 0x1413827d0
namespace f4m_1413827d0 {
// GameScript::CustomEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CustomEventHandler {
public:
    virtual ~GameScript_CustomEventHandler();
};

extern GameScript_CustomEventHandler* g_145adccc0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_CustomEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CustomEventHandlerSDM::KillSDM()
{
    if (g_145adccc0) {
        g_145adccc0->~GameScript_CustomEventHandler();
        g_145adccc0 = nullptr;
    }
}
}   // namespace f4m_1413827d0

// @f4 0x141382800
namespace f4m_141382800 {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_DistanceEventHandler {
public:
    virtual ~GameScript_DistanceEventHandler();
};

extern GameScript_DistanceEventHandler* g_1459da220;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_DistanceEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDM::KillSDM()
{
    if (g_1459da220) {
        g_1459da220->~GameScript_DistanceEventHandler();
        g_1459da220 = nullptr;
    }
}
}   // namespace f4m_141382800

// @f4 0x141382830
namespace f4m_141382830 {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_FragmentEventHandler {
public:
    virtual ~GameScript_FragmentEventHandler();
};

extern GameScript_FragmentEventHandler* g_145adcc80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_FragmentEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDM::KillSDM()
{
    if (g_145adcc80) {
        g_145adcc80->~GameScript_FragmentEventHandler();
        g_145adcc80 = nullptr;
    }
}
}   // namespace f4m_141382830

// @f4 0x141382860
namespace f4m_141382860 {
// GameScript::InventoryEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_InventoryEventHandler {
public:
    virtual ~GameScript_InventoryEventHandler();
};

extern GameScript_InventoryEventHandler* g_145adcde0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_InventoryEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_InventoryEventHandlerSDM::KillSDM()
{
    if (g_145adcde0) {
        g_145adcde0->~GameScript_InventoryEventHandler();
        g_145adcde0 = nullptr;
    }
}
}   // namespace f4m_141382860

// @f4 0x141382890
namespace f4m_141382890 {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_LOSEventHandler {
public:
    virtual ~GameScript_LOSEventHandler();
};

extern GameScript_LOSEventHandler* g_1459da228;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_LOSEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDM::KillSDM()
{
    if (g_1459da228) {
        g_1459da228->~GameScript_LOSEventHandler();
        g_1459da228 = nullptr;
    }
}
}   // namespace f4m_141382890

// @f4 0x1413828c0
namespace f4m_1413828c0 {
// GameScript::MenuEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_MenuEventHandler {
public:
    virtual ~GameScript_MenuEventHandler();
};

extern GameScript_MenuEventHandler* g_145adcf00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_MenuEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_MenuEventHandlerSDM::KillSDM()
{
    if (g_145adcf00) {
        g_145adcf00->~GameScript_MenuEventHandler();
        g_145adcf00 = nullptr;
    }
}
}   // namespace f4m_1413828c0

// @f4 0x1413828f0
namespace f4m_1413828f0 {
// GameScript::SleepEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_SleepEventHandler {
public:
    virtual ~GameScript_SleepEventHandler();
};

extern GameScript_SleepEventHandler* g_145add090;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_SleepEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SleepEventHandlerSDM::KillSDM()
{
    if (g_145add090) {
        g_145add090->~GameScript_SleepEventHandler();
        g_145add090 = nullptr;
    }
}
}   // namespace f4m_1413828f0

// @f4 0x141382920
namespace f4m_141382920 {
struct ScriptRegistration {
    virtual void Destroy(uint32_t deleteFlags);
};

extern ScriptRegistration* DAT_145add3c0;

void FUN_141382920()
{
    if (DAT_145add3c0) {
        DAT_145add3c0->Destroy(0);
        DAT_145add3c0 = 0;
    }
}
}   // namespace f4m_141382920

// @f4 0x141382950
namespace f4m_141382950 {
// GameScript::TimerEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TimerEventHandler {
public:
    virtual ~GameScript_TimerEventHandler();
};

extern GameScript_TimerEventHandler* g_1459da230;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_TimerEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TimerEventHandlerSDM::KillSDM()
{
    if (g_1459da230) {
        g_1459da230->~GameScript_TimerEventHandler();
        g_1459da230 = nullptr;
    }
}
}   // namespace f4m_141382950

// @f4 0x141382980
namespace f4m_141382980 {
// GameScript::TrackedStatsEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TrackedStatsEventHandler {
public:
    virtual ~GameScript_TrackedStatsEventHandler();
};

extern GameScript_TrackedStatsEventHandler* g_145add3c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_TrackedStatsEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TrackedStatsEventHandlerSDM::KillSDM()
{
    if (g_145add3c8) {
        g_145add3c8->~GameScript_TrackedStatsEventHandler();
        g_145add3c8 = nullptr;
    }
}
}   // namespace f4m_141382980

// @f4 0x1413829b0
namespace f4m_1413829b0 {
// GameScript::WaitEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_WaitEventHandler {
public:
    virtual ~GameScript_WaitEventHandler();
};

extern GameScript_WaitEventHandler* g_145add3d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_WaitEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_WaitEventHandlerSDM::KillSDM()
{
    if (g_145add3d0) {
        g_145add3d0->~GameScript_WaitEventHandler();
        g_145add3d0 = nullptr;
    }
}
}   // namespace f4m_1413829b0

// @f4 0x1413829e0
namespace f4m_1413829e0 {
// GameScript::BasicEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_BasicEventHandler {
public:
    virtual ~GameScript_BasicEventHandler();
};

extern GameScript_BasicEventHandler* g_145add3b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>
struct GameScript_BasicEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_BasicEventHandlerSDMBase::KillSDM()
{
    if (g_145add3b8) {
        g_145add3b8->~GameScript_BasicEventHandler();
        g_145add3b8 = nullptr;
    }
}
}   // namespace f4m_1413829e0

// @f4 0x141382a10
namespace f4m_141382a10 {
// GameScript::CombatEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CombatEventHandler {
public:
    virtual ~GameScript_CombatEventHandler();
};

extern GameScript_CombatEventHandler* g_145adcbb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>>>
struct GameScript_CombatEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CombatEventHandlerSDMBase::KillSDM()
{
    if (g_145adcbb0) {
        g_145adcbb0->~GameScript_CombatEventHandler();
        g_145adcbb0 = nullptr;
    }
}
}   // namespace f4m_141382a10

// @f4 0x141382a40
namespace f4m_141382a40 {
// GameScript::CustomEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CustomEventHandler {
public:
    virtual ~GameScript_CustomEventHandler();
};

extern GameScript_CustomEventHandler* g_145adccc0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>>>
struct GameScript_CustomEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CustomEventHandlerSDMBase::KillSDM()
{
    if (g_145adccc0) {
        g_145adccc0->~GameScript_CustomEventHandler();
        g_145adccc0 = nullptr;
    }
}
}   // namespace f4m_141382a40

// @f4 0x141382a70
namespace f4m_141382a70 {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_DistanceEventHandler {
public:
    virtual ~GameScript_DistanceEventHandler();
};

extern GameScript_DistanceEventHandler* g_1459da220;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>
struct GameScript_DistanceEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDMBase::KillSDM()
{
    if (g_1459da220) {
        g_1459da220->~GameScript_DistanceEventHandler();
        g_1459da220 = nullptr;
    }
}
}   // namespace f4m_141382a70

// @f4 0x141382aa0
namespace f4m_141382aa0 {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_FragmentEventHandler {
public:
    virtual ~GameScript_FragmentEventHandler();
};

extern GameScript_FragmentEventHandler* g_145adcc80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>>>
struct GameScript_FragmentEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDMBase::KillSDM()
{
    if (g_145adcc80) {
        g_145adcc80->~GameScript_FragmentEventHandler();
        g_145adcc80 = nullptr;
    }
}
}   // namespace f4m_141382aa0

// @f4 0x141382ad0
namespace f4m_141382ad0 {
// GameScript::InventoryEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_InventoryEventHandler {
public:
    virtual ~GameScript_InventoryEventHandler();
};

extern GameScript_InventoryEventHandler* g_145adcde0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>>>
struct GameScript_InventoryEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_InventoryEventHandlerSDMBase::KillSDM()
{
    if (g_145adcde0) {
        g_145adcde0->~GameScript_InventoryEventHandler();
        g_145adcde0 = nullptr;
    }
}
}   // namespace f4m_141382ad0

// @f4 0x141382b00
namespace f4m_141382b00 {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_LOSEventHandler {
public:
    virtual ~GameScript_LOSEventHandler();
};

extern GameScript_LOSEventHandler* g_1459da228;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>
struct GameScript_LOSEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDMBase::KillSDM()
{
    if (g_1459da228) {
        g_1459da228->~GameScript_LOSEventHandler();
        g_1459da228 = nullptr;
    }
}
}   // namespace f4m_141382b00

// @f4 0x141382b30
namespace f4m_141382b30 {
// GameScript::MenuEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_MenuEventHandler {
public:
    virtual ~GameScript_MenuEventHandler();
};

extern GameScript_MenuEventHandler* g_145adcf00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>
struct GameScript_MenuEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_MenuEventHandlerSDMBase::KillSDM()
{
    if (g_145adcf00) {
        g_145adcf00->~GameScript_MenuEventHandler();
        g_145adcf00 = nullptr;
    }
}
}   // namespace f4m_141382b30

// @f4 0x141382b60
namespace f4m_141382b60 {
// GameScript::SleepEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_SleepEventHandler {
public:
    virtual ~GameScript_SleepEventHandler();
};

extern GameScript_SleepEventHandler* g_145add090;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>
struct GameScript_SleepEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SleepEventHandlerSDMBase::KillSDM()
{
    if (g_145add090) {
        g_145add090->~GameScript_SleepEventHandler();
        g_145add090 = nullptr;
    }
}
}   // namespace f4m_141382b60

// @f4 0x141382b90
namespace f4m_141382b90 {
// GameScript::TeleportEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TeleportEventHandler {
public:
    virtual ~GameScript_TeleportEventHandler();
};

extern GameScript_TeleportEventHandler* g_145add3c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>>>
struct GameScript_TeleportEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TeleportEventHandlerSDMBase::KillSDM()
{
    if (g_145add3c0) {
        g_145add3c0->~GameScript_TeleportEventHandler();
        g_145add3c0 = nullptr;
    }
}
}   // namespace f4m_141382b90

// @f4 0x141382bc0
namespace f4m_141382bc0 {
// GameScript::TimerEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TimerEventHandler {
public:
    virtual ~GameScript_TimerEventHandler();
};

extern GameScript_TimerEventHandler* g_1459da230;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>
struct GameScript_TimerEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TimerEventHandlerSDMBase::KillSDM()
{
    if (g_1459da230) {
        g_1459da230->~GameScript_TimerEventHandler();
        g_1459da230 = nullptr;
    }
}
}   // namespace f4m_141382bc0

// @f4 0x141382bf0
namespace f4m_141382bf0 {
// GameScript::TrackedStatsEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TrackedStatsEventHandler {
public:
    virtual ~GameScript_TrackedStatsEventHandler();
};

extern GameScript_TrackedStatsEventHandler* g_145add3c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>
struct GameScript_TrackedStatsEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TrackedStatsEventHandlerSDMBase::KillSDM()
{
    if (g_145add3c8) {
        g_145add3c8->~GameScript_TrackedStatsEventHandler();
        g_145add3c8 = nullptr;
    }
}
}   // namespace f4m_141382bf0

// @f4 0x141382c20
namespace f4m_141382c20 {
// GameScript::WaitEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_WaitEventHandler {
public:
    virtual ~GameScript_WaitEventHandler();
};

extern GameScript_WaitEventHandler* g_145add3d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>>>
struct GameScript_WaitEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_WaitEventHandlerSDMBase::KillSDM()
{
    if (g_145add3d0) {
        g_145add3d0->~GameScript_WaitEventHandler();
        g_145add3d0 = nullptr;
    }
}
}   // namespace f4m_141382c20

// @f4 0x141382c50
namespace f4m_141382c50 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkGameScript_StatsEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace f4m_141382c50

// @f4 0x141382c80
namespace f4m_141382c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141382c80()
{
}
}   // namespace f4m_141382c80

// @f4 0x141382c90
namespace f4m_141382c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141382c90()
{
}
}   // namespace f4m_141382c90

// @f4 0x141382ca0
namespace f4m_141382ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141382ca0()
{
}
}   // namespace f4m_141382ca0

// @f4 0x141382cb0
namespace f4m_141382cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141382cb0()
{
}
}   // namespace f4m_141382cb0

// @f4 0x141382cc0
namespace f4m_141382cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141382cc0()
{
}
}   // namespace f4m_141382cc0

// @f4 0x141382cd0
namespace f4m_141382cd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141382cd0()
{
}
}   // namespace f4m_141382cd0

// @f4 0x141382ce0
namespace f4m_141382ce0 {
// Does nothing (an empty override or callback).
void FUN_141382ce0()
{
}
}   // namespace f4m_141382ce0

// @f4 0x141382cf0
namespace f4m_141382cf0 {
// Does nothing (an empty override or callback).
void FUN_141382cf0()
{
}
}   // namespace f4m_141382cf0

// @f4 0x141382d00
namespace f4m_141382d00 {
// Does nothing (an empty override or callback).
void FUN_141382d00()
{
}
}   // namespace f4m_141382d00

// @f4 0x141382d10
namespace f4m_141382d10 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141382d10Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141382d10Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141382d10;
class Unknown141382d10;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141382d10 {
public:
    virtual ~UnknownSink141382d10();
    virtual int ProcessEvent(const UnknownEvent141382d10* event, Unknown141382d10* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141382d10 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141382d10*> sinks;
    BSTArray<UnknownSink141382d10*> pendingRegisters;
    BSTArray<UnknownSink141382d10*> pendingUnregisters;
    int8_t notifying;

    void FUN_141382d10(const UnknownEvent141382d10* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141382d10::FUN_141382d10(const UnknownEvent141382d10* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141382d10
