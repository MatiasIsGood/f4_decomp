// src/f4staging/f4blk_141db0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141db9050
namespace f4m_141db9050 {
struct Object;
struct Local8;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
void FUN_141db90b0(Object*, void*, unsigned int);

void FUN_141db9050(Object* apThis, unsigned char auiArg1)
{
	Local8 kLocal8;
	unsigned int r0 = (unsigned int)GetCurrentThreadId();
	kLocal8.u0 = (unsigned int)r0;
	if (!apThis->u20)
	{
	FUN_141db90b0(apThis, &kLocal8, (unsigned char)((unsigned char)auiArg1));
	}
}
}   // namespace f4m_141db9050

// @f4 0x141db90a0
namespace f4m_141db90a0 {
int FUN_141db90a0(void* self) { return 6; }
}   // namespace f4m_141db90a0

// @f4 0x141db9460
namespace f4m_141db9460 {
struct Object
{
	char pad00[0x20];
	unsigned int u20;
};
void FUN_1418eef20(Object* apThis);

Object* FUN_141db9460(Object* apThis)
{
	FUN_1418eef20(apThis);
	apThis->u20 = 0xf;
	return apThis;
}
}   // namespace f4m_141db9460

// @f4 0x141db9500
namespace f4m_141db9500 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_141db9500()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x350);
}
}   // namespace f4m_141db9500

// @f4 0x141db9530
namespace f4m_141db9530 {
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
void* FUN_141db9530(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141db9530

// @f4 0x141db9560
namespace f4m_141db9560 {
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
void FUN_141db9560(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x350);
    }
}
}   // namespace f4m_141db9560

