// src/f4staging/f4blk_140af0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140af50e0
namespace f4m_140af50e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140af50e0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140af50e0

// @f4 0x140af5130
namespace f4m_140af5130 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140af5130(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140af5130

// @f4 0x140af5180
namespace f4m_140af5180 {
// src: PC_PDB_2019 0x140af5180

struct MagicItem;

struct EffectSetting {
    uint8_t pad00[0x70];
    uint32_t uiFlags;
    uint8_t pad74[0x5c];
    uint32_t uiArchetype;

    bool IsHideInUI() const {
        return (static_cast<uint8_t>(uiFlags >> 15) & 1) != 0;
    }
};

struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* pEffectSetting;
};

extern void FUN_140bc4c60(MagicItem* apMagicItem, EffectItem* apEffect, float& arMagnitude, float& arDuration);

struct EffectSumFunctor {
    MagicItem** ppMagicItem;
    float* pfTotal;
};

class EffectItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    EffectItem** GetData() const {
        return static_cast<EffectItem**>(data);
    }

    uint32_t FUN_140af5180(const EffectSumFunctor& functor) const;
};

uint32_t EffectItemArray::FUN_140af5180(const EffectSumFunctor& functor) const {
    EffectItem** endIt = nullptr;
    EffectItem** it = nullptr;
    if (size != 0) {
        it = GetData();
    }
    if (size != 0) {
        endIt = GetData() + size;
    }

    for (; it != endIt; ++it) {
        EffectItem* pEffect = *it;
        EffectSetting* pSetting = pEffect->pEffectSetting;
        if (!pSetting->IsHideInUI() && pSetting->uiArchetype == 0x1fu) {
            float fMagnitude = 0.0f;
            float fDuration = 0.0f;
            FUN_140bc4c60(*functor.ppMagicItem, pEffect, fMagnitude, fDuration);
            *functor.pfTotal += fMagnitude * 0.01f;
        }
    }
    return 1;
}
}   // namespace f4m_140af5180

