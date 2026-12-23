// src/f4staging/f4blk_1419c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1419c4080
namespace f4m_1419c4080 {
// src: PC_PDB_2019 0x1419c4080
void FUN_1414b0100(void*);

void FUN_1419c4080(char* p, int n)
{
    char* cur = p;
    __int64 i = n;
    if (i <= 0) return;
    do
    {
        if (cur) { FUN_1414b0100(cur); cur[8] = 0; }
        cur += 0x10;
        --i;
    } while (i);
}
}   // namespace f4m_1419c4080

// @f4 0x1419c4190
namespace f4m_1419c4190 {
extern uint32_t DAT_145b02960;

struct TlsObject_1419c4190
{
    virtual void unk00();
    virtual void unk08(int index);
};

struct TlsBlock_1419c4190
{
    uint8_t unk00[0x58];
    TlsObject_1419c4190* object;
};

void FUN_1419c4190(int index)
{
    TlsBlock_1419c4190* block = (TlsBlock_1419c4190*)TlsGetValue(DAT_145b02960);
    block->object->unk08(index * 8);
}
}   // namespace f4m_1419c4190

// @f4 0x1419c41c0
namespace f4m_1419c41c0 {
extern uint32_t DAT_145b02960;

struct TlsContext_1419c41c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct TlsObject_1419c41c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t size);
};

void FUN_1419c41c0(void* arg, uint32_t index)
{
    TlsContext_1419c41c0* ctx = (TlsContext_1419c41c0*)TlsGetValue(DAT_145b02960);
    TlsObject_1419c41c0* obj = (TlsObject_1419c41c0*)ctx->unk58;
    obj->unk10(arg, index * 8);
}
}   // namespace f4m_1419c41c0

// @f4 0x1419c4240
namespace f4m_1419c4240 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1419c4240(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1419c4240

// @f4 0x1419c4260
namespace f4m_1419c4260 {
// src: PC_PDB_2019 0x1419c4260

struct ConstraintTreeArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ConstraintTreeArray()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class ConstraintTreeNode
{
public:
    ConstraintTreeNode();

private:
    unsigned char m_unknown[8];
    ConstraintTreeArray m_children;
    unsigned char m_gap[8];
    ConstraintTreeArray m_parents;
};

ConstraintTreeNode::ConstraintTreeNode()
{
}
}   // namespace f4m_1419c4260

// @f4 0x1419c4290
namespace f4m_1419c4290 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b0100(void*);

void* FUN_1419c4290(Object* apArg1)
{
    FUN_1414b0100(apArg1);
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1419c4290

// @f4 0x1419c4350
namespace f4m_1419c4350 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c4350)

struct hkMemoryAllocator_1419c4350 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419c4350 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419c4350 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419c4350*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419c4350<Elem_1419c4350>;
}   // namespace f4m_1419c4350

// @f4 0x1419c43c0
namespace f4m_1419c43c0 {
extern uint32_t DAT_145b02960;

struct Object_1419c43c0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* data, uint32_t size) = 0;
};

struct ThreadData_1419c43c0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    Object_1419c43c0* allocator;  
};

struct ResourceArray_1419c43c0 {
    void* data;      
    uint32_t count;  
};

void FUN_1419c43c0(ResourceArray_1419c43c0* self)
{
    uint32_t count = self->count;
    if (count == 0)
        return;

    void* data = self->data;
    ThreadData_1419c43c0* tls = (ThreadData_1419c43c0*)TlsGetValue(DAT_145b02960);
    tls->allocator->unk10(data, count * 8);
}
}   // namespace f4m_1419c43c0

// @f4 0x1419c4410
namespace f4m_1419c4410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    uint8_t pad18[0x8];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];

void FUN_1419c4410(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 4);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace f4m_1419c4410

// @f4 0x1419c44a0
namespace f4m_1419c44a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419c44a0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_1419c44a0

// @f4 0x1419c44d0
namespace f4m_1419c44d0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_1419c44d0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_1419c44d0

// @f4 0x1419c4530
namespace f4m_1419c4530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419c4410(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419c4530(void* self, uint32_t flags) {
    FUN_1419c4410(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1419c4530

// @f4 0x1419c4580
namespace f4m_1419c4580 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419c4580(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419c4580

// @f4 0x1419c45e0
namespace f4m_1419c45e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};


// src: PC_PDB_2019 0x1419c45e0
template <>
short& hkArrayBase<short>::_expandOne(hkMemoryAllocator& alloc) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(short));
    return m_data[m_size++];
}
}   // namespace f4m_1419c45e0

