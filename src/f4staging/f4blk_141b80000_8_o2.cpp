// src/f4staging/f4blk_141b80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141b88090
namespace f4m_141b88090 {
// Returns the fixed value 0x5c; what the value means is not known yet.
int FUN_141b88090()
{
    return 0x5c;
}
}   // namespace f4m_141b88090

// @f4 0x141b880a0
namespace f4m_141b880a0 {
// src: reasoned; the global at 0x145c08c40 keeps a pointer at +0x20
struct Manager_145c08c40 {
    char unk00[0x20];
    void* current;  // 20
};

extern Manager_145c08c40* DAT_145c08c40;

// src: reasoned; copies the global manager current pointer into *result. Name unknown.
void FUN_141b880a0(void** result)
{
    *result = DAT_145c08c40->current;
}
}   // namespace f4m_141b880a0

// @f4 0x141b880c0
namespace f4m_141b880c0 {
namespace BSResource
{
class Location;
void RegisterLocation(Location* location, uint32_t priority);
}

struct Holder_141b880c0
{
    char pad00[0x10];
    BSResource::Location* first;    // 0x10
    BSResource::Location* second;   // 0x18
};

extern Holder_141b880c0* DAT_145c08c40;
extern char DAT_145c08c50;

Holder_141b880c0* FUN_141b881d0(void* arg);

void FUN_141b880c0()
{
    Holder_141b880c0* holder = DAT_145c08c40;
    if (!holder)
    {
        holder = FUN_141b881d0(&DAT_145c08c50);
        DAT_145c08c40 = holder;
    }
    BSResource::RegisterLocation(holder->first, 0x100);
    BSResource::RegisterLocation(DAT_145c08c40->second, 0x100);
}
}   // namespace f4m_141b880c0

// @f4 0x141b88110
namespace f4m_141b88110 {
extern "C" void FUN_141b7d1f0(void* self);
extern "C" void* DAT_145c08c40;

extern "C" void FUN_141b88110()
{
    void* obj = DAT_145c08c40;
    FUN_141b7d1f0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18));
    obj = DAT_145c08c40;
    FUN_141b7d1f0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10));
    obj = DAT_145c08c40;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0])(obj, nullptr);
        DAT_145c08c40 = nullptr;
    }
}
}   // namespace f4m_141b88110

// @f4 0x141b881d0
namespace f4m_141b881d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c08c40;
extern const void* const DAT_142e13ca0[];
extern const void* const DAT_142c5bbd8[];

extern "C" void FUN_141b0f450(void*, int*);
extern "C" void* FUN_141b0efd0(void*, size_t, uint32_t, bool);
extern "C" void FUN_141b87fa0(char*, uint32_t);
extern "C" void FUN_141b67c50(char*, uint32_t);
extern "C" void FUN_141b41d40(void*, const char*);
extern "C" void* FUN_141b88730(void*, uint32_t, bool, bool);

struct BSFixedString_141b881d0
{
    uint64_t value;
};

struct LooseFileLocation_141b881d0
{
    const void* vtable;
    uint8_t flag08;
    uint8_t pad09[7];
    BSFixedString_141b881d0 path;
    uint32_t flags;
    uint8_t flag1c;
    uint8_t pad1d[3];
};

struct CacheDrive_141b881d0
{
    uint64_t data[6];
};

namespace BSResource
{
namespace A0x88e34fa2
{
class DefaultLocationData
{
public:
    const void* vtable;
    uint8_t pad08[8];
    LooseFileLocation_141b881d0* modulePath;
    LooseFileLocation_141b881d0* currentDir;
    CacheDrive_141b881d0* cacheDrive;

    DefaultLocationData();
};
}
}

