// src/f4staging/f4blk_141ed0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141ed2130
namespace f4m_141ed2130 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void FUN_1414b0180(void*, void*);

void* FUN_141ed2130(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace f4m_141ed2130

// @f4 0x141ed21b0
namespace f4m_141ed21b0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141ed21b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ed21b0();
};

hkRefPtr_141ed21b0::~hkRefPtr_141ed21b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141ed21b0

// @f4 0x141ed2210
namespace f4m_141ed2210 {
class hkbNode : public hkReferencedObject
{
public:
    virtual ~hkbNode();

    hkUint64 unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class hkbModifier : public hkbNode
{
};

class hkbExpressionDataArray : public hkReferencedObject
{
};

class hkbCompiledExpressionSet : public hkReferencedObject
{
};

class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData
    {
        hkInt8 m_assignmentVariableIndex;
        hkInt8 m_assignmentEventIndex;
    };

    void FUN_141ed2210();

    hkRefPtr<hkbExpressionDataArray> m_expressions;
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;
};

// src: PC_PDB_2019 0x141ed2210 (virtual hkbEvaluateExpressionModifier::~hkbEvaluateExpressionModifier, as its teardown)
void hkbEvaluateExpressionModifier::FUN_141ed2210()
{
    m_internalExpressionsData.clearAndDeallocate();
    m_compiledExpressionSet.~hkRefPtr<hkbCompiledExpressionSet>();
    m_expressions.~hkRefPtr<hkbExpressionDataArray>();
    this->hkbNode::~hkbNode();
}
}   // namespace f4m_141ed2210

// @f4 0x141ed22f0
namespace f4m_141ed22f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed22f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed22f0

// @f4 0x141ed2320
namespace f4m_141ed2320 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed2320(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed2320

// @f4 0x141ed2350
namespace f4m_141ed2350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141ed2350(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed2350

// @f4 0x141ed2530
namespace f4m_141ed2530 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void FUN_1414b0210(void*, void*);

void* FUN_141ed2530(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0210(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace f4m_141ed2530

// @f4 0x141ed25e0
namespace f4m_141ed25e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ed2210(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ed25e0(hkObj* self, uint32_t flags) {
    FUN_141ed2210(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed25e0

// @f4 0x141ed2640
namespace f4m_141ed2640 {
struct HashSlot_141ed2640
{
    uint32_t value;
};

struct HashTable_141ed2640
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141ed2640* slot, void* key, HashTable_141ed2640* table, int capacity, int mode);

HashSlot_141ed2640* FUN_141ed2640(HashTable_141ed2640* table, HashSlot_141ed2640* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ed2640

// @f4 0x141ed2690
namespace f4m_141ed2690 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot* FUN_141ed2690(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ed2690

// @f4 0x141ed26e0
namespace f4m_141ed26e0 {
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
    void _setSize(hkMemoryAllocator& alloc, int n);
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
class hkbEvaluateExpressionModifier { public: struct InternalExpressionData { uint8_t a, b; }; };
typedef hkbEvaluateExpressionModifier::InternalExpressionData IED;

// src: PC_PDB_2019 0x141ed26e0
template <>
void hkArrayBase<IED>::_setSize(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        hkArrayUtil::_reserve(alloc, this, cc, sizeof(IED));
    }
    m_size = n;
}
}   // namespace f4m_141ed26e0

// @f4 0x141ed2740
namespace f4m_141ed2740 {
// Copies n expression entries from one Havok array buffer to another, element by element.

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0210
    hkStringPtr& operator=(const hkStringPtr& other);

    const char* m_stringAndFlag;
};

// src: PC_PDB_2019 (class name); field names: Havok SDK
struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 (class name)
template <typename T>
class hkArrayBase {
public:
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ed2740
template <typename T>
void hkArrayBase<T>::copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

template class hkArrayBase<hkbExpressionData>;
}   // namespace f4m_141ed2740

// @f4 0x141ed2960
namespace f4m_141ed2960 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_141ed2960 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141ed2960
template <>
void hkRefPtr<Obj_141ed2960>::setAndDontIncrementRefCount(Obj_141ed2960* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ed2960

// @f4 0x141ed29d0
namespace f4m_141ed29d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141ed29d0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141ed29d0 {
    uint8_t unk00[2];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ed29d0
template <>
void hkArray<Elem_141ed29d0, Alloc_141ed29d0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ed29d0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ed29d0)));
    }
    m_size = n;
}
}   // namespace f4m_141ed29d0

// @f4 0x141ed2ad0
namespace f4m_141ed2ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    unsigned char m80; // +0x80
    uint8_t pad81[0x3];
    int m84; // +0x84
    int m88; // +0x88
    unsigned char m8c; // +0x8c
    uint8_t pad8d[0x3];
    void* m90; // +0x90
    unsigned int m98; // +0x98
    uint8_t pad9c[0xc];
    void* ma8; // +0xa8
};


extern __m128 DAT_143828470;
extern __m128 DAT_143828650;
extern unsigned char DAT_142dcc548[];
extern unsigned char DAT_142e9e778[];
void FUN_1418bb520(void*, int);

void* FUN_141ed2ad0(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x5d);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142e9e778;
    (&apArg1->m58)[0] = 0;
    apArg1->m60 = DAT_143828470;
    (&apArg1->m70)[0] = DAT_143828650;
    apArg1->m80 = 0;
    (&apArg1->m84)[0] = 0;
    apArg1->m88 = 0x3f800000;
    apArg1->m8c = 0;
    (&apArg1->m90)[0] = DAT_142dcc548;
    apArg1->m98 = 0xffff0001;
    apArg1->ma8 = 0;
    return apArg1;
}
}   // namespace f4m_141ed2ad0

// @f4 0x141ed2b60
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ed2b60 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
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
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Whether Havok copies a type as plain memory.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        copyFromArray(a, typename hkIsPodType<T>::type());
        return *this;
    }
    // Plain elements: a new buffer when the old one is too small, then a plain copy.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsPod)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
    }
    // Elements with their own copy code: assign the overlap, construct the rest.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsClass)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkLocalFrame;
