// src/f4staging/f4blk_141b00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <winsock2.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <functional>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>

// @f4 0x141b0a150
namespace f4m_141b0a150 {
extern unsigned DAT_143846ff4;  // BSSocketError::WOULDBLOCK.PlatformCode
extern unsigned DAT_143846ffc;  // BSSocketError::CONNRESET.PlatformCode
extern unsigned DAT_143847000;  // BSSocketError::TIMEDOUT.PlatformCode
extern unsigned DAT_145c05e64;  // BSSocketError::NONE.PlatformCode

// src: PDB 1.10.155
class BSSocketError
{
public:
    BSSocketError() {}
    BSSocketError(const BSSocketError& other) : PlatformCode(other.PlatformCode) {}

    int PlatformCode;
};

// src: PDB 1.10.155
class BSUDPSocket
{
public:
    BSSocketError Receive(char* buffer, int length, unsigned __int64& bytesReceived, sockaddr_in& clientAddr) const;

    void* m_handle;  // 0x00
};

// src: PC_PDB_2019 0x141b0a150
class BSCompanionAutodiscover
{
public:
    void Run();
    void RespondToRequest(const sockaddr_in& clientAddr) const;

private:
    void* m_vftable;            // 0x00
    char m_singleton[8];        // 0x08
    BSUDPSocket Socket;         // 0x10
    char m_thread[0x60];        // 0x18
    bool bShouldRun;            // 0x78
    volatile bool bIsBusy;      // 0x79
};

void BSCompanionAutodiscover::Run()
{
    if (!bShouldRun)
        return;

    sockaddr_in clientAddr;
    char buffer[128];
    unsigned __int64 bytesReceived;

    while (bShouldRun)
    {
        bytesReceived = 0;

        int platformCode;

        do
        {
            platformCode = Socket.Receive(buffer, 128, bytesReceived, clientAddr).PlatformCode;

            if (!bShouldRun)
                return;
        }
        while (DAT_145c05e64 != platformCode
               && (DAT_143846ff4 == platformCode || DAT_143847000 == platformCode
                   || DAT_143846ffc == platformCode));

        if (!bShouldRun)
            return;

        RespondToRequest(clientAddr);
    }
}
}   // namespace f4m_141b0a150

// @f4 0x141b0a220
namespace f4m_141b0a220 {
void FUN_141b0a150();

int FUN_141b0a220()
{
    FUN_141b0a150();
    return 0;
}
}   // namespace f4m_141b0a220

