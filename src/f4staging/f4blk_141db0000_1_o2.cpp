// src/f4staging/f4blk_141db0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141db1170
namespace f4m_141db1170 {
// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// class key unknown (no RTTI)
class hclTransformSetUsage {
public:
    // class key unknown (no RTTI)
    struct TransformTracker {
    public:
        // hclTransformSetUsage::TransformTracker::~TransformTracker  // src: modding community (Buffout 4 PDB)
        void FUN_141db2150();
    
        uint8_t data[0x48];  // src: reasoned (the loop step)
    };
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor);
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].FUN_141db2150();
    }
}
}   // namespace f4m_141db1170

// @f4 0x141db11f0
namespace f4m_141db11f0 {
// src: reasoned; a one-byte functor passed by value (like an STL predicate)
struct Predicate_1414d5c30 {
    bool flag;
};

void FUN_141db1210(void* items, int low, int high, Predicate_1414d5c30 predicate);

// src: reasoned; runs FUN_141db1210 over [0, count - 1] when there are at least two items (a sort entry point). Name unknown.
void FUN_141db11f0(void* items, int count, Predicate_1414d5c30 predicate)
{
    if (count > 1) {
        FUN_141db1210(items, 0, count - 1, predicate);
    }
}
}   // namespace f4m_141db11f0

// @f4 0x141db1210
namespace f4m_141db1210 {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141db1210
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<unsigned short, less<unsigned short> >(unsigned short* pArr, int d, int h, less<unsigned short> cmpLess);
}
}   // namespace f4m_141db1210

// @f4 0x141db1380
namespace f4m_141db1380 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls141db1380 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls141db1380* FUN_141db1380();
};

extern void FUN_141b10d00(void*);

Cls141db1380* Cls141db1380::FUN_141db1380()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_141db1380

// @f4 0x141db13b0
namespace f4m_141db13b0 {
void FUN_141b10d00(void* apThis);

void** FUN_141db13b0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141db13b0

// @f4 0x141db13e0
namespace f4m_141db13e0 {
// Constructs a BSTArray of 64-byte elements with room reserved for a_capacity of them.
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_base);
void FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_capacity, uint32_t a_itemSize);

struct Array64
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Array64* FUN_141db13e0(uint32_t a_capacity);
};

Array64* Array64::FUN_141db13e0(uint32_t a_capacity)
{
	FUN_141b10fd0(&allocator);
	FUN_141b10d00(&base);
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	FUN_141b10d50(&base, functor, a_capacity, 0x40);
	return this;
}
}   // namespace f4m_141db13e0

// @f4 0x141db1440
namespace f4m_141db1440 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141db1440: construct the array allocator and base, then return it.
void* FUN_141db1440(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141db1440

// @f4 0x141db1490
namespace f4m_141db1490 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141db1490(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141db1490

// @f4 0x141db1640
namespace f4m_141db1640 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    int8_t m10;
    uint8_t pad11[0x17];
    void* m28;
    int m30;
    uint8_t m34;
    unsigned char m35;
    bool pad36[0x2];
    unsigned char m38;
    uint8_t pad39[0x17];
    unsigned char m50;
    uint8_t pad51[0x17];
    unsigned char m68;
    char pad69[0xa7];
    Object4* __restrict m110;
    bool m118;
    uint8_t pad119[0x7];
    void* m120;
    void* m128;
    void* m130;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x160];
    int m160;
    uint16_t m164;
};

struct Object5
{
    uint8_t pad0[0x2c];
    unsigned char m2c;
    uint8_t pad2d[0x3];
    unsigned char m30;
    uint8_t pad31[0x3];
    unsigned char m34;
};

extern unsigned char DAT_142e432a8[];
uint64_t FUN_141bb1620(Object4*);
void FUN_141db3910(Object*);
void FUN_141db4870(Object*, void*, uint16_t, void*);
void FUN_141e18a80(Object*);

void* FUN_141db1640(Object* apArg1, Object2* apArg2, Object5* apArg3)
{
    int64_t mask;
    mask = 0;
    FUN_141e18a80(apArg1);
    int64_t mask2;
    *(void**)apArg1 = (void*)DAT_142e432a8;
    (&apArg1->m110)[0] = (Object4*)(apArg2);
    if (0 != apArg2)
    {
        _InterlockedIncrement((long*)&apArg2->m8);
    }
    Object4* ts;
    ts = apArg1->m110;
    Object3* sub = (Object3*)&apArg1->m118;
    apArg1->m120 = (void*)mask;
    (&apArg1->m128)[0] = (void*)mask;
    apArg1->m130 = (void*)mask;
    sub->m0 = (void*)mask;
    FUN_141db4870(apArg1, &apArg1->m10, ((ts->m164)), sub);
    Object4* ts2;
    ts2 = (&apArg1->m110)[0];
    int32_t value3;
    value3 = ts2->m160;
    apArg1->m28 = (void*)mask;
    (&apArg1->m34)[0] = 0x2;
    apArg1->m35 = 0x1;
    apArg1->m30 = value3;
    mask = 0x200800000000000;
    if (apArg3->m2c != 0xfa && (FUN_141bb1620(apArg1->m110) & mask) != 0)
    {
        FUN_141db4870(apArg1, &apArg1->m38, apArg1->m110->m164, &apArg1->m120);
    }
    mask2 = 0x401000000000000;
    if ((&apArg3->m34)[0] != 0xfa && (mask2 & FUN_141bb1620((&apArg1->m110)[0])) != 0)
    {
        auto t1 = apArg1->m110->m164;
        FUN_141db4870(apArg1, &apArg1->m68, ((t1)), &apArg1->m128);
    }
    if (0xfa != apArg3->m30 && (mask & FUN_141bb1620(apArg1->m110)) != 0 && (FUN_141bb1620(apArg1->m110) & mask2) != 0)
    {
        FUN_141db4870(apArg1, &apArg1->m50, (apArg1->m110->m164), &apArg1->m130);
    }
    FUN_141db3910(apArg1);
    return apArg1;
}
}   // namespace f4m_141db1640

