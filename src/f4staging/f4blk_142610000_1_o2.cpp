// src/f4staging/f4blk_142610000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>

// @f4 0x142611020
namespace f4m_142611020 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_142685fd0 { public: _FUN_142685fd0(void*,void*,unsigned int,void*,void*); };
_FUN_142685fd0* FUN_142611020(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_142685fd0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142611020

// @f4 0x1426110b0
namespace f4m_1426110b0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// The constructor has no decorated name in the symbol map; putting the
// placeholder address in a namespace makes its mangled name bind to it.
namespace FUN_142685f00 {
struct Obj {
    Obj(void* a1, void* a2, int value, void* a4);
};
}

// FUN_1426110b0: 116 bytes. Allocate a 0x22668-byte request and construct it.
// src: reasoned -- twin of 0x1425e1dd0 (identical allocation/EH frame); here
// the third parameter points to an int read into the constructor's 4th arg.
void* FUN_1426110b0(void* a1, void* a2, int const* a3, void* a4)
{
    return ::new (DAT_1465a34b8(0x22668)) FUN_142685f00::Obj(a1, a2, *a3, a4);
}
}   // namespace f4m_1426110b0

// @f4 0x142611130
namespace f4m_142611130 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);
namespace FUN_142688800 {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, unsigned int a3, FUN_142688800::Stack16* s, void* a5, void* a6); };
}
// FUN_142611130: allocate a 0x2e0-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* FUN_142611130(void* a1, void* a2, unsigned int* a3, void const* a4, void* a5, void* a6)
{
    FUN_142688800::Stack16 s;
    return new (DAT_1465a34b8(0x2e0)) FUN_142688800::Obj(
        a1, a2, *a3, (s.m = _mm_loadu_ps((const float*)a4), &s), a5, a6);
}
}   // namespace f4m_142611130

// @f4 0x142611230
namespace f4m_142611230 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142611230(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142611230

// @f4 0x142611270
namespace f4m_142611270 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void FUN_142611270();
};

void OwnedResource::FUN_142611270()
{
    if (release)
    {
        release(resource);
    }
    resource = 0;
}
}   // namespace f4m_142611270

// @f4 0x1426112b0
namespace f4m_1426112b0 {
namespace bnet {
class AsyncOperationProxy {
public:

    ~AsyncOperationProxy();
};
}

// What the factory hands back, before it becomes a plain request.
struct NewRequest
{
    void* object;
    void (*destroy)(void*);

    ~NewRequest()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }
};

namespace bnet
{
    namespace VCCS
    {
        namespace Wallet
        {
            // src: RTTI
            class BalanceRequest
            {
            public:
                BalanceRequest(const void*, const void*, const void*, const void*, const void*);
            };
        }
    }

    // src: reasoned name for the type-erased request and its deleter
    class Request
    {
    public:
        Request(NewRequest&& other)
            : object(other.object), destroy(other.destroy)
        {
            other.object = nullptr;
            other.destroy = nullptr;
        }

        ~Request()
        {
            if (destroy)
                destroy(object);
            object = nullptr;
        }

    private:
        void* object;
        void (*destroy)(void*);
    };

    // src: reasoned names for the dispatch interface and its result
    

    class RequestDispatcher
    {
    public:
        bnet::AsyncOperationProxy FUN_1425f5910(Request&& request);
    };
}

// src: reasoned name for the constructor argument with no initialization
struct RequestContext
{
};

extern "C" void* (*DAT_1465a34b8)(size_t);
extern "C" bnet::RequestDispatcher* DAT_1466a3978;

extern "C" unsigned int FUN_1425de000();
NewRequest FUN_142610dc0(bnet::VCCS::Wallet::BalanceRequest* request);