// @f4 0x141b0a320
namespace f4m_141b0a320 {
extern "C" void* DAT_142e0a538;
extern "C" void FUN_141b159c0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" void* DAT_145aa46f0;

struct BSCompanionAutodiscover_141b0a320 {
    void* vtable;
    uint64_t unk08[2];
    uint64_t unk18;
};

extern "C" BSCompanionAutodiscover_141b0a320* FUN_141b0a320(BSCompanionAutodiscover_141b0a320* self, uint32_t flags)
{
    self->vtable = &DAT_142e0a538;
    FUN_141b159c0(&self->unk18);
    DAT_145aa46f0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b0a320

// @f4 0x141b0a390
namespace f4m_141b0a390 {
extern const unsigned char DAT_142e0a538[];
extern unsigned char DAT_145b59770[];
extern unsigned char DAT_145b59780[];
extern unsigned char DAT_145aa46f0[];
extern unsigned char DAT_145b59788[];
extern unsigned char DAT_145b597e8[];

void FUN_141b67400(void*);
unsigned char* FUN_141b09c40(unsigned char*);

void* FUN_141b0a390(void* apArg1)
{
    void* __restrict instance = DAT_145b59770;
    void* vftable = const_cast<unsigned char*>(DAT_142e0a538);
    void* __restrict threadData = DAT_145b59780;
    *reinterpret_cast<void**>(DAT_145aa46f0) = instance;
    *reinterpret_cast<void**>(instance) = vftable;
    FUN_141b67400(threadData);
    FUN_141b09c40(DAT_145b59788);
    *reinterpret_cast<char*>(DAT_145b597e8) = 0;
    return instance;
}
}   // namespace f4m_141b0a390

// @f4 0x141b0a3f0
namespace f4m_141b0a3f0 {
extern "C" void* DAT_142e0a538;
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145b59770;
extern "C" char DAT_145b59780;
extern "C" char DAT_145b59788;
extern "C" uint8_t DAT_145b597e8;
extern "C" void FUN_141b67400(void* self);
extern "C" void FUN_141b09c40(void* self);

extern "C" void FUN_141b0a3f0()
{
    if (DAT_145aa46f0 != nullptr) {
        return;
    }
    void* rbx = &DAT_145b59770;
    DAT_145aa46f0 = rbx;
    DAT_145b59770 = &DAT_142e0a538;
    FUN_141b67400(&DAT_145b59780);
    FUN_141b09c40(&DAT_145b59788);
    DAT_145aa46f0 = rbx;
    DAT_145b597e8 = 0;
}
}   // namespace f4m_141b0a3f0

// @f4 0x141b0a450
namespace f4m_141b0a450 {
extern "C" void* DAT_142e0a538;
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145b59770;
extern "C" char DAT_145b59780;
extern "C" char DAT_145b59788;
extern "C" uint8_t DAT_145b597e8;
extern "C" void FUN_141b67400(void* self);
extern "C" void FUN_141b09c40(void* self);

extern "C" void FUN_141b0a450()
{
    if (DAT_145aa46f0 != nullptr) {
        return;
    }
    void* rbx = &DAT_145b59770;
    DAT_145aa46f0 = rbx;
    DAT_145b59770 = &DAT_142e0a538;
    FUN_141b67400(&DAT_145b59780);
    FUN_141b09c40(&DAT_145b59788);
    DAT_145aa46f0 = rbx;
    DAT_145b597e8 = 0;
}
}   // namespace f4m_141b0a450

// @f4 0x141b0a4b0
namespace f4m_141b0a4b0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145aa46f0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141b0a4b0() {
    if (DAT_145aa46f0) {
        DAT_145aa46f0->Destroy(false);
        DAT_145aa46f0 = nullptr;
    }
}
}   // namespace f4m_141b0a4b0

// @f4 0x141b0a4e0
namespace f4m_141b0a4e0 {
// BSCompanionAutodiscover: the singleton object (destroyed through its virtual destructor).
class BSCompanionAutodiscover {
public:
    virtual ~BSCompanionAutodiscover();
};

extern BSCompanionAutodiscover* g_145aa46f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>
struct BSCompanionAutodiscoverSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSCompanionAutodiscoverSDMBase::KillSDM()
{
    if (g_145aa46f0) {
        g_145aa46f0->~BSCompanionAutodiscover();
        g_145aa46f0 = nullptr;
    }
}
}   // namespace f4m_141b0a4e0

// @f4 0x141b0a550
namespace f4m_141b0a550 {
extern "C" void* DAT_142e0a570;
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct BSByteBuffer_141b0a550 {
    void* vftable;
    uint8_t unk08[8];
    float unk10;
    uint8_t unk14[4];
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" BSByteBuffer_141b0a550* FUN_141b0a550(BSByteBuffer_141b0a550* self, uint64_t size, float f, const void* str)
{
    self->vftable = &DAT_142e0a570;
    FUN_141b41d70(&self->unk08, str);
    self->unk10 = f;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, size, false, false);
    self->unk20 = size;
    self->unk28 = 0;
    self->unk18 = mem;
    return self;
}
}   // namespace f4m_141b0a550

// @f4 0x141b0a5e0
namespace f4m_141b0a5e0 {
// A byte buffer: a vtable word, an inline subobject at +0x08 and the heap block
// that backs the bytes at +0x18.  src: RTTI (class key ??_7BSByteBuffer@@6B@)
struct BSByteBuffer
{
    void* vtable;                     // 0x00
    unsigned char subobject08[0x10];  // 0x08
    void* block;                      // 0x18

