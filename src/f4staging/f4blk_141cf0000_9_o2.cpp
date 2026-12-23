// src/f4staging/f4blk_141cf0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141cf9070
namespace f4m_141cf9070 {
// Stand-in for the NiExtraData base object (0x18 bytes).
struct NiExtraData {
    NiExtraData();
    virtual ~NiExtraData();
    unsigned char pad[0x10];
};

// The BoneLODA array's two storage helpers; its constructor is inlined into
// the enclosing constructor by the compiler.
struct BoneLODArray {
    BSTArrayHeapAllocator allocator; // +0x00 (this+0x18)
    BSTArrayBase arrayBase;          // +0x10 (this+0x28)
    BoneLODArray();
};

// BSBoneLODExtraData: NiExtraData base at +0x00, BoneLODA at +0x18.
struct BSBoneLODExtraData : NiExtraData {
    BoneLODArray BoneLODA;
    BSBoneLODExtraData();
};

extern "C" {
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);
void FUN_141b966c0(void* self, const char* data);
extern char DAT_14609bdd8[];
}

BoneLODArray::BoneLODArray()
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&arrayBase);
}

// src: PC_PDB_2019 0x141cf9070
BSBoneLODExtraData::BSBoneLODExtraData()
{
    FUN_141b966c0(this, DAT_14609bdd8);
}
}   // namespace f4m_141cf9070

// @f4 0x141cf90d0
namespace f4m_141cf90d0 {
// Stand-in for the base extra-data class; its destructor is FUN_141b96670.
class NiExtraData_FUN_141b96670
{
public:
    virtual ~NiExtraData_FUN_141b96670();

    char pad08[0x18 - 0x8];
};

// Stand-in for the member at 0x18; its destructor is FUN_141cf9550.
class BoneLODList_FUN_141cf9550
{
public:
    ~BoneLODList_FUN_141cf9550() throw();

    void* data[2];
};

// src: RTTI (vtable ??_7BSBoneLODExtraData@@6B@)
class BSBoneLODExtraData : public NiExtraData_FUN_141b96670
{
public:
    virtual ~BSBoneLODExtraData();

    BoneLODList_FUN_141cf9550 bones;   // 0x18
};

BSBoneLODExtraData::~BSBoneLODExtraData()
{
}
}   // namespace f4m_141cf90d0

// @f4 0x141cf9230
namespace f4m_141cf9230 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cf8f90();

void FUN_141cf9230(void)
{
    FUN_141cf8f90();
    return;
}
}   // namespace f4m_141cf9230

// @f4 0x141cf9240
namespace f4m_141cf9240 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
private:
    const char* data;
};

class BSBoneLODTuple {
    unsigned distance;
    BSFixedString boneName;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141cf9240
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::ConstructItems<const BSBoneLODTuple&>(
    unsigned, unsigned, const BSBoneLODTuple&);
}   // namespace f4m_141cf9240

