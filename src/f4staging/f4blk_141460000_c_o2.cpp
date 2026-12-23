// src/f4staging/f4blk_141460000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14146c010
namespace f4m_14146c010 {
// Intrusively reference-counted object (count at +8, deleting destructor in slot 0).
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    long refCount;
};

// Smart pointer that adds a reference to the new object before releasing the old one.
template <class T>
class RefPointer {
public:
    T* object;

    RefPointer() : object(0) {}
    RefPointer& operator=(const RefPointer& other) {
        T* old = object;
        T* incoming = other.object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

// Global script owner; only its shared object pointer at +0xb0 is read here.
struct ScriptOwner;
extern ScriptOwner* DAT_1458d3308;

// Lock plus handler array, built by its own out-of-line constructor.
struct LockedHandlerArray {
    LockedHandlerArray() { FUN_1412e8940(); }
    LockedHandlerArray* FUN_1412e8940();
};

namespace GameScript {
class TeleportEventHandler;
}
extern GameScript::TeleportEventHandler* DAT_145add3c0;

// Static singleton base: registers the derived object as the instance.
template <class T>
struct TeleportSingleton {
    uint8_t unk08;
    TeleportSingleton() { DAT_145add3c0 = static_cast<T*>(this); }
};

namespace GameScript {
class TeleportEventHandler : public TeleportSingleton<TeleportEventHandler> {
public:
    TeleportEventHandler();
    virtual ~TeleportEventHandler();
    virtual int ProcessEvent(const void* event, void* source);

    RefPointer<RefCountedObject> unk10;
    LockedHandlerArray unk18;
};

// src: RTTI (stores the vtable of GameScript::TeleportEventHandler)
TeleportEventHandler::TeleportEventHandler() {
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(DAT_1458d3308);
    unk10 = *reinterpret_cast<const RefPointer<RefCountedObject>*>(owner + 0xb0);
}
}
}   // namespace f4m_14146c010

// @f4 0x14146c0a0
namespace f4m_14146c0a0 {
uint64_t FUN_1412e9f50(uint64_t, uint8_t);
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
class DispatchInterface14146c0a0_4b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142db53b8[];
extern uint64_t DAT_145add3c0;

uint64_t FUN_14146c0a0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142db53b8);
    FUN_1412e9f50((arg1 + 0x20), 1);
    FUN_141b10fc0(arg1 + 0x30);
    const uint64_t callResult3 = FUN_141b11250(arg1 + 0x20);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value5 == 0) {
        DAT_145add3c0 = 0;
        return callResult3;
    }
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value5 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        DAT_145add3c0 = 0;
        return callResult3;
    }
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface14146c0a0_4b*>(value5)->Invoke(1);
    DAT_145add3c0 = 0;
    return callResult4;
}
}   // namespace f4m_14146c0a0

// @f4 0x14146c110
namespace f4m_14146c110 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1412e8980(void*);

void FUN_14146c110(Object* apArg1)
{
    FUN_1412e8980(&apArg1->m18);
}
}   // namespace f4m_14146c110

// @f4 0x14146c120
namespace f4m_14146c120 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1412e8a20(void*);

void FUN_14146c120(Object* apArg1)
{
    FUN_1412e8a20(&apArg1->m18);
}
}   // namespace f4m_14146c120

// @f4 0x14146c130
namespace f4m_14146c130 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	Member18_Object k18;
};

extern char DAT_142db53d4[];
void FUN_1412e8b10(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void FUN_14146c130(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1412e8b10(&apThis->k18, auiArg1, auiArg2, auiArg3, DAT_142db53d4, apThis->u10);
}
}   // namespace f4m_14146c130

// @f4 0x14146c160
namespace f4m_14146c160 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1412e8d80(void*);

void FUN_14146c160(Object* apArg1)
{
    FUN_1412e8d80(&apArg1->m18);
}
}   // namespace f4m_14146c160

// @f4 0x14146c170
namespace f4m_14146c170 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1412e8e60(void*);

void FUN_14146c170(Object* apArg1)
{
    FUN_1412e8e60(&apArg1->m18);
}
}   // namespace f4m_14146c170

// @f4 0x14146c180
namespace f4m_14146c180 {
class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    template <class Fx>
    BSTThreadScrapFunction(Fx f) : std::function<F>(f, BSTThreadScrapSTLAllocator<void>()) {}
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}

