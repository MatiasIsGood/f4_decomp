// src/f4staging/f4blk_141ab0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141ab8010
namespace f4m_141ab8010 {
struct HashSlot_141ab6830;
struct HashTable_141ab6830;

struct HashSlot_141ab8010
{
    uint32_t value;
};

struct HashTable_141ab8010
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ab6830*,void*,HashTable_141ab6830*,int,int);

HashSlot_141ab8010* FUN_141ab8010(HashTable_141ab8010* table, HashSlot_141ab8010* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        FUN_1414d7140((HashSlot_141ab6830*)slot, key, (HashTable_141ab6830*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_141ab8010

// @f4 0x141ab8060
namespace f4m_141ab8060 {
// src: placeholder name FUN_141ab8060 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141ab8060 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141ab8060(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141ab8060::FUN_141ab8060(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 64);
    return hkResult(0);
}
}   // namespace f4m_141ab8060

// @f4 0x141ab80b0
namespace f4m_141ab80b0 {
// src: placeholder name FUN_141ab80b0 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141ab80b0 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141ab80b0(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141ab80b0::FUN_141ab80b0(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141ab80b0

// @f4 0x141ab8100
namespace f4m_141ab8100 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ab8100 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ab8100
template <>
void hkArrayBase<Elem_141ab8100>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ab8100)));
    }
    m_size = n;
}
}   // namespace f4m_141ab8100

// @f4 0x141ab81b0
namespace f4m_141ab81b0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

struct hkMeshBoneIndexMapping
{
    hkArray<unsigned short, hkContainerHeapAllocator> m_mapping;
};

// src: PC_PDB_2019 0x141ab81b0
template <>
hkResult hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(hkMeshBoneIndexMapping));
    return HK_SUCCESS;
}
}   // namespace f4m_141ab81b0

// @f4 0x141ab8200
namespace f4m_141ab8200 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
class hkMatrix4f { public: hkVector4f m_col0; hkVector4f m_col1; hkVector4f m_col2; hkVector4f m_col3; };
// src: PC_PDB_2019 0x141ab8200
template <>
hkResult hkArray<hkMatrix4f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(hkMatrix4f));
    return HK_SUCCESS;
}
}   // namespace f4m_141ab8200

// @f4 0x141ab8250
namespace f4m_141ab8250 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkStringPtr { const char* m_string; };
// src: PC_PDB_2019 0x141ab8250
template <>
hkResult hkArray<hkStringPtr, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(hkStringPtr));
    return HK_SUCCESS;
}
}   // namespace f4m_141ab8250

// @f4 0x141ab82a0
namespace f4m_141ab82a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141ab82a0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141ab82a0 {
    uint8_t unk00[64];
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

// src: PC_PDB_2019 0x141ab82a0
template <>
void hkArray<Elem_141ab82a0, Alloc_141ab82a0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ab82a0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ab82a0)));
    }
    m_size = n;
}
}   // namespace f4m_141ab82a0