    ~BSByteBuffer();
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" unsigned char DAT_142e0a570[];  // src: RTTI - BSByteBuffer's vtable
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void FUN_141b0f2e0(void* heap, void* block, int32_t mode);
extern "C" void FUN_141b41e60(void* object);

// Restores the buffer's vtable, returns the heap block and destroys the inline
// subobject.
// src: RTTI (class key ??_7BSByteBuffer@@6B@)
BSByteBuffer::~BSByteBuffer()
{
    void* block = this->block;
    this->vtable = DAT_142e0a570;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, block, 0);
    FUN_141b41e60(this->subobject08);
}
}   // namespace f4m_141b0a5e0

// @f4 0x141b0a730
namespace f4m_141b0a730 {
uint64_t FUN_141b0a7d0(uint64_t, uint64_t);

uint32_t FUN_141b0a730(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b0a7d0(arg1, arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint32_t callResult2 = static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>((value3 + value5)), static_cast<size_t>((value2 - value4)), reinterpret_cast<const void*>(arg2), static_cast<size_t>(arg3)));
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + arg3);
    return callResult2;
}
}   // namespace f4m_141b0a730

// @f4 0x141b0a790
namespace f4m_141b0a790 {
void FUN_141b0a790(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x28) = 0;
}
}   // namespace f4m_141b0a790

// @f4 0x141b0a7a0
namespace f4m_141b0a7a0 {
uint32_t FUN_141b0a7a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    return static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg2), static_cast<size_t>(arg3), reinterpret_cast<const void*>(value2), static_cast<size_t>((arg3 < value1) ? arg3 : value1)));
}
}   // namespace f4m_141b0a7a0

// @f4 0x141b0a880
namespace f4m_141b0a880 {
struct Object;

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e0a580[];
void FUN_141b0f450(void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);
unsigned __int64 FUN_141b41fe0(void*);
void FUN_141b15d80(void*, unsigned __int64);

void FUN_141b0a880(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u20 + auiArg1;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(v0, 0, false);
	memcpy_s((void*)r1, v0, (const void*)apThis->u18, apThis->u20);
	unsigned __int64 v1 = apThis->u18;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	apThis->u18 = r1;
	apThis->u20 = v0;
	unsigned __int64 r5 = FUN_141b41fe0(&apThis->k8);
	FUN_141b15d80(DAT_142e0a580, r5);
}
}   // namespace f4m_141b0a880

// @f4 0x141b0a970
namespace f4m_141b0a970 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_141b0a970(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141b0a970

// @f4 0x141b0a9a0
namespace f4m_141b0a9a0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_141b0a9a0();
};

void ObjectStub::FUN_141b0a9a0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_141b0a9a0

// @f4 0x141b0a9f0
namespace f4m_141b0a9f0 {
// Invokes the stored callable with the two values.
// src: reasoned name
void FUN_141b0a9f0(std::function<void(void* const&, void* const&)>* handler,
                   void* aFirst, void* aSecond)
{
    (*handler)(aFirst, aSecond);
}
}   // namespace f4m_141b0a9f0

// @f4 0x141b0aa30
namespace f4m_141b0aa30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0a570[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

Object* FUN_141b0aa30(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142e0a570;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value, 0);
    FUN_141b41e60(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b0aa30

// @f4 0x141b0ab00
namespace f4m_141b0ab00 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_141b0ab00(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141b0ab00

// @f4 0x141b0ab70
namespace f4m_141b0ab70 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* apAttributes, long aiInitialCount,
                                                                  long aiMaximumCount, const char* apName);

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int32_t* apState);
void* FUN_141b0efd0(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* GameHeapAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, auiSize, 0, false);
}