// @f4 0x141cf92a0
namespace f4m_141cf92a0 {
class IProcedureTreeExecState;

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FUN_141cf92a0(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x141cf92a0
template unsigned int FUN_141cf92a0<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace f4m_141cf92a0

// @f4 0x141cf9320
namespace f4m_141cf9320 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
class IProcedureTreeExecState;
class BGSProcedureTreeSimultaneousExecState
{
public:
    struct ChildInfo
    {
        bool operator>(const ChildInfo& arOther) const { return iIndex > arOther.iIndex; }
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted_141cf9320(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x141cf9320
template <>
unsigned int FindFirstGreaterEqualSorted_141cf9320<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray, const BGSProcedureTreeSimultaneousExecState::ChildInfo& arKey, const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_141cf9320

// @f4 0x141cf93c0
namespace f4m_141cf93c0 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_141cf92a0(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_141cf9880(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_141cf93c0(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_141cf92a0(entries, entry, compare);
    if (index != -1)
        FUN_141cf9880(entries, index, entry);
    return index;
}
}   // namespace f4m_141cf93c0

// @f4 0x141cf9400
namespace f4m_141cf9400 {
class BSFixedString {
    const char* data;
};
class BSBoneLODTuple {
    unsigned distance;
    BSFixedString boneName;
public:
    bool operator>(const BSBoneLODTuple& other) const { return distance > other.distance; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_141cf9880(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141cf9400
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_141cf9880(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>&, const BSBoneLODTuple&);
}   // namespace f4m_141cf9400

// @f4 0x141cf9490
namespace f4m_141cf9490 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cf9490: construct the array allocator and base, then return it.
void* FUN_141cf9490(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf9490

// @f4 0x141cf94d0
namespace f4m_141cf94d0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_141cf94d0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    FUN_141b41d70((arg1 + 8), (arg2 + 8));
    return arg1;
}
}   // namespace f4m_141cf94d0

// @f4 0x141cf9500
namespace f4m_141cf9500 {
void* FUN_141b41d70(void* self, const void* src) throw();

struct Obj_FUN_141cf9500
{
    uint32_t id;
    void* sub;
};

Obj_FUN_141cf9500* FUN_141cf9500(Obj_FUN_141cf9500* self, uint32_t newId, const void* src) throw()
{
    self->id = newId;
    FUN_141b41d70(&self->sub, src);
    return self;
}
}   // namespace f4m_141cf9500

// @f4 0x141cf9520
namespace f4m_141cf9520 {
uint64_t FUN_141b41d40(uint64_t, uint64_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_141cf9520(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    FUN_141b41d40((arg1 + 8), reinterpret_cast<uintptr_t>(DAT_142c4bb83));
    return arg1;
}
}   // namespace f4m_141cf9520

// @f4 0x141cf9550
namespace f4m_141cf9550 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedEntry {
    uint64_t key;
    BSFixedString name;
};

struct NamedEntryArray {
    void FUN_141cf9550();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Destroys the array.
void NamedEntryArray::FUN_141cf9550() {
    if (allocator.data) {
        uint32_t count = base.size;
        if (count) {
            NamedEntry* entry = static_cast<NamedEntry*>(allocator.data);
            uint64_t remaining = count;
            do {
                entry->~NamedEntry();
                ++entry;
            } while (--remaining);
        }
        allocator.Deallocate();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
}
}   // namespace f4m_141cf9550

// @f4 0x141cf95f0
namespace f4m_141cf95f0 {
void FUN_141b41ed0(void* apThis, void* apOther);

char* FUN_141cf95f0(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	FUN_141b41ed0(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace f4m_141cf95f0

// @f4 0x141cf9690
namespace f4m_141cf9690 {
// BSBoneLODExtraData vftable  // src: RTTI
extern const unsigned char DAT_142e33ad8[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BSBoneLODExtraData  // src: PDB 1.10.155
struct BSBoneLODExtraData {
    const unsigned char* vftable;  // 0x00
    char pad_08[0x10];             // 0x08 - 0x17 (padding to BoneLODA at 0x18)
};

// BSTArray<BSBoneLODTuple,BSTArrayHeapAllocator>::~BSTArray  // src: PDB 1.10.155
void FUN_141cf9550(void* pBoneLODA);
// NiExtraData::~NiExtraData  // src: PDB 1.10.155
void FUN_141b96670(BSBoneLODExtraData* thisObj);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* cbuffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(unsigned char* cbuffer, void* ptr, bool zero);

// BSBoneLODExtraData::`scalar deleting destructor'  // src: PDB 1.10.155
BSBoneLODExtraData* FUN_141cf9690(BSBoneLODExtraData* thisObj, int flags)
{
    thisObj->vftable = DAT_142e33ad8;
    FUN_141cf9550((char*)thisObj + 0x18);
    FUN_141b96670(thisObj);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisObj, false);
    }
    return thisObj;
}
}   // namespace f4m_141cf9690

// @f4 0x141cf9700
namespace f4m_141cf9700 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141cf9700(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cf9700

// @f4 0x141cf9760
namespace f4m_141cf9760 {
extern "C" void FUN_141b41e60(void* member);

struct _141cf9760_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~_141cf9760_Elem() { FUN_141b41e60(member); }
};

struct _ElementArray_141cf9760 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_141cf9760_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_141cf9760_Elem();
            ++p;
        }
    }

    void ClearElements_141cf9760(bool dealloc);
};

// Destroys all array elements via FUN_141b41e60 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_141cf9760::ClearElements_141cf9760(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_141cf9760_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf9760

// @f4 0x141cf97d0
namespace f4m_141cf97d0 {
class BSFixedString;
extern const char DAT_142c4bb83[];
extern void FUN_141b41d40(BSFixedString* destination, const char* text) throw();

class BSFixedString {
public:
    explicit BSFixedString(const char* name) { FUN_141b41d40(this, name); }
private:
    const char* data;
};

class BSBoneLODTuple {
public:
    BSBoneLODTuple() : distance(0), boneName(DAT_142c4bb83) {}
private:
    unsigned distance;
    BSFixedString boneName;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141cf97d0
void BSTArray<T, Allocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T;
}

template void BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned, unsigned);
}   // namespace f4m_141cf97d0

// @f4 0x141cf9830
namespace f4m_141cf9830 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString_141cf9830 { void* key; BSFixedString value; };
struct KeyedStringArray_141cf9830 { KeyedString_141cf9830* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray_141cf9830::DestroyRange(uint32_t index, uint32_t count) { KeyedString_141cf9830* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~KeyedString_141cf9830(); }
}   // namespace f4m_141cf9830

// @f4 0x141cf9870
namespace f4m_141cf9870 {
class NiRTTI;
class BSBoneLODExtraData;
extern const NiRTTI DAT_14609bdc8;

// src: RTTI identifies the receiver of FUN_141cf9870. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSBoneLODExtraData_GetRTTI(const BSBoneLODExtraData*)
{
    return &DAT_14609bdc8;
}
}   // namespace f4m_141cf9870

// @f4 0x141cf9880
namespace f4m_141cf9880 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
unsigned char FUN_141b10e10(void*, void*, void*, int, int, int);
void* FUN_141b41d70(void*, void*, Object3*);

int FUN_141cf9880(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m8;
    void* value2 = apArg1->m0;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c4a948;
    unsigned char result = FUN_141b10e10(&apArg1->m10, &tmp, value2, value, apArg2, 0x10);
    if (result != 0)
    {
        if (((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)apArg2) << 4)) != 0)
        {
            Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)apArg2) << 4));
            sub->m0 = apArg3->m0;
            FUN_141b41d70(&sub->m8, &apArg3->m8, sub);
        }
    }
    return result;
}
}   // namespace f4m_141cf9880

// @f4 0x141cf9910
namespace f4m_141cf9910 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141cf9910(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_141cf9910(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_141cf9910

// @f4 0x141cf9950
namespace f4m_141cf9950 {
class BSBoneLODExtraData;

bool FUN_141cf9950(const BSBoneLODExtraData*)
{
    return true;
}
}   // namespace f4m_141cf9950

// @f4 0x141cf9960
namespace f4m_141cf9960 {
// A 16-byte entry: a 32-bit key and a handle copied through its own assignment routine.
struct KeyedHandle
{
	unsigned int m_key;
	unsigned int m_pad04;
	void* m_handle;
};

void FUN_141b41ed0(void** a_destination, void* const* a_source);

struct KeyedHandleArray
{
	KeyedHandle* m_entries;

	void FUN_141cf9960(unsigned int a_index, const KeyedHandle* a_source);
};

// Sets entry a_index from a_source.
void KeyedHandleArray::FUN_141cf9960(unsigned int a_index, const KeyedHandle* a_source)
{
	KeyedHandle& entry = m_entries[a_index];
	entry.m_key = a_source->m_key;
	FUN_141b41ed0(&entry.m_handle, &a_source->m_handle);
}
}   // namespace f4m_141cf9960

// @f4 0x141cf9980
namespace f4m_141cf9980 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct KeyedString {
    uint64_t key;           // 0x00
    BSFixedString name;     // 0x08
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

struct KeyedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cf97d0(uint32_t index, uint32_t count);
    void FUN_141cf9830(uint32_t index, uint32_t count);
    bool FUN_141cf9980(uint32_t newSize);
};

bool KeyedStringArray::FUN_141cf9980(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        KeyedString* items = static_cast<KeyedString*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].name.~BSFixedString();
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0)
            result = FUN_141b10ff0(this, newSize, sizeof(KeyedString));
        else
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(KeyedString));
        if (result)
            FUN_141cf97d0(size, newSize - size);
    } else if (newSize < size) {
        FUN_141cf9830(newSize, size - newSize);
    } else {
        FUN_141cf97d0(size, newSize - size);
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace f4m_141cf9980

// @f4 0x141cf9ab0
namespace f4m_141cf9ab0 {
void FUN_141cf9ad0(void* object, void** item);

// src: reasoned; FUN_141cf9ad0 with the address of a copy of the item, when there is one. Name unknown.
void FUN_141cf9ab0(void* object, void* item)
{
    if (item) {
        void* local = item;
        FUN_141cf9ad0(object, &local);
    }
}
}   // namespace f4m_141cf9ab0

// @f4 0x141cf9ad0
namespace f4m_141cf9ad0 {
struct Node_141cf9ad0;
struct Leaf_141cf9ad0;

class Object_141cf9ad0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_141cf9ad0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_141cf9ad0* unk40();
};

struct Leaf_141cf9ad0 {
    uint8_t field00[0x140];
    void* target;                   
};

struct Node_141cf9ad0 {
    uint8_t field00[0x128];
    Object_141cf9ad0** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int FUN_141cf9ad0(Object_141cf9ad0* object, void** visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141cf9ad0* leaf = object->unk40()) {
            if (leaf->target)
                *(void**)((uint8_t*)leaf->target + 0x48) = *visitor;
        }
        if (Node_141cf9ad0* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141cf9ad0* child = node->children[i];
                result = FUN_141cf9ad0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141cf9ad0

// @f4 0x141cf9ba0
namespace f4m_141cf9ba0 {
struct GeometryVisitTarget {
    char pad000[0x48];
    void* value;
};

struct VisitedGeometry {
    char pad000[0x140];
    GeometryVisitTarget* target;
};

class VisitedObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual VisitedGeometry* AsGeometry();
};

struct GeometryValueVisitor {
    void* value;
};

// src: reasoned name (scene-graph visit callback: copies the visitor's value into each geometry's target, keeps going)
int GeometryValueVisitor_Visit(GeometryValueVisitor* visitor, VisitedObject* object)
{
    if (object) {
        VisitedGeometry* geometry = object->AsGeometry();
        if (geometry && geometry->target)
            geometry->target->value = visitor->value;
    }
    return 0;
}
}   // namespace f4m_141cf9ba0

// @f4 0x141cf9be0
namespace f4m_141cf9be0 {
class BSSegmentDataStorage;

BSSegmentDataStorage* FUN_141cf9be0(BSSegmentDataStorage* self)
{
    return self;
}
}   // namespace f4m_141cf9be0

// @f4 0x141cf9bf0
namespace f4m_141cf9bf0 {
// Does nothing (an empty override or callback).
void FUN_141cf9bf0()
{
}
}   // namespace f4m_141cf9bf0

// @f4 0x141cf9c00
namespace f4m_141cf9c00 {
class Target_141cf9c00 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void* Slot60(void* value);
};

struct Object_141cf9c00 {
    char unk00[0x18];
    void* value;  // 18
};

// src: reasoned; slot 60 of the target with this object +0x18 value. Name unknown.
void* FUN_141cf9c00(const Object_141cf9c00* object, Target_141cf9c00* target)
{
    return target->Slot60(object->value);
}
}   // namespace f4m_141cf9c00

// @f4 0x141cf9c20
namespace f4m_141cf9c20 {
extern "C" void* FUN_141b97a10(void* self, void* type);
extern "C" void* DAT_14609be70;

extern "C" void FUN_141cf9c20(void* self)
{
    if (self == nullptr) {
        return;
    }
    void* obj = FUN_141b97a10(self, &DAT_14609be70);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(self);
        void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x3C])(self, arg);
    }
}
}   // namespace f4m_141cf9c20

