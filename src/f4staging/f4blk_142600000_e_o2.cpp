// src/f4staging/f4blk_142600000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14260e0f0
namespace f4m_14260e0f0 {
// bnet::_impl::FixedVector<wchar_t*,3,1,bnet::_impl::StdAllocator<wchar_t*>>::CopyStaticToDynamic // src: PDB 1.10.155
struct FixedVectorStorage
{
    wchar_t** first;
    wchar_t** last;
    wchar_t** end;
    unsigned __int64 staticSize;
    wchar_t* staticValues[3];
    void FUN_14260e0f0(unsigned __int64 requestedSize);
};

extern const char DAT_142c67f50[];
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}
extern "C"
{
    void FUN_14260f680();
    void FUN_14260f870(FixedVectorStorage*, int);
}

void FixedVectorStorage::FUN_14260e0f0(unsigned __int64 requestedSize)
{
    FixedVectorStorage* vector = this;
    if (static_cast<unsigned __int64>(vector->end - vector->first) < requestedSize)
    {
        if (requestedSize > 0x1FFFFFFFFFFFFFFFULL)
            std::_Xlength_error(DAT_142c67f50);
        FUN_14260f680();
    }

    unsigned __int64 index = 0;
    if (vector->staticSize > index)
    {
        wchar_t** staticElement = vector->staticValues;
        do
        {
            wchar_t** last = vector->last;
            if (staticElement >= last || vector->first > staticElement)
            {
                if (last == vector->end)
                    FUN_14260f870(vector, 1);
                wchar_t** destination = vector->last;
                if (destination != nullptr)
                    *destination = *staticElement;
            }
            else
            {
                unsigned __int64 sourceIndex = static_cast<unsigned __int64>(staticElement - vector->first);
                if (last == vector->end)
                    FUN_14260f870(vector, 1);
                wchar_t** destination = vector->last;
                if (destination != nullptr)
                    *destination = vector->first[sourceIndex];
            }
            vector->last += 1;
            ++index;
            ++staticElement;
        } while (index < vector->staticSize);
    }
}
}   // namespace f4m_14260e0f0

// @f4 0x14260e1e0
namespace f4m_14260e1e0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

extern void (*DAT_1465a34c0)(void*);

extern "C" void FUN_14260f710(void* self, size_t count);
extern "C" void FUN_1426106d0(void* self, void* slot);

struct Slot_14260e1e0 {
    void* data00;
    void* finish00;
    void* capacity00;
    uint8_t pad18[0x68];
    void* data80;
    void* finish80;
    void* capacity80;
    uint8_t pad98[0x1fa8];
};

struct Pool_14260e1e0 {
    void* begin;
    void* end;
    void* limit;
    size_t slotCount;
    Slot_14260e1e0 slots[1];
};

extern "C" void FUN_14260e1e0(Pool_14260e1e0* self, size_t count)
{
    size_t capacity = (static_cast<char*>(self->limit) - static_cast<char*>(self->begin)) / 0x2040;
    if (capacity < count) {
        if (count > 0x7f01fc07f01fcULL)
            std::_Xlength_error("vector<T> too long");
        FUN_14260f710(self, count);
    }

    for (size_t i = 0; i < self->slotCount; ++i)
        FUN_1426106d0(self, reinterpret_cast<char*>(self) + 0x20 + i * 0x2040);

    size_t j = 0;
    if (self->slotCount > 0) {
        Slot_14260e1e0* slot = reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(self) + 0xa0);
        do {
            if (slot->data00) {
                DAT_1465a34c0(slot->data00);
                slot->data00 = 0;
                slot->finish00 = 0;
                slot->capacity00 = 0;
            }
            if (reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->data00) {
                DAT_1465a34c0(reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->data00);
                reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->data00 = 0;
                reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->finish00 = 0;
                reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->capacity00 = 0;
            }
            slot = reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) + 0x2040);
            ++j;
        } while (j < self->slotCount);
    }
}
}   // namespace f4m_14260e1e0

// @f4 0x14260e2e0
namespace f4m_14260e2e0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_14260e2e0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        DAT_1465a34c0(value1);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = static_cast<uint8_t>(0);
        return;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = 0;
    return;
}
}   // namespace f4m_14260e2e0

