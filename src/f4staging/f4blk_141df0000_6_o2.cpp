// src/f4staging/f4blk_141df0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df6000
namespace f4m_141df6000 {
// The default constructor of hclBoneSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6000 {
    NameString_141df6000() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6000   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformOperator();
    virtual ~hclBoneSpaceMeshMeshDeformOperator();
};

hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace f4m_141df6000

// @f4 0x141df6040
namespace f4m_141df6040 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (27).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6040 {
    NameString_141df6040() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6040   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator()
{
    type = 27;
}
}   // namespace f4m_141df6040

// @f4 0x141df6080
namespace f4m_141df6080 {
struct ShapeAllocator
{
    virtual ~ShapeAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Free(void* memory, uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern ShapeAllocator DAT_14382a4d0;

inline ShapeAllocator* ShapeHeap()
{
    return &DAT_14382a4d0;
}

struct ShapeArray
{
    void* storage;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_141df6080();
};

void ShapeArray::FUN_141df6080()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        ShapeHeap()->FreeBuffer(storage, (capacityAndFlags & 0x3fffffff) * 48u);
    }
    storage = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df6080

// @f4 0x141df60e0
namespace f4m_141df60e0 {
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

void FUN_141df60e0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df60e0

// @f4 0x141df6140
namespace f4m_141df6140 {
class FUN_141df6140_Allocator;

class FUN_141df6140_Allocator {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Free(void* block, uint32_t size);
};

struct FUN_141df6140_Buffer {
    void* data;
    uint32_t used;
    int32_t capacity;
};

extern char DAT_14382a4d0;

// Releases the buffer's storage when it is heap-owned and resets it to the empty state.
void FUN_141df6140(FUN_141df6140_Buffer* buffer)
{
    buffer->used = 0;
    if (buffer->capacity >= 0) {
        ((FUN_141df6140_Allocator*)&DAT_14382a4d0)->Free(buffer->data, (buffer->capacity & 0x3fffffff) * 512);
    }
    buffer->data = 0;
    buffer->capacity = 0x80000000;
}
}   // namespace f4m_141df6140

// @f4 0x141df61a0
namespace f4m_141df61a0 {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// Single bone-space blend entry; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct OneBlendEntryBlock
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct OneBlendEntryBlockArray
{
	OneBlendEntryBlock* m_data;   // 0x00
	int m_size;                   // 0x08
	int m_capacityAndFlags;       // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator DAT_14382a4d0;

// Empties the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,
// hkContainerHeapAllocator>::~hkArray
void FUN_141df61a0(OneBlendEntryBlockArray* array)
{
	hkMemoryAllocator& allocator = DAT_14382a4d0;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace f4m_141df61a0

// @f4 0x141df6200
namespace f4m_141df6200 {
struct Allocator {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, int32_t bytes);
};

extern Allocator DAT_14382a4d0;

struct ArrayEntry;

struct EntryArray {
    ArrayEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_141df6200();
};

void EntryArray::FUN_141df6200()
{
    const int32_t entrySize = 48;
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0) {
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Free(entries, (capacity & 0x3fffffff) * entrySize);
    }
    entries = nullptr;
    capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141df6200

// @f4 0x141df6260
namespace f4m_141df6260 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator DAT_14382a4d0;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void FUN_141df6260();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &DAT_14382a4d0;
    allocator->Release(buffer, bytes);
}

void ScratchArray::FUN_141df6260()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 48u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df6260

// @f4 0x141df6320
namespace f4m_141df6320 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;extern void* DAT_142c4a7c0[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void FUN_1414b01c0();};struct Object{Array a,b,c,d,e;void FUN_141df6320();};void Object::FUN_141df6320(){e.Clear(1);d.Clear(64);c.Clear(48);b.Clear(48);a.Clear(48);}
}   // namespace f4m_141df6320

// @f4 0x141df6460
namespace f4m_141df6460 {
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
void FUN_141df6460(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df6460

// @f4 0x141df64b0
namespace f4m_141df64b0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned DAT_145b02960;

// src: PDB 1.10.155
struct Alloc_141df64b0
{
    virtual ~Alloc_141df64b0();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155
struct Router_141df64b0
{
    Alloc_141df64b0* m_allocators[12];
};

// hclBoneSpaceMeshMeshDeformPNOperator::operator delete  // src: PDB 1.10.155
void FUN_141df64b0(unsigned short* p, unsigned __int64 nbytes)
{
    unsigned short count = p[5];
    unsigned __int64 size = nbytes;
    if (count != 0xFFFF)
        size = count;

    Router_141df64b0* router = (Router_141df64b0*)TlsGetValue(DAT_145b02960);
    router->m_allocators[11]->blockFree(p, (unsigned int)size);
}
}   // namespace f4m_141df64b0

// @f4 0x141df6500
namespace f4m_141df6500 {
void FUN_141f7ef90(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformOperator(void* object, uint32_t flags) {
    FUN_141f7ef90(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 152 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df6500

// @f4 0x141df6560
namespace f4m_141df6560 {
void FUN_141eb4cc0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNOperator(void* object, uint32_t flags) {
    FUN_141eb4cc0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df6560

// @f4 0x141df65c0
namespace f4m_141df65c0 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_141df65c0(MemoryInterface& memory);
};
void Buffer::FUN_141df65c0(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141df65c0

// @f4 0x141df6610
namespace f4m_141df6610 {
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
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPN {
        uint8_t data[0x180];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPN)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df6610

// @f4 0x141df6660
namespace f4m_141df6660 {
struct BlockAllocator {
    virtual void AllocateBlock();
    virtual void AllocateBlocks();
    virtual void GetAllocatedSize();
    virtual void ResizeBlock();
    virtual void FreeBlock(void* entries, uint32_t bytes);
};

struct BlockArray {
    void* entries;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_141df6660(BlockAllocator* allocator);
};

void BlockArray::FUN_141df6660(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        allocator->FreeBlock(entries, (capacity & 0x3fffffff) * 512u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df6660

// @f4 0x141df66c0
namespace f4m_141df66c0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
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
    void FUN_141df66c0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141df66c0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df66c0

// @f4 0x141df6720
namespace f4m_141df6720 {
struct Element { unsigned int values[12]; };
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
    void FUN_141df6720(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::FUN_141df6720(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df6720

// @f4 0x141df6770
namespace f4m_141df6770 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_141df6770(MemoryInterface& memory);
};
void Buffer::FUN_141df6770(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141df6770

// @f4 0x141df6820
namespace f4m_141df6820 {
// Havok memory allocator; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void bufFree(void* memory, int sizeInBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// A 0x30-byte array element.
struct ArrayItem
{
    uint8_t itemData[0x30];
};

// hkArray: data, size, capacity with the "do not deallocate" flag in bit 31.
struct ItemArray
{
    ArrayItem* data;
    int size;                 // 0x08
    int capacityAndFlags;     // 0x0c

    void FUN_141df6820();
};

// clearAndDeallocate: empties the array and frees its buffer unless it does not own it.
void ItemArray::FUN_141df6820()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(ArrayItem)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6820

// @f4 0x141df6880
namespace f4m_141df6880 {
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

void FUN_141df6880(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6880

// @f4 0x141df68e0
namespace f4m_141df68e0 {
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

void FUN_141df68e0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df68e0

// @f4 0x141df6940
namespace f4m_141df6940 {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// Single bone-space blend entry; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct OneBlendEntryBlock
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct OneBlendEntryBlockArray
{
	OneBlendEntryBlock* m_data;   // 0x00
	int m_size;                   // 0x08
	int m_capacityAndFlags;       // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator DAT_14382a4d0;

// Empties the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,
// hkContainerHeapAllocator>::clearAndDeallocate
void FUN_141df6940(OneBlendEntryBlockArray* array)
{
	hkMemoryAllocator& allocator = DAT_14382a4d0;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace f4m_141df6940

// @f4 0x141df69a0
namespace f4m_141df69a0 {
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

void FUN_141df69a0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df69a0

// @f4 0x141df6a00
namespace f4m_141df6a00 {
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

void FUN_141df6a00(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6a00

// @f4 0x141df6ad0
namespace f4m_141df6ad0 {
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e85de8[];

struct OperatorSettings;
OperatorSettings* FUN_1414b01b0(OperatorSettings* settings);

struct ClothOperator
{
    const void* const* dispatch;
    uint64_t referenceState;

    struct
    {
        uint64_t bindingState;
        uint32_t vertexFormat;
    } settings;
};

void FUN_141df6ad0(ClothOperator* storage)
{
    if (storage)
    {
        storage->dispatch = DAT_142e858f8;
        FUN_1414b01b0(reinterpret_cast<OperatorSettings*>(&storage->settings));
        storage->dispatch = DAT_142e85de8;
        storage->settings.vertexFormat = 0x1d;
    }
}
}   // namespace f4m_141df6ad0

// @f4 0x141df6b10
namespace f4m_141df6b10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df6b10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df6b10

// @f4 0x141df6bb0
namespace f4m_141df6bb0 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (29).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6bb0 {
    NameString_141df6bb0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6bb0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
};

hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator()
{
    type = 29;
}
}   // namespace f4m_141df6bb0

// @f4 0x141df6bf0
namespace f4m_141df6bf0 {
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

void FUN_141df6bf0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6bf0

// @f4 0x141df6c50
namespace f4m_141df6c50 {
typedef void (*BufFreeFn_141df6c50)(void* self, void* p, int numBytes);
struct HeapAllocator_141df6c50 { BufFreeFn_141df6c50* vtable; };
extern HeapAllocator_141df6c50 DAT_14382a4d0;
struct hkArray1024_141df6c50 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024_141df6c50::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) DAT_14382a4d0.vtable[4](&DAT_14382a4d0, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace f4m_141df6c50

// @f4 0x141df6ce0
namespace f4m_141df6ce0 {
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
void FUN_141df6ce0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df6ce0

// @f4 0x141df6d30
namespace f4m_141df6d30 {
void FUN_141eb69f0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    FUN_141eb69f0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df6d30

// @f4 0x141df6d90
namespace f4m_141df6d90 {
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
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPNTB {
        uint8_t data[0x280];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPNTB)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df6d90

// @f4 0x141df6de0
namespace f4m_141df6de0 {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element
{
    unsigned char unknown000[0x400];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_141df6de0(MemoryAllocator& allocator);

    Element* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_141df6de0(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
    {
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace f4m_141df6de0

// @f4 0x141df6e60
namespace f4m_141df6e60 {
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

void FUN_141df6e60(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6e60

// @f4 0x141df6ec0
namespace f4m_141df6ec0 {
typedef void (*BufFreeFn_141df6ec0)(void* self, void* p, int numBytes);
struct HeapAllocator_141df6ec0 { BufFreeFn_141df6ec0* vtable; };
extern HeapAllocator_141df6ec0 DAT_14382a4d0;
struct hkArray1024_141df6ec0 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024_141df6ec0::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) DAT_14382a4d0.vtable[4](&DAT_14382a4d0, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace f4m_141df6ec0

// @f4 0x141df6f90
namespace f4m_141df6f90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df6f90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df6f90
