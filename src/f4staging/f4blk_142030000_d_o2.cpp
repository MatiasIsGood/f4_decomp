// src/f4staging/f4blk_142030000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14203d0b0
namespace f4m_14203d0b0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203d0b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    class   HandlerStruct
    {
    };
public:
     bool          AddWaitHandler(WaitHandler handler, void*  pdata);
     bool          RemoveWaitHandler(WaitHandler handler, void*  pdata);
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
struct AcquireInterface_AcquireDesc
{
    Waitable**              pWaitList;
    unsigned                WaitCount;
    bool    AddHandlers(Waitable::WaitHandler handler);
};
bool    AcquireInterface_AcquireDesc::AddHandlers(Waitable::WaitHandler handler)
{
    for(unsigned i=0; i<WaitCount; i++)
    {
        if (!pWaitList[i]->AddWaitHandler(handler, this))
        {
            while(i > 0)
                pWaitList[--i]->RemoveWaitHandler(handler, this);
            return 0;
        }
    }
    return 1;
}
}
}   // namespace f4m_14203d0b0

// @f4 0x14203d160
namespace f4m_14203d160 {
// Empty stub: returns immediately without touching any state.
void FUN_14203d160() {
}
}   // namespace f4m_14203d160

// @f4 0x14203d230
namespace f4m_14203d230 {
// src: PC_PDB_2019 0x14203d230
// Scaleform::AllocatorBaseGH<2>::Alloc
// Routes the allocation through the global allocator with this class's flag value.

namespace Scaleform
{

// The allocator interface the flag value is handed to.
class Allocator
{
public:
	virtual void* s0();
	virtual void* s1();
	virtual void* s2();
	virtual void* s3();
	virtual void* s4();
	virtual void* s5();
	virtual void* s6();
	virtual void* s7();
	virtual void* s8();
	virtual void* s9();
	virtual void* Alloc(unsigned __int64 size, int* pFlags, unsigned int line);   // 0x50
};

// The global allocator instance.
extern Allocator* DAT_146577eb0;

template <unsigned int N>
class AllocatorBaseGH
{
public:
	static void* Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
};

template <unsigned int N>
void* AllocatorBaseGH<N>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line)
{
	int flags = N;
	return DAT_146577eb0->Alloc(size, &flags, line);
}

}   // namespace Scaleform

template void* Scaleform::AllocatorBaseGH<2>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
}   // namespace f4m_14203d230

// @f4 0x14203d280
namespace f4m_14203d280 {
namespace Scaleform {

template<class T, int N> struct AllocatorGH {};

template <int MinCap, int Gran, int NoShrink>
struct ArrayConstPolicy
{
    uint64_t Capacity;
    uint64_t GetMinCapacity() const { return MinCap; }
    uint64_t GetCapacity() const { return Capacity; }
};

class Waitable
{
public:
    class HandlerStruct
    {
    public:
        void* Handler;
        void* pUserData;
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
    };
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    typedef ArrayDataBase<T, A, P> Base;

    void Append(const T* const other, uint64_t count);
};

// src: PC_PDB_2019 0x14203d280
template <>
void ArrayData<Waitable::HandlerStruct, AllocatorGH<Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, 1> >::Append(const Waitable::HandlerStruct* const other, uint64_t count)
{
    if (count == 0)
        return;
    uint64_t oldSize = Size;
    uint64_t newSize = oldSize + count;
    if (newSize < oldSize)
    {
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(this, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(this, newSize + (newSize >> 2));
    }
    Size = newSize;
    Waitable::HandlerStruct* p = Data + oldSize;
    const Waitable::HandlerStruct* src = other;
    for (uint64_t i = 0; i < count; ++i, ++src, ++p)
        new (p) Waitable::HandlerStruct(*src);
}

}
}   // namespace f4m_14203d280

// @f4 0x14203d400
namespace f4m_14203d400 {
struct Object_14203d400 {
    char pad00[0x10];
    void* pTarget;
};

void FUN_14203d340(void* target);

void FUN_14203d400(Object_14203d400* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_14203d340(target);
}
}   // namespace f4m_14203d400

// @f4 0x14203d410
namespace f4m_14203d410 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203d410()
{
    return true;
}
}   // namespace f4m_14203d410

// @f4 0x14203d420
namespace f4m_14203d420 {
typedef void (*Callback1V)(uint64_t);

void FUN_14203d420(int64_t argument1)
{
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(argument1 + -0x18) + 8)))((uint64_t)(argument1 + -0x18));
  return;
}
}   // namespace f4m_14203d420