// @f4 0x141cf9c60
namespace f4m_141cf9c60 {
extern char DAT_14609be70;

void* FUN_141b97a10(void* object, void* table);

// src: reasoned; true when FUN_141b97a10 finds the object in the global table. Name unknown.
bool FUN_141cf9c60(void* object)
{
    return FUN_141b97a10(object, &DAT_14609be70) != 0;
}
}   // namespace f4m_141cf9c60

// @f4 0x141cf9d80
namespace f4m_141cf9d80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x17a];
	unsigned short u17a;
};

struct Arg1
{
	char pad00[0x17a];
	unsigned short u17a;
};

void FUN_141b984c0();

void FUN_141cf9d80(Object* apThis, Arg1* apArg1)
{
	FUN_141b984c0();
	unsigned short v0 = apThis->u17a;
	apArg1->u17a = (unsigned short)v0;
}
}   // namespace f4m_141cf9d80

// @f4 0x141cf9dc0
namespace f4m_141cf9dc0 {
// Node: vptr at 0, accumulator at +0x08; Slot5 at vtable+0x28.
class Node118 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t Slot5(void*, int);

    uint64_t f08;           // +0x08
};

// Second param: node pointer at +0x398.
struct P2_118 {
    char pad1[0x398];       // Q4 debt (0x00-0x397)
    Node118* f398;          // +0x398
};