extern SettingT<INISettingCollection> iReceiveBufferInitialSize;
extern const float DAT_142e0a564;
extern const BSFixedString DAT_145b597f0;

// A spin lock that starts out unowned.
struct BSSpinLockInit : public BSSpinLock {
    BSSpinLockInit()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class BSPrecisionTimer {
public:
    BSPrecisionTimer() : iStartTime(0), iLastTime(0) {}

    __int64 iStartTime;
    __int64 iLastTime;
};

class BSSemaphore {
public:
    BSSemaphore() : hSemaphore(CreateSemaphoreA(0, 0, 0x400, 0)) {}

    void* hSemaphore;
};

template <class T>
class BSTList {
public:
    BSTList() : pHead(0) {}

    void* pHead;
};

class BSByteBuffer {
public:
    BSByteBuffer(unsigned __int64 auiInitialSize, float afGrowFactor, const BSFixedString& arName);

    uint64_t unk00[6];
};

// The interface of a stored callable, in the order the standard library lays it out.
class ReceiveCallbackBase {
public:
    virtual ReceiveCallbackBase* Copy(void* apWhere) = 0;
    virtual ReceiveCallbackBase* Move(void* apWhere) = 0;
    virtual void Call(unsigned char*& arData, unsigned __int64& arSize, unsigned __int64& arConsumed) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool abDeallocate) = 0;
};

class BSCompanionConnection;

// The dispatch table of the callable that forwards received bytes to its connection.
extern const void* DAT_142e0a6a8[];

struct ReceiveCoreCallable {
    explicit ReceiveCoreCallable(BSCompanionConnection* apOwner) : pOwner(apOwner) {}

    BSCompanionConnection* pOwner;
};

// The start of every stored callable: its dispatch table.
struct ReceiveCoreImplementationBase {
    ReceiveCoreImplementationBase() : pDispatch(DAT_142e0a6a8) {}

    const void* pDispatch;
};

// Holds the callable object itself.
template <class Callable>
struct ReceiveCallableObject {
    template <class Other>
    ReceiveCallableObject(Other&& arValue) : Object(std::forward<Other>(arValue)) {}

    Callable Object;
};

struct ReceiveCoreImplementation : ReceiveCoreImplementationBase {
    explicit ReceiveCoreImplementation(ReceiveCoreCallable&& arCallable)
        : Callee(std::forward<ReceiveCoreCallable>(arCallable))
    {
    }

    ReceiveCallableObject<ReceiveCoreCallable> Callee;
};
// Type-erased receive callback with room for a small callable in place.
class ReceiveFunction {
public:
    ReceiveFunction() : pImplementation(0) {}

    template <class Callable>
    ReceiveFunction& operator=(Callable&& arCallable)
    {
        Tidy();
        Reset(std::forward<Callable>(arCallable));
        return *this;
    }

private:
    bool IsLocal() const { return static_cast<const void*>(pImplementation) == static_cast<const void*>(&Space); }

    void Tidy()
    {
        if (pImplementation) {
            pImplementation->DeleteThis(!IsLocal());
            pImplementation = 0;
        }
    }

    void Reset(ReceiveCoreCallable&& arCallable)
    {
        void* pWhere = &Space;
        ReceiveCoreImplementation* pNew = ::new (pWhere) ReceiveCoreImplementation(std::forward<ReceiveCoreCallable>(arCallable));
        pImplementation = reinterpret_cast<ReceiveCallbackBase*>(pNew);
    }

    uint64_t Space[3];
    ReceiveCallbackBase* pImplementation;
};

namespace Json {
class Value;
}

class BSCompanionConnection {
public:
    struct BSCompanionMessage;

    BSCompanionConnection();
    virtual ~BSCompanionConnection();

