// src/f4staging/f4blk_142610000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <new>
#include <stdint.h>

// @f4 0x14261c020
namespace f4m_14261c020 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class CdpKeyResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>;

}
}   // namespace f4m_14261c020

// @f4 0x14261c090
namespace f4m_14261c090 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetDownloadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetDownloadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14261c090

// @f4 0x14261c0c0
namespace f4m_14261c0c0 {
// src: placeholder name FUN_14261c0c0 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14261c0c0)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_143052170;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_14261c0c0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_143052170;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14261c0c0

// @f4 0x14261c130
namespace f4m_14261c130 {
namespace bnet {

class CdpKeyResult;
class HttpResponseInfo;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* FUN_14261c130(uint32_t flags);

    R m_data;                   // 0x18
};

template class Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>;

}

// src: PC_PDB_2019 0x14261c130
template <class R, class A>
void* bnet::Callback<R, A>::FUN_14261c130(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14261c130

// @f4 0x14261c1a0
namespace f4m_14261c1a0 {
// FUN_14261c1a0: scalar deleting destructor for bnet::Callback.  // src: reasoned

namespace bnet {

class FileChunk {};
class HttpResponseInfo {};

template<class T> class UniquePtr {
    T* m_ptr;
public:
    ~UniquePtr() {}
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template<class T, class U> class Callback : public BaseCallback {
    char m_pad[0x10];
    void* m_arg;
    void (*m_fn)(void*);
protected:
    virtual ~Callback();
};

} // namespace bnet

void FreeDefaultAlignedAllocation(void*);

template<class T, class U>
bnet::Callback<T, U>::~Callback()
{
    if (m_fn)
        m_fn(m_arg);
    m_arg = 0;
}

// Force instantiation of the concrete destructor
template bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo>::~Callback();
}   // namespace f4m_14261c1a0

// @f4 0x14261c210
namespace f4m_14261c210 {
void FUN_14261b9e0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14261c210(void* apArg1, int apArg2)
{
    FUN_14261b9e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14261c210

// @f4 0x14261c240
namespace f4m_14261c240 {
void __fastcall FUN_1425de070(void *thisPtr);
void __fastcall FUN_140003110(void *ptr);

void *__fastcall FUN_14261c240(void *thisPtr, int flags)
{
	FUN_1425de070(thisPtr);
	if (flags & 1)
	{
		FUN_140003110(thisPtr);
	}
	return thisPtr;
}
}   // namespace f4m_14261c240

// @f4 0x14261c290
namespace f4m_14261c290 {
// src: PC_PDB_2019 0x14261c290

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_14261c290 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14261c290> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14261c290::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14261c290

// @f4 0x14261c300
namespace f4m_14261c300 {
// src: PC_PDB_2019 0x14261c300

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_14261c300 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14261c300> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14261c300::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14261c300

// @f4 0x14261c370
namespace f4m_14261c370 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void FUN_14261c370(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14261c370

// @f4 0x14261c3b0
namespace f4m_14261c3b0 {
// src: PDB 1.10.155

struct UniquePtr_14261c3b0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14261c3b0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14261c3b0& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_14261c3b0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14261c3b0 {
    uint8_t data[0x428];
};

struct BaseA_14261c3b0 { int a; };
struct BaseB_14261c3b0 { int b; };
struct TargetObj_14261c3b0 : BaseA_14261c3b0, BaseB_14261c3b0 {};

struct CallbackBind_14261c3b0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14261c3b0 up;
    void* arg2;
    Arg3_14261c3b0 arg3;
    TargetObj_14261c3b0* obj;
    void (TargetObj_14261c3b0::*fn)(void*, UniquePtr_14261c3b0&, void*, const Arg3_14261c3b0&);

    void Call();
};

void CallbackBind_14261c3b0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14261c3b0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14261c3b0

// @f4 0x14261c440
namespace f4m_14261c440 {
// src: PDB 1.10.155

struct UniquePtr_14261c440 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14261c440() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14261c440& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_14261c440() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14261c440 {
    uint8_t data[0x428];
};

struct BaseA_14261c440 { int a; };
struct BaseB_14261c440 { int b; };
struct TargetObj_14261c440 : BaseA_14261c440, BaseB_14261c440 {};

struct CallbackBind_14261c440 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14261c440 up;
    void* arg2;
    Arg3_14261c440 arg3;
    TargetObj_14261c440* obj;
    void (TargetObj_14261c440::*fn)(void*, UniquePtr_14261c440&, void*, const Arg3_14261c440&);

    void Call();
};

void CallbackBind_14261c440::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14261c440 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14261c440

// @f4 0x14261c4d0
namespace f4m_14261c4d0 {
// src: PDB 1.10.155

struct UniquePtr_14261c4d0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14261c4d0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14261c4d0& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_14261c4d0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14261c4d0 {
    uint8_t data[0x428];
};

struct BaseA_14261c4d0 { int a; };
struct BaseB_14261c4d0 { int b; };
struct TargetObj_14261c4d0 : BaseA_14261c4d0, BaseB_14261c4d0 {};

struct CallbackBind_14261c4d0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14261c4d0 up;
    void* arg2;
    Arg3_14261c4d0 arg3;
    TargetObj_14261c4d0* obj;
    void (TargetObj_14261c4d0::*fn)(void*, UniquePtr_14261c4d0&, void*, const Arg3_14261c4d0&);

    void Call();
};

void CallbackBind_14261c4d0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14261c4d0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14261c4d0

// @f4 0x14261c560
namespace f4m_14261c560 {
void FUN_1425ddfd0(uint8_t *);
void FUN_1425ddfe0(uint8_t *);

void FUN_14261c560(int64_t a1)
{
    struct { int64_t v; } w_v1;

    w_v1.v = *(int64_t *)(a1 + 0x1017b8);
    if (w_v1.v != 0) {
        FUN_1425ddfd0((uint8_t *)(w_v1.v + 0x10));
    }
    if (*(uint64_t **)(a1 + 5000) != (uint64_t *)0x0) {
        **(uint64_t **)(a1 + 5000) = 0;
        *(uint64_t *)(a1 + 5000) = 0;
    }
    if (w_v1.v != 0) {
        FUN_1425ddfe0((uint8_t *)(w_v1.v + 0x10));
    }
    if (1 < *(int *)(a1 + 0x148) - 2U) {
        *(uint32_t *)(a1 + 0x148) = 3;
        *(uint8_t *)(a1 + 0x1017c0) = 1;
    }
    return;
}
}   // namespace f4m_14261c560

// @f4 0x14261c600
namespace f4m_14261c600 {
class CallbackBind_14261c600;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c600Ptr
{
public:
    ~CallbackBind_14261c600Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c600* m_ptr;
    void (*m_deleter)(CallbackBind_14261c600*);
};

CallbackBind_14261c600Ptr FUN_142618e20(const CallbackBind_14261c600& source);
FUN_142590ef0 FUN_142619e60(CallbackBind_14261c600Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c600.
class CallbackBind_14261c600
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14261c600
FUN_142590ef0 CallbackBind_14261c600::Clone() const
{
    return FUN_142619e60(FUN_142618e20(*this));
}
}   // namespace f4m_14261c600

// @f4 0x14261c660
namespace f4m_14261c660 {
class CallbackBind_14261c660;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_14261b7b0
{
public:
    ~FUN_14261b7b0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c660Ptr
{
public:
    ~CallbackBind_14261c660Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c660* m_ptr;
    void (*m_deleter)(CallbackBind_14261c660*);
};

CallbackBind_14261c660Ptr FUN_142618f40(const CallbackBind_14261c660& source);
FUN_14261b7b0 FUN_142619ec0(CallbackBind_14261c660Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c660.
class CallbackBind_14261c660
{
public:
    virtual FUN_14261b7b0 Clone() const;
};

// src: PDB 1.10.155 0x14261c660
FUN_14261b7b0 CallbackBind_14261c660::Clone() const
{
    return FUN_142619ec0(FUN_142618f40(*this));
}
}   // namespace f4m_14261c660

// @f4 0x14261c6c0
namespace f4m_14261c6c0 {
class CallbackBind_14261c6c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_14261b7f0
{
public:
    ~FUN_14261b7f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c6c0Ptr
{
public:
    ~CallbackBind_14261c6c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c6c0* m_ptr;
    void (*m_deleter)(CallbackBind_14261c6c0*);
};

CallbackBind_14261c6c0Ptr FUN_142618fd0(const CallbackBind_14261c6c0& source);
FUN_14261b7f0 FUN_142619f20(CallbackBind_14261c6c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c6c0.
class CallbackBind_14261c6c0
{
public:
    virtual FUN_14261b7f0 Clone() const;
};

// src: PDB 1.10.155 0x14261c6c0
FUN_14261b7f0 CallbackBind_14261c6c0::Clone() const
{
    return FUN_142619f20(FUN_142618fd0(*this));
}
}   // namespace f4m_14261c6c0

// @f4 0x14261c720
namespace f4m_14261c720 {
class CallbackBind_14261c720;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590fb0
{
public:
    ~FUN_142590fb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c720Ptr
{
public:
    ~CallbackBind_14261c720Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c720* m_ptr;
    void (*m_deleter)(CallbackBind_14261c720*);
};

CallbackBind_14261c720Ptr FUN_142619060(const CallbackBind_14261c720& source);
FUN_142590fb0 FUN_142619f80(CallbackBind_14261c720Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c720.
class CallbackBind_14261c720
{
public:
    virtual FUN_142590fb0 Clone() const;
};

// src: PDB 1.10.155 0x14261c720
FUN_142590fb0 CallbackBind_14261c720::Clone() const
{
    return FUN_142619f80(FUN_142619060(*this));
}
}   // namespace f4m_14261c720

// @f4 0x14261c780
namespace f4m_14261c780 {
// FUN_14261c780: builds a download-flow record from its source descriptor.

struct FixedString {
    void Clear() {
        length = 0;
        chars[0] = 0;
    }

    uint64_t reserved;
    uint64_t length;
    char chars[0x200];
};

struct Owned {
    void* object;
    void (*destroy)(void*);

    ~Owned() {
        if (destroy)
            destroy(object);
    }
};

void FUN_1425fc510(FixedString* target, const char* source, uint64_t count);
// The same handle, seen through its base type.
struct OwnedBase {
    void* object;
    void (*destroy)(void*);
    ~OwnedBase() {
        if (destroy)
            destroy(object);
    }
};
OwnedBase FUN_142619fe0(Owned& source);

struct Provider {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual Owned Create() = 0;
};

struct Created {
    virtual void slot0() = 0;
    virtual void Complete() = 0;

    uint8_t reserved0[0x20];
    void* key;
    int firstValue;
    int secondValue;
    FixedString primary;
    FixedString secondary;
};

struct Hook {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void Invoke(const OwnedBase& owned) = 0;
};

inline void Deliver(Hook* const& hook, const OwnedBase& owned) {
    if (hook)
        hook->Invoke(owned);
    else
        static_cast<Created*>(owned.object)->Complete();
}
struct Source {
    int firstValue;
    int secondValue;
    FixedString primary;
    FixedString secondary;
};

struct Context {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Register(void* key) = 0;

    uint8_t reserved0[0x2a0];
    Hook* hook;
    Provider* provider;
    uint8_t reserved1[8];
    int state;

    void FUN_14261c780(void* key, const Source* source);
};

void Context::FUN_14261c780(void* key, const Source* source) {
        Owned owned = provider->Create();

        static_cast<Created*>(owned.object)->key = key;
        Created* record = static_cast<Created*>(owned.object);
        record->firstValue = source->firstValue;
        record->secondValue = source->secondValue;

        record->primary.Clear();
        FUN_1425fc510(&record->primary, source->primary.chars, source->primary.length);

        record->secondary.Clear();
        FUN_1425fc510(&record->secondary, source->secondary.chars, source->secondary.length);

        Register(key);
        state = 3;

        Deliver(hook, FUN_142619fe0(owned));
}
}   // namespace f4m_14261c780

// @f4 0x14261c8a0
namespace f4m_14261c8a0 {
uint64_t FUN_14261c8a0(int64_t a1,uint8_t *a2,uint64_t a3)
{
    uint64_t v1;
    int64_t v2;
    uint64_t _MaxCount;

    v1 = *(int64_t *)(a1 + 0x1520) - *(int64_t *)(a1 + 0x101928);
    if (v1 == 0) {
        return 0;
    }
    _MaxCount = a3;
    if (a3 > v1) {
        _MaxCount = v1;
    }
    v2 = *(int64_t *)(a1 + 0x1508);
    if (v2 == *(int64_t *)(a1 + 0x1510)) {
        v2 = a1 + 0x1528;
    }
    memcpy_s(a2,a3,(uint8_t *)(*(int64_t *)(a1 + 0x101928) + v2),_MaxCount);
    *(int64_t *)(a1 + 0x101928) = *(int64_t *)(a1 + 0x101928) + _MaxCount;
    return _MaxCount;
}
}   // namespace f4m_14261c8a0

// @f4 0x14261c920
namespace f4m_14261c920 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_14261c920;

struct DynArray_14261c920;
extern void FUN_14261e710(DynArray_14261c920* self, size_t count);
extern void FUN_14261e7a0(DynArray_14261c920* self, size_t count);

static inline void Construct_14261c920(Elem_14261c920* dst, const Elem_14261c920& src) { if (dst) *dst = src; }

struct DynArray_14261c920 {
    Elem_14261c920* m_first;
    Elem_14261c920* m_last;
    Elem_14261c920* m_end;
    size_t m_inlineSize;
    Elem_14261c920 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_14261c920::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14261e710(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_14261c920& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_14261c920(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_14261c920(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_14261c920

// @f4 0x14261ca00
namespace f4m_14261ca00 {
// src: PDB 1.10.155
namespace bnet {
    namespace _impl {
        struct FixedVector {
            unsigned char* _Myfirst;
            unsigned char* _Mylast;
            unsigned char* _Myend;
            size_t m_size;
            unsigned char m_buffer[1049600];

            unsigned char* data() {
                return (_Myfirst == _Mylast) ? m_buffer : _Myfirst;
            }
        };
    }

    struct DownloadFlow {
        char pad1508[0x1508];
        _impl::FixedVector m_overflow;

        // src: PDB 1.10.155
        errno_t CopyToOverflow(const void* buffer, size_t count);
    };
}

extern void FUN_14261ee00(void* vector, size_t newSize); // src: PDB 1.10.155 bnet::_impl::FixedVector<uchar,1049600,1,bnet::_impl::StdAllocator<uchar>>::resize

// bnet::DownloadFlow::CopyToOverflow // src: PDB 1.10.155
errno_t bnet::DownloadFlow::CopyToOverflow(const void* buffer, size_t count)
{
    size_t oldSize = m_overflow.m_size;
    FUN_14261ee00(&m_overflow, oldSize + count);
    return memcpy_s(m_overflow.data() + oldSize, count, buffer, count);
}
}   // namespace f4m_14261ca00

// @f4 0x14261cc30
namespace f4m_14261cc30 {
extern "C" uint32_t FUN_1426995a0(void* self, void* a, void* b);

extern "C" uint64_t FUN_14261cc30(void* self, void* a, void* b)
{
    uint32_t result = FUN_1426995a0(a, b, reinterpret_cast<uint8_t*>(self) + 0x2F0);
    uint64_t mask = (result != 0) ? 0x15000000000000ULL : 0ULL;
    return mask;
}
}   // namespace f4m_14261cc30

// @f4 0x14261cc70
namespace f4m_14261cc70 {
uint64_t FUN_1425ddfe0(uint64_t);
uint64_t FUN_1425ddfd0(uint64_t);

uint64_t FUN_14261cc70(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x101930);
    if (!(value101 == 0)) {
        FUN_1425ddfd0(value101 + 0x10);
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1500);
    if (!(value341 == 0)) {
        *reinterpret_cast<uint64_t*>(value341) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1500) = static_cast<uint64_t>(0);
    }
    if (value101 == 0) {
        return value341;
    } else {
        const uint64_t callResult671 = FUN_1425ddfe0(value101 + 0x10);
        return callResult671;
    }
}
}   // namespace f4m_14261cc70

// @f4 0x14261ccd0
namespace f4m_14261ccd0 {
struct Guard;
struct Record { unsigned __int64 fields[88]; unsigned int state; };
extern void FUN_1425faf10(Record*,Guard*);
extern bool FUN_1425ecc30(Record*);
extern void FUN_142649b60(void*);
struct Guard { void* lock; Guard(Record* object) { FUN_1425faf10(object,this); } ~Guard() { if(lock) FUN_142649b60(lock); } };
bool FUN_14261ccd0(Record* object) {
 bool result;
 { Guard guard(object); result=FUN_1425ecc30(object); }
 return result && object->state == 3;
}
}   // namespace f4m_14261ccd0