// src: PC_PDB_2019 0x141b881d0
BSResource::A0x88e34fa2::DefaultLocationData::DefaultLocationData()
{
    uint8_t zero = 0;
    char ptempPathA[0x104];

    void* base = (uint8_t*)this + 8;
    if (base)
    {
        base = (uint8_t*)base - 8;
        DAT_145c08c40 = base;
    }
    else
    {
        DAT_145c08c40 = 0;
    }

    modulePath = 0;
    currentDir = 0;
    cacheDrive = 0;
    vtable = DAT_142e13ca0;

    FUN_141b87fa0(ptempPathA, 0x104);
    FUN_141b67c50(ptempPathA, 0x104);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    LooseFileLocation_141b881d0* module = (LooseFileLocation_141b881d0*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    const void* const* looseVtable = DAT_142c5bbd8;
    LooseFileLocation_141b881d0* moduleResult;
    if (module)
    {
        module->flag08 = zero;
        module->vtable = looseVtable;
        FUN_141b41d40(&module->path, ptempPathA);
        module->flags = 0x200;
        module->flag1c = 1;
        moduleResult = module;
    }
    else
    {
        moduleResult = 0;
    }
    modulePath = moduleResult;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    CacheDrive_141b881d0* cache = (CacheDrive_141b881d0*)FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
    CacheDrive_141b881d0* cacheResult;
    if (cache)
    {
        cacheResult = (CacheDrive_141b881d0*)FUN_141b88730(cache, 0x200, false, true);
    }
    else
    {
        cacheResult = 0;
    }
    cacheDrive = cacheResult;

    GetCurrentDirectoryA(0x103, ptempPathA);
    FUN_141b67c50(ptempPathA, 0x104);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    LooseFileLocation_141b881d0* current = (LooseFileLocation_141b881d0*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (current)
    {
        current->flag08 = zero;
        current->vtable = looseVtable;
        FUN_141b41d40(&current->path, ptempPathA);
        current->flags = 0x200;
        current->flag1c = 1;
        currentDir = current;
    }
    else
    {
        currentDir = 0;
    }
}
}   // namespace f4m_141b881d0

// @f4 0x141b883a0
namespace f4m_141b883a0 {
extern "C" void* DAT_142c5bbd8;
extern "C" void FUN_141b41d40(void* self);

struct LooseFileLocation_141b883a0 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[7];
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" LooseFileLocation_141b883a0* FUN_141b883a0(LooseFileLocation_141b883a0* self, uint32_t a2, uint32_t a3, uint8_t a4)
{
    self->unk08 = 0;
    self->vtable = &DAT_142c5bbd8;
    FUN_141b41d40(&self->unk10);
    self->unk18 = a3;
    self->unk1c = a4;
    return self;
}
}   // namespace f4m_141b883a0

// @f4 0x141b88420
namespace f4m_141b88420 {
extern "C" void* DAT_142e13ca0;
extern "C" void* DAT_145c08c40;

struct Cls_141b88420 {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
    void* ptr18;
    void* ptr20;
};

extern "C" void FUN_141b88420(Cls_141b88420* self)
{
    self->vtable = &DAT_142e13ca0;
    if (self->ptr10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr10);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr10, 1);
    }
    if (self->ptr18 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr18);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr18, 1);
    }
    if (self->ptr20 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr20);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(self->ptr20, 1);
    }
    DAT_145c08c40 = nullptr;
}
}   // namespace f4m_141b88420

