// src/f4staging/f4blk_1400e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1400eb000
namespace f4m_1400eb000 {
struct SharedEffect
{
    virtual void Destroy(uint32_t flags);

    unsigned char effectState[0x28];
    volatile long referenceCount;
};

struct EffectPointer
{
    SharedEffect* effect;

    EffectPointer& FUN_1400eb000(const EffectPointer& source);
};

EffectPointer& EffectPointer::FUN_1400eb000(const EffectPointer& source)
{
    SharedEffect* replacement = source.effect;
    SharedEffect* previous = effect;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        effect = replacement;
        if (previous && !_InterlockedDecrement(&previous->referenceCount))
            previous->Destroy(1);
    }
    return *this;
}
}   // namespace f4m_1400eb000

// @f4 0x1400eb040
namespace f4m_1400eb040 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1400eb040(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1400eb040

// @f4 0x1400eb080
namespace f4m_1400eb080 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1400eb080(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1400eb080

// @f4 0x1400eb0f0
namespace f4m_1400eb0f0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
};

void FUN_141b41ed0();

Object* FUN_1400eb0f0(Object* apThis, Arg1* apArg1)
{
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->u8 = apArg1->u8;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned char)apArg1->ue;
	FUN_141b41ed0();
	return apThis;
}
}   // namespace f4m_1400eb0f0

// @f4 0x1400eb130
namespace f4m_1400eb130 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
};

void FUN_141b41ed0(void*, void*);

Object* FUN_1400eb130(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = (unsigned char)apArg1->u4;
	apThis->u5 = (unsigned char)apArg1->u5;
	apThis->u6 = (unsigned char)apArg1->u6;
	apThis->u7 = (unsigned char)apArg1->u7;
	apThis->u8 = (unsigned char)apArg1->u8;
	FUN_141b41ed0(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_1400eb130

// @f4 0x1400eb180
namespace f4m_1400eb180 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x18];
	Member18_Arg1 k18;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void FUN_14035c130();
void FUN_141b41ed0(void*, void*);

Object* FUN_1400eb180(Object* apThis, Arg1* apArg1)
{
	FUN_14035c130();
	FUN_141b41ed0(&apThis->k18, &apArg1->k18);
	return apThis;
}
}   // namespace f4m_1400eb180

// @f4 0x1400eb1b0
namespace f4m_1400eb1b0 {
extern "C" void FUN_141b41ed0(void* destination, const void* source);

// src: reasoned name
void* CopyPairWithMetadata(void* destination, const void* source)
{
    uint8_t* dest = static_cast<uint8_t*>(destination);
    const uint8_t* src = static_cast<const uint8_t*>(source);

    dest[0xC] = src[0xC];
    *reinterpret_cast<uint32_t*>(dest + 0x8) =
        *reinterpret_cast<const uint32_t*>(src + 0x8);
    dest[0xD] = src[0xD];
    dest[0xE] = src[0xE];

    FUN_141b41ed0(dest, src);
    FUN_141b41ed0(dest + 0x10, src + 0x10);
    return destination;
}
}   // namespace f4m_1400eb1b0

// @f4 0x1400eb450
namespace f4m_1400eb450 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* FUN_141c97a50(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb450
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& FUN_1400eb450();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwnereb450::FUN_1400eb450()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? FUN_141c97a50(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_1400eb450

// @f4 0x1400eb500
namespace f4m_1400eb500 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xe0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* FUN_1414a6f20(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb500
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& FUN_1400eb500();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwnereb500::FUN_1400eb500()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xe0, 0, false);
		RefObjectCountAt30* object = memory ? FUN_1414a6f20(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_1400eb500

// @f4 0x1400eb5b0
namespace f4m_1400eb5b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2c];
    void* m60; // +0x60
    uint8_t pad68[0x68];
    void* md0; // +0xd0
    void* md8; // +0xd8
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c54898[];
extern unsigned char DAT_142c54950[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141c97a50(Object2*, int, void*);

void* FUN_1400eb5b0(Object* apArg1)
{
    if (apArg1->m8 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0xe0, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            FUN_141c97a50(result2, apArg1->m18, apArg1->m10);
            result2->md0 = 0;
            result2->m0 = DAT_142c54898;
            result2->md8 = 0;
            result2->m60 = DAT_142c54950;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)value5 != (void*)apArg1->m8)
        {
            Object3* value7 = apArg1->m8;
            if (value5 != 0)
            {
                void* value6 = apArg1->m8;
                _InterlockedIncrement((long*)&value5->m30);
                value7 = (Object3*)value6;
            }
            apArg1->m8 = (Object3*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m30);
                if (count0 == 0)
                {
                    value7->vf0(1);
                }
            }
        }
    }
    return &apArg1->m8;
}
}   // namespace f4m_1400eb5b0