// @f4 0x141db95a0
namespace f4m_141db95a0 {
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
void FUN_141db95a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141db95a0

// @f4 0x141db95f0
namespace f4m_141db95f0 {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int DAT_145b02960;
extern void* DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* FUN_141db95f0(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x38;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(DAT_145b02960);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141db95f0

// @f4 0x141db9650
namespace f4m_141db9650 {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int DAT_145b02960;
void FUN_1418ef120();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 FUN_141db9650(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	FUN_1418ef120();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(DAT_145b02960);
	r1->p58->V2(auiArg0, 0x350);
	}
	}
	return auiArg0;
}
}   // namespace f4m_141db9650

// @f4 0x141db96a0
namespace f4m_141db96a0 {
// src: PC_PDB_2019 0x141db96a0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
extern unsigned long DAT_145b02960;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkThreadPool : public hkReferencedObject
{
public:
    virtual ~hkThreadPool() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkThreadPool) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141db96a0(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkThreadPool::FUN_141db96a0(unsigned int auiFlags)
{
    this->hkThreadPool::~hkThreadPool();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141db96a0

// @f4 0x141db9700
namespace f4m_141db9700 {
// Same code as 0x140390920 (matched). Original name unknown.
extern void FUN_1418efc60(void* context, bool flag);
void FUN_141db9700(void* context)
{
    FUN_1418efc60(context, true);
}
}   // namespace f4m_141db9700

// @f4 0x141db9710
namespace f4m_141db9710 {
class hkTaskQueue { public: enum WaitingMode : int; void processTasks(WaitingMode); };
struct QueueOptions { hkTaskQueue* queue; hkTaskQueue::WaitingMode mode; };

void FUN_141db9710(const QueueOptions* options)
{
    options->queue->processTasks(options->mode);
}
}   // namespace f4m_141db9710

// @f4 0x141db9720
namespace f4m_141db9720 {
class bhkThreadPool;

// src: RTTI (slot 10 of bhkThreadPool's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141db9720(bhkThreadPool* object)
{
}
}   // namespace f4m_141db9720

// @f4 0x141db9730
namespace f4m_141db9730 {
class bhkThreadPool;

// src: RTTI (slot 11 of bhkThreadPool's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141db9730(bhkThreadPool* object)
{
}
}   // namespace f4m_141db9730

// @f4 0x141db9740
namespace f4m_141db9740 {
class bhkThreadPool;

// src: RTTI (slot 12 of bhkThreadPool's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141db9740(bhkThreadPool* object)
{
}
}   // namespace f4m_141db9740

// @f4 0x141db9750
namespace f4m_141db9750 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int FUN_141db9750(const UnknownRecord* record)
{
    return record->unk34;
}
}   // namespace f4m_141db9750

// @f4 0x141db9760
namespace f4m_141db9760 {
extern bool FUN_141b50580(void* object);
extern bool FUN_141b50540(void* object);

// src: reasoned name; reports when either required child condition is not satisfied.
bool HasUnsatisfiedChildCondition(void* owner)
{
    void* child = *reinterpret_cast<void**>(static_cast<char*>(owner) + 0x20);
    if (FUN_141b50580(child)) {
        child = *reinterpret_cast<void**>(static_cast<char*>(owner) + 0x20);
        if (FUN_141b50540(child))
            return false;
    }
    return true;
}
}   // namespace f4m_141db9760

// @f4 0x141db97a0
namespace f4m_141db97a0 {
// src: PC_PDB_2019 0x141db97a0
// bhkThreadPool::processJobQueue(hkJobQueue* apJobQueue, hkJobType)

struct hkJobQueue;
enum hkJobType { HK_JOBTYPE_DUMMY = 0 };

namespace BSJobs {
struct JobList { bool IsSubmitted() const; };
}
extern "C" {
    void FUN_141b503d0(BSJobs::JobList*, void (*)(void*), void*, const char*);
    void FUN_141b50500(BSJobs::JobList*, hkJobQueue*, bool);
    void FUN_141b50520(BSJobs::JobList*);
    void DAT_141db9700(void*);
}

struct BSNonReentrantSpinLock { volatile long m_lock; };

struct hkThreadPool {
    void* m_vtable;                          // +0x00
    void* m_taskQueueArgs[2];                // +0x08
    BSJobs::JobList* pJobList;               // +0x20
    void* pWaitJobListEventFlag;             // +0x28
    BSNonReentrantSpinLock JobListProtect;   // +0x30
    unsigned int uiNumThreads;               // +0x34
};

struct bhkThreadPool : hkThreadPool {
    virtual void processJobQueue(hkJobQueue*, hkJobType);
};

struct LockRef { BSNonReentrantSpinLock* p; };
struct Retry { unsigned int n; };

void bhkThreadPool::processJobQueue(hkJobQueue* apJobQueue, hkJobType) {
    LockRef lock = { &JobListProtect };
    Retry retry = { 0 };
    while (_InterlockedCompareExchange(&lock.p->m_lock, 1, 0) != 0) {
        if (retry.n < 10000) { ++retry.n; Sleep(0); }
        else Sleep(1);
    }
    _mm_mfence();

    if (pJobList->IsSubmitted())
        FUN_141b50520(pJobList);

    for (unsigned int i = 0; i < uiNumThreads; ++i)
        FUN_141b503d0(pJobList, &DAT_141db9700, apJobQueue, 0);
    FUN_141b50500(pJobList, 0, false);

    if (lock.p) { _mm_mfence(); _InterlockedExchange(&lock.p->m_lock, 0); }
}
}   // namespace f4m_141db97a0

// @f4 0x141db9870
namespace f4m_141db9870 {
extern unsigned char DAT_141db9710[];
extern void (*DAT_142c175b8)(int);
void FUN_141b503d0(__int64, __int64, __int64, int);
void FUN_141b50500(__int64, int, int);
void FUN_141b50520(__int64);
__int64 FUN_141b50580(__int64);

struct SpLk46 { volatile long l; void Lock() throw() { unsigned int n = 0; while (_InterlockedCompareExchange(&l, 1, 0) != 0) { if (n < 10000) { ++n; DAT_142c175b8(0); } else { DAT_142c175b8(1); } } _mm_mfence(); } void Unlock() throw() { _mm_mfence(); _InterlockedExchange(&l, 0); } }; void FUN_141db9870(__int64 a0, __int64 a1, int a2)
{
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    struct { __int64 rz_v; } v1012;
    unsigned int v1013;
    ;
    unsigned int v1015;
    ;
    ;
    __int64 v1031;
    __int64 v1036;
    __int64 v1045;
    struct { unsigned int rz_v; } v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    unsigned int v1062;
    __int64 v1076;
    unsigned int v1077;
    unsigned int v1078;
    int v1092;
    ;
    ;
    ;
    __int64 t26;
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (unsigned int)((unsigned int)(a2));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a0));
    v1012.rz_v = (__int64)((__int64)(a0) + (__int64)48);
    v1013 = (unsigned int)((unsigned int)0);
    
    v1015 = (unsigned int)((int)1);
    
    ((SpLk46*)(v1012.rz_v))->Lock();
    
        
            
                
                
            
                
            
            
            
            
            
        
    
    
    v1031 = (__int64)(*(__int64*)((char*)(v1011) + 32));
    v1036 = (__int64)FUN_141b50580((__int64)(v1031));
    if ((unsigned char)(v1036) != (unsigned char)0) {
        v1045 = (__int64)(*(__int64*)((char*)(v1011) + 32));
        FUN_141b50520((__int64)(v1045));
    }
    v1058.rz_v = (unsigned int)(v1008);
    *(__int64*)((char*)(v1011) + 16) = (__int64)(v1010);
    *(int*)((char*)(v1011) + 24) = (int)(v1009);
    if ((unsigned int)*(int*)((char*)(v1011) + 52) > v1058.rz_v) {
        do {
            v1059 = (__int64)(*(__int64*)((char*)(v1011) + 32));
            v1060 = (__int64)(v1011 + (__int64)16);
            v1061 = (__int64)((__int64)DAT_141db9710);
            v1062 = (unsigned int)((unsigned int)0);
            FUN_141b503d0((__int64)(v1059), (__int64)(v1061), (__int64)(v1060), (int)((int)(v1062)));
            v1058.rz_v = (unsigned int)(v1058.rz_v + (unsigned int)1);
        } while (v1058.rz_v < (unsigned int)*(int*)((char*)(v1011) + 52));
    }
    v1076 = (__int64)(*(__int64*)((char*)(v1011) + 32));
    v1077 = (unsigned int)((unsigned int)0);
    v1078 = (unsigned int)((unsigned int)0);
    FUN_141b50500((__int64)(v1076), (int)((int)(v1078)), (int)((int)(v1077)));
    if (v1012.rz_v != (__int64)0) {
        _mm_mfence();
        t26 = (__int64)((__int64)&*(int*)((char*)(v1012.rz_v)));
        v1092 = (int)_InterlockedExchange((long*)(t26), (long)((int)(v1008)));
    }
    return;
}
}   // namespace f4m_141db9870

// @f4 0x141db9960
namespace f4m_141db9960 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
void FUN_141db9960(UnknownRecord* record, int value)
{
    record->unk34 = value;
}
}   // namespace f4m_141db9960

