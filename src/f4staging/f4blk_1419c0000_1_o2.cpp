// src/f4staging/f4blk_1419c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x1419c1030
namespace f4m_1419c1030 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419c0b10(void* self);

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

hkObj* target_1419c1030(hkObj* self, uint32_t flags) {
    FUN_1419c0b10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419c1030

// @f4 0x1419c1140
namespace f4m_1419c1140 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, int INVALID, class D>
struct hkHandle
{
    T m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    unsigned int m_constraintId;                // 0x00
    char pad04[0x38 - 4];
};

class hknpConstraintManager
{
public:
    char pad00[8];
    hknpConstraint* m_constraints;              // 0x08
    int m_constraintsSize;                      // 0x10
    char pad14[0x30 - 0x14];
};

class hknpWorld
{
public:
    bool isConstraintValid(hknpConstraintId constraintId) const;

    char pad00[0x120];
    hknpConstraintManager m_constraintManager;  // 0x120
    char pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1419c1140
bool hknpWorld::isConstraintValid(hknpConstraintId constraintId) const
{
    ReadAccessGuard guard(m_threadSafetyCheck);
    bool valid;
    if (constraintId.m_value != 0x7fffffff && constraintId.m_value < (unsigned)m_constraintManager.m_constraintsSize && m_constraintManager.m_constraints[constraintId.m_value].m_constraintId != 0x7fffffff)
        valid = true;
    else
        valid = false;
    return valid;
}
}   // namespace f4m_1419c1140

// @f4 0x1419c1230
namespace f4m_1419c1230 {
typedef uint64_t code_t(...);
typedef void * __restrict LPVOID;

extern int DAT_145b02960;
extern int64_t PTR_FUN_142de9d30;
extern uint64_t PTR_FUN_142de9d60;
extern uint64_t PTR_PTR_14382a4d0;
extern "C" __declspec(dllimport) uint64_t TlsGetValue(...);
void FUN_1414d7140(uint64_t, uint64_t, uint64_t, int, uint32_t) throw();
int64_t FUN_141736e60(int64_t a1);
void FUN_141a75490(int64_t * __restrict a1, uint64_t) throw();
uint64_t *
FUN_141a76ad0(uint64_t * __restrict a1,uint64_t a2,uint64_t a3,uint8_t a4);

uint64_t * FUN_1419c1230(uint64_t *a1,int64_t a2)
{
  uint64_t l2;
  uint32_t i4;
  uint64_t u3;
  int i1;
  int i5;
  int64_t l7;
  uint64_t *pu9;
  uint32_t u6;
  LPVOID pv8;
  uint8_t h8 [8];
  
  *a1 = (uint64_t)(&PTR_FUN_142de9d30);
  *(uint32_t *)(1 + a1) = 0xffff0001;
  l2 = *(int64_t *)(0x18 + a2);
  l7 = FUN_141736e60(a2);
  u3 = *(uint64_t *)(0x18 + l7);
  pv8 = (LPVOID)(TlsGetValue(DAT_145b02960));
  pu9 = (uint64_t *) (**(code_t **)(**(int64_t **)(0x58 + (int64_t)pv8) + 8)) (*(uint64_t **)(0x58 + (int64_t)pv8),0xe0u);
  if (!((uint64_t *)0x0 == pu9)) {
    FUN_141a76ad0(pu9,l2,u3,0);
    *pu9 = (uint64_t)(&PTR_FUN_142de9d60);
  } else {
    pu9 = (uint64_t *)0x0;
  }
  a1[2] = (int64_t)(pu9);
  i1 = *(int *)(*(int64_t *)(l2 + 0x40) + 0x30);
  u6 = *(uint32_t *)(0xcc + (int64_t)pu9) & 0x3fffffff;
  if ((int)u6 < i1) {
    i5 = u6 * 2;
    i4 = i1;
    if (i1 < i5) {
      i4 = i5;
    }
    FUN_1414d7140((uint64_t)(h8),(uint64_t)(&PTR_PTR_14382a4d0),(int64_t)(0x18 + pu9),i4,0x40);
  }
  *(int32_t *)(pu9 + 25) = i1;
  auto t1 = *(2 + a1);
  *(uint64_t *)(0xb8 + (t1)) = *(pu9 + 0x18);
  FUN_141a75490((int64_t *)(0x50 + a1[2]),pu9[0x18]);
  return a1;
}
}   // namespace f4m_1419c1230

// @f4 0x1419c1340
namespace f4m_1419c1340 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de9d30[];

void* FUN_1419c1340(Object* apArg1)
{
    apArg1->m0 = DAT_142de9d30;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419c1340

// @f4 0x1419c17d0
namespace f4m_1419c17d0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142de9d60[];
void FUN_141a76ad0(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* FUN_1419c17d0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_141a76ad0(apThis, auiArg1, auiArg2, 0);
	apThis->pVtable = DAT_142de9d60;
	return apThis;
}
}   // namespace f4m_1419c17d0

// @f4 0x1419c1800
namespace f4m_1419c1800 {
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

void FUN_1419c1800(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419c1800

// @f4 0x1419c1860
namespace f4m_1419c1860 {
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
void FUN_1419c1860(ValueBuffer* buffer)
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
}   // namespace f4m_1419c1860

// @f4 0x1419c18c0
namespace f4m_1419c18c0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1419c18c0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1419c18c0

// @f4 0x1419c1960
namespace f4m_1419c1960 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct ArrayOwner{unsigned char base[0x40];ArrayStorage first;unsigned char middle[0x70];ArrayStorage second,third;void FUN_141a74ba0();void FUN_1419c1960();};
void ArrayOwner::FUN_1419c1960(){third.release(4);second.release(64);first.release(48);FUN_141a74ba0();}
}   // namespace f4m_1419c1960

// @f4 0x1419c1a50
namespace f4m_1419c1a50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Handler_1419c1a50
{
    virtual void Unknown00();
    virtual void Handle(uint32_t value);   // 0x08
};

struct ThreadData_1419c1a50
{
    char pad00[0x58];
    Handler_1419c1a50* handler;   // 0x58
};

extern unsigned long DAT_145b02960;

// Passes the value to the handler held in this thread's data slot.
void FUN_1419c1a50(uint64_t value)
{
    ThreadData_1419c1a50* data = (ThreadData_1419c1a50*)TlsGetValue(DAT_145b02960);
    data->handler->Handle((uint32_t)value);
}
}   // namespace f4m_1419c1a50

// @f4 0x1419c1a80
namespace f4m_1419c1a80 {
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
void FUN_1419c1a80(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1419c1a80

// @f4 0x1419c1ad0
namespace f4m_1419c1ad0 {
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
void FUN_1419c1ad0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1419c1ad0

// @f4 0x1419c1b30
namespace f4m_1419c1b30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* memory, uint32_t size);
};

// Per-thread state; the allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* allocator;  // 0x58
};

// keyframe hierarchy controller whose allocation size is recorded at 0x0a (0xffff means the default 0xe0 bytes).
struct KeyFrameController
{
    void* vtable;
    uint16_t unknown08;
    uint16_t allocSize;  // 0x0a

    KeyFrameController* FUN_1419c1b30(uint32_t flags);
};

void FUN_1419c1960(KeyFrameController* controller);

// Deleting destructor: destroys the controller and returns it to the thread's allocator.
KeyFrameController* KeyFrameController::FUN_1419c1b30(uint32_t flags)
{
    FUN_1419c1960(this);
    if (flags & 1)
    {
        uint32_t size = allocSize == 0xFFFF ? 0xe0 : allocSize;
        ThreadState* state = static_cast<ThreadState*>(TlsGetValue(DAT_145b02960));
        state->allocator->Free(this, size);
    }
    return this;
}
}   // namespace f4m_1419c1b30

