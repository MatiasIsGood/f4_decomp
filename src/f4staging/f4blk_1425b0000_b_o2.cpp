// src/f4staging/f4blk_1425b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1425bb2e0
namespace f4m_1425bb2e0 {
// src: PC_PDB_2019 0x1425bb2e0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08_1425bb2e0;
void FUN_1425ada40(Member08_1425bb2e0* self);
struct Member08_1425bb2e0 {
    uint8_t unk00[0x20];
    Member08_1425bb2e0() { FUN_1425ada40(this); }
    ~Member08_1425bb2e0();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSEntitlement;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_1425bb2e0 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_1425bb2e0

// @f4 0x1425bb380
namespace f4m_1425bb380 {
// src: PC_PDB_2019 0x1425bb380

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08_1425bb380;
void FUN_1425ada40(Member08_1425bb380* self);
struct Member08_1425bb380 {
    uint8_t unk00[0x20];
    Member08_1425bb380() { FUN_1425ada40(this); }
    ~Member08_1425bb380();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSLegalDocument;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_1425bb380 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_1425bb380

// @f4 0x1425bb420
namespace f4m_1425bb420 {
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_FUN_141b10fd0();
    ~BSTArrayHeapAllocator_FUN_141b10fd0();
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00();
};

namespace BSPlatform
{
    class BSEntitlement;
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x1425bb420
template <>
BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace f4m_1425bb420

// @f4 0x1425bb4c0
namespace f4m_1425bb4c0 {
extern "C" {
extern const unsigned char DAT_143045de8[];
extern const char DAT_1430387b0[];
extern const char DAT_143038800[];
extern const char DAT_143038858[];
extern bool FUN_14259b540(const char* condition, const char* message, const char* file, const char* line);
}

struct HttpResponseString {
    size_t m_length;
    char m_buffer[1];
};

struct HttpResponseInfo {
    int m_status;
    int m_code;
    char pad0[8];
    HttpResponseString m_serverMessage;
    char pad1[0x200];
    HttpResponseString m_additionalInformation;
};

struct Callback {
    const void* vftable;
    unsigned __int64 m_operationId;
    bool m_dataSet;
    char pad0[7];
    void* m_data_ptr;
    void* m_data_deleter;
    __int64 m_error;
    HttpResponseInfo m_status;
};

// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::Callback  // src: PC_PDB_2019 0x1425bb4c0
Callback* __fastcall FUN_1425bb4c0(Callback* aThis, const Callback& other)
{
    aThis->vftable = DAT_143045de8;
    aThis->m_operationId = other.m_operationId;
    aThis->m_dataSet = other.m_dataSet;
    aThis->m_data_ptr = nullptr;
    aThis->m_data_deleter = nullptr;
    aThis->m_error = 0;
    aThis->m_status.m_status = -1;
    aThis->m_status.m_code = -1;
    aThis->m_status.m_serverMessage.m_length = 0;
    aThis->m_status.m_serverMessage.m_buffer[0] = 0;
    aThis->m_status.m_additionalInformation.m_length = 0;
    aThis->m_status.m_additionalInformation.m_buffer[0] = 0;
    bool dataNotSet = (aThis->m_dataSet == 0);
    if (!dataNotSet) {
        try {
            if (FUN_14259b540(DAT_143038858, DAT_143038800, DAT_1430387b0, (const char*)0x48))
                __debugbreak();
        } catch (...) {
            FUN_14259b540((const char*)aThis, nullptr, nullptr, 0);
            throw;
        }
    }
    return aThis;
}
}   // namespace f4m_1425bb4c0

// @f4 0x1425bb610
namespace f4m_1425bb610 {
// src: PC_PDB_2019 0x1425bb610
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_143045ee8;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425bb610 {
	__forceinline CallbackBase_1425bb610() {}
	virtual ~CallbackBase_1425bb610();
};

struct OwnedPtr_1425bb610 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425bb610() : ptr(0), deleter(0) {}
	~OwnedPtr_1425bb610();
};

struct Http_1425bb610 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425bb610()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425bb610 : CallbackBase_1425bb610 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425bb610 owned;
	void *field_28;
	Http_1425bb610 http;

	CallbackStub_1425bb610(const CallbackStub_1425bb610 &other);
};

CallbackStub_1425bb610::CallbackStub_1425bb610(const CallbackStub_1425bb610 &other)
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
}   // namespace f4m_1425bb610

// @f4 0x1425bb760
namespace f4m_1425bb760 {
// src: PC_PDB_2019 0x1425bb760
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_143045c98;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425bb760 {
	__forceinline CallbackBase_1425bb760() {}
	virtual ~CallbackBase_1425bb760();
};

struct OwnedPtr_1425bb760 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425bb760() : ptr(0), deleter(0) {}
	~OwnedPtr_1425bb760();
};

struct Http_1425bb760 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425bb760()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425bb760 : CallbackBase_1425bb760 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425bb760 owned;
	void *field_28;
	Http_1425bb760 http;

	CallbackStub_1425bb760(const CallbackStub_1425bb760 &other);
};

CallbackStub_1425bb760::CallbackStub_1425bb760(const CallbackStub_1425bb760 &other)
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
}   // namespace f4m_1425bb760

// @f4 0x1425bb850
namespace f4m_1425bb850 {
namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult;

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

private:
    T* m_ptr;
    void (*m_deleter)();
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