// @f4 0x141b88480
namespace f4m_141b88480 {
// Reference: saved FNV niobbroot.cpp owned-polymorphic-child deleting destructor. Target adds three owned children and singleton reset.
struct Child {virtual ~Child();};
struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern void* DAT_145c08c40;
extern const unsigned char DAT_142e13ca0[];
namespace BSResource {
// src: RTTI DefaultLocationData in anonymous namespace under BSResource. Explicit ABI view avoids assigning a new anonymous-namespace hash.
struct DefaultLocationData {const void* vtable;void* field8;Child* first;Child* second;Child* third;DefaultLocationData* FUN_141b88480(unsigned);};
DefaultLocationData* DefaultLocationData::FUN_141b88480(unsigned flags){vtable=DAT_142e13ca0;delete first;delete second;delete third;DAT_145c08c40=0;if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}
}   // namespace f4m_141b88480

// @f4 0x141b88550
namespace f4m_141b88550 {
extern unsigned char DAT_145c08c50[];
extern void* DAT_145c08c40;
void* FUN_141b881d0(void*);

void FUN_141b88550()
{
    if (DAT_145c08c40 == 0)
    {
        DAT_145c08c40 = FUN_141b881d0(DAT_145c08c50);
    }
}
}   // namespace f4m_141b88550

// @f4 0x141b88580
namespace f4m_141b88580 {
extern unsigned char DAT_145c08c50[];
extern void* DAT_145c08c40;
void* FUN_141b881d0(void*);

void FUN_141b88580()
{
    if (DAT_145c08c40 == 0)
    {
        DAT_145c08c40 = FUN_141b881d0(DAT_145c08c50);
    }
}
}   // namespace f4m_141b88580

// @f4 0x141b885b0
namespace f4m_141b885b0 {
// BSResource::`anonymous_namespace'::DefaultLocationData: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_DefaultLocationData {
public:
    virtual ~BSResource_Anonymous_namespace_DefaultLocationData();
};

extern BSResource_Anonymous_namespace_DefaultLocationData* g_145c08c40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_DefaultLocationDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DefaultLocationDataSDM::KillSDM()
{
    if (g_145c08c40) {
        g_145c08c40->~BSResource_Anonymous_namespace_DefaultLocationData();
        g_145c08c40 = nullptr;
    }
}
}   // namespace f4m_141b885b0

// @f4 0x141b885e0
namespace f4m_141b885e0 {
// BSResource::`anonymous_namespace'::DefaultLocationData: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_DefaultLocationData {
public:
    virtual ~BSResource_Anonymous_namespace_DefaultLocationData();
};

extern BSResource_Anonymous_namespace_DefaultLocationData* g_145c08c40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::DefaultLocationData,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::DefaultLocationData>>>
struct BSResource_Anonymous_namespace_DefaultLocationDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DefaultLocationDataSDMBase::KillSDM()
{
    if (g_145c08c40) {
        g_145c08c40->~BSResource_Anonymous_namespace_DefaultLocationData();
        g_145c08c40 = nullptr;
    }
}
}   // namespace f4m_141b885e0

// @f4 0x141b88680
namespace f4m_141b88680 {
// The destructor of BSResource::ICacheDriveOp: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
// src: RTTI
class ICacheDriveOp {
public:
    virtual ~ICacheDriveOp();
};
}

BSResource::ICacheDriveOp::~ICacheDriveOp()
{
}
}   // namespace f4m_141b88680

// @f4 0x141b886a0
namespace f4m_141b886a0 {
extern char DAT_145c08c90;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b886a0() const;
};

const void* BGSProcedureRangeExecState::FUN_141b886a0() const
{
    return &DAT_145c08c90;
}
}   // namespace f4m_141b886a0

// @f4 0x141b886b0
namespace f4m_141b886b0 {
// Does nothing (an empty override or callback).
void FUN_141b886b0()
{
}
}   // namespace f4m_141b886b0

// @f4 0x141b886c0
namespace f4m_141b886c0 {
void FUN_141b886c0(const char* apFormat, ...)
{
}
}   // namespace f4m_141b886c0

// @f4 0x141b886e0
namespace f4m_141b886e0 {
bool FUN_141b8f6a0(uint8_t driveIndex);

namespace BSResource
{
// src: RTTI
class CacheDrive
{
public:
    explicit CacheDrive(uint8_t driveIndex);
    virtual ~CacheDrive();

private:
    class Impl; // src: RTTI

    struct ImplHandle // src: reasoned name, handle for the cache implementation
    {
        Impl* impl;

        ImplHandle() : impl(nullptr) {}
    };

