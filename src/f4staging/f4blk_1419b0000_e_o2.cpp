// src/f4staging/f4blk_1419b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>

// @f4 0x1419be0a0
namespace f4m_1419be0a0 {
int FUN_1419be0a0(int64_t argument1)
{
  if (*(char *)(argument1 + 0x89) == '\0') {
    return (int)*(char *)(argument1 + 0x8a);
  }
  return (int)*(char *)(argument1 + 0x89);
}
}   // namespace f4m_1419be0a0

// @f4 0x1419be4c0
namespace f4m_1419be4c0 {
// Sets the object's description (+0x10, 0x50 bytes, 16-aligned) from a copy, then puts back the parts the object
// owns: four pointers and two counts kept elsewhere in the object. Real names unknown.

struct Description1419be4c0
{
    __m128 header;            // 00
    union
    {
        __m128 block1;        // 10
        struct
        {
            void* first;      // 10
            void* second;     // 18
        };
    };
    union
    {
        __m128 block2;        // 20
        struct
        {
            void* third;      // 20
            void* fourth;     // 28
        };
    };
    union
    {
        __m128 block3;        // 30
        struct
        {
            void* unk30;      // 30
            uint32_t firstCount;    // 38
            uint32_t secondCount;   // 3c
        };
    };
    __m128 block4;            // 40
};

struct Owner1419be4c0
{
    void SetDescription(const Description1419be4c0& description);

    char unk00[0x10];
    Description1419be4c0 description;   // 10
    char unk60[0x88 - 0x60];
    void* first;            // 88
    char unk90[0x98 - 0x90];
    void* second;           // 98
    char unka0[0xa8 - 0xa0];
    void* third;            // a8
    uint32_t firstCount;    // b0
    void* fourth;           // b8
    uint32_t secondCount;   // c0
};

void Owner1419be4c0::SetDescription(const Description1419be4c0& newDescription)
{
    description = newDescription;
    description.first = first;
    description.second = second;
    description.third = third;
    description.firstCount = firstCount;
    description.fourth = fourth;
    description.secondCount = secondCount;
}
}   // namespace f4m_1419be4c0