// @f4 0x14203d430
namespace f4m_14203d430 {
namespace Scaleform
{

class Semaphore
{
public:
    virtual bool CanAcquire();

private:
    int m_iMax;             // +0x08
    volatile int m_iValue;  // +0x0C
};

bool Semaphore::CanAcquire()
{
    if (m_iMax - m_iValue > 0)
        return true;

    return false;
}

}  // namespace Scaleform
}   // namespace f4m_14203d430

// @f4 0x14203d440
namespace f4m_14203d440 {
namespace Scaleform {

class Semaphore
{
public:
    char pad[0x20];
    int MaxValue;
    volatile int Value;
    int GetAvailable() const { return MaxValue - Value; }
};

class AcquireInterface
{
public:
    virtual bool CanAcquire() = 0;
};

class SemaphoreWaitableIncrement : public AcquireInterface
{
public:
    virtual bool CanAcquire();
    Semaphore* pSemaphore;
    int Count;
};

// src: PC_PDB_2019 0x14203d440
bool SemaphoreWaitableIncrement::CanAcquire()
{
    if (!pSemaphore) return false;
    return pSemaphore->GetAvailable() >= Count;
}

}
}   // namespace f4m_14203d440

// @f4 0x14203d470
namespace f4m_14203d470 {
// Resizes an ArrayData to the given number of elements.
void FUN_14203def0(void* arrayData, size_t count);

// Empties the array by resizing its data to zero elements.
void FUN_14203d470(void* self)
{
    FUN_14203def0(self, 0);
}
}   // namespace f4m_14203d470

// @f4 0x14203d480
namespace f4m_14203d480 {
void FUN_14203d480(uint64_t* object)
{
    if (object != nullptr)
    {
        object[0] = 0;
        object[1] = 0;
    }
}
}   // namespace f4m_14203d480

// @f4 0x14203d490
namespace f4m_14203d490 {
void FUN_14203d490(uint64_t *argument1,uint64_t *argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = *argument2;
    argument1[1] = argument2[1];
  }
  return;
}
}   // namespace f4m_14203d490

// @f4 0x14203d4b0
namespace f4m_14203d4b0 {
void FUN_14203d4b0(uint64_t *argument1,int64_t argument2)
{
  for (; argument2 != 0; argument2 = argument2 + -1) {
    if (argument1 != (uint64_t *)0x0) {
      *argument1 = 0;
      argument1[1] = 0;
    }
    argument1 = argument1 + 2;
  }
  return;
}
}   // namespace f4m_14203d4b0

// @f4 0x14203d4d0
namespace f4m_14203d4d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template<class T>
    struct ConstructorMov
    {
        // src: PC_PDB_2019 0x14203d4d0
        static void ConstructArray(void* p, UPInt count, const T* psource)
        {
            T* pdata = (T*)p;
            for (UPInt i = 0; i < count; ++i)
                Construct<T>(pdata + i, psource[i]);
        }
    };

    class Waitable
    {
    public:
        typedef void (*WaitHandler)(void* pdata);

        class HandlerStruct
        {
        public:
            WaitHandler Handler;
            void*       pUserData;
        };
    };

    template struct ConstructorMov<Waitable::HandlerStruct>;
}
}   // namespace f4m_14203d4d0

// @f4 0x14203d500
namespace f4m_14203d500 {
void FUN_142936d6e(void* dest, const void* src, size_t count);

void FUN_14203d500(void* dest, const void* src, size_t count)
{
    FUN_142936d6e(dest, src, count << 4);
}
}   // namespace f4m_14203d500

// @f4 0x14203d510
namespace f4m_14203d510 {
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
    virtual void* vf10(int, int);
};

extern Object* DAT_146577eb0;
void* FUN_14203b350(void*, void*, int);

void* FUN_14203d510(void* apArg1, int apArg2)
{
    void* result = DAT_146577eb0->vf10(0 + 0x30, 0);
    if (result != 0)
    {
        return FUN_14203b350(result, apArg1, apArg2);
    }
    return result;
}
}   // namespace f4m_14203d510

// @f4 0x14203d5c0
namespace f4m_14203d5c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* FUN_14203d5c0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace f4m_14203d5c0

// @f4 0x14203d5d0
namespace f4m_14203d5d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* FUN_14203d5d0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace f4m_14203d5d0