// @f4 0x1419c1b90
namespace f4m_1419c1b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419c1340(void* self);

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

hkObj* target_1419c1b90(hkObj* self, uint32_t flags) {
    FUN_1419c1340(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419c1b90

// @f4 0x1419c1bf0
namespace f4m_1419c1bf0 {
// src: PC_PDB_2019 0x1419c1bf0

struct hkMemoryAllocator_1419c1bf0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1419c1bf0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1419c1bf0(hkArrayBase_1419c1bf0* self, hkMemoryAllocator_1419c1bf0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1419c1bf0

// @f4 0x1419c1c40
namespace f4m_1419c1c40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419c1c40)

struct hkMemoryAllocator_1419c1c40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419c1c40 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_1419c1c40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419c1c40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419c1c40<Elem_1419c1c40>;
}   // namespace f4m_1419c1c40

// @f4 0x1419c1ca0
namespace f4m_1419c1ca0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419c1ca0)

struct hkMemoryAllocator_1419c1ca0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419c1ca0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_1419c1ca0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419c1ca0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419c1ca0<Elem_1419c1ca0>;
}   // namespace f4m_1419c1ca0

// @f4 0x1419c1d00
namespace f4m_1419c1d00 {
class hkMemoryAllocator;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArrayBase
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: reasoned name
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hknpRagdollKeyFrameHierarchyUtility
{
public:
    // src: reasoned name
    struct ControlData
    {
        ControlData()
            : m_hierarchyGain(0.17f),
              m_velocityDamping(0.0f),
              m_accelerationGain(1.0f),
              m_velocityGain(0.6f),
              m_positionGain(0.05f),
              m_positionMaxLinearVelocity(1.4f),
              m_positionMaxAngularVelocity(1.8f),
              m_snapGain(0.1f),
              m_snapMaxLinearVelocity(0.3f),
              m_snapMaxAngularVelocity(0.3f),
              m_snapMaxLinearDistance(0.03f),
              m_snapMaxAngularDistance(0.1f)
        {
        }

        float m_hierarchyGain;              // src: reasoned name
        float m_velocityDamping;            // src: reasoned name
        float m_accelerationGain;           // src: reasoned name
        float m_velocityGain;               // src: reasoned name
        float m_positionGain;               // src: reasoned name
        float m_positionMaxLinearVelocity;  // src: reasoned name
        float m_positionMaxAngularVelocity; // src: reasoned name
        float m_snapGain;                   // src: reasoned name
        float m_snapMaxLinearVelocity;      // src: reasoned name
        float m_snapMaxAngularVelocity;     // src: reasoned name
        float m_snapMaxLinearDistance;      // src: reasoned name
        float m_snapMaxAngularDistance;     // src: reasoned name
    };
};
// src: PC_PDB_2019 0x1419c1d00
template <class T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    T* p = m_data + m_size;
    for (int i = 0; i < n; i++)
    {
        new (p + i) T;
    }
    m_size += n;
    return m_data + oldSize;
}
template hknpRagdollKeyFrameHierarchyUtility::ControlData* hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419c1d00

