// src/f4staging/f4blk_142570000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <map>
#include <windows.h>
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include "MemoryManager.h"
#include <vector>

// @f4 0x142577070
namespace f4m_142577070 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard_142577070
{
    explicit CriticalSectionGuard_142577070(void* s) throw() : section(s) { EnterCriticalSection(section); }
    ~CriticalSectionGuard_142577070() throw() { if (section) LeaveCriticalSection(section); }

    void* section;
};

struct Entry_142577070;

struct Registry_142577070
{
    char pad00[0x148];
    std::map<uint64_t, Entry_142577070*> entries;   // 0x148
    char lock[0x28];                                 // 0x158

    Entry_142577070* FUN_142577070(uint64_t key);
};

Entry_142577070* Registry_142577070::FUN_142577070(uint64_t key)
{
    CriticalSectionGuard_142577070 guard(lock);
    Entry_142577070* result = 0;
    std::map<uint64_t, Entry_142577070*>::iterator it = entries.find(key);
    if (it != entries.end())
        result = it->second;
    return result;
}
}   // namespace f4m_142577070

// @f4 0x142577120
namespace f4m_142577120 {
// The spin-then-sleep wait (as in the verified 0x1427af460 and 0x1424ac560).
// Q14: the sleep counter in this object, not a plain local: with a plain local the counter and the request ID swap
// their callee-saved registers (rdi/rbx) and save slots.
struct SpinWait
{
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSCriticalSection, 40 bytes: the Win32 critical section); member names reasoned
class BSCriticalSection
{
public:
    void Enter() { EnterCriticalSection(&CriticalSection); }
    void Leave() { LeaveCriticalSection(&CriticalSection); }

    CRITICAL_SECTION CriticalSection;
};

// src: reasoned name (the status of a request's bnet state, 0x1000000000006 while it is still pending)
unsigned __int64 FUN_1425adf80(void* apRequestState);
// src: reasoned name (runs the bnet service's pending work when the service exists)
void FUN_1425b0830();

namespace BSPlatform
{
    // src: PC_PDB_2019 (BNetResult); the names of the values used here are reasoned
    enum BNetResult
    {
        BNET_SUCCESS = 0,
        BNET_INVALID_REQUEST = 2,
        BNET_REQUEST_NOT_FOUND = 4
    };

    // src: RTTI (BSPlatform::BSAsyncRequestBase has a vtable); the request state at +8 is reasoned: only its address is
    // used here, and the status call reads +0x0 and +0x10 of it
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        unsigned char RequestState[0x18];
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform: AsyncRequests +0x148, AsyncRequestsCS +0x158); the members
    // before them are left as one gap
    class BSBethesdaPlatform
    {
    public:
        unsigned char pad000[0x148];
        std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
        BSCriticalSection AsyncRequestsCS;

    private:
        BNetResult FlushRequest(unsigned __int64 auiRequestId);
    };

    const unsigned __int64 BNET_STATUS_PENDING = 0x1000000000006ULL;  // src: reasoned name (see FUN_1425adf80)

    // src: PC_PDB_2019 0x142577120
    BNetResult BSBethesdaPlatform::FlushRequest(unsigned __int64 auiRequestId)
    {
        if (auiRequestId != static_cast<unsigned __int64>(-1))
        {
            AsyncRequestsCS.Enter();
            std::map<unsigned __int64, BSAsyncRequestBase*>::iterator it = AsyncRequests.find(auiRequestId);
            if (it != AsyncRequests.end())
            {
                SpinWait spinWait;
                for (; it != AsyncRequests.end(); it = AsyncRequests.find(auiRequestId))
                {
                    if (it->second == NULL)
                        break;
                    // Q14: the state's address in a local before the call: written in the call itself, the map's
                    // head pointer moves from r8 to rdx in the first find (12 rows)
                    void* pRequestState = it->second->RequestState;
                    if (FUN_1425adf80(pRequestState) != BNET_STATUS_PENDING)
                        break;
                    AsyncRequestsCS.Leave();
                    spinWait.Wait();
                    FUN_1425b0830();
                    AsyncRequestsCS.Enter();
                }

                AsyncRequestsCS.Leave();
                return BNET_SUCCESS;
            }

            AsyncRequestsCS.Leave();
            return BNET_REQUEST_NOT_FOUND;
        }

        return BNET_INVALID_REQUEST;
    }
}
}   // namespace f4m_142577120

// @f4 0x1425772d0
namespace f4m_1425772d0 {
// Same code as 0x141085560 (matched). Original name unknown.

void FUN_1425c3220(void*, void*, void*);

void FUN_1425772d0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1425c3220(apArg1, apArg3, apArg2);
}
}   // namespace f4m_1425772d0