// @f4 0x141db9970
namespace f4m_141db9970 {
class bhkThreadPool;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

// src: RTTI (slot 7 of bhkThreadPool's vtable); the function's name is not known. Waits without a time limit on the
// pool's event (the handle its +0x28 record holds).
unsigned long FUN_141db9970(bhkThreadPool* object)
{
    void** event = *reinterpret_cast<void***>(reinterpret_cast<char*>(object) + 0x28);
    return WaitForSingleObjectEx(*event, 0xFFFFFFFF, 0);
}
}   // namespace f4m_141db9970

// @f4 0x141db9990
namespace f4m_141db9990 {
// Clears the top bit of each 32-bit lane of the vector (the absolute value of four floats) and returns it.
__m128i FUN_141db9990(const __m128i* value)
{
    return _mm_srli_epi32(_mm_slli_epi32(*value, 1), 1);
}
}   // namespace f4m_141db9990

// @f4 0x141db99b0
namespace f4m_141db99b0 {
extern unsigned int DAT_1465442c0;
void FUN_141db99b0(unsigned int value)
{
    DAT_1465442c0 = value;
}
}   // namespace f4m_141db99b0

// @f4 0x141db99c0
namespace f4m_141db99c0 {
extern unsigned int DAT_1465442c0;
unsigned int FUN_141db99c0()
{
    return DAT_1465442c0;
}
}   // namespace f4m_141db99c0

// @f4 0x141db99d0
namespace f4m_141db99d0 {
// src: PC_PDB_2019 0x141db99d0

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual uint64_t DoWrite(const void* apBuffer, uint32_t auiBytes);

