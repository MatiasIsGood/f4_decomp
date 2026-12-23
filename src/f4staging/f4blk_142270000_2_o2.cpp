// src/f4staging/f4blk_142270000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142272120
namespace f4m_142272120 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142edfa50[];
void FUN_14210ebf0(void*, void*);
void FUN_142122aa0(void*, void*);

struct FUN_142272120
{
    void* volatile vptr;
    volatile int RefCount;
    int Reserved;
    int Flags;
    int Time;
    void* pLoadStates;
    uint64_t Level0Path;
    uint64_t Url;
    uint64_t Data0;
    uint64_t Data1;
    uint64_t Data2;
    int FileLen;
    volatile unsigned int Done;
    bool Succeeded;

    FUN_142272120(void* pls, void* level0Path, void* url);
};

FUN_142272120::FUN_142272120(void* pls, void* level0Path, void* url)
{
    vptr = DAT_142d274a0;
    RefCount = 1;
    vptr = DAT_142eb9f00;
    Flags = 0x20001;
    vptr = DAT_142edfa50;
    Time = 0;
    if (pls != 0)
    {
        FUN_14210ebf0(pls, pls);
    }
    pLoadStates = pls;
    FUN_142122aa0(&Level0Path, level0Path);
    FUN_142122aa0(&Url, url);
    Data0 = 0;
    Data1 = 0;
    Data2 = 0;
    FileLen = 0;
    (&Done)[0] = 0;
    (&Succeeded)[0] = false;
}
}   // namespace f4m_142272120

// @f4 0x1422721e0
namespace f4m_1422721e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142edf9f0[];

Object* FUN_1422721e0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg2;
    apArg1->m0 = DAT_142edf9f0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1422721e0

// @f4 0x142272810
namespace f4m_142272810 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142edf9f0[];

void FUN_142272810(uint64_t *argument1)
{
  uint64_t *value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142edf9f0);
  value1 = (uint64_t *)argument1[4];
  if (value1 == (uint64_t *)0x0) {
    return;
  }
                     ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  return;
}
}   // namespace f4m_142272810

// @f4 0x142272830
namespace f4m_142272830 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void FUN_14210ec90(void* object);

struct SecondaryObject
{
    virtual void* unknown000(uint32_t flags);
};

struct LoadQueueEntryMT_LoadBinary
{
    void* unknown000;
    uint8_t unknown008[0x18];
    SecondaryObject* unknown020;
    void* pTask;
    void* pLoadStates;
};

extern unsigned char DAT_142edfa68[];
extern unsigned char DAT_142edf9f0[];

void FUN_142272830(LoadQueueEntryMT_LoadBinary* object)
{
    object->unknown000 = DAT_142edfa68;
    void* loadStates = object->pLoadStates;
    if (loadStates != NULL)
    {
        FUN_14210ec90(loadStates);
    }
    void* task = object->pTask;
    if (task != NULL)
    {
        FUN_14210ec90(task);
    }
    SecondaryObject* secondary = object->unknown020;
    object->unknown000 = DAT_142edf9f0;
    if (secondary != NULL)
    {
        secondary->unknown000(1);
    }
}
}   // namespace f4m_142272830

// @f4 0x142272890
namespace f4m_142272890 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void FUN_14210ec90(void* object);

struct SecondaryObject
{
    virtual void* unknown000(uint32_t flags);
};

struct LoadQueueEntryMT_LoadBinary
{
    void* unknown000;
    uint8_t unknown008[0x18];
    SecondaryObject* unknown020;
    void* pTask;
    void* pLoadStates;
};

extern unsigned char DAT_142edfa38[];
extern unsigned char DAT_142edf9f0[];