// @f4 0x1419c4630
namespace f4m_1419c4630 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1419c4630(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1419c4630

// @f4 0x1419c4680
namespace f4m_1419c4680 {
struct ElementArray_1419c75b0;
struct Element_1419c75b0;

struct Object_1419c4680
{
    uint64_t unk00;
    uint8_t unk08;
};

struct EntryArray_1419c4680
{
    Object_1419c4680* data;
    int32_t size;
    uint32_t flags;
};
void FUN_1414d7200(void*,ElementArray_1419c75b0*,uint32_t);
void FUN_1414b0100(Element_1419c75b0*);

Object_1419c4680* FUN_1419c4680(EntryArray_1419c4680* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, (ElementArray_1419c75b0*)array, 0x10);

    Object_1419c4680* entry = array->data + array->size;
    if (entry != 0)
    {
        FUN_1414b0100((Element_1419c75b0*)entry);
        entry->unk08 = 0;
    }

    return array->data + array->size++;
}
}   // namespace f4m_1419c4680

// @f4 0x1419c46f0
namespace f4m_1419c46f0 {
class hkMemoryAllocator;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void FUN_1419c46f0(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: shape of hkArrayBase<T*>::_pushBack (element type unknown)
template <class T>
void hkArrayBase<T>::FUN_1419c46f0(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<void*>::FUN_1419c46f0(hkMemoryAllocator& alloc, void* const& e);
}   // namespace f4m_1419c46f0

// @f4 0x1419c4740
namespace f4m_1419c4740 {
class hkMemoryAllocator;
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};
template <class T>
class hkRefPtr {
public:
    hkRefPtr(const hkRefPtr& rp) {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    T* m_pntr;
};
class hkpConstraintData : public hkReferencedObject {};
struct hknpBodyId { hknpBodyId(const hknpBodyId& o) : m_serialAndIndex(o.m_serialAndIndex) {} uint32_t m_serialAndIndex; };
template <class E, class S> class hkFlags { public: hkFlags(const hkFlags& o) : m_storage(o.m_storage) {} S m_storage; };
namespace hknpConstraint { enum FlagsEnum { NO_FLAGS = 0 }; }
class hknpConstraintCinfo {
public:
    hkRefPtr<hkpConstraintData> m_constraintData;                  // 00
    hknpBodyId m_bodyA;                                            // 08
    hknpBodyId m_bodyB;                                            // 0c
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;     // 10
};
template <typename T>
class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c4740
template <>
void hkArrayBase<hknpConstraintCinfo>::_pushBack(hkMemoryAllocator& alloc, const hknpConstraintCinfo& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpConstraintCinfo));
    new (m_data + m_size) hknpConstraintCinfo(t);
    m_size++;
}
}   // namespace f4m_1419c4740

// @f4 0x1419c47e0
namespace f4m_1419c47e0 {
struct HashSlot_1419c47e0
{
    uint32_t value;
};

struct HashTable_1419c47e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1419c47e0* slot, void* key, HashTable_1419c47e0* table, int capacity, int mode);

HashSlot_1419c47e0* FUN_1419c47e0(HashTable_1419c47e0* table, HashSlot_1419c47e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419c47e0

// @f4 0x1419c4840
namespace f4m_1419c4840 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c4840)

struct hkMemoryAllocator_1419c4840 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419c4840 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419c4840 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419c4840*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419c4840<Elem_1419c4840>;
}   // namespace f4m_1419c4840

// @f4 0x1419c48d0
namespace f4m_1419c48d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
    int m14;
};

struct Object2
{
    void* m0;
};

void FUN_1419c4c90(Object*, int);

void FUN_1419c48d0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m14 >= apArg1->m8)
    {
        if (apArg1->m8 == 0)
        {
            FUN_1419c4c90(apArg1, 8);
        }
        else
        {
            FUN_1419c4c90(apArg1, apArg1->m8 + apArg1->m8);
        }
    }
    if (apArg1->m10 == apArg1->m8)
    {
        apArg1->m10 = 0;
    }
    ((void**)apArg1->m0)[(__int64)apArg1->m10] = apArg2->m0;
    ++apArg1->m10;
    ++apArg1->m14;
}
}   // namespace f4m_1419c48d0

// @f4 0x1419c4930
namespace f4m_1419c4930 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int numElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c4930
template <>
short& hkArray<short, hkContainerHeapAllocator>::expandOne() {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(short));
    return m_data[m_size++];
}
}   // namespace f4m_1419c4930

