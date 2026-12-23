// src/f4staging/f4blk_141df0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <limits.h>
#include <new>

// @f4 0x141dfc020
namespace f4m_141dfc020 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfc020(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc020

// @f4 0x141dfc030
namespace f4m_141dfc030 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e88af8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfc030 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dfc030()
{
    ConstraintSet141dfc030 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e88af8;
}
}   // namespace f4m_141dfc030

// @f4 0x141dfc0a0
namespace f4m_141dfc0a0 {
// The default constructor of hclLocalRangeConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc0a0 {
    NameString_141dfc0a0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfc0a0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    hclLocalRangeConstraintSet();
    virtual ~hclLocalRangeConstraintSet();
};

hclLocalRangeConstraintSet::hclLocalRangeConstraintSet()
{
    type = 5;
}
}   // namespace f4m_141dfc0a0

// @f4 0x141dfc0e0
namespace f4m_141dfc0e0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dfc0e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141dfc0e0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141dfc0e0 {
    Item141dfc0e0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141dfc0e0();
};

// hkArray::clearAndDeallocate.
void HavokArray141dfc0e0::FUN_141dfc0e0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dfc0e0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141dfc0e0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141dfc0e0

// @f4 0x141dfc160
namespace f4m_141dfc160 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dfc160(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfc160

// @f4 0x141dfc1b0
namespace f4m_141dfc1b0 {
void FUN_141f85380(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclLocalRangeConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclLocalRangeConstraintSet(void* object, uint32_t flags) {
    FUN_141f85380(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfc1b0

// @f4 0x141dfc210
namespace f4m_141dfc210 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141dfc210(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141dfc210(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dfc210

// @f4 0x141dfc280
namespace f4m_141dfc280 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dfc280 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141dfc280 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141dfc280 {
    Item141dfc280* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141dfc280();
};

// hkArray::clearAndDeallocate.
void HavokArray141dfc280::FUN_141dfc280()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dfc280*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141dfc280)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141dfc280

// @f4 0x141dfc310
namespace f4m_141dfc310 {
// Does nothing (an empty override or callback).
void FUN_141dfc310()
{
}
}   // namespace f4m_141dfc310

// @f4 0x141dfc360
namespace f4m_141dfc360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfc360(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc360

// @f4 0x141dfc3d0
namespace f4m_141dfc3d0 {
// The default constructor of hclMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (16).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc3d0 {
    NameString_141dfc3d0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfc3d0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator();
    virtual ~hclMeshBoneDeformOperator();
};

hclMeshBoneDeformOperator::hclMeshBoneDeformOperator()
{
    type = 16;
}
}   // namespace f4m_141dfc3d0

// @f4 0x141dfc410
namespace f4m_141dfc410 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            DAT_14382a4d0.vtbl->bufFree(&DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// An 80-byte array element whose type is not identified yet.
struct hkArrayElement141dfc410 {
    char data[0x50];
};

// src: reasoned name (hkArray<T>::~hkArray for an 80-byte element: frees the buffer and resets the array)
void hkArray141dfc410_Destroy(hkArray<hkArrayElement141dfc410>* array)
{
    array->~hkArray();
}
}   // namespace f4m_141dfc410

// @f4 0x141dfc480
namespace f4m_141dfc480 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142e88d48[];extern void* DAT_142e858f8[];extern void* DAT_142c4a7c0[];
struct Subobject {unsigned long long unk00,unk08,unk10;void FUN_1414b01c0();};
struct Owner{void* vtable;unsigned long long unk08;Subobject sub;ArrayStorage first,second;void FUN_141dfc480();};
void Owner::FUN_141dfc480(){vtable=DAT_142e88d48;second.release(2);first.release(80);vtable=DAT_142e858f8;sub.FUN_1414b01c0();vtable=DAT_142c4a7c0;}
}   // namespace f4m_141dfc480

// @f4 0x141dfc540
namespace f4m_141dfc540 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dfc540(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfc540

// @f4 0x141dfc590
namespace f4m_141dfc590 {
void FUN_141dfc480(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclMeshBoneDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclMeshBoneDeformOperator(void* object, uint32_t flags) {
    FUN_141dfc480(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfc590

// @f4 0x141dfc5f0
namespace f4m_141dfc5f0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hclMeshBoneDeformOperator {
public:
    // class key unknown (no RTTI)
    struct TriangleBonePair {
        uint8_t data[0x50];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclMeshBoneDeformOperator::TriangleBonePair)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfc5f0

// @f4 0x141dfc650
namespace f4m_141dfc650 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            DAT_14382a4d0.vtbl->bufFree(&DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// An 80-byte array element whose type is not identified yet.
struct hkArrayElement141dfc650 {
    char data[0x50];
};

// src: reasoned name (hkArray<T>::~hkArray for an 80-byte element: frees the buffer and resets the array)
void hkArray141dfc650_Destroy(hkArray<hkArrayElement141dfc650>* array)
{
    array->~hkArray();
}
}   // namespace f4m_141dfc650

// @f4 0x141dfc6e0
namespace f4m_141dfc6e0 {
// Does nothing (an empty override or callback).
void FUN_141dfc6e0()
{
}
}   // namespace f4m_141dfc6e0

// @f4 0x141dfc730
namespace f4m_141dfc730 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfc730(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc730

// @f4 0x141dfc7b0
namespace f4m_141dfc7b0 {
// The default constructor of hclMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc7b0 {
    NameString_141dfc7b0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfc7b0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator();
    virtual ~hclMeshMeshDeformOperator();
};

hclMeshMeshDeformOperator::hclMeshMeshDeformOperator()
{
    type = 5;
}
}   // namespace f4m_141dfc7b0

// @f4 0x141dfc7f0
namespace f4m_141dfc7f0 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141dfc7f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141dfc7f0 DAT_14382a4d0;

inline ContainerAllocator_141dfc7f0& GetAllocator_141dfc7f0()
{
    return DAT_14382a4d0;
}

// A Havok-style array of 0x30-byte items: capacityAndFlags is negative when the storage is not owned.
struct Array_141dfc7f0
{
    void FUN_141dfc7f0();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Empties the array and frees its storage.
void Array_141dfc7f0::FUN_141dfc7f0()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_141dfc7f0().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 0x30);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfc7f0

// @f4 0x141dfc860
namespace f4m_141dfc860 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            DAT_14382a4d0.vtbl->bufFree(&DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr {
    const char* m_stringAndFlag;
};

void FUN_1414b01c0(hkStringPtr* string) throw();

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hclOperator : public hkReferencedObject
{
public:
    virtual ~hclOperator() { FUN_1414b01c0(&m_name); }

    hkStringPtr m_name;
    uint32_t m_operatorID;
};

struct hclMeshMeshDeformTriangleVertexWeights {
    char data[0x30];
};

class hclMeshMeshDeformOperator : public hclOperator
{
public:
    virtual ~hclMeshMeshDeformOperator() throw();

    hkArray<uint16_t> m_inputTrianglesSubset;
    hkArray<hclMeshMeshDeformTriangleVertexWeights> m_triangleVertexPairs;
    hkArray<uint16_t> m_triangleVertexStartForVertex;
};

// src: RTTI hclMeshMeshDeformOperator
hclMeshMeshDeformOperator::~hclMeshMeshDeformOperator() throw()
{
}
}   // namespace f4m_141dfc860

// @f4 0x141dfc960
namespace f4m_141dfc960 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dfc960(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfc960

// @f4 0x141dfc9b0
namespace f4m_141dfc9b0 {
void FUN_141dfc860(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclMeshMeshDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclMeshMeshDeformOperator(void* object, uint32_t flags) {
    FUN_141dfc860(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfc9b0

// @f4 0x141dfca10
namespace f4m_141dfca10 {
struct HavokAllocator;
struct HavokAllocatorDispatch
{
    void (*allocatorMethods[4])();
    void (*freeBlock)(HavokAllocator*, void* memory, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

struct HavokBuffer
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void FUN_141dfca10(HavokBuffer* buffer, HavokAllocator* allocator)
{
    buffer->size = 0;
    const int32_t capacityAndFlags = buffer->capacityAndFlags;
    if (capacityAndFlags >= 0)
    {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        allocator->dispatch->freeBlock(allocator, buffer->data, capacity * 0x30);
    }
    buffer->data = 0;
    buffer->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141dfca10

// @f4 0x141dfca70
namespace f4m_141dfca70 {
struct PhysicsBufferEntry
{
    float transform[3][4];
};

struct PhysicsBuffer
{
    PhysicsBufferEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct PhysicsAllocator;
struct PhysicsAllocatorDispatch
{
    void (*precedingMethods[4])();
    void (*FreeBlock)(PhysicsAllocator* allocator, void* allocation, int32_t byteCount);
};

struct PhysicsAllocator
{
    const PhysicsAllocatorDispatch* dispatch;
};

extern PhysicsAllocator DAT_14382a4d0;

void FUN_141dfca70(PhysicsBuffer* buffer)
{
    const int32_t capacityAndFlags = buffer->capacityAndFlags;
    buffer->count = 0;
    if (capacityAndFlags >= 0)
    {
        PhysicsAllocator* allocator = &DAT_14382a4d0;
        allocator->dispatch->FreeBlock(
            allocator, buffer->entries, (capacityAndFlags & 0x3fffffff) * sizeof(PhysicsBufferEntry));
    }
    buffer->entries = 0;
    buffer->capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141dfca70

// @f4 0x141dfcb00
namespace f4m_141dfcb00 {
// Does nothing (an empty override or callback).
void FUN_141dfcb00()
{
}
}   // namespace f4m_141dfcb00

// @f4 0x141dfcb50
namespace f4m_141dfcb50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfcb50(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfcb50

// @f4 0x141dfcb60
namespace f4m_141dfcb60 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e89188[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfcb60 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dfcb60()
{
    ConstraintSet141dfcb60 object;
    object.vftable = DAT_142e858f8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e89188;
}
}   // namespace f4m_141dfcb60

// @f4 0x141dfcbc0
namespace f4m_141dfcbc0 {
// The default constructor of hclMoveParticlesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (11).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfcbc0 {
    NameString_141dfcbc0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfcbc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMoveParticlesOperator : public hclOperator {
public:
    hclMoveParticlesOperator();
    virtual ~hclMoveParticlesOperator();
};

hclMoveParticlesOperator::hclMoveParticlesOperator()
{
    type = 11;
}
}   // namespace f4m_141dfcbc0

// @f4 0x141dfcc00
namespace f4m_141dfcc00 {
// src: Havok 2014.1.0 SDK
// The virtual slots of hkMemoryAllocator up to bufFree, in the SDK's declaration order.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok 2014.1.0 SDK
// The array header of hkArray: element storage, element count, and capacity with flag bits.
struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok 2014.1.0 SDK
const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

// Empties the array, frees its storage unless the array does not own it, then leaves it with no storage.
void FUN_141dfcc00(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 4;
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfcc00

// @f4 0x141dfcc70
namespace f4m_141dfcc70 {
// Havok's memory allocator interface.  src: RTTI; layout: Havok SDK
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// The allocator Havok containers use (hkContainerHeapAllocator::s_alloc).  src: Havok SDK
extern hkMemoryAllocator DAT_14382a4d0;

// Returns a container buffer to the container allocator.  src: Havok SDK (hkContainerHeapAllocator)
inline void FreeBuffer(void* p, int numBytes) throw()
{
    hkMemoryAllocator* allocator = &DAT_14382a4d0;
    allocator->bufFree(p, numBytes);
}

// A Havok dynamic array; capacity's top bit means the buffer is not owned.  src: Havok SDK
template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            FreeBuffer(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr;
void FUN_1414b01c0(hkStringPtr* string) throw();

// A string pointer whose low bit marks ownership.  src: Havok SDK
struct hkStringPtr {
    const char* m_stringAndFlag;
    ~hkStringPtr() throw() { FUN_1414b01c0(this); }
};

// src: RTTI; layout: Havok SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A cloth operator.  src: RTTI; layout: Havok SDK
class hclOperator : public hkBaseObject {
public:
    virtual ~hclOperator() throw() {}

    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    hkStringPtr m_name;
    uint32_t m_operatorID;
};

// src: RTTI
class hclMoveParticlesOperator : public hclOperator {
public:
    virtual ~hclMoveParticlesOperator() throw();

    hkArray<uint32_t> m_entries;
};

hclMoveParticlesOperator::~hclMoveParticlesOperator() throw()
{
}
}   // namespace f4m_141dfcc70

// @f4 0x141dfcd00
namespace f4m_141dfcd00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dfcd00(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfcd00

// @f4 0x141dfcd50
namespace f4m_141dfcd50 {
// Header Havok puts in front of every reference-counted allocation; the high half of
// m_memSizeAndRefCount remembers the block size.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The per-thread router; slot 11 is the heap allocator.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned DAT_145b02960;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

extern void FUN_141dfcc70(hkReferencedObject* p);

// hclMoveParticlesOperator scalar deleting destructor: destroys the object and, when the
// flags ask for it, returns its storage to the thread's heap allocator.
// src: RTTI hclMoveParticlesOperator
hkReferencedObject* FUN_141dfcd50(hkReferencedObject* p, int flags)
{
    FUN_141dfcc70(p);
    if (flags & 1)
    {
        unsigned int size = 56;
        if (p->m_memSizeAndFlags != (unsigned short)0xffff)
            size = p->m_memSizeAndFlags;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        router->m_heap->blockFree(p, (int)size);
    }
    return p;
}
}   // namespace f4m_141dfcd50

// @f4 0x141dfcdb0
namespace f4m_141dfcdb0 {
typedef float Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141dfcdb0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141dfcdb0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dfcdb0

// @f4 0x141dfce20
namespace f4m_141dfce20 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dfce20(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfce20

// @f4 0x141dfcea0
namespace f4m_141dfcea0 {
extern const void* DAT_142e858f8[];
extern const void* DAT_142e89308[];

struct OperatorName
{
    void* value;
};

void FUN_1414b01b0(OperatorName* name) throw();

struct ClothOperator
{
    const void* dispatch;
    int32_t references;
    uint32_t memoryFlags;
    OperatorName name;
    uint32_t deformFlags;

    ClothOperator() throw()
    {
        dispatch = DAT_142e858f8;
        FUN_1414b01b0(&name);
        dispatch = DAT_142e89308;
        deformFlags = 0x1f;
    }
};

void FUN_141dfcea0(void* storage)
{
    if (storage)
        new (storage) ClothOperator;
}
}   // namespace f4m_141dfcea0

// @f4 0x141dfcee0
namespace f4m_141dfcee0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfcee0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfcee0

// @f4 0x141dfcef0
namespace f4m_141dfcef0 {
// Havok class reflection: builds a throw-away instance in finish-loading mode on the stack and returns the
// vtable pointer it was given, so the registry can bind loaded objects to the class.

struct hkFinishLoadedObjectFlag
{
	hkFinishLoadedObjectFlag() :
		finishing(0)
	{
	}

	int32_t finishing;  // 00
};

struct hkStringPtr
{
	const char* stringAndFlag;  // 00
};

void FUN_1414b01b0(hkStringPtr* a_string, hkFinishLoadedObjectFlag a_flag);

class hclOperator
{
public:
	hclOperator(hkFinishLoadedObjectFlag a_flag)
	{
		FUN_1414b01b0(&name, a_flag);
	}

	virtual void getClassType();

	uint32_t memSizeAndFlags;  // 08
	hkStringPtr name;          // 10
	uint32_t operatorID;       // 18
	uint32_t type;             // 1C
};

class hclObjectSpaceMeshMeshDeformPNOperator : public hclOperator
{
public:
	hclObjectSpaceMeshMeshDeformPNOperator(hkFinishLoadedObjectFlag a_flag) :
		hclOperator(a_flag)
	{
	}

	virtual void getClassType();

	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
};

// src: Havok class reflection boilerplate (getVtable<class>), class from RTTI
const void* getVtablehclObjectSpaceMeshMeshDeformPNOperator()
{
	hkFinishLoadedObjectFlag flag;
	hclObjectSpaceMeshMeshDeformPNOperator instance(flag);
	return *reinterpret_cast<void**>(&instance);
}
}   // namespace f4m_141dfcef0