// @f4 0x141ab8400
namespace f4m_141ab8400 {
// FUN_141ab8400: 142 bytes.
// Real name (PC_PDB_2019): hkArrayBase<hkStringPtr>::setSizeUnchecked
// Declaration: void hkArrayBase<hkStringPtr>::setSizeUnchecked(int n)
// Decorated: ?setSizeUnchecked@?$hkArrayBase@VhkStringPtr@@@@QEAAXH@Z
// Original source file: Havok/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp
// Tag it: // src: PC_PDB_2019 0x141ab8400   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141ab8400` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`



class hkStringPtr
{
public:
    hkStringPtr() throw();
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

template <typename T>
class hkArrayBase
{
public:
    void setSizeUnchecked(int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ab8400
template <>
void hkArrayBase<hkStringPtr>::setSizeUnchecked(int n)
{
    hkStringPtr* d = m_data + n;
    for (int i = m_size - n - 1; i >= 0; --i)
        d[i].~hkStringPtr();
    int cur = m_size;
    int num = n - cur;
    hkStringPtr* p = m_data + cur;
    if (num > 0)
    {
        uint64_t i = (unsigned)num;
        do
        {
            new (p) hkStringPtr();
            ++p;
            --i;
        } while (i != 0);
    }
    m_size = n;
}
}   // namespace f4m_141ab8400

// @f4 0x141ab8490
namespace f4m_141ab8490 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_1414b0100(void*);

void* FUN_141ab8490(Object* apArg1)
{
    FUN_1414b0100(apArg1);
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141ab8490

// @f4 0x141ab84c0
namespace f4m_141ab84c0 {
void FUN_1414b01b0(void*);

void* FUN_141ab84c0(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141ab84c0

// @f4 0x141ab84f0
namespace f4m_141ab84f0 {
class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() : m_enum(HK_SUCCESS) {}
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}

    hkResultEnum m_enum;
};

class hkReferencedObject
{
public:
    int m_referenceCount; // 0x00
    int m_unknown04;      // 0x04
    void* m_unknown08;    // 0x08
};

class hkStringPtr
{
public:
    const char* cString() const { return (const char*)(m_stringAndFlag & ~(unsigned __int64)1); }
private:
    unsigned __int64 m_stringAndFlag;
};

struct hkxEnumItem
{
    int m_value;          // 0x00
    int m_unknown04;      // 0x04
    hkStringPtr m_name;   // 0x08
};

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;    // 0x00
    int m_size;   // 0x08
    int m_capacity; // 0x0c
};

class hkxEnum : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x141ab84f0
    hkResult getNameOfValue(int val, const char** name) const;
private:
    hkArray<hkxEnumItem, hkContainerHeapAllocator> m_items; // 0x10
};

hkResult hkxEnum::getNameOfValue(int val, const char** name) const
{
    for (int i = 0; i < m_items.m_size; ++i)
    {
        if (m_items.m_data[i].m_value == val)
        {
            *name = m_items.m_data[i].m_name.cString();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_141ab84f0

// @f4 0x141ab8560
namespace f4m_141ab8560 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkString
{
    int strCasecmp(const char* string1, const char* string2);
}

class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    operator const char*() const { return cString(); }

    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkxEnum : public hkReferencedObject
{
public:
    struct Item
    {
        int         m_value;
        hkStringPtr m_name;
    };

    hkResult getValueOfName(const char* name, int* val) const;

    hkArray<Item, hkContainerHeapAllocator> m_items;
};

// src: PC_PDB_2019 0x141ab8560
hkResult hkxEnum::getValueOfName(const char* name, int* val) const
{
    for (int i = 0; i < m_items.getSize(); i++)
    {
        if (hkString::strCasecmp(name, m_items[i].m_name) == 0)
        {
            *val = m_items[i].m_value;
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_141ab8560

// @f4 0x141ab8620
namespace f4m_141ab8620 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07268;

void FUN_141ab8620(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07268;
    }
}
}   // namespace f4m_141ab8620

// @f4 0x141ab8640
namespace f4m_141ab8640 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ab8640(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8640

// @f4 0x141ab8650
namespace f4m_141ab8650 {
extern unsigned char DAT_142e07268[];

void* FUN_141ab8650()
{
    return DAT_142e07268;
}
}   // namespace f4m_141ab8650

// @f4 0x141ab8660
namespace f4m_141ab8660 {
// src: PC_PDB_2019 0x141ab8660  hkArrayBase<hkBool>::hkArrayBase<hkBool>(hkFinishLoadedObjectFlag f)
struct FUN_141ab8660
{
    FUN_141ab8660();
};

FUN_141ab8660::FUN_141ab8660()
{
}
}   // namespace f4m_141ab8660

// @f4 0x141ab8670
namespace f4m_141ab8670 {
// src: PC_PDB_2019 0x141ab8670  hkArrayBase<hkBool>::hkArrayBase<hkBool>(hkFinishLoadedObjectFlag f)
struct FUN_141ab8670
{
    FUN_141ab8670();
};

FUN_141ab8670::FUN_141ab8670()
{
}
}   // namespace f4m_141ab8670

// @f4 0x141ab8680
namespace f4m_141ab8680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07268[];

Object* FUN_141ab8680(Object* apArg1)
{
    apArg1->m0 = DAT_142e07268;
    return apArg1;
}
}   // namespace f4m_141ab8680

// @f4 0x141ab8690
namespace f4m_141ab8690 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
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

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141ab8690(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ab8690

// @f4 0x141ab8730
namespace f4m_141ab8730 {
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

void FUN_141ab8730(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab8730

// @f4 0x141ab8780
namespace f4m_141ab8780 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    uint8_t m_stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxSparselyAnimatedBool : public hkReferencedObject
{
public:
    virtual ~hkxSparselyAnimatedBool();

    void* FUN_141ab8780(unsigned int flags);

    hkArray<bool> m_bools;
    hkArray<float> m_times;
};

// Scalar deleting destructor: destroy, then hand the block back to the thread's heap allocator.
void* hkxSparselyAnimatedBool::FUN_141ab8780(unsigned int flags)
{
    this->hkxSparselyAnimatedBool::~hkxSparselyAnimatedBool();
    if (flags & 1)
    {
        int size = sizeof(hkxSparselyAnimatedBool);
        if (m_memSize != 0xFFFF)
            size = m_memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141ab8780

// @f4 0x141ab87f0
namespace f4m_141ab87f0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07308;

void FUN_141ab87f0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07308;
    }
}
}   // namespace f4m_141ab87f0

// @f4 0x141ab8810
namespace f4m_141ab8810 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141ab8810(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8810

// @f4 0x141ab8820
namespace f4m_141ab8820 {
extern unsigned char DAT_142e07308[];

void* FUN_141ab8820()
{
    return DAT_142e07308;
}
}   // namespace f4m_141ab8820

// @f4 0x141ab8830
namespace f4m_141ab8830 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07308[];

Object* FUN_141ab8830(Object* apArg1)
{
    apArg1->m0 = DAT_142e07308;
    return apArg1;
}
}   // namespace f4m_141ab8830

// @f4 0x141ab8840
namespace f4m_141ab8840 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hkxSparselyAnimatedInt : public hkReferencedObject
{
public:
    virtual ~hkxSparselyAnimatedInt() throw();

    hkArray<int> m_ints;                // 0x10
    hkArray<float> m_times;             // 0x20
};

// src: PC_PDB_2019 0x141ab8840
hkxSparselyAnimatedInt::~hkxSparselyAnimatedInt() throw()
{
}
}   // namespace f4m_141ab8840

// @f4 0x141ab88f0
namespace f4m_141ab88f0 {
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

void FUN_141ab88f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab88f0

// @f4 0x141ab8940
namespace f4m_141ab8940 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ab8840(void* self);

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

hkObj* target_141ab8940(hkObj* self, uint32_t flags) {
    FUN_141ab8840(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ab8940

// @f4 0x141ab89d0
namespace f4m_141ab89d0 {
void FUN_1414b01b0(void* ptr);

void FUN_141ab89d0(void* object)
{
    if (object != 0)
        FUN_1414b01b0((uint8_t*)object + 8);
}
}   // namespace f4m_141ab89d0

// @f4 0x141ab89f0
namespace f4m_141ab89f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_141ab89f0(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
}
}   // namespace f4m_141ab89f0

// @f4 0x141ab8a00
namespace f4m_141ab8a00 {
extern uint8_t DAT_142e073e8;

void FUN_141ab8a00(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e073e8;
    }
}
}   // namespace f4m_141ab8a00

// @f4 0x141ab8a20
namespace f4m_141ab8a20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141ab8a20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a20

// @f4 0x141ab8a30
namespace f4m_141ab8a30 {
extern unsigned char DAT_142e073e8[];

void* FUN_141ab8a30()
{
    return DAT_142e073e8;
}
}   // namespace f4m_141ab8a30

// @f4 0x141ab8a40
namespace f4m_141ab8a40 {
extern uint8_t DAT_142e07410;

void FUN_141ab8a40(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07410;
    }
}
}   // namespace f4m_141ab8a40

// @f4 0x141ab8a60
namespace f4m_141ab8a60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141ab8a60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a60

// @f4 0x141ab8a70
namespace f4m_141ab8a70 {
extern unsigned char DAT_142e07410[];

void* FUN_141ab8a70()
{
    return DAT_142e07410;
}
}   // namespace f4m_141ab8a70

// @f4 0x141ab8a80
namespace f4m_141ab8a80 {
void FUN_1414b01c0(void* entry);

struct Entry_141ab8a80 {
    char unk00[0x10];
};

struct Table_141ab8a80 {
    uint64_t unk00;
    Entry_141ab8a80 entries[1];
};

void FUN_141ab8a80(Table_141ab8a80* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1414b01c0(&table->entries[index]);
    }
}
}   // namespace f4m_141ab8a80

// @f4 0x141ab8af0
namespace f4m_141ab8af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01b0(void*);

void* FUN_141ab8af0(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141ab8af0

// @f4 0x141ab8b30
namespace f4m_141ab8b30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkxEnum { public: struct Item { int m_value; hkStringPtr m_name; }; };
typedef hkxEnum::Item V4Info;

// src: PC_PDB_2019 0x141ab8b30
template <>
hkArray<V4Info, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace f4m_141ab8b30

// @f4 0x141ab8bd0
namespace f4m_141ab8bd0 {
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

struct hkRefPtr_141ab8bd0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ab8bd0();
};

hkRefPtr_141ab8bd0::~hkRefPtr_141ab8bd0() {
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
}   // namespace f4m_141ab8bd0

// @f4 0x141ab8ce0
namespace f4m_141ab8ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void FUN_141ab8840(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141ab8ce0(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        HkRemoveReference(apArg1->m30);
    }
    apArg1->m30 = 0;
    FUN_141ab8840(apArg1);
}
}   // namespace f4m_141ab8ce0

// @f4 0x141ab8d70
namespace f4m_141ab8d70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141ab8d70(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141ab8d70

// @f4 0x141ab8db0
namespace f4m_141ab8db0 {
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

void FUN_141ab8db0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab8db0

// @f4 0x141ab8e00
namespace f4m_141ab8e00 {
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

void FUN_141ab8e00(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab8e00

// @f4 0x141ab8e50
namespace f4m_141ab8e50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
void FUN_1414b01c0(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141ab8e50(Object* apArg1, int apArg2)
{
    FUN_1414b01c0(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace f4m_141ab8e50

// @f4 0x141ab8ea0
namespace f4m_141ab8ea0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void FUN_141ab8c40(hkReferencedObject* self);

void* FUN_141ab8ea0(hkReferencedObject* self, unsigned int flags)
{
    FUN_141ab8c40(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141ab8ea0

// @f4 0x141ab8f00
namespace f4m_141ab8f00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x2];
    unsigned short ma;
    uint8_t padc[0x24];
    void* m30;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

extern "C" void FUN_141ab8840(Object* a);

Object* FUN_141ab8f00(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        HkRemoveReference(apArg1->m30);
    }
    apArg1->m30 = 0;
    FUN_141ab8840(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value = 0x38;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        Object2* result = (Object2*)TlsGetValue(DAT_145b02960);
        result->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141ab8f00

// @f4 0x141ab8fb0
namespace f4m_141ab8fb0 {
// src: PC_PDB_2019 0x141ab8fb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

namespace hkxEnum
{
	struct Item
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
		};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ab8fb0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkxEnum::Item>;
}   // namespace f4m_141ab8fb0