// @f4 0x141db1820
namespace f4m_141db1820 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void FUN_141b10d00(void*);

Object* FUN_141db1820(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_141b10d00(&apThis->k20);
	return apThis;
}
}   // namespace f4m_141db1820

// @f4 0x141db1bd0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141db1bd0 {
#define HK_MASKTOCMP_F DAT_142eac0c0

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_a;
        int m_aUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_b;
        int m_bUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_c;
        int m_cUsed;
        TransformTracker() throw() : m_aUsed(0), m_bUsed(0), m_cUsed(0) {}
        ~TransformTracker();
    };

    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;

    hclTransformSetUsage() throw();
};

// src: PC_PDB_2019 0x141db1bd0
hclTransformSetUsage::hclTransformSetUsage() throw()
{
    m_perComponentFlags[0] = 0;
    m_perComponentFlags[1] = 0;
    for (int i = 0; i < m_perComponentTransformTrackers.getSize(); ++i)
    {
        hkString::memSet4(m_perComponentTransformTrackers[i].m_a.begin(), 0, m_perComponentTransformTrackers[i].m_a.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_c.begin(), 0, m_perComponentTransformTrackers[i].m_c.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_b.begin(), 0, m_perComponentTransformTrackers[i].m_b.getSize());
    }
    m_perComponentTransformTrackers.setSize(2);
}
}   // namespace f4m_141db1bd0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141db1d50
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141db1d50 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufAlloc is slot 3)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // Takes a buffer without checks.  src: reasoned
    HK_FORCE_INLINE void _setDataUnchecked(T* ptr, int size, int capacityAndFlags)
    {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = capacityAndFlags;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    // Makes an array of n elements.  src: reasoned
    HK_FORCE_INLINE explicit hkArray(int capacity)
    {
        const int n = capacity;
        T* p = 0;
        if (n) {
            int numBytes = n * (int)sizeof(T);
            p = static_cast<T*>(Allocator::get().bufAlloc(numBytes));
            capacity = numBytes / (int)sizeof(T);
        }
        this->_setDataUnchecked(p, n, capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }
    // Copies n elements.  src: reasoned
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            *dst++ = *src++;
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        this->m_size = n;
    }
};

// The words of a bit field and its bit count.  src: PC_PDB_2019 (class name)
template <class ArrayType>
class hkBitFieldStorage {
public:
    static HK_FORCE_INLINE int getNumWords(int numBits) { return (numBits + 31) >> 5; }

    HK_FORCE_INLINE explicit hkBitFieldStorage(int numBits)
        : m_words(getNumWords(numBits)), m_numBits(numBits)
    {
        m_words.setSize(getNumWords(numBits));
    }

    ArrayType m_words;
    int m_numBits;
};

// The operations of a bit field over its storage.  src: PC_PDB_2019 (class name)
template <class Storage>
class hkBitFieldBase {
public:
    HK_FORCE_INLINE explicit hkBitFieldBase(int numBits) : m_storage(numBits) {}

    Storage m_storage;
};

// A resizable set of bits stored in 32-bit words.  src: PC_PDB_2019 (class name and base of 0x141db1d50)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    hkBitField(const hkBitField& other);
};

// src: PC_PDB_2019 0x141db1d50
hkBitField::hkBitField(const hkBitField& other)
    : hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >(other.m_storage.m_numBits)
{
    const int n = m_storage.m_words.getSize() < other.m_storage.m_words.getSize() ? m_storage.m_words.getSize()
                                                                                    : other.m_storage.m_words.getSize();
    hkArray<unsigned int, hkContainerHeapAllocator>::copy(m_storage.m_words.m_data, other.m_storage.m_words.m_data, n);
}
}   // namespace f4m_141db1d50
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141db1e80
namespace f4m_141db1e80 {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141db1e80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSClothUtils_BSTransformSet_DeformationBoneArray::FUN_141db1e80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141db1e80

// @f4 0x141db1ec0
namespace f4m_141db1ec0 {
struct NiPoint3A;  // NiPoint3A
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141db1ec0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint3AArray::FUN_141db1ec0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141db1ec0

// @f4 0x141db1f30
namespace f4m_141db1f30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void FUN_141db1f30(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &DAT_14382a4c8;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141db1f30

// @f4 0x141db1f90
namespace f4m_141db1f90 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocatorImpl DAT_14382a4d0;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return DAT_14382a4d0;
    }
};

struct hclTransformSetUsage {
    struct TransformTracker {
        ~TransformTracker();
        uint8_t data[0x48];
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141db1f90
template <>
hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::~hkArray() {
    hclTransformSetUsage::TransformTracker* p = m_data;
    for (int32_t i = m_size - 1; i >= 0; --i) {
        p[i].~TransformTracker();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(this).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hclTransformSetUsage::TransformTracker)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141db1f90