    BSPrecisionTimer KeepAliveReceiveTimer;
    BSSpinLockInit SendQueueLock;
    BSTList<BSCompanionMessage> SendQueue;
    BSSpinLockInit ReceptionQueueLock;
    BSTList<Json::Value> ReceptionQueue;
    BSSemaphore SendSemaphore;
    unsigned char* pSendMessageHeader;
    BSByteBuffer ReceiveBuffer;
    ReceiveFunction ReceiveCoreFunc;
};

// src: PC_PDB_2019 0x141b0ab70
BSCompanionConnection::BSCompanionConnection()
    : ReceiveBuffer(iReceiveBufferInitialSize.uValue.u, DAT_142e0a564, DAT_145b597f0)
{
    pSendMessageHeader = static_cast<unsigned char*>(GameHeapAllocate(5));
    ReceiveCoreFunc = ReceiveCoreCallable(this);
}
}   // namespace f4m_141b0ab70

// @f4 0x141b0ac70
namespace f4m_141b0ac70 {
// BSCompanionConnection vftable  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142e0a618[];
// MemoryManager::cbuffer  // src: PDB 1.10.155
extern "C" unsigned char DAT_1438cc980[];
// MemoryManager::uiinitFence  // src: PDB 1.10.155
extern "C" unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f450(void* cbuffer, unsigned int* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void* cbuffer, void* memory, bool zero);
// BSByteBuffer::~BSByteBuffer  // src: PDB 1.10.155
extern "C" void FUN_141b0a5e0(void* buffer);
// Json::Value::~Value  // src: PDB 1.10.155
extern "C" void FUN_14148a8b0(void* value);

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, int count, void* previous);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct BSSemaphore  // src: PDB 1.10.155
{
    void* hSemaphore;
};

struct BSPrecisionTimer  // src: PDB 1.10.155
{
    __int64 iStartTime;
    __int64 iTargetTime;
};

struct BSByteBuffer  // src: PDB 1.10.155
{
    unsigned char opaque[0x30];
};

struct BSCompanionMessage  // src: PDB 1.10.155
{
    unsigned char* pData;
    unsigned __int64 Length;
    signed char Type;
    bool DeleteOnConsume;
};

struct MessageNode  // src: PDB 1.10.155
{
    MessageNode* pNext;
    MessageNode* pPrev;
    BSCompanionMessage Data;
};

struct JsonNode  // src: PDB 1.10.155
{
    JsonNode* pNext;
    JsonNode* pPrev;
    unsigned char Data[0x10];
};

struct CallbackVtbl  // src: PDB 1.10.155
{
    void* copied[4];
    void (*DeleteThis)(void* impl, bool local);
};

struct StoredCallback  // src: PDB 1.10.155
{
    unsigned char opaque[0x18];
    void* _Impl;
};

struct MessageList  // src: PDB 1.10.155
{
    MessageNode* pList;
};

struct JsonList  // src: PDB 1.10.155
{
    JsonNode* pList;
};

struct BSCompanionConnection  // src: PDB 1.10.155
{
    const unsigned char* __vftable;          // 0x00
    BSPrecisionTimer KeepAliveReceiveTimer;  // 0x08
    BSSpinLock SendQueueLock;                // 0x18
    MessageList SendQueue;                   // 0x20
    BSSpinLock ReceptionQueueLock;           // 0x28
    JsonList ReceptionQueue;                 // 0x30
    BSSemaphore SendSemaphore;               // 0x38
    unsigned char* pSendMessageHeader;       // 0x40
    BSByteBuffer ReceiveBuffer;              // 0x48
    StoredCallback ReceiveCoreFunc;          // 0x78

    ~BSCompanionConnection();
};

// First node of a list, or null when the list has no sentinel.  // src: PDB 1.10.155
static inline MessageNode* ListFirst(MessageList* list)
{
    if (list->pList != nullptr)
        return list->pList->pNext;
    return nullptr;
}

