// src/f4staging/f4blk_142580000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14258c050
namespace f4m_14258c050 {
// src: PC_PDB_2019 0x14258c050

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08_14258c050;
void FUN_1425ada40(Member08_14258c050* self);
struct Member08_14258c050 {
    uint8_t unk00[0x20];
    Member08_14258c050() { FUN_1425ada40(this); }
    ~Member08_14258c050();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c050 m08;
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
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t)>&&>(cb))
{
}
}   // namespace f4m_14258c050

// @f4 0x14258c0f0
namespace f4m_14258c0f0 {
// src: PC_PDB_2019 0x14258c0f0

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

struct Member08_14258c0f0;
void FUN_1425ada40(Member08_14258c0f0* self);
struct Member08_14258c0f0 {
    uint8_t unk00[0x20];
    Member08_14258c0f0() { FUN_1425ada40(this); }
    ~Member08_14258c0f0();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c0f0 m08;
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_14258c0f0

// @f4 0x14258c190
namespace f4m_14258c190 {
// src: PC_PDB_2019 0x14258c190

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

struct Member08_14258c190;
void FUN_1425ada40(Member08_14258c190* self);
struct Member08_14258c190 {
    uint8_t unk00[0x20];
    Member08_14258c190() { FUN_1425ada40(this); }
    ~Member08_14258c190();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSUserContent;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c190 m08;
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_14258c190

// @f4 0x14258c230
namespace f4m_14258c230 {
// src: PC_PDB_2019 0x14258c230

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08_14258c230;
void FUN_1425ada40(Member08_14258c230* self);
struct Member08_14258c230 {
    uint8_t unk00[0x20];
    Member08_14258c230() { FUN_1425ada40(this); }
    ~Member08_14258c230();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSUserContent;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c230 m08;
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
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)>&&>(cb))
{
}
}   // namespace f4m_14258c230

// @f4 0x14258c2d0
namespace f4m_14258c2d0 {
// src: PC_PDB_2019 0x14258c2d0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08_14258c2d0;
void FUN_1425ada40(Member08_14258c2d0* self);
struct Member08_14258c2d0 {
    uint8_t unk00[0x20];
    Member08_14258c2d0() { FUN_1425ada40(this); }
    ~Member08_14258c2d0();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c2d0 m08;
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
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const char*)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const char*)>&&>(cb))
{
}
}   // namespace f4m_14258c2d0

// @f4 0x14258c3c0
namespace f4m_14258c3c0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool FUN_14259b540(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet_std {
struct void_t {};
}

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

// src: PC_PDB_2019 0x14258c3c0
template <>
Callback<bnet_std::void_t, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(kNoError) {
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && FUN_14259b540("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48)) {
        __debugbreak();
    }
}
}
}   // namespace f4m_14258c3c0

// @f4 0x14258c4f0
namespace f4m_14258c4f0 {
// src: PC_PDB_2019 0x14258c4f0
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Store m_dataSet through *& so the assert reloads from this and the zero
// block can xor eax.
extern void *DAT_14303b820;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct CallbackBase {
	void *vtable;
	~CallbackBase();
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	void *owned_ptr;
	void *owned_deleter;
	void *field_28;
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
{
	vtable = &DAT_14303b820;
	field_08 = other.field_08;
	*&m_dataSet = other.m_dataSet;
	owned_ptr = 0;
	owned_deleter = 0;
	field_28 = 0;
	http_30 = 0xffffffffffffffffull;
	http_40 = 0;
	http_48 = 0;
	http_250 = 0;
	http_258 = 0;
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
}   // namespace f4m_14258c4f0

// @f4 0x14258c640
namespace f4m_14258c640 {
// src: PC_PDB_2019 0x14258c640
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b6e0;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258c640 {
	__forceinline CallbackBase_14258c640() {}
	virtual ~CallbackBase_14258c640();
};

struct OwnedPtr_14258c640 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258c640() : ptr(0), deleter(0) {}
	~OwnedPtr_14258c640();
};

struct Http_14258c640 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258c640()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258c640 : CallbackBase_14258c640 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258c640 owned;
	void *field_28;
	Http_14258c640 http;

	CallbackStub_14258c640(const CallbackStub_14258c640 &other);
};

CallbackStub_14258c640::CallbackStub_14258c640(const CallbackStub_14258c640 &other)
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
}   // namespace f4m_14258c640

// @f4 0x14258c790
namespace f4m_14258c790 {
// src: PC_PDB_2019 0x14258c790
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b4d8;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258c790 {
	__forceinline CallbackBase_14258c790() {}
	virtual ~CallbackBase_14258c790();
};

struct OwnedPtr_14258c790 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258c790() : ptr(0), deleter(0) {}
	~OwnedPtr_14258c790();
};

