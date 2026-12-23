// src/f4staging/f4blk_1407e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1407e6020
namespace f4m_1407e6020 {
class Actor;
class WadingWaterData;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    unsigned int m_uiHandle;
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_uiHandle(other.m_uiHandle) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T>
class NiTPointerAllocator {
public:
};

template <class TKey, class TVAL>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVAL m_val;
};

template <class TheAllocator, class TKey, class TVAL>
class NiTMapBase {
public:
    struct AntiBloatAllocator : public TheAllocator {
        unsigned int m_uiCount;
    };

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKey key) const;
    virtual bool IsKeysEqual(TKey key1, TKey key2) const;
    virtual void SetValue(NiTMapItem<TKey, TVAL>* pkItem, TKey key, TVAL val);
    virtual void ClearValue(NiTMapItem<TKey, TVAL>* pkItem);
    virtual NiTMapItem<TKey, TVAL>* NewItem();
    virtual void DeleteItem(NiTMapItem<TKey, TVAL>* pkItem);

    void SetAt(TKey key, TVAL val);

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVAL>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

// src: PC_PDB_2019 0x1407e6020
template <class TheAllocator, class TKey, class TVAL>
void NiTMapBase<TheAllocator, TKey, TVAL>::SetAt(TKey key, TVAL val)
{
    unsigned int uiIndex = KeyToHashIndex(key);
    NiTMapItem<TKey, TVAL>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem != 0)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            pkItem->m_val = val;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }

    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    m_kAllocator.m_uiCount++;
}

template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>::SetAt(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > key, WadingWaterData* val);
}   // namespace f4m_1407e6020

// @f4 0x1407e61a0
namespace f4m_1407e61a0 {
// The map this vtable slot belongs to: NiTMapBase<NiTPointerAllocator<unsigned __int64>,
// BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData *>, named for the class key its
// own vtable carries. The map built on this one, NiTPointerMap with the same key and value, reaches this
// slot through the same entry, so the code is the base's.
// src: RTTI (??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@6B@)
// The table's other entries hash a key, say whether two keys are the same, and pass entries to and back
// from an allocator: filling an entry in is the work left here, and it is why the map itself is not read.
// The member keeps its placeholder name - RTTI gives the class, and nothing in the executable names the slot.

struct WadingWaterData;                       // the map's value; never looked inside here

// One actor handle, the key entries are found under.
// src: RTTI (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
struct ActorHandle {
    uint32_t id;
};

// An entry of the map, as far as filling one in goes: the key it stands for and the data behind it.
struct WadingWaterMapEntry {
    void* field_00;                           // +0x00: not written here
    ActorHandle key;                          // +0x08
    WadingWaterData* data;                    // +0x10: cleared again when the entry goes back to the allocator
};

struct NiTMapBaseWadingWaterData {
    void FUN_1407e61a0(WadingWaterMapEntry* entry, const ActorHandle& key, WadingWaterData* data);
};

// Fills an entry with a key and the data found under it. The map is not consulted.
void NiTMapBaseWadingWaterData::FUN_1407e61a0(WadingWaterMapEntry* entry, const ActorHandle& key, WadingWaterData* data)
{
    // Written through a reference to the entry's own key, which takes the key first and only then points
    // the entry at its data; a plain member write here is free to move behind the write below.
    ActorHandle& slot = entry->key;
    slot = key;
    entry->data = data;
}
}   // namespace f4m_1407e61a0

// @f4 0x1407e61b0
namespace f4m_1407e61b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// BSSpinLock::try_lock: takes the lock without waiting; the owning thread may take it again.  src: CommonLibF4 (BSLock.h)
bool BSSpinLock_TryLock(BSSpinLock* lock)
{
    const uint32_t id = GetCurrentThreadId();
    if (lock->owningThread == id) {
        _InterlockedIncrement((long*)&lock->lockCount);
        return true;
    }
    const bool locked = _InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) == 0;
    if (locked) {
        lock->owningThread = id;
        _mm_mfence();
    }
    return locked;
}
}   // namespace f4m_1407e61b0

