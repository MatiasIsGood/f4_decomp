// src/f4staging/f4blk_1425d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425d1020
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425d1020 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { FUN_1425ada40(other); }
    ~AsyncOperationProxy();
private:
    void FUN_1425ada40(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> RequestCallback;
// src: PC_PDB_2019 0x1425d1020
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace f4m_1425d1020
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d10c0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425d10c0 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { FUN_1425ada40(other); }
    ~AsyncOperationProxy();
private:
    void FUN_1425ada40(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, const BSCreation&)> RequestCallback;
// src: PC_PDB_2019 0x1425d10c0
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace f4m_1425d10c0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d1160
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425d1160 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { FUN_1425ada40(other); }
    ~AsyncOperationProxy();
private:
    void FUN_1425ada40(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, int)> RequestCallback;
// src: PC_PDB_2019 0x1425d1160
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace f4m_1425d1160
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d1200
namespace f4m_1425d1200 {
namespace bnet { namespace VCCS { namespace Fulfillment {
enum EntitlementId : unsigned long long
{
    EntitlementId_Invalid = -1,
    EntitlementId_None = 0,
};
}}}

void FUN_141b10fd0(BSTArrayHeapAllocator& allocator);
void FUN_141b10d00(BSTArrayBase& base);
void FUN_141b11250(BSTArrayHeapAllocator& allocator);
void FUN_141b10fc0(BSTArrayBase& base);
bool FUN_141b10d50(BSTArrayBase& base,
    const BSTArrayBase::IAllocatorFunctor& functor, unsigned int reserveSize,
    unsigned int itemSize);

// Delegate base construction and cleanup to the engine using the shared layouts.
class BSTArrayHeapStorage : public BSTArrayHeapAllocator
{
protected:
    BSTArrayHeapStorage() { FUN_141b10fd0(*this); }
    ~BSTArrayHeapStorage() { FUN_141b11250(*this); }
};

class BSTArrayStorageBase : public BSTArrayBase
{
protected:
    BSTArrayStorageBase() { FUN_141b10d00(*this); }
    ~BSTArrayStorageBase() { FUN_141b10fc0(*this); }

    bool InitialReserve(const IAllocatorFunctor& functor, unsigned int reserveSize, unsigned int itemSize)
    {
        return FUN_141b10d50(*this, functor, reserveSize, itemSize);
    }
};

// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

template <class T, class Allocator>
class BSTArray;

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapStorage, public BSTArrayStorageBase
{
public:
    explicit BSTArray(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x1425d1200
template <>
BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
{
    FunctorScope<BSTArrayHeapAllocator> scope(this);
    InitialReserve(scope.functor, aiReserveSize, sizeof(bnet::VCCS::Fulfillment::EntitlementId));
}
}   // namespace f4m_1425d1200

// @f4 0x1425d12d0
namespace f4m_1425d12d0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool FUN_14259b540(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

namespace VCCS { namespace Wallet { class Balance; } }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x1425d12d0
template <>
Callback<UniquePtr<VCCS::Wallet::Balance>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && FUN_14259b540("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_1425d12d0

// @f4 0x1425d1420
namespace f4m_1425d1420 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool FUN_14259b540(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

namespace VCCS { namespace Catalog { class Item; } }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x1425d1420
template <>
Callback<UniquePtr<VCCS::Catalog::Item>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && FUN_14259b540("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_1425d1420

// @f4 0x1425d1570
namespace f4m_1425d1570 {
// src: PC_PDB_2019 0x1425d1570
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_143048460;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425d1570 {
	__forceinline CallbackBase_1425d1570() {}
	virtual ~CallbackBase_1425d1570();
};

struct OwnedPtr_1425d1570 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425d1570() : ptr(0), deleter(0) {}
	~OwnedPtr_1425d1570();
};

struct Http_1425d1570 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425d1570()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425d1570 : CallbackBase_1425d1570 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425d1570 owned;
	void *field_28;
	Http_1425d1570 http;

	CallbackStub_1425d1570(const CallbackStub_1425d1570 &other);
};

CallbackStub_1425d1570::CallbackStub_1425d1570(const CallbackStub_1425d1570 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (FUN_14259b540(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_1425d1570

// @f4 0x1425d1720
namespace f4m_1425d1720 {
struct Object
{
	void** pVtable;
	char pad08[0x440];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

struct Source
{
	char pad00[0x448];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

void FUN_14258c3c0(Object* apThis, Source* apOther);
extern void* DAT_143048590[];

Object* FUN_1425d1720(Object* apThis, Source* apOther)
{
	FUN_14258c3c0(apThis, apOther);
	apThis->pVtable = DAT_143048590;
	apThis->u448 = apOther->u448;
	apThis->u450 = apOther->u450;
	return apThis;
}
}   // namespace f4m_1425d1720

// @f4 0x1425d1860
namespace f4m_1425d1860 {
extern "C" extern const void* DAT_143048668[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258c640(Obj* self, Obj* other);

Obj* FUN_1425d1860(Obj* self, Obj* other) {
    FUN_14258c640(self, other);
    self->vptr = DAT_143048668;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1860

// @f4 0x1425d19a0
namespace f4m_1425d19a0 {
extern "C" extern const void* DAT_143048528[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_1425d12d0(Obj* self, Obj* other);

Obj* FUN_1425d19a0(Obj* self, Obj* other) {
    FUN_1425d12d0(self, other);
    self->vptr = DAT_143048528;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d19a0

// @f4 0x1425d1ae0
namespace f4m_1425d1ae0 {
struct CatalogCallback
{
    const void* dispatch;
    void* request;
    bool dataSet;
    void* responseData;
    void* responseOwner;
    void* responseInfo;
    int64_t completionToken;
    void* completionContext;
    void* item;
    bool itemSet;
    uint8_t itemStorage[0x207];
    void* httpResponse;
    bool httpResponseSet;
    uint8_t httpResponseStorage[0x1ff];
};

struct CreationClubManager;
typedef void (*CatalogResponseHandler)();

struct CatalogCallbackBinding : CatalogCallback
{
    CreationClubManager* manager;
    CatalogResponseHandler handler;

    CatalogCallbackBinding* FUN_1425d1ae0(const CatalogCallbackBinding& source);
};

extern const void* const DAT_143048790[];
void FUN_1425d1420(CatalogCallback* callback, const CatalogCallback& source);

CatalogCallbackBinding* CatalogCallbackBinding::FUN_1425d1ae0(const CatalogCallbackBinding& source)
{
    FUN_1425d1420(this, source);
    dispatch = DAT_143048790;
    manager = source.manager;
    handler = source.handler;
    return this;
}
}   // namespace f4m_1425d1ae0

// @f4 0x1425d1c20
namespace f4m_1425d1c20 {
extern "C" extern const void* DAT_143048498[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_1425d1570(Obj* self, Obj* other);

Obj* FUN_1425d1c20(Obj* self, Obj* other) {
    FUN_1425d1570(self, other);
    self->vptr = DAT_143048498;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1c20

// @f4 0x1425d1d60
namespace f4m_1425d1d60 {
extern "C" extern const void* DAT_143048418[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258ca30(Obj* self, Obj* other);

Obj* FUN_1425d1d60(Obj* self, Obj* other) {
    FUN_14258ca30(self, other);
    self->vptr = DAT_143048418;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1d60

// @f4 0x1425d1ea0
namespace f4m_1425d1ea0 {
extern "C" extern const void* DAT_1430487f8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258cb80(Obj* self, Obj* other);

Obj* FUN_1425d1ea0(Obj* self, Obj* other) {
    FUN_14258cb80(self, other);
    self->vptr = DAT_1430487f8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1ea0

// @f4 0x1425d1fe0
namespace f4m_1425d1fe0 {
extern "C" extern const void* DAT_1430486c8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258ccd0(Obj* self, Obj* other);

Obj* FUN_1425d1fe0(Obj* self, Obj* other) {
    FUN_14258ccd0(self, other);
    self->vptr = DAT_1430486c8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1fe0
