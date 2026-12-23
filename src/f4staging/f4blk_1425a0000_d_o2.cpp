// src/f4staging/f4blk_1425a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1425ad110
namespace f4m_1425ad110 {
extern "C" int FUN_14259b780(void* a, void* b);
extern "C" void* DAT_1438b09f0;

extern "C" uint8_t* FUN_1425ad110(uint8_t* self, void* arg)
{
    uint8_t idx = 0;
    void** table = &DAT_1438b09f0;
    while (idx < 8) {
        if (FUN_14259b780(table[idx], arg) != 0) {
            *self = idx;
            return self;
        }
        ++idx;
    }
    *self = 8;
    return self;
}
}   // namespace f4m_1425ad110

// @f4 0x1425ad180
namespace f4m_1425ad180 {
// Stand-in for a byte-valued flag object; include/ does not define it yet.
struct OwnedFlagBlock {
    uint8_t value;
};

OwnedFlagBlock* FUN_1425ad180(OwnedFlagBlock* self, uint8_t value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_1425ad180

// @f4 0x1425ad190
namespace f4m_1425ad190 {
extern uint64_t DAT_1438b09f0[];

uint64_t FUN_1425ad190(uint8_t value)
{
    uint8_t fallback = 8;
    uint8_t* selected = value > 8 ? &fallback : &value;
    return DAT_1438b09f0[*selected];
}
}   // namespace f4m_1425ad190

// @f4 0x1425ad1c0
namespace f4m_1425ad1c0 {
extern const char* DAT_1438b09f0[];

// src: PDB 1.10.155 0x1425ad1c0
namespace bnet {
class Gateway {
public:
    const char* Name() const;
private:
    unsigned char status;
};
}

const char* bnet::Gateway::Name() const {
    unsigned char value = status;
    unsigned char fallback = 8;
    const unsigned char* chosen = (value > 8) ? &fallback : &value;
    return DAT_1438b09f0[*chosen];
}
}   // namespace f4m_1425ad1c0

// @f4 0x1425ad1f0
namespace f4m_1425ad1f0 {
extern void* DAT_1438b09f0[8];
extern int FUN_14259b780(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1425ad1f0 {
public:
    uint8_t FUN_1425ad1f0();
};

uint8_t Cls1425ad1f0::FUN_1425ad1f0()
{
    for (uint8_t i = 0; i < 8; ++i) {
        if (FUN_14259b780(DAT_1438b09f0[i], this) != 0) {
            return i;
        }
    }
    return 8;
}
}   // namespace f4m_1425ad1f0

// @f4 0x1425ad250
namespace f4m_1425ad250 {
extern uint64_t DAT_1438b0a90[];

uint64_t FUN_1425ad250(uint8_t* value)
{
    uint8_t fallback = 8;
    uint8_t* selected = *value <= 8 ? value : &fallback;
    return DAT_1438b0a90[*selected];
}
}   // namespace f4m_1425ad250

// @f4 0x1425ad270
namespace f4m_1425ad270 {
extern uint64_t DAT_1438b0a40[];

uint64_t FUN_1425ad270(uint8_t* value)
{
    uint8_t fallback = 8;
    uint8_t* selected = *value <= 8 ? value : &fallback;
    return DAT_1438b0a40[*selected];
}
}   // namespace f4m_1425ad270

// @f4 0x1425ad290
namespace f4m_1425ad290 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned char u4;
};

struct Arg1
{
	unsigned int u0;
};



Object* FUN_1425ad290(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1425ad290

// @f4 0x1425ad2a0
namespace f4m_1425ad2a0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned char u4;
};

struct Arg1
{
	unsigned int u0;
};



Object* FUN_1425ad2a0(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1425ad2a0

// @f4 0x1425ad2b0
namespace f4m_1425ad2b0 {
// A 32-bit value.
struct Value_1425ad2b0
{
	unsigned int m_value;  // 00

	Value_1425ad2b0(const Value_1425ad2b0& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value_1425ad2b0* FUN_1425ad2b0(void* a_where, const Value_1425ad2b0& a_value)
{
	return new (a_where) Value_1425ad2b0(a_value);
}
}   // namespace f4m_1425ad2b0

// @f4 0x1425ad2c0
namespace f4m_1425ad2c0 {
// A 32-bit value.
struct Value_1425ad2c0
{
	unsigned int m_value;  // 00

	Value_1425ad2c0(const Value_1425ad2c0& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value_1425ad2c0* FUN_1425ad2c0(void* a_where, const Value_1425ad2c0& a_value)
{
	return new (a_where) Value_1425ad2c0(a_value);
}
}   // namespace f4m_1425ad2c0

// @f4 0x1425ad2d0
namespace f4m_1425ad2d0 {
void* FUN_1425ad2d0(void* value)
{
    return value;
}
}   // namespace f4m_1425ad2d0

// @f4 0x1425ad2e0
namespace f4m_1425ad2e0 {
// Returns its argument unchanged.
void* FUN_1425ad2e0(void* object)
{
    return object;
}
}   // namespace f4m_1425ad2e0

// @f4 0x1425ad2f0
namespace f4m_1425ad2f0 {
struct Object_1425ad2f0
{
    Object_1425ad2f0* FUN_1425ad2f0();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1425ad2f0* Object_1425ad2f0::FUN_1425ad2f0()
{
    value = 0;
    return this;
}
}   // namespace f4m_1425ad2f0

// @f4 0x1425ad300
namespace f4m_1425ad300 {
struct Object_1425ad300
{
    Object_1425ad300* FUN_1425ad300();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1425ad300* Object_1425ad300::FUN_1425ad300()
{
    value = 0;
    return this;
}
}   // namespace f4m_1425ad300

// @f4 0x1425ad310
namespace f4m_1425ad310 {
const char* FUN_14259b8b0(const char* apString, const char* apFind);

namespace bnet {
class ServerInfo {
public:
	struct UrlPort {
		UrlPort();
		~UrlPort();
		char data[0x230];
	};

	UrlPort urls[20];
	char unk2bc0;

	ServerInfo(const char* apHost, uint16_t ausPort);
	void FUN_1425ad620(const char* apHost, uint16_t ausPort);
	void FUN_1425ad560(bool abSecure);
};
}

static inline bool IsBethesdaHost(const char* apHost)
{
	return FUN_14259b8b0(apHost, "bnet.run") || FUN_14259b8b0(apHost, "api.bethesda.net");
}

// src: reasoned name (bnet::ServerInfo ctor)
bnet::ServerInfo::ServerInfo(const char* apHost, uint16_t ausPort)
{
	unk2bc0 = 8;
	FUN_1425ad620(apHost, ausPort);
	FUN_1425ad560(IsBethesdaHost(apHost));
}
}   // namespace f4m_1425ad310

// @f4 0x1425ad3c0
namespace f4m_1425ad3c0 {
extern const char DAT_142c4bb83[];

namespace bnet {
    // src: PDB 1.10.155
    class Gateway {
    public:
        unsigned char value;
    };

    template <class T, int Mode>
    class Optional {
    public:
        Optional() : hasValue(false) {}
        Optional(const Optional& other);

    private:
        T value;
        bool hasValue;
    };

    class ServerInfo {
    public:
        ServerInfo(Gateway gateway);

        struct Protocol {
            int value;
        };

        void SetServer(int index, const char* url, const char* path, unsigned short port,
                       Optional<Protocol, 0> protocol, bool enabled);

    private:
        class UrlPort {
        public:
            UrlPort();
            ~UrlPort();

        private:
            // src: reasoned from the endpoint arguments and element size
            char url[552];
            unsigned short port;
            Protocol protocol;
        };

        UrlPort servers[20];
        Gateway gateway;
    };

    extern "C" const char* FUN_1425ad270(const Gateway* gateway);
    extern "C" const char* FUN_1425ad250(const Gateway* gateway);
    extern "C" void FUN_1425ad620(ServerInfo* info, const char* url, unsigned short port);
    extern "C" void FUN_1425ad560(ServerInfo* info, bool enabled);

    // src: PDB 1.10.155
    ServerInfo::ServerInfo(Gateway gateway) : gateway(gateway)
    {
        const unsigned short port = 443;
        FUN_1425ad620(this, FUN_1425ad270(&gateway), port);
        const char* url = FUN_1425ad250(&gateway);
        SetServer(8, url, DAT_142c4bb83, port, Optional<Protocol, 0>(), true);
        FUN_1425ad560(this, true);
    }
}
}   // namespace f4m_1425ad3c0

// @f4 0x1425ad480
namespace f4m_1425ad480 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1425ad480;

struct Object_1425ad480
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x107];
    void* m118; // +0x118
    unsigned char m120; // +0x120
    uint8_t pad121[0xff];
    unsigned short m220; // +0x220
    uint8_t pad222[0x6];
    unsigned char m228; // +0x228
};


Object_1425ad480* FUN_1425ad480(Object_1425ad480* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m118 = 0;
    apArg1->m120 = 0;
    apArg1->m220 = 0;
    apArg1->m228 = 0;
    return apArg1;
}
}   // namespace f4m_1425ad480

// @f4 0x1425ad520
namespace f4m_1425ad520 {
extern char DAT_1430427e8[];
extern char DAT_1430427f8[];
unsigned __int64 FUN_14259b8b0(unsigned __int64, void*);

unsigned char FUN_1425ad520(unsigned __int64 auiArg0)
{
	unsigned __int64 r0 = FUN_14259b8b0(auiArg0, DAT_1430427e8);
	if (!r0)
	{
	unsigned __int64 r1 = FUN_14259b8b0(auiArg0, DAT_1430427f8);
	if (!r1)
	{
	return (unsigned char)r1;
	}
	}
	return 1;
}
}   // namespace f4m_1425ad520

// @f4 0x1425ad620
namespace f4m_1425ad620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x20f];
    unsigned short m218; // +0x218
};

extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void* DAT_1465a22c8;
void* FUN_142577820(int, const char*, const char*);
void* FUN_14257a230(void*, void*, void*);
void* FUN_14259b740(void*);

void FUN_1425ad620(Object* apArg1, void* apArg2, unsigned short apArg3)
{
    Object2* cur;
    __int64 cur2;
    void* result;
    void* result2;
    void* result3;
    cur = (Object2*)&apArg1->m10;
    cur2 = 0x14;
    do
    {
        ((Object2*)((uint8_t*)cur - 0x8))->m0 = 0;
        ((Object2*)((uint8_t*)cur - 0x8))->m8 = 0;
        if (apArg2 == 0)
        {
            if (!((DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4) && DAT_1438b09d8 >= 0))
            {
                goto L_86;
            }
            result = FUN_142577820((int)(__int64)apArg2 + 4, "FixedString Warning: %s\012Add BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
        else
        {
            result2 = FUN_14259b740(apArg2);
            result3 = FUN_14257a230((uint8_t*)cur - 0x10, apArg2, result2);
        }
        L_86: ;
        ((Object2*)((uint8_t*)cur - 0x8))->m218 = apArg3;
        cur = (Object2*)((uint8_t*)cur + 0x230);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
}
}   // namespace f4m_1425ad620

// @f4 0x1425ad840
namespace f4m_1425ad840 {
extern const char DAT_142c4bb83[];

// An output record whose flag starts false.
struct Result_1425ad840
{
    uint32_t unk00;
    bool     flag; // 0x04
};

void FUN_1425ad6e0(void* a, void* b, void* c, const char* text, uint16_t d, Result_1425ad840* result, bool e);

// Calls the general form with the default text, a fresh result record and true.
void FUN_1425ad840(void* a, void* b, void* c, uint16_t d)
{
    Result_1425ad840 result;
    result.flag = false;
    FUN_1425ad6e0(a, b, c, DAT_142c4bb83, d, &result, true);
}
}   // namespace f4m_1425ad840

// @f4 0x1425ad870
namespace f4m_1425ad870 {
uint64_t FUN_1425ad6e0(uint64_t, uint64_t, uint64_t, uint64_t, uint16_t, uint64_t, uint8_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1425ad870(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = 1;
    localState1.value1 = static_cast<uint32_t>(arg5);
    const uint64_t callResult1 = FUN_1425ad6e0(arg1, arg2, arg3, reinterpret_cast<uintptr_t>(DAT_142c4bb83), static_cast<uint16_t>(arg4), reinterpret_cast<uintptr_t>(&localState1), 1);
    return callResult1;
}
}   // namespace f4m_1425ad870

// @f4 0x1425ad8e0
namespace f4m_1425ad8e0 {
// Thunk that enters the critical section at the given address (src: shared symbol map).
void FUN_1425ddfd0(void* section);

// Object whose +0x10 field is the critical section guarding it.
struct LockOwner {
    uint8_t reserved[0x10];
    void* criticalSection;
};

// Guard recording an object together with the owner that locks it.  Name unknown (Q9).
struct LockGuard {
    void* object;
    void* owner;
};

LockGuard* FUN_1425ad8e0(LockGuard* self, void* object, LockOwner* owner)
{
    self->object = object;
    self->owner = owner;
    if (owner)
        FUN_1425ddfd0(&owner->criticalSection);
    return self;
}
}   // namespace f4m_1425ad8e0

// @f4 0x1425ad920
namespace f4m_1425ad920 {
void FUN_1425ddfd0(void* counter); // adds a reference

struct Shared_1425ad920
{
    uint8_t unk00[0x10];
    uint8_t counter[1]; // 0x10
};

struct Handle_1425ad920
{
    Handle_1425ad920* FUN_1425ad920(void* object, Shared_1425ad920* shared);

    void*             object; // 0x00
    Shared_1425ad920* shared; // 0x08
};

// Constructor, written out by hand: stores the pair and takes a reference on the shared part.
Handle_1425ad920* Handle_1425ad920::FUN_1425ad920(void* object, Shared_1425ad920* shared)
{
    this->object = object;
    this->shared = shared;
    if (shared)
    {
        FUN_1425ddfd0(shared->counter);
    }
    return this;
}
}   // namespace f4m_1425ad920

// @f4 0x1425ad960
namespace f4m_1425ad960 {
struct Mutex
{
	void FUN_1425ddfd0();  // lock
	void FUN_1425ddfe0();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

typedef void (*FreeFunc)(void* a_memory);
extern FreeFunc DAT_1465a34c0;

struct ScopedSharedLock
{
	explicit ScopedSharedLock(SharedLock* a_lock) : lock(a_lock)
	{
		if (lock) {
			_InterlockedExchangeAdd(&lock->refCount, 1);
			lock->mutex.FUN_1425ddfd0();
		}
	}

	~ScopedSharedLock()
	{
		if (lock) {
			lock->mutex.FUN_1425ddfe0();
			if (_InterlockedDecrement(&lock->refCount) <= 0) {
				lock->Destroy(0);
				DAT_1465a34c0(lock);
			}
		}
	}

	SharedLock* lock;
};

struct NodeList;

struct ListEntry
{
	uint64_t  unk00;  // 00
	uint64_t  unk08;  // 08
	NodeList* list;   // 10
};

struct NodeList
{
	NodeList* FUN_1425ad960(NodeList& a_rhs);

	ListEntry*  head;  // 00
	ListEntry*  tail;  // 08
	SharedLock* lock;  // 10
};

NodeList* NodeList::FUN_1425ad960(NodeList& a_rhs)
{
	ScopedSharedLock guard(a_rhs.lock);
	lock = a_rhs.lock;
	head = a_rhs.head;
	tail = a_rhs.tail;
	if (head)
		head->list = this;
	a_rhs.head = 0;
	a_rhs.lock = 0;
	return this;
}
}   // namespace f4m_1425ad960

// @f4 0x1425ada40
namespace f4m_1425ada40 {
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" {
    void FUN_1425ad960(TargetObject* self);
}

TargetObject* FUN_1425ada40(TargetObject* self, TargetObject* source) {
    FUN_1425ad960(self);
    self->unk18 = source->unk18;
    return self;
}
}   // namespace f4m_1425ada40

// @f4 0x1425ada70
namespace f4m_1425ada70 {
// src: reasoned name 0x1425ada70 (no symbol or RTTI names it)
// Binds a handle to its source: the handle shares the source's reference-counted block, takes a reference on it,
// and caches the data of the locked source.

struct SharedBlock;
void FUN_1425ddfe0(void* apLock);   // leaves the block's critical section

struct Handle;

struct Source
{
    void* pVTable;           // +00 (not used here)
    void* pData;             // +08 the value a handle caches
    Handle* pHandle;         // +10
    SharedBlock* pBlock;     // +18
};

struct SharedBlock
{
    void* pOwner;               // +00 (not used here)
    volatile long iRefCount;    // +08
    void* pLock;                // +10 the block's critical section starts here
};

// The source, locked through a handle; unlocks the block when it goes out of scope.
struct LockedRef
{
    Source* pSource;         // +00
    SharedBlock* pBlock;     // +08

    ~LockedRef()
    {
        if (pBlock)
            FUN_1425ddfe0(&pBlock->pLock);
    }
};

// One counted reference on a source's shared block.
struct SharedRef
{
    SharedRef(Handle* apHandle, Source* apSource)
    {
        pBlock = apSource->pBlock;
        apSource->pHandle = apHandle;
        _InterlockedExchangeAdd(&pBlock->iRefCount, 1);
    }
    ~SharedRef();

    SharedBlock* pBlock;
};

// The part of the handle that is destroyed when reading the value fails.
struct HandleBase
{
    HandleBase(Handle* apHandle, Source* apSource)
        : pSource(apSource), kShared(apHandle, apSource)
    {
    }
    ~HandleBase();

    Source* pSource;         // 0x00
    void* pNext;             // 0x08
    SharedRef kShared;       // 0x10
};

struct Handle : HandleBase
{
    Handle(Source* apSource);

    LockedRef FUN_1425add00();

    void* pValue;            // 0x18
};

Handle::Handle(Source* apSource)
    : HandleBase(this, apSource), pValue(apSource ? FUN_1425add00().pSource->pData : 0)
{
}
}   // namespace f4m_1425ada70

// @f4 0x1425adae0
namespace f4m_1425adae0 {
struct Ptr_1425adae0
{
    Ptr_1425adae0() throw() : p(0) {}
    void* p;
};

struct Obj_FUN_1425adae0
{
    Obj_FUN_1425adae0() throw();

    Ptr_1425adae0 a;    // 0x00
    uint64_t pad;       // 0x08
    Ptr_1425adae0 b;    // 0x10
    int64_t c;          // 0x18
};

Obj_FUN_1425adae0::Obj_FUN_1425adae0() throw() : c(-1)
{
}
}   // namespace f4m_1425adae0

// @f4 0x1425adb00
namespace f4m_1425adb00 {
extern "C" {
    extern void FUN_1425ddfe0(void* rcx);
}

extern "C" void FUN_1425adb00(void* rcx)
{
    void* unk8 = *(void**)((uint8_t*)rcx + 8);

    if (unk8 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk8 + 0x10;
        FUN_1425ddfe0(adjusted_ptr);
    }
}
}   // namespace f4m_1425adb00

// @f4 0x1425adb20
namespace f4m_1425adb20 {
extern "C" {
    extern void FUN_1425ddfe0(void* rcx);
}

extern "C" void FUN_1425adb20(void* rcx)
{
    void* unk8 = *(void**)((uint8_t*)rcx + 8);

    if (unk8 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk8 + 0x10;
        FUN_1425ddfe0(adjusted_ptr);
    }
}
}   // namespace f4m_1425adb20

// @f4 0x1425adb40
namespace f4m_1425adb40 {
extern "C" void FUN_1425ddfd0(void* lock);
extern "C" void FUN_1425ddfe0(void* lock);

namespace bnet {

enum BNetError {
    kBNetErrorOk = 0
};

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t mutex;

    void Lock() {
        FUN_1425ddfd0(&mutex);
    }

    void Unlock() {
        FUN_1425ddfe0(&mutex);
    }
};

struct ObserverNode {
    uint64_t unk00;
    uint64_t unk08;
    void* owner;
};

template <class ObservableType>
struct ObservableLock {
    ObservableType* obs;

    explicit ObservableLock(ObservableType* o) : obs(o) {
        if (obs != 0) {
            obs->Lock();
        }
    }

    ~ObservableLock() {
        if (obs != 0) {
            obs->Unlock();
        }
    }
};

template <class ObservableType>
class Observer {
public:
    ObserverNode* node;
    uint64_t unk08;
    ObservableType* observable;

    void Release();
    Observer& FUN_1425adb40(Observer& other);
};

template <>
Observer<Observable<AsyncOperation, BNetError> >&
Observer<Observable<AsyncOperation, BNetError> >::FUN_1425adb40(
    Observer<Observable<AsyncOperation, BNetError> >& other) {
    Release();
    ObservableLock<Observable<AsyncOperation, BNetError> > lock(other.observable);
    observable = other.observable;
    node = other.node;
    unk08 = other.unk08;
    if (node != 0) {
        node->owner = this;
    }
    other.node = 0;
    other.observable = 0;
    return *this;
}

} // namespace _impl
} // namespace bnet
}   // namespace f4m_1425adb40

// @f4 0x1425adbc0
namespace f4m_1425adbc0 {
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" {
    void FUN_1425adb40(TargetObject* self);
}

TargetObject* FUN_1425adbc0(TargetObject* self, TargetObject* source) {
    FUN_1425adb40(self);
    self->unk18 = source->unk18;
    return self;
}
}   // namespace f4m_1425adbc0

// @f4 0x1425adc40
namespace f4m_1425adc40 {
// No symbol or RTTI names this function: it takes the locked handle a shared holder hands out
// (FUN_1425add00: lock taken on the holder's mutex), runs the held object's first virtual
// function if there is one, and lets the handle unlock the mutex again.

struct Mutex;
void FUN_1425ddfd0(Mutex* apMutex);   // EnterCriticalSection wrapper
void FUN_1425ddfe0(Mutex* apMutex);   // LeaveCriticalSection wrapper

struct Mutex
{
    void* pDebugInfo;
    void Unlock() { FUN_1425ddfe0(this); }
};

class Runnable
{
public:
    virtual void Run() = 0;
};

struct LockedHolder
{
    Runnable* pObject;    // 00
    void* pReserved;      // 08
    Mutex kMutex;         // 10
};

struct LockedRef
{
    Runnable* pObject;       // 00
    LockedHolder* pHolder;   // 08

    ~LockedRef()
    {
        if (pHolder)
            pHolder->kMutex.Unlock();
    }
};

struct Owner
{
    LockedRef FUN_1425add00();
    void FUN_1425adc40();
};

void Owner::FUN_1425adc40()
{
    LockedRef kRef = FUN_1425add00();
    if (kRef.pObject)
        kRef.pObject->Run();
}
}   // namespace f4m_1425adc40

// @f4 0x1425adc80
namespace f4m_1425adc80 {
struct Mutex
{
	void FUN_1425ddfd0();  // lock
	void FUN_1425ddfe0();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

class LockedList;

struct ListGuard
{
	ListGuard(LockedList* a_list, SharedLock* a_lock) : list(a_list), lock(a_lock)
	{
		if (lock)
			lock->mutex.FUN_1425ddfd0();
	}

	~ListGuard()
	{
		if (lock)
			lock->mutex.FUN_1425ddfe0();
	}

	LockedList* list;  // 00
	SharedLock* lock;  // 08
};

class LockedList
{
public:
	ListGuard FUN_1425adc80();

	uint64_t    unk00;  // 00
	uint64_t    unk08;  // 08
	uint64_t    unk10;  // 10
	SharedLock* lock;   // 18
};

ListGuard LockedList::FUN_1425adc80()
{
	return ListGuard(this, lock);
}
}   // namespace f4m_1425adc80

// @f4 0x1425adcc0
namespace f4m_1425adcc0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Mutex
{
	void FUN_1425ddfd0();  // lock
	void FUN_1425ddfe0();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

class LockedList;

struct ListGuard
{
	ListGuard(LockedList* a_list, SharedLock* a_lock) : list(a_list), lock(a_lock)
	{
		if (lock)
			lock->mutex.FUN_1425ddfd0();
	}

	~ListGuard()
	{
		if (lock)
			lock->mutex.FUN_1425ddfe0();
	}

	LockedList* list;  // 00
	SharedLock* lock;  // 08
};

class LockedList
{
public:
	ListGuard FUN_1425adcc0();

	uint64_t    unk00;  // 00
	uint64_t    unk08;  // 08
	uint64_t    unk10;  // 10
	SharedLock* lock;   // 18
};

ListGuard LockedList::FUN_1425adcc0()
{
	return ListGuard(this, lock);
}
}   // namespace f4m_1425adcc0

// @f4 0x1425add00
namespace f4m_1425add00 {
struct LockState
{
    uint32_t m_state;

    void FUN_1425ddfd0();
    void FUN_1425ddfe0();
};

struct RefBase
{
    uint64_t m_strongCount;
    uint64_t m_weakCount;
};

struct SharedState : RefBase, LockState
{
};

// bnet::_impl::LockedPtr<AsyncOperation, SharedMutex>, named after its destructor.
struct FUN_1425adb20
{
    void* m_target;
    SharedState* m_shared;

    FUN_1425adb20() : m_target(0), m_shared(0) {}
    ~FUN_1425adb20();
};

struct TargetObject
{
    uint64_t m_vtable;
    uint64_t m_reserved08;
    uint64_t m_reserved10;
    SharedState* m_shared;

    FUN_1425adb20 FUN_1425adc80();
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
        {
            m_shared->FUN_1425ddfd0();
        }
    }

    ~SharedLockGuard()
    {
        if (m_shared)
        {
            m_shared->FUN_1425ddfe0();
        }
    }
};

// bnet::_impl::Observer of an asynchronous operation.
struct Observer_1425add00
{
    TargetObject* m_target;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
        {
            return false;
        }
        SharedLockGuard guard(m_shared);
        return m_target != 0;
    }

    FUN_1425adb20 Get();
};

// src: PDB 1.10.155 0x1425add00
FUN_1425adb20 Observer_1425add00::Get()
{
    if (!m_shared)
    {
        return FUN_1425adb20();
    }

    SharedLockGuard outerGuard(m_shared);
    if (IsValid())
    {
        return m_target->FUN_1425adc80();
    }
    return FUN_1425adb20();
}
}   // namespace f4m_1425add00

// @f4 0x1425addc0
namespace f4m_1425addc0 {
struct LockState
{
    uint32_t m_state;

    void FUN_1425ddfd0();
    void FUN_1425ddfe0();
};

struct RefBase
{
    uint64_t m_strongCount;
    uint64_t m_weakCount;
};

struct SharedState : RefBase, LockState
{
};

// bnet::_impl::ConstLockedPtr<AsyncOperation, SharedMutex>, named after its destructor.
struct FUN_1425adb00
{
    void* m_target;
    SharedState* m_shared;

    FUN_1425adb00() : m_target(0), m_shared(0) {}
    ~FUN_1425adb00();
};

struct TargetObject
{
    uint64_t m_vtable;
    uint64_t m_reserved08;
    uint64_t m_reserved10;
    SharedState* m_shared;

    FUN_1425adb00 FUN_1425adcc0();
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
        {
            m_shared->FUN_1425ddfd0();
        }
    }

    ~SharedLockGuard()
    {
        if (m_shared)
        {
            m_shared->FUN_1425ddfe0();
        }
    }
};

// bnet::_impl::Observer of an asynchronous operation.
struct Observer_1425addc0
{
    TargetObject* m_target;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
        {
            return false;
        }
        SharedLockGuard guard(m_shared);
        return m_target != 0;
    }

    FUN_1425adb00 Get() const;
};

// src: PDB 1.10.155 0x1425addc0
FUN_1425adb00 Observer_1425addc0::Get() const
{
    if (!m_shared)
    {
        return FUN_1425adb00();
    }

    SharedLockGuard outerGuard(m_shared);
    if (IsValid())
    {
        return m_target->FUN_1425adcc0();
    }
    return FUN_1425adb00();
}
}   // namespace f4m_1425addc0

// @f4 0x1425ade90
namespace f4m_1425ade90 {
extern const float DAT_142c48d60;
extern "C" void FUN_1425ddfe0(void* apLock);

struct CallbackObj
{
    virtual void VFunc00();
    virtual float VFunc08();
};

struct LockOwner
{
    uint8_t aPad00[0x10];
    uint8_t aLock[8];
};

struct LockedCallback
{
    CallbackObj* pCallback;
    LockOwner* pOwner;