// @f4 0x1400eb710
namespace f4m_1400eb710 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

class SharedObject
{
public:
    virtual ~SharedObject();

    uint8_t unk08[0x28];
    long refCount;

    SharedObject* FUN_1414a6f20(uint32_t kind, void* owner);
};

template <class T>
class SharedPointer
{
public:
    SharedPointer& operator=(T* other)
    {
        T* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* object;
};

struct LazyObject
{
    void* unk00;
    SharedPointer<SharedObject> object;
    void* owner;
    uint32_t kind;

    SharedObject* FUN_1400eb710();
};

SharedObject* LazyObject::FUN_1400eb710()
{
    if (!object.object)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = DAT_1438cc980.Allocate(0xe0, 0, false);
        object = memory ? static_cast<SharedObject*>(memory)->FUN_1414a6f20(kind, owner) : 0;
    }
    return object.object;
}
}   // namespace f4m_1400eb710

// @f4 0x1400eb7c0
namespace f4m_1400eb7c0 {
struct HandleVtable_1400eb7c0 {
    void (*Release)(void* object, uint32_t flags);
};

struct HandleObject_1400eb7c0 {
    HandleVtable_1400eb7c0* vtbl;   
    uint8_t unk08[0x28];            
    long refCount;                  
    uint8_t unk34[0x2c];            
    void* unk60;                    
    uint8_t unk68[0x68];            
    void* unkD0;                    
    void* unkD8;                    
};

struct Holder_1400eb7c0 {
    uint64_t unk00;                       
    HandleObject_1400eb7c0* handle;       
    void* unk10;                          
    uint32_t unk18;                       
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c54898[];
extern char DAT_142c54950[];

void FUN_141b0f450(void* lock, int* state);
void FUN_141c97a50(HandleObject_1400eb7c0* object, uint32_t flags, void* source);

HandleObject_1400eb7c0* FUN_1400eb7c0(Holder_1400eb7c0* holder)
{
    if (holder->handle == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<MemoryManager*>(&DAT_1438cc980), &DAT_1438cce00);

        HandleObject_1400eb7c0* created = (HandleObject_1400eb7c0*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0xe0, 0, false);
        if (created != 0)
        {
            FUN_141c97a50(created, holder->unk18, holder->unk10);
            created->unkD0 = 0;
            created->vtbl = (HandleVtable_1400eb7c0*)DAT_142c54898;
            created->unkD8 = 0;
            created->unk60 = DAT_142c54950;
        }
        else
        {
            created = 0;
        }

        HandleObject_1400eb7c0* previous = holder->handle;
        if (created != previous)
        {
            if (created != 0)
                _InterlockedIncrement(&created->refCount);
            holder->handle = created;
            if (previous != 0)
            {
                long count0 = _InterlockedDecrement(&previous->refCount);
                if (count0 == 0)
                    previous->vtbl->Release(previous, 1);
            }
        }
    }

    return holder->handle;
}
}   // namespace f4m_1400eb7c0

// @f4 0x1400ebab0
namespace f4m_1400ebab0 {
// Reference-counted object: vtable pointer, payload, then the count.
struct RefObject
{
    virtual void Release(int flags) = 0;

    char pad08[0x28];
    long refCount;              // 0x30
};

// Replaces the object a handle points at, keeping the reference counts right.
bool FUN_1400ebab0(RefObject*** handle, void* unusedTag, RefObject** source)
{
    RefObject** slot = *handle;
    RefObject* previous = *slot;
    RefObject* incoming = *source;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    return true;
}
}   // namespace f4m_1400ebab0

// @f4 0x1400ebbe0
namespace f4m_1400ebbe0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142c54d40;
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void*,void*,bool);

void* FUN_1400ebbe0(void* object, uint8_t flags)
{
    if (flags & 2)
    {
        int count = *(int*)((char*)object - 8);
        void** element = (void**)((char*)object + (int64_t)count * 8);
        --count;
        if (count >= 0)
        {
            do
            {
                --count;
                element -= 1;
                *element = &DAT_142c54d40;
            } while (count >= 0);
        }
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0((void*)&DAT_1438cc980, (char*)object - 8, 0);
        }
        return (char*)object - 8;
    }
    else
    {
        *(void**)object = &DAT_142c54d40;
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0((void*)&DAT_1438cc980, object, 0);
        }
        return object;
    }
}
}   // namespace f4m_1400ebbe0

// @f4 0x1400ebd10
namespace f4m_1400ebd10 {
namespace Scaleform {
// src: PC_PDB_2019 0x1400ebd10
class Event {
public:
    char pad0[32];
    volatile bool State;
    volatile bool Temporary;
    char pad1[54];