// @f4 0x14203d5e0
namespace f4m_14203d5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* FUN_14203d5e0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace f4m_14203d5e0

// @f4 0x14203d5f0
namespace f4m_14203d5f0 {
extern int DAT_146577488;
extern unsigned char DAT_142eae4e8[];
extern void* DAT_146577480;
void FUN_142936bcc(void (*)());
void FUN_142c00ac0();

void* FUN_14203d5f0()
{
    if ((DAT_146577488 & 1) == 0)
    {
        DAT_146577488 = DAT_146577488 | 1;
        DAT_146577480 = DAT_142eae4e8;
        FUN_142936bcc(FUN_142c00ac0);
    }
    return &DAT_146577480;
}
}   // namespace f4m_14203d5f0

// @f4 0x14203d640
namespace f4m_14203d640 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object5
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


extern Object5* DAT_146577eb0;
void FUN_14211e360(void*, Object3*);

void FUN_14203d640(Object* apArg1, Object3* apArg2)
{
    void* value8 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        _InterlockedExchangeAdd((long*)&apArg1->m10->m0, 1);
        void* value7 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            Object4* value3 = apArg2->m0;
            if (_InterlockedDecrement((long*)&apArg2->m0->m0) == 0 && value3 != 0)
            {
                FUN_14211e360(&value3->m20, apArg2);
                if (value3->m8 != 0)
                {
                    DAT_146577eb0->vf12(value3->m8);
                }
                DAT_146577eb0->vf12(value3);
            }
            value7 = value3;
        }
        apArg2->m0 = (Object4*)value;
        value8 = value;
    }
}
}   // namespace f4m_14203d640

// @f4 0x14203d6e0
namespace f4m_14203d6e0 {
extern int DAT_146577488;
extern unsigned char DAT_142eae4e8[];
extern void* DAT_146577480;
void FUN_142936bcc(void (*)());
void FUN_142c00ac0();

void* FUN_14203d6e0()
{
    if ((DAT_146577488 & 1) == 0)
    {
        DAT_146577488 = DAT_146577488 | 1;
        DAT_146577480 = DAT_142eae4e8;
        FUN_142936bcc(FUN_142c00ac0);
    }
    return &DAT_146577480;
}
}   // namespace f4m_14203d6e0

// @f4 0x14203d780
namespace f4m_14203d780 {
namespace Scaleform {
class Event {
public:
    virtual bool IsSignaled() const;
};
}

bool Scaleform::Event::IsSignaled() const
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace f4m_14203d780

// @f4 0x14203d790
namespace f4m_14203d790 {
// src: PC_PDB_2019 0x14203d790

namespace Scaleform
{
class Semaphore
{
public:
    virtual bool IsSignaled() const;

private:
    // The queue header is not described by the shared headers; the counters the
    // state is derived from sit behind it. They are read by other threads.
    unsigned char m_queueHeader[0x18];
    volatile int m_count;
    volatile int m_limit;
};
}

bool Scaleform::Semaphore::IsSignaled() const
{
    return m_count - m_limit > 0;
}
}   // namespace f4m_14203d790

// @f4 0x14203d7a0
namespace f4m_14203d7a0 {
namespace Scaleform
{

// Stand-ins for the Scaleform::Kernel types that are not in the shared headers
// (Q5 debt).  The sizes follow the 2019-10-20 symbols: Waitable occupies 24
// bytes and AcquireInterface 8, so the derived fields land at 0x20 and 0x28.
class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

class Waitable
{
public:
    virtual ~Waitable();

    // Returns 1 if the object is currently signaled.
    virtual bool IsSignaled() const;

protected:
    void* pHandlers;      // HandlerArray*, only allocated for multi-wait objects
    int   aiWaitState[2]; // wait bookkeeping the symbols do not name
};

class Semaphore : public Waitable, public AcquireInterface
{
protected:
    int MaxValue;
    volatile int Value;
    // the value mutex and wait condition follow, not read here

public:
    int GetMaxValue() const;
    int GetValue() const;
    int GetAvailable() const { return MaxValue - Value; }
};

// Waitable increment semaphore acquire interface: can be used to acquire
// multiple values of a semaphore at the same time.
class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
{
    Semaphore* pSemaphore;
    int Count;

public:
    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Waitable implementation
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

// src: PC_PDB_2019 0x14203d7a0
bool SemaphoreWaitableIncrement::IsSignaled() const
{
    if (!pSemaphore) {
        return 0;
    }

    return pSemaphore->GetAvailable() >= Count;
}

}
}   // namespace f4m_14203d7a0

// @f4 0x14203d7d0
namespace f4m_14203d7d0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203d7d0()
{
    return true;
}
}   // namespace f4m_14203d7d0

// @f4 0x14203d7e0
namespace f4m_14203d7e0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203d7e0()
{
    return true;
}
}   // namespace f4m_14203d7e0

