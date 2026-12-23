// src/f4staging/f4blk_140bc0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x140bcf0a0
namespace f4m_140bcf0a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
    Object6* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    Object5* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x260];
    unsigned char m260;
};

unsigned char FUN_1401a6390(void*, unsigned int);

int FUN_140bcf0a0(Object* apArg1, Object2* apArg2)
{
    int value9 = 1;
    if (apArg2 != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apArg2->m0;
        value->m0 = (Object5*)apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object3* value3 = apArg1->m0;
        Object6* value4 = apArg1->m8;
        int value7 = 1;
        if (value3->m0 != 0 && value3->m0->m1a == 0x32)
        {
            if ((FUN_1401a6390(value3, 0)) != 0)
            {
                value4->m0->m260 = 1;
                value7 = 0;
            }
        }
        value9 = value7;
    }
    return value9;
}
}   // namespace f4m_140bcf0a0

// @f4 0x140bcf180
namespace f4m_140bcf180 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140bcf180(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bcf180

// @f4 0x140bcf1e0
namespace f4m_140bcf1e0 {
char* FUN_1400ba4a0(char*, char*, uint8_t);
void FUN_140bce770(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bcf1e0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    char* result4 = FUN_1400ba4a0(value2, arg1, value3);
    char* value5 = *reinterpret_cast<char**>(arg1);
    char* value6 = *reinterpret_cast<char**>(arg0);
    FUN_140bce770(value6, value5, result4);
}
}   // namespace f4m_140bcf1e0

// @f4 0x140bcf260
namespace f4m_140bcf260 {
// A pair of pointers, the item type of the array below.
struct PointerPair_140bcf260 {
    void* first;
    void* second;
};

// A BSTArray of pointer pairs on the heap allocator.
struct PointerPairArray_140bcf260 : BSTArrayHeapAllocator {
    BSTArrayBase base;

    uint32_t Add(const PointerPair_140bcf260& a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(PointerPair_140bcf260));
        if (index != 0xFFFFFFFF)
            new (&static_cast<PointerPair_140bcf260*>(data)[index]) PointerPair_140bcf260(a_item);
        return index;
    }

    uint32_t FUN_140bcf260(void* a_first, void* a_second);
};

// Appends the pair (a_first, a_second); returns its index, or -1 when the array could not grow.
uint32_t PointerPairArray_140bcf260::FUN_140bcf260(void* a_first, void* a_second)
{
    PointerPair_140bcf260 item;
    item.second = a_second;
    item.first = a_first;
    return Add(item);
}
}   // namespace f4m_140bcf260

// @f4 0x140bcf2d0
namespace f4m_140bcf2d0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern void FUN_141b10fd0(void*);
extern void FUN_141b10d00(void*);

struct Functor_140bcf2d0 {
    void* m_o00;
    void* m_o08;
};

uint32_t FUN_140bcf2d0(void* arg1, uint64_t arg2) {
    uint32_t cap = *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(arg1) + 8);

    Functor_140bcf2d0 functor;
    functor.m_o00 = &DAT_142c4a948;
    functor.m_o08 = arg1;

    uint32_t idx = FUN_141b10d80(
        reinterpret_cast<char*>(arg1) + 0x10,
        &functor,
        cap,
        0x20
    );

    functor.m_o00 = &DAT_142c496c8;

    if (idx != static_cast<uint32_t>(-1)) {
        char* data = *reinterpret_cast<char**>(arg1);
        char* elem = data + static_cast<uint64_t>(idx) * 0x20;
        if (elem != nullptr) {
            *reinterpret_cast<uint64_t*>(elem) = arg2;
            FUN_141b10fd0(elem + 8);
            FUN_141b10d00(elem + 0x18);
        }
    }

    return idx;
}
}   // namespace f4m_140bcf2d0