// @f4 0x14260e330
namespace f4m_14260e330 {
// The SDK's block allocator hook and the network singleton.
extern unsigned __int64 DAT_1465a34b8;
extern unsigned __int64 DAT_1466a3978;

namespace bnet
{
struct HttpResponseInfo;

class Product;
class GlobalInfo;

// The base of every request object.
class BaseHttpRequest
{
public:
    unsigned char m_storage[1];
};

// The session a request is built for.
class Session
{
public:
    Session() {}
};

// A request handed to the network: the object and the call that releases it.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_pfnRelease)
            m_pfnRelease(m_p);
    }

    T* m_p;
    void (*m_pfnRelease)(T*);
};

// The handle an issued operation is tracked through.
class AsyncOperationProxy
{
public:
    AsyncOperationProxy(void* apOperation);
    ~AsyncOperationProxy();

    void* m_pOperation;
    void* m_pContext;
};

template <class Result, class Info>
class Callback
{
public:
    void* m_vptr;
};

// The product data a request is built from.  // src: reasoned
class Product
{
public:
    char m_pad000[0x590];
    unsigned __int64 m_productId;
    char m_pad598[0x10];
    char m_productPath[0x100];
};

// The per-network state a request is built against.  // src: reasoned
class GlobalInfo
{
public:
    unsigned char m_marker;
};

// The error report request of the event log.  // src: PDB 1.10.155
// The constructor is not in the shared symbol map; this wrapper namespace binds its call to 0x14260b1f0.
namespace FUN_14260b1f0 {
class CollectErrorRequest : public BaseHttpRequest
{
public:
    static void* operator new(size_t, void* apMemory) { return apMemory; }
    static void operator delete(void*, void*) {}

    CollectErrorRequest(const GlobalInfo& arInfo, unsigned __int64 productId, const char* apPath,
                        const char* apMessage, const Callback<void, HttpResponseInfo>& arCallback);

    unsigned char m_body[0x23627];

};
}  // namespace FUN_14260b1f0
using FUN_14260b1f0::CollectErrorRequest;

class EventLog
{
public:
    static AsyncOperationProxy DoCollectErrorData(char* apMessage, const Callback<void, HttpResponseInfo>& arCallback);
};

class Network
{
public:
    AsyncOperationProxy FUN_1425f5910(UniquePtr<BaseHttpRequest>&& arRequest);
};
}  // namespace bnet

bnet::Product* FUN_14264bc40(const bnet::Session& arSession);
void FUN_14259b740(char* apText);
bnet::UniquePtr<bnet::BaseHttpRequest> FUN_1425e0700(bnet::BaseHttpRequest* apRequest);

// src: PDB 1.10.155
bnet::AsyncOperationProxy bnet::EventLog::DoCollectErrorData(char* apMessage, const bnet::Callback<void, bnet::HttpResponseInfo>& arCallback)
{
    bnet::GlobalInfo globalInfo;
    bnet::Product* product = FUN_14264bc40(bnet::Session());
    unsigned __int64 productId = product->m_productId;
    char* productPath = product->m_productPath;
    FUN_14259b740(productPath);

    return ((bnet::Network*)DAT_1466a3978)->FUN_1425f5910(FUN_1425e0700(
        new ((void*)((void* (*)(size_t))DAT_1465a34b8)(0x23628))
            bnet::CollectErrorRequest(globalInfo, productId, productPath, apMessage, arCallback)));
}
}   // namespace f4m_14260e330

// @f4 0x14260e410
namespace f4m_14260e410 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pSource;
    void* pNetwork;
    void* pSubscription;
    void* pId;
    ~AsyncOperationProxy();
};
}

// The game's allocation hooks: the request objects of this unit are built in memory they hand out.
extern void* (*DAT_1465a34b8)(size_t uiSize);

inline void* operator new(size_t, void* pPlace)
{
    return pPlace;
}

inline void operator delete(void*, void*)
{
}

// src: PC_PDB_2019 0x142625850 the callback base every bnet request carries
struct CbBase_142625850
{
};

namespace bnet
{
class BaseHttpRequest;
class HttpResponseInfo;
class Network;
class Product;

template<class T> class UniquePtr;

template<class Result, class Info> class Callback;

namespace _impl
{
// src: PDB 1.10.155 bnet::_impl::StdAllocator: the stateless allocator bnet hands to its containers
template<class T> class StdAllocator
{
};
}

namespace EventLogType
{
// src: PDB 1.10.155 bnet::EventLogType::Environment: the environment an event is reported for
enum Environment : int
{
    DEV = 0,
    LIVE = 1
};
}
}