// @f4 0x142577420
namespace f4m_142577420 {
extern "C" {
    void FUN_1425777c0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142577420 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142577420(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142577420();
};

UniquePtr_142577420 FUN_142577420(void* ptr) {
    return UniquePtr_142577420(ptr, &FUN_1425777c0);
}
}   // namespace f4m_142577420

// @f4 0x142577480
namespace f4m_142577480 {
// The Bethesda.net SDK's allocation hook (no symbol yet).
extern "C" void* (*g_1465a34b8)(size_t aSize);

namespace bnet
{
	class BNetErrorResult;
	struct EmptyStatus;

	enum BNetError
	{
	};

	template <class Result, class Status>
	class Callback
	{
	public:
		Callback(const Callback& arCallback);
		virtual ~Callback();

		unsigned char pad08[0x140 - 8];
	};

	template <class CallbackT, class Function>
	class CallbackWrapper : public CallbackT
	{
	public:
		virtual ~CallbackWrapper() {}

		Function pfnCallback;
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr();

		T* pObject;
	};

	namespace _impl
	{
		struct UniquePtrFactory
		{
			template <class T>
			static UniquePtr<T> Create(T* apObject);
		};
	}

	struct CallbackFactory
	{
		template <class T, class A1>
		static UniquePtr<T> Create(A1&& a1)
		{
			return _impl::UniquePtrFactory::Create<T>(new (g_1465a34b8(sizeof(T))) T(a1));
		}
	};

	typedef CallbackWrapper<Callback<BNetErrorResult, EmptyStatus>, void (*)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&)> ErrorResultCallbackWrapper;
}

// src: PC_PDB_2019 0x142577480
template bnet::UniquePtr<bnet::ErrorResultCallbackWrapper> bnet::CallbackFactory::Create<bnet::ErrorResultCallbackWrapper, const bnet::ErrorResultCallbackWrapper&>(const bnet::ErrorResultCallbackWrapper& a1);
}   // namespace f4m_142577480

// @f4 0x142577510
namespace f4m_142577510 {
extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577510
template <>
UniquePtr<Wrapper> CallbackFactory::Create<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(Wrapper));
    Wrapper* callback = ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_142577510

// @f4 0x1425775a0
namespace f4m_1425775a0 {
extern "C" {
    void FUN_1425777f0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425775a0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425775a0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425775a0();
};

UniquePtr_1425775a0 FUN_1425775a0(void* ptr) {
    return UniquePtr_1425775a0(ptr, &FUN_1425777f0);
}
}   // namespace f4m_1425775a0

// @f4 0x142577600
namespace f4m_142577600 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    __int64 m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x207u];
    void* m248; // +0x248
    unsigned char m250; // +0x250
    int8_t pad251[0x1ff];
    void* m450; // +0x450
};

extern uint8_t DAT_143038568[];
extern Object2* (*DAT_1465a34b8)(int, void*, void*, void*, int32_t);
void* FUN_1425775a0(void*, Object2*);

void* FUN_142577600(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    Object2* result;
    result = (Object2*)(DAT_1465a34b8(0x458, apArg2, apArg3, apArg4, 0));
    Object2* value4;
    if (0 != result) {
        void* value2 = (&apArg2->m0)[0];
        result->m8 = -1;
        (&result->m10)[0] = 0;
        result->m20 = 0;
        (&result->m28)[0] = -1;
        result->m38 = 0;
        result->m40 = 0;
        result->m248 = 0;
        result->m250 = 0;
        (&result->m0)[0] = DAT_143038568;
        (&result->m450)[0] = value2;
        value4 = result;
    } else {
        value4 = 0;
    }
    FUN_1425775a0(apArg1, value4);
    return apArg1;
}
}   // namespace f4m_142577600