    bool mounted; // src: reasoned name, initially clear location state
    ImplHandle impl;
    uint32_t blockSize; // src: reasoned name, default cache block size
    uint64_t cacheSize; // src: reasoned name, initially empty cache
    uint32_t entryCount; // src: reasoned name, initially empty cache
    bool active; // src: reasoned name, initially clear cache state
    bool available; // src: reasoned name, state queried for the drive
};

// src: RTTI class name and constructor initialization
CacheDrive::CacheDrive(uint8_t driveIndex)
    : mounted(false), blockSize(64 * 1024), cacheSize(0), entryCount(0), active(false),
      available(FUN_141b8f6a0(driveIndex))
{
}
}
}   // namespace f4m_141b886e0

// @f4 0x141b88730
namespace f4m_141b88730 {
bool FUN_141b8f6a0(bool enable);

namespace BSResource
{
    class Location
    {
    public:
        Location() : unk08(false) {}

        virtual void* DeleteThis(uint32_t flags);

        bool unk08;  // 08
    };

    class CacheDrive : public Location
    {
    public:
        CacheDrive(uint32_t maxSize, bool readOnly, bool enable);

        virtual void* DeleteThis(uint32_t flags);

        struct Pointer
        {
            Pointer() : object(0) {}

            void* object;
        };

        Pointer unk10;    // 10
        uint32_t unk18;   // 18

        void* unk20;      // 20
        uint32_t unk28;   // 28

        bool unk2C;       // 2C
        bool unk2D;       // 2D
    };

    CacheDrive::CacheDrive(uint32_t maxSize, bool readOnly, bool enable)  // src: RTTI
        : unk18(maxSize), unk20(0), unk28(0), unk2C(readOnly), unk2D(FUN_141b8f6a0(enable))
    {
    }
}
}   // namespace f4m_141b88730

// @f4 0x141b88780
namespace f4m_141b88780 {
extern "C" void* DAT_142e13d48;
extern "C" void* DAT_142c5bb68;
extern "C" void* DAT_142c5bb78;

struct RefCounted_141b88780 {
    void* vtable;
    uint8_t unk08[0x48];
    volatile long refCount;
};

struct Cls_141b88780 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[7];
    RefCounted_141b88780* unk10;
};

extern "C" void FUN_141b88780(Cls_141b88780* self)
{
    self->vtable = &DAT_142e13d48;
    RefCounted_141b88780* p = self->unk10;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    bool flag = self->unk08 != 0;
    self->vtable = &DAT_142c5bb68;
    if (flag) {
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c5bb78)(self);
    }
}
}   // namespace f4m_141b88780

// @f4 0x141b888e0
namespace f4m_141b888e0 {
// src: PC_PDB_2019 0x141b888e0
namespace BSResource {
class CacheDrive {
    struct Impl {
        virtual ~Impl();
        char cacheState[0x48];
        volatile long refCount;
        char workerState[0x1c];
        volatile unsigned status;
        void Pause(bool blocking);
        void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
    };
    char locationBase[16];
    Impl* spImpl;
public:
    void Pause(bool blocking);
};
void CacheDrive::Pause(bool blocking) {
    if (spImpl) {
        if (spImpl->status == 4) {
            Impl* old = spImpl;
            if (old) {
                spImpl = 0;
                old->Release();
            }
        } else
            spImpl->Pause(blocking);
    }
}
}
}   // namespace f4m_141b888e0

// @f4 0x141b88930
namespace f4m_141b88930 {
class Job {
public:
    virtual ~Job();

    void FUN_141b8c970();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    long refCount;
    uint32_t unk54;
    void* unk58;
    void* unk60;
    void* unk68;
    volatile uint32_t state;  // updated atomically by the job threads
};

// Counted pointer to a job.
struct JobPointer {
    void Clear()
    {
        Job* old = object;
        if (old) {
            object = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }

    Job* object;
};

struct JobHandle {
    void* unk00;
    void* unk08;
    JobPointer job;