    void Write(const void* apBuffer, uint32_t auiBytes)
    {
        m_uiAbsoluteCurrentPos += DoWrite(apBuffer, auiBytes);
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    virtual ~NiStream();
    uint8_t m_aucHeaderAndState[0x398];
    NiBinaryStream* m_pkOstr;
};

class hkVector4f
{
public:
    hkVector4f(const hkVector4f& arOther) : m_quad(arOther.m_quad) {}

    __m128 m_quad;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    int getSize() const
    {
        return m_size;
    }

    T& operator[](int i)
    {
        return m_data[i];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
inline void NiStreamSaveBinary(NiStream& arStream, const T& arValue)
{
    arStream.m_pkOstr->Write(&arValue, sizeof(T));
}

namespace bhkStream
{
    int SaveBinary(NiStream& arStream, hkArray<hkVector4f, hkContainerHeapAllocator>& arArray)
    {
        int size = arArray.getSize();
        NiStreamSaveBinary(arStream, size);
        int bytesWritten = size * sizeof(hkVector4f);
        for (int i = 0; i < size; ++i)
        {
            hkVector4f vector = arArray[i];
            NiStreamSaveBinary(arStream, vector);
        }
        return bytesWritten;
    }
}
}   // namespace f4m_141db99d0

// @f4 0x141db9a90
namespace f4m_141db9a90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct AllocationContext {
    unsigned int previous;
    void Enter(unsigned int value) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool swap);
    virtual size_t Read(void* destination, size_t size);

    size_t position;
    void ReadBytes(void* destination, size_t size) {
        position += Read(destination, size);
    }
};

class NiStream {
public:
    virtual ~NiStream();
    char m_BSStreamHeader[456];
    char m_kGroups[48];
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    void* m_pkSearchPath;
    char m_kObjects[32];
    char m_kObjectSizes[32];
    char m_kTopObjects[32];
    char m_kFixedStrings[32];
    NiBinaryStream* m_pkIstr;
};
namespace bhkStream {
// src: PC_PDB_2019 0x141db9a90
int LoadBinary(NiStream& arStream, hkArray<hkVector4f, hkContainerHeapAllocator>& arArray)
{
    AllocationContext scope;
    scope.Enter(0x32);
    unsigned int ielements = 0;
    arStream.m_pkIstr->ReadBytes(&ielements, sizeof(ielements));
    arArray.clearAndDeallocate();
    arArray.setSize(static_cast<int>(ielements));
    int bytes = static_cast<int>(ielements * sizeof(hkVector4f));
    for (unsigned int index = 0; index < ielements; ++index)
        arStream.m_pkIstr->ReadBytes(&arArray[index], sizeof(hkVector4f));
    scope.Leave();
    return bytes;
}
}
}   // namespace f4m_141db9a90

// @f4 0x141db9bc0
namespace f4m_141db9bc0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

int FUN_141db9bc0(int64_t argument1,int64_t *argument2)
{
  int value1;
  int64_t *value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int buffer8 [2];
  uint32_t buffer10 [2];

  buffer8[0] = (int)argument2[1];
  value2 = *(int64_t **)(argument1 + 0x3a0);
  value3 = ((Callback3R)(*(uint64_t *)(*value2 + 0x30)))((uint64_t)(value2), (uint64_t)(buffer8), (uint64_t)(4));
  value5 = 0;
  value2[1] = value2[1] + value3;
  value1 = buffer8[0] * 4;
  if (0 < buffer8[0]) {
    value3 = 0;
    do {
      value2 = *(int64_t **)(argument1 + 0x3a0);
      buffer10[0] = *(uint32_t *)(value3 + *argument2);
      value4 = ((Callback3R)(*(uint64_t *)(*value2 + 0x30)))((uint64_t)(value2), (uint64_t)(buffer10), (uint64_t)(4));
      value5 = value5 + 1;
      value3 = value3 + 4;
      value2[1] = value2[1] + value4;
    } while (value5 < buffer8[0]);
  }
  return value1;
}
}   // namespace f4m_141db9bc0

// @f4 0x141db9e00
namespace f4m_141db9e00 {
// src: PC_PDB_2019 0x141db9e00

class hkStructureLayout
{
public:
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };
    hkStructureLayout() throw();
    hkStructureLayout(const LayoutRules& rules) throw();
protected:
    LayoutRules m_rules;
};

