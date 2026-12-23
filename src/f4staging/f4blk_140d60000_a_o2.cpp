// src/f4staging/f4blk_140d60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140d6a010
namespace f4m_140d6a010 {
// addr: 0x140d6a010
// src: reasoned from PC_PDB_2019 0x140d6a010 (Main::UpgradeTexturesAndCheck)

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct SpinLock_140d6a010 {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Backoff_140d6a010 {
    uint32_t n;
    Backoff_140d6a010() : n(0) {}
    void Wait()
    {
        if (n < 10000) {
            ++n;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct Target_140d6a010 {
    virtual void Slot0();
    virtual void Slot1();
    uint8_t pad[0x28];
    void* pData;
};

struct ProcessObjectsCheck_140d6a010 {
    static bool FUN_140d6a010(ProcessObjectsCheck_140d6a010& arProcess);

    Target_140d6a010* pTarget;
    bool bDone;
};

extern SpinLock_140d6a010 DAT_145ac6630;

bool ProcessObjectsCheck_140d6a010::FUN_140d6a010(ProcessObjectsCheck_140d6a010& arProcess)
{
    if (!arProcess.bDone && arProcess.pTarget && arProcess.pTarget->pData) {
        SpinLock_140d6a010& kLock = DAT_145ac6630;
        uint32_t tid = GetCurrentThreadId();
        if (kLock.owningThread == tid) {
            _InterlockedIncrement(&kLock.lockCount);
        } else {
            Backoff_140d6a010 kBackoff;
            while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0) {
                kBackoff.Wait();
            }
            kLock.owningThread = tid;
            _mm_mfence();
        }
        arProcess.bDone = true;
        arProcess.pTarget->Slot1();
        long count = kLock.lockCount;
        long remaining = count - 1;
        if (remaining == 0) {
            kLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&kLock.lockCount, 0, count);
        } else {
            _InterlockedDecrement(&kLock.lockCount);
        }
    }
    return arProcess.bDone;
}
}   // namespace f4m_140d6a010

// @f4 0x140d6a1e0
namespace f4m_140d6a1e0 {
void FUN_140d6a120(void*, void*);

int FUN_140d6a1e0(void* apArg1, void* apArg2)
{
    FUN_140d6a120(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140d6a1e0

// @f4 0x140d6a200
namespace f4m_140d6a200 {
void FUN_140d6a120();

int FUN_140d6a200()
{
    FUN_140d6a120();
    return 1;
}
}   // namespace f4m_140d6a200

// @f4 0x140d6a230
namespace f4m_140d6a230 {
struct Timer;

// The periodic task's state.  src: reasoned name
extern bool DAT_145ac65b9;
extern volatile uint32_t DAT_145ac65bc;
extern Timer* DAT_145ac65c8;
extern uint32_t DAT_145ac65d0;
extern uint32_t DAT_145ac65d8;

void FUN_141caf050(Timer* timer);
void FUN_140d6d020();
void FUN_140d6a4b0();

// Restarts the periodic task when it is idle or has run out, then runs the update steps.
void FUN_140d6a230()
{
    if (!DAT_145ac65b9 || DAT_145ac65bc >= DAT_145ac65d0) {
        FUN_141caf050(DAT_145ac65c8);
        DAT_145ac65bc = 0;
        DAT_145ac65d0 = DAT_145ac65bc;
        DAT_145ac65b9 = false;
    }
    FUN_140d6d020();
    FUN_140d6a4b0();
    DAT_145ac65d8 = 0;
}
}   // namespace f4m_140d6a230

// @f4 0x140d6a400
namespace f4m_140d6a400 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

namespace BSTextureStreamer {
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& batch);
}

extern uint8_t DAT_145ac65b9;
extern volatile uint32_t DAT_145ac65bc;
extern uint32_t DAT_145ac65d0;
extern BSTextureStreamer::TextureModifyBatch* DAT_145ac65c8;

void FUN_140d6a400()
{
    uint32_t spins = 0;
    bool done = false;
    while (!done) {
        if (!DAT_145ac65b9 || DAT_145ac65bc >= DAT_145ac65d0) {
            done = true;
            continue;
        }
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    BSTextureStreamer::ReleaseBatch(*DAT_145ac65c8);
    DAT_145ac65d0 = DAT_145ac65bc = 0;
    DAT_145ac65b9 = 0;
}
}   // namespace f4m_140d6a400

// @f4 0x140d6a4b0
namespace f4m_140d6a4b0 {
extern "C" void FUN_140d6a120(void* obj);
extern "C" int FUN_141cbcd50(void* obj);
extern "C" void* FUN_141cbcd30(void* obj, uint32_t index);

extern "C" void* DAT_145aa41d8;
extern "C" void* DAT_145aa4168;
extern "C" void* DAT_146721b70;
extern "C" void* DAT_1458d0a98;
extern "C" uint8_t DAT_145ac65ba;

struct Cls_140d6a4b0 {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
    uint8_t unk134[0x104];
    void* unk238;
};

struct Cls_140d6a4b0_b {
    uint8_t unk00[0x60];
    Cls_140d6a4b0* unk60;
};

extern "C" void FUN_140d6a4b0()
{
    FUN_140d6a120(DAT_145aa41d8);
    FUN_140d6a120(DAT_145aa4168);

    Cls_140d6a4b0* rdi = static_cast<Cls_140d6a4b0*>(DAT_146721b70);
    uint32_t ebx = 0;
    if (rdi != nullptr) {
        if (rdi->unk132 > 8) {
            FUN_140d6a120(rdi->unk128[8]);
        }
        if (rdi->unk132 > 9) {
            FUN_140d6a120(rdi->unk128[9]);
        }
        void* rsi = rdi->unk238;
        if (rsi != nullptr) {
            uint32_t edi = ebx;
            if (FUN_141cbcd50(rsi) != 0) {
                do {
                    void* item = FUN_141cbcd30(rsi, edi);
                    FUN_140d6a120(item);
                    ++edi;
                } while (edi < static_cast<uint32_t>(FUN_141cbcd50(rsi)));
            }
        }
    }

    Cls_140d6a4b0_b* rax = static_cast<Cls_140d6a4b0_b*>(DAT_1458d0a98);
    Cls_140d6a4b0* rdi2 = rax->unk60;
    if (static_cast<uint16_t>(ebx) < rdi2->unk132) {
        uint32_t count;
        do {
            FUN_140d6a120(rdi2->unk128[ebx]);
            count = rdi2->unk132;
            ++ebx;
        } while (ebx < count);
    }

    DAT_145ac65ba = 1;
}
}   // namespace f4m_140d6a4b0

// @f4 0x140d6a630
namespace f4m_140d6a630 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140d6a630(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140d6a630

// @f4 0x140d6a650
namespace f4m_140d6a650 {
int FUN_140d6d450(void* object);

struct Context
{
    uint32_t* unknown000;
    void* unknown008;
};

bool FUN_140d6a650(Context* context)
{
    int result = FUN_140d6d450(context->unknown008);
    *context->unknown000 = result;
    return *context->unknown000 == 0;
}
}   // namespace f4m_140d6a650

// @f4 0x140d6a6a0
namespace f4m_140d6a6a0 {
int FUN_140d6d450(void* object);

struct Context
{
    uint32_t* unknown000;
    void* unknown008;
};

bool FUN_140d6a6a0(Context* context)
{
    int result = FUN_140d6d450(context->unknown008);
    *context->unknown000 = result;
    return *context->unknown000 == 0;
}
}   // namespace f4m_140d6a6a0

// @f4 0x140d6a6f0
namespace f4m_140d6a6f0 {
// addr: 0x140d6a6f0
// src: reasoned from the shipped code, names from PC_PDB_2019
// src: PC_PDB_2019 0x140d6a6f0
// `ProcessObjectsDecals::Run'::`2'::DoDecal::operator() (Game/Misc/TextureManager.cpp): sets the degrade level for
// the decal's position, then hands each of its (up to 10) textures to the texture processor until it says stop.

class NiPoint3;
class BSTempEffect;

// src: PC_PDB_2019 (NiRefObject, only what this function uses)
class NiTexture_140d6a6f0
{
public:
    virtual ~NiTexture_140d6a6f0();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: Gamebryo NiPointer
template <class T>
class NiPointer_140d6a6f0
{
public:
    NiPointer_140d6a6f0() : m_pObject(0) {}
    ~NiPointer_140d6a6f0() throw()
    {
        T* pObject = m_pObject;
        if (pObject) {
            long newCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (newCount == 0)
                pObject->DeleteThis();
        }
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    // src: PC_PDB_2019 (RHandleType<Entry<NiPointer<NiTexture>, ...>, EntryDB<BSTextureDB::DBTraits>>, opaque here)
    struct TextureHandle_140d6a6f0
    {
        void* pEntry;
    };
}

// BSTextureDB::GetTextureFromHandle(NiPointer<NiTexture>&, RHandleType<...>&)
void FUN_141c979c0(NiPointer_140d6a6f0<NiTexture_140d6a6f0>& arTexture, BSResource::TextureHandle_140d6a6f0& arHandle) throw();

namespace BSDeferredDecal
{
    // src: PC_PDB_2019 (BSDFDecal, only what this function uses)
    class BSDFDecal_140d6a6f0
    {
    public:
        char pad000[0x10];
        BSResource::TextureHandle_140d6a6f0 hTextures[10];  // 010
        char pad060[0x40];
        NiPoint3* pPositionDummy;                  // never used; position starts at 0xa0
    };
}

// src: PC_PDB_2019
class BGSDecalManager_140d6a6f0
{
public:
    BSDeferredDecal::BSDFDecal_140d6a6f0* FUN_140182560(BSTempEffect* apEffect) const throw();  // GetDecal
};

extern BGSDecalManager_140d6a6f0* DAT_1458d4660;  // BGSDecalManager::pinstanceS

// src: PC_PDB_2019
unsigned int GetDesiredDegradeLevel(const NiPoint3& arPosition, float afDistance) throw();

// The texture processor the decal textures are handed to (vtable slot 1 takes one texture).
class TextureProcessor_140d6a6f0
{
public:
    virtual ~TextureProcessor_140d6a6f0();
    virtual int Process(NiTexture_140d6a6f0* apTexture) throw();
};

// src: PC_PDB_2019 (ProcessObjectsDecals, only what this function uses)
struct ProcessObjectsDecals_140d6a6f0
{
    char pad00[0x8];
    TextureProcessor_140d6a6f0 kProcessor;   // 08
    char pad10[0x10];
    unsigned int uiDegradeLevel;   // 20
};

// src: PC_PDB_2019 (`ProcessObjectsDecals::Run'::`2'::DoDecal, the local functor)
struct DoDecal_140d6a6f0
{
    int FUN_140d6a6f0(BSTempEffect* apDecal) throw();

    ProcessObjectsDecals_140d6a6f0* pProcess;  // 00
    int iResult;                     // 08
};

int DoDecal_140d6a6f0::FUN_140d6a6f0(BSTempEffect* apDecal) throw()
{
    BSDeferredDecal::BSDFDecal_140d6a6f0* pDecal = DAT_1458d4660->FUN_140182560(apDecal);
    pProcess->uiDegradeLevel = GetDesiredDegradeLevel(*(const NiPoint3*)((char*)pDecal + 0xa0), 0.0f);
    for (unsigned int i = 0; i < 10; ++i) {
        if (iResult != 1)
            break;
        NiPointer_140d6a6f0<NiTexture_140d6a6f0> sptex;
        FUN_141c979c0(sptex, pDecal->hTextures[i]);
        iResult = pProcess->kProcessor.Process(sptex.get());
    }
    return iResult;
}
}   // namespace f4m_140d6a6f0

// @f4 0x140d6a7a0
namespace f4m_140d6a7a0 {
struct Target;
void FUN_140d6d730(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140d6a7a0(Target** slot)
{
    FUN_140d6d730(*slot);
    return 1;
}
}   // namespace f4m_140d6a7a0

// @f4 0x140d6a7d0
namespace f4m_140d6a7d0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d6a7d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d6a7d0

// @f4 0x140d6a850
namespace f4m_140d6a850 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d6a850(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d6a850

// @f4 0x140d6a8e0
namespace f4m_140d6a8e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d6a8e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d6a8e0

// @f4 0x140d6a900
namespace f4m_140d6a900 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d6a900(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d6a900

// @f4 0x140d6a950
namespace f4m_140d6a950 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d6a950 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d6a950 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d6a950* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140d6a950* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d6a950(void* context, Entry140d6a950** item)
{
    EntryManager140d6a950* manager = DAT_1438ccfd0;
    Entry140d6a950* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d6a950

// @f4 0x140d6a9a0
namespace f4m_140d6a9a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d6a9a0(ManagedObject* const& object)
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
}   // namespace f4m_140d6a9a0

// @f4 0x140d6aa70
namespace f4m_140d6aa70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140d6aa70(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d6aa70

// @f4 0x140d6aac0
namespace f4m_140d6aac0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140d6aac0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d6aac0

// @f4 0x140d6ab10
namespace f4m_140d6ab10 {
struct Item;
struct Context;

uint32_t FUN_140d6a6f0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140d6ab10(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140d6a6f0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140d6ab10

// @f4 0x140d6ab80
namespace f4m_140d6ab80 {
extern "C" int32_t FUN_140d6d450(void* self, void* param);

struct FUN_140d6ab80_Struct {
    uint8_t unk00[0x128];
    void** unk128;
    uint16_t unk130;
    uint16_t unk132;
};

extern "C" uint32_t FUN_140d6ab80(FUN_140d6ab80_Struct* self, void** param)
{
    uint32_t result = 1;
    uint32_t i = 0;
    while (i < self->unk132) {
        void* ptr = self->unk128[i];
        if (ptr != nullptr) {
            int32_t val = FUN_140d6d450(param[1], ptr);
            *(int32_t*)param[0] = val;
            result = (*(int32_t*)param[0] == 0) ? 1 : 0;
        }
        ++i;
        if (result == 1) {
            continue;
        }
        break;
    }
    return result;
}
}   // namespace f4m_140d6ab80

// @f4 0x140d6ac00
namespace f4m_140d6ac00 {
struct Item_140d6ac00;

struct Owner_140d6ac00
{
    char pad00[0x128];
    Item_140d6ac00** items;     // 0x128
    uint16_t pad130;
    uint16_t count;             // 0x132

    int FUN_140d6ac00();
};

void FUN_140d6a120(Item_140d6ac00* item);

int Owner_140d6ac00::FUN_140d6ac00()
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= count)
            done = true;
        else
        {
            if (items[i])
                FUN_140d6a120(items[i]);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_140d6ac00

// @f4 0x140d6ac50
namespace f4m_140d6ac50 {
extern "C" int32_t FUN_140d6d450(void* self, void* param);

struct FUN_140d6ab80_Struct {
    uint8_t unk00[0x128];
    void** unk128;
    uint16_t unk130;
    uint16_t unk132;
};

extern "C" uint32_t FUN_140d6ac50(FUN_140d6ab80_Struct* self, void** param)
{
    uint32_t result = 1;
    uint32_t i = 0;
    while (i < self->unk132) {
        void* ptr = self->unk128[i];
        if (ptr != nullptr) {
            int32_t val = FUN_140d6d450(param[1], ptr);
            *(int32_t*)param[0] = val;
            result = (*(int32_t*)param[0] == 0) ? 1 : 0;
        }
        ++i;
        if (result == 1) {
            continue;
        }
        break;
    }
    return result;
}
}   // namespace f4m_140d6ac50

// @f4 0x140d6acd0
namespace f4m_140d6acd0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// An object in the scene graph.  src: RTTI
class NiAVObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode {
public:
    // NiNode::ForEachChild<_lambda_a5847fce980cbd43a2fe2943bdd945a1_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_140d6acd0(F& functor);

    uint8_t pad00[0x120];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// src: modding community (Buffout 4 PDB, name)
class ProcessObjectsLocal {
public:
    // ProcessObjectsLocal::UpdateRec  // src: modding community (Buffout 4 PDB)
    void FUN_140d6d730(NiAVObject* object);
};

// _lambda_a5847fce980cbd43a2fe2943bdd945a1_: updates each child (its type has no name in C++).
struct UpdateChildA5847fce {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        self->FUN_140d6d730(child);
        return BSContainer::kContinue;
    }

    ProcessObjectsLocal* self;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::FUN_140d6acd0<UpdateChildA5847fce>(UpdateChildA5847fce& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_140d6acd0

// @f4 0x140d6ad50
namespace f4m_140d6ad50 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent>*, BSTEventSink<BSResource::CacheEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_CacheEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_CacheEvent* a, const BSTEventSinkBSResource_CacheEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_CacheEventPtrArray& array, BSTEventSinkBSResource_CacheEvent*& key, BSTEventSinkBSResource_CacheEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_CacheEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d6ad50

// @f4 0x140d6adb0
namespace f4m_140d6adb0 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_CacheEventPtrArray& array, BSTEventSinkBSResource_CacheEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_CacheEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d6adb0

// @f4 0x140d6ae90
namespace f4m_140d6ae90 {
extern "C" void* DAT_142d3efe0;
extern "C" void* DAT_142d3eff8;
extern "C" void* DAT_145ac66b0;
extern "C" void* FUN_141b886a0();
extern "C" void FUN_140d6c290(void* a, void* b);

struct ArchiveCacheEvent_140d6ae90 {
    void* vtable;
    uint64_t unk08;
};

extern "C" ArchiveCacheEvent_140d6ae90* FUN_140d6ae90(ArchiveCacheEvent_140d6ae90* self)
{
    self->vtable = &DAT_142d3efe0;
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145ac66b0 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145ac66b0 = nullptr;
    }
    self->vtable = &DAT_142d3eff8;
    void* r = FUN_141b886a0();
    FUN_140d6c290(r, self);
    return self;
}
}   // namespace f4m_140d6ae90