extern void FUN_141b98560(void*, void*);
extern void FUN_141bba070(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls141cf9dc0 {
public:
    char pad1[0x17A];       // Q4 debt (0x00-0x179)
    char f17a;              // +0x17a (address only)

    void FUN_141cf9dc0(P2_118* p2);
};

void Cls141cf9dc0::FUN_141cf9dc0(P2_118* p2)
{
    FUN_141b98560(this, p2);
    Node118* n = p2->f398;
    uint64_t v = n->Slot5(&f17a, 2);
    n->f08 += v;
    FUN_141bba070(p2);
}
}   // namespace f4m_141cf9dc0

// @f4 0x141cf9e20
namespace f4m_141cf9e20 {
class NiStream;

class NiNode
{
public:
    virtual void Slot0();
    virtual void LinkObject(NiStream& stream);
    char pad08[0x158 - 8];
};

struct NiObject_141cf9e20;

struct PtrArray_141cf9e20
{
    NiObject_141cf9e20** data;
};

uint32_t FUN_141bba200(NiStream* stream);
NiObject_141cf9e20* FUN_141bba1a0(NiStream* stream);
void FUN_141cfb5c0(PtrArray_141cf9e20* array, uint32_t count);

class BSMasterParticleSystem : public NiNode
{
public:
    void FUN_141cf9e20(NiStream& stream);