// @f4 0x140bcf490
namespace f4m_140bcf490 {
struct BSFixedStringCS
{
    uint64_t opaque;
};

struct BSTArray
{
    uint8_t pad0[0x8];
    BSFixedStringCS* data;
};

struct Lambda {};

extern "C" void FUN_141b42770(BSFixedStringCS* dest, const BSFixedStringCS* src);
extern "C" uint32_t FUN_141b42a90(const BSFixedStringCS* self);
extern "C" void FUN_141b42850(BSFixedStringCS* dest, const BSFixedStringCS* src);
extern "C" void FUN_141b427e0(const BSFixedStringCS* self);

void FUN_140bcf490(BSTArray& arArray, unsigned int auiStart, unsigned int auiEnd, const Lambda& arFunctor)
{
    unsigned int start = auiStart * 2 + 1;
    BSFixedStringCS temp;
    FUN_141b42770(&temp, &arArray.data[auiStart]);

    while (start < auiEnd)
    {
        if (start + 1 < auiEnd)
        {
            BSFixedStringCS* data = arArray.data;
            if ((int)(FUN_141b42a90(&data[start]) - FUN_141b42a90(&data[start + 1])) < 0)
                start = start + 1;
        }
        uint32_t childLength = FUN_141b42a90(&arArray.data[start]);
        if ((int)(childLength - FUN_141b42a90(&temp)) < 0)
            break;
        FUN_141b42850(&arArray.data[auiStart], &arArray.data[start]);
        auiStart = start;
        start = start * 2 + 1;
    }
    FUN_141b42850(&arArray.data[auiStart], &temp);
    FUN_141b427e0(&temp);
}
}   // namespace f4m_140bcf490

// @f4 0x140bcf580
namespace f4m_140bcf580 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140bcf580: hash a 64-bit value with the supplied seed.
uint32_t FUN_140bcf580(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140bcf580

// @f4 0x140bcf5a0
namespace f4m_140bcf5a0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Runs the 64-bit value behind `source` through the shared 32-bit mixing routine with the given seed and returns
// the result. The third parameter is not used; the stack layout shows the function takes one.
uint32_t FUN_140bcf5a0(uint64_t* source, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10830(&result, *source, seed);
    return result;
}
}   // namespace f4m_140bcf5a0

// @f4 0x140bcf5f0
namespace f4m_140bcf5f0 {
class BSFixedStringCS {
    const char* data;
};
extern BSFixedStringCS* FUN_141b42770(BSFixedStringCS*, const BSFixedStringCS&);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140bcf5f0
void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::ConstructItems<const BSFixedStringCS&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedStringCS& aP0)
{
    BSFixedStringCS* next = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            FUN_141b42770(next, aP0);
    }
}
}   // namespace f4m_140bcf5f0

// @f4 0x140bcf670
namespace f4m_140bcf670 {
void FUN_141b10fd0(void* object);
void FUN_141b10d00(void* object);

struct Entry32_140bcf670
{
    void* unk00;
    uint8_t unk08[0x10];
    uint8_t unk18[0x8];
};

struct Owner32_140bcf670
{
    Entry32_140bcf670* entries;
};

void FUN_140bcf670(Owner32_140bcf670* owner, uint32_t index, uint32_t count, void* value)
{
    Entry32_140bcf670* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry)
        {
            entry->unk00 = value;
            FUN_141b10fd0(&entry->unk08);
            FUN_141b10d00(&entry->unk18);
        }
        ++entry;
    }
}
}   // namespace f4m_140bcf670

// @f4 0x140bcf6d0
namespace f4m_140bcf6d0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t value;
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t value;
};

int FUN_140bcf6d0(Object* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
        ++startIndex;
    }
    return result;
}
}   // namespace f4m_140bcf6d0

// @f4 0x140bcf720
namespace f4m_140bcf720 {
struct Entry
{
    uint64_t first;
    uint8_t unknown008[0x18];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int FUN_140bcf720(Object* object, const uint32_t& key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    if (startIndex < count)
    {
        do
        {
            if (result != -1)
                break;
            if (object->entries[startIndex].first == key)
                result = startIndex;
            ++startIndex;
        } while (startIndex < count);
    }
    return result;
}
}   // namespace f4m_140bcf720

// @f4 0x140bcf770
namespace f4m_140bcf770 {
struct FUN_140bcf770_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint32_t FUN_140bcf770(FUN_140bcf770_Struct* self, uint32_t* key)
{
    uint32_t count = self->unk10;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            uint64_t* data = reinterpret_cast<uint64_t*>(self->unk00);
            uint32_t value = *key;
            if (*(uint64_t*)(reinterpret_cast<uint8_t*>(data) + offset) == value) {
                index = i;
            }
            ++i;
            offset += 0x20;
        } while (i < count);
    }
    return index;
}
}   // namespace f4m_140bcf770

