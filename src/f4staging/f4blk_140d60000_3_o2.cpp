// src/f4staging/f4blk_140d60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140d63690
namespace f4m_140d63690 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t a);
extern "C" void FUN_140d60440(void* self);
extern "C" uint8_t DAT_1437905d8;
extern "C" uint32_t DAT_145ac64e8;
extern "C" uint32_t DAT_145ac6528;
extern "C" volatile long DAT_145ac652c;

struct Cls_140d63690 {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void FUN_140d63690(Cls_140d63690* self, void* arg)
{
    if (DAT_1437905d8 != 0) {
        uint32_t tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            FUN_1400244d0(reinterpret_cast<BSSpinLock*>(&DAT_145ac6528), 0);
            void** vtbl = *reinterpret_cast<void***>(self->unk10);
            bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[1])(self->unk10, arg);
            long old = DAT_145ac652c;
            long next = old - 1;
            if (next == 0) {
                DAT_145ac6528 = static_cast<uint32_t>(next);
                _mm_mfence();
                _InterlockedCompareExchange(&DAT_145ac652c, next, old);
            } else {
                _InterlockedDecrement(&DAT_145ac652c);
            }
            if (r) {
                return;
            }
        }
    }
    FUN_140d60440(arg);
}
}   // namespace f4m_140d63690

// @f4 0x140d63740
namespace f4m_140d63740 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140d63740(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140d63740

// @f4 0x140d63770
namespace f4m_140d63770 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140d63770(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140d63770

// @f4 0x140d63790
namespace f4m_140d63790 {
struct Object_140d63790;
struct Object2_140d63790;
struct Object3_140d63790;

struct Object_140d63790
{
    int m0; // +0x0
};

struct Object2_140d63790
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3_140d63790
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


extern int DAT_1438cce04;
void* FUN_140023870(Object_140d63790*, void*);
void* FUN_140d78330(void*, int, float, unsigned char, unsigned char);

bool FUN_140d63790(Object_140d63790* apArg1)
{
    void* tmp;
    if (apArg1->m0 != DAT_1438cce04)
    {
        tmp = 0;
        FUN_140023870(apArg1, &tmp);
        void* value7 = tmp;
        if (tmp != 0)
        {
            Object2_140d63790* value2 = (Object2_140d63790*)tmp;
            FUN_140d78330(tmp, 0, 0.0f, 1, 0);
            Object3_140d63790* sub = (Object3_140d63790*)&value2->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->unk8();
            }
            value7 = value2;
        }
    }
    return true;
}
}   // namespace f4m_140d63790

// @f4 0x140d63810
namespace f4m_140d63810 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: RTTI
class NiObject : public NiRefObject {};
// src: RTTI
class NiAVObject : public NiObject {};
// src: RTTI
class NiNode : public NiAVObject {};

// src: modding community, intrusive reference ownership
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (RunAnimationsParams, 0x18 bytes: fDeltaTime, fElapsedTime, pAnimJobList, pPostRenderJobList)
struct RunAnimationsParams;

namespace CELLJobs
{
void QueuePostRenderUpdate(NiAVObject* apObject, const RunAnimationsParams& arParams);
}

// src: PC_PDB_2019 (BSTSetKeyValuePolicy: a set entry stores only the key, which is also its value)
template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    static void Deallocate(Entry* apEntries) { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    // src: reasoned (the mirror of ConstructEntry: unlink the slot, then destroy the stored key in place)
    // Q14: the key destroyed by an explicit destructor call on the member (an entry destructor that unlinks, with the
    // key destroyed as part of the entry, stores the link before it reads the key; the game reads the key first)
    static void DestructEntry(Entry* apEntry)
    {
        apEntry->pNext = 0;
        apEntry->key.~Key();
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};



// src: PC_PDB_2019 (BSTScatterTableBase: the kernel, then the allocator; begin/end/ForEachImpl as in the kept
// ForEachImpl copy 0x140d644e0)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // the iterator kept in registers (no destructor)
    struct Iterator
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end() const
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (Iterator it = begin(), itEnd = end(); it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->key, it->key);
    }

    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copy for this set 0x140d64660)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        Entry* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiCapacity;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->key);
                    Kernel::DestructEntry(pEntry);
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::AllocatorType::Deallocate(pTable);
                this->uiCapacity = 0;
                pTable = 0;
            }
        } else {
            this->uiCapacity = 0;
        }
        this->uiFree = this->uiCapacity;
        this->uiGood = this->uiCapacity;
    }

    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

// BSTScatterTableKernel<...NiPointer<NiNode>...>::NoOpFunctor: no decorated name in the shared symbol map
void FUN_140d655a0(const NiPointer<NiNode>& arKey, const NiPointer<NiNode>& arValue);

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::NiNodeSetHashPolicy)
template <class Key>
struct NiNodeSetHashPolicy
{
};
}

typedef BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy> >, 8> NodeSetTraits;
typedef BSTScatterTableBase<NodeSetTraits> NodeTable;

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<...>>::ForEach<F> 0x140d641e0 and SetForEachConstShimFunctor<F>::operator()
// 0x140d65020 for this very set and lambda: the shim calls the functor and continues)
template <class Table>
class BSTSetBase
{
public:
    typedef typename Table::Key Key;

    template <class F>
    struct SetForEachConstShimFunctor
    {
        SetForEachConstShimFunctor(const F& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const Key& arKey, const Key&) const
        {
            rFunctor(arKey);
            return BSContainer::kContinue;
        }
        const F& rFunctor;
    };