// @f4 0x1419be530
namespace f4m_1419be530 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* FUN_1419be530(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_1419be530

// @f4 0x1419be550
namespace f4m_1419be550 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* FUN_1419be550(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_1419be550

// @f4 0x1419be570
namespace f4m_1419be570 {
extern void* DAT_142de9878[];extern void* DAT_142de8a30[];struct Array{void* data;unsigned count,capacity;void Init(){data=0;count=0;capacity=0x80000000u;}};struct BasePart{void* vtable;unsigned flags,field0c;void Init(){flags=0xffff0001;vtable=DAT_142de8a30;}};struct Object{void* vtable;unsigned flags08,field0c;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;BasePart part;Array first;int field80;unsigned short field84,field86;Array second,third,fourth,fifth;Object* FUN_1419be570();};Object* Object::FUN_1419be570(){flags08=0xffff0001;vtable=DAT_142de9878;part.Init();first.Init();field80=-1;field84=0;second.Init();third.Init();fourth.Init();fifth.Init();return this;}
}   // namespace f4m_1419be570

// @f4 0x1419be610
namespace f4m_1419be610 {
extern "C" uint8_t DAT_142de8a30[];

struct hkbVariableBindingSet_1419be610 {
    void* vftable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint16_t unk24;
};

extern "C" hkbVariableBindingSet_1419be610* FUN_1419be610(hkbVariableBindingSet_1419be610* self)
{
    self->unk08 = 0xffff0001U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* vt = DAT_142de8a30;
    self->vftable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk1c = 0x80000000U;
    self->unk20 = 0xffffffffU;
    self->unk10 = nullptr;
    self->unk18 = 0;
    self->unk24 = 0;
    return self;
}
}   // namespace f4m_1419be610

// @f4 0x1419be640
namespace f4m_1419be640 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
extern void* DAT_142c4a7c0[];
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct BaseStorage {unsigned char storage[0x28];void FUN_1419b5fa0();};
struct ArrayOwner {void** vtable;unsigned char prefix[0x58];BaseStorage base;ArrayStorage d,c,b,a;void FUN_1419be640();};
void ArrayOwner::FUN_1419be640(){a.release(6);b.release(6);c.release(4);d.release(4);base.FUN_1419b5fa0();vtable=DAT_142c4a7c0;}
}   // namespace f4m_1419be640

// @f4 0x1419be790
namespace f4m_1419be790 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_1419be790(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1419be790

// @f4 0x1419be7c0
namespace f4m_1419be7c0 {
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
void FUN_1419be7c0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1419be7c0

// @f4 0x1419be840
namespace f4m_1419be840 {
void FUN_1419be640(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BindingInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteBindingInfo(void* object, uint32_t flags) {
    FUN_1419be640(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 208 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1419be840

// @f4 0x1419be8c0
namespace f4m_1419be8c0 {
extern uint32_t DAT_145b02960;
extern void* DAT_142de98a0;

struct ThreadContext_1419be8c0
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable_1419be8c0
{
    void* unk00;
    void* (*allocate)(void* allocator, uint32_t size);
};

struct State_1419be8c0
{
    void* vtable;
    uint32_t flags;
};

void* FUN_1419be8c0()
{
    void* tls = TlsGetValue(DAT_145b02960);
    ThreadContext_1419be8c0* context = (ThreadContext_1419be8c0*)tls;
    AllocatorVtable_1419be8c0* vtable = *(AllocatorVtable_1419be8c0**)context->allocator;
    State_1419be8c0* state = (State_1419be8c0*)vtable->allocate(context->allocator, 0x28);
    if (state != 0)
    {
        state->flags = 0xffff0001;
        state->vtable = &DAT_142de98a0;
        return state;
    }
    return 0;
}
}   // namespace f4m_1419be8c0

// @f4 0x1419be910
namespace f4m_1419be910 {
void FUN_1419be910(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0xbc);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0xc0);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0xc4);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 200);
  *(uint8_t *)(argument2 + 0x20) = *(uint8_t *)(argument1 + 0xcc);
  *(uint8_t *)(argument2 + 0x21) = *(uint8_t *)(argument1 + 0xcd);
  *(uint8_t *)(argument2 + 0x22) = *(uint8_t *)(argument1 + 0xce);
  *(uint8_t *)(argument2 + 0x23) = *(uint8_t *)(argument1 + 0xcf);
  *(uint8_t *)(argument2 + 0x24) = *(uint8_t *)(argument1 + 0xd0);
  *(uint8_t *)(argument2 + 0x25) = *(uint8_t *)(argument1 + 0xd1);
  return;
}
}   // namespace f4m_1419be910

// @f4 0x1419be980
namespace f4m_1419be980 {
void FUN_1419be980(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0xbc) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0xc0) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0xc4) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument2 + 0x1c);
  *(uint8_t *)(argument1 + 0xcc) = *(uint8_t *)(argument2 + 0x20);
  *(uint8_t *)(argument1 + 0xcd) = *(uint8_t *)(argument2 + 0x21);
  *(uint8_t *)(argument1 + 0xce) = *(uint8_t *)(argument2 + 0x22);
  *(uint8_t *)(argument1 + 0xcf) = *(uint8_t *)(argument2 + 0x23);
  *(uint8_t *)(argument1 + 0xd0) = *(uint8_t *)(argument2 + 0x24);
  *(uint8_t *)(argument1 + 0xd1) = *(uint8_t *)(argument2 + 0x25);
  return;
}
}   // namespace f4m_1419be980

// @f4 0x1419be9f0
namespace f4m_1419be9f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142de98a0[];

Object* FUN_1419be9f0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142de98a0;
    return apArg1;
}
}   // namespace f4m_1419be9f0

