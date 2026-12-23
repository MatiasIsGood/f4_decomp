// src/f4staging/f4blk_140dd0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140dd40f0
namespace f4m_140dd40f0 {
// The object a stored entry points at.  src: reasoned name
struct EntryType
{
    char pad0[0x1A];
    unsigned char m_ucKind;  // +0x1A
};

// One stored entry.  src: reasoned name
struct Entry
{
    EntryType* m_pType;      // +0x00
    char pad08[0x10];
    unsigned int m_uiValue;  // +0x18
    char pad1C[0x0C];
};

// The array of stored entries.  src: reasoned name
struct EntryArray
{
    Entry* m_pData;          // +0x00
    char pad08[8];
    unsigned int m_uiCount;  // +0x10
};

// The lookup context.  src: reasoned name
struct LookupContext
{
    void* m_pKey;       // +0x00
    void* m_pFlagsRef;  // +0x08
};

// The engine object the lookup reads from.  src: reasoned name
extern "C" void* DAT_145ac64f0;

void FUN_140d5b220(void* aOwner, void* aFlags, EntryType* aType, unsigned int aValue);

// The first entry, or NULL when the array is empty.  src: reasoned name
static Entry* Begin(EntryArray* self)
{
    if (self->m_uiCount == 0)
        return NULL;
    return self->m_pData;
}

// One past the last entry, or NULL when the array is empty.  src: reasoned name
static Entry* End(EntryArray* self)
{
    if (self->m_uiCount == 0)
        return NULL;
    return self->m_pData + self->m_uiCount;
}

// Applies the context to every stored entry whose kind matches the context key.
// src: reasoned name
int FUN_140dd40f0(EntryArray* self, LookupContext* ctx)
{
    Entry* begin = Begin(self);
    Entry* end = End(self);

    for (Entry* entry = begin; entry != end; entry = (Entry*)((char*)entry + 0x28))
    {
        unsigned char key = *(unsigned char*)ctx->m_pKey;
        if (entry->m_pType->m_ucKind == key)
            FUN_140d5b220(DAT_145ac64f0, *(void**)ctx->m_pFlagsRef, entry->m_pType, entry->m_uiValue);
    }
    return 1;
}
}   // namespace f4m_140dd40f0

