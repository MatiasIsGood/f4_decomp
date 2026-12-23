// src/f4staging/f4blk_141df0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df9050
namespace f4m_141df9050 {
extern void* DAT_142e86fe8[];
void FUN_1414b01b0(void* apThis);

void** FUN_141df9050(void** apThis)
{
	*apThis = DAT_142e86fe8;
	FUN_1414b01b0(apThis + 2);
	return apThis;
}
}   // namespace f4m_141df9050

// @f4 0x141df9080
namespace f4m_141df9080 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df9080(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9080

// @f4 0x141df90e0
namespace f4m_141df90e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df90e0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df90e0

// @f4 0x141df9140
namespace f4m_141df9140 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df9140(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9140

// @f4 0x141df91a0
namespace f4m_141df91a0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df91a0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df91a0

// @f4 0x141df9200
namespace f4m_141df9200 {
// hkContainerHeapAllocator::s_alloc — first field is the vtable pointer // src: reasoned
struct hkContainerHeapAllocator_s {
    void* vtable;
};

extern hkContainerHeapAllocator_s DAT_14382a4d0;

// hkArray<hclTransformSetDefinition const*,hkContainerHeapAllocator>::~hkArray // src: PDB 1.10.155
void FUN_141df9200(void* _this) {
    // hkArray layout: m_data (0x0), m_size (0x8), m_capacityAndFlags (0xC) // src: reasoned
    void** m_data = (void**)_this;
    int32_t* m_size = (int32_t*)((uint8_t*)_this + 8);
    int32_t* m_capacityAndFlags = (int32_t*)((uint8_t*)_this + 0xC);

    int32_t capacityAndFlags = *m_capacityAndFlags;
    *m_size = 0;

    if (capacityAndFlags >= 0) {
        void* data = *m_data;
        // bufFree via vtable[4] (offset 0x20), this=&DAT_14382a4d0 // src: reasoned
        void** vtable = (void**)DAT_14382a4d0.vtable;
        ((void(*)(void*, void*, int32_t))vtable[4])(&DAT_14382a4d0, data, (capacityAndFlags & 0x3FFFFFFF) * 8);
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    } else {
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_141df9200

// @f4 0x141df92c0
namespace f4m_141df92c0 {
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
void FUN_141df92c0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df92c0

// @f4 0x141df9310
namespace f4m_141df9310 {
void FUN_141e180f0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothData(void* object, uint32_t flags) {
    FUN_141e180f0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df9310

// @f4 0x141df9370
namespace f4m_141df9370 {
typedef void* Element;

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
    void FUN_141df9370(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141df9370(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df9370

// @f4 0x141df93d0
namespace f4m_141df93d0 {
typedef void* Element;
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
    void FUN_141df93d0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141df93d0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df93d0

// @f4 0x141df9430
namespace f4m_141df9430 {
typedef void* Element;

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
    void FUN_141df9430(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141df9430(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df9430

// @f4 0x141df9490
namespace f4m_141df9490 {
typedef void* Element;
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
    void FUN_141df9490(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141df9490(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df9490

// @f4 0x141df94f0
namespace f4m_141df94f0 {
// The heap interface the array frees its block through.
struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* block, size_t size, uint32_t alignment);
    virtual void Unknown18();
    virtual void Deallocate(void* block, uint32_t size);
};

// A dynamic array of pointers whose block comes from a caller-supplied heap. The top bit of the
// capacity word marks a block the array does not own.
struct HeapPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    int32_t capacity;   // 0C

    void FUN_141df94f0(MemoryHeap* heap);
};

// Empties the array and returns its block to the heap when the array owns it.
void HeapPointerArray::FUN_141df94f0(MemoryHeap* heap)
{
    size = 0;
    if (capacity >= 0) {
        heap->Deallocate(data, static_cast<uint32_t>(capacity & 0x3fffffff) * 8u);
    }
    data = 0;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141df94f0

// @f4 0x141df95a0
namespace f4m_141df95a0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df95a0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df95a0

// @f4 0x141df9600
namespace f4m_141df9600 {
// hkArray of 8-byte elements: clears the size and, when the storage is heap-allocated (capacity flag clear), frees
// it through the container heap allocator; leaves the array empty with the "don't free" flag set.

class hkContainerHeapAllocator
{
public:
	virtual void Unk00() = 0;
	virtual void Unk01() = 0;
	virtual void Unk02() = 0;
	virtual void Unk03() = 0;
	virtual void BufFree(void* a_ptr, int32_t a_numBytes) = 0;  // 0x20
};

extern uint64_t DAT_14382a4d0;

struct Element8
{
	uint64_t unk00;  // 00
};

struct hkArray8
{
	void FUN_141df9600();

	Element8* data;                 // 00
	int32_t size;                    // 08
	int32_t capacityAndFlags;        // 0C
};

void hkArray8::FUN_141df9600()
{
	size = 0;
	if (capacityAndFlags >= 0)
		reinterpret_cast<hkContainerHeapAllocator*>(&DAT_14382a4d0)->BufFree(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(Element8));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df9600

// @f4 0x141df9660
namespace f4m_141df9660 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df9660(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9660

// @f4 0x141df96c0
namespace f4m_141df96c0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df96c0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df96c0

// @f4 0x141df9720
namespace f4m_141df9720 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df9720(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9720

// @f4 0x141df9800
namespace f4m_141df9800 {
// Does nothing (an empty override or callback).
void FUN_141df9800()
{
}
}   // namespace f4m_141df9800

// @f4 0x141df9810
namespace f4m_141df9810 {
// Does nothing (an empty override or callback).
void FUN_141df9810()
{
}
}   // namespace f4m_141df9810

// @f4 0x141df9820
namespace f4m_141df9820 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141db22b0(void*);

void FUN_141df9820(Object* apArg1)
{
    FUN_141db22b0(&apArg1->m8);
}
}   // namespace f4m_141df9820

// @f4 0x141df9830
namespace f4m_141df9830 {
uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e871d8[];

void FUN_141df9830(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e871d8);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_141df9830

// @f4 0x141df9860
namespace f4m_141df9860 {
struct Object_141df9860
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141df9860();
};

// Calls virtual function 0 with 0.
void Object_141df9860::FUN_141df9860()
{
    Call(0);
}
}   // namespace f4m_141df9860

// @f4 0x141df9870
namespace f4m_141df9870 {
void FUN_1414b01b0(void* object, int value);

class hclClothState
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x08];
    uint8_t unknown010[0x50];
};

const void* FUN_141df9870()
{
    hclClothState state;
    FUN_1414b01b0(state.unknown010, 0);
    return *(const void**)&state;
}
}   // namespace f4m_141df9870

// @f4 0x141df98b0
namespace f4m_141df98b0 {
// src: modding community (hkMemoryAllocator: blockFree in slot 4)
class hkMemoryAllocator_141df98b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void BlockFree(void* block, int32_t bytes); // slot 4
};

extern hkMemoryAllocator_141df98b0 DAT_14382a4d0; // the heap allocator

// The heap allocator (through a reference, so calls stay virtual).
inline hkMemoryAllocator_141df98b0& GetHeapAllocator_141df98b0() { return DAT_14382a4d0; }

// src: reasoned (a 72-byte element)
struct Element_141df98b0
{
    uint8_t data[0x48];
};

void FUN_141db2150(Element_141df98b0* element); // destroys an element

// src: modding community (hkArray: data, size, capacity and flags)
struct hkArray_141df98b0
{
    Element_141df98b0* data;             // 0x00
    int32_t            size;             // 0x08
    int32_t            capacityAndFlags; // 0x0C
    uint64_t           unk10[2];
};

// src: reasoned
struct Owner_141df98b0
{
    void FUN_141df98b0(int32_t count);

    uint8_t           unk00[0x10];
    hkArray_141df98b0 arrays[1]; // 0x10
};

// Destroys the first count arrays, last first: their elements (last first), then their storage.
void Owner_141df98b0::FUN_141df98b0(int32_t count)
{
    int32_t last = count - 1;
    int64_t i = last;
    if (last >= 0)
    {
        hkArray_141df98b0* a = &arrays[i];
        do
        {
            Element_141df98b0* data = a->data;
            for (int32_t j = a->size - 1; j >= 0; --j)
            {
                FUN_141db2150(&data[j]);
            }
            a->size = 0;
            if (a->capacityAndFlags >= 0)
            {
                GetHeapAllocator_141df98b0().BlockFree(a->data, (a->capacityAndFlags & 0x3FFFFFFF) * sizeof(Element_141df98b0));
            }
            a->data = NULL;
            a->capacityAndFlags = 0x80000000;
            --a;
        } while (--i >= 0);
    }
}
}   // namespace f4m_141df98b0

// @f4 0x141df99e0
namespace f4m_141df99e0 {
extern void* DAT_142e871d8[];
void FUN_1414b01b0(void* apThis);

void** FUN_141df99e0(void** apThis)
{
	*apThis = DAT_142e871d8;
	FUN_1414b01b0(apThis + 2);
	return apThis;
}
}   // namespace f4m_141df99e0

// @f4 0x141df9a20
namespace f4m_141df9a20 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df9a20(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df9a20

// @f4 0x141df9a80
namespace f4m_141df9a80 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141df9a80
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141df9a80 DAT_14382a4d0;

inline ContainerAllocator_141df9a80& GetAllocator_141df9a80()
{
    return DAT_14382a4d0;
}

// A 0x48-byte item with a destructor.
struct Item_141df9a80
{
    ~Item_141df9a80() { FUN_141db2150(); }
    void FUN_141db2150(); // destructor

    uint8_t unk00[0x48];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
template <class T>
struct Array_141df9a80
{
    void ClearAndDeallocate()
    {
        T* items = data;
        for (int32_t i = size - 1; i >= 0; --i)
        {
            items[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0)
        {
            GetAllocator_141df9a80().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        }
        data = NULL;
        capacityAndFlags = 0x80000000;
    }

    T*      data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

struct Entry_141df9a80
{
    ~Entry_141df9a80() { items.ClearAndDeallocate(); }

    uint64_t                        unk00;
    uint64_t                        unk08;
    Array_141df9a80<Item_141df9a80> items; // 0x10
};

struct Table_141df9a80
{
    void FUN_141df9a80();

    Array_141df9a80<Entry_141df9a80> entries; // 0x00
};

// Destroys every entry and frees the storage.
void Table_141df9a80::FUN_141df9a80()
{
    Entry_141df9a80* items = entries.data;
    for (int32_t i = entries.size - 1; i >= 0; --i)
    {
        items[i].~Entry_141df9a80();
    }
    entries.size = 0;
    if (entries.capacityAndFlags >= 0)
    {
        GetAllocator_141df9a80().Free(entries.data, (entries.capacityAndFlags & 0x3FFFFFFF) * sizeof(Entry_141df9a80));
    }
    entries.data = NULL;
    entries.capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df9a80

// @f4 0x141df9bb0
namespace f4m_141df9bb0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;extern void* DAT_142e871d8[];extern void* DAT_142c4a7c0[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void FUN_141db2150();~Element72(){FUN_141db2150();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Element32{void* p0;void* p8;Array<Element72> nested;~Element32(){nested.Clear();}};
struct Element16{void* p0;void* p8;};struct Part{void* p;void FUN_1414b01c0();};struct Object{void* vtable;void* p8;Part part;Array<int> a;Array<Element16> b;Array<Element32> c;Array<int> d;void FUN_141df9bb0();};
void Object::FUN_141df9bb0(){vtable=DAT_142e871d8;d.Clear();Element32* start=c.data;for(int i=c.count-1;i>=0;--i)start[i].~Element32();c.count=0;if(c.capacity>=0)DAT_14382a4d0.Free(c.data,(c.capacity&0x3fffffff)*sizeof(Element32));c.data=0;c.capacity=0x80000000u;b.Clear();a.Clear();part.FUN_1414b01c0();vtable=DAT_142c4a7c0;}
}   // namespace f4m_141df9bb0

// @f4 0x141df9da0
namespace f4m_141df9da0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141df9da0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141df9da0

// @f4 0x141df9de0
namespace f4m_141df9de0 {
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
void FUN_141df9de0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df9de0

// @f4 0x141df9e80
namespace f4m_141df9e80 {
void FUN_141df9bb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothState; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothState(void* object, uint32_t flags) {
    FUN_141df9bb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 88 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df9e80

// @f4 0x141df9ee0
namespace f4m_141df9ee0 {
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
    void FUN_141df9ee0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141df9ee0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df9ee0

// @f4 0x141df9f40
namespace f4m_141df9f40 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;extern void* DAT_142e871d8[];extern void* DAT_142c4a7c0[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void FUN_141db2150();~Element72(){FUN_141db2150();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Element32{void* p0;void* p8;Array<Element72> nested;~Element32(){nested.Clear();}};
struct Object{Element32* data;int count,capacity;void FUN_141df9f40(Heap*);};
void Object::FUN_141df9f40(Heap*heap){Element32*start=data;for(int i=count-1;i>=0;--i)start[i].~Element32();count=0;if(capacity>=0)heap->Free(data,(capacity&0x3fffffff)*sizeof(Element32));data=0;capacity=0x80000000u;}
}   // namespace f4m_141df9f40