    void FUN_141b88930();
};

// Drops the job once it has finished (state 4); otherwise signals it.
void JobHandle::FUN_141b88930()
{
    if (job.object) {
        if (job.object->state == 4)
            job.Clear();
        else
            job.object->FUN_141b8c970();
    }
}
}   // namespace f4m_141b88930

// @f4 0x141b88980
namespace f4m_141b88980 {
typedef void* HANDLE;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE, DWORD);
// Object whose flag is raised when the thread is asked to quit.  src: reasoned name
struct Waiter {
    char    pad00[0x38];
    uint8_t flag;       // +0x38
};
struct Thread;
// Virtual table of the thread object (first slot releases it).  src: reasoned name
struct ThreadVtbl {
    void (*destroy)(Thread*, int);
};
// Worker thread.  src: reasoned name
struct Thread {
    ThreadVtbl*      vtbl;        // +0x00
    char             pad08[0x48];
    volatile long    refcount;    // +0x50
    char             pad54[0x0c];
    HANDLE           waitHandle;  // +0x60
    Waiter*          waiter;      // +0x68
    volatile uint32_t state;      // +0x70
};
// Owner of a thread reference.  src: reasoned name
struct Holder {
    char    pad00[0x10];
    Thread* thread;     // +0x10
};
void FUN_141b8c970(Thread*);
void FUN_141b15b20(Thread*);
// Drops one reference to the thread and clears the owner slot.
static __forceinline void ReleaseThread(Thread* t, Holder* h)
{
    if (!t)
        return;
    h->thread = NULL;
    if (_InterlockedDecrement(&t->refcount) == 0)
        return t->vtbl->destroy(t, 1);
    return;
}
// Releases the thread held by the owner, shutting it down when it is
// still running.  src: reasoned name
void FUN_141b88980(Holder* self)
{
    if (!self->thread)
        return;
    if (self->thread->state == 4) {
        ReleaseThread(self->thread, self);
        return;
    }
    // Live thread: signal it, wait for it and shut it down.
    Thread* t = self->thread;
    FUN_141b8c970(t);
    if (t->waiter)
        t->waiter->flag = 1;
    WaitForSingleObject(t->waitHandle, 0xffffffff);
    return FUN_141b15b20(t);
}
}   // namespace f4m_141b88980

// @f4 0x141b88ab0
namespace f4m_141b88ab0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned int m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, void*, void*, unsigned char, __int64);
    virtual int vf4(void*, void*, void*, unsigned char, __int64);
};

extern unsigned char DAT_142d39f98[];
void* FUN_141b41d70(void*, void*, void*);
void* FUN_141b41fe0(void*);

