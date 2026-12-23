// src/f4staging/f4blk_1409f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x1409fe070
namespace f4m_1409fe070 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fe070(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fe070

// @f4 0x1409fe100
namespace f4m_1409fe100 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409fe100(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fe100

// @f4 0x1409fe120
namespace f4m_1409fe120 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fe120(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fe120

// @f4 0x1409fe170
namespace f4m_1409fe170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fe170(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fe170

// @f4 0x1409fe1c0
namespace f4m_1409fe1c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fe1c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fe1c0

// @f4 0x1409fe410
namespace f4m_1409fe410 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* a_handle);

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

// VS2012 basic_string layout using the game heap.
struct HeapString
{
	~HeapString()
	{
		if (reserved >= 16) {
			char* block = data.ptr;
			MemoryManager::GetSingleton().Deallocate(block, false);
		}
		reserved = 15;
		size = 0;
		data.buffer[0] = 0;
	}

	union
	{
		char  buffer[16];
		char* ptr;
	} data;             // 00
	uint64_t size;      // 10
	uint64_t reserved;  // 18
};

// Owned Win32 handle.
struct ScopedHandle
{
	~ScopedHandle() { CloseHandle(handle); }

	void* handle;
};

// Synchronisation object released by address.
struct ServiceSignal
{
	~ServiceSignal() { FUN_141b159c0(); }
	void FUN_141b159c0() throw();
};

struct SignalA : ServiceSignal
{
	uint8_t storage[0x68];
};

struct SignalB : ServiceSignal
{
	uint8_t storage[0x60];
};

namespace OnCompanionDisconnected
{
	struct Event;
}

template <class Event>
class BSTEventSink  // src: RTTI
{
public:
	virtual ~BSTEventSink() {}
};

class PipboyCompanionService;
extern PipboyCompanionService* DAT_145a5fe10;  // the running service

// Clears the running-service pointer when the service goes away.
template <class T>
struct CompanionServiceSingleton
{
	~CompanionServiceSingleton() { DAT_145a5fe10 = 0; }
};

template <class T>
class BSCompanionService :
	public CompanionServiceSingleton<T>,
	public BSTEventSink<OnCompanionDisconnected::Event>  // src: RTTI
{
public:
	virtual ~BSCompanionService();

	uint64_t     unk08;      // 008
	uint64_t     unk10;      // 010
	uint64_t     unk18;      // 018
	HeapString   address;    // 020
	uint64_t     unk40;      // 040
	SignalA      signal48;   // 048
	SignalB      signalB0;   // 0B0
	ScopedHandle handle110;  // 110
	ScopedHandle handle118;  // 118
	SignalB      signal120;  // 120
	ScopedHandle handle180;  // 180
	ScopedHandle handle188;  // 188
};

// src: RTTI (BSCompanionService<PipboyCompanionService>) - destructor
template <>
BSCompanionService<PipboyCompanionService>::~BSCompanionService()
{
}
}   // namespace f4m_1409fe410

// @f4 0x1409fe560
namespace f4m_1409fe560 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern const void* DAT_142d12f70[];

struct FastWriter;
void FUN_14148a9a0(FastWriter* writer);

struct ScrapString
{
    union
    {
        char buffer[16];
        char* pointer;
    } text;
    size_t size;
    size_t capacity;

    void Tidy()
    {
        if (capacity >= 16)
        {
            char* memory = text.pointer;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
        }
        capacity = 15;
        size = 0;
        text.buffer[0] = 0;
    }
};

struct FastWriter
{
    const void* const* vtable;
    ScrapString document;

    void FUN_1409fe560();
};

void FastWriter::FUN_1409fe560()
{
    vtable = DAT_142d12f70;
    document.Tidy();
    FUN_14148a9a0(this);
}
}   // namespace f4m_1409fe560

// @f4 0x1409fe5e0
namespace f4m_1409fe5e0 {
struct MemoryManager_1409f8070;

extern MemoryManager_1409f8070 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager_1409f8070*,int32_t*);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);
void FUN_1409ff0a0(void* destination, void* source);

struct StringData_1409fe5e0
{
    union
    {
        void* data;
        char inlineData[8];
    };
    uint64_t unk08;
    uint64_t unk10;
    uint64_t capacity;
};