// src: reasoned interpretation as the wallet balance request dispatcher
bnet::AsyncOperationProxy FUN_1426112b0(const void* account, const void* successCallback, const void* errorCallback)
{
    RequestContext context;
    const void* requestId = reinterpret_cast<const void*>(static_cast<uintptr_t>(FUN_1425de000()));
    return DAT_1466a3978->FUN_1425f5910(bnet::Request(std::move(FUN_142610dc0(new (DAT_1465a34b8(0x22668)) bnet::VCCS::Wallet::BalanceRequest(
        account, &context, requestId, successCallback,
        errorCallback)))));
}
}   // namespace f4m_1426112b0

// @f4 0x1426113c0
namespace f4m_1426113c0 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pSource;
    ~AsyncOperationProxy();
};
}

class Base_1426115c0
{
public:
    virtual ~Base_1426115c0();
};

struct Source;

// the value every factory of this unit returns; constructed by the manager


// allocation hooks of the library (malloc/free function pointers)
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct CbBase_142625850;

namespace bnet { namespace VCCS { namespace Wallet {
// the 0x22668-byte request object
class BalanceRequest : public Base_1426115c0
{
public:
    BalanceRequest(const void* a1, const void* a2, const void* a3, int a4, const CbBase_142625850& arCallback);
    ~BalanceRequest();

    char pad008[0x22668 - 8];
};
}}}

// owning pointer with a function deleter {object, deleter} (FUN_142610ed0 = virtual dtor + DAT_1465a34c0 free);
// moved from, the source is cleared. The ctor stand-in in the map types the out flag as __int64, hence the cast.
template <class T>
struct OwnerPtr
{
    template <class U>
    OwnerPtr(OwnerPtr<U>&& arOther) : pObject(arOther.pObject), pfnDelete((void (*)(T*))arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    OwnerPtr(OwnerPtr&& arOther) : pObject(arOther.pObject), pfnDelete(arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    ~OwnerPtr() { if (pfnDelete) pfnDelete(pObject); pObject = 0; }

    T* pObject;
    void (*pfnDelete)(T*);
};

// FUN_142610dc0: wraps a new request with its deleter
OwnerPtr<bnet::VCCS::Wallet::BalanceRequest> FUN_142610dc0(bnet::VCCS::Wallet::BalanceRequest* apObject);

unsigned int FUN_1425de000();

class Manager_1425f5910
{
public:
    bnet::AsyncOperationProxy FUN_1425f5910(OwnerPtr<Base_1426115c0>&& arObject);
};
extern Manager_1425f5910* DAT_1466a3978;

// src: unknown (no PDB entry) 0x1426113c0
bnet::AsyncOperationProxy FUN_1426113c0(const void* a1, int a2, const CbBase_142625850& arCallback)
{
    bool bResult;
    const void* pValue = (const void*)FUN_1425de000();
    return DAT_1466a3978->FUN_1425f5910(OwnerPtr<Base_1426115c0>(FUN_142610dc0(new (DAT_1465a34b8(sizeof(bnet::VCCS::Wallet::BalanceRequest))) bnet::VCCS::Wallet::BalanceRequest(a1, &bResult, pValue, a2, arCallback))));
}
}   // namespace f4m_1426113c0

// @f4 0x1426114d0
namespace f4m_1426114d0 {
void operator delete(void*, void*) throw();


// src: reasoned from the stored resource and its cleanup function.
// What the factory hands back, before it becomes a plain request.
struct NewRequest
{
    void* object;
    void (*destroy)(void*);

    ~NewRequest()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }
};

struct RequestOwner {
    void* request;
    void (*destroy)(void*);

    RequestOwner(NewRequest&& other) : request(other.object), destroy(other.destroy)
    {
        other.object = nullptr;
        other.destroy = nullptr;
    }

    ~RequestOwner()
    {
        if (destroy)
            destroy(request);
        request = nullptr;
    }
};

// src: reasoned from the result constructed by the request dispatcher.

// src: reasoned from the global request dispatcher.

namespace bnet {
class AsyncOperationProxy {
public:
    ~AsyncOperationProxy();
};
}

struct RequestDispatcher {
    bnet::AsyncOperationProxy FUN_1425f5910(RequestOwner&& request);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t);
extern RequestDispatcher* DAT_1466a3978;
}