namespace bnet_std
{
struct void_t
{
};
}

// src: PDB 1.10.155 bnet::AsyncOperationProxy: the operation handle the request queue hands back


namespace bnet
{
// src: PDB 1.10.155 bnet::UniquePtr: an owned pointer and the function that releases it
template<class T> class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_pDeleter)
            m_pDeleter(m_pObject);
    }

    T* m_pObject;
    void (*m_pDeleter)(T*);
};

// src: PDB 1.10.155 bnet::BaseHttpRequest: the request base the factory wraps
class BaseHttpRequest
{
};

// src: PDB 1.10.155 bnet::Callback: the response handler a request calls back into
template<class Result, class Info> class Callback : public CbBase_142625850
{
};

// src: PDB 1.10.155 bnet::GlobalInfo: the process-wide bnet state handle
class GlobalInfo
{
};

// src: PDB 1.10.155 bnet::Product: the product block of the global info
class Product
{
public:
    char m_unknown000[0x590];
    char const* pszProductId;
    char m_unknown598[0x10];
    char szName[1];
};

// src: PDB 1.10.155 bnet::Network: the request queue a new request is pushed to
class Network
{
public:
    bnet::AsyncOperationProxy FUN_1425f5910(UniquePtr<BaseHttpRequest>&& arRequest);
};

// src: PDB 1.10.155 bnet::Network instance
extern Network* DAT_1466a3978;

// src: PDB 1.10.155 bnet::GlobalInfo::GetProduct
extern Product* FUN_14264bc40(GlobalInfo* pInfo);

// src: PDB 1.10.155 bnet::_impl::StringUtil::CodePointLength
extern size_t FUN_14259b740(char* pszText);

// src: PDB 1.10.155 bnet::_impl::UniquePtrFactory::Create<bnet::BaseHttpRequest>
extern UniquePtr<BaseHttpRequest> FUN_1425e0700(BaseHttpRequest* pRequest);

namespace EventLog
{
namespace
{

// src: PDB 1.10.155 bnet::EventLog::CollectLogRequest: the queued request that reports one event batch
struct CollectLogRequest : BaseHttpRequest
{
    CollectLogRequest(void const* pAllocator, char const* pszProductId, void const* pProductName,
        char const* pszEventData, int environment, char const* pszDataA, char const* pszDataB,
        CbBase_142625850 const& arCallback);

    char m_body[0x23628];
};

// src: PDB 1.10.155 bnet::EventLog::DoCollectLogData
bnet::AsyncOperationProxy DoCollectLogData(char* pszEventData, EventLogType::Environment environment, char* pszDataA,
    char* pszDataB, Callback<bnet_std::void_t, HttpResponseInfo>& arCallback)
{
    GlobalInfo kInfo;
    _impl::StdAllocator<char> kAllocator;
    Product* pProduct = FUN_14264bc40(&kInfo);
    char const* pszProductId = pProduct->pszProductId;
    char* pszProductName = pProduct->szName;
    FUN_14259b740(pszProductName);
    bnet::AsyncOperationProxy kHandle = DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
        new (DAT_1465a34b8(sizeof(CollectLogRequest))) CollectLogRequest(&kAllocator, pszProductId,
            pszProductName, pszEventData, environment, pszDataA, pszDataB, arCallback)));
    return kHandle;
}
}
}
}
}   // namespace f4m_14260e410

// @f4 0x14260e520
namespace f4m_14260e520 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* source;
    ~AsyncOperationProxy();
};

namespace EventLog {
struct BatchRange { uint64_t first, last; };
struct RequestTag { RequestTag() {} };
struct Environment {
    char reserved[0x590];
    void* endpoint;
    char reservedAfterEndpoint[0x10];
    char name[1];
};
extern Environment* FUN_14264bc40(const RequestTag&);
extern size_t FUN_14259b740(const char*);
extern void* (*DAT_1465a34b8)(size_t);
struct CollectLogBatchRequest_FUN_14260b3b0 {
    char storage[0x23628];
    CollectLogBatchRequest_FUN_14260b3b0(const RequestTag&, void*, const char*, unsigned, BatchRange, void*);
};
typedef CollectLogBatchRequest_FUN_14260b3b0 Request;
struct OwnedRequest {
    Request* request;
    void (*release)(Request*);
    ~OwnedRequest() { if (release) release(request); request = 0; }
};
extern OwnedRequest FUN_1425e0700(Request*);
struct Client { AsyncOperationProxy FUN_1425f5910(const OwnedRequest&); };
extern Client* DAT_1466a3978;

// src: reasoned from the CollectLogBatchRequest vtable and client dispatch.
AsyncOperationProxy SubmitLogBatch(unsigned count, const BatchRange& range, void* callback)
{
    Environment* env = FUN_14264bc40(RequestTag());
    void* endpoint = env->endpoint;
    const char* name = env->name;
    FUN_14259b740(name);
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
        new (DAT_1465a34b8(sizeof(Request))) Request(RequestTag(), endpoint, name, count, range, callback)));
}
}
}
}   // namespace f4m_14260e520