// @f4 0x1407e62e0
namespace f4m_1407e62e0 {
struct Reference_1407e6380;

struct Reference_1407e62e0;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

struct Reference_1407e62e0
{
    uint8_t unk00[0x28];             
    uint32_t handleBits;             
};

struct HandlePair_1407e62e0
{
    uint32_t first;                  
    uint32_t second;                 
    void* context;                   
    uint32_t unk10;                  
    uint32_t unk14;                  
};

HandlePair_1407e62e0* FUN_1407e62e0(HandlePair_1407e62e0* out, Reference_1407e62e0* first,
                                    Reference_1407e62e0* second, void* context,
                                    uint32_t value1, uint32_t value2)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->unk10 = value1;
    out->unk14 = value2;
    return out;
}
}   // namespace f4m_1407e62e0

// @f4 0x1407e6380
namespace f4m_1407e6380 {
struct Reference_1407e6380;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t* handle, Reference_1407e6380* reference);

// A reference object; only its handle bits are read here.
struct Reference_1407e6380
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  // 0x28
};

// A pair of handles with the pointer and flag that travel with them.
struct HandlePair_1407e6380
{
    uint32_t first;       // 0x00
    uint32_t second;      // 0x04
    void* context;        // 0x08
    uint8_t flag;         // 0x10
};

HandlePair_1407e6380* FUN_1407e6380(HandlePair_1407e6380* out, Reference_1407e6380* first,
                                    Reference_1407e6380* second, void* context, uint8_t flag)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace f4m_1407e6380

// @f4 0x1407e6420
namespace f4m_1407e6420 {
struct Reference_1407e6380;

struct Reference_1407e6420;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

struct Reference_1407e6420
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct HandlePair_1407e6420
{
    uint32_t first;   
    uint32_t second;  
};

HandlePair_1407e6420* FUN_1407e6420(HandlePair_1407e6420* out, Reference_1407e6420* first,
                                    Reference_1407e6420* second)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        out->second = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)second);
        out->second = resolved;
    }
    return out;
}
}   // namespace f4m_1407e6420

// @f4 0x1407e64c0
namespace f4m_1407e64c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407e64c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e64c0

// @f4 0x1407e6540
namespace f4m_1407e6540 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407e6540(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e6540

// @f4 0x1407e65d0
namespace f4m_1407e65d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407e65d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407e65d0

// @f4 0x1407e6620
namespace f4m_1407e6620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407e6620(ManagedObject* const& object)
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
}   // namespace f4m_1407e6620

// @f4 0x1407e66a0
namespace f4m_1407e66a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407e66a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407e66a0

// @f4 0x1407e66c0
namespace f4m_1407e66c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407e66c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407e66c0

// @f4 0x1407e66f0
namespace f4m_1407e66f0 {
struct Functor_1407e66f0 {
    void* vftable;
    void* alloc;
};

struct Obj_1407e66f0 {
    char* m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint32_t m_o10;
};

extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* arr, void* functor, uint32_t cap, uint32_t elemSize);
extern void FUN_1407ee2a0(void* slot, uint32_t a2, void* a3, void* a4);

uint32_t FUN_1407e66f0(Obj_1407e66f0* self, uint32_t a2, void* a3, void* a4) {
    Functor_1407e66f0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.alloc = self;
    uint32_t idx = FUN_141b10d80(&self->m_o10, &functor, self->m_o8, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* slot = self->m_o0 + (uint64_t)idx * 0x18;
        if (slot) {
            FUN_1407ee2a0(slot, a2, a3, a4);
        }
    }
    return idx;
}
}   // namespace f4m_1407e66f0

// @f4 0x1407e6790
namespace f4m_1407e6790 {
struct BSString {
    char* data;
    unsigned short length, capacity;
};

class BGSStoryEventMember {
public:
    enum DATA_TYPE : int {};
    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* tag) {
        FUN_1407ee2a0(type, name, tag);
    }

private:
    DATA_TYPE dataType;
    unsigned tagCode;
    BSString memberName;
    void FUN_1407ee2a0(DATA_TYPE type, const char* name, const char* tag) throw();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template <class T, class Allocator>
template <class P0, class P1, class P2>
// src: PC_PDB_2019 0x1407e6790
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1, aP2);
}