class hkPackfileWriter
{
public:
    class AddObjectListener;
    struct Options
    {
        Options()
            : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0)
        {
        }
        unsigned int m_userTag;
        hkStructureLayout m_layout;
        bool m_writeMetaInfo;
        bool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<unsigned short> m_truePredicates;
    };
};

namespace hkSerializeUtil
{
    enum SaveOptionBits
    {
        SAVE_DEFAULT = 0x00,
        SAVE_TEXT_FORMAT = 0x01,
        SAVE_SERIALIZE_IGNORED_MEMBERS = 0x02,
        SAVE_WRITE_ATTRIBUTES = 0x04,
        SAVE_CONCISE = 0x08
    };
    struct SaveOptions : public hkFlags<SaveOptionBits, int>
    {
        SaveOptions(SaveOptionBits b = SAVE_DEFAULT) : hkFlags<SaveOptionBits, int>(b) {}
    };
    hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
        const hkPackfileWriter::Options& opts,
        hkPackfileWriter::AddObjectListener* listener = 0,
        SaveOptions options = SAVE_DEFAULT) throw();
}

class hknpShape;

extern "C" const hkClass* FUN_1414d8420() throw();
extern "C" const hkStructureLayout::LayoutRules DAT_142dca2b8;

class NiBinaryStream
{
public:
    virtual void V00() throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual void V03() throw();
    virtual void V04() throw();
    virtual void V05() throw();
    virtual unsigned __int64 Write(void const* buf, size_t numBytes) throw();
    unsigned __int64 m_uiStreamPos;
    void Save(const void* buf, unsigned int n) { m_uiStreamPos += Write(buf, n); }
};

class NiStream
{
public:
    virtual ~NiStream();
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0A0;
    unsigned __int64 unk0A8;
    unsigned __int64 unk0B0;
    unsigned __int64 unk0B8;
    unsigned __int64 unk0C0;
    unsigned __int64 unk0C8;
    unsigned __int64 unk0D0;
    unsigned __int64 unk0D8;
    unsigned __int64 unk0E0;
    unsigned __int64 unk0E8;
    unsigned __int64 unk0F0;
    unsigned __int64 unk0F8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1A0;
    unsigned __int64 unk1A8;
    unsigned __int64 unk1B0;
    unsigned __int64 unk1B8;
    unsigned __int64 unk1C0;
    unsigned __int64 unk1C8;
    unsigned __int64 unk1D0;
    unsigned __int64 unk1D8;
    unsigned __int64 unk1E0;
    unsigned __int64 unk1E8;
    unsigned __int64 unk1F0;
    unsigned __int64 unk1F8;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    void* m_pkSearchPath;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};


namespace bhkStream { int SaveBinary(NiStream& arStream, hknpShape const* apShape) throw(); }

int bhkStream::SaveBinary(NiStream& arStream, hknpShape const* apShape) throw()
{
    int bytesWritten = 0;
    int isize;

    // Q14: isize is cleared at the start of each branch (the compiler merges the two stores ahead of the test); a single
    // initialiser at the declaration gives a different callee-saved register assignment.
    if (apShape) {
        isize = 0;
        hkPackfileWriter::Options opt;
        {
            hkStructureLayout layout(DAT_142dca2b8);
            opt.m_layout = layout;
        }
        hkArray<char, hkContainerHeapAllocator> tempPackfileBuffer;
        hkOstream out(tempPackfileBuffer);

        hkSerializeUtil::savePackfile(apShape, *FUN_1414d8420(), out.getStreamWriter(), opt);

        isize = tempPackfileBuffer.getSize();
        arStream.m_pkOstr->Save(&isize, sizeof(isize));
        bytesWritten += sizeof(isize);
        if (isize) {
            arStream.m_pkOstr->Save(tempPackfileBuffer.begin(), isize);
            bytesWritten += isize;
        }
    } else {
        isize = 0;
        arStream.m_pkOstr->Save(&isize, sizeof(isize));
        bytesWritten += sizeof(isize);
    }
    return bytesWritten;
}
}   // namespace f4m_141db9e00