void* FUN_141b88ab0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    void* tmp;
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_142d39f98;
    apArg1->m10 = 0;
    FUN_141b41d70(&apArg1->m18, apArg2, apArg3);
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = apArg3;
    apArg1->m38 = 0;
    apArg1->m40 = 0xffffffff;
    void* result2 = FUN_141b41fe0(apArg2);
    tmp = 0;
    if (result2 != 0)
    {
        int result3 = apArg3->vf4(result2, &apArg1->m20, &tmp, 0, 0);
        if (result3 == 0)
        {
            return apArg1;
        }
    }
    void* result4 = FUN_141b41fe0(apArg2);
    tmp = 0;
    if (result4 != 0)
    {
        apArg3->vf3(result4, &apArg1->m28, &tmp, 0, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b88ab0

// @f4 0x141b88b90
namespace f4m_141b88b90 {
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

template <class T, class RefCountPolicy = void>
class BSTSmartPointer {
public:
    T* m_ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {
    Allocator allocator;
    BSTArrayBase base;

    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

namespace BSResource {
    namespace CacheDrive {
        class Op;

        class Task : public BSIntrusiveRefCounted {
        public:
            virtual ~Task();
            Task(char const* apCleanFilesList);

            BSTArray<BSTSmartPointer<Op, void>, BSTArrayHeapAllocator> Ops;
            const char* pCleanFilesList;
            unsigned int uiMaximumPacketAlign;
            unsigned int uiMaximumBufferSize;
            bool bCancel;
            bool bInitialCachingCompleted;
        };

        // src: PC_PDB_2019 0x141b88b90
        Task::Task(char const* apCleanFilesList)
            : BSIntrusiveRefCounted()
            , Ops()
            , pCleanFilesList(apCleanFilesList)
            , uiMaximumPacketAlign(0)
            , uiMaximumBufferSize(0)
            , bCancel(false)
            , bInitialCachingCompleted(false)
        {
        }
    }
}
}   // namespace f4m_141b88b90

// @f4 0x141b88c00
namespace f4m_141b88c00 {
struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) {
        if (p) {
            p->IncRef();
        }
    }
    template <class T>
    static void Release(T* p) {
        if (p) {
            if (p->DecRef() == 0) {
                delete p;
            }
        }
    }
};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) { R::Acquire(ptr); }
    ~BSTSmartPointer() throw() { R::Release(ptr); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    iterator begin() const { if (!size) return 0; return (T*)data; }
    iterator end() const { if (!size) return 0; return (T*)data + size; }
};

namespace BSResource {

enum ErrorCode {
    kNone = 0
};

struct Info {
    Info() : uiSize(0) {
        memset(&modifyTime, 0, sizeof(modifyTime) + sizeof(createTime));
    }
    uint64_t modifyTime;
    uint64_t createTime;
    uint64_t uiSize;
};

class StreamBase {
public:
    virtual ~StreamBase() throw();
    virtual ErrorCode DoOpen() throw();
    virtual void DoClose() throw();
    virtual uint64_t DoGetKey() const throw();
    virtual ErrorCode DoGetInfo(Info& arInfo) throw();
};

class AsyncStream : public StreamBase {};
class Stream : public StreamBase {};

namespace CacheDrive {

class Op : public BSIntrusiveRefCounted {
public:
    virtual ~Op() throw();
    uint64_t uiSize;
    uint64_t name;
    BSTSmartPointer<AsyncStream> spAsync;
    BSTSmartPointer<Stream> spStream;
};

class Task : public BSIntrusiveRefCounted {
public:
    virtual ~Task() throw();
    virtual void VSlot1() throw();
    virtual void VSlot2() throw();
    void AccumulateTotals(unsigned __int64& arRunningTotal) throw();
private:
    void SortOps() throw();
public:
    BSTArray<BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
    const char* pCleanFilesList;
    unsigned int uiMaximumPacketAlign;
    unsigned int uiMaximumBufferSize;
    bool bCancel;
    bool bInitialCachingCompleted;
};

// src: PC_PDB_2019 0x141b88c00
void Task::AccumulateTotals(unsigned __int64& arRunningTotal) throw()
{
    SortOps();
    arRunningTotal = 0;
    Info sourceInfo;
    struct { BSTSmartPointer<Op>* p; } it = { Ops.begin() }, *pit = &it;
    BSTSmartPointer<Op>* itEnd = Ops.end();
    for (; pit->p != itEnd; ++pit->p) {
        BSTSmartPointer<Op> op(*pit->p);
        StreamBase* stream = op->spAsync.get();
        if (!stream) {
            stream = op->spStream.get();
        }
        if (stream && stream->DoGetInfo(sourceInfo) == kNone) {
            op->uiSize = sourceInfo.uiSize;
            arRunningTotal += sourceInfo.uiSize;
        }
    }
    VSlot2();
}

}
}
}   // namespace f4m_141b88c00

// @f4 0x141b88cf0
namespace f4m_141b88cf0 {
uint64_t FUN_141b8af10(uint64_t, uint64_t);

void FUN_141b88cf0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    outputValue1 = value2;
    FUN_141b8af10(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace f4m_141b88cf0