// @f4 0x140dd41d0
namespace f4m_140dd41d0 {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140dd41d0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140dd41d0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->unknown008(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd41d0

// @f4 0x140dd4240
namespace f4m_140dd4240 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd4240 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd4240* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd4240* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd4240 {
    explicit ReadLockGuard140dd4240(ReadWriteLock140dd4240* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd4240() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd4240* lock;
};

struct Collection140dd4240 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd4240 lock;  // 78

    void FUN_140dd4240(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd41d0(void* items, void* argument) throw();

// Run FUN_140dd41d0 on the items under the read lock.
void Collection140dd4240::FUN_140dd4240(void* argument)
{
    ReadLockGuard140dd4240 guard(&lock);
    FUN_140dd41d0(items, argument);
}
}   // namespace f4m_140dd4240

// @f4 0x140dd4290
namespace f4m_140dd4290 {
// The search arguments: the key to look for, an optional comparison function
// and the flag it or the caller sets on a match.  src: reasoned name
struct FindArgs {
    uint64_t key;     // 0x00
    int32_t compare;  // 0x08
    bool found;       // 0x0c
};

// One element of the searched array.  src: reasoned name
struct FindItem {
    uint64_t key;     // 0x00
    uint64_t value;   // 0x08
};

// The searched array: the block and the element count.  src: reasoned name
struct FindArray {
    FindItem* data;       // 0x00
    unsigned char pad08[8];
    uint32_t count;       // 0x10

    // First element of the block, or null when the array is empty.
    // src: reasoned name
    FindItem* begin() const { return count == 0 ? 0 : data; }
    // One past the last element, or null when the array is empty.
    // src: reasoned name
    FindItem* end() const { return count == 0 ? 0 : data + count; }
};

// Compares one element in detail with the search arguments.  src: traced callee
extern "C" void FUN_140dd8b30(FindItem* item, FindArgs* args);

// Searches the array for the key; returns 0 when the arguments report a match
// and 1 when the key is not found.  src: reasoned name
int32_t FUN_140dd4290(FindArray* self, FindArgs* args)
{
    int32_t keep = 1;
    uint32_t count = self->count;
    FindItem* first = self->begin();
    FindItem* last = self->end();
    if (first != last) {
        for (FindItem* it = first; it != last; ++it) {
            if (it->key == args->key) {
                if (args->compare != 0)
                    FUN_140dd8b30(it, args);
                else
                    args->found = true;
            }
            keep = args->found == false;
            if (keep != 1)
                break;
        }
    }
    return keep;
}
}   // namespace f4m_140dd4290

// @f4 0x140dd4330
namespace f4m_140dd4330 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd4330 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd4330* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd4330* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd4330 {
    explicit ReadLockGuard140dd4330(ReadWriteLock140dd4330* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd4330() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd4330* lock;
};

struct Collection140dd4330 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd4330 lock;  // 78

    void FUN_140dd4330(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd4290(void* items, void* argument) throw();

// Run FUN_140dd4290 on the items under the read lock.
void Collection140dd4330::FUN_140dd4330(void* argument)
{
    ReadLockGuard140dd4330 guard(&lock);
    FUN_140dd4290(items, argument);
}
}   // namespace f4m_140dd4330

// @f4 0x140dd4380
#pragma push_macro("ReferenceEffect_140dd4380")
namespace f4m_140dd4380 {
// addr: 0x140dd4380
// src: public symbol name, PC_PDB_2019 0x140dd4380
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<FlagRestartMagicShaderForActorFunctor>:
// walks the temp effects and flags every reference effect of type 10 that targets the functor's actor
// for a magic shader restart.

#define ReferenceEffect_140dd4380 ReferenceEffect

class Actor;

namespace BSContainer {
enum ForEachResult_140dd4380 {
    Stop = 0,
    Continue = 1,
};
}

class BSTempEffect_140dd4380
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual int GetEffectType();

    unsigned char pad08[0x118 - 8];
    unsigned int uiFlags;
};

class ReferenceEffect_140dd4380 : public BSTempEffect_140dd4380
{
public:
    Actor* GetTargetActor();
};

struct EffectPointer_140dd4380
{
    BSTempEffect_140dd4380* pObject;
};

struct FlagRestartMagicShaderForActorFunctor_140dd4380
{
    Actor* pActor;

    BSContainer::ForEachResult_140dd4380 operator()(BSTempEffect_140dd4380* apEffect) const
    {
        if (!apEffect)
            return BSContainer::Continue;

        if (apEffect->GetEffectType() != 10)
            return BSContainer::Continue;

        if (static_cast<ReferenceEffect_140dd4380*>(apEffect)->GetTargetActor() != pActor)
            return BSContainer::Continue;

        apEffect->uiFlags |= 4;
        return BSContainer::Continue;
    }
};

struct EffectArray_140dd4380
{
    EffectPointer_140dd4380* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;

    class iterator_140dd4380
    {
    public:
        explicit iterator_140dd4380(const EffectPointer_140dd4380* apCurrent = 0) : pCurrent(apCurrent) {}
        const EffectPointer_140dd4380& operator*() const { return *pCurrent; }
        iterator_140dd4380& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator_140dd4380& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        const EffectPointer_140dd4380* pCurrent;
    };

    iterator_140dd4380 begin() const
    {
        if (!uiSize)
            return iterator_140dd4380();
        return iterator_140dd4380(pData);
    }

    iterator_140dd4380 end() const
    {
        return iterator_140dd4380(uiSize ? pData + uiSize : 0);
    }

    BSContainer::ForEachResult_140dd4380 FUN_140dd4380(FlagRestartMagicShaderForActorFunctor_140dd4380& arFunctor) const;
};

BSContainer::ForEachResult_140dd4380 EffectArray_140dd4380::FUN_140dd4380(
    FlagRestartMagicShaderForActorFunctor_140dd4380& arFunctor) const
{
    for (iterator_140dd4380 iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (arFunctor((*iter).pObject) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140dd4380
#pragma pop_macro("ReferenceEffect_140dd4380")

// @f4 0x140dd4410
namespace f4m_140dd4410 {
struct Actor {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual bool CanUse();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual bool IsFree();
};

struct Pair {
    Actor* object;
    void* unk08;
};

struct PairArray {
    Pair* data;         // 00
    uint32_t capacity;  // 08
    uint32_t unk0c;
    uint32_t size;      // 10
    Pair* begin() { return size == 0 ? 0 : data; }
    Pair* end() { return size == 0 ? 0 : data + size; }
};

static inline int Check(Pair* p, Actor** out)
{
    int r = 1;
    if (p->object && p->object->CanUse() && p->object->IsFree()) {
        *out = p->object;
        r = 0;
    }
    return r;
}

int FUN_140dd4410(PairArray* self, Actor** out)
{
    int result = 1;
    Pair* it = self->begin();
    Pair* last = self->end();
    while (it != last) {
        result = Check(it, out);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140dd4410

// @f4 0x140dd44c0
namespace f4m_140dd44c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd44c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd44c0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd44c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd44c0 {
    explicit ReadLockGuard140dd44c0(ReadWriteLock140dd44c0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd44c0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd44c0* lock;
};

struct Collection140dd44c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd44c0 lock;  // 78

    void FUN_140dd44c0(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd4410(void* items, void* argument) throw();

// Run FUN_140dd4410 on the items under the read lock.
void Collection140dd44c0::FUN_140dd44c0(void* argument)
{
    ReadLockGuard140dd44c0 guard(&lock);
    FUN_140dd4410(items, argument);
}
}   // namespace f4m_140dd44c0

// @f4 0x140dd4510
namespace f4m_140dd4510 {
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

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::SumStackCounts  // src: modding community (Buffout 4 PDB)
    int32_t FUN_1401a61d0();

    TESBoundObject* object;
    void* stacks;
};

// The kind of object a package uses.  src: modding community (Buffout 4 PDB, name)
enum PACKAGE_OBJECT_TYPE {
    kNone = 0
};

// src: RTTI
class TESPackage {
public:
    // TESPackage::FormMatchesPackageObjectType  // src: modding community (Buffout 4 PDB)
    static bool FUN_14071e0c0(TESForm* form, PACKAGE_OBJECT_TYPE type);
    // TESPackage::GetObjectTypeFromForm  // src: modding community (Buffout 4 PDB)
    static PACKAGE_OBJECT_TYPE FUN_14071e420(TESForm* form);
};

// src: RTTI
class AIProcess {
public:
    // AIProcess::SetItemBeingUsed  // src: modding community (Buffout 4 PDB)
    void FUN_140e2a510(TESBoundObject* object);
};

// Counts the items that are one object or one package object type, up to a number.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
struct HasObjectsFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if ((object && object == item.object) || (!object && type && TESPackage::FUN_14071e0c0(item.object, type))) {
            count += item.FUN_1401a61d0();
            if (process) {
                process->FUN_140e2a510(item.object);
            }
            foundType = TESPackage::FUN_14071e420(item.object);
        }
        return count < wanted ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESBoundObject* object;
    PACKAGE_OBJECT_TYPE type;       // src: reasoned (+0x8)
    int32_t wanted;                 // src: reasoned (+0xc)
    AIProcess* process;             // src: reasoned (+0x10)
    PACKAGE_OBJECT_TYPE foundType;  // src: reasoned (+0x18)
    int32_t count;                  // src: reasoned (+0x1c)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<HasObjectsFunctor>(HasObjectsFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd4510

// @f4 0x140dd45d0
namespace f4m_140dd45d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd45d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd45d0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd45d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd45d0 {
    explicit ReadLockGuard140dd45d0(ReadWriteLock140dd45d0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd45d0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd45d0* lock;
};

struct Collection140dd45d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd45d0 lock;  // 78

    void FUN_140dd45d0(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd4510(void* items, void* argument) throw();

// Run FUN_140dd4510 on the items under the read lock.
void Collection140dd45d0::FUN_140dd45d0(void* argument)
{
    ReadLockGuard140dd45d0 guard(&lock);
    FUN_140dd4510(items, argument);
}
}   // namespace f4m_140dd45d0

// @f4 0x140dd4620
namespace f4m_140dd4620 {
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

uint32_t FUN_1401ab280(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140dd4620(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1401ab280(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd4620

// @f4 0x140dd4690
namespace f4m_140dd4690 {
struct Visitor;
struct Entry;
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
    void* allocator;
};

struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t state;
};

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);
uint32_t FUN_140dd4620(EntryArray* entries, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct GuardedEntries
{
    uint8_t ownerState[0x58];
    EntryArray entries;
    ReadWriteLock lock;

    void FUN_140dd4690(Visitor* visitor);
};

void GuardedEntries::FUN_140dd4690(Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&lock);
    FUN_140dd4620(&entries, visitor);
    scope.Leave();
}
}   // namespace f4m_140dd4690

// @f4 0x140dd46f0
namespace f4m_140dd46f0 {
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

uint32_t FUN_140de67e0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140dd46f0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140de67e0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd46f0

// @f4 0x140dd4760
namespace f4m_140dd4760 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd4760 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd4760* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd4760* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd4760 {
    explicit ReadLockGuard140dd4760(ReadWriteLock140dd4760* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd4760() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd4760* lock;
};

struct Collection140dd4760 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd4760 lock;  // 78

    void FUN_140dd4760(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd46f0(void* items, void* argument) throw();

// Run FUN_140dd46f0 on the items under the read lock.
void Collection140dd4760::FUN_140dd4760(void* argument)
{
    ReadLockGuard140dd4760 guard(&lock);
    FUN_140dd46f0(items, argument);
}
}   // namespace f4m_140dd4760

// @f4 0x140dd47b0
namespace f4m_140dd47b0 {
void FUN_140dd2100(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dd47b0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        FUN_140dd2100(result2, arg1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace f4m_140dd47b0

// @f4 0x140dd47f0
namespace f4m_140dd47f0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

namespace { struct CalculateFactionFightReactionFunctor; }

enum FIGHT_REACTION { FIGHT_REACTION_NONE };

class ActorKnowledge
{
    friend struct CalculateFactionFightReactionFunctor;
protected:
    FIGHT_REACTION CalculateFightReaction() throw();
public:
    char pad00[0x18];
    int32_t eFightReaction;
};

struct KnowledgeEntry
{
    uint64_t Key;
    ActorKnowledge* pKnowledge;
};

struct KnowledgeArray
{
    struct Iterator
    {
        Iterator(KnowledgeEntry* ap) : p(ap) {}
        bool operator!=(const Iterator& r) const { return p != r.p; }
        Iterator& operator++() { ++p; return *this; }
        KnowledgeEntry& operator*() const { return *p; }
        KnowledgeEntry* operator->() const { return p; }
        KnowledgeEntry* p;
    };
    Iterator begin() { return Iterator(uiSize == 0 ? 0 : pData); }
    Iterator end() { return Iterator(uiSize == 0 ? 0 : pData + uiSize); }
    KnowledgeEntry* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
};

namespace
{
    struct CalculateFactionFightReactionFunctor
    {
        void operator()(ActorKnowledge* apKnowledge) { if (apKnowledge->eFightReaction == 4) apKnowledge->CalculateFightReaction(); }
    };
}

class AIProcess;
BSReadWriteLock* FUN_140e4ba40(AIProcess* apProcess) throw();
KnowledgeArray* FUN_140e4ba60(AIProcess* apProcess) throw();

class AIProcess
{
public:
    BSReadWriteLock& QKnowledgeLock() { return *FUN_140e4ba40(this); }
    KnowledgeArray& QKnowledgeArray() { return *FUN_140e4ba60(this); }
    template <class Functor> void ForEachActorKnowledge(Functor& arFunctor);

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// src: PC_PDB_2019 0x140dd47f0
template <class Functor>
void AIProcess::ForEachActorKnowledge(Functor& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock lock(QKnowledgeLock());
        for (KnowledgeEntry& rEntry : QKnowledgeArray())
            arFunctor(rEntry.pKnowledge);
    }
}

template void AIProcess::ForEachActorKnowledge<CalculateFactionFightReactionFunctor>(CalculateFactionFightReactionFunctor&);
}   // namespace f4m_140dd47f0

// @f4 0x140dd4910
namespace f4m_140dd4910 {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor {
    virtual void OnEntry(VisitEntry* entry);
    virtual void Visit(VisitEntry* entry);
};

struct EntryOwner {
    uint8_t ownerState[0x58];
    EntryVisitor visitor;
};
extern GlobalEntries* DAT_1458cf080;
LocalEntries* FUN_14006b1f0();


void FUN_140dd4910(EntryOwner** owner, uint32_t category)
{
    if (category == 5)
    {
        const EntryRange& range = FUN_14006b1f0()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry)
                (*owner)->visitor.Visit(entry);
        }
    }
    else
    {
        const EntryRange& range = DAT_1458cf080->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (category == 10 || entry->category == category) && !entry->IsHidden())
                (*owner)->visitor.Visit(entry);
        }
    }
}
}   // namespace f4m_140dd4910

// @f4 0x140dd4b60
namespace f4m_140dd4b60 {
void FUN_140dd7620(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. FUN_140dd7620 with kind 0x2B and the address of a pointer to the second argument.
void FUN_140dd4b60(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    FUN_140dd7620(owner, 0x2b, &pointer);
}
}   // namespace f4m_140dd4b60

// @f4 0x140dd4c70
namespace f4m_140dd4c70 {
struct RuntimeNode;

struct RuntimeNodeDispatch
{
    void* baseMethods[5];
    void (*SetState)(RuntimeNode* node, uint32_t state);
    void* intermediateMethods[14];
    void (*Reset)(RuntimeNode* node);
};

struct RuntimeNode
{
    const RuntimeNodeDispatch* dispatch;
};

struct NodeArray
{
    uint32_t capacityFlags;
    union
    {
        RuntimeNode** heapNodes;
        RuntimeNode* inlineNode;
    };
    uint32_t count;

    RuntimeNode*& At(uint32_t index)
    {
        RuntimeNode** nodes = capacityFlags & 0x80000000 ? &inlineNode : heapNodes;
        return nodes[index];
    }
};

struct RecursiveSpinLock
{
    volatile long owner;
    volatile long depth;
};

void FUN_1400244d0(RecursiveSpinLock* lock, uint32_t spinCount);
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct ScopedNodeLock
{
    RecursiveSpinLock* lock;

    void Enter(RecursiveSpinLock& nodeLock)
    {
        lock = &nodeLock;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct RuntimeNodeGroup
{
    uint8_t groupHeader[0x40];
    NodeArray nodes;
    uint8_t groupState[0x70];
    RecursiveSpinLock nodeLock;

    void FUN_140dd4c70();
};

void RuntimeNodeGroup::FUN_140dd4c70()
{
    AllocationContext context;
    context.Enter(0x73);
    ScopedNodeLock guard;
    guard.Enter(nodeLock);

    for (uint32_t index = 0; index < nodes.count; ++index)
    {
        RuntimeNode*& node = nodes.At(index);
        if (node)
        {
            node->dispatch->Reset(node);
            node->dispatch->SetState(node, 0);
        }
    }

    guard.Leave();
    context.Leave();
}
}   // namespace f4m_140dd4c70

// @f4 0x140dd4d70
namespace f4m_140dd4d70 {
// addr: 0x140dd4d70
// src: public symbols, PC_PDB_2019 0x140dd4d70

// BSAnimationGraphManager::ForEachAnimationGraph, instantiated for a lambda in Actor.cpp

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140dd4d70
{
    explicit ScopedMemoryContext_140dd4d70(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140dd4d70() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// BSContainer::ForEachResult
enum ForEachResult_140dd4d70 {
    kStop_140dd4d70 = 0,
    kContinue_140dd4d70 = 1
};

class BShkbAnimationGraph_140dd4d70 {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual bool VirtualFunction19();
};

// The lambda: stores the graph's answer and stops at the first graph that says yes.
struct AskEachGraph_140dd4d70 {
    ForEachResult_140dd4d70 operator()(BShkbAnimationGraph_140dd4d70* apGraph) const
    {
        rbResult = apGraph->VirtualFunction19();
        return rbResult ? kStop_140dd4d70 : kContinue_140dd4d70;
    }
    bool& rbResult;
};

// BSTSmallArray of graph pointers with one local slot.
struct GraphSmallArray_140dd4d70 {
    typedef BShkbAnimationGraph_140dd4d70* value_type;
    value_type* GetData() { return (uiCapacity & 0x80000000) ? &pLocalOrHeap : (value_type*)pLocalOrHeap; }
    value_type& operator[](uint32_t i) { return GetData()[i]; }
    uint32_t size() const { return uiSize; }

    uint32_t uiCapacity;                // 00 high bit set = local storage
    uint32_t pad04;
    value_type pLocalOrHeap;            // 08 heap pointer, or the local element
    uint32_t uiSize;                    // 10
    uint32_t pad14;
};

struct BSAnimationGraphManager_140dd4d70 {
    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    GraphSmallArray_140dd4d70 spGraphs; // 40
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc

    void FUN_140dd4d70(const AskEachGraph_140dd4d70& arFunctor) throw();
};

void BSAnimationGraphManager_140dd4d70::FUN_140dd4d70(const AskEachGraph_140dd4d70& arFunctor) throw()
{
    ScopedMemoryContext_140dd4d70 scope(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    ForEachResult_140dd4d70 result = kContinue_140dd4d70;
    for (uint32_t i = 0; i < spGraphs.size() && result == kContinue_140dd4d70; ++i) {
        result = arFunctor(spGraphs[i]);
    }
}
}   // namespace f4m_140dd4d70

// @f4 0x140dd4e60
namespace f4m_140dd4e60 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_1408026e0(void* visitor, void* element);

struct ContextSave_FUN_140dd4e60
{
    explicit ContextSave_FUN_140dd4e60(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140dd4e60
{
    explicit LockGuard_FUN_140dd4e60(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140dd4e60
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140dd4e60(Owner_FUN_140dd4e60* owner, void** visitor)
{
    ContextSave_FUN_140dd4e60 save(0x73);
    LockGuard_FUN_140dd4e60 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_1408026e0(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140dd4e60