// @f4 0x1425776c0
namespace f4m_1425776c0 {
namespace bnet {
struct FixedString;
}
void FUN_14257a330(bnet::FixedString* apThis, const char* apText, uint64_t auiLength);
namespace bnet {

struct FixedString {
    FixedString& operator=(const FixedString& arOther) { uiLength = 0; acBuffer[0] = 0; FUN_14257a330(this, arOther.acBuffer, arOther.uiLength); return *this; }
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

struct BNetErrorResult {
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
    BNetErrorResult& operator=(const BNetErrorResult& arOther)
    {
        uiCode = arOther.uiCode;
        kMessage = arOther.kMessage;
        return *this;
    }
};

struct BNetError { uint64_t unk; };
struct EmptyStatus { uint64_t unk; };

template <class R, class S>
class Callback {
public:
    void* vtable;
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    BNetError m_error;
    S m_status;
    template <class T> void DefaultData();
};

// src: PC_PDB_2019 0x1425776c0
template <> template <>
void Callback<BNetErrorResult, EmptyStatus>::DefaultData<BNetErrorResult>()
{
    m_data = BNetErrorResult();
}

}
}   // namespace f4m_1425776c0

// @f4 0x142577700
namespace f4m_142577700 {
struct GameHeapObject
{
    virtual void unknown000(int deletionFlag) = 0;
};

extern void (*DAT_1465a34c0)(GameHeapObject* object);

void FUN_142577700(GameHeapObject* object)
{
    if (object == NULL)
        return;
    object->unknown000(0);
    DAT_1465a34c0(object);
}
}   // namespace f4m_142577700

// @f4 0x142577730
namespace f4m_142577730 {
extern void *DAT_1465a34c0;

struct PolymorphicObject
{
    virtual ~PolymorphicObject();
};

void FUN_142577730(PolymorphicObject *object)
{
    if (object)
    {
        object->~PolymorphicObject();
        ((void (*)(void *))DAT_1465a34c0)(object);
    }
}
}   // namespace f4m_142577730

// @f4 0x142577760
namespace f4m_142577760 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142577760(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142577760

// @f4 0x142577790
namespace f4m_142577790 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142577790(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142577790

// @f4 0x1425777c0
namespace f4m_1425777c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425777c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425777c0

// @f4 0x1425777f0
namespace f4m_1425777f0 {
// bnet::_impl::Memory::Deleter<BSPlatform::BSTerminatedCallback>  // src: PDB 1.10.155

struct BSTerminatedCallback;  // src: PDB 1.10.155

// The callback object starts with a pointer to its dispatch table; slot 0 is
// the vector deleting destructor, which takes the object and a flags word.
struct BSTerminatedCallbackVtbl  // src: PDB 1.10.155
{
    void (*dtr_BaseCallback)(BSTerminatedCallback*, int);
};

struct BSTerminatedCallback  // src: PDB 1.10.155
{
    BSTerminatedCallbackVtbl* vtable;
};

typedef void (*DeallocateFn)(BSTerminatedCallback*);

// The allocator's deallocate routine is stored as a function pointer here.
extern DeallocateFn DAT_1465a34c0;

void FUN_1425777f0(BSTerminatedCallback* ptr)
{
    if (ptr != nullptr)
    {
        ptr->vtable->dtr_BaseCallback(ptr, 0);
        DAT_1465a34c0(ptr);
    }
}
}   // namespace f4m_1425777f0

// @f4 0x142577820
namespace f4m_142577820 {
extern bool DAT_1438b09ac;
extern int DAT_1438b09b0;

// Writes one formatted line to the log for the given channel name.
void FUN_1425a7380(int level, int category, const char* channel, const char* format, va_list args);

// Logs a formatted message on the "BDK Memory" channel when that channel is enabled.
void FUN_142577820(int level, const char* format, ...)
{
    if (DAT_1438b09ac)
    {
        va_list args;
        va_start(args, format);
        FUN_1425a7380(level, DAT_1438b09b0, "BDK Memory", format, args);
        va_end(args);
    }
}
}   // namespace f4m_142577820

// @f4 0x142577860
namespace f4m_142577860 {
namespace bnet {

enum BNetError { BNET_OK = 0 };
struct EmptyStatus { uint64_t unk; };

struct FixedString {
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

class BNetErrorResult {
public:
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Invoke();
};

template <class R, class S>
class Callback : public BaseCallback {
public:
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    uint64_t m_error;
    S m_status;
    Callback() : m_operationId(~0ULL), m_dataSet(false), m_error(BNET_OK) {}
};

template <class C, class F>
class CallbackWrapper : public C {
public:
    F m_function;
    CallbackWrapper(F afFunction) : m_function(afFunction) {}
    virtual void Invoke();
};

typedef void (*CallbackFn)(uint64_t, BNetErrorResult&&, BNetError, const EmptyStatus&);

template <class C, class F>
CallbackWrapper<C, F*> MakeCallback(F& afFunction)
{
    return CallbackWrapper<C, F*>(&afFunction);
}

}

// src: PC_PDB_2019 0x142577860
bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn> FUN_142577860(void (&afFunction)(uint64_t, bnet::BNetErrorResult&&, bnet::BNetError, const bnet::EmptyStatus&))
{
    return bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn>(&afFunction);
}
}   // namespace f4m_142577860

// @f4 0x1425778a0
namespace f4m_1425778a0 {
// src: PC_PDB_2019 0x1425778a0

extern "C" {
    extern void* (*DAT_1465a34b8)(size_t);
}

namespace bnet {

class BNetErrorResult;
struct EmptyStatus;
enum BNetError {};

template <class Res, class Stat>
class Callback {
public:
    virtual ~Callback();
    char m_pad[0x138];
    Callback(const Callback&);
};

template <class Base, class Fn>
class CallbackWrapper : public Base {
public:
    Fn m_fn;
    virtual ~CallbackWrapper();
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = DAT_1465a34b8(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

typedef bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> CB;
typedef void (*Fn)(unsigned __int64, bnet::BNetErrorResult&&, bnet::BNetError, bnet::EmptyStatus const&);
typedef bnet::CallbackWrapper<CB, Fn> CW;

template CW* bnet::_impl::Memory::New<CW, CW const&>(CW const& arg1);
}   // namespace f4m_1425778a0

// @f4 0x142577910
namespace f4m_142577910 {
extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577910
template <>
Wrapper* Memory::New<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(Wrapper));
    return ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
}
}
}
}   // namespace f4m_142577910

// @f4 0x142577980
namespace f4m_142577980 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    Object2* FUN_142577980() throw();
};

struct Object2
{
    void* volatile m0; // +0x0
    volatile __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    volatile __int64 m28; // +0x28
    bool pad30[0x8];
    void* m38; // +0x38
    volatile uint8_t m40; // +0x40
    bool pad41[0x207];
    void* volatile m248; // +0x248
    volatile unsigned char m250; // +0x250
    uint8_t pad251[0x1ff];
    void* m450; // +0x450
    ~Object2() throw() {}
    __forceinline Object2& operator=(const Object2& rhs_) { m8 = rhs_.m8; m10 = (&rhs_.m10)[0]; m20 = (&rhs_.m20)[0]; m28 = (&rhs_.m28)[0]; m38 = (&rhs_.m38)[0]; m40 = rhs_.m40; m250 = (&rhs_.m250)[0]; m450 = (&rhs_.m450)[0]; memcpy(pad11, (&rhs_.pad11)[0], sizeof(pad11)); memcpy(pad30, (&rhs_.pad30)[0], sizeof(pad30)); memcpy(pad41, rhs_.pad41, sizeof(pad41)); memcpy(pad251, (&rhs_.pad251)[0], sizeof(pad251)); return *this; }
};

extern unsigned char DAT_143038568[];
extern Object2* (*DAT_1465a34b8)(uint32_t);

Object2* Object::FUN_142577980()
{
    union { Object2* result; unsigned char pad_1[12]; };
    Object& self = *this;
    
    
    result = DAT_1465a34b8(0x458);
    Object2* ret_p2;
    
    if (0 != result)
      {
          void* value2 = (&self.m0)[0];
          (&result->m10)[0] = 0;
          (&result->m20)[0] = 0;
          (&result->m8)[0] = -1;
          (&result->m28)[0] = -1;
          (&result->m40)[0] = 0;
          (&result->m38)[0] = 0;
          (&result->m248)[0] = 0;
          (&result->m250)[0] = 0;
          (&result->m0)[0] = DAT_143038568;
          (&result->m450)[0] = value2;
          { ret_p2 = result; goto exit_p2; }
      }
      ret_p2 = (Object2*)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_142577980

// @f4 0x1425779f0
namespace f4m_1425779f0 {
// src: PC_PDB_2019 0x1425779f0
namespace bnet {

enum BNetError {};

class BNetErrorResult {
public:
    virtual ~BNetErrorResult();
};

struct EmptyStatus {};

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class FuncType>
class CallbackWrapper : public CallbackType {
public:
    virtual ~CallbackWrapper();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef void (*ErrorCallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&);
typedef CallbackWrapper<ErrorCallback, ErrorCallbackFn> ErrorCallbackWrapper;

template UniquePtr<ErrorCallback> UniquePtr<ErrorCallbackWrapper>::StaticCast<ErrorCallback, ErrorCallbackWrapper>(
    UniquePtr<ErrorCallbackWrapper>&& ptr,
    void (*newDeleter)(ErrorCallback*));

} // namespace bnet
}   // namespace f4m_1425779f0

// @f4 0x142577a20
namespace f4m_142577a20 {
struct Object;

void FUN_142577790();
void FUN_1425779f0(Object* object, void* key, void (*callback)(), void* context, int flags);

Object* FUN_142577a20(Object* object, void* key, void* descriptor, void* context)
{
    FUN_1425779f0(object, key, FUN_142577790, context, 0);
    return object;
}
}   // namespace f4m_142577a20

// @f4 0x142577a50
namespace f4m_142577a50 {
// FUN_142577a50: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142577a50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142577a50(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142577a50* FUN_142577a50(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142577a50) < a_count ||
               (block = HeapAllocate_142577a50(a_count * sizeof(Item_142577a50))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142577a50*>(block);
}
}   // namespace f4m_142577a50
