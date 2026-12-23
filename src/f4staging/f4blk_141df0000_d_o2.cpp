// src/f4staging/f4blk_141df0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141dfd060
namespace f4m_141dfd060 {
// The default constructor of hclObjectSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfd060 {
    NameString_141dfd060() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfd060   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformOperator();
    virtual ~hclObjectSpaceMeshMeshDeformOperator();
};

hclObjectSpaceMeshMeshDeformOperator::hclObjectSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace f4m_141dfd060

// @f4 0x141dfd0a0
namespace f4m_141dfd0a0 {
// The default constructor of hclObjectSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (31).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfd0a0 {
    NameString_141dfd0a0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfd0a0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNOperator();
};

hclObjectSpaceMeshMeshDeformPNOperator::hclObjectSpaceMeshMeshDeformPNOperator()
{
    type = 31;
}
}   // namespace f4m_141dfd0a0

// @f4 0x141dfd0e0
namespace f4m_141dfd0e0 {
struct _141dfd0e0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141dfd0e0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfd0e0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfd0e0_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0xe0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfd0e0

// @f4 0x141dfd150
namespace f4m_141dfd150 {
// Empties a Havok array of 256-byte elements and gives its buffer back to the container heap allocator (unless the
// buffer is not owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct Element256
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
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
	uint64_t unkD0;  // D0
	uint64_t unkD8;  // D8
	uint64_t unkE0;  // E0
	uint64_t unkE8;  // E8
	uint64_t unkF0;  // F0
	uint64_t unkF8;  // F8
};

struct Element256Array
{
	void FUN_141dfd150();