void FUN_142272890(LoadQueueEntryMT_LoadBinary* object)
{
    object->unknown000 = DAT_142edfa38;
    void* loadStates = object->pLoadStates;
    if (loadStates != NULL)
    {
        FUN_14210ec90(loadStates);
    }
    void* task = object->pTask;
    if (task != NULL)
    {
        FUN_14210ec90(task);
    }
    SecondaryObject* secondary = object->unknown020;
    object->unknown000 = DAT_142edf9f0;
    if (secondary != NULL)
    {
        secondary->unknown000(1);
    }
}
}   // namespace f4m_142272890

// @f4 0x142272980
namespace f4m_142272980 {
// Scaleform::GFx::MoviePreloadTask::~MoviePreloadTask
// src: PC_PDB_2019 0x142272980

namespace Scaleform {

// The allocator interface; only the slot this function calls is known by name.
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

// The global Scaleform heap (Scaleform::Memory::pGlobalHeap in the SDK).
extern MemoryHeap* DAT_146577eb0;

// The virtual table of Scaleform::GFx::Task: its first slot is Task's deleting destructor.
extern const void* const DAT_142eb9f00[];

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;                // 0x00
        volatile unsigned long RefCount;   // 0x08

        // Drops one reference; true when it was the last one.
        bool Release()
        {
            return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
        }
    };

    // The two low bits of the pointer carry the heap type.
    DataDesc* GetData() const
    {
        return (DataDesc*)(HeapTypeBits & ~(size_t)3);
    }

    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~String() throw()
    {
        DataDesc* pdesc = GetData();
        if (pdesc->Release())
            DAT_146577eb0->Free(pdesc);
    }

    size_t HeapTypeBits;   // 0x00
};

class RefCountImplCore
{
    int RefCount;
public:
    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void Release();
};

template<class T> class Ptr
{
    T* pObject;
public:
    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~Ptr() throw() { if (pObject) pObject->Release(); }
};

namespace GFx {

class Task : public RefCountImplCore
{
public:
    // Q14: the SDK's destructor is empty and the compiler stores Task's virtual table here by itself.
    // That table has no name in the shared symbol map, so the store is written out against its address.
    virtual ~Task() { *(void**)this = (void*)DAT_142eb9f00; }

    unsigned int ThisTaskId;         // 0x10
    unsigned int CurrentState;       // 0x14 (volatile in the SDK; this destructor does not touch it)
};

class LoadStates : public RefCountVImpl {};
class Resource
{
public:
    void Release();
};
class MovieDefImpl : public Resource {};

// The game's destructor is the compiler-generated one, which stores no virtual table of its own. It is declared
// here so that this file can define it, and the class is novtable so that the declaration adds no store.
class __declspec(novtable) MoviePreloadTask : public Task
{
public:
    virtual ~MoviePreloadTask();

    Ptr<LoadStates> pLoadStates;    // 0x18
    unsigned int LoadFlags;         // 0x20
    String Level0Path;              // 0x28
    String Url;                     // 0x30
    String UrlStrGfx;               // 0x38
    Ptr<MovieDefImpl> pDefImpl;     // 0x40
    unsigned int Done;              // 0x48 (volatile in the SDK; this destructor does not touch it)
};

// Releases pDefImpl, UrlStrGfx, Url, Level0Path and pLoadStates in that order, then runs Task's destructor.
MoviePreloadTask::~MoviePreloadTask()
{
}

}}  // namespace Scaleform::GFx
}   // namespace f4m_142272980

// @f4 0x142272a20
namespace f4m_142272a20 {
// src: PC_PDB_2019 0x142272a20
namespace Scaleform
{
	class Unnamed_142272a20;
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_142272a20>;
}
}   // namespace f4m_142272a20

// @f4 0x142272a60
namespace f4m_142272a60 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void FUN_14210ec90();   // RefCountVImpl::Release (unnamed)
    void Release() { FUN_14210ec90(); } uint64_t unk00; uint64_t unk08; };