// BSCompanionConnection::~BSCompanionConnection  // src: PDB 1.10.155
BSCompanionConnection::~BSCompanionConnection()
{
    BSCompanionConnection* self = this;
    self->__vftable = DAT_142e0a618;
    ReleaseSemaphore(self->SendSemaphore.hSemaphore, 1, nullptr);

    // Free the payload of every sent message that owns its data.
    unsigned char* pData;
    MessageNode* sendList = self->SendQueue.pList;
    MessageNode* node = ListFirst(&self->SendQueue);
    if (node != sendList)
    {
        do
        {
            if (node->Data.DeleteOnConsume)
            {
                pData = node->Data.pData;
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, pData, false);
            }
            node = node->pNext;
        } while (node != self->SendQueue.pList);
    }

    unsigned char* header = self->pSendMessageHeader;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, header, false);

    // Release the stored receive callback.
    StoredCallback* callback = &self->ReceiveCoreFunc;
    void* impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)callback);
        vtbl->DeleteThis(impl, local);
        callback->_Impl = nullptr;
    }
    impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)callback);
        vtbl->DeleteThis(impl, local);
        callback->_Impl = nullptr;
    }

    FUN_141b0a5e0(&self->ReceiveBuffer);
    CloseHandle(self->SendSemaphore.hSemaphore);

    // Destroy the received JSON values and free their nodes.
    JsonNode* receiveList = self->ReceptionQueue.pList;
    if (receiveList != nullptr)
    {
        JsonNode* receiveNode = receiveList->pNext;
        if (receiveNode != receiveList)
        {
            JsonNode* next;
            do
            {
                next = receiveNode->pNext;
                FUN_14148a8b0(&receiveNode->Data);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, receiveNode, false);
                receiveNode = next;
            } while (next != self->ReceptionQueue.pList);
        }
        self->ReceptionQueue.pList->pPrev = self->ReceptionQueue.pList;
        self->ReceptionQueue.pList->pNext = self->ReceptionQueue.pList;
        JsonNode* receiveHead = self->ReceptionQueue.pList;
        if (receiveHead != nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, receiveHead, false);
            self->ReceptionQueue.pList = nullptr;
        }
    }

    // Free the send queue nodes and its sentinel.
    MessageNode* sendHeadList = self->SendQueue.pList;
    if (sendHeadList != nullptr)
    {
        MessageNode* sendNode = sendHeadList->pNext;
        if (sendNode != sendHeadList)
        {
            MessageNode* next;
            do
            {
                next = sendNode->pNext;
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, sendNode, false);
                sendNode = next;
            } while (next != self->SendQueue.pList);
        }
        self->SendQueue.pList->pPrev = self->SendQueue.pList;
        self->SendQueue.pList->pNext = self->SendQueue.pList;
        MessageNode* sendHead = self->SendQueue.pList;
        if (sendHead != nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, sendHead, false);
            self->SendQueue.pList = nullptr;
        }
    }
}
}   // namespace f4m_141b0ac70

// @f4 0x141b0aee0
namespace f4m_141b0aee0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

// src: reasoned layout: a semaphore handle at +0x38
struct Object_141b0aee0 {
    char unk00[0x38];
    void* semaphore;  // 38
};

// src: Windows import (ReleaseSemaphore); releases the semaphore once. Name unknown.
int FUN_141b0aee0(const Object_141b0aee0* object)
{
    return ReleaseSemaphore(object->semaphore, 1, 0);
}
}   // namespace f4m_141b0aee0

// @f4 0x141b0af00
namespace f4m_141b0af00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern float DAT_143844268;
extern float DAT_143845850;

struct BSPrecisionTimer
{
    static long long GetTimer();
};

struct SpinCount_141b0af00 { unsigned int count; };

class BSCompanionConnection
{
public:
    virtual void Unk00();
    virtual bool IsRunning();
    virtual void OnTimeout();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool IsConnected();

    void ReceiveRoutine();

private:
    void Receive();

public:

    long long startTime;
    long long timeout;
};