    Event(bool setInitially = false, bool multiConnection = false);
};
}

Scaleform::Event g_dummyEvents[2];
}   // namespace f4m_1400ebd10

// @f4 0x1400ebd90
namespace f4m_1400ebd90 {
struct MutexStorage
{
    void* volatile fields[5];
};

MutexStorage* FUN_14203e9b0(MutexStorage* self, bool a, bool b);

void FUN_1400ebd90(MutexStorage* self)
{
    MutexStorage local = *FUN_14203e9b0(self, true, false);
}
}   // namespace f4m_1400ebd90

// @f4 0x1400ebdd0
namespace f4m_1400ebdd0 {
namespace Scaleform {
// src: PC_PDB_2019 Scaleform::Semaphore (88 bytes; only the counters are spelled out)
class Semaphore {
public:
    void* apWaitableData[4];         // +0x00 Waitable, AcquireInterface
    int MaxValue;                    // +0x20
    volatile int Value;              // +0x24
    void* apMutexAndCondition[6];    // +0x28 ValueMutex, ValueWaitCondition

    Semaphore(int maxValue = 1, bool multiWait = false);
};
}

// src: PC_PDB_2019 0x1400ebdd0 (Scaleform::Semaphore's default constructor closure, which this array makes the compiler emit)
Scaleform::Semaphore g_dummySemaphores[2];
}   // namespace f4m_1400ebdd0

// @f4 0x1400ebe50
namespace f4m_1400ebe50 {
void FUN_14203aa50(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1400ebe50(unsigned __int64 auiArg0)
{
	FUN_14203aa50(auiArg0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1400ebe50

// @f4 0x1400ebe90
namespace f4m_1400ebe90 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
};

extern int DAT_1458d0878;
extern unsigned char DAT_142c54d08[];
extern unsigned char DAT_1458d0870;
extern void* DAT_1458d0860;
extern void* DAT_1458d0868;
void FUN_142040960(void*, void*);

void FUN_1400ebe90()
{
    StackObj20 tmp;
    if ((DAT_1458d0878 & 1) == 0)
    {
        DAT_1458d0878 = DAT_1458d0878 | 1;
    }
    DAT_1458d0860 = DAT_142c54d08;
    DAT_1458d0870 = 1;
    DAT_1458d0868 = &DAT_1458d0860;
    tmp.m8 = 0x10;
    tmp.m10 = 0x4000;
    tmp.m0 = 0;
    tmp.m28 = 0;
    tmp.m38 = 0;
    tmp.m18 = 0x4000;
    tmp.m20 = 0x40000;
    tmp.m30 = 1;
    FUN_142040960(&tmp, &DAT_1458d0860);
}
}   // namespace f4m_1400ebe90

// @f4 0x1400ebf20
namespace f4m_1400ebf20 {
namespace Scaleform
{
    // src: PC_PDB_2019
    class Waitable
    {
    public:
        virtual bool IsSignaled() const;

    private:
        volatile long RefCount;
        struct HandlerArray;
        HandlerArray* Handlers;
    };

    // src: PC_PDB_2019
    class AcquireInterface
    {
    public:
        virtual bool CanAcquire();
    };

    // src: PC_PDB_2019 0x1400ebf20
    class Thread : public Waitable, public AcquireInterface
    {
    public:
        Thread(size_t stackSize = 128 * 1024, int processor = -1);

    private:
        typedef int (*ThreadFn)(Thread*, void*);
        enum ThreadPriority : int;

        ThreadFn ThreadFunction;
        void* UserHandle;
        volatile unsigned long ThreadFlags;
        volatile long SuspendCount;
        size_t StackSize;
        int Processor;
        ThreadPriority Priority;
        void* ThreadHandle;
        void* IdValue;
        int ExitCode;
    };
}

// src: reasoned name for an array of default-constructed threads.
template <class T>
T* CreateThreads(size_t count)
{
    return new T[count];
}

template Scaleform::Thread* CreateThreads<Scaleform::Thread>(size_t);
}   // namespace f4m_1400ebf20

// @f4 0x1400ebfb0
namespace f4m_1400ebfb0 {
extern "C" void* DAT_142c54e70[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" void FUN_141ca7d50(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_1400ebfb0 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of BSTextureDB): vtable at 0, handle block at 8.
struct QueuedCollection_1400ebfb0 {
    void* vtbl;
    HandleBlock_1400ebfb0* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_1400ebfb0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_1400ebfb0::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142c54e70;
    if (handles) {
        FUN_141ca7d50(handles);
    }
    HandleBlock_1400ebfb0* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        FUN_141b0f2e0(GetMemMgr_1400ebfb0(), this, false);
    }
    return this;
}
}   // namespace f4m_1400ebfb0
