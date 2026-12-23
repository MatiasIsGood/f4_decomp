// src/f4staging/f4blk_140c60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c6f030
namespace f4m_140c6f030 {
struct Object_140c6f030
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual bool Query();       // +0x40

    char pad08[0x84 - 8];
    uint32_t flags;             // 0x84

    bool IsActive() const { return (~(flags >> 15)) & 1; }
};

struct Result_140c6f030
{
    uint8_t value;
};

struct Collector_140c6f030
{
    Result_140c6f030* result;

    int FUN_140c6f030(Object_140c6f030** pobj);
};

int Collector_140c6f030::FUN_140c6f030(Object_140c6f030** pobj)
{
    Object_140c6f030* obj = *pobj;
    int found = (obj && obj->IsActive() && obj->Query()) ? 1 : 0;
    result->value = (uint8_t)found;
    return result->value == 0;
}
}   // namespace f4m_140c6f030

// @f4 0x140c6f0a0
namespace f4m_140c6f0a0 {
struct TargetObject
{
    virtual ~TargetObject();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30();
    virtual void vf38(); virtual void vf40();
    virtual bool Check();

    uint8_t pad08[0x7C];
    uint32_t flags;
};

struct ResultHolder
{
    bool* found;
};

uint32_t FUN_140c6f0a0(ResultHolder* holder, TargetObject** objPtr)
{
    TargetObject* obj = *objPtr;
    *holder->found = (obj && (static_cast<uint8_t>(~static_cast<uint8_t>(obj->flags >> 15)) & 1) != 0 && obj->Check());
    return *holder->found ? 0 : 1;
}
}   // namespace f4m_140c6f0a0

// @f4 0x140c6f100
namespace f4m_140c6f100 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c6f100(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[3](arg0);
    if (result2 != 0) {
        if ((arg0 - 0x110) == 0) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
        }
        return;
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
}
}   // namespace f4m_140c6f100

// @f4 0x140c6f150
namespace f4m_140c6f150 {
class EffectSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual float Evaluate(void* a, void* b, void* c);
};

struct ActiveEffect {
    uint8_t unk00[0x48];
    void* a;
    void* b;
    EffectSource* source;
    void* c;
};

struct EffectOwner;
EffectOwner* FUN_140c4eb80(ActiveEffect* effect);
void* FUN_14006fad0(EffectOwner* owner);
void FUN_140c50da0(ActiveEffect* effect, float magnitude, void* unused1, void* unused2);

struct EffectRefresher {
    uint32_t FUN_140c6f150(ActiveEffect** effect);

    void* target;
};