NewRequest FUN_142610df0(void* request);

struct C_142685f00 {
    C_142685f00(int64_t source, int64_t status, int flags, int64_t payload);

    static void* operator new(size_t, void* allocation) throw()
    {
        return allocation;
    }

};

// src: reasoned from the allocation and handoff of an owned request.
bnet::AsyncOperationProxy FUN_1426114d0(void* source, int flags, void* payload)
{
    unsigned char status;
    return DAT_1466a3978->FUN_1425f5910(RequestOwner(std::move(FUN_142610df0(
        new (DAT_1465a34b8(0x22668))
            C_142685f00(reinterpret_cast<int64_t>(source), reinterpret_cast<int64_t>(&status),
                flags, reinterpret_cast<int64_t>(payload))))));
}
}   // namespace f4m_1426114d0

// @f4 0x1426115c0
namespace f4m_1426115c0 {
class Base_1426115c0;

// owning pointer with a function deleter {object, deleter}; moved from, the source is cleared.
template <class T>
struct OwnerPtr
{
    template <class U>
    OwnerPtr(OwnerPtr<U>&& arOther) : pObject(arOther.pObject), pfnDelete((void (*)(T*))arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    OwnerPtr(OwnerPtr&& arOther) : pObject(arOther.pObject), pfnDelete(arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    ~OwnerPtr() { if (pfnDelete) pfnDelete(pObject); pObject = 0; }

    T* pObject;
    void (*pfnDelete)(T*);
};

namespace bnet
{
class User
{
};
class HttpResponseInfo
{
};
class GlobalInfo
{
};

template <class T>
class UniquePtr
{
};

template <class Result, class Info>
class Callback
{
};

// src: PDB 1.10.155 the operation handle the request queue hands back
class AsyncOperationProxy
{
public:
    ~AsyncOperationProxy();

    void* pSource;
};

class Manager_1425f5910
{
public:
    AsyncOperationProxy FUN_1425f5910(OwnerPtr<Base_1426115c0>&& arRequest);
};

extern Manager_1425f5910* DAT_1466a3978;

namespace VCCS
{
struct Price
{
    typedef unsigned int Id;
};

class Wallet
{
public:
    class PurchaseResult
    {
    };

    static AsyncOperationProxy Purchase(User& arUser, Price::Id id, char* pch,
        Callback<UniquePtr<PurchaseResult>, HttpResponseInfo>& arCallback);
};
} // namespace VCCS
} // namespace bnet

extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

// the 0x22668-byte request the factory builds (stand-in name bound in the symbol map)
class Base_1426115c0
{
public:
    virtual ~Base_1426115c0();
};

class C_142685fd0 : public Base_1426115c0
{
public:
    C_142685fd0(__int64 a1, __int64 a2, int a3, __int64 a4, __int64 a5);
    ~C_142685fd0();

    char pad008[0x22668 - 8];
};

// FUN_142610df0: wraps a new object with its deleter (FUN_142610ed0)
OwnerPtr<C_142685fd0> FUN_142610df0(C_142685fd0* apObject);

// src: PDB 1.10.155
bnet::AsyncOperationProxy bnet::VCCS::Wallet::Purchase(bnet::User& arUser, bnet::VCCS::Price::Id id, char* pch,
    bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo>& arCallback)
{
    bnet::GlobalInfo kInfo;
    return bnet::DAT_1466a3978->FUN_1425f5910(OwnerPtr<Base_1426115c0>(FUN_142610df0(
        new (DAT_1465a34b8(sizeof(C_142685fd0))) C_142685fd0((__int64)&arUser, (__int64)&kInfo, id, (__int64)pch, (__int64)&arCallback))));
}
}   // namespace f4m_1426115c0

// @f4 0x1426116c0
namespace f4m_1426116c0 {
// The function keeps its placeholder name: no string or symbol names it.
// Creates a Bethesda.net object (0x2e0 bytes) owned by the global manager, hands a smart pointer to the
// manager's registry and returns a handle to the new object.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Interface;