	Element256* data;           // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void Element256Array::FUN_141dfd150()
{
	size = 0;
	if (capacityAndFlags >= 0)
	{
		hkMemoryAllocator* allocator = &DAT_14382a4d0;
		allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(Element256)));
	}
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd150

// @f4 0x141dfd1b0
namespace f4m_141dfd1b0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfd1b0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd1b0

// @f4 0x141dfd210
namespace f4m_141dfd210 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dfd210(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfd210

// @f4 0x141dfd270
namespace f4m_141dfd270 {
struct _141dfd270_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141dfd270_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfd270_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfd270_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0xb0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfd270

// @f4 0x141dfd2e0
namespace f4m_141dfd2e0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfd2e0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd2e0

// @f4 0x141dfd3a0
namespace f4m_141dfd3a0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;extern void* DAT_142c4a7c0[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void FUN_1414b01c0();};struct Object{Array a,b,c,d,e;void FUN_141dfd3a0();};void Object::FUN_141dfd3a0(){e.Clear(1);d.Clear(64);c.Clear(128);b.Clear(176);a.Clear(224);}
}   // namespace f4m_141dfd3a0

// @f4 0x141dfd4e0
namespace f4m_141dfd4e0 {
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
void FUN_141dfd4e0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfd4e0

// @f4 0x141dfd530
namespace f4m_141dfd530 {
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
void FUN_141dfd530(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfd530

// @f4 0x141dfd580
namespace f4m_141dfd580 {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* (*allocateBlock)(HavokAllocator* allocator, int32_t size);
    void* (*allocateBuffer)(HavokAllocator* allocator, int32_t& size);
    void (*freeBlock)(HavokAllocator* allocator, void* block, int32_t size);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

struct HavokMemoryRouter
{
    HavokAllocator* allocatorSlots[11];
    HavokAllocator* heap;
};

struct MeshDeformOperator
{
    void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
};

extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void FUN_141f88430(MeshDeformOperator* object);

MeshDeformOperator* FUN_141dfd580(MeshDeformOperator* object, uint32_t flags)
{
    FUN_141f88430(object);
    if (flags & 1)
    {
        const uint16_t storedSize = object->allocationSize;
        int32_t size = 0xa8;
        if (storedSize != uint16_t(-1))
        {
            size = storedSize;
        }
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(DAT_145b02960));
        HavokAllocator* allocator = router->heap;
        allocator->dispatch->freeBlock(allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfd580

// @f4 0x141dfd5e0
namespace f4m_141dfd5e0 {
void FUN_141eb8830(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNOperator(void* object, uint32_t flags) {
    FUN_141eb8830(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 200 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfd5e0

// @f4 0x141dfd640
namespace f4m_141dfd640 {
struct BlockAllocator
{
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void Free(void* block, uint32_t bytes);
    virtual void* Resize(void* block, uint32_t oldBytes, uint32_t newBytes);
    virtual void FreeBuffer(void* block, uint32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    uint32_t length;
    int32_t capacityAndFlags;

    void FUN_141dfd640(BlockAllocator* allocator);
};

void ArrayStorage::FUN_141dfd640(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    length = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(entries, (static_cast<uint32_t>(capacity) & 0x3fffffffu) * 0xe0u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfd640

// @f4 0x141dfd6a0
namespace f4m_141dfd6a0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfd6a0(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd6a0

// @f4 0x141dfd700
namespace f4m_141dfd700 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfd700(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd700

// @f4 0x141dfd760
namespace f4m_141dfd760 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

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
    void FUN_141dfd760(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141dfd760(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dfd760

// @f4 0x141dfd7c0
namespace f4m_141dfd7c0 {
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

// class key unknown (no RTTI)
class hclObjectSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct ThreeBlendEntryBlock {
        uint8_t data[0xB0];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclObjectSpaceDeformer::ThreeBlendEntryBlock)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfd7c0

// @f4 0x141dfd820
namespace f4m_141dfd820 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfd820(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd820

// @f4 0x141dfd8e0
namespace f4m_141dfd8e0 {
struct _141dfd8e0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141dfd8e0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfd8e0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfd8e0_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0xe0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfd8e0

// @f4 0x141dfd950
namespace f4m_141dfd950 {
// Storage of a dynamic array: element pointer, element count, and capacity with flag bits in the top two bits.
// src: reasoned from the layout
struct BSTArrayStorage {
    void* data;
    uint32_t count;
    uint32_t capacityAndFlags;
};

// Global heap manager that owns the engine's allocation blocks. Only the fifth table entry is used here.
class BSHeapManager {
public:
    virtual ~BSHeapManager();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* block, uint32_t size);
    virtual void Reserved3();
    virtual void Release(void* block, uint32_t sizeKey);
};

extern void* DAT_14382a4d0;

// Empties the array and releases its block unless the top capacity bit is set.
void FUN_141dfd950(BSTArrayStorage* array)
{
    array->count = 0;
    if (!(array->capacityAndFlags & 0x80000000)) {
        uint32_t capacity = array->capacityAndFlags;
        reinterpret_cast<BSHeapManager*>(&DAT_14382a4d0)->Release(array->data, (capacity & 0x3fffffff) * 256u);
    }
    array->data = nullptr;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd950

// @f4 0x141dfd9b0
namespace f4m_141dfd9b0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfd9b0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd9b0

// @f4 0x141dfda10
namespace f4m_141dfda10 {
struct EntryAllocator
{
    virtual void ReserveSlot();
    virtual void CommitSlot();
    virtual void AllocateBlock();
    virtual void ResizeBlock();
    virtual void FreeBlock(void* block, uint32_t bytes);
};

extern EntryAllocator DAT_14382a4d0;

struct EntryBuffer
{
    void* entries;
    uint32_t count;
    int32_t capacityFlags;

    void FUN_141dfda10();
};

inline void FreeEntries(void* entries, uint32_t bytes)
{
    EntryAllocator* allocator = &DAT_14382a4d0;
    allocator->FreeBlock(entries, bytes);
}

void EntryBuffer::FUN_141dfda10()
{
    const int32_t flags = capacityFlags;
    count = 0;
    if (flags >= 0)
    {
        FreeEntries(entries, (flags & 0x3fffffff) * 64);
    }
    entries = 0;
    capacityFlags = INT32_MIN;
}
}   // namespace f4m_141dfda10

// @f4 0x141dfda70
namespace f4m_141dfda70 {
struct _141dfda70_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141dfda70_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfda70_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfda70_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0xb0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfda70

// @f4 0x141dfdae0
namespace f4m_141dfdae0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfdae0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdae0

// @f4 0x141dfdbf0
namespace f4m_141dfdbf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfdbf0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfdbf0

// @f4 0x141dfdc90
namespace f4m_141dfdc90 {
// The default constructor of hclObjectSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (33).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfdc90 {
    NameString_141dfdc90() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfdc90   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

hclObjectSpaceMeshMeshDeformPNTBOperator::hclObjectSpaceMeshMeshDeformPNTBOperator()
{
    type = 33;
}
}   // namespace f4m_141dfdc90

// @f4 0x141dfdcd0
namespace f4m_141dfdcd0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfdcd0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdcd0

// @f4 0x141dfdd30
namespace f4m_141dfdd30 {
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void bufFree(void* memory, int32_t numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// The container heap allocator.  src: modding community (hkContainerHeapAllocator::s_alloc)
inline hkMemoryAllocator& ContainerAllocator() { return DAT_14382a4d0; }

struct Block1K {
    uint8_t bytes[0x400];
};

// A Havok-style array.  src: modding community (hkArray)
struct Block1KArray {
    Block1K* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not owned.
void FUN_141dfdd30(Block1KArray* array) {
    array->size = 0;
    if ((array->capacityAndFlags & 0x80000000) == 0) {
        ContainerAllocator().bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Block1K)));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdd30

// @f4 0x141dfddc0
namespace f4m_141dfddc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct Block;

// Per-thread handler of blocks.
class BlockHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Handle(Block* block, uint32_t tag);
};

// Thread-local context: handler at 0x58.
struct ThreadContext
{
    uint8_t unk00[0x58];
    BlockHandler* handler;  // 0x58
};

// A block with an optional 16-bit tag at 0x0a (0xffff = none).
struct Block
{
    uint8_t unk00[0x0a];
    uint16_t tag;  // 0x0a
};

// Passes the block to this thread's handler, using its own tag when it has one.
void FUN_141dfddc0(Block* block, uint64_t tag)
{
    if (block->tag != 0xffff)
        tag = block->tag;
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(DAT_145b02960));
    context->handler->Handle(block, static_cast<uint32_t>(tag));
}
}   // namespace f4m_141dfddc0

// @f4 0x141dfde10
namespace f4m_141dfde10 {
void FUN_141eba7a0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    FUN_141eba7a0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 200 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfde10

// @f4 0x141dfde70
namespace f4m_141dfde70 {
// Memory allocator interface; slot 4 frees a buffer of a given size.
class BufferAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void FreeBuffer(void* buffer, int size);
};

// A 0x200-byte element.
struct LargeElement
{
    uint8_t data[0x200];
};

// Dynamic array; bit 31 of the capacity word marks storage it does not own.
struct LargeElementArray
{
    LargeElement* data;
    int size;              // 0x08
    int capacityAndFlags;  // 0x0c

    void FUN_141dfde70(BufferAllocator* allocator);
};

// Empties the array and releases its storage when owned, leaving it with no buffer.
void LargeElementArray::FUN_141dfde70(BufferAllocator* allocator)
{
    size = 0;
    if ((capacityAndFlags & 0x80000000) == 0)
        allocator->FreeBuffer(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(LargeElement));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfde70

// @f4 0x141dfded0
namespace f4m_141dfded0 {
class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct Element_141dfded0
{
    char bytes[1024];
};

struct hkArray_141dfded0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_141dfded0(hkDataAllocator& alloc);

    Element_141dfded0* m_data;          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void hkArray_141dfded0::FUN_141dfded0(hkDataAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element_141dfded0));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfded0

// @f4 0x141dfdf50
namespace f4m_141dfdf50 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfdf50(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdf50

// @f4 0x141dfdfb0
namespace f4m_141dfdfb0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct Elem_141dfdfb0 { char data[1024]; };

struct Arr_141dfdfb0
{
    Elem_141dfdfb0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141dfdfb0();
};

void Arr_141dfdfb0::FUN_141dfdfb0()
{
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Elem_141dfdfb0));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdfb0