    PtrArray_141cf9e20 particleSystems;     // 0x158
};

void BSMasterParticleSystem::FUN_141cf9e20(NiStream& stream)
{
    NiNode::LinkObject(stream);
    uint32_t count = FUN_141bba200(&stream);
    if (count)
    {
        FUN_141cfb5c0(&particleSystems, count);
        for (uint32_t i = 0; i < count; ++i)
            particleSystems.data[i] = FUN_141bba1a0(&stream);
    }
}
}   // namespace f4m_141cf9e20

// @f4 0x141cf9ea0
namespace f4m_141cf9ea0 {
class NiStream;

// src: modding community (Gamebryo NiObject: RegisterStreamables is vtable slot 29)
class NiParticleSystem {
public:
    virtual ~NiParticleSystem();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: RTTI (.?AVBSMasterParticleSystem@@); fields from this function
class BSMasterParticleSystem {
public:
    virtual ~BSMasterParticleSystem();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    NiParticleSystem** systems;  // 158 (array storage)
    void* unk160;
    uint32_t systemCount;        // 168
};

bool FUN_141b98650(BSMasterParticleSystem* system, NiStream& stream);  // NiNode::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSMasterParticleSystem) and RTTI.
// Registers the node, then each particle system it drives.
bool RegisterStreamables(BSMasterParticleSystem* master, NiStream& stream)
{
    if (!FUN_141b98650(master, stream)) {
        return false;
    }
    for (uint32_t i = 0; i < master->systemCount; ++i) {
        if (master->systems[i]) {
            master->systems[i]->RegisterStreamables(stream);
        }
    }
    return true;
}
}   // namespace f4m_141cf9ea0

// @f4 0x141cf9f20
namespace f4m_141cf9f20 {
struct Writer{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual size_t Write(const void*,unsigned);size_t written;};struct Stream{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void SaveLink(void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;void* field398;Writer* writer;};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void** objects;void* field160;unsigned count,field16c;void* field170;unsigned short field178,value;void FUN_141b986e0(Stream*);void FUN_141cf9f20(Stream*);};void Object::FUN_141cf9f20(Stream* stream){FUN_141b986e0(stream);Writer* writer=stream->writer;writer->written+=writer->Write(&value,2);unsigned n=count;writer=stream->writer;writer->written+=writer->Write(&n,4);for(unsigned i=0;i<n;++i)stream->SaveLink(objects[i]);}
}   // namespace f4m_141cf9f20

// @f4 0x141cf9fd0
namespace f4m_141cf9fd0 {
class BSMasterParticleSystem;

bool FUN_141cf9fd0(const BSMasterParticleSystem*)
{
    return false;
}
}   // namespace f4m_141cf9fd0