// @f4 0x14203d9b0
namespace f4m_14203d9b0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

class function;

namespace Scaleform {
class Waitable
{
public:
    class HandlerStruct
    {
    public:
        function* Handler;
        void* pUserData;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14203d9b0
template <>
void ArrayData<Scaleform::Waitable::HandlerStruct, AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, true>>::PushBack(Scaleform::Waitable::HandlerStruct const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_14203d9b0

// @f4 0x14203da70
namespace f4m_14203da70 {
struct Manager_14203f030;

extern Manager_14203f030* DAT_146577eb0;

void FUN_14211e360(void* object);

struct Recycler_14203da70
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

struct CountedObject_14203da70
{
    long refCount;
    void* next;
};

void FUN_14203da70(CountedObject_14203da70* object)
{
    if (_InterlockedDecrement(&object->refCount) != 0 || object == 0)
        return;

    FUN_14211e360((uint8_t*)object + 0x20);

    void* next = object->next;
    if (next != 0)
    {
        Recycler_14203da70* recycler = (Recycler_14203da70*)DAT_146577eb0;
        recycler->unk60(next);
    }

    Recycler_14203da70* recycler = (Recycler_14203da70*)DAT_146577eb0;
    recycler->unk60(object);
}
}   // namespace f4m_14203da70

// @f4 0x14203dac0
namespace f4m_14203dac0 {
// Empty stub: returns immediately without touching any state.
void FUN_14203dac0() {
}
}   // namespace f4m_14203dac0

// @f4 0x14203dbb0
namespace f4m_14203dbb0 {
namespace Scaleform {
namespace Waitable {
struct HandlerStruct_03dbb0 {
    uint8_t data[16];
};
}

template <class T, int N>
struct AllocatorGH_03dbb0 {
};

template <uint32_t A, uint32_t B, bool C>
struct ArrayConstPolicy_03dbb0 {
};

template <class T, class A, class P>
struct ArrayData_03dbb0 {
    T* data;
    uint64_t size;
};

template <class D>
struct ArrayBase {
    D Data;

    void RemoveAt(unsigned __int64 index);
};
}

void FUN_14203def0(Scaleform::ArrayData_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, Scaleform::AllocatorGH_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, 2>, Scaleform::ArrayConstPolicy_03dbb0<0, 16, true> >* data, uint64_t count);
void FUN_142936d6e(void* dest, const void* src, size_t count);

// src: PC_PDB_2019 0x14203dbb0
void Scaleform::ArrayBase<Scaleform::ArrayData_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, Scaleform::AllocatorGH_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, 2>, Scaleform::ArrayConstPolicy_03dbb0<0, 16, true> > >::RemoveAt(unsigned __int64 index)
{
    uint64_t remaining = Data.size;
    if (remaining == 1) {
        FUN_14203def0(&Data, 0);
        return;
    }
    uint8_t* dest = reinterpret_cast<uint8_t*>(Data.data) + (index << 4);
    remaining = remaining - index - 1;
    FUN_142936d6e(dest, dest + 16, remaining << 4);
    --Data.size;
}
}   // namespace f4m_14203dbb0

// @f4 0x14203dd20
namespace f4m_14203dd20 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

// In-image C runtime memmove.
extern "C" void* FUN_142936d6e(void* destination, const void* source, size_t byteCount);

namespace Scaleform
{
class Waitable;
}
extern "C" void FUN_14203def0(void* handlerArrayData, uint64_t newSize);

namespace Scaleform
{
class Lock
{
public:
    void* pDebugInfo;
    int32_t iLockCount;
    int32_t iRecursionCount;
    void* hOwningThread;
    void* hLockSemaphore;
    uint64_t uiSpinCount;

    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }

    class Locker
    {
    public:
        Lock* pLock;

        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

class Waitable
{
public:
    typedef void (*WaitHandler)(void*);

    struct HandlerStruct
    {
        WaitHandler Handler;
        void* pUserData;

        bool Matches(WaitHandler handler, void* pdata) const { return Handler == handler && pUserData == pdata; }
    };

    struct HandlerArrayData
    {
        HandlerStruct* Data;
        uint64_t Size;
        uint64_t Capacity;

        uint64_t GetSize() const { return Size; }
        void RemoveAt(uint64_t index)
        {
            if (Size == 1)
            {
                FUN_14203def0(this, 0);
            }
            else
            {
                FUN_142936d6e(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(HandlerStruct));
                --Size;
            }
        }
    };

    struct HandlerArray
    {
        void* pVtable;
        HandlerArrayData Handlers;
        Lock HandlersLock;
    };

    void* pVtable;
    int32_t iRefCount;
    HandlerArray* pHandlers;

    bool RemoveWaitHandler(WaitHandler handler, void* pdata);
};
}

// src: PC_PDB_2019 0x14203dd20
bool Scaleform::Waitable::RemoveWaitHandler(WaitHandler handler, void* pdata)
{
    if (!pHandlers)
        return false;

    bool removed = false;
    Lock::Locker locker(&pHandlers->HandlersLock);

    for (uint32_t i = 0; i < pHandlers->Handlers.GetSize(); i++)
    {
        if (pHandlers->Handlers.Data[i].Matches(handler, pdata))
        {
            pHandlers->Handlers.RemoveAt(i);
            removed = true;
            break;
        }
    }
    return removed;
}
}   // namespace f4m_14203dd20

// @f4 0x14203de00
namespace f4m_14203de00 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

class function;

namespace Scaleform {
class Waitable
{
public:
    class HandlerStruct
    {
    public:
        function* Handler;
        void* pUserData;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14203de00
template <>
void ArrayDataBase<Scaleform::Waitable::HandlerStruct, AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Waitable::HandlerStruct, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Waitable::HandlerStruct*)Allocator::Realloc(Data, sizeof(Scaleform::Waitable::HandlerStruct) * newCapacity);
        } else {
            Data = (Scaleform::Waitable::HandlerStruct*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Waitable::HandlerStruct) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14203de00

// @f4 0x14203deb0
namespace f4m_14203deb0 {
struct Object;

struct Object
{
    bool pad0[0x20];
    volatile bool State;
    volatile bool Temporary;
    bool pad22[0x6];
    unsigned char m28;
};

extern "C" void FUN_14203f5b0(void*);
extern "C" void FUN_142040300(void*);

void FUN_14203deb0(Object* apArg1)
{
    FUN_14203f5b0((uint8_t*)apArg1 + 0x28);
    apArg1->State = false;
    apArg1->Temporary = false;
    FUN_142040300((uint8_t*)apArg1 + 0x28);
}
}   // namespace f4m_14203deb0

// @f4 0x14203def0
namespace f4m_14203def0 {
struct Element_14203def0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
};

struct Object_14203def0 {
    Element_14203def0* data;         
    uint64_t size;                   
    uint64_t capacity;               
};

void FUN_14203de00(Object_14203def0* array, Object_14203def0* context, uint64_t capacity);

void FUN_14203def0(Object_14203def0* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;

    if (newSize < oldSize)
    {
        if (newSize < array->capacity / 2)
            FUN_14203de00(array, array, newSize);
    }
    else
    {
        if (newSize > array->capacity)
            FUN_14203de00(array, array, newSize + newSize / 4);
    }

    array->size = newSize;

    if (newSize > oldSize)
    {
        Element_14203def0* element = array->data + oldSize;
        uint64_t count = newSize - oldSize;
        for (; count != 0; --count)
        {
            if (element)
            {
                element->unk00 = 0;
                element->unk08 = 0;
            }
            ++element;
        }
    }
}
}   // namespace f4m_14203def0

// @f4 0x14203df80
namespace f4m_14203df80 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_14203de00(ArrData* self, void* heap, uint64_t newCap);

// src: PC_PDB_2019 0x14203df80
void target_14203df80(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_14203de00(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_14203de00(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_14203df80

// @f4 0x14203dfe0
namespace f4m_14203dfe0 {
// Same code as 0x142730650 (matched). Original name unknown.

void FUN_14203d340(void* apObject);

void FUN_14203dfe0(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x10);
	if (pObject)
		FUN_14203d340(pObject);
}
}   // namespace f4m_14203dfe0