// @f4 0x140bcf7c0
namespace f4m_140bcf7c0 {
extern unsigned int DAT_145a68d54;

namespace HackingGame
{
    // Word entry on the terminal hacking board.  src: PC_PDB_2019
    struct WordMapping
    {
        BSFixedString strWord;
        unsigned int uiPosition;
        bool bRemoved;
    };
}

// Closure for the HackingGame word-position binary search comparator.  src: PC_PDB_2019
struct lambda_c34bb0af4898ae4eeb1d27ec30cc136b
{
    int operator()(const unsigned int& auiValue, const HackingGame::WordMapping& arMapping) const
    {
        if (auiValue < arMapping.uiPosition)
            return -1;
        return auiValue >= arMapping.uiPosition + (arMapping.bRemoved ? 0u : DAT_145a68d54) ? 1 : 0;
    }
};

template <class T, class SortFunctor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Key& arValue,
    const SortFunctor& arFunctor,
    bool& arbFoundExact);

// src: PC_PDB_2019 0x140bcf7c0
template <>
unsigned int FindFirstGreaterEqualSorted<HackingGame::WordMapping, lambda_c34bb0af4898ae4eeb1d27ec30cc136b, BSTArrayHeapAllocator, unsigned int>(
    const BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>& arArray,
    const unsigned int& arValue,
    const lambda_c34bb0af4898ae4eeb1d27ec30cc136b& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iResult = -1;
    int iLow = 0;
    unsigned int uiSize = arArray.size;
    if (!uiSize)
    {
        iResult = iLow;
    }
    else
    {
        // Q14: binding inner loop bounds preserves the shrink-wrapped rbx/rdi saves and entry register allocation.
        int iMin = iLow;
        int iMax = uiSize - 1;
        while (iMin <= iMax && iResult == -1)
        {
            int iMid = iMin + ((iMax - iMin) >> 1);
            const HackingGame::WordMapping* pBuffer = static_cast<const HackingGame::WordMapping*>(arArray.data);
            int iCmp = arFunctor(arValue, pBuffer[static_cast<unsigned int>(iMid)]);
            if (iCmp > 0)
                iMin = iMid + 1;
            else if (iCmp < 0)
                iMax = iMid - 1;
            else
            {
                iResult = iMid;
                arbFoundExact = true;
            }
        }
        if (iResult == -1)
            iResult = iMin;
    }
    return iResult;
}
}   // namespace f4m_140bcf7c0

// @f4 0x140bcf920
namespace f4m_140bcf920 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bcf920 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140bcf920* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140bcf920* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bcf920 {
    explicit ReadLockGuard140bcf920(ReadWriteLock140bcf920* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140bcf920() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140bcf920* lock;
};

struct Collection140bcf920 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bcf920 lock;  // 78

    void FUN_140bcf920(void* argument);
};
// Work on the items with `argument`.
void FUN_140bcf890(void* items, void* argument) throw();

// Run FUN_140bcf890 on the items under the read lock.
void Collection140bcf920::FUN_140bcf920(void* argument)
{
    ReadLockGuard140bcf920 guard(&lock);
    FUN_140bcf890(items, argument);
}
}   // namespace f4m_140bcf920