    namespace FUN_1425aed20
    {
        // Owning pointer handed to the registry by value.
        struct ObjectPtr
        {
            ObjectPtr(Interface* apObject);
            ObjectPtr(const ObjectPtr& arOther);
            ~ObjectPtr();
            void* pObject;
            void* pControl;
        };
    }
    using FUN_1425aed20::ObjectPtr;

    struct ManagerBase
    {
        virtual ~ManagerBase();
    };

    struct Registry
    {
        virtual void Register(ObjectPtr apObject);
    };

    struct ContextBase
    {
        virtual ~ContextBase();
    };

    struct ManagerContext : ContextBase
    {
        Registry kRegistry;
    };

    struct HeapSource
    {
        void* pImpl;
    };

    struct Manager : ManagerBase, ManagerContext
    {
        char pad18[0x3b0 - 0x18];
        HeapSource kHeapSource;
    };

    struct Handle
    {
        void* pTarget;
    };

    struct Interface : Handle
    {
    };

    namespace FUN_1425ada70
    {
        struct Result
        {
            Result(Handle* apHandle);
            Result(const Result& arOther);
            ~Result();
            void* pData;
            void* pControl;
        };
    }
    using FUN_1425ada70::Result;

    struct Params
    {
        void* pFirst;
        void* pSecond;
    };

    namespace FUN_142688800
    {
        struct Object : Interface
        {
            Object(const void* apArg1, const Tag& arTag, int aiValue, Params akParams, HeapSource* const& arHeapSource,
                   const void* apArg2);
            char data[0x120 - 8];
            Handle kHandle;
            char tail[0x2e0 - 0x128];
        };
    }
    using FUN_142688800::Object;
}

extern bnet::Manager* DAT_1466a3978;

bnet::Result FUN_1426116c0(const void* apArg1, int aiValue, bnet::Params akParams, const void* apArg2)
{
    bnet::Tag kTag;
    bnet::HeapSource* pHeapSource = &DAT_1466a3978->kHeapSource;
    bnet::Object* pObject = new (DAT_1465a34b8(sizeof(bnet::Object))) bnet::Object(apArg1, kTag, aiValue, akParams, pHeapSource, apArg2);
    bnet::Registry& kRegistry = DAT_1466a3978->kRegistry;
    kRegistry.Register(pObject);
    return bnet::Result(pObject ? &pObject->kHandle : 0);
}
}   // namespace f4m_1426116c0

// @f4 0x1426117c0
namespace f4m_1426117c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426117c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426117c0

// @f4 0x142611800
namespace f4m_142611800 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142611800(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142611800

// @f4 0x142611870
namespace f4m_142611870 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426118e0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142611870(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426118e0);
}
}   // namespace f4m_142611870

// @f4 0x1426118b0
namespace f4m_1426118b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426118b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426118b0

// @f4 0x1426118e0
namespace f4m_1426118e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426118e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426118e0

// @f4 0x142611910
namespace f4m_142611910 {
extern void* (*DAT_1465a34b8)(size_t size);

class Object_FUN_14268a790
{
public:
    Object_FUN_14268a790(void* a, void* b, uint32_t c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14268a790* FUN_142611910(void** a, void* b, const uint32_t* c, void* d, void** e, void* f)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14268a790))) Object_FUN_14268a790(*a, b, *c, d, *e, f);
}
}   // namespace f4m_142611910

// @f4 0x1426119b0
namespace f4m_1426119b0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14268a6c0 { public: _FUN_14268a6c0(void*,void*,unsigned int,void*,void*); };
_FUN_14268a6c0* FUN_1426119b0(void* const& first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_14268a6c0(first,second,third,fourth,fifth);
}
}   // namespace f4m_1426119b0