// Re-evaluates the effect when it belongs to the target; always continues.
uint32_t EffectRefresher::FUN_140c6f150(ActiveEffect** effect) {
    if (*effect && FUN_140c4eb80(*effect) && FUN_14006fad0(FUN_140c4eb80(*effect)) == target) {
        ActiveEffect* active = *effect;
        EffectSource* source = active->source;
        if (source) {
            FUN_140c50da0(active, source->Evaluate(active->a, active->b, active->c), 0, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140c6f150

// @f4 0x140c6f230
namespace f4m_140c6f230 {
class DispatchInterface140c6f230_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

uint32_t FUN_140c6f230(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint8_t*>(arg3) = 1;
        return static_cast<uint32_t>(value1 + 0x1);
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    reinterpret_cast<DispatchInterface140c6f230_24*>(value1)->Invoke(value4, arg3, arg1);
    return 1;
}
}   // namespace f4m_140c6f230

// @f4 0x140c6f280
namespace f4m_140c6f280 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c6f280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6f280

// @f4 0x140c6f300
namespace f4m_140c6f300 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c6f300(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6f300

// @f4 0x140c6f380
namespace f4m_140c6f380 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c6f380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6f380

// @f4 0x140c6f410
namespace f4m_140c6f410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c6f410(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c6f410

// @f4 0x140c6f460
namespace f4m_140c6f460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c6f460(ManagedObject* const& object)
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
}   // namespace f4m_140c6f460

// @f4 0x140c6f4e0
namespace f4m_140c6f4e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c6f4e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c6f4e0

// @f4 0x140c6f500
namespace f4m_140c6f500 {
// Singleton instance pointer for BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>.
extern unsigned __int64 DAT_1438ccfd8;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force // src: PDB 1.10.155
extern void FUN_140004050(unsigned __int64 aInstance, unsigned __int64 aHandle);

// <lambda_001df3ca2d1029c40a70fdf50835d5a4>::<helper_func_cdecl> // src: PDB 1.10.155
char FUN_140c6f500(unsigned __int64 aHandle)
{
    FUN_140004050(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140c6f500

// @f4 0x140c6f570
namespace f4m_140c6f570 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c6f570 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c6f570 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c6f570* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c6f570* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c6f570(void* context, Entry140c6f570** item)
{
    EntryManager140c6f570* manager = DAT_1458cd0a0;
    Entry140c6f570* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c6f570

// @f4 0x140c6f5c0
namespace f4m_140c6f5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c6f5c0(ManagedObject* const& object)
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
}   // namespace f4m_140c6f5c0

// @f4 0x140c6f630
namespace f4m_140c6f630 {
// src: RTTI
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void LoadGame(void* buffer); // src: reasoned from the effect callback and its captured buffer

    long refCount; // src: reasoned from intrusive reference release
};

// src: PC_PDB_2019 0x140c73040
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(object);
    }

    T* get() const { return object; } // src: reasoned from pointee access

private:
    T* object;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* position = nullptr) : position(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : position(other.position) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other)
            position = other.position;
        return *this;
    }

    bool operator!=(T* other) const { return position != other; }
    bool CanCompare() const { return true; }
    T& operator*() const { return *position; }
    BSTArrayIterator& operator++()
    {
        ++position;
        return *this;
    }

    ptrdiff_t operator-(const BSTArrayIterator& other) const { return position - other.position; }
    T* get() const { return position; } // src: reasoned from iterator address

protected:
    void Reset() { position = nullptr; }

private:
    T* position;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayConstIterator : public BSTArrayIterator<T> {
public:
    explicit BSTArrayConstIterator(const BSTArrayIterator<T>& other)
    {
        BSTArrayIterator<T>::operator=(other);
    }
    ~BSTArrayConstIterator() { this->Reset(); }
};

// src: PC_PDB_2019 0x140c6f630
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    __forceinline Iterator begin() { return GetIterator(0); }
    __forceinline T* EndPosition() throw()
    {
        if (!size)
            return nullptr;
        return Items() + size;
    }
    void Remove(uint32_t index, uint32_t count); // src: PC_PDB_2019 0x140c73040

    T* Items() { return static_cast<T*>(this->data); } // src: reasoned from allocator storage
    __forceinline Iterator GetIterator(uint32_t index)
    {
        if (!size)
            return Iterator();
        return Iterator(Items() + index);
    }

    __forceinline Iterator RemoveFast(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        uint32_t tailCount = size - index - 1;
        uint32_t moveCount = tailCount < 1u ? tailCount : 1u;
        Items()[index].~T();
        MoveItems(Items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        return GetIterator(index);
    }

    __forceinline Iterator RemoveAt(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        Remove(index, 1);
        return GetIterator(index);
    }
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;
typedef BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator> ActiveEffectArray;

// src: reasoned from the captured argument and removal of empty entries
struct LoadEffectPredicate {
    void*& buffer;

    bool operator()(const ActiveEffectPtr& effect) const
    {
        if (effect.get()) {
            effect.get()->LoadGame(buffer);
            return false;
        }
        return true;
    }
};

// src: PC_PDB_2019 0x140c6f630
void FUN_140c6f630(ActiveEffectArray* effects, const LoadEffectPredicate& aFunctor, bool abRemoveFast)
{
    ActiveEffectArray::Iterator curr = effects->begin();
    while (curr.CanCompare() && BSTArrayConstIterator<ActiveEffectPtr>(curr) != effects->EndPosition()) {
        if (!aFunctor(*curr))
            ++curr;
        else if (abRemoveFast)
            curr = effects->RemoveFast(curr);
        else
            curr = effects->RemoveAt(curr);
    }
}
}   // namespace f4m_140c6f630

// @f4 0x140c6f810
namespace f4m_140c6f810 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c6f810(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c6f810

// @f4 0x140c6f860
namespace f4m_140c6f860 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c6f860(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c6f860

// @f4 0x140c6fa00
namespace f4m_140c6fa00 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c6dc70(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c6fa00(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c6dc70(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fa00

// @f4 0x140c6fa70
namespace f4m_140c6fa70 {
class TESObjectREFR;

void FUN_140c6fa00(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6fa70();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6fa70()
{
    unk18++;
    FUN_140c6fa00(this);
    unk18--;
}
}   // namespace f4m_140c6fa70

// @f4 0x140c6fa90
namespace f4m_140c6fa90 {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long lRefCount;           // +0x08
    char pad0c[0x50 - 0x0c];
    class EffectSetting* pUsage;       // +0x50
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->lRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->lRefCount))
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                RefCountPolicy::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefCountPolicy::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace
{
    struct HasSameUsageEffect
    {
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            if (arspEffect && arspEffect->pUsage == pUsage) {
                spFoundEffect = arspEffect;
                eResult = BSContainer::kStop;
            }
            return eResult;
        }

        EffectSetting* pUsage;                         // +0x00
        BSTSmartPointer<ActiveEffect> spFoundEffect;   // +0x08
    };
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class F, class I>
struct CallFunctorT
{
    __forceinline CallFunctorT(F& arFunctor, I& arIter) : rFunctor(arFunctor), rIter(arIter) {}
    __forceinline BSContainer::ForEachResult operator()() const { return rFunctor(*rIter); }
    F& rFunctor;
    I& rIter;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
    {
        CallFunctorT<F, iterator> kCall(functor, kIter);
        eResult = kCall();
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

// src: PC_PDB_2019 0x140c6fa90
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach<HasSameUsageEffect>(HasSameUsageEffect&);
}   // namespace f4m_140c6fa90

// @f4 0x140c6fb50
namespace f4m_140c6fb50 {
class TESObjectREFR;

void FUN_140c6fa90(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6fb50();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6fb50()
{
    unk18++;
    FUN_140c6fa90(this);
    unk18--;
}
}   // namespace f4m_140c6fb50

// @f4 0x140c6fb70
namespace f4m_140c6fb70 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c72860(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c6fb70(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c72860(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fb70

// @f4 0x140c6fbe0
namespace f4m_140c6fbe0 {
class TESObjectREFR;

void FUN_140c6fb70(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6fbe0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6fbe0()
{
    unk18++;
    FUN_140c6fb70(this);
    unk18--;
}
}   // namespace f4m_140c6fbe0

// @f4 0x140c6fc00
namespace f4m_140c6fc00 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class EffectItem;

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (ActiveEffect, 152 bytes: pEffect at 0x50)
class ActiveEffect
{
public:
    float GetMagnitude() const;

    char cData[0x50];
    EffectItem* pEffect;
};

// The lambda in MagicTarget.cpp that adds up the magnitude of the active effects of an effect item.
class lambda_0269be6f67ce099fbe8f98ee00c9f5a0
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& arspEffect) const
    {
        ActiveEffect* pEffect = arspEffect;
        if (pEffect && pEffect->pEffect == rpEffectItem)
        {
            float& rfTotal = rfMagnitude;
            rfTotal += pEffect->GetMagnitude();
        }
        return BSContainer::Continue;
    }

    EffectItem* const& rpEffectItem;
    float& rfMagnitude;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140c6fc00
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect> >::ForEach<lambda_0269be6f67ce099fbe8f98ee00c9f5a0>(const lambda_0269be6f67ce099fbe8f98ee00c9f5a0& functor);
}   // namespace f4m_140c6fc00

// @f4 0x140c6fc80
namespace f4m_140c6fc80 {
class TESObjectREFR;

void FUN_140c6fc00(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6fc80();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6fc80()
{
    unk18++;
    FUN_140c6fc00(this);
    unk18--;
}
}   // namespace f4m_140c6fc80

// @f4 0x140c6fca0
namespace f4m_140c6fca0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
namespace EffectArchetypes {enum ArchetypeID {};}
class EffectSetting {
public:EffectArchetypes::ArchetypeID Archetype()const{return *reinterpret_cast<const EffectArchetypes::ArchetypeID*>(reinterpret_cast<const char*>(this)+208);}
};
class ActiveEffect {
public:
 EffectSetting* QEffectSetting()const;
 bool TestFlagClear(unsigned int bit)const {
  unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);
  unsigned char clearBits=static_cast<unsigned char>(~(flags>>bit));return (clearBits&1)!=0;
 }
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct FindArchetypeEffectVisitor {
 const EffectArchetypes::ArchetypeID& archetype;const bool& includeFlagged;ActiveEffect*& found;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  if(entry.get()&&entry.get()->QEffectSetting()->Archetype()==archetype&&(includeFlagged||entry.get()->TestFlagClear(15)))found=entry.get();
  return static_cast<BSContainer::ForEachResult>(found==0);
 }
};
// src: PC_PDB_2019 0x140c6fca0
// src: reasoned name for the archetype-selection visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<FindArchetypeEffectVisitor>(const FindArchetypeEffectVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c6fca0

// @f4 0x140c6fd60
namespace f4m_140c6fd60 {
class TESObjectREFR;

void FUN_140c6fca0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6fd60();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6fd60()
{
    unk18++;
    FUN_140c6fca0(this);
    unk18--;
}
}   // namespace f4m_140c6fd60

// @f4 0x140c6fd80
namespace f4m_140c6fd80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c6e7e0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c6fd80(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c6e7e0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fd80

// @f4 0x140c6fdf0
namespace f4m_140c6fdf0 {
class TESObjectREFR;

void FUN_140c6fd80(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6fdf0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6fdf0()
{
    unk18++;
    FUN_140c6fd80(this);
    unk18--;
}
}   // namespace f4m_140c6fdf0

// @f4 0x140c6fe10
namespace f4m_140c6fe10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    Object5* m0;
    Object4* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    unsigned char m0;
};

extern "C" void* FUN_140c4eb80(void* obj);

int FUN_140c6fe10(Object* apArg1, Object3* apArg2)
{
    void* value;
    if (apArg1->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m0;
    }
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->m10) * 8;
    }
    int result = 1;
    if ((void*)value != (void*)value2)
    {
        Object2* cur = (Object2*)value;
        do
        {
            int value5;
            if (cur->m0 != 0 && FUN_140c4eb80(cur->m0) == (void*)apArg2->m8->m0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            apArg2->m0->m0 = (unsigned char)value5;
            result = (apArg2->m0->m0 == 0);
            if (result != 1)
            {
                break;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)value2);
    }
    return result;
}
}   // namespace f4m_140c6fe10

// @f4 0x140c6feb0
namespace f4m_140c6feb0 {
class TESObjectREFR;

void FUN_140c6fe10(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6feb0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6feb0()
{
    unk18++;
    FUN_140c6fe10(this);
    unk18--;
}
}   // namespace f4m_140c6feb0

// @f4 0x140c6fed0
namespace f4m_140c6fed0 {
class ActiveEffect;
class MagicItem;
class EffectItem;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
};

enum ForEachResult { kStop, kContinue };

struct FindEffectFunctor
{
    MagicItem*& spell;
    EffectItem*& effectItem;
    ActiveEffect*& found;

    ForEachResult operator()(ActiveEffect* apEffect) const
    {
        if (apEffect && apEffect->pSpell == spell && apEffect->pEffect == effectItem)
            found = apEffect;
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult FUN_140c6fed0(const FindEffectFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140c6fed0 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda>; a template over a lambda, so placeholder name)
ForEachResult ActiveEffectList::FUN_140c6fed0(const FindEffectFunctor& arFunctor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = arFunctor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fed0

// @f4 0x140c6ff50
namespace f4m_140c6ff50 {
class TESObjectREFR;

void FUN_140c6fed0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6ff50();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6ff50()
{
    unk18++;
    FUN_140c6fed0(this);
    unk18--;
}
}   // namespace f4m_140c6ff50

// @f4 0x140c6ff70
namespace f4m_140c6ff70 {
struct EffectSetting;
struct ActiveEffect
{
    uint8_t effectState[0x60];
    const EffectSetting* setting;
    uint8_t timingState[0x1c];
    uint32_t flags;

    bool IsDispelled() const { return (flags & (1u << 18)) ? true : false; }
    void FUN_140c4ede0(bool force);
};

struct DispelVisitor
{
    const EffectSetting* const* setting;
    const bool* force;

    void Visit(ActiveEffect* effect) const
    {
        if (effect && !effect->IsDispelled() && effect->setting == *setting)
            effect->FUN_140c4ede0(*force);
    }
};

struct ActiveEffects
{
    ActiveEffect** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    ActiveEffect* const* GetIterator(uint32_t index) const
    {
        ActiveEffect* const* iterator = 0;
        if (size != 0)
            iterator = entries + index;
        return iterator;
    }
};

enum VisitResult { Continue = 1 };

VisitResult FUN_140c6ff70(const ActiveEffects* effects, const DispelVisitor* visitor)
{
    ActiveEffect* const* begin = effects->GetIterator(0);
    ActiveEffect* const* end = effects->GetIterator(effects->size);
    for (ActiveEffect* const* entry = begin; entry != end; ++entry)
        visitor->Visit(*entry);
    return Continue;
}
}   // namespace f4m_140c6ff70

// @f4 0x140c6fff0
namespace f4m_140c6fff0 {
class TESObjectREFR;

void FUN_140c6ff70(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c6fff0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c6fff0()
{
    unk18++;
    FUN_140c6ff70(this);
    unk18--;
}
}   // namespace f4m_140c6fff0