template void BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::ConstructItems(
    unsigned, unsigned, BGSStoryEventMember::DATA_TYPE, const char*, const char*);
}   // namespace f4m_1407e6790

// @f4 0x1407e6810
namespace f4m_1407e6810 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern int DAT_14374ab0c;
extern char DAT_145a57b70[];
void FUN_1407e6c30();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* manager, void* first, void* second, void* descriptor, bool flag);

// src: reasoned name (registers an entry with the manager under thread context 0x6c and keeps its handle)
void* RegisterManagedEntry_1407e6810(void* result, void* first, void* second, bool flag)
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e6c30();
    DAT_14374ab0c = FUN_1407ed0b0(FUN_14038ad70(), first, second, DAT_145a57b70, flag);
    DAT_146a8c9c0 = savedContext;
    return result;
}
}   // namespace f4m_1407e6810

// @f4 0x1407e68b0
namespace f4m_1407e68b0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab08;
extern char DAT_145a57b50;

void FUN_1407e6de0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e68b0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e6de0();
    DAT_14374ab08 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57b50, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e68b0

// @f4 0x1407e6950
namespace f4m_1407e6950 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab10;
extern char DAT_145a57b88;

void FUN_1407e6ff0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e6950(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e6ff0();
    DAT_14374ab10 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57b88, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e6950

// @f4 0x1407e69f0
namespace f4m_1407e69f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407e69f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407e69f0

// @f4 0x1407e6a10
namespace f4m_1407e6a10 {
void FUN_1407e6b80(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1407e6a10(void* apArg1)
{
    FUN_1407e6b80(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1407e6a10

// @f4 0x1407e6a40
namespace f4m_1407e6a40 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(void* once, void* state);

// The block holder.  src: reasoned name
struct BlockHolder
{
    char pad0[8];
    void* m_pBlock;  // +0x08
};

// Releases the held block.  src: reasoned name
void FUN_1407e6a40(BlockHolder* self)
{
    void* block = self->m_pBlock;
    if (!block)
        return;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
    self->m_pBlock = NULL;
}
}   // namespace f4m_1407e6a40

// @f4 0x1407e6aa0
namespace f4m_1407e6aa0 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, int* state);

// Returns the block to the engine heap.  src: reasoned name
static inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

// An object owning one heap block at 0x08.  src: reasoned name
struct OwnedObject {
    uint8_t m_pad00[0x08];
    void* m_pBlock;  // 0x08
};

// Releases the owned block and, when asked, the object itself.
// src: reasoned name (scalar deleting destructor shape)
void* FUN_1407e6aa0(OwnedObject* self, uint32_t flags)
{
    if (self->m_pBlock != NULL) {
        FreeBlock(self->m_pBlock);
        self->m_pBlock = NULL;
    }
    if (flags & 1)
        FreeBlock(self);
    return self;
}
}   // namespace f4m_1407e6aa0

// @f4 0x1407e6b40
namespace f4m_1407e6b40 {
struct BGSStoryEventMember;  // BGSStoryEventMember

// BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>
struct BGSStoryEventMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryEventMemberArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSStoryEventMember) */);
}
}   // namespace f4m_1407e6b40

// @f4 0x1407e6b80
namespace f4m_1407e6b80 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_1407e6b80(int64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      destination2 = (int64_t *)(*argument1 + 8);
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1407e6b80

// @f4 0x1407e6c30
namespace f4m_1407e6c30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e6c30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e6c30Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407e6c30Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e6c30Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e6c30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e6c30Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e6c30Entry* slot = static_cast<Unknown1407e6c30Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e6c30Array DAT_145a57b70;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void FUN_1407e6c30()
{
    DAT_145a57b70.Add(0, "Victim", DAT_142d02fdc);
    DAT_145a57b70.Add(0, "Attacker", DAT_142d02fe0);
    DAT_145a57b70.Add(2, "Location", DAT_142d02fec);
    DAT_145a57b70.Add(3, "Crime", DAT_142d02ff0);
}
}   // namespace f4m_1407e6c30