template <class Base, int StatType> class RefCountBaseV : public Base {};
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C& robj);
    C* pObject;
};
namespace GFx { class LoadVarsTask : public RefCountBaseV<RefCountVImpl, 2> {}; }
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142272a60
template <>
const Ptr<GFx::LoadVarsTask>& Ptr<GFx::LoadVarsTask>::operator=(GFx::LoadVarsTask& robj) {
    if (pObject)
        pObject->Release();
    pObject = &robj;
    return *this;
}
}   // namespace f4m_142272a60

// @f4 0x142272ae0
namespace f4m_142272ae0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142272780(void*, int);

void* FUN_142272ae0(void* apArg1, int apArg2)
{
    FUN_142272780(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142272ae0

// @f4 0x142272b20
namespace f4m_142272b20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142edf9f0[];

void* FUN_142272b20(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142edf9f0;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
    }
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142272b20

// @f4 0x142272b70
namespace f4m_142272b70 {
struct MemoryManager_142276d00;

extern void* DAT_142edfa68;
extern void* DAT_142edf9f0;
extern MemoryManager_142276d00* DAT_146577eb0;

void FUN_14210ec90(void* object);

struct RefCounted_142272b70
{
    virtual void unk00(int flags) = 0;
};

struct Object_142272b70
{
    void* vtable;                      
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_142272b70* unk20;       
    void* unk28;                       
    void* unk30;                       
};

Object_142272b70* FUN_142272b70(Object_142272b70* self, int flags)
{
    self->vtable = &DAT_142edfa68;

    if (self->unk30 != 0)
        FUN_14210ec90(self->unk30);

    if (self->unk28 != 0)
        FUN_14210ec90(self->unk28);

    RefCounted_142272b70* ref = self->unk20;
    self->vtable = &DAT_142edf9f0;

    if (ref != 0)
        ref->unk00(1);

    if (flags & 1)
    {
        void* manager = DAT_146577eb0;
        void** vtbl = *static_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, Object_142272b70*)>(vtbl[12])(manager, self);
    }

    return self;
}
}   // namespace f4m_142272b70

// @f4 0x142272bf0
namespace f4m_142272bf0 {
struct MemoryManager_142276d00;

extern void* DAT_142edfa38;
extern void* DAT_142edf9f0;
extern MemoryManager_142276d00* DAT_146577eb0;

void FUN_14210ec90(void* object);

struct RefCounted_142272bf0
{
    virtual void Release(int flags) = 0;
};

struct Object_142272bf0
{
    void* vtable;                      
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_142272bf0* unk20;       
    void* unk28;                       
    void* unk30;                       
};

Object_142272bf0* FUN_142272bf0(Object_142272bf0* self, int flags)
{
    self->vtable = &DAT_142edfa38;

    if (self->unk30 != 0)
        FUN_14210ec90(self->unk30);

    if (self->unk28 != 0)
        FUN_14210ec90(self->unk28);

    RefCounted_142272bf0* ref = self->unk20;
    self->vtable = &DAT_142edf9f0;

    if (ref != 0)
        ref->Release(1);

    if (flags & 1)
    {
        void* manager = DAT_146577eb0;
        void** vtbl = *static_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, Object_142272bf0*)>(vtbl[12])(manager, self);
    }

    return self;
}
}   // namespace f4m_142272bf0

// @f4 0x142272c70
namespace f4m_142272c70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1422728f0(void*, int);

void* FUN_142272c70(void* apArg1, int apArg2)
{
    FUN_1422728f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142272c70

// @f4 0x142272cb0
namespace f4m_142272cb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142272980(void*, int);

void* FUN_142272cb0(void* apArg1, int apArg2)
{
    FUN_142272980(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142272cb0

// @f4 0x142272cf0
namespace f4m_142272cf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x25];
    unsigned char m25; // +0x25
};


void* FUN_142272cf0(Object* apArg1)
{
    void* value = apArg1->m20;
    apArg1->m20->m25 = 1;
    return value;
}
}   // namespace f4m_142272cf0