// @f4 0x142611a60
namespace f4m_142611a60 {
namespace FUN_142611de0
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_142611de0::Entitlement* FUN_142611a60(void* ptr, const FUN_142611de0::Entitlement& value)
{
    return ::new (ptr) FUN_142611de0::Entitlement(value);
}
}   // namespace f4m_142611a60

// @f4 0x142611a90
namespace f4m_142611a90 {
struct Object_FUN_142611de0
{
    Object_FUN_142611de0(const Object_FUN_142611de0& other);   // copy ctor (copies [rdx] first)
    char data[8];
};

Object_FUN_142611de0* FUN_142611a90(void* where, const Object_FUN_142611de0& other)
{
    return new (where) Object_FUN_142611de0(other);
}
}   // namespace f4m_142611a90

// @f4 0x142611ac0
namespace f4m_142611ac0 {
namespace FUN_142611f30
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_142611f30::Entitlement* FUN_142611ac0(void* ptr, const FUN_142611f30::Entitlement& value)
{
    return ::new (ptr) FUN_142611f30::Entitlement(value);
}
}   // namespace f4m_142611ac0

// @f4 0x142611af0
namespace f4m_142611af0 {
namespace FUN_142611f30
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_142611f30::Entitlement* FUN_142611af0(void* ptr, const FUN_142611f30::Entitlement& value)
{
    return ::new (ptr) FUN_142611f30::Entitlement(value);
}
}   // namespace f4m_142611af0