// @f4 0x1419c1df0
namespace f4m_1419c1df0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419c1df0 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1df0
template <>
hkResult hkArrayBase<Elem_1419c1df0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419c1df0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419c1df0

// @f4 0x1419c1e40
namespace f4m_1419c1e40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419c1e40 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1e40
template <>
hkResult hkArrayBase<Elem_1419c1e40>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419c1e40)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419c1e40

// @f4 0x1419c1e90
namespace f4m_1419c1e90 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419c1e90 {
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

// src: PC_PDB_2019 0x1419c1e90
template <>
void hkArrayBase<Elem_1419c1e90>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419c1e90)));
    }
    m_size = n;
}
}   // namespace f4m_1419c1e90

// @f4 0x1419c1f30
namespace f4m_1419c1f30 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419c1f30)

struct hkMemoryAllocator_1419c1f30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419c1f30 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1419c1f30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419c1f30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419c1f30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419c1f30<Elem_1419c1f30>;
}   // namespace f4m_1419c1f30

// @f4 0x1419c1f90
namespace f4m_1419c1f90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c1f90)

struct hkMemoryAllocator_1419c1f90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419c1f90 {
    uint32_t f;
};

template <typename T>
struct hkArray_1419c1f90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419c1f90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419c1f90<Elem_1419c1f90>;
}   // namespace f4m_1419c1f90

// @f4 0x1419c1ff0
namespace f4m_1419c1ff0 {
class hknpRagdollKeyFrameHierarchyUtility
{
public:
	struct WorkElem
	{
		uint8_t raw[0x40];
	};
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	void clearAndDeallocate();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c1ff0
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator>::clearAndDeallocate()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_1419c1ff0