    ~LockedCallback()
    {
        if (pOwner)
            FUN_1425ddfe0(pOwner->aLock);
    }
};

struct CallbackHolder
{
    LockedCallback FUN_1425addc0();
    float FUN_1425ade90();
};

float CallbackHolder::FUN_1425ade90()
{
    {
        LockedCallback kLocked = FUN_1425addc0();
        if (kLocked.pCallback)
            return kLocked.pCallback->VFunc08();
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1425ade90

// @f4 0x1425adf00
namespace f4m_1425adf00 {
// A lock of the network library; acquiring and releasing are out of line
class BnetLock
{
};

void FUN_1425ddfd0(BnetLock* apLock);
void FUN_1425ddfe0(BnetLock* apLock);

extern "C" __declspec(dllimport) void _wassert(const wchar_t* apExpression, const wchar_t* apFile, unsigned int auiLine);

// The subject an observer watches; its lock is at 0x10
class Subject
{
public:
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    BnetLock lock;   // 0x10
};

// A non-owning reference to a subject
template <class T>
class SubjectPtr
{
public:
    SubjectPtr(T* apSubject) : m_pSubject(apSubject) {}
    operator bool() const { return m_pSubject != 0; }
    T* operator->() const { return m_pSubject; }

    T* m_pSubject;
};

// An observer: alive while its first field is set, attached to one subject
class Observer
{
public:
    bool IsAlive() const { return unk00 != 0; }

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    Subject* pSubject;   // 0x10
};

// While the subject exists, the observer must not be alive any more.
void** FUN_1425adf00(Observer* apObserver)
{
    SubjectPtr<Subject> subject(apObserver->pSubject);
    if (subject)
    {
        FUN_1425ddfd0(&subject->lock);
        const bool bAlive = apObserver->IsAlive();
        FUN_1425ddfe0(&subject->lock);
        if (bAlive)
        {
            _wassert(L"!IsAlive()", L"c:\\projects\\tools\\bethesdanet\\current\\bnet-sdk-cpp\\include\\impl\\../impl/pattern/Observer.h", 0x82);
        }
    }
    return &apObserver->unk08;
}
}   // namespace f4m_1425adf00

// @f4 0x1425adf80
namespace f4m_1425adf80 {
struct LockState
{
    uint32_t m_state;

    void FUN_1425ddfd0();
    void FUN_1425ddfe0();
};

struct RefBase
{
    uint64_t m_strongCount;
    uint64_t m_weakCount;
};

struct SharedState : RefBase, LockState
{
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
            m_shared->FUN_1425ddfd0();
    }

    ~SharedLockGuard()
    {
        if (m_shared)
            m_shared->FUN_1425ddfe0();
    }
};

struct AsyncOperationProxy
{
    void* m_observable;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
            return false;
        SharedLockGuard guard(m_shared);
        return m_observable != 0;
    }

    uint64_t* FUN_1425adf00();
    uint64_t FUN_1425adf80();
};

uint64_t AsyncOperationProxy::FUN_1425adf80()
{
    if (IsValid())
        return 0x1000000000006ULL;
    return *FUN_1425adf00();
}
}   // namespace f4m_1425adf80

// @f4 0x1425adff0
namespace f4m_1425adff0 {
// Both thunks end in `jmp [__imp_...]`: the game calls EnterCriticalSection and LeaveCriticalSection through the
// linker's import stubs, not through the IAT slots, so they are declared by address.
void FUN_1425ddfd0(CRITICAL_SECTION* section);   // EnterCriticalSection
void FUN_1425ddfe0(CRITICAL_SECTION* section);   // LeaveCriticalSection

// src: RTTI ??_R0?AVSharedMutex@_impl@bnet@@@8, vtable 0x14304b690. A reference-counted object of 0x38 bytes that an
// observable shares with its observers: vftable (+0x00), reference count (+0x08) and the critical section (+0x10),
// which the constructor (0x1425e9220) initialises with a spin count of 100 and the destructor (0x1425e9730) deletes.
namespace bnet { namespace _impl {
class SharedMutex
{
public:
    void* vftable;                        // +0x00
    unsigned int m_refCount;              // +0x08
    CRITICAL_SECTION m_criticalSection;   // +0x10
};
} }

// The observer of bnet's observable/observer pair, as far as this function reads it (no RTTI; the shared map names its
// constructor Handle::Handle(Source*) at 0x1425ada70): the observed object (+0x00; the Release of a sibling instance,
// 0x142597100, clears it under the shared mutex and then drops the mutex), an unknown pointer (+0x08) and that mutex
// (+0x10).
class ObservableObserver
{
public:
    bool FUN_1425adff0() const;

    void* m_pObservable;                        // +0x00
    void* unk08;                                // +0x08
    bnet::_impl::SharedMutex* m_pSharedMutex;   // +0x10
};

// True while the observer still refers to its observable. The reference is read under the shared mutex because Release
// clears it under the same mutex; an observer without a mutex has nothing to lock (and no reference either).
bool ObservableObserver::FUN_1425adff0() const
{
    bnet::_impl::SharedMutex* mutex = m_pSharedMutex;
    if (!mutex)
        return false;
    FUN_1425ddfd0(&mutex->m_criticalSection);
    bool attached;
    // Q14: both arms assign the same value; kept as a branch, it leaves the mutex pointer in a volatile register and
    // the section's address in a callee-saved one across the two calls, as in the game
    if (m_pSharedMutex != nullptr)
        attached = m_pObservable != nullptr;
    else
        attached = m_pObservable != nullptr;
    FUN_1425ddfe0(&mutex->m_criticalSection);
    return attached;
}
}   // namespace f4m_1425adff0