// @f4 0x14260e7e0
namespace f4m_14260e7e0 {
struct LargeObject_14260e7e0
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* FUN_14267f480();

void* FUN_14260e7e0(LargeObject_14260e7e0* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return FUN_14267f480();
}
}   // namespace f4m_14260e7e0

// @f4 0x14260e800
namespace f4m_14260e800 {
struct Obj { char m_pad[1]; };
Obj* FUN_14260e800(Obj* self) { return (Obj*)((char*)self + 0x228); }
}   // namespace f4m_14260e800

// @f4 0x14260e810
namespace f4m_14260e810 {
struct Object
{
    uint8_t unknown000[0x215d8];
    uint64_t unknown215d8;
    uint8_t unknown215e0[8];
    uint64_t unknown215e8;
    uint8_t unknown215f0[8];
    uint8_t unknown215f8;
};

uint64_t FUN_14260e810(Object* object)
{
    uint64_t stored = object->unknown215d8;
    if (object->unknown215e8 == stored)
        return (uint64_t)&object->unknown215f8;
    return stored;
}
}   // namespace f4m_14260e810

// @f4 0x14260e830
namespace f4m_14260e830 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14260e830(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14260e830

// @f4 0x14260e840
namespace f4m_14260e840 {
struct StringState_14260e840
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    uint64_t unk58;                  
    uint64_t unk60;                  
    uint64_t unk68;                  
    uint64_t unk70;                  
    uint64_t unk78;                  
    uint64_t unk80;                  
    uint64_t unk88;                  
    uint64_t unk90;                  
    uint64_t unk98;                  
    int64_t unka0;                  
    uint64_t unka8;                  
    uint64_t unkb0;                  
    uint64_t unkb8;                  
    uint64_t unkc0;                  
    uint64_t unkc8;                  
    uint64_t unkd0;                  
    uint64_t unkd8;                  
    uint64_t unke0;                  
    uint64_t unke8;                  
    uint64_t unkf0;                  
    uint64_t unkf8;                  
    uint64_t unk100;                 
    uint64_t unk108;                 
    uint64_t unk110;                 
    uint64_t unk118;                 
    uint64_t unk120;                 
    uint64_t unk128;                 
    uint64_t unk130;                 
    uint64_t unk138;                 
    uint64_t unk140;                 
    uint64_t unk148;                 
    uint64_t unk150;                 
    uint64_t unk158;                 
    uint64_t unk160;                 
    uint64_t unk168;                 
    uint64_t unk170;                 
    uint64_t unk178;                 
    uint64_t unk180;                 
    uint64_t unk188;                 
    uint64_t unk190;                 
    uint64_t unk198;                 
    uint16_t* volatile data;
    uint64_t unk1a8;
    uint16_t* volatile end;
    uint64_t unk1b8;
    uint16_t inlineBuffer;
    StringState_14260e840& operator=(const StringState_14260e840& rhs_) { unk00 = rhs_.unk00; unk08 = rhs_.unk08; unk10 = rhs_.unk10; unk18 = rhs_.unk18; unk20 = rhs_.unk20; unk28 = rhs_.unk28; unk30 = rhs_.unk30; unk38 = rhs_.unk38; unk40 = rhs_.unk40; unk48 = rhs_.unk48; unk50 = rhs_.unk50; unk58 = rhs_.unk58; unk60 = rhs_.unk60; unk68 = rhs_.unk68; unk70 = rhs_.unk70; unk78 = rhs_.unk78; unk80 = rhs_.unk80; unk88 = rhs_.unk88; unk90 = rhs_.unk90; unk98 = rhs_.unk98; unka0 = rhs_.unka0; unka8 = rhs_.unka8; unkb0 = rhs_.unkb0; unkb8 = rhs_.unkb8; unkc0 = rhs_.unkc0; unkc8 = rhs_.unkc8; unkd0 = rhs_.unkd0; unkd8 = rhs_.unkd8; unke0 = rhs_.unke0; unke8 = rhs_.unke8; unkf0 = rhs_.unkf0; unkf8 = rhs_.unkf8; unk100 = rhs_.unk100; unk108 = rhs_.unk108; unk110 = rhs_.unk110; unk118 = rhs_.unk118; unk120 = rhs_.unk120; unk128 = rhs_.unk128; unk130 = rhs_.unk130; unk138 = rhs_.unk138; unk140 = rhs_.unk140; unk148 = rhs_.unk148; unk150 = rhs_.unk150; unk158 = rhs_.unk158; unk160 = rhs_.unk160; unk168 = rhs_.unk168; unk170 = rhs_.unk170; unk178 = rhs_.unk178; unk180 = rhs_.unk180; unk188 = rhs_.unk188; unk190 = rhs_.unk190; unk198 = rhs_.unk198; data = rhs_.data; unk1a8 = rhs_.unk1a8; end = rhs_.end; unk1b8 = rhs_.unk1b8; inlineBuffer = rhs_.inlineBuffer; return *this; }
};

uint16_t* FUN_14260e840(StringState_14260e840* self)
{
    uint16_t* data = self->data;
    int64_t size = self->end - data;
    return size ? data : &self->inlineBuffer;
}
}   // namespace f4m_14260e840