StringData_1409fe5e0* FUN_1409fe5e0(StringData_1409fe5e0* object, void* source)
{
    if (object != source)
    {
        if (object->capacity >= 0x10)
        {
            void* buffer = object->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((MemoryManager_1409f8070*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
        }

        object->capacity = 0xf;
        object->unk10 = 0;
        object->inlineData[0] = 0;
        FUN_1409ff0a0(object, source);
    }

    return object;
}
}   // namespace f4m_1409fe5e0

// @f4 0x1409fe698
namespace f4m_1409fe698 {
// src: RTTI PipboyCompanionService and its secondary event sink
// Model the deleting destructor slot shared by both interfaces.
class PipboyCompanionService;
struct CompanionServiceInterface
{
    virtual PipboyCompanionService* FUN_1409fe860(unsigned int flags);
    std::aligned_storage<0x190, 8>::type serviceState;
};

struct CompanionEventInterface
{
    virtual PipboyCompanionService* FUN_1409fe860(unsigned int flags);
};

// src: PC_PDB_2019 0x1409fe698
template<class Service, class Sink>
class CompanionServiceDispatch : public Service, public Sink
{
public:
    CompanionServiceDispatch() {}
    virtual PipboyCompanionService* FUN_1409fe860(unsigned int flags);
};

template CompanionServiceDispatch<CompanionServiceInterface, CompanionEventInterface>::CompanionServiceDispatch();
}   // namespace f4m_1409fe698

// @f4 0x1409fe6a4
namespace f4m_1409fe6a4 {
// src: PC_PDB_2019 0x1409fe6a4
class PipboyCompanionService;

// src: RTTI BSCompanionService, modeled at the deleting destructor ABI.
// The service state is opaque up to the secondary virtual table.
template <class T>
class BSCompanionService
{
public:
    virtual void* FUN_1409fe860(unsigned int flags) = 0;

private:
    std::aligned_storage<0x1A0 - sizeof(void*), 8>::type serviceState;
};

// src: reasoned from the event sink's deleting destructor in slot zero
struct EventSinkDeletion
{
    virtual void* FUN_1409fe860(unsigned int flags) = 0;
};

// src: RTTI PipboyCompanionService
// Both base slots dispatch to the same deleting destructor.
template <class T>
class CompanionServiceDeletion : public BSCompanionService<T>, public EventSinkDeletion
{
public:
    CompanionServiceDeletion() {}
    virtual void* FUN_1409fe860(unsigned int flags);
};

template CompanionServiceDeletion<PipboyCompanionService>::CompanionServiceDeletion();
}   // namespace f4m_1409fe6a4

// @f4 0x1409fe6b0
namespace f4m_1409fe6b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409fe410(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fe6b0(void* apArg1, int apArg2)
{
    FUN_1409fe410(apArg1, apArg2);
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
}   // namespace f4m_1409fe6b0

// @f4 0x1409fe710
namespace f4m_1409fe710 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d12fe8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1409fe710(void** self, uint32_t flags) {
    *self = DAT_142d12fe8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409fe710

// @f4 0x1409fe760
namespace f4m_1409fe760 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d12fd0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1409fe760(void** self, uint32_t flags) {
    *self = DAT_142d12fd0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409fe760

// @f4 0x1409fe7b0
namespace f4m_1409fe7b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d12f88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1409fe7b0(void** self, uint32_t flags) {
    *self = DAT_142d12f88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409fe7b0

// @f4 0x1409fe800
namespace f4m_1409fe800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409fe560(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fe800(void* apArg1, int apArg2)
{
    FUN_1409fe560(apArg1, apArg2);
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
}   // namespace f4m_1409fe800

// @f4 0x1409fe860
namespace f4m_1409fe860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409fd2d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fe860(void* apArg1, int apArg2)
{
    FUN_1409fd2d0(apArg1, apArg2);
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
}   // namespace f4m_1409fe860

// @f4 0x1409fe8c0
namespace f4m_1409fe8c0 {
// addr: 0x1409fe8c0
// src: reasoned from PC_PDB_2019 0x1409fe8c0, BSCompanionService<PipboyCompanionService>::Accept

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class Connection_1409fe8c0
{
public:
    virtual ~Connection_1409fe8c0();
    virtual void UnusedSlot1();
    virtual void Renew();
};

class Listener_1409fe8c0
{
public:
    virtual ~Listener_1409fe8c0();
    virtual Connection_1409fe8c0* AcceptConnection(bool& renewed);
};

struct SpinLock_1409fe8c0
{
    uint32_t owningThread;
    volatile long lockCount;
};

struct Backoff_1409fe8c0
{
    uint32_t n;
    Backoff_1409fe8c0() : n(0) {}
    void Wait()
    {
        if (n < 10000)
        {
            ++n;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct Service_1409fe8c0
{
    void* pVftable;
    uint32_t uiSingletonState;
    SpinLock_1409fe8c0 lock;
    Connection_1409fe8c0* pConnection;
    char pad20[0x20];
    Listener_1409fe8c0* pListener;
    char pad48[0x60];
    bool bShouldRun;

    static void FUN_1409fe8c0(Service_1409fe8c0* self);
};

extern "C" bool FUN_1409feca0(Service_1409fe8c0* self, Connection_1409fe8c0* pAccepted);

void Service_1409fe8c0::FUN_1409fe8c0(Service_1409fe8c0* self)
{
    do
    {
        bool renewed;
        Connection_1409fe8c0* pAccepted = self->pListener->AcceptConnection(renewed);

        if (renewed && self->pConnection != 0)
        {
            SpinLock_1409fe8c0& kLock = self->lock;
            const unsigned long threadId = GetCurrentThreadId();
            if (kLock.owningThread == threadId)
            {
                _InterlockedIncrement(&kLock.lockCount);
            }
            else
            {
                Backoff_1409fe8c0 kBackoff;
                while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0)
                {
                    kBackoff.Wait();
                }
                kLock.owningThread = threadId;
                _mm_mfence();
            }

            if (self->pConnection != 0)
            {
                self->pConnection->Renew();
            }

            const long count = kLock.lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                kLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock.lockCount, 0, count);
            }
            else
            {
                _InterlockedDecrement(&kLock.lockCount);
            }
        }

        if (pAccepted != 0)
        {
            if (!FUN_1409feca0(self, pAccepted))
            {
                delete pAccepted;
            }
        }
    }
    while (self->bShouldRun);
}
}   // namespace f4m_1409fe8c0

// @f4 0x1409fe9e0
namespace f4m_1409fe9e0 {
struct ManagedObject1409fe9e0_1409fe9e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Container1409fe9e0_1409fe9e0
{
    uint64_t unk00;
    uint64_t unk08;
    BSSpinLock lock;
    uint64_t unk18_ptr;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);

void FUN_1409fe9e0(Container1409fe9e0_1409fe9e0* container)
{
    if (container->unk18_ptr == 0)
        return;

    BSSpinLock* lock = (BSSpinLock*)((char*)container + 0xc);
    FUN_1400244d0(lock, 0);

    ManagedObject1409fe9e0_1409fe9e0* object = (ManagedObject1409fe9e0_1409fe9e0*)container->unk18_ptr;
    if (object != nullptr)
        object->unk10();

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1409fe9e0

// @f4 0x1409feae0
namespace f4m_1409feae0 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_1409fd1a0(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a5fe20;   // the static object
extern LazyResult* DAT_145a5fe10;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_1409feae0()
{
    if (!DAT_145a5fe10) {
        DAT_145a5fe10 = FUN_1409fd1a0(&DAT_145a5fe20);
    }
}
}   // namespace f4m_1409feae0

// @f4 0x1409feb10
namespace f4m_1409feb10 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_1409fd1a0(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a5fe20;   // the static object
extern LazyResult* DAT_145a5fe10;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_1409feb10()
{
    if (!DAT_145a5fe10) {
        DAT_145a5fe10 = FUN_1409fd1a0(&DAT_145a5fe20);
    }
}
}   // namespace f4m_1409feb10

// @f4 0x1409feb40
namespace f4m_1409feb40 {
struct Object;

struct Member48_Object
{
	char data[0x60];
};

struct Memberb0_Object
{
	char data[0x70];
};

struct Member120_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
	unsigned char ua8;
	char pada9[0x7];
	Memberb0_Object kb0;
	Member120_Object k120;
	unsigned char u190;
};

extern char DAT_142d130a8[];
extern char DAT_142d130c8[];
extern char DAT_142d130e8[];
void FUN_1409fefa0();
void FUN_141b09c80(void*, void*, Object*, void*);
void FUN_1409feec0();
void FUN_1409fef30();

void FUN_1409feb40(Object* apThis)
{
	apThis->ua8 = 1;
	apThis->u190 = 0;
	FUN_141b09c80(&apThis->k48, FUN_1409fefa0, apThis, DAT_142d130a8);
	FUN_141b09c80(&apThis->kb0, FUN_1409feec0, apThis, DAT_142d130c8);
	FUN_141b09c80(&apThis->k120, FUN_1409fef30, apThis, DAT_142d130e8);
}
}   // namespace f4m_1409feb40

// @f4 0x1409febd0
namespace f4m_1409febd0 {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* DAT_145a5fe10;  // the singleton

void FUN_1409fefc0(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void FUN_1409febd0()
{
    FUN_1409fefc0(DAT_145a5fe10);
    if (DAT_145a5fe10) {
        DAT_145a5fe10->~ShutdownSingleton();
        DAT_145a5fe10 = 0;
    }
}
}   // namespace f4m_1409febd0

// @f4 0x1409fec10
namespace f4m_1409fec10 {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* g_145a5fe10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer>
struct PipboyCompanionServiceSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSingleton::KillSDM()
{
    if (g_145a5fe10) {
        g_145a5fe10->~PipboyCompanionService();
        g_145a5fe10 = nullptr;
    }
}
}   // namespace f4m_1409fec10

// @f4 0x1409fec40
namespace f4m_1409fec40 {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* g_145a5fe10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>
struct PipboyCompanionServiceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSDMBase::KillSDM()
{
    if (g_145a5fe10) {
        g_145a5fe10->~PipboyCompanionService();
        g_145a5fe10 = nullptr;
    }
}
}   // namespace f4m_1409fec40

// @f4 0x1409fec70
namespace f4m_1409fec70 {
// Does nothing (an empty override or callback).
void FUN_1409fec70()
{
}
}   // namespace f4m_1409fec70

// @f4 0x1409fec80
namespace f4m_1409fec80 {
void FUN_141b09ea0(bool enabled);

void FUN_1409fec80()
{
    FUN_141b09ea0(true);
}
}   // namespace f4m_1409fec80

// @f4 0x1409fec90
namespace f4m_1409fec90 {
void FUN_141b09ea0(bool enabled);

void FUN_1409fec90()
{
    FUN_141b09ea0(false);
}
}   // namespace f4m_1409fec90

// @f4 0x1409fee00
namespace f4m_1409fee00 {
class PipboyCompanionService;

void FUN_141b0aee0(void* object) throw();

// src: RTTI (class name)
template <class T>
class BSCompanionService
{
public:
    virtual ~BSCompanionService() {}
    virtual uint32_t FUN_1409fee00();
    virtual void Unknown10() = 0;
    virtual void Notify() = 0;      // 0x18

    char pad08[0x10];
    void* object;                   // 0x18
    char pad20[0x190 - 0x20];
    bool flag;                      // 0x190
};

template <class T>
uint32_t BSCompanionService<T>::FUN_1409fee00()
{
    FUN_141b0aee0(object);
    flag = true;
    Notify();
    return 0;
}

template class BSCompanionService<PipboyCompanionService>;
}   // namespace f4m_1409fee00

// @f4 0x1409feec0
namespace f4m_1409feec0 {
extern void FUN_141b0af00(void* workItem);
extern DWORD (*DAT_142c172a8)(HANDLE handle, DWORD milliseconds);
extern BOOL (*DAT_142c17400)(HANDLE semaphore, LONG releaseCount, LPLONG previousCount);

struct WorkerState_1409feec0
{
    uint8_t unk00[0x18];   
    void* workItem;        
    uint8_t unk20[0x88];   
    uint8_t running;       
    uint8_t unka9[0x67];   
    void* waitHandle;      
    void* semaphore;       
};

int FUN_1409feec0(WorkerState_1409feec0* state)
{
    while (state->running != 0)
    {
        DAT_142c172a8(state->waitHandle, INFINITE);
        if (state->running == 0)
            break;
        FUN_141b0af00(state->workItem);
        DAT_142c17400(state->semaphore, 1, NULL);
    }
    return 0;
}
}   // namespace f4m_1409feec0

// @f4 0x1409fef30
namespace f4m_1409fef30 {
extern "C" void* DAT_142c172a8;
extern "C" void* DAT_142c17400;
extern "C" void FUN_141b0afb0(void* self);

struct Cls_1409fef30 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x88];
    uint8_t unk_a8;
    uint8_t unk_a9[0xd7];
    void* unk180;
    void* unk188;
};

extern "C" uint32_t FUN_1409fef30(Cls_1409fef30* self)
{
    if (self->unk_a8 != 0) {
        do {
            reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t)>(DAT_142c172a8)(self->unk180, 0xFFFFFFFFU);
            if (self->unk_a8 == 0) {
                break;
            }
            FUN_141b0afb0(self->unk18);
            reinterpret_cast<int(__stdcall*)(void*, int, int)>(DAT_142c17400)(self->unk188, 1, 0);
        } while (self->unk_a8 != 0);
    }
    return 0;
}
}   // namespace f4m_1409fef30

// @f4 0x1409fefa0
namespace f4m_1409fefa0 {
void FUN_1409fe8c0();

int FUN_1409fefa0()
{
    FUN_1409fe8c0();
    return 0;
}
}   // namespace f4m_1409fefa0