extern const BSFixedString DAT_145adf5b8;

namespace GameScript
{
    namespace Internal
    {
        class BroadcastEventManager
        {
        public:
            void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName,
                           const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                           const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
        };
    }

    class TeleportEventHandler
    {
    public:
        void PlayerTeleported() const throw();

        void* unk00[2];
        BSScript::IVirtualMachine* pVM;
        Internal::BroadcastEventManager kBroadcaster;
    };

    // src: PC_PDB_2019 0x14146c180
    void TeleportEventHandler::PlayerTeleported() const throw()
    {
        kBroadcaster.Broadcast(*pVM, DAT_145adf5b8, &BSScript::ZeroFunctionArguments, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
}
}   // namespace f4m_14146c180

// @f4 0x14146c220
namespace f4m_14146c220 {
// src: PC_PDB_2019 0x14146c220 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142d8e0e0[];
extern uint8_t DAT_142db53e0[];
extern uint8_t DAT_142db5410[];
void FUN_140a18c60(uint8_t*, uint8_t*, uint8_t*);
void FUN_1412e9030(uint8_t*, uint8_t*, uint8_t*, uint64_t, uint8_t*, uint8_t*);
void FUN_141b41ca0(uint8_t*);
void FUN_141b41e60(uint8_t*);
void FUN_14270a120(uint8_t*);
void FUN_14270a140(uint8_t*);
void FUN_14270a8f0(uint8_t*, uint8_t*, int32_t);

void FUN_14146c220(uint8_t* self, uint8_t* a1, uint64_t a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t l78[2];
    uint64_t l68[2];
    uint64_t l58[10];
    uint64_t h8;
    *(uint64_t*)((uint8_t*)l58 + 0x40) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l58 + 0x48) = 0;
    FUN_140a18c60(((uint8_t*)l58), DAT_142d8e0e0, a1);
    h8 = (uint64_t)a1;
    FUN_14270a120(((uint8_t*)l78));
    *(uint64_t*)((uint8_t*)l78) = (uint64_t)DAT_142db5410;
    *(uint64_t*)((uint8_t*)l78 + 0x8) = (uint64_t)(uint8_t*)&h8;
    FUN_141b41ca0(((uint8_t*)l68));
    FUN_14270a8f0((uint8_t*)a4, ((uint8_t*)l78), 0);
    FUN_141b41e60(((uint8_t*)l68));
    FUN_14270a140(((uint8_t*)l78));
    FUN_1412e9030((self + 0x18), (uint8_t*)((*(uint64_t*)((uint8_t*)l58 + 0x40) != (uint64_t)0) ? *(uint64_t*)((uint8_t*)l58 + 0x40) : (uint64_t)DAT_142c4bb83), DAT_142db53e0, a2, (uint8_t*)a3, (uint8_t*)a4);
}
}   // namespace f4m_14146c220