// @f4 0x14260e860
namespace f4m_14260e860 {
struct WideStringStorage
{
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t unk18;
    wchar_t inlineBuffer[1];

    ptrdiff_t capacity() const { return limit - begin; }
};

struct RequestStorage
{
    unsigned char unk00[0x22668];
    WideStringStorage text;
};

// src: inferred from the wide-character buffer and its capacity
const wchar_t* FUN_14260e860(const RequestStorage* request)
{
    const WideStringStorage& text = request->text;
    return static_cast<size_t>(text.capacity()) > 0 ? text.begin : text.inlineBuffer;
}
}   // namespace f4m_14260e860

// @f4 0x14260e880
namespace f4m_14260e880 {
struct WideStringStorage
{
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t unk18;
    wchar_t inlineBuffer[1];

    ptrdiff_t capacity() const { return limit - begin; }
};

struct RequestStorage
{
    unsigned char unk00[0x22668];
    WideStringStorage text;
};

// src: inferred from the wide-character buffer and its capacity
const wchar_t* FUN_14260e880(const RequestStorage* request)
{
    const WideStringStorage& text = request->text;
    return static_cast<size_t>(text.capacity()) > 0 ? text.begin : text.inlineBuffer;
}
}   // namespace f4m_14260e880

// @f4 0x14260e8a0
namespace f4m_14260e8a0 {
// src: reasoned name

extern unsigned char DAT_14304af50[];

void* FUN_14260e8a0()
{
    return DAT_14304af50;
}
}   // namespace f4m_14260e8a0

// @f4 0x14260e8b0
namespace f4m_14260e8b0 {
void* FUN_14260e8b0(void* value)
{
    return value;
}
}   // namespace f4m_14260e8b0

// @f4 0x14260e8c0
namespace f4m_14260e8c0 {
struct Struct_8
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct Struct_22648
{
    uint8_t unknown000[0x22648];
    Struct_8* unknown22648;
};

void* FUN_14260e8c0(Struct_22648* object)
{
    return object->unknown22648->unknown008;
}
}   // namespace f4m_14260e8c0

// @f4 0x14260e8d0
namespace f4m_14260e8d0 {
// Returns the value it is given unchanged.
void* FUN_14260e8d0(void* value)
{
    return value;
}
}   // namespace f4m_14260e8d0

// @f4 0x14260e8e0
namespace f4m_14260e8e0 {
// Returns the value it is given unchanged.
void* FUN_14260e8e0(void* value)
{
    return value;
}
}   // namespace f4m_14260e8e0

// @f4 0x14260e8f0
namespace f4m_14260e8f0 {
void* FUN_14260e8f0(void* value)
{
    return value;
}
}   // namespace f4m_14260e8f0