    template <class F>
    void ForEach(const F& aFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim(aFunctor);
        kTable.ForEachImpl(kShim);
    }

    void Clear(bool abFreeMemory = true) { kTable.KillTable(FUN_140d655a0, abFreeMemory); }

    void* pPad00;       // 0x00 (8 bytes in front of the table: the ForEach kept copy 0x140d641e0 reads it at +0x8)
    Table kTable;       // 0x08
};


// the deferred node set (a file static of TaskQueueInterface.cpp; no map name)
extern BSTSetBase<NodeTable> DAT_143790640;

// src: PC_PDB_2019 (<lambda_68e8c22766065a9d7732705e38264945>: queues one node; captures arParams by reference)
struct lambda_68e8c22766065a9d7732705e38264945
{
    void operator()(const NiPointer<NiNode>& aspNode) const { CELLJobs::QueuePostRenderUpdate(aspNode, arParams); }
    const RunAnimationsParams& arParams;
};

// src: PC_PDB_2019 0x140d63810
void QueueDeferredCells(const RunAnimationsParams& arParams)
{
    lambda_68e8c22766065a9d7732705e38264945 kQueue = {arParams};
    DAT_143790640.ForEach(kQueue);
    DAT_143790640.Clear(false);
}
}   // namespace f4m_140d63810

// @f4 0x140d63950
namespace f4m_140d63950 {
struct Owner;
struct Item;
void FUN_1403c80b0(Item* item, Owner* owner);

// Hands each item to the captured owner; always continues.
int FUN_140d63950(Owner** capture, Item** item)
{
    FUN_1403c80b0(*item, *capture);
    return 1;
}
}   // namespace f4m_140d63950

// @f4 0x140d63980
namespace f4m_140d63980 {
uint64_t FUN_141ba5830(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140d63980_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_140d63980(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg2;
    if (!(arg2 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    }
    FUN_141ba5830(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(value281 == 0)) {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<DispatchInterface140d63980_2f*>(value281)->Invoke();
        }
    }
    return 2;
}
}   // namespace f4m_140d63980

// @f4 0x140d639d0
namespace f4m_140d639d0 {
uint64_t FUN_141ba5830(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140d639d0_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_140d639d0(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    if (!(arg1 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg1)->value);
    }
    FUN_141ba5830(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(value281 == 0)) {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<DispatchInterface140d639d0_2f*>(value281)->Invoke();
        }
    }
    return 2;
}
}   // namespace f4m_140d639d0

// @f4 0x140d63a30
namespace f4m_140d63a30 {
class Object_140d63a30
{
public:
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
    virtual void* GetTarget();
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
    virtual void Apply(bool flag);
};

int FUN_140d63a30(void* unused, Object_140d63a30* object)
{
    if (object->GetTarget())
        object->Apply(true);
    return 0;
}
}   // namespace f4m_140d63a30

// @f4 0x140d63a70
namespace f4m_140d63a70 {
struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0xa0 / 8];
    void* (*acquire)(Object*);          // +0xa0
    void* pad0a8[(0x168 - 0xa8) / 8];
    void (*setActive)(Object*, bool);   // +0x168
};

struct Object {
    ObjectVTable* vtable;  // 0x00
};

// Makes sure the object's resource is acquired; marks the object active when it is.
// Returns 0.  src: reasoned name
int FUN_140d63a70(Object* self)
{
    if (self->vtable->acquire(self) != NULL)
        self->vtable->setActive(self, true);

    return 0;
}
}   // namespace f4m_140d63a70

// @f4 0x140d63ac0
namespace f4m_140d63ac0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d63ac0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[20](arg1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(arg1))[45](arg1, 0);
    }
    return 0;
}
}   // namespace f4m_140d63ac0

// @f4 0x140d63b00
namespace f4m_140d63b00 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d63b00(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[20](arg0);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[45](arg0, 0);
    }
    return 0;
}
}   // namespace f4m_140d63b00

// @f4 0x140d63b60
namespace f4m_140d63b60 {
char* FUN_141b97a10(char*, char*);
void FUN_141da7920(char*, char*);
extern char DAT_146544208[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d63b60(char* arg0, char* arg1)
{
    char* result1 = FUN_141b97a10(arg1, DAT_146544208);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        FUN_141da7920(result1, value2);
    }
    return 0;
}
}   // namespace f4m_140d63b60

// @f4 0x140d63bb0
namespace f4m_140d63bb0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140d63bb0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d63bb0

// @f4 0x140d63c30
namespace f4m_140d63c30 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d63c30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d63c30

// @f4 0x140d63cb0
namespace f4m_140d63cb0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d63cb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d63cb0

// @f4 0x140d63d30
namespace f4m_140d63d30 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d63d30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d63d30

// @f4 0x140d63db0
namespace f4m_140d63db0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d63db0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d63db0

// @f4 0x140d63e60
namespace f4m_140d63e60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d63e60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d63e60

// @f4 0x140d63eb0
namespace f4m_140d63eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d63eb0(ManagedObject* const& object)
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
}   // namespace f4m_140d63eb0

// @f4 0x140d63f30
namespace f4m_140d63f30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d63f30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d63f30

// @f4 0x140d63f50
namespace f4m_140d63f50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d63f50(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d63f50

// @f4 0x140d63f80
namespace f4m_140d63f80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d63f80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d63f80

// @f4 0x140d63fd0
namespace f4m_140d63fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d63fd0(ManagedObject* const& object)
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
}   // namespace f4m_140d63fd0