class hkbCharacter;
// A handle to a point on a character or in the world.  src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbHandle() {}
    hkLocalFrame* m_frame;       // +10
    hkRefPtr<hkReferencedObject> m_rigidBody;  // +18  name and type src: reasoned
    hkbCharacter* m_character;   // +20
    short m_animationBoneIndex;  // +28
};

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};

// Computes the position and rotation of a handle.  src: PC_PDB_2019 (class name, field names and types of 0x141ed2b60)
class hkbEvaluateHandleModifier : public hkbModifier {
public:
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT = 0, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY = 1 };

    // src: PC_PDB_2019 0x141ed2b60
    hkbEvaluateHandleModifier(const hkbEvaluateHandleModifier& mod);

    hkRefPtr<hkbHandle> m_handle;               // +58
    hkVector4f m_handlePositionOut;             // +60
    hkQuaternionf m_handleRotationOut;          // +70
    hkBool m_isValidOut;                        // +80
    float m_extrapolationTimeStep;              // +84
    float m_handleChangeSpeed;                  // +88
    hkEnum<HandleChangeMode, signed char> m_handleChangeMode;  // +8C
    hkbHandle m_oldHandle;                      // +90
    hkVector4f m_oldHandlePosition;             // +C0
    hkQuaternionf m_oldHandleRotation;          // +D0
    float m_timeSinceLastModify;                // +E0
    hkBool m_smoothlyChangingHandles;           // +E4
};

// src: PC_PDB_2019 0x141ed2b60
hkbEvaluateHandleModifier::hkbEvaluateHandleModifier(const hkbEvaluateHandleModifier& mod) :
    hkbModifier(mod), m_handlePositionOut(mod.m_handlePositionOut), m_handleRotationOut(mod.m_handleRotationOut),
    m_isValidOut(false), m_extrapolationTimeStep(mod.m_extrapolationTimeStep), m_handleChangeSpeed(mod.m_handleChangeSpeed),
    m_handleChangeMode(mod.m_handleChangeMode)
{
}
}   // namespace f4m_141ed2b60
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed2cf0
namespace f4m_141ed2cf0 {
extern const hkVector4f DAT_143828650;

class hkbContext;
class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject {
public:
  __forceinline void clear() {
    m_frame = 0;
    m_rigidBody = static_cast<hkReferencedObject *>(0);
    m_character = 0;
    m_animationBoneIndex = -1;
  }
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
};

class hkbEvaluateHandleModifier {
public:
  virtual void activate(const hkbContext &context);

private:
  char m_pad0[0x58];
  hkVector4f m_handlePositionOut;
  hkVector4f m_handleRotationOut;
  hkBool m_isValidOut;
  char m_pad1[0x90 - 0x81];
  hkbHandle m_oldHandle;
  char m_pad2[0xe0 - 0xc0];
  float m_timeSinceLastModify;
  hkBool m_smoothlyChangingHandles;
};

// src: PC_PDB_2019 0x141ed2cf0
void hkbEvaluateHandleModifier::activate(const hkbContext &context) {
  m_handlePositionOut.setZero();
  m_handleRotationOut = DAT_143828650;
  m_isValidOut = false;
  m_oldHandle.clear();
  m_smoothlyChangingHandles = false;
  m_timeSinceLastModify = 0.0f;
}
}   // namespace f4m_141ed2cf0

// @f4 0x141ed2da0
namespace f4m_141ed2da0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;

class hkbEvaluateHandleModifier
{
public:
    uint8_t unknown008[0xd8];
    float unknown0e0;
    virtual void update(const hkbContext& context, float seconds);
};

void FUN_141ed2da0(hkbEvaluateHandleModifier* object, const hkbContext& context, float seconds)
{
    object->unknown0e0 += seconds;
}
}   // namespace f4m_141ed2da0

// @f4 0x141ed2dc0
namespace f4m_141ed2dc0 {
// src: PC_PDB_2019 0x141ed2dc0

struct hkRefObj_141ed2dc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141ed2dc0 {
    uint8_t unk00[0x58];
    hkRefObj_141ed2dc0* m_pntr;
};

void target_141ed2dc0(hkbClipTrigger_141ed2dc0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141ed2dc0

// @f4 0x141ed2e30
namespace f4m_141ed2e30 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed2b60(uint64_t, uint64_t);

void FUN_141ed2e30(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  FUN_141ed2b60((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed2e30