        char reserved[600];
    };

private:
    System m_systems[5];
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

// src: PC_PDB_2019 0x1425bb850
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback(Callback&& other)
    : m_operationId(other.m_operationId),
      m_dataSet(other.m_dataSet),
      m_data(static_cast<UniquePtr<AccountResult>&&>(other.m_data)),
      m_error(other.m_error),
      m_status()
{
}
}
}   // namespace f4m_1425bb850

// @f4 0x1425bb8e0
namespace f4m_1425bb8e0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool FUN_14259b540(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet {

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult
{
};

template <class T>
class UniquePtr
{
public:
    UniquePtr()
        : m_pointer(nullptr)
        , m_control(nullptr)
    {
    }

private:
    T* m_pointer;
    void* m_control;
};

enum BNetError : uint64_t { kNoError = 0 };

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        System();
        ~System();

    private:
        unsigned char m_storage[0x258];
    };

    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    uint64_t m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb8e0
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback(const Callback& other)
    : m_operationId(other.m_operationId)
    , m_dataSet(other.m_dataSet)
    , m_error(kNoError)
{
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && FUN_14259b540("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
    {
        __debugbreak();
    }
}

}
}   // namespace f4m_1425bb8e0

// @f4 0x1425bb980
namespace f4m_1425bb980 {
namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult;

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}

private:
    T* m_ptr;
    void (*m_deleter)();
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

        char reserved[600];
    };

private:
    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb980
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback()
    : m_operationId(0xffffffffffffffffULL), m_dataSet(false), m_data(), m_error(kNoError), m_status()
{
}
}
}   // namespace f4m_1425bb980

// @f4 0x1425bba40
namespace f4m_1425bba40 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool FUN_14259b540(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet {
class BaseCallback {
public:
    virtual ~BaseCallback();
};

enum BNetError : uint64_t { kNoError = 0 };

class ResponseText {
public:
    ResponseText() : allocation(nullptr) { inlineText[0] = '\0'; }

private:
    char* allocation;
    char inlineText[513];
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : responseCode(-1) {}

private:
    int64_t responseCode;
    uint64_t bytesTransferred;
    ResponseText headers;
    ResponseText body;
};

template <class Data, class Status>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    uint64_t m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bba40
template <>
Callback<bool, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(kNoError) {
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && FUN_14259b540("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48)) {
        __debugbreak();
    }
}
}
}   // namespace f4m_1425bba40

// @f4 0x1425bbbd0
namespace f4m_1425bbbd0 {
struct FUN_1425bbbd0_Object {
    void** vtable;
    uint8_t base[0x440];
    uint64_t first;
    uint64_t second;
};

void FUN_14258c3c0(FUN_1425bbbd0_Object* object, const FUN_1425bbbd0_Object* other);

extern void* DAT_143045d28[];

// Copy constructor of the bound callback: copies the base and the two bound values.
FUN_1425bbbd0_Object* FUN_1425bbbd0(FUN_1425bbbd0_Object* object, const FUN_1425bbbd0_Object* other)
{
    FUN_14258c3c0(object, other);
    object->vtable = DAT_143045d28;
    object->first = other->first;
    object->second = other->second;
    return object;
}
}   // namespace f4m_1425bbbd0

// @f4 0x1425bbd10
namespace f4m_1425bbd10 {
extern "C" extern const void* DAT_143045e20[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_1425bb4c0(Obj* self, Obj* other);

Obj* FUN_1425bbd10(Obj* self, Obj* other) {
    FUN_1425bb4c0(self, other);
    self->vptr = DAT_143045e20;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425bbd10

// @f4 0x1425bbe50
namespace f4m_1425bbe50 {
extern "C" extern const void* DAT_143045f20[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_1425bb610(Obj* self, Obj* other);

Obj* FUN_1425bbe50(Obj* self, Obj* other) {
    FUN_1425bb610(self, other);
    self->vptr = DAT_143045f20;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425bbe50

// @f4 0x1425bbf90
namespace f4m_1425bbf90 {
extern "C" extern const void* DAT_143045cd0[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_1425bb760(Obj* self, Obj* other);

Obj* FUN_1425bbf90(Obj* self, Obj* other) {
    FUN_1425bb760(self, other);
    self->vptr = DAT_143045cd0;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425bbf90

// @f4 0x1425bbfe0
namespace f4m_1425bbfe0 {
extern "C" void FUN_1425bb850(void* self);
extern "C" void* DAT_143045b20;

struct CallbackBind_1425bbfe0 {
    void* vtable;
    uint8_t unk08[0xbe0];
    void* unkbe8;
    void* unkbf0;
};

extern "C" CallbackBind_1425bbfe0* FUN_1425bbfe0(CallbackBind_1425bbfe0* self, CallbackBind_1425bbfe0* other)
{
    FUN_1425bb850(self);
    self->vtable = &DAT_143045b20;
    self->unkbe8 = other->unkbe8;
    self->unkbf0 = other->unkbf0;
    return self;
}
}   // namespace f4m_1425bbfe0