// @f4 0x140af5240
namespace f4m_140af5240 {
class HeapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct HeapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A heap array of 0x10-byte items (block at +0, count at +0x10).
struct HeapItem10Array {
    HeapItem10* data;     // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};

bool FUN_1401a6c20(HeapItem10* item, uint32_t unk);                // whether the item takes part
uint32_t FUN_140af2c70(HeapItem10Visitor* visitor, HeapItem10* item);  // visits one item; 1 continues the walk

// Visits the item when it takes part; an item that does not counts as 1.
inline uint32_t VisitIfActive_140af2c70(HeapItem10Visitor** visitor, HeapItem10* item)
{
    if (FUN_1401a6c20(item, 0)) {
        return FUN_140af2c70(*visitor, item);
    }
    return 1;
}

// src: reasoned name (one instance of a filtered walk template). Visits the taking-part items while the visitor
// answers 1 and returns the last answer (1 when nothing stopped it).
uint32_t FUN_140af5240(HeapItem10Array* array, HeapItem10Visitor** visitor)
{
    HeapItem10* it = array->size == 0 ? 0 : array->data;
    HeapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfActive_140af2c70(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af5240

// @f4 0x140af52d0
namespace f4m_140af52d0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140af5240(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140af52d0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140af5240(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af52d0

// @f4 0x140af5320
namespace f4m_140af5320 {
extern uint8_t DAT_142c496c8;

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct OutHolder {
    PtrArray* arr;
};

int FUN_140af5320(PtrArray* src, OutHolder* dstHolder)
{
    for (void* item : *src) {
        PtrArray* dst = dstHolder->arr;
        uint32_t cap = dst->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(dst);
        uint32_t index = dst->AddUninitialized(functor, cap, 8);
        *(void**)&functor = &DAT_142c496c8;
        if (index != 0xffffffff) {
            void** slot = (void**)dst->data + index;
            if (slot) {
                *slot = item;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140af5320

// @f4 0x140af53e0
namespace f4m_140af53e0 {
bool HasIndexedStackActivity(const void* item, unsigned int index);

struct ElementPair_140af53e0
{
    void* object;
    uint64_t unk08;
};

struct PairArray_140af53e0
{
    ElementPair_140af53e0* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct ObjectVtable_140af53e0
{
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Object_140af53e0
{
    ObjectVtable_140af53e0* vtable;
};

int FUN_1401a6cd0(void* object);
void* FUN_1401a7c70(void* object, int value);
void FUN_140c0ac70(void* object, void* arg1, void* arg2);

int FUN_140af53e0(PairArray_140af53e0* array, void** context)
{
    ElementPair_140af53e0* end = 0;
    ElementPair_140af53e0* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair_140af53e0* pair = begin; pair != end; ++pair)
    {
        if (HasIndexedStackActivity(pair, 0))
        {
            ObjectVtable_140af53e0* vtable = *(ObjectVtable_140af53e0**)pair;
            void* ctx = *context;
            if (vtable->kind == 0x2b)
            {
                int value = FUN_1401a6cd0(pair);
                void* result = FUN_1401a7c70(pair, value);
                void* arg2 = *(void**)ctx;
                FUN_140c0ac70(pair, result, arg2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140af53e0

// @f4 0x140af5480
namespace f4m_140af5480 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140af53e0(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140af5480(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140af53e0(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af5480

// @f4 0x140af54d0
namespace f4m_140af54d0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140af3ca0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140af54d0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140af3ca0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140af54d0

// @f4 0x140af5540
namespace f4m_140af5540 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140af54d0(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140af5540(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140af54d0(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af5540

// @f4 0x140af5680
namespace f4m_140af5680 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140af5590(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140af5680(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140af5590(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af5680

// @f4 0x140af56d0
namespace f4m_140af56d0 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker_140af2430 {
public:
    uint32_t FUN_140af2430(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_140af56d0(WalkedElementArray* array, ElementWalker_140af2430* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->FUN_140af2430(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af56d0

// @f4 0x140af5740
namespace f4m_140af5740 {
// Each element is tested against two values carried by the caller's context.
int FUN_140af59f0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140af5740(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140af59f0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140af5740

// @f4 0x140af57c0
namespace f4m_140af57c0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140af40b0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140af57c0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140af40b0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140af57c0

// @f4 0x140af5830
namespace f4m_140af5830 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140af57c0(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140af5830(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140af57c0(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af5830

// @f4 0x140af5880
namespace f4m_140af5880 {
// addr: 0x140af5880
// src: public symbol name, PC_PDB_2019 0x140af5880
// BSTArray<EnchantmentItem*,BSTArrayHeapAllocator>::ForEach with the InventoryUserUIInterface lambda
// that visits every effect of every enchantment in the array.

enum ForEachResult_140af5880 {
    kStop_140af5880 = 0,
    kContinue_140af5880 = 1,
};

class EffectItem_140af5880;

// Element array: the heap allocator (data, capacity) followed by the element count.
template <class T>
struct ItemArray_140af5880 : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator_140af5880 {
        T* p;
        iterator_140af5880(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator_140af5880& operator++() { ++p; return *this; }
        bool operator!=(const iterator_140af5880& o) const { return p != o.p; }
    };
    iterator_140af5880 begin() const { return iterator_140af5880(size == 0 ? nullptr : static_cast<T*>(data)); }
    iterator_140af5880 end() const { return iterator_140af5880(size == 0 ? nullptr : static_cast<T*>(data) + size); }

    template <class Functor>
    ForEachResult_140af5880 ForEach(const Functor& functor) const {
        iterator_140af5880 it = begin();
        const iterator_140af5880 last = end();
        for (; it != last; ++it) {
            if (functor(*it) != kContinue_140af5880) {
                return kStop_140af5880;
            }
        }
        return kContinue_140af5880;
    }
};

// Captures of the per-effect lambda: three pointers held by value.
struct VisitEffect_140af5880 {
    void* pCapture00;
    void* pCapture08;
    void* pCapture10;
};

// per-effect lambda call operator
ForEachResult_140af5880 FUN_140af2a80(const VisitEffect_140af5880* apThis, EffectItem_140af5880* apEffect);

// MagicItem fields before the effect list (0x00-0x97); this function reads none of them.
class EnchantmentItem_140af5880 {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    ItemArray_140af5880<EffectItem_140af5880*> listOfEffects;   // 0x98
};

struct VisitEffectFunctor_140af5880 {
    ForEachResult_140af5880 operator()(EffectItem_140af5880* apEffect) const { return FUN_140af2a80(&Lambda, apEffect); }

    VisitEffect_140af5880 Lambda;
};

// Captures of the outer lambda, copied into the per-effect lambda for each enchantment.
struct ForEachEnchantmentEffect_140af5880 {
    ForEachResult_140af5880 operator()(EnchantmentItem_140af5880* apEnchantment) const {
        if (apEnchantment) {
            VisitEffectFunctor_140af5880 visitor = {{pCapture00, pCapture08, pCapture10}};
            apEnchantment->listOfEffects.ForEach(visitor);
        }
        return kContinue_140af5880;
    }

    void* pCapture00;
    void* pCapture08;
    void* pCapture10;
};

struct EnchantmentArray_140af5880 : ItemArray_140af5880<EnchantmentItem_140af5880*> {
    ForEachResult_140af5880 FUN_140af5880(const ForEachEnchantmentEffect_140af5880& functor) const;
};

ForEachResult_140af5880 EnchantmentArray_140af5880::FUN_140af5880(const ForEachEnchantmentEffect_140af5880& functor) const {
    for (iterator_140af5880 it = begin(), last = end(); it != last; ++it) {
        if (functor(*it) != kContinue_140af5880) {
            return kStop_140af5880;
        }
    }
    return kContinue_140af5880;
}
}   // namespace f4m_140af5880

// @f4 0x140af5970
namespace f4m_140af5970 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker_140af2a80 {
public:
    uint32_t FUN_140af2a80(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_140af5970(WalkedElementArray* array, ElementWalker_140af2a80* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->FUN_140af2a80(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af5970

// @f4 0x140af59f0
namespace f4m_140af59f0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140af59f0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140af59f0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140af59f0

// @f4 0x140af5ac0
namespace f4m_140af5ac0 {
struct Typed_140af5ac0
{
    char pad00[0x1a];
    uint8_t kind;                   // 0x1a
};

struct Item_140af5ac0
{
    uint32_t id;                    // 0x00
    uint32_t pad04;
    Typed_140af5ac0* typed;         // 0x08
};

struct Limit_140af5ac0
{
    char pad00[0x20];
    uint32_t value;                 // 0x20
};

struct Cursor_140af5ac0
{
    Typed_140af5ac0* typed;         // 0x00
    Limit_140af5ac0* limit;         // 0x08
};

struct Sink_140af5ac0;

struct Context_140af5ac0
{
    Cursor_140af5ac0* cursor;       // 0x00
    struct Ref_140af5ac0
    {
        Typed_140af5ac0** typed;    // 0x00
        Sink_140af5ac0* sink;       // 0x08
    }* ref;                         // 0x08
};

bool HasIndexedStackActivity(const void* stack, uint32_t index);
int FUN_1401a6cd0(Cursor_140af5ac0* cursor);
void FUN_140af4960(Sink_140af5ac0* sink, Cursor_140af5ac0* cursor, int value);

struct Array_140af5ac0
{
    char pad00[8];
    Item_140af5ac0** data;          // 0x08
    uint32_t size;                  // 0x10

    int FUN_140af5ac0(Context_140af5ac0* ctx);
};

int Array_140af5ac0::FUN_140af5ac0(Context_140af5ac0* ctx)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        Item_140af5ac0* item = data[i];
        if (!item)
            continue;
        uint32_t id = item->id;
        Cursor_140af5ac0* cursor = ctx->cursor;
        cursor->typed = item->typed;
        if (cursor->limit)
            cursor->limit->value = id < 1 ? 1 : id;
        Context_140af5ac0::Ref_140af5ac0* ref = ctx->ref;
        Cursor_140af5ac0* c = ctx->cursor;
        if (c->typed->kind == (*ref->typed)->kind && HasIndexedStackActivity(c, 0))
            FUN_140af4960(ref->sink, c, FUN_1401a6cd0(c));
    }
    return 1;
}
}   // namespace f4m_140af5ac0

// @f4 0x140af5b90
namespace f4m_140af5b90 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140af3ca0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140af3ca0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140af5b90(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140af5b90

// @f4 0x140af5c20
namespace f4m_140af5c20 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140af40b0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140af40b0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140af5c20(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140af5c20

// @f4 0x140af5cf0
namespace f4m_140af5cf0 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140af5880(void* target, Output* output);
void FUN_140af2190(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140af5cf0(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140af5880(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140af2190(output, value);
    }
}
}   // namespace f4m_140af5cf0

// @f4 0x140af5da0
namespace f4m_140af5da0 {
extern "C" int32_t FUN_140af2f80(void* context, void* element);

struct ListElement { uint8_t m_auData[0x20]; };
struct ListOwner
{
    uint8_t m_auGap00[0x60];
    ListElement* m_pData;  // 0x60
    uint8_t m_auGap68[8];
    uint32_t m_uCount;     // 0x70
    uint32_t m_uPad74;     // 0x74
    uint8_t m_uField78;    // 0x78
};

struct Range
{
    ListElement* m_pBegin;  // 0x00
    ListElement* m_pEnd;    // 0x08
};

static inline Range MakeRange(ListOwner* self)
{
    Range range;
    range.m_pEnd = NULL;
    range.m_pBegin = NULL;

    uint32_t count = self->m_uCount;
    if (count)
    {
        range.m_pBegin = self->m_pData;
        range.m_pEnd = range.m_pBegin + count;
    }
    return range;
}

void FUN_140af5da0(ListOwner* self, void* context)
{
    Range range = MakeRange(self);

    for (ListElement* it = range.m_pBegin; it != range.m_pEnd; ++it)
    {
        if (self->m_uField78)
            return;

        if (FUN_140af2f80(context, it) == 0)
            return;
    }
}
}   // namespace f4m_140af5da0

// @f4 0x140af5e10
namespace f4m_140af5e10 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* FUN_1401a3650(void* registry, Form* form);
void FUN_140af6840(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140af5e10(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140af6840(handler, &pack);
    }
}
}   // namespace f4m_140af5e10

// @f4 0x140af5e80
namespace f4m_140af5e80 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* FUN_1401a3650(void* registry, Form* form);
void FUN_140af6c80(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140af5e80(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140af6c80(handler, &pack);
    }
}
}   // namespace f4m_140af5e80

// @f4 0x140af5ef0
namespace f4m_140af5ef0 {
// src: PC_PDB_2019 0x140af5ef0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_b2a4f8bf62ad04459a1fd73e332c0ad6> >

struct BGSInventoryItem;

// src: PDB 1.10.155 (InventoryInterface::Handle)
struct InventoryInterfaceHandle {
	unsigned int uiID; // +0x00
};

// src: PDB 1.10.155
class InventoryUserUIInterfaceEntry {
public:
	InventoryInterfaceHandle hInvHandle; // +0x00
	unsigned short usStackIndexA[4];     // +0x08
};

// src: PDB 1.10.155 (capture object of the stack visitor)
struct EntryStackSearch {
	InventoryUserUIInterfaceEntry* entry; // +0x00
	unsigned int* uiourStackID;           // +0x08
	unsigned int* uiitemStackID;          // +0x10
	const void* arFunctor;                // +0x18
};

// src: PDB 1.10.155 (BGSInventoryInterface* pinstanceS)
extern void* DAT_1458d4980;

BGSInventoryItem* FUN_1401a3650(void* inventory, unsigned int* uiID);
__int64 FUN_140af66d0(BGSInventoryItem* item, EntryStackSearch* arFunctor);

void FUN_140af5ef0(InventoryUserUIInterfaceEntry* self, const void* arFunctor)
{
	BGSInventoryItem* item = FUN_1401a3650(DAT_1458d4980, &self->hInvHandle.uiID);
	if (item) {
		EntryStackSearch search;
		unsigned int uiourStackID = 0;
		unsigned int uiitemStackID = 0;

		search.entry = self;
		search.uiourStackID = &uiourStackID;
		search.arFunctor = arFunctor;
		search.uiitemStackID = &uiitemStackID;
		FUN_140af66d0(item, &search);
	}
}
}   // namespace f4m_140af5ef0

// @f4 0x140af5f60
namespace f4m_140af5f60 {
// src: reasoned 0x140af5f60
struct BGSInventoryItem_x { char pad[8]; struct Stack_x* pStack; };
struct Stack_x { char pad[0x10]; Stack_x* pNext; char pad2[8]; unsigned int count; };
class BGSInventoryItem { public: char pad[8]; Stack_x* pStack; };
class BGSInventoryInterface { public: const BGSInventoryItem* RequestInventoryItem(const unsigned int& h) const; };
extern BGSInventoryInterface* DAT_1458d4980;
struct Entry_x {
    unsigned int handle;
    unsigned int pad;
    unsigned int cap;
    unsigned int pad2;
    union { unsigned short inl[4]; unsigned short* heap; } data;
    unsigned int size;
};
struct Lambda_x { int* total; };
void FUN_140af5f60(Entry_x* self, const Lambda_x& f) {
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(self->handle);
    if (!item) return;
    Stack_x* s = item->pStack;
    unsigned int idx = 0, n = 0;
    while (s) {
        int cont = 1;
        unsigned short* arr = (self->cap & 0x80000000) ? self->data.inl : self->data.heap;
        if (arr[idx] == n) {
            *f.total += s->count;
            ++idx;
            if (idx == self->size) cont = 0;
        }
        s = s->pNext;
        ++n;
        if (cont == 1) continue;
        return;
    }
}
}   // namespace f4m_140af5f60

// @f4 0x140af5ff0
namespace f4m_140af5ff0 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* FUN_1401a3650(void* registry, Form* form);
void FUN_140af6790(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140af5ff0(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140af6790(handler, &pack);
    }
}
}   // namespace f4m_140af5ff0