struct Http_14258c790 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258c790()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258c790 : CallbackBase_14258c790 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258c790 owned;
	void *field_28;
	Http_14258c790 http;

	CallbackStub_14258c790(const CallbackStub_14258c790 &other);
};

CallbackStub_14258c790::CallbackStub_14258c790(const CallbackStub_14258c790 &other)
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
}   // namespace f4m_14258c790

// @f4 0x14258c8e0
namespace f4m_14258c8e0 {
// The SDK's assert handler: returns true when the debugger should break.
bool FUN_14259b540(const char* condition, const char* message, const char* file, int line);

namespace bnet {

class UgcChunkUploadResult;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    ~UniquePtr();

    T* m_ptr;          // 00
    void* m_deleter;   // 08
};

class BNetError {
public:
    BNetError() : m_code(0) {}

    uint64_t m_code;
};

template <size_t N>
class FixedText {
public:
    FixedText() : m_length(0) { m_text[0] = 0; }

    uint64_t m_length;
    char m_text[N];
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : m_statusCode(-1) {}
    ~HttpResponseInfo();

    int64_t m_statusCode;      // 000
    uint64_t m_contentLength;  // 008
    FixedText<0x208> m_url;    // 010
    FixedText<0x200> m_body;   // 220
};

class BaseCallback {
public:
    virtual ~BaseCallback();
};

template <class T, class Status>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    T m_data;                        // 18
    BNetError m_error;               // 28
    Status m_status;                 // 30
};

// src: PC_PDB_2019 0x14258c8e0
template <>
Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet)
{
    bool valid = !m_dataSet;
    if (!valid && FUN_14259b540("!m_dataSet", "In Callback copy constructor: Copy construction only valid before the data is set.",
            "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h", 72)) {
        __debugbreak();
    }
}

}
}   // namespace f4m_14258c8e0

// @f4 0x14258ca30
namespace f4m_14258ca30 {
// src: PC_PDB_2019 0x14258ca30
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b380;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258ca30 {
	__forceinline CallbackBase_14258ca30() {}
	virtual ~CallbackBase_14258ca30();
};

struct OwnedPtr_14258ca30 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258ca30() : ptr(0), deleter(0) {}
	~OwnedPtr_14258ca30();
};

struct Http_14258ca30 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258ca30()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258ca30 : CallbackBase_14258ca30 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258ca30 owned;
	void *field_28;
	Http_14258ca30 http;

	CallbackStub_14258ca30(const CallbackStub_14258ca30 &other);
};

CallbackStub_14258ca30::CallbackStub_14258ca30(const CallbackStub_14258ca30 &other)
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
}   // namespace f4m_14258ca30

// @f4 0x14258cb80
namespace f4m_14258cb80 {
// src: PC_PDB_2019 0x14258cb80
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b270;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258cb80 {
	__forceinline CallbackBase_14258cb80() {}
	virtual ~CallbackBase_14258cb80();
};

struct OwnedPtr_14258cb80 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258cb80() : ptr(0), deleter(0) {}
	~OwnedPtr_14258cb80();
};

struct Http_14258cb80 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258cb80()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258cb80 : CallbackBase_14258cb80 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258cb80 owned;
	void *field_28;
	Http_14258cb80 http;

	CallbackStub_14258cb80(const CallbackStub_14258cb80 &other);
};

CallbackStub_14258cb80::CallbackStub_14258cb80(const CallbackStub_14258cb80 &other)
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
}   // namespace f4m_14258cb80

// @f4 0x14258ccd0
namespace f4m_14258ccd0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool FUN_14259b540(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

class UgcListCategoriesResult;

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}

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
    virtual ~BaseCallback() throw() {}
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

// src: PC_PDB_2019 0x14258ccd0
template <>
Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && FUN_14259b540("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_14258ccd0

// @f4 0x14258ce20
namespace f4m_14258ce20 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool FUN_14259b540(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

class UgcPagedContentListResult;

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}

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
    virtual ~BaseCallback() throw() {}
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

// src: PC_PDB_2019 0x14258ce20
template <>
Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && FUN_14259b540("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_14258ce20

// @f4 0x14258cfd0
namespace f4m_14258cfd0 {
extern "C" void FUN_14258c3c0(void* self);
extern "C" void* DAT_14303b330;

struct FUN_14258cfd0_Struct
{
    uint64_t unk00;
    uint64_t unk08[0x88];
    uint64_t unk448;
    uint64_t unk450;
};

extern "C" FUN_14258cfd0_Struct* FUN_14258cfd0(FUN_14258cfd0_Struct* self, FUN_14258cfd0_Struct* src)
{
    FUN_14258c3c0(self);
    self->unk00 = (uint64_t)&DAT_14303b330;
    self->unk448 = src->unk448;
    self->unk450 = src->unk450;
    return self;
}
}   // namespace f4m_14258cfd0