// @f4 0x1419bea10
namespace f4m_1419bea10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_1419bea10(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419bea10

// @f4 0x1419bea20
namespace f4m_1419bea20 {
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

void FUN_1419bea20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419bea20

// @f4 0x1419bea50
namespace f4m_1419bea50 {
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

void FUN_1419bea50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419bea50

// @f4 0x1419beaa0
namespace f4m_1419beaa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1419beaa0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419beaa0

// @f4 0x1419bec40
namespace f4m_1419bec40 {
struct Layout_1419bec40
{
    char pad00[0xc0];
    float total;      
    float first;      
    float second;     
};

void FUN_1419bec40(Layout_1419bec40* layout, float* outFirst, float* outSecond)
{
    float first = layout->first;
    float sum = first + layout->second;

    if (sum > layout->total)
    {
        float scaled = layout->total / sum * first;
        *outFirst = scaled;
        *outSecond = layout->total - scaled;
    }
    else
    {
        *outFirst = first;
        *outSecond = layout->second;
    }
}
}   // namespace f4m_1419bec40

// @f4 0x1419bec90
namespace f4m_1419bec90 {
// src: PC_PDB_2019 0x1419bec90  hkEnum<hkbGeneratorTransitionEffect::ChildState,signed char>::operator hkbGeneratorTransitionEffect::ChildState() const
struct FUN_1419bec90
{
    int8_t value;             // 0x00
    int get() const;
};

int FUN_1419bec90::get() const
{
    return value;
}
}   // namespace f4m_1419bec90

// @f4 0x1419beca0
namespace f4m_1419beca0 {
extern unsigned char DAT_145b098f0[];

void* FUN_1419beca0()
{
    return DAT_145b098f0;
}
}   // namespace f4m_1419beca0

// @f4 0x1419becb0
namespace f4m_1419becb0 {
extern unsigned char DAT_145b09940[];

void* FUN_1419becb0()
{
    return DAT_145b09940;
}
}   // namespace f4m_1419becb0

// @f4 0x1419becc0
namespace f4m_1419becc0 {
extern unsigned char DAT_145b099c0[];

void* FUN_1419becc0()
{
    return DAT_145b099c0;
}
}   // namespace f4m_1419becc0

// @f4 0x1419becd0
namespace f4m_1419becd0 {
extern void* DAT_142de9a40;

void FUN_1414b01b0(void* p);

void FUN_1419becd0(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142de9a40;
        FUN_1414b01b0((char*)self + 0x10);
    }
}
}   // namespace f4m_1419becd0

// @f4 0x1419bed00
namespace f4m_1419bed00 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419bed00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419bed00

// @f4 0x1419bed10
namespace f4m_1419bed10 {
// src: PC_PDB_2019 0x1419bed10
//
// A generated vtable getter for a type whose constructor is inline: the object is
// built with the finish-loaded flag clear and its first word is the table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);

	void* m_pString;   // +0
};

class hkLocalFrameGroup
{
public:
	hkLocalFrameGroup(hkFinishLoadedObjectFlag flag) : m_name(flag)
	{
	}

	virtual void ReservedVfunc();
	void* m_pUnused08;   // +8
	hkStringPtr m_name;  // +0x10
};

void* getVtablehkLocalFrameGroup()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkLocalFrameGroup obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_1419bed10

// @f4 0x1419bed40
namespace f4m_1419bed40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1419bed40;

struct Object_1419bed40
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    unsigned char m70; // +0x70
};

extern unsigned char DAT_142de20d8[];
void FUN_1414b01b0(void*);

void FUN_1419bed40(Object_1419bed40* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142de20d8;
        FUN_1414b01b0(&apArg1->m70);
        return;
    }
}
}   // namespace f4m_1419bed40

// @f4 0x1419bed70
namespace f4m_1419bed70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419bed70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419bed70

// @f4 0x1419bed80
namespace f4m_1419bed80 {
extern "C" void FUN_1414b01b0(void* self, int flag);
extern "C" char DAT_142de20d8;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x70];
    char m_rest[0x8];
};

// src: PC_PDB_2019 0x1419bed80
void* FUN_1419bed80()
{
    hkObj obj;
    obj.m_vtable = &DAT_142de20d8;
    FUN_1414b01b0((char*)&obj + 0x70, 0);
    return obj.m_vtable;
}
}   // namespace f4m_1419bed80

// @f4 0x1419bede0
namespace f4m_1419bede0 {
// src: PC_PDB_2019 0x1419bede0
// hkLocalFrameGroup constructor: installs the vtable and starts the string member empty.

class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class __declspec(align(16)) hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkLocalFrameGroup
{
public:
	hkLocalFrameGroup(hkFinishLoadedObjectFlag flag);

	virtual ~hkLocalFrameGroup();

	hkStringPtr m_string;   // 0x10
};

hkLocalFrameGroup::hkLocalFrameGroup(hkFinishLoadedObjectFlag flag)
	: m_string(flag)
{
}
}   // namespace f4m_1419bede0

// @f4 0x1419bee10
namespace f4m_1419bee10 {
struct Object_1419bee10;

struct Object_1419bee10
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    unsigned char m70; // +0x70
};

extern unsigned char DAT_142de20d8[];
void FUN_1414b01b0(void*);

void* FUN_1419bee10(Object_1419bee10* apArg1)
{
    apArg1->m0 = DAT_142de20d8;
    FUN_1414b01b0(&apArg1->m70);
    return apArg1;
}
}   // namespace f4m_1419bee10

// @f4 0x1419bee40
namespace f4m_1419bee40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_1419bee40(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419bee40

// @f4 0x1419bee90
namespace f4m_1419bee90 {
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

void FUN_1419bee90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419bee90

// @f4 0x1419beee0
namespace f4m_1419beee0 {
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

void FUN_1419beee0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419beee0

// @f4 0x1419bef30
namespace f4m_1419bef30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1419bef30(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419bef30