// @f4 0x14260e900
namespace f4m_14260e900 {
void* FUN_14260e900(void* value)
{
    return value;
}
}   // namespace f4m_14260e900

// @f4 0x14260e910
namespace f4m_14260e910 {
// Returns its argument unchanged.
void* FUN_14260e910(void* object)
{
    return object;
}
}   // namespace f4m_14260e910

// @f4 0x14260e920
namespace f4m_14260e920 {
void* FUN_14260e920(void* value)
{
    return value;
}
}   // namespace f4m_14260e920

// @f4 0x14260e930
namespace f4m_14260e930 {
void* FUN_14260e930(void* value)
{
    return value;
}
}   // namespace f4m_14260e930

// @f4 0x14260e940
namespace f4m_14260e940 {
void* FUN_14260e940(void* value)
{
    return value;
}
}   // namespace f4m_14260e940

// @f4 0x14260e950
namespace f4m_14260e950 {
// Returns its argument unchanged.
void* FUN_14260e950(void* object)
{
    return object;
}
}   // namespace f4m_14260e950

// @f4 0x14260e960
namespace f4m_14260e960 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14260e960(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14260e960

// @f4 0x14260e970
namespace f4m_14260e970 {
namespace bnet {
class BaseHttpRequest;

int FUN_14260e970(const BaseHttpRequest*)
{
    return 0;
}
}
}   // namespace f4m_14260e970

// @f4 0x14260e980
namespace f4m_14260e980 {
// src: Reasoned name, decodes the character following an escape marker.
unsigned char FUN_14260e980(char escapedCharacter)
{
    unsigned char decodedCharacter = ' ';
    switch (escapedCharacter)
    {
    case '"':
        decodedCharacter = '"';
        break;
    case '\\':
        decodedCharacter = '\\';
        break;
    case '/':
        decodedCharacter = '/';
        break;
    case 'n':
        decodedCharacter = '\n';
        break;
    case 'r':
        decodedCharacter = '\r';
        break;
    case 't':
        decodedCharacter = '\t';
        break;
    }
    return decodedCharacter;
}
}   // namespace f4m_14260e980

// @f4 0x14260ea40
namespace f4m_14260ea40 {
// Returns the 32-bit field at offset 4. Name unknown.
struct FUN_14260ea40_Object
{
    unsigned int uiField00;  // 00
    unsigned int uiField04;  // 04
};

unsigned int FUN_14260ea40(const FUN_14260ea40_Object* apObject)
{
    return apObject->uiField04;
}
}   // namespace f4m_14260ea40

// @f4 0x14260ea50
namespace f4m_14260ea50 {
uint32_t FUN_14260ea50(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace f4m_14260ea50

// @f4 0x14260ea60
namespace f4m_14260ea60 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int FUN_14260ea60(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_14260ea60

// @f4 0x14260ea70
namespace f4m_14260ea70 {
// Always false (a trivial override).
bool FUN_14260ea70()
{
    return false;
}
}   // namespace f4m_14260ea70

// @f4 0x14260ea80
namespace f4m_14260ea80 {
// Always true (a trivial override).
bool FUN_14260ea80()
{
    return true;
}
}   // namespace f4m_14260ea80

// @f4 0x14260ea90
namespace f4m_14260ea90 {
// Always true (a trivial override).
bool FUN_14260ea90()
{
    return true;
}
}   // namespace f4m_14260ea90

// @f4 0x14260eaa0
namespace f4m_14260eaa0 {
// Always true (a trivial override).
bool FUN_14260eaa0()
{
    return true;
}
}   // namespace f4m_14260eaa0

// @f4 0x14260eab0
namespace f4m_14260eab0 {
// Always true (a trivial override).
bool FUN_14260eab0()
{
    return true;
}
}   // namespace f4m_14260eab0

// @f4 0x14260eac0
namespace f4m_14260eac0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14260eac0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14260eac0

// @f4 0x14260ead0
namespace f4m_14260ead0 {
// Always false (a trivial override).
bool FUN_14260ead0()
{
    return false;
}
}   // namespace f4m_14260ead0

// @f4 0x14260eae0
namespace f4m_14260eae0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_14260eae0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_14260eae0() const
{
    return current - start != 0;
}
}   // namespace f4m_14260eae0

// @f4 0x14260eaf0
namespace f4m_14260eaf0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_14260eaf0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_14260eaf0() const
{
    return current - start != 0;
}
}   // namespace f4m_14260eaf0

// @f4 0x14260eb00
namespace f4m_14260eb00 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_14260eb00() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_14260eb00() const
{
    return current - start != 0;
}
}   // namespace f4m_14260eb00

// @f4 0x14260eb10
namespace f4m_14260eb10 {
// FUN_14260eb10: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool FUN_14260eb10() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::FUN_14260eb10() const
{
    return size() > 0;
}
}   // namespace f4m_14260eb10

// @f4 0x14260eb20
namespace f4m_14260eb20 {
// FUN_14260eb20: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool FUN_14260eb20() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::FUN_14260eb20() const
{
    return size() > 0;
}
}   // namespace f4m_14260eb20

// @f4 0x14260eb30
namespace f4m_14260eb30 {
char FUN_14260eb30(__int64* pField0) {
    __int64* pField10 = pField0 + 2;
    __int64 half = (*pField10 - *pField0) >> 1;
    return half > 0 || half < 0;
}
}   // namespace f4m_14260eb30

// @f4 0x14260eb40
namespace f4m_14260eb40 {
// FUN_14260eb40: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool FUN_14260eb40() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::FUN_14260eb40() const
{
    return size() > 0;
}
}   // namespace f4m_14260eb40

// @f4 0x14260eb50
namespace f4m_14260eb50 {
class TESForm {
public:
    bool FUN_14260eb50();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14260eb50()
{
    return vtable != unk08;
}
}   // namespace f4m_14260eb50

// @f4 0x14260eb60
namespace f4m_14260eb60 {
class TESForm {
public:
    bool FUN_14260eb60();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14260eb60()
{
    return vtable != unk08;
}
}   // namespace f4m_14260eb60

// @f4 0x14260eb70
namespace f4m_14260eb70 {
class CallbackWrapper_14260eb70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260eb70Ptr
{
public:
    ~CallbackWrapper_14260eb70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260eb70* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260eb70*);
};

CallbackWrapper_14260eb70Ptr FUN_1426082d0(CallbackWrapper_14260eb70& source);
FUN_142590ef0 FUN_142609260(CallbackWrapper_14260eb70Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260eb70.
class CallbackWrapper_14260eb70
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14260eb70
FUN_142590ef0 CallbackWrapper_14260eb70::MakePtr()
{
    return FUN_142609260(FUN_1426082d0(*this));
}
}   // namespace f4m_14260eb70

// @f4 0x14260ebd0
namespace f4m_14260ebd0 {
class CallbackWrapper_14260ebd0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260ebd0Ptr
{
public:
    ~CallbackWrapper_14260ebd0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260ebd0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260ebd0*);
};

CallbackWrapper_14260ebd0Ptr FUN_142608440(CallbackWrapper_14260ebd0& source);
FUN_142590ef0 FUN_1426092c0(CallbackWrapper_14260ebd0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ebd0.
class CallbackWrapper_14260ebd0
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14260ebd0
FUN_142590ef0 CallbackWrapper_14260ebd0::MakePtr()
{
    return FUN_1426092c0(FUN_142608440(*this));
}
}   // namespace f4m_14260ebd0

// @f4 0x14260ec30
namespace f4m_14260ec30 {
class CallbackWrapper_14260ec30;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260ec30Ptr
{
public:
    ~CallbackWrapper_14260ec30Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260ec30* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260ec30*);
};

CallbackWrapper_14260ec30Ptr FUN_1426085b0(CallbackWrapper_14260ec30& source);
FUN_142590ef0 FUN_142609320(CallbackWrapper_14260ec30Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ec30.
class CallbackWrapper_14260ec30
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14260ec30
FUN_142590ef0 CallbackWrapper_14260ec30::MakePtr()
{
    return FUN_142609320(FUN_1426085b0(*this));
}
}   // namespace f4m_14260ec30

// @f4 0x14260ed80
namespace f4m_14260ed80 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_14260edc0(void* object, void* source, uint64_t count);

uint64_t FUN_14260ed80(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_14260edc0(object, source, count + 1);
}
}   // namespace f4m_14260ed80

// @f4 0x14260ef60
namespace f4m_14260ef60 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_14260efa0(void* object, void* source, uint64_t count);

uint64_t FUN_14260ef60(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_14260efa0(object, source, count + 1);
}
}   // namespace f4m_14260ef60
