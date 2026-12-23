// src/f4staging/f4blk_1425b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <vector>

// @f4 0x1425b9020
namespace f4m_1425b9020 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9020(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9020

// @f4 0x1425b9050
namespace f4m_1425b9050 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9050(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9050

// @f4 0x1425b9080
namespace f4m_1425b9080 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9080(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9080

// @f4 0x1425b90b0
namespace f4m_1425b90b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b90b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b90b0

// @f4 0x1425b90e0
namespace f4m_1425b90e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b90e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b90e0

// @f4 0x1425b9110
namespace f4m_1425b9110 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9110(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9110

// @f4 0x1425b9140
namespace f4m_1425b9140 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9140(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9140

// @f4 0x1425b9170
namespace f4m_1425b9170 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9170(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9170

// @f4 0x1425b91a0
namespace f4m_1425b91a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b91a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b91a0

// @f4 0x1425b91d0
namespace f4m_1425b91d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b91d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b91d0

// @f4 0x1425b9200
namespace f4m_1425b9200 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9200(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9200

// @f4 0x1425b9230
namespace f4m_1425b9230 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9230(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9230

// @f4 0x1425b9260
namespace f4m_1425b9260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9260(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9260

// @f4 0x1425b9290
namespace f4m_1425b9290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9290(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9290

// @f4 0x1425b92c0
namespace f4m_1425b92c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b92c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b92c0

// @f4 0x1425b92f0
namespace f4m_1425b92f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b92f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b92f0

// @f4 0x1425b9320
namespace f4m_1425b9320 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9320(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9320

// @f4 0x1425b9350
namespace f4m_1425b9350 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9350(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9350

// @f4 0x1425b9380
namespace f4m_1425b9380 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9380(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9380

// @f4 0x1425b93b0
namespace f4m_1425b93b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b93b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b93b0

// @f4 0x1425b93e0
namespace f4m_1425b93e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b93e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b93e0

// @f4 0x1425b9410
namespace f4m_1425b9410 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9410(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9410

// @f4 0x1425b9440
namespace f4m_1425b9440 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b9440(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9440

// @f4 0x1425b9470
namespace f4m_1425b9470 {
// src: PC_PDB_2019 0x1425b9470
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet {

struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
protected:
    ExternalAuthInfo(const ExternalAuthInfo& other);
    uint8_t data[0x428];
};

struct SteamExternalAuthInfo : ExternalAuthInfo {
    SteamExternalAuthInfo(const SteamExternalAuthInfo& other) : ExternalAuthInfo(other) {}
    virtual ~SteamExternalAuthInfo();
    static void* operator new(size_t, void* where) throw() { return where; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};

namespace _impl {
struct Memory {
    template <class T, class A> static T* New(A arg1);
};

template <>
SteamExternalAuthInfo* Memory::New<SteamExternalAuthInfo, const SteamExternalAuthInfo&>(const SteamExternalAuthInfo& arg1)
{
    SteamExternalAuthInfo* ptr = new (DAT_1465a34b8(0x430)) SteamExternalAuthInfo(arg1);
    return ptr;
}
}
}
}   // namespace f4m_1425b9470

// @f4 0x1425b94d0
namespace f4m_1425b94d0 {
extern void* (*DAT_1465a34b8)(size_t size);  // bnet allocation hook

namespace bnet_std { struct void_t {}; }
namespace BSPlatform { class BSBNetAccountManager; }

namespace bnet
{
	class HttpResponseInfo;

	template <class Result, class Status>
	class Callback
	{
	public:
		Callback(const Callback& other);
		virtual ~Callback();
		uint8_t unk08[0x440];
	};

	template <class Base, class Owner>
	class CallbackBind : public Base
	{
	public:
		virtual ~CallbackBind();
		Owner* m_owner;   // 448
		void* m_method;   // 450
	};

	namespace _impl
	{
		struct Memory
		{
			template <class T, class Arg> static T* New(Arg arg1);
		};

		typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSBNetAccountManager> AccountBind;

		// src: PC_PDB_2019 0x1425b94d0
		template <>
		AccountBind* Memory::New<AccountBind, const AccountBind&>(const AccountBind& arg1)
		{
			void* ptr = DAT_1465a34b8(sizeof(AccountBind));
			return new (ptr) AccountBind(arg1);
		}
	}
}
}   // namespace f4m_1425b94d0

// @f4 0x1425b9550
namespace f4m_1425b9550 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet_std
{
struct void_t
{
};
}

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

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
typedef CallbackBind<VoidCallback, BSPlatform::BSBNetAccountManager> BoundModsCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9550
template <>
BoundModsCallback* Memory::New<BoundModsCallback, BoundModsCallback>(BoundModsCallback&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundModsCallback));
    return ::new (ptr) BoundModsCallback(static_cast<BoundModsCallback&&>(arg1));
}
}
}
}   // namespace f4m_1425b9550

// @f4 0x1425b95f0
namespace f4m_1425b95f0 {
// src: PC_PDB_2019 0x1425b95f0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143045e20;
void FUN_1425bb4c0(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425bb4c0(this, &source);
		vtable = &DAT_143045e20;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_1425b95f0(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425b95f0

// @f4 0x1425b9670
namespace f4m_1425b9670 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143045e20[];
}

struct _1425b9670_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425b9670_MovePair(_1425b9670_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425b9670_Sub1 {
    uint64_t m00;
    _1425b9670_Sub1() : m00((uint64_t)-1) {}
};

struct _1425b9670_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425b9670_Sub2() : m00(0), m08(0) {}
};

struct _1425b9670_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425b9670_MovePair mp;
    uint64_t p28;
    _1425b9670_Sub1 s1;
    uint8_t pad38[8];
    _1425b9670_Sub2 s2;
    uint8_t pad50[0x200];
    _1425b9670_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1425b9670_Base(_1425b9670_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425b9670_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425b9670_CallbackWrapper : public _1425b9670_Base {
    _1425b9670_Tail tail;

    _1425b9670_CallbackWrapper(_1425b9670_CallbackWrapper& o)
        : _1425b9670_Base(o)
    {
        vtbl = DAT_143045e20;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425b9670_CallbackWrapper* MoveClone();
};

_1425b9670_CallbackWrapper* _1425b9670_CallbackWrapper::MoveClone() {
    return new _1425b9670_CallbackWrapper(*this);
}
}   // namespace f4m_1425b9670

// @f4 0x1425b9720
namespace f4m_1425b9720 {
// src: PC_PDB_2019 0x1425b9720
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143045f20;
void FUN_1425bb610(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425bb610(this, &source);
		vtable = &DAT_143045f20;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_1425b9720(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425b9720

// @f4 0x1425b97a0
namespace f4m_1425b97a0 {
extern void* (*DAT_1465a34b8)(size_t size);

namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {
namespace Entitlements {
class Item;
}

namespace _impl {
template<class Item>
class Vector;
}

template<class Object>
class UniquePtr;

struct CallbackContext {
    void* value;
    void (*release)(void*);

    CallbackContext(CallbackContext& source) : value(source.value), release(source.release) {
        source.value = 0;
        source.release = 0;
    }
};

struct ResponseText {
    size_t length;
    char data[512];

    ResponseText() : length(0) { data[0] = '\0'; }
};

class HttpResponseInfo {
public:
    int64_t status;
    size_t receivedBytes;
    ResponseText headers;
    size_t bodyBytes;
    ResponseText body;

    HttpResponseInfo() : status(-1) {}
};

template<class Result, class Response>
class Callback {
public:
    virtual ~Callback();
    virtual Callback* Clone() = 0;

    void* scheduler;
    bool enabled;
    CallbackContext context;
    void* request;
    Response response;

    Callback(Callback& source)
        : scheduler(source.scheduler), enabled(source.enabled), context(source.context),
          request(source.request) {}
};

template<class Base, class Receiver>
class CallbackBind : public Base {
public:
    Receiver* receiver;
    void* method;

    CallbackBind(CallbackBind& source)
        : Base(source), receiver(source.receiver), method(source.method) {}

    virtual Base* Clone();

    static void* operator new(size_t bytes, const std::nothrow_t&) throw() {
        return DAT_1465a34b8(bytes);
    }
    static void operator delete(void* memory, const std::nothrow_t&) throw();
};

typedef Callback<UniquePtr<_impl::Vector<Entitlements::Item> >, HttpResponseInfo> EntitlementCallback;
typedef CallbackBind<EntitlementCallback, BSPlatform::BSBNetAccountManager> BoundEntitlementCallback;
}

bnet::BoundEntitlementCallback* FUN_1425b97a0(bnet::BoundEntitlementCallback* source) {
    return new (std::nothrow) bnet::BoundEntitlementCallback(*source);
}
}   // namespace f4m_1425b97a0

// @f4 0x1425b9850
namespace f4m_1425b9850 {
// src: PC_PDB_2019 0x1425b9850
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143045cd0;
void FUN_1425bb760(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425bb760(this, &source);
		vtable = &DAT_143045cd0;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_1425b9850(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425b9850

// @f4 0x1425b98d0
namespace f4m_1425b98d0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045c98[];
    extern void* DAT_143045cd0[];
}

struct _1425b98d0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425b98d0_MovePair(_1425b98d0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425b98d0_Sub1 {
    uint64_t m00;
    _1425b98d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1425b98d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425b98d0_Sub2() : m00(0), m08(0) {}
};

struct _1425b98d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425b98d0_MovePair mp;
    uint64_t p28;
    _1425b98d0_Sub1 s1;
    uint8_t pad38[8];
    _1425b98d0_Sub2 s2;
    uint8_t pad50[0x200];
    _1425b98d0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1425b98d0_Base(_1425b98d0_Base& o)
        : vtbl(DAT_143045c98), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425b98d0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425b98d0_CallbackWrapper : public _1425b98d0_Base {
    _1425b98d0_Tail tail;

    _1425b98d0_CallbackWrapper(_1425b98d0_CallbackWrapper& o)
        : _1425b98d0_Base(o)
    {
        vtbl = DAT_143045cd0;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425b98d0_CallbackWrapper* MoveClone();
};

_1425b98d0_CallbackWrapper* _1425b98d0_CallbackWrapper::MoveClone() {
    return new _1425b98d0_CallbackWrapper(*this);
}
}   // namespace f4m_1425b98d0

// @f4 0x1425b9980
namespace f4m_1425b9980 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr;

template <class Data, class Status>
class Callback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(const CallbackBind& other)
        : Base(other), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9980
template <>
BoundAccountCallback* Memory::New<BoundAccountCallback, const BoundAccountCallback&>(const BoundAccountCallback& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundAccountCallback));
    return ::new (ptr) BoundAccountCallback(arg1);
}
}
}
}   // namespace f4m_1425b9980

// @f4 0x1425b9a00
namespace f4m_1425b9a00 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr;

template <class Data, class Status>
class Callback
{
public:
    Callback(Callback&& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9a00
template <>
BoundAccountCallback* Memory::New<BoundAccountCallback, BoundAccountCallback>(BoundAccountCallback&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundAccountCallback));
    return ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
}
}
}
}   // namespace f4m_1425b9a00

// @f4 0x1425b9a80
namespace f4m_1425b9a80 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (DAT_1465a34b8(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bool, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b9a80
template <>
Bind* bnet::_impl::Memory::New<Bind, const Bind&>(const Bind& a1)
{
    return new (DAT_1465a34b8(sizeof(Bind))) Bind(a1);
}
}   // namespace f4m_1425b9a80

// @f4 0x1425b9b00
namespace f4m_1425b9b00 {
// src: PC_PDB_2019 0x1425b9b00

extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045c00[];
    extern void* DAT_143045c38[];
}

struct Sub1_1425b9b00 {
    uint64_t m00;
    Sub1_1425b9b00() : m00((uint64_t)-1) {}
};

struct Sub2_1425b9b00 {
    uint64_t m00;
    uint8_t m08;
    Sub2_1425b9b00() : m00(0), m08(0) {}
};

struct Base_1425b9b00 {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t m11;
    uint8_t pad12[6];
    uint64_t p18;
    Sub1_1425b9b00 s1;
    uint8_t pad28[8];
    Sub2_1425b9b00 s2;
    uint8_t pad40[0x200];
    Sub2_1425b9b00 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    Base_1425b9b00(Base_1425b9b00& o)
        : vtbl(DAT_143045c00), m08(o.m08), m10(o.m10), m11(o.m11), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct Tail_1425b9b00 {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackBind_1425b9b00 : public Base_1425b9b00 {
    Tail_1425b9b00 tail;

    CallbackBind_1425b9b00(CallbackBind_1425b9b00& o)
        : Base_1425b9b00(o)
    {
        vtbl = DAT_143045c38;
        tail = o.tail;
    }

    CallbackBind_1425b9b00* Clone();
};

CallbackBind_1425b9b00* CallbackBind_1425b9b00::Clone() {
    return new CallbackBind_1425b9b00(*this);
}
}   // namespace f4m_1425b9b00

// @f4 0x1425b9bd0
namespace f4m_1425b9bd0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1425b80b0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1425b81c0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1425b9bd0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1425b80b0(list, key, 0, last);
            if (found != 0) {
                FUN_1425b81c0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1425b81c0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1425b9bd0

// @f4 0x1425b9c50
namespace f4m_1425b9c50 {
// src: PC_PDB_2019 0x1425b9c50
namespace bnet_std {
struct void_t {};
}

namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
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

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidHttpResponseCallback;
typedef CallbackBind<VoidHttpResponseCallback, BSPlatform::BSBNetAccountManager> VoidHttpResponseCallbackBind;

template UniquePtr<VoidHttpResponseCallback> UniquePtr<VoidHttpResponseCallbackBind>::StaticCast<VoidHttpResponseCallback, VoidHttpResponseCallbackBind>(
    UniquePtr<VoidHttpResponseCallbackBind>&& ptr,
    void (*newDeleter)(VoidHttpResponseCallback*));

} // namespace bnet
}   // namespace f4m_1425b9c50

// @f4 0x1425b9c80
namespace f4m_1425b9c80 {
struct Request1425b9c80;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425b9c50(Request1425b9c80* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425b9c80 {
    Request1425b9c80* FUN_1425b9c80(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request1425b9c80* Request1425b9c80::FUN_1425b9c80(void* name, void* unused, void* context)
{
    FUN_1425b9c50(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_1425b9c80

// @f4 0x1425b9cb0
namespace f4m_1425b9cb0 {
// src: PC_PDB_2019 0x1425b9cb0
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

class LegalDocument;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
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

typedef _impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > LegalDocumentVector;
typedef Callback<UniquePtr<LegalDocumentVector>, HttpResponseInfo> LegalDocumentCallback;
typedef CallbackBind<LegalDocumentCallback, BSPlatform::BSBNetAccountManager> LegalDocumentCallbackBind;

template UniquePtr<LegalDocumentCallback> UniquePtr<LegalDocumentCallbackBind>::StaticCast<LegalDocumentCallback, LegalDocumentCallbackBind>(
    UniquePtr<LegalDocumentCallbackBind>&& ptr,
    void (*newDeleter)(LegalDocumentCallback*));

} // namespace bnet
}   // namespace f4m_1425b9cb0

// @f4 0x1425b9ce0
namespace f4m_1425b9ce0 {
extern const char DAT_1425b9260[];
void FUN_1425b9cb0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425b9ce0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425b9cb0(self, input, DAT_1425b9260, key, 0);
    return self;
}
}   // namespace f4m_1425b9ce0

// @f4 0x1425b9d10
namespace f4m_1425b9d10 {
// src: PC_PDB_2019 0x1425b9d10
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

namespace _impl {

template <class T>
class Vector {};

} // namespace _impl

namespace Entitlements {
class Item;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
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

typedef _impl::Vector<Entitlements::Item> EntitlementItems;
typedef Callback<UniquePtr<EntitlementItems>, HttpResponseInfo> EntitlementsCallback;
typedef CallbackBind<EntitlementsCallback, BSPlatform::BSBNetAccountManager> EntitlementsCallbackBind;

template UniquePtr<EntitlementsCallback> UniquePtr<EntitlementsCallbackBind>::StaticCast<EntitlementsCallback, EntitlementsCallbackBind>(
    UniquePtr<EntitlementsCallbackBind>&& ptr,
    void (*newDeleter)(EntitlementsCallback*));

} // namespace bnet
}   // namespace f4m_1425b9d10

// @f4 0x1425b9d40
namespace f4m_1425b9d40 {
extern const char DAT_1425b9290[];
void FUN_1425b9d10(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425b9d40(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425b9d10(self, input, DAT_1425b9290, key, 0);
    return self;
}
}   // namespace f4m_1425b9d40

// @f4 0x1425b9d70
namespace f4m_1425b9d70 {
// src: PC_PDB_2019 0x1425b9d70
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class AccountLinkingResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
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

typedef Callback<UniquePtr<AccountLinkingResult>, HttpResponseInfo> AccountLinkingResultCallback;
typedef CallbackBind<AccountLinkingResultCallback, BSPlatform::BSBNetAccountManager> AccountLinkingResultCallbackBind;

template UniquePtr<AccountLinkingResultCallback> UniquePtr<AccountLinkingResultCallbackBind>::StaticCast<AccountLinkingResultCallback, AccountLinkingResultCallbackBind>(
    UniquePtr<AccountLinkingResultCallbackBind>&& ptr,
    void (*newDeleter)(AccountLinkingResultCallback*));

} // namespace bnet
}   // namespace f4m_1425b9d70

// @f4 0x1425b9da0
namespace f4m_1425b9da0 {
extern const char DAT_1425b92c0[];
void FUN_1425b9d70(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425b9da0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425b9d70(self, input, DAT_1425b92c0, key, 0);
    return self;
}
}   // namespace f4m_1425b9da0

// @f4 0x1425b9dd0
namespace f4m_1425b9dd0 {
// src: PC_PDB_2019 0x1425b9dd0
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class AccountResult;
class AccountAuthenticationStatus;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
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

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountResultCallback;
typedef CallbackBind<AccountResultCallback, BSPlatform::BSBNetAccountManager> AccountResultCallbackBind;

template UniquePtr<AccountResultCallback> UniquePtr<AccountResultCallbackBind>::StaticCast<AccountResultCallback, AccountResultCallbackBind>(
    UniquePtr<AccountResultCallbackBind>&& ptr,
    void (*newDeleter)(AccountResultCallback*));

} // namespace bnet
}   // namespace f4m_1425b9dd0

// @f4 0x1425b9e00
namespace f4m_1425b9e00 {
struct Request1425b9e00;
// The completion callback.
void FUN_1425b92f0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425b9dd0(Request1425b9e00* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425b9e00 {
    Request1425b9e00* FUN_1425b9e00(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425b92f0 as its callback.
Request1425b9e00* Request1425b9e00::FUN_1425b9e00(void* name, void* unused, void* context)
{
    FUN_1425b9dd0(this, name, FUN_1425b92f0, context, 0);
    return this;
}
}   // namespace f4m_1425b9e00

// @f4 0x1425b9e30
namespace f4m_1425b9e30 {
// src: PC_PDB_2019 0x1425b9e30
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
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

typedef Callback<bool, HttpResponseInfo> BoolHttpResponseCallback;
typedef CallbackBind<BoolHttpResponseCallback, BSPlatform::BSBNetAccountManager> BoolHttpResponseCallbackBind;

template UniquePtr<BoolHttpResponseCallback> UniquePtr<BoolHttpResponseCallbackBind>::StaticCast<BoolHttpResponseCallback, BoolHttpResponseCallbackBind>(
    UniquePtr<BoolHttpResponseCallbackBind>&& ptr,
    void (*newDeleter)(BoolHttpResponseCallback*));

} // namespace bnet
}   // namespace f4m_1425b9e30

// @f4 0x1425b9e60
namespace f4m_1425b9e60 {
extern const char DAT_1425b9320[];
void FUN_1425b9e30(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425b9e60(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425b9e30(self, input, DAT_1425b9320, key, 0);
    return self;
}
}   // namespace f4m_1425b9e60

// @f4 0x1425b9e90
namespace f4m_1425b9e90 {
// FUN_1425b9e90: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9e90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9e90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9e90* FUN_1425b9e90(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9e90) < a_count ||
               (block = HeapAllocate_1425b9e90(a_count * sizeof(Item_1425b9e90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9e90*>(block);
}
}   // namespace f4m_1425b9e90

// @f4 0x1425b9f00
namespace f4m_1425b9f00 {
// FUN_1425b9f00: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9f00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9f00(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9f00* FUN_1425b9f00(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9f00) < a_count ||
               (block = HeapAllocate_1425b9f00(a_count * sizeof(Item_1425b9f00))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9f00*>(block);
}
}   // namespace f4m_1425b9f00

// @f4 0x1425b9f70
namespace f4m_1425b9f70 {
// FUN_1425b9f70: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9f70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9f70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9f70* FUN_1425b9f70(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9f70) < a_count ||
               (block = HeapAllocate_1425b9f70(a_count * sizeof(Item_1425b9f70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9f70*>(block);
}
}   // namespace f4m_1425b9f70

// @f4 0x1425b9fe0
namespace f4m_1425b9fe0 {
// FUN_1425b9fe0: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9fe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9fe0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9fe0* FUN_1425b9fe0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9fe0) < a_count ||
               (block = HeapAllocate_1425b9fe0(a_count * sizeof(Item_1425b9fe0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9fe0*>(block);
}
}   // namespace f4m_1425b9fe0