// @f4 0x1419c4980
namespace f4m_1419c4980 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1419c4980(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1419c4980

// @f4 0x1419c4ae0
namespace f4m_1419c4ae0 {
// FUN_1419c4ae0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1419c4ae0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1419c4ae0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1419c4ae0(const uint64_t& t);
}   // namespace f4m_1419c4ae0

// @f4 0x1419c4b40
namespace f4m_1419c4b40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};


extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7200(void*, Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void FUN_1419c4b40(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* value6 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        if (apArg2->m0 != 0)
        {
            void* value4 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24;
            HkAddReference(apArg2->m0);
            value6 = (Object3*)value4;
        }
        value6->m0 = apArg2->m0;
        value6->m8 = apArg2->m8;
        value6->mc = apArg2->mc;
        value6->m10 = apArg2->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1419c4b40

// @f4 0x1419c4be0
namespace f4m_1419c4be0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator_1419c4be0
{
public:
    virtual ~hkMemoryAllocator_1419c4be0();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter_1419c4be0
{
public:
    static hkMemoryRouter_1419c4be0& getInstance() { return *(hkMemoryRouter_1419c4be0*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator_1419c4be0& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator_1419c4be0* m_heap;          // 0x58
};

class hkQueue_1419c4be0
{
public:
    void FUN_1419c4be0();

    void** m_elem;      // 0x00
    int m_head;         // 0x08
    int m_capacity;     // 0x0c
};

void hkQueue_1419c4be0::FUN_1419c4be0()
{
    int n = m_head;
    if (n)
    {
        void** p = m_elem;
        hkMemoryRouter_1419c4be0::getInstance().heap().blockFree(p, n * (int)sizeof(void*));
    }
}
}   // namespace f4m_1419c4be0

// @f4 0x1419c4c30
namespace f4m_1419c4c30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1419c4c30 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1419c4c30 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1419c4c30
template <>
hkResult hkArray<Elem_1419c4c30, Alloc_1419c4c30>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1419c4c30::get(), this, newCap, static_cast<int>(sizeof(Elem_1419c4c30)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419c4c30

// @f4 0x1419c4c90
namespace f4m_1419c4c90 {
// src: PC_PDB_2019 0x1419c4c90

extern "C" {
extern unsigned long DAT_145b02960;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
void FUN_1416550a0(void* dst, void* src, int byteCount);
}

struct HavokAllocator {
    virtual void reserved() = 0;
    virtual void* allocate(int byteCount) = 0;
    virtual void deallocate(void* block, int byteCount) = 0;
};

struct HavokThreadContext {
    unsigned char reserved[0x58];
    HavokAllocator* heap;
};

struct ConstraintTreeNode;

struct hkQueue {
    const ConstraintTreeNode** storage;
    int capacity;
    int head;
    int tail;
    int count;

    void setCapacity(int n);
};

void hkQueue::setCapacity(int n)
{
    int newCapacity = n;
    if (capacity >= n)
        return;

    const int doubled = capacity * 2;
    if (doubled >= n)
        newCapacity = doubled;

    HavokThreadContext* context = static_cast<HavokThreadContext*>(TlsGetValue(DAT_145b02960));
    void* newStorage = context->heap->allocate(newCapacity * sizeof(ConstraintTreeNode*));

    if (newStorage)
    {
        if (storage)
        {
            if (count)
            {
                const int tailCount = tail;
                if (tailCount <= head)
                {
                    const int frontCount = capacity - head;
                    FUN_1416550a0(newStorage, storage + head, frontCount * sizeof(ConstraintTreeNode*));
                    FUN_1416550a0(static_cast<const ConstraintTreeNode**>(newStorage) + frontCount, storage, tailCount * sizeof(ConstraintTreeNode*));
                }
                else
                {
                    FUN_1416550a0(newStorage, storage + head, count * sizeof(ConstraintTreeNode*));
                }
            }
            head = 0;
            tail = count;
        }
    }

    const int oldCapacity = capacity;
    if (oldCapacity != 0)
    {
        void* oldStorage = storage;
        HavokThreadContext* contextForFree = static_cast<HavokThreadContext*>(TlsGetValue(DAT_145b02960));
        contextForFree->heap->deallocate(oldStorage, oldCapacity * sizeof(ConstraintTreeNode*));
    }

    storage = static_cast<const ConstraintTreeNode**>(newStorage);
    capacity = newCapacity;
}
}   // namespace f4m_1419c4c90