// @f4 0x140bcf970
namespace f4m_140bcf970 {
// The callback tested for each element; returns 1 when the element passes.
int FUN_140bce840(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140bcf970(PointerArray* array, void** value) {
    int result = 1;
    for (void* element : *array) {
        result = FUN_140bce840(*value, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140bcf970

// @f4 0x140bcf9e0
namespace f4m_140bcf9e0 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t FUN_140bce460(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140bcf9e0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140bcf9e0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140bce460(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bcf9e0

// @f4 0x140bcfa60
namespace f4m_140bcfa60 {
// The callback tested for each element; returns 1 when the element passes.
int FUN_140bce1a0(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140bcfa60(PointerArray* array, void** value) {
    int result = 1;
    for (void* element : *array) {
        result = FUN_140bce1a0(*value, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140bcfa60

// @f4 0x140bcfad0
namespace f4m_140bcfad0 {
// src: PC_PDB_2019 0x140bcfad0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<lambda>
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSKeyword;
class TESObjectREFR;

class ExtraLinkedRef
{
public:
    struct LinkedRef
    {
        BGSKeyword* pKeyword;
        unsigned __int64 uiRefData;
    };
protected:
    TESObjectREFR* GetReferenceFromData(const LinkedRef& arData, bool abLoad) const;
    friend struct Functor_140bcfad0;
};

struct InnerFunctor_140bce770
{
    BSContainer::ForEachResult FUN_140bce770(BGSKeyword* apKeyword, TESObjectREFR* apRef) const; // <lambda_8a3e806b19528292376bd8bea3d0ed45>::operator()
};

struct Functor_140bcfad0
{
    const InnerFunctor_140bce770* pInner;
    const ExtraLinkedRef* pExtra;
    const bool* pbLoad;
    BSContainer::ForEachResult operator()(const ExtraLinkedRef::LinkedRef& arRef) const
    {
        return pInner->FUN_140bce770(arRef.pKeyword, pExtra->GetReferenceFromData(arRef, *pbLoad));
    }
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];
    };
    void* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
};

template <class T, class Allocator> class LinkedRefArray_140bcfad0 : public Allocator
{
public:
    unsigned int uiSize; // +0x18
    T* begin() const { return uiSize == 0 ? NULL : (T*)Allocator::GetData(); }
    T* end() const { return uiSize == 0 ? NULL : (T*)Allocator::GetData() + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(F& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            eResult = arFunc(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

template BSContainer::ForEachResult LinkedRefArray_140bcfad0<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >::ForEach<Functor_140bcfad0>(Functor_140bcfad0&) const;
}   // namespace f4m_140bcfad0

// @f4 0x140bcfb90
namespace f4m_140bcfb90 {
struct Form_140bcfb90
{
    char pad[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry_140bcfb90
{
    Form_140bcfb90* form;
    void* extra;
};

struct Target_140bcfb90
{
    char pad[0x260];
    uint8_t flag;               // 0x260
};

bool FUN_1401a6390(Entry_140bcfb90* entry, void* arg) throw();

struct List_140bcfb90
{
    Entry_140bcfb90* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140bcfb90* begin() { return size == 0 ? 0 : data; }
    Entry_140bcfb90* end() { return size == 0 ? 0 : data + size; }
};

static int Visit(Entry_140bcfb90* it, Target_140bcfb90** target)
{
    int result = 1;
    Form_140bcfb90* form = it->form;
    if (form && form->type == 0x32 && FUN_1401a6390(it, 0))
    {
        (*target)->flag = (uint8_t)result;
        result = 0;
    }
    return result;
}

int FUN_140bcfb90(List_140bcfb90* list, Target_140bcfb90** target)
{
    Entry_140bcfb90* it = list->begin();
    Entry_140bcfb90* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit(it, target);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bcfb90

// @f4 0x140bcfc40
namespace f4m_140bcfc40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bcfc40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140bcfc40* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140bcfc40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bcfc40 {
    explicit ReadLockGuard140bcfc40(ReadWriteLock140bcfc40* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140bcfc40() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140bcfc40* lock;
};

struct Collection140bcfc40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bcfc40 lock;  // 78

    void FUN_140bcfc40(void* argument);
};
// Work on the items with `argument`.
void FUN_140bcfb90(void* items, void* argument) throw();

// Run FUN_140bcfb90 on the items under the read lock.
void Collection140bcfc40::FUN_140bcfc40(void* argument)
{
    ReadLockGuard140bcfc40 guard(&lock);
    FUN_140bcfb90(items, argument);
}
}   // namespace f4m_140bcfc40

// @f4 0x140bcfc90
namespace f4m_140bcfc90 {
class TESObjectREFR;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

namespace detail {
    template <class CharT, bool CaseSensitive>
    class BSFixedString {
    public:
        const CharT* data;
    };
}

class TESCondition {
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    void* head;
};

// src: PC_PDB_2019 0x1401b2e10
const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

extern TESObjectREFR* DAT_145a68e40;
extern TESObjectREFR* DAT_145aa4388;

// One conditional text entry: the text is used when its conditions hold.
struct ConditionalText_140bcfc90 {
    detail::BSFixedString<char, true> text;
    TESCondition conditions;
};

// Stores the text of the first entry whose conditions hold.
struct FindConditionalText_140bcfc90 {
    BSContainer::ForEachResult operator()(const ConditionalText_140bcfc90& entry) const
    {
        if (entry.conditions.IsTrue(DAT_145a68e40, DAT_145aa4388)) {
            *result = GetTextAfterLocalizationId_1401b2e10(entry.text);
        }
        return (BSContainer::ForEachResult)(*result == 0);
    }

    const char** result;
};

struct ConditionalTextArray_140bcfc90 {
    ConditionalText_140bcfc90* begin() const { return base.size == 0 ? 0 : static_cast<ConditionalText_140bcfc90*>(allocator.data); }
    ConditionalText_140bcfc90* end() const { return base.size == 0 ? 0 : static_cast<ConditionalText_140bcfc90*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Calls the functor on each entry until it asks to stop.
BSContainer::ForEachResult FUN_140bcfc90(const ConditionalTextArray_140bcfc90* entries, FindConditionalText_140bcfc90& functor)
{
    ConditionalText_140bcfc90* entry = entries->begin();
    ConditionalText_140bcfc90* last = entries->end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; entry != last; ++entry) {
        result = functor(*entry);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140bcfc90

// @f4 0x140bcfdb0
namespace f4m_140bcfdb0 {
class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Range {
        explicit Range(const BSTArray& arArray) {
            pFirst = pLast = nullptr;
            if (arArray.size) {
                pFirst = static_cast<T*>(arArray.data);
                pLast = pFirst + arArray.size;
            }
        }

        T* pFirst;
        T* pLast;
    };
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    int32_t iLock;
};

// Holds a read lock on a BSReadWriteLock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    Continue = 0,
    Stop = 1,
};
}

// Holds the object the lambda looks for; only its object pointer at +0x8 is read.
struct InventorySearchTarget {
    void* pUnknown00;
    TESBoundObject* pObject;
};

// <lambda_e727f3b9d6bd9a36c41cd6cd87de8c78>: stops at the first item whose object is the searched one.
struct HasObjectFunctor {
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const {
        rbFound = arItem.pObject == rpTarget->pObject;
        return rbFound ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbFound;
    InventorySearchTarget*& rpTarget;
};

template <class T>
class BSTEventSource {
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
};

class BGSInventoryListEvent {
public:
    struct Event;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    // BGSInventoryList::ForEach<<lambda_e727f3b9d6bd9a36c41cd6cd87de8c78> >
    void FUN_140bcfdb0(const HasObjectFunctor& arFunctor) const;

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x140bcfdb0
void BGSInventoryList::FUN_140bcfdb0(const HasObjectFunctor& arFunctor) const {
    BSAutoReadLock lock(&RWLock);
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Range range(DataA);
    for (const BGSInventoryItem* it = range.pFirst; it != range.pLast; ++it) {
        if (arFunctor(*it) == BSContainer::Stop) {
            break;
        }
    }
}
}   // namespace f4m_140bcfdb0

// @f4 0x140bcfe60
namespace f4m_140bcfe60 {
// src: PC_PDB_2019 0x140bcfe60 (TESContainer::ForEachContainerObject<lambda>, Game/Interface/Menus/TerminalMenu.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and checks whether it holds the wanted object; the walk stops once found.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// The inner lambda of the caller: flags whether the item holds the wanted container object.  Reasoned name.
struct MatchContainerObject
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        rbFound = arItem.pObject == rpWanted->pObject;
        return rbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbFound;
    ContainerObject*& rpWanted;
};

// The outer lambda: captures the temporary item and the inner lambda by reference.  Reasoned name.
struct ForEachContainerObjectMatch
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            eResult = rMatch(rItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    const MatchContainerObject& rMatch;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectMatch>(const ForEachContainerObjectMatch&);
}   // namespace f4m_140bcfe60

// @f4 0x140bcfef0
namespace f4m_140bcfef0 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSNote:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 bool IsQuestObject(unsigned int)const;
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

class TerminalMenu {
 unsigned char menuState[608];
public:bool bAutoEjectHolotapeOnExit;
};
struct QuestHolotapeVisitor {
 TerminalMenu* menu;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x32&&item.IsQuestObject(0)) {
   menu->bAutoEjectHolotapeOnExit=true;
   result=BSContainer::kStop;
  }
  return result;
 }
};
struct ContainerQuestHolotapeVisitor {
 BGSInventoryItem& item;QuestHolotapeVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140bcfef0
// src: reasoned names for the quest-holotape visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerQuestHolotapeVisitor>(const ContainerQuestHolotapeVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140bcfef0

// @f4 0x140bcffb0
namespace f4m_140bcffb0 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSTerminal:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Capture names describe their measured use; the original closure has no source name.
struct TerminalIdentityVisitor {
 BGSTerminal*& terminal;unsigned short& uniqueID;unsigned int& ownerID;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& originalReference;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x32) {
   terminal=static_cast<BGSTerminal*>(object);
   item.spStackData->spExtra->GetUniqueID(uniqueID,ownerID);
   originalReference=item.spStackData->spExtra->GetOriginalReference();
  }
  return BSContainer::kStop;
 }
};
struct ContainerTerminalVisitor {
 BGSInventoryItem& item;TerminalIdentityVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140bcffb0
// src: reasoned names for the terminal identity visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerTerminalVisitor>(const ContainerTerminalVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140bcffb0