// @f4 0x14146c330
namespace f4m_14146c330 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_14146c330(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sTeleport Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14146c330

// @f4 0x14146c390
namespace f4m_14146c390 {
extern char DAT_142db5410;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14146c390(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5410;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14146c390

// @f4 0x14146c480
namespace f4m_14146c480 {
extern char DAT_142db5410;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14146c480(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5410;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14146c480

// @f4 0x14146c4f0
namespace f4m_14146c4f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14146c4f0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14146c4f0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14146c4f0

// @f4 0x14146c510
namespace f4m_14146c510 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4a19ab8e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4a19ab8e* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_4a19ab8e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4a19ab8e* CachedErrorMessageImpl_4a19ab8e::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14146c510

// @f4 0x14146c580
namespace f4m_14146c580 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142db53b8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145add3c0;
void* FUN_1412e9f50(void*, unsigned char);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b11250(void*);

void* FUN_14146c580(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142db53b8;
    FUN_1412e9f50(&apArg1->m20, 1);
    FUN_141b10fc0(&apArg1->m30);
    FUN_141b11250(&apArg1->m20);
    if (apArg1->m10 != 0)
    {
        Object2* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    DAT_145add3c0 = 0;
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
}   // namespace f4m_14146c580

// @f4 0x14146c630
namespace f4m_14146c630 {
struct BSFixedString_14146c630 {
    const char* data;
    bool operator==(const BSFixedString_14146c630& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_14146c630 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db53f0[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_14146c630* FUN_141b41d40(BSFixedString_14146c630* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_14146c630* FUN_141b41e70(BSFixedString_14146c630* self, const char* s);
    BSFixedString_14146c630* FUN_141b41ed0(BSFixedString_14146c630* self, const BSFixedString_14146c630& rhs);
}

struct BSStringT_14146c630 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_14146c630() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_14146c630 {
    void* vtbl;
    const char** pStr;
    BSFixedString_14146c630 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14146c630
    void GetErrorMsg(BSFixedString_14146c630* arMessage) const;
};

void CachedErrorMessageImpl_14146c630::GetErrorMsg(BSFixedString_14146c630* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_14146c630 b;
            FUN_140550b00(&b, DAT_142db53f0, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_14146c630*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_14146c630

// @f4 0x14146c770
namespace f4m_14146c770 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14146c770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14146c770

// @f4 0x14146c7c0
namespace f4m_14146c7c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14146c7c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14146c7c0

// @f4 0x14146c810
namespace f4m_14146c810 {
namespace GameScript { class TimerEventHandler; }
extern GameScript::TimerEventHandler* DAT_1459da230;
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];
extern void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
extern void FUN_141b10d00(BSTArrayBase*) throw();
extern bool FUN_141b10d50(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned auiReserveSize, unsigned auiElemSize) throw();

template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() throw() { DAT_1459da230 = static_cast<T*>(this); }
    char bState;
};

struct RefCounted {
    virtual ~RefCounted();
    long refCount;
};

class GameVM {
public:
    char pad[0xb0];
    RefCounted* spVM;
};
extern GameVM* DAT_1458d3308;

struct SmartVM {
    RefCounted* ptr;
    SmartVM() throw() : ptr(0) {}
};

struct ReserveFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct ArrayBlock {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    explicit ArrayBlock(unsigned itemSize) throw() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        ReserveFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), 0, itemSize);
        functor.vtable = DAT_142c496c8;
    }
};

struct TimerLockInit : BSSpinLock {
    TimerLockInit() throw() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace GameScript {
class TimerEventHandler : public BSTSingletonSDM<TimerEventHandler> {
public:
    TimerEventHandler(GameVM* apGameVM) throw();
    virtual ~TimerEventHandler();

    GameVM& rGameVM;
    SmartVM pVM;
    TimerLockInit WaitTimerLock;
    ArrayBlock WaitingTimers;
    ArrayBlock MenuModeWaitingTimers;
    ArrayBlock GameTimeWaitingTimers;
    TimerLockInit TimerLock;
    ArrayBlock TimerQueue;
    ArrayBlock TimerGameTimeQueue;
};

// src: PC_PDB_2019 0x14146c810
TimerEventHandler::TimerEventHandler(GameVM* apGameVM) throw()
    : rGameVM(*apGameVM), WaitingTimers(16), MenuModeWaitingTimers(16), GameTimeWaitingTimers(16),
      TimerQueue(8), TimerGameTimeQueue(8)
{
    RefCounted* vm = DAT_1458d3308->spVM;
    RefCounted* old = pVM.ptr;
    if (vm != old) {
        if (vm)
            _InterlockedIncrement(&vm->refCount);
        pVM.ptr = vm;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
}
}
}   // namespace f4m_14146c810

// @f4 0x14146ca00
namespace f4m_14146ca00 {
uint64_t FUN_141472520(uint64_t);
uint64_t FUN_1414724a0(uint64_t);
class DispatchInterface14146ca00_5e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142db5548[];
extern uint64_t DAT_1459da230;

uint64_t FUN_14146ca00(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x90) - 0x90) = reinterpret_cast<uintptr_t>(DAT_142db5548);
    FUN_141472520((arg1 + 0x90));
    FUN_141472520(arg1 + 0x78);
    FUN_1414724a0(arg1 + 0x58);
    FUN_1414724a0(arg1 + 0x40);
    const uint64_t callResult5 = FUN_1414724a0(arg1 + 0x28);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value7 == 0) {
        DAT_1459da230 = 0;
        return callResult5;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        DAT_1459da230 = 0;
        return callResult5;
    }
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface14146ca00_5e*>(value7)->Invoke(1);
    DAT_1459da230 = 0;
    return callResult6;
}
}   // namespace f4m_14146ca00

// @f4 0x14146ca80
namespace f4m_14146ca80 {
// Sums the counts of four sub-lists of a holder under memory context 0x12.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145adf618;
extern void* DAT_145adf620;
extern void* DAT_145aa4388;

int FUN_141374e60(void* p);
int FUN_141374ed0(void* p);
int FUN_141374f40(void* p);
void FUN_14146f030(void* ctx, void* list, int n);
void FUN_14146f1c0(void* ctx, void* list, int n, int* out, void* tag);
bool FUN_140e99520(void* p);

struct ContextSave_FUN_14146ca80
{
    explicit ContextSave_FUN_14146ca80(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct List18_FUN_14146ca80 { uint64_t unk00, unk08, unk10; };
struct List20_FUN_14146ca80 { uint64_t unk00, unk08, unk10, unk18; };

struct Counter_FUN_14146ca80
{
    uint64_t unk00;
    uint64_t unk08;
    void* source;
    uint64_t unk18;
    uint64_t unk20;
    List18_FUN_14146ca80 listA;
    List18_FUN_14146ca80 listB;
    List20_FUN_14146ca80 listC;
    List18_FUN_14146ca80 listD;
    List18_FUN_14146ca80 listE;
};

void FUN_14146ca80(Counter_FUN_14146ca80* self, uint32_t* out)
{
    ContextSave_FUN_14146ca80 save(0x12);
    int a = FUN_141374e60(self->source);
    int b = FUN_141374ed0(self->source);
    int c = FUN_141374f40(self->source);
    {
        Counter_FUN_14146ca80* r = self;
        FUN_14146f030(&r, &self->listA, a);
        FUN_14146f030(&r, &self->listB, b);
        FUN_14146f030(&r, &self->listC, c);
    }
    {
        Counter_FUN_14146ca80* r2 = self;
        int first = 0;
        FUN_14146f1c0(&r2, &self->listD, a, &first, &DAT_145adf618);
        int second = 0;
        int count = 0;
        if (!FUN_140e99520(DAT_145aa4388))
        {
            FUN_14146f1c0(&r2, &self->listE, c, &count, &DAT_145adf620);
            second = count;
        }
        *out = first + second;
    }
    save.Restore();
}
}   // namespace f4m_14146ca80

// @f4 0x14146cbb0
namespace f4m_14146cbb0 {
inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}
extern void FUN_1400244d0(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  QueueLock(BSSpinLock &lock) : mutex(&lock) { FUN_1400244d0(mutex, 0); }
  void release() {
    if (mutex)
      unlock(*mutex);
  }
};

struct Listener {
  virtual ~Listener();
  long references;
};
struct ListenerEntry {
  void *event;
  Listener *listener;
  void release() const {
    Listener *object = listener;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};
struct Registration {
  long references;
};
void FUN_141473080(Registration *, unsigned);
struct RegistrationEntry {
  Registration *record;
  void release() const {
    Registration *object = record;
    if (object && !_InterlockedDecrement(&object->references))
      FUN_141473080(object, 1);
  }
};
template <class T> void releaseEntries(T *current, unsigned count) {
  for (unsigned i = 0; i < count; ++i)
    current[i].release();
}
template <class T> struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct EventRegistry {
  char registryBase[0x20];
  BSSpinLock listenersLock;
  EntryArray<ListenerEntry> listeners, pendingAdds, pendingRemoves;
  BSSpinLock registrationsLock;
  EntryArray<RegistrationEntry> registrations, pendingRegistrations;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct Context {
  unsigned previous;
  Context() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  void restore() { DAT_146a8c9c0 = previous; }
};
void FUN_14146cbb0(EventRegistry &registry) {
  Context context;
  QueueLock listeners(registry.listenersLock);
  {
    EntryArray<ListenerEntry> &entries = registry.listeners;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<ListenerEntry> &entries = registry.pendingAdds;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<ListenerEntry> &entries = registry.pendingRemoves;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  listeners.release();
  QueueLock registrations(registry.registrationsLock);
  {
    EntryArray<RegistrationEntry> &entries = registry.registrations;
    if (entries.data) {
      releaseEntries(static_cast<RegistrationEntry *>(entries.data),
                     entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<RegistrationEntry> &entries = registry.pendingRegistrations;
    if (entries.data) {
      releaseEntries(static_cast<RegistrationEntry *>(entries.data),
                     entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  registrations.release();
  context.restore();
}
}   // namespace f4m_14146cbb0
