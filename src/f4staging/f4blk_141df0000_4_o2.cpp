// src/f4staging/f4blk_141df0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4000
namespace f4m_141df4000 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned int u18;
};
extern void* DAT_142e842b8[];
void FUN_1414b01b0(void* apThis);

Object* FUN_141df4000(Object* apThis)
{
	apThis->pVtable = DAT_142e842b8;
	FUN_1414b01b0(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141df4000

// @f4 0x141df4030
namespace f4m_141df4030 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141df4030(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141df4030

// @f4 0x141df40b0
namespace f4m_141df40b0 {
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
void FUN_141df40b0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df40b0

// @f4 0x141df4100
namespace f4m_141df4100 {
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
void FUN_141df4100(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df4100

// @f4 0x141df4160
namespace f4m_141df4160 {
void FUN_141f785f0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAntiPinchConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAntiPinchConstraintSet(void* object, uint32_t flags) {
    FUN_141f785f0(object);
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
}   // namespace f4m_141df4160

// @f4 0x141df41c0
namespace f4m_141df41c0 {
void FUN_141f782c0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConstraintSet(void* object, uint32_t flags) {
    FUN_141f782c0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df41c0

// @f4 0x141df4220
namespace f4m_141df4220 {
// Havok memory allocator interface as the game links it (Havok 2014.1.0-r1).
// Only the members this array code needs; bufFree is the 4th dispatch slot.
class hkMemoryAllocator { // src: reasoned
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// One entry of the anti-pinch per-particle constraint data (4 bytes).
struct hclAntiPinchConstraintSet_Particle { // src: PDB 1.10.155
	unsigned int particleIndex;
};

// hkArrayBase<T> storage block as laid out in the executable.
struct hkArrayBaseParticleArray { // src: PDB 1.10.155
	hclAntiPinchConstraintSet_Particle* m_data;      // +0x00
	int m_size;                                      // +0x08
	int m_capacityAndFlags;                          // +0x0C
};

// hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::_clearAndDeallocate // src: PDB 1.10.155
void FUN_141df4220(hkArrayBaseParticleArray* array, hkMemoryAllocator* alloc)
{
	int capacityAndFlags = array->m_capacityAndFlags;
	array->m_size = 0;
	if (capacityAndFlags >= 0) {
		int numBytes = (capacityAndFlags & 0x3FFFFFFF) * 4;
		alloc->bufFree(array->m_data, numBytes);
		array->m_data = nullptr;
		array->m_capacityAndFlags = 0x80000000;
	} else {
		array->m_data = nullptr;
		array->m_capacityAndFlags = 0x80000000;
	}
}
}   // namespace f4m_141df4220

// @f4 0x141df4290
namespace f4m_141df4290 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df4290(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df4290

// @f4 0x141df4320
namespace f4m_141df4320 {
void FUN_1419e7d40(void* atom, void* data);

// When there is an atom and the count is non-zero, hands the atom and its data (+0x10) to FUN_1419e7d40.
void FUN_141df4320(char* atom, int count)
{
    if (atom && count) {
        FUN_1419e7d40(atom, *reinterpret_cast<void**>(atom + 0x10));
    }
}
}   // namespace f4m_141df4320

// @f4 0x141df4340
namespace f4m_141df4340 {
// Does nothing (an empty override or callback).
void FUN_141df4340()
{
}
}   // namespace f4m_141df4340

// @f4 0x141df4350
namespace f4m_141df4350 {
void FUN_1419e7d40(void* atom, void* data);

// When there is an atom and the count is not zero, passes the atom and its data pointer (+0x10) to FUN_1419e7d40.
void FUN_141df4350(char* atom, int count)
{
    if (atom && count) {
        FUN_1419e7d40(atom, *reinterpret_cast<void**>(atom + 0x10));
    }
}
}   // namespace f4m_141df4350

// @f4 0x141df4370
namespace f4m_141df4370 {
// Does nothing (an empty override or callback).
void FUN_141df4370()
{
}
}   // namespace f4m_141df4370

// @f4 0x141df4380
namespace f4m_141df4380 {
void* FUN_141df4380(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df4380

// @f4 0x141df4390
namespace f4m_141df4390 {
void* FUN_141df4390(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df4390

// @f4 0x141df43a0
namespace f4m_141df43a0 {
extern char DAT_146570b00;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141df43a0() const;
};

const void* BGSProcedureRangeExecState::FUN_141df43a0() const
{
    return &DAT_146570b00;
}
}   // namespace f4m_141df43a0

// @f4 0x141df43b0
namespace f4m_141df43b0 {
extern char DAT_146570ab0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141df43b0() const;
};

const void* BGSProcedureRangeExecState::FUN_141df43b0() const
{
    return &DAT_146570ab0;
}
}   // namespace f4m_141df43b0

// @f4 0x141df43c0
namespace f4m_141df43c0 {
// Does nothing (an empty override or callback).
void FUN_141df43c0()
{
}
}   // namespace f4m_141df43c0

// @f4 0x141df4410
namespace f4m_141df4410 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df4410(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df4410

// @f4 0x141df4480
namespace f4m_141df4480 {
// The default constructor of hclBendLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (3).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4480 {
    NameString_141df4480() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4480   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet();
    virtual ~hclBendLinkConstraintSet();
};

hclBendLinkConstraintSet::hclBendLinkConstraintSet()
{
    type = 3;
}
}   // namespace f4m_141df4480

// @f4 0x141df44c0
namespace f4m_141df44c0 {
// The engine's dynamic array storage, the layout Havok's containers use: a block
// pointer, an element count, and a word holding the capacity in its low 30 bits
// and two flags on top.  src: reasoned name (project symbol hkArrayStorage)
struct hkArrayStorage {
    void* data;                // +0x00
    int32_t size;              // +0x08
    int32_t capacityAndFlags;  // +0x0C

    void RemoveAll();
};

// The allocator interface the array releases its block through.
// src: RTTI (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void* blockRealloc(void* block, int32_t oldNumBytes, int32_t newNumBytes);
    virtual void blockAllocBatch(void** blocks, int32_t numBlocks, int32_t numBytes);
    virtual void blockFree(void* block, int32_t numBytes);
};

// The process-wide heap allocator, the object at this address.
// src: RTTI (hkContainerHeapAllocator::Allocator vtable)
class hkContainerHeapAllocatorAllocator : public hkMemoryAllocator {
};

extern hkContainerHeapAllocatorAllocator DAT_14382a4d0;

// Drops every element and releases the block the array owns.  The top flag bit
// marks storage the array did not allocate, which it only forgets.
// src: reasoned name (Havok hkArray removeAll)
void hkArrayStorage::RemoveAll()
{
    size = 0;
    hkMemoryAllocator& allocator = DAT_14382a4d0;
    if (capacityAndFlags >= 0)
        allocator.blockFree(data, (capacityAndFlags & 0x3FFFFFFF) * 20);
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace f4m_141df44c0

// @f4 0x141df4530
namespace f4m_141df4530 {
extern "C" void FUN_141f782c0(void* self);
extern "C" uint8_t DAT_14382a4d0[];

struct FUN_141df4530_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" void FUN_141df4530(FUN_141df4530_Struct* self)
{
    uint32_t flags = self->unk2c;
    self->unk28 = 0;
    if ((int32_t)flags >= 0) {
        void* data = self->unk20;
        uint32_t count = flags & 0x3FFFFFFF;
        void* vtable = *(void**)DAT_14382a4d0;
        uint32_t size = (count + count * 4) << 2;
        typedef void (*FUN_VTABLE_FREE)(void*, void*, uint32_t);
        FUN_VTABLE_FREE func = (FUN_VTABLE_FREE)(*(void**)((uint8_t*)vtable + 0x20));
        func(DAT_14382a4d0, data, size);
    }
    self->unk20 = nullptr;
    self->unk2c = 0x80000000;
    FUN_141f782c0(self);
}
}   // namespace f4m_141df4530

// @f4 0x141df45a0
namespace f4m_141df45a0 {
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
void FUN_141df45a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df45a0

// @f4 0x141df45f0
namespace f4m_141df45f0 {
// Reference: saved FNV hkawaveletcompressedanimationclass.cpp ClearAndNotify; own task0851 allocator/TLS helper. Target stride20, prefix20, base141f782c0 and fallbacksize30.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator DAT_14382a4d0;
struct Entry {unsigned a,b,c,d,e;};
struct Array {Entry* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*sizeof(Entry));data=0;capacity=0x80000000;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void slot1();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
struct Owner {void* vtable;unsigned short field8,size;unsigned fieldc;
void* field10;
void* field18;
Array array;void FUN_141f782c0();Owner* FUN_141df45f0(unsigned);};
Owner* Owner::FUN_141df45f0(unsigned flags){array.Clear(&DAT_14382a4d0);FUN_141f782c0();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141df45f0

// @f4 0x141df4690
namespace f4m_141df4690 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_141df4690(MemoryInterface& memory);
};
void Buffer::FUN_141df4690(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*20);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141df4690

// @f4 0x141df46f0
namespace f4m_141df46f0 {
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

void FUN_141df46f0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df46f0

// @f4 0x141df4790
namespace f4m_141df4790 {
// Does nothing (an empty override or callback).
void FUN_141df4790()
{
}
}   // namespace f4m_141df4790

// @f4 0x141df47a0
namespace f4m_141df47a0 {
// Does nothing (an empty override or callback).
void FUN_141df47a0()
{
}
}   // namespace f4m_141df47a0

// @f4 0x141df47f0
namespace f4m_141df47f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df47f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df47f0

// @f4 0x141df4800
namespace f4m_141df4800 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e84b88[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df4800 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141df4800()
{
    ConstraintSet141df4800 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e84b88;
}
}   // namespace f4m_141df4800

// @f4 0x141df4890
namespace f4m_141df4890 {
// The default constructor of hclBendLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (14).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4890 {
    NameString_141df4890() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4890   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    hclBendLinkConstraintSetMx();
    virtual ~hclBendLinkConstraintSetMx();
};

hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx()
{
    type = 14;
}
}   // namespace f4m_141df4890

// @f4 0x141df48d0
namespace f4m_141df48d0 {
struct _141df48d0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141df48d0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141df48d0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141df48d0_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0x1c0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141df48d0

// @f4 0x141df4940
namespace f4m_141df4940 {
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

void FUN_141df4940(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 28);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df4940

// @f4 0x141df49c0
namespace f4m_141df49c0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;ArrayStorage first;ArrayStorage second;void FUN_141f782c0();void FUN_141df49c0();};void Object::FUN_141df49c0(){second.release(28);first.release(448);FUN_141f782c0();}
}   // namespace f4m_141df49c0

// @f4 0x141df4a70
namespace f4m_141df4a70 {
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
void FUN_141df4a70(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df4a70

// @f4 0x141df4ac0
namespace f4m_141df4ac0 {
void FUN_141df49c0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBendLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBendLinkConstraintSetMx(void* object, uint32_t flags) {
    FUN_141df49c0(object);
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
}   // namespace f4m_141df4ac0

// @f4 0x141df4b20
namespace f4m_141df4b20 {
// Allocator interface; only the buffer free (slot 4) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// 0x1C0-byte array element.
struct LargeElement
{
    uint8_t bytes[0x1c0];
};

// Array whose capacity word keeps flag bits at the top; bit 31 means the storage is not owned.
struct LargeElementArray
{
    LargeElement* data;
    int size;                  // 0x08
    int capacityAndFlags;      // 0x0c

    void FUN_141df4b20(hkMemoryAllocator& allocator);
};

// Empties the array and frees owned storage, leaving it with no buffer.
void LargeElementArray::FUN_141df4b20(hkMemoryAllocator& allocator)
{
    size = 0;
    if (capacityAndFlags >= 0)
        allocator.bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(LargeElement));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df4b20

// @f4 0x141df4b80
namespace f4m_141df4b80 {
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
class hclBendLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Single {
        uint8_t data[0x1C];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBendLinkConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBendLinkConstraintSetMx::Single)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df4b80

// @f4 0x141df4c00
namespace f4m_141df4c00 {
struct _141df4c00_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141df4c00_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141df4c00_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141df4c00_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0x1c0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141df4c00

// @f4 0x141df4c70
namespace f4m_141df4c70 {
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

void FUN_141df4c70(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 28);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df4c70

// @f4 0x141df4d10
namespace f4m_141df4d10 {
// Does nothing (an empty override or callback).
void FUN_141df4d10()
{
}
}   // namespace f4m_141df4d10

// @f4 0x141df4d60
namespace f4m_141df4d60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df4d60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df4d60

// @f4 0x141df4d70
namespace f4m_141df4d70 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e84f08[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df4d70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141df4d70()
{
    ConstraintSet141df4d70 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e84f08;
}
}   // namespace f4m_141df4d70

// @f4 0x141df4dd0
namespace f4m_141df4dd0 {
// The default constructor of hclBendStiffnessConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4dd0 {
    NameString_141df4dd0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4dd0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSet : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSet();
    virtual ~hclBendStiffnessConstraintSet();
};

hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet()
{
    type = 4;
}
}   // namespace f4m_141df4dd0

// @f4 0x141df4e10
namespace f4m_141df4e10 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141df4e10(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df4e10

// @f4 0x141df4e80
namespace f4m_141df4e80 {
// One element of the Havok array (0x20 bytes).  src: reasoned name
struct HavokElement {
    char pad00[0x20];
};

// A Havok dynamic array: data, element count and the packed
// capacity-and-flags word.  src: reasoned name
struct HavokArray {
    HavokElement* data;    // +0x00
    int32_t size;          // +0x08
    int32_t capacityAndFlags;  // +0x0c
};

// The memory system's virtual interface; slot 4 releases a block.
// src: reasoned name
struct MemorySystemVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*deallocate)(void* self, void* block, uint32_t bytes);  // +0x20
};

// The global memory system.  src: reasoned name
struct MemorySystem {
    MemorySystemVtable* vtable;
};

extern "C" char DAT_14382a4d0[];

// Continues the base class destruction.  src: reasoned name
extern "C" void FUN_141f782c0(void* self);

// An object holding the array at +0x20.  src: reasoned name
struct ArrayOwner {
    char pad00[0x20];
    HavokArray array;  // +0x20
};

// Releases the array's block and resets it to the empty state, then destroys
// the base object.  src: reasoned name
void ReleaseArray(ArrayOwner* self)
{
    self->array.size = 0;

    if (self->array.capacityAndFlags >= 0) {
        int32_t capacity = self->array.capacityAndFlags & 0x3fffffff;
        ((MemorySystem*)DAT_14382a4d0)->vtable->deallocate(
            DAT_14382a4d0, self->array.data,
            (uint32_t)(capacity * sizeof(HavokElement)));
    }

    self->array.data = NULL;
    self->array.capacityAndFlags = (int32_t)0x80000000;
    FUN_141f782c0(self);
}
}   // namespace f4m_141df4e80

// @f4 0x141df4ef0
namespace f4m_141df4ef0 {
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
void FUN_141df4ef0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df4ef0

// @f4 0x141df4f40
namespace f4m_141df4f40 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void* field30;void FUN_141f782c0();Owner* FUN_141df4f40(unsigned);};Owner* Owner::FUN_141df4f40(unsigned flags){array.release(32);FUN_141f782c0();if(flags&1){unsigned bytes=size==0xffff?0x38:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141df4f40

// @f4 0x141df4fe0
namespace f4m_141df4fe0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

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
    void FUN_141df4fe0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141df4fe0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df4fe0