// @f4 0x142611b90
namespace f4m_142611b90 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0(const DynFixedString_1426123e0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_1426123e0::DynFixedString_1426123e0(const DynFixedString_1426123e0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace f4m_142611b90

// @f4 0x142611bf0
namespace f4m_142611bf0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString80 {
    StringHeapStorage heap;
    size_t length;
    char local[80];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_142612520(const char*, size_t);
    InlineString80(const InlineString80& other);
};

// src: reasoned from inline character capacity and string append
InlineString80::InlineString80(const InlineString80& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_142612520(other.data(), other.size());
}
}   // namespace f4m_142611bf0

// @f4 0x142611c50
namespace f4m_142611c50 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class DynFixedString_1426123e0 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[16];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue16 : public DynFixedString_1426123e0 {
public:
    InlineStringValue16(const InlineStringValue16& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue16::InlineStringValue16(const InlineStringValue16& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_142611c50

// @f4 0x142611cb0
namespace f4m_142611cb0 {
// Copy constructor (append function FUN_142612520 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_142612520
{
public:
    DynFixedString_142612520(const DynFixedString_142612520& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void FUN_142612520(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_142612520::DynFixedString_142612520(const DynFixedString_142612520& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    FUN_142612520(other.c_str(), length);
}
}   // namespace f4m_142611cb0

// @f4 0x142611d20
namespace f4m_142611d20 {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord_142611f30 copy ctor; reasoned: Record_142611d20, Empty_FUN_142611de0, FUN_142611d20
struct StringRecord_142611f30 {
    __int64 data[71];
    StringRecord_142611f30(const StringRecord_142611f30& o);
    ~StringRecord_142611f30();
};
struct Empty_FUN_142611de0 {
    Empty_FUN_142611de0();
    ~Empty_FUN_142611de0();
};
struct Record_142611d20 {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_FUN_142611de0* p = (Empty_FUN_142611de0*)this; ::new ((void*)p) Empty_FUN_142611de0(); }
    void make_string(const Record_142611d20& o) { StringRecord_142611f30* p = (StringRecord_142611f30*)this; ::new ((void*)p) StringRecord_142611f30(*(const StringRecord_142611f30*)&o); }
};

Record_142611d20* FUN_142611d20(Record_142611d20* self, const Record_142611d20& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace f4m_142611d20

// @f4 0x142611d80
namespace f4m_142611d80 {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord_142611f30 copy ctor; reasoned: Record_142611d80, Empty_FUN_142611de0, FUN_142611d80
struct StringRecord_142611f30 {
    __int64 data[71];
    StringRecord_142611f30(const StringRecord_142611f30& o);
    ~StringRecord_142611f30();
};
struct Empty_FUN_142611de0 {
    Empty_FUN_142611de0();
    ~Empty_FUN_142611de0();
};
struct Record_142611d80 {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_FUN_142611de0* p = (Empty_FUN_142611de0*)this; ::new ((void*)p) Empty_FUN_142611de0(); }
    void make_string(const Record_142611d80& o) { StringRecord_142611f30* p = (StringRecord_142611f30*)this; ::new ((void*)p) StringRecord_142611f30(*(const StringRecord_142611f30*)&o); }
};

Record_142611d80* FUN_142611d80(Record_142611d80* self, const Record_142611d80& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace f4m_142611d80

// @f4 0x142611de0
namespace f4m_142611de0 {
void FUN_142612520(void*, const char*, size_t);
void FUN_1425ab850(void*, const char*, size_t);
namespace bnet { namespace _impl {
template<class C> class StdAllocator;
namespace _detail {
template<class C, int N, int Grow, int Terminate, class Alloc> class FixedString {
    std::vector<C> storage;
    size_t length;
    C local[N];
    void Append(const C*, size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        storage.clear();
        const C* data = other.storage.capacity() ? other.storage.data() : other.local;
        if (N == 80) FUN_142612520(this,data,other.length);
        else if (N == 40) FUN_1425ab850(this,data,other.length);
        else Append(data,other.length);
    }
};
template<class C,int N,int Terminate,class Alloc> class FixedString<C,N,0,Terminate,Alloc> {
    Alloc* allocator;
    size_t length;
    C local[N];
    void Append(const C*,size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        Append(other.local,other.length);
    }
};
}}}
using bnet::_impl::_detail::FixedString;
typedef bnet::_impl::StdAllocator<char> CharAllocator;
struct BnetStringRecord {
    uint64_t id;
    FixedString<char,50,1,1,CharAllocator> name;
    unsigned type;
    FixedString<char,80,1,1,CharAllocator> label;
    FixedString<char,256,0,1,CharAllocator> description;
    FixedString<char,40,1,1,CharAllocator> tag;
    bool enabled, active;
    BnetStringRecord(const BnetStringRecord& other);
};
// src: reasoned from memberwise copy construction of four fixed strings
BnetStringRecord::BnetStringRecord(const BnetStringRecord& other) : id(other.id), name(other.name), type(other.type), label(other.label), description(other.description), tag(other.tag), enabled(other.enabled), active(other.active) {}
}   // namespace f4m_142611de0

// @f4 0x142611f30
namespace f4m_142611f30 {
// src: shared symbol map (DynFixedString_1426123e0: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0(const DynFixedString_1426123e0& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
    }
    ~DynFixedString_1426123e0();

    void Append(const char* str, size_t len);
    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[16];         // +20
};

class DynFixedString_142612520;
void FUN_142612520(DynFixedString_142612520* str, const char* text, size_t len);   // Append

// src: reasoned name, after its Append (FUN_142612520): the same string with an 80-byte buffer
class DynFixedString_142612520
{
public:
    DynFixedString_142612520(const DynFixedString_142612520& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        FUN_142612520(this, rhs.GetString(), len);
    }
    ~DynFixedString_142612520();

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string, held in an optional
// (callers copy it only when the flag after it is set)
struct StringRecord_142611f30
{
    StringRecord_142611f30(const StringRecord_142611f30& rhs);

    DynFixedString_1426123e0 kFirst;    // +00
    DynFixedString_1426123e0 kSecond;   // +30
    int iValue;                         // +60
    DynFixedString_142612520 kThird;    // +68
};

StringRecord_142611f30::StringRecord_142611f30(const StringRecord_142611f30& rhs) :
    kFirst(rhs.kFirst), kSecond(rhs.kSecond), iValue(rhs.iValue), kThird(rhs.kThird)
{
}
}   // namespace f4m_142611f30