// src: PC_PDB_2019 0x141b0af00
void BSCompanionConnection::ReceiveRoutine()
{
    float scale = DAT_143844268;
    startTime = BSPrecisionTimer::GetTimer();
    timeout = static_cast<long long>(DAT_143845850 * scale);
    SpinCount_141b0af00 spins = { 0 };
    while (IsRunning())
    {
        Receive();
        if (spins.count < 10000)
        {
            ++spins.count;
            Sleep(0);
        }
        else
            Sleep(1);
        if (IsConnected())
        {
            if (BSPrecisionTimer::GetTimer() - startTime > timeout)
                OnTimeout();
        }
    }
}
}   // namespace f4m_141b0af00

// @f4 0x141b0afb0
namespace f4m_141b0afb0 {
// src: PC_PDB_2019 0x141b0afb0

extern int DAT_143844250;

extern "C" void* const DAT_142c172a8;   // WaitForSingleObject
extern "C" void* const DAT_142c175c0;   // GetCurrentThreadId
extern "C" void* const DAT_142c175b8;   // Sleep
extern "C" void* const DAT_142c18048;   // memcpy_s

typedef uint32_t (__stdcall *WaitForSingleObject_fn)(void*, uint32_t);
typedef uint32_t (__stdcall *GetCurrentThreadId_fn)();
typedef void (__stdcall *Sleep_fn)(uint32_t);
typedef int (__cdecl *memcpy_s_fn)(void*, size_t, const void*, size_t);

namespace MemoryManager {
class AutoScrapBuffer {
public:
    AutoScrapBuffer(uint64_t size, uint64_t capacity);
    ~AutoScrapBuffer() throw();
    unsigned char* data;
};
}

struct SpinCounter { uint32_t value; };

class BSCompanionConnection {
public:
    virtual ~BSCompanionConnection();
    virtual bool HasWork();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Post(unsigned char* data, uint64_t size);
    virtual void Unk30();
    virtual bool Ready();
    void SendRoutine() throw();

private:
    void Send();

    uint8_t pad08[0x10];
    BSSpinLock SendQueueLock;
    void* SendQueue;
    uint8_t pad28[0x10];
    void* SendSemaphore;
    uint8_t pad40[0x68];
};

void BSCompanionConnection::SendRoutine() throw()
{
    while (HasWork())
    {
        Send();

        uint32_t timeout = 0xffffffffu;
        if (DAT_143844250 != -1)
            timeout = static_cast<uint32_t>(DAT_143844250);
        ((WaitForSingleObject_fn)DAT_142c172a8)(SendSemaphore, timeout);

        if (Ready())
        {
            uint32_t threadId = ((GetCurrentThreadId_fn)DAT_142c175c0)();
            if (SendQueueLock.owningThread == threadId)
            {
                _InterlockedIncrement(&SendQueueLock.lockCount);
            }
            else
            {
                SpinCounter spins = { 0 };
                const uint32_t owner = 1;
                while (_InterlockedCompareExchange(&SendQueueLock.lockCount, owner, 0) != 0)
                {
                    if (spins.value < 10000)
                    {
                        ++spins.value;
                        ((Sleep_fn)DAT_142c175b8)(0);
                    }
                    else
                        ((Sleep_fn)DAT_142c175b8)(owner);
                }
                SendQueueLock.owningThread = threadId;
                _mm_mfence();
            }

            void* head = SendQueue;
            bool notify;
            if (head != 0 && *((void**)head) != head)
                notify = false;
            else
                notify = true;

            SendQueueLock.Unlock();

            if (notify)
            {
                MemoryManager::AutoScrapBuffer buffer(5, 8);
                unsigned char* data = buffer.data;
                data[4] = 0;
                { uint32_t zero = 0;
                  ((memcpy_s_fn)DAT_142c18048)(data, 5, &zero, 4); }
                Post(data, 5);
            }
        }
    }
}
}   // namespace f4m_141b0afb0
