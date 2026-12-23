// src/f4staging/f4blk_1426c0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426c04a0
namespace f4m_1426c04a0 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
extern void *DAT_1466a3978;
extern void FUN_1425fb470(void *, const char *);

namespace bnet {
struct Credentials {
    virtual bool Supports(unsigned method) const = 0;
};
struct OwnedJob {
    void *job;
    void (*destroy)(void *);
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

// A job once the flow has taken it in.
struct FlowJob {
    void *job;
    void (*destroy)(void *);
    ~FlowJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(FlowJob &&);
    void *job;
    void (*destroy)(void *);
};
typedef JobHandle_FUN_1425eede0 JobHandle;
extern FlowJob FUN_142647d80(OwnedJob &&, JobOptions);

struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual void Cancel();
    virtual void Finish();
    virtual void *GetCollectionState();
    char jobState[16];
};
struct IJobCollection {
    virtual void Add(const JobHandle &) = 0;
    char collectionHeader[0x18];
    size_t pending;
    char collectionState[0xe0];
};

// An owned object with its destroy function, as the job handles carry them.
template <class T> class UniquePtr {
public:
    T *ptr;
    void (*destroy)(T *);
    UniquePtr() : ptr(0), destroy(0) {}
    UniquePtr(UniquePtr &&other) : ptr(other.ptr), destroy(other.destroy) {
        other.ptr = 0;
        other.destroy = 0;
    }
    ~UniquePtr() {
        if (destroy)
            destroy(ptr);
    }
    // swap-based move assignment: the old object ends up in the source, which is then released
    UniquePtr &operator=(UniquePtr &&other) {
        void (*oldDestroy)(T *) = destroy;
        destroy = other.destroy;
        other.destroy = oldDestroy;
        T *oldPtr = ptr;
        ptr = other.ptr;
        other.ptr = oldPtr;
        if (other.destroy)
            other.destroy(other.ptr);
        other.ptr = 0;
        return *this;
    }
};

// The account data once it has been taken out of the result.
template <class T> class AccountPtr {
public:
    T *ptr;
    void (*destroy)(T *);
    AccountPtr(UniquePtr<T> &&other) : ptr(other.ptr), destroy(other.destroy) {
        other.ptr = 0;
        other.destroy = 0;
    }
    ~AccountPtr() {
        if (destroy)
            destroy(ptr);
    }
    // swap-based move assignment: the old object ends up in the source, which is then released
};

// Texts with a heap buffer released by the game's free function; the three differ in size.
struct HeapTextA {
    char *heap;
    char body[0x468];
    unsigned tail;
    ~HeapTextA() {
        if (heap)
            DAT_1465a34c0(heap);
    }
};
struct HeapTextB {
    char *heap;
    char body[0x58];
    ~HeapTextB() {
        if (heap)
            DAT_1465a34c0(heap);
    }
};

// The same for a text of another length.
struct HeapTextC {
    char *heap;
    char body[0x58];
    ~HeapTextC() {
        if (heap)
            DAT_1465a34c0(heap);
    }
};
struct SmallString {
    char *begin;
    char *end;
    char *capacityEnd;
    size_t length;
    char inlineText[1];
    const char *CStr() const { return capacityEnd == begin ? inlineText : begin; }
};
struct AccountData;
struct Account {
    char head[0x10];
    SmallString name;       // +0x10
    char nameStorage[0xa0 - 0x10 - sizeof(SmallString)];
    SmallString detailB;    // +0xa0
    char detailStorage[0x100 - 0xa0 - sizeof(SmallString)];
    SmallString detailA;    // +0x100
};
struct AccountHolder {
    Account *account;
    SmallString *FUN_1425df890();
};
struct AccountBox {
    AccountHolder *holder;
    char holderState[8];
    UniquePtr<AccountData> job;    // +0x10
};
class HttpResponseInfo;
struct ResultStatus {
    unsigned status;
    char rest[0x1c];
};
extern void FUN_1426bf970(ResultStatus *, uint64_t, const HttpResponseInfo &);
struct FlowState {
    char context[0x18];
    AccountBox *box;        // +0x18
    char resultState[8];
    uint64_t error;         // +0x28
    ResultStatus status;    // +0x30
};

struct AccountData {
    HeapTextA FUN_1426c02a0();
    HeapTextB FUN_1426c0440();
    HeapTextC FUN_1426c0470();
};
extern void FUN_1426bf2a0(SmallString *, const HeapTextA &);
extern void FUN_1425f9db0(SmallString *, const HeapTextB &);
extern void FUN_14262fac0(SmallString *, const HeapTextC &);

class CdpAuthenticationResult {
public:
    UniquePtr<AccountData> data;
    UniquePtr<AccountData> FUN_1426c03e0();
    AccountPtr<AccountData> FUN_1426c0410();
};

// @f4-second-body 0x1426c0410
AccountPtr<AccountData> CdpAuthenticationResult::FUN_1426c0410() {
    return static_cast<UniquePtr<AccountData> &&>(data);
}

struct FixedText {
    size_t length;
    char text[512];
    FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
    int status, code;
    size_t headerCapacity;
    FixedText headers;
    size_t messageCapacity;
    FixedText message;
    HttpResponseInfo() : status(-1), code(-1) {}
};
} // namespace bnet

struct CbBase_1426dc260 {
    virtual ~CbBase_1426dc260() {}
};

namespace bnet {
template <class Result, class Info> class Callback : public CbBase_1426dc260 {
public:
    virtual ~Callback() {}
    int64_t id;
    bool enabled;
    Result result;
    void *pending;
    Info info;
    Callback() : id(-1), enabled(false), pending(0) {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
    typedef void (Flow::*Method)();
    Flow *flow;
    Method method;
    CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
};

struct ProviderInfo {
    unsigned first;
    unsigned second;
};
class CdpAuthenticationResult;
class AuthenticationFlow : public Job, public IJobCollection {
public:
    const void *observerMethods;
    char observerState[0x20];
    FlowState *state;           // +0x148
    char credentialState[8];
    Credentials *credentials;   // +0x158
    char providerState[8];
    ProviderInfo providerInfo;  // +0x168
    float unused170;
    float accumulated;          // +0x174
    float increment;            // +0x178
    char tail[4];
    void FUN_1426c04a0(int64_t, UniquePtr<CdpAuthenticationResult> &, uint64_t, const HttpResponseInfo &);
    void FUN_1426c0800();
    // inline in the game: the collection subobject (this + 0x18) is computed after the handle is built
    void AddJob(const JobHandle &handle) { static_cast<IJobCollection *>(this)->Add(handle); }
};

class CdpAuthenticationRequest {
public:
    CdpAuthenticationRequest(const void *, const char *, unsigned, const CbBase_1426dc260 &);
    char requestStorage[0x22668];
    static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedJob FUN_1425e0700(CdpAuthenticationRequest *);
typedef CallbackBind<Callback<UniquePtr<CdpAuthenticationResult>, HttpResponseInfo>, AuthenticationFlow> CdpCallback;

// Q14: Evaluate the request arguments before allocating storage.
static inline CdpAuthenticationRequest *makeRequest(const ProviderInfo &info, const char *const &text, const unsigned &value, const CdpCallback &callback) {
    return new (DAT_1465a34b8(sizeof(CdpAuthenticationRequest))) CdpAuthenticationRequest(&info, text, value, callback);
}

// src: RTTI bnet::AuthenticationFlow
void AuthenticationFlow::FUN_1426c04a0(int64_t, UniquePtr<CdpAuthenticationResult> &result, uint64_t code, const HttpResponseInfo &info) {
    FlowState *flowState = state;
    FUN_1426bf970(&flowState->status, code, info);
    if (result.ptr) {
        AccountBox *box = state->box;
        box->job = result.ptr->FUN_1426c03e0();
        Account *account = box->holder->account;
        AccountPtr<AccountData> data = result.ptr->FUN_1426c0410();
        AccountData *const accountData = data.ptr;
        if (accountData) {
            FUN_1426bf2a0(&account->detailA, accountData->FUN_1426c02a0());
            FUN_1425f9db0(&account->name, accountData->FUN_1426c0440());
            FUN_14262fac0(&account->detailB, accountData->FUN_1426c0470());
            FUN_1425fb470(DAT_1466a3978, account->name.CStr());
        }
    }
    if (!code) {
        flowState->status.status = 0;
        accumulated = increment + accumulated;
        if (credentials->Supports(static_cast<unsigned>(code) + 5)) {
            AddJob(JobHandle(FUN_142647d80(
                FUN_1425e0700(makeRequest(providerInfo, state->box->holder->FUN_1425df890()->CStr(), providerInfo.second,
                                          CdpCallback(this, &AuthenticationFlow::FUN_1426c0800))),
                JobOptions())));
        }
    } else {
        flowState->status.status = 1;
        state->error = code;
    }
}
} // namespace bnet
}   // namespace f4m_1426c04a0

// @f4 0x1426c0800
namespace f4m_1426c0800 {
unsigned __int64 FUN_14259b740(const char* apText);   // length of a C string (0 when empty)

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// src: the shared map's FixedString<char,256,1,1,StdAllocator<char> >::Append. Characters in place after a header of
// three pointers and the length.
template <class T, int N, int A, int B, class Allocator>
class FixedString {
public:
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        pEnd = pBegin;
    }
    void Assign(const T* apText) {
        Clear();
        Append(apText, FUN_14259b740(apText));
    }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    T* pBegin;
    T* pEnd;
    T* pCapacity;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char> > StatusMessage;

extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator

// The access token a login result hands over; it owns one heap block.
struct AccessToken_1426c0800 {
    void* pBlock;
    char acPayload[0x728];

    ~AccessToken_1426c0800() {
        if (pBlock)
            DAT_1465a34c0(pBlock);
    }
};

struct LoginResult_1426c0800 {
    AccessToken_1426c0800 FUN_1426c02e0();
};

// The library's shared pointer to a result: one pointer, dereferenced inline.
template <class T>
class SharedPtr_1426c0800 {
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

struct Listener_1426c0800;
void FUN_1426c1610(Listener_1426c0800* apListener, const AccessToken_1426c0800& arToken);

// The login status: the result code, and the message at +0x138.
struct AuthStatus_1426c0800 {
    unsigned int uiResult;

    StatusMessage& Message() { return *reinterpret_cast<StatusMessage*>(reinterpret_cast<char*>(this) + 0x138); }
};

void FUN_1426bf970(AuthStatus_1426c0800* apStatus, unsigned __int64 auiError, void* apResponse);

struct AuthSession_1426c0800 {
    Listener_1426c0800*** ListenerChain() { return *reinterpret_cast<Listener_1426c0800****>(reinterpret_cast<char*>(this) + 0x18); }
    unsigned __int64& LastError() { return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x28); }
    AuthStatus_1426c0800& Status() { return *reinterpret_cast<AuthStatus_1426c0800*>(reinterpret_cast<char*>(this) + 0x738); }
};

class AuthFlow_1426c0800 {
public:
    void FUN_1426c0800(void* apUnused, const SharedPtr_1426c0800<LoginResult_1426c0800>& arResult, unsigned __int64 auiError, void* apResponse);

    AuthSession_1426c0800*& Session() { return *reinterpret_cast<AuthSession_1426c0800**>(reinterpret_cast<char*>(this) + 0x148); }
    float& Elapsed() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x174); }
    float& Step() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x178); }
};

// Takes the result of a login: on success records "Success" and hands the access token to the listener, otherwise
// records the error and "Authentication failed"; then advances the flow's timer.
void AuthFlow_1426c0800::FUN_1426c0800(void* apUnused, const SharedPtr_1426c0800<LoginResult_1426c0800>& arResult, unsigned __int64 auiError,
                                        void* apResponse) {
    AuthStatus_1426c0800* pStatus = &Session()->Status();
    FUN_1426bf970(pStatus, auiError, apResponse);
    if (auiError == 0) {
        pStatus->Message().Assign("Success");
        pStatus->uiResult = 0;
        Listener_1426c0800* pListener = **Session()->ListenerChain();
        FUN_1426c1610(pListener, arResult->FUN_1426c02e0());
    } else {
        Session()->LastError() = auiError;
        pStatus->Message().Assign("Authentication failed");
        pStatus->uiResult = 1;
    }
    Elapsed() += Step();
}
}   // namespace f4m_1426c0800

// @f4 0x1426c0970
namespace f4m_1426c0970 {
// The legal-documents request constructor's callback parameter type.
struct CbBase_1426bb620
{
	virtual ~CbBase_1426bb620()
	{
	}
};

// The bnet heap's release function, read on its own by the string destructor.
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet
{
	class LegalDocument;
	class AuthenticationFlow;
	class Job;
	class HttpTransport;
	class BaseHttpRequest;

	// The allocation and release functions of the bnet heap.
	class Allocator
	{
	public:
		void* (*m_allocate)(size_t size);
		void (*m_release)(void* memory);
	};

	namespace _impl
	{
		template <class T>
		class StdAllocator
		{
		};

		class Memory
		{
		public:
			static void* Allocate(size_t size)
			{
				return s_allocator.m_allocate(size);
			}

			static void Release(void* memory)
			{
				DAT_1465a34c0(memory);
			}

			template <class T, class A1, class A2, class A3>
			static T* New(const A1& a1, const A2& a2, const A3& a3)
			{
				return ::new (Allocate(sizeof(T))) T(a1, a2, a3);
			}

			template <class T, class A1, class A2, class A3, class A4, class A5>
			static T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5)
			{
				return ::new (Allocate(sizeof(T))) T(a1, a2, a3, a4, a5);
			}

		private:
			static Allocator s_allocator;
		};

		namespace _detail
		{
			template <class T, int Capacity, bool FlagA, bool FlagB, class Alloc>
			class FixedString
			{
			public:
				~FixedString()
				{
					if (m_begin)
						Memory::Release(m_begin);
				}

				void Reset()
				{
					m_length = 0;
					m_buffer[0] = 0;
					m_end = m_begin;
				}

				const T* c_str() const
				{
					return m_capacityEnd == m_begin ? m_buffer : m_begin;
				}

				unsigned __int64 size() const
				{
					return m_length;
				}

				void Assign(const T* text, unsigned __int64 length)
				{
					Reset();
					Append(text, length);
				}

				void Assign(const T* text)
				{
					Reset();
					Append(text);
				}

			private:
				void Append(const T* text, unsigned __int64 length);
				void Append(const T* text);

				T* m_begin;
				T* m_end;
				T* m_capacityEnd;
				unsigned __int64 m_length;
				T m_buffer[Capacity];
			};
		}

		template <int Capacity, bool FlagA, bool FlagB, class Alloc>
		class FixedString : public _detail::FixedString<char, Capacity, FlagA, FlagB, Alloc>
		{
		};

		template <class T, int Capacity, bool Flag, class Alloc>
		class FixedVector
		{
		};
	}

	// A text block of the response: its length and its characters.
	struct ResponseText
	{
		unsigned __int64 m_length;
		char m_text[0x208];
	};

	struct ResponseDetail
	{
		unsigned __int64 m_length;
		char m_text[0x200];
	};

	class HttpResponseInfo
	{
	public:
		HttpResponseInfo()
			: m_status(-1), m_code(-1)
		{
			m_message.m_length = 0;
			m_message.m_text[0] = 0;
			m_detail.m_length = 0;
			m_detail.m_text[0] = 0;
		}

		int m_status;
		int m_code;
		unsigned __int64 unknown008;
		ResponseText m_message;
		ResponseDetail m_detail;
	};

	template <class T>
	class UniquePtr
	{
	public:
		UniquePtr(UniquePtr&& other)
			: m_ptr(other.m_ptr), m_deleter(other.m_deleter)
		{
			other.m_ptr = 0;
			other.m_deleter = 0;
		}

		template <class U>
		UniquePtr(UniquePtr<U>&& other)
			: m_ptr(other.m_ptr), m_deleter(other.m_deleter)
		{
			other.m_ptr = 0;
			other.m_deleter = 0;
		}

		~UniquePtr()
		{
			if (m_deleter)
				m_deleter(m_ptr);
			m_ptr = 0;
		}

		void* m_ptr;
		void (*m_deleter)(void*);

	private:
		UniquePtr(const UniquePtr&);
		UniquePtr& operator=(const UniquePtr&);
	};

	typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
	typedef _impl::FixedString<40, true, true, _impl::StdAllocator<char> > ResumeToken;

	template <class R, class I>
	class Callback;

	template <>
	class Callback<UniquePtr<LegalDocumentList>, HttpResponseInfo> : public CbBase_1426bb620
	{
	public:
		virtual ~Callback()
		{
		}

		__int64 m_requestId;
		bool m_done;
		UniquePtr<LegalDocumentList> m_data;
		unsigned __int64 unknown028;
		HttpResponseInfo m_info;
	};

	template <>
	class Callback<ResumeToken, HttpResponseInfo> : public CbBase_1426bb620
	{
	public:
		virtual ~Callback()
		{
		}

		__int64 m_requestId;
		bool m_done;
		ResumeToken m_data;
		unsigned __int64 unknown060;
		HttpResponseInfo m_info;
	};

	template <class C, class T>
	class CallbackBind : public C
	{
	public:
		T* m_object;
		void (T::*m_method)();
	};

	class ListRequiredLegalDocumentsRequest
	{
	public:
		ListRequiredLegalDocumentsRequest(const void* user, const void* globalInfo, unsigned int country,
			unsigned int platform, const CbBase_1426bb620& callback);

		static void* operator new(size_t size)
		{
			return _impl::Memory::Allocate(size);
		}

		static void operator delete(void* memory)
		{
			_impl::Memory::Release(memory);
		}

		unsigned char m_requestData[0x22668];
	};

	class SessionResumeTokenRequest
	{
	public:
		SessionResumeTokenRequest(void* globalInfo, void* user, void* callback);

		static void* operator new(size_t size)
		{
			return _impl::Memory::Allocate(size);
		}

		static void operator delete(void* memory)
		{
			_impl::Memory::Release(memory);
		}

		unsigned char m_requestData[0x22668];
	};

	class Product
	{
	public:
		unsigned char unknown000[0x588];
		bool m_legalAccepted;
	};

	class GlobalInfo
	{
	public:

	};

	enum SessionType
	{
	};

	template <class T>
	class Optional
	{
	public:
		Optional()
		{
		}

		~Optional()
		{
		}

		T& Value()
		{
			return *reinterpret_cast<T*>(m_storage);
		}

		const T& Value() const
		{
			return *reinterpret_cast<const T*>(m_storage);
		}

		bool operator==(T value) const
		{
			return m_hasValue && Value() == value;
		}

		unsigned char m_storage[sizeof(T)];
		bool m_hasValue;
	};

	class InternalUser
	{
	public:
		unsigned __int64 unknown000;
		unsigned __int64 unknown008;
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_accountId;
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_battleTag;
		_impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_region;
		unsigned char unknown100[0xc78];
		unsigned char m_externalAccountInfo[0x138];
	};

	class SessionAuthResult
	{
	public:

		unsigned char m_token[0x800];
		unsigned char m_externalAccountInfo[0x138];
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_accountId;
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_battleTag;
		_impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_region;
	};

	class AccountAuthenticationStatus
	{
	public:
		int m_state;
		unsigned __int64 m_error;
		int m_status;
		int m_code;
		_impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_message;
		_impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_detail;
	};

	class User
	{
	public:
		InternalUser* m_internal;
	};

	class UserHolder
	{
	public:
		User* m_user;
	};

	class UserProvider
	{
	public:
		virtual void unknown000();
		virtual void unknown008();
		virtual void unknown010();
		virtual void* GetPendingError();

		unsigned __int64 unknown008_;
		unsigned __int64 unknown010_;
		UserHolder* m_holder;
		unsigned __int64 unknown020;
		unsigned __int64 m_lastError;
		unsigned char unknown030[0x258];
		AccountAuthenticationStatus m_status;
	};

	class FeatureProvider
	{
	public:
		virtual bool IsEnabled(int feature);
	};

	class FlowBase
	{
	public:
		virtual ~FlowBase();

		unsigned __int64 unknown008;
		unsigned __int64 unknown010;
	};

	class JobSubmitter
	{
	public:
		virtual void Submit(UniquePtr<Job> job);
	};

	class AuthenticationFlow : public FlowBase, public JobSubmitter
	{
	public:
		void FUN_1426c0970(unsigned __int64 requestId, SessionAuthResult&& result, unsigned __int64 error,
			const HttpResponseInfo& info);
		void FUN_1426c13b0();

		UserProvider* GetUserProvider() const
		{
			return m_userProvider;
		}
		void FUN_1426c1480();

		unsigned char unknown020[0x128];
		UserProvider* m_userProvider;
		unsigned __int64 unknown150;
		FeatureProvider* m_features;
		unsigned char unknown160[0x14];
		float m_retryTime;
		float m_retryInterval;
	};

	typedef void (AuthenticationFlow::*FlowMethod)();
	typedef CallbackBind<Callback<UniquePtr<LegalDocumentList>, HttpResponseInfo>, AuthenticationFlow> LegalCallback;
	typedef CallbackBind<Callback<ResumeToken, HttpResponseInfo>, AuthenticationFlow> ResumeCallback;
}

using namespace bnet;

void FUN_1425fdca0(InternalUser* user, SessionAuthResult* result);
Product* FUN_14264bc40(GlobalInfo* globalInfo);
unsigned int FUN_14264bb30(GlobalInfo* globalInfo);
const Optional<SessionType>& FUN_1426c0050(const SessionAuthResult* result, const Optional<SessionType>& sessionType);
void FUN_1425ab850(ResumeToken* text, const char* characters, unsigned __int64 length);

inline void AssignShortText(ResumeToken& text, const char* characters, unsigned __int64 length)
{
	text.Reset();
	FUN_1425ab850(&text, characters, length);
}
void FUN_1425ff630(void* destination, const void* source);
void FUN_1426bf970(AccountAuthenticationStatus* status, unsigned __int64 error, const HttpResponseInfo* info);
unsigned int FUN_1425de000();
LegalCallback FUN_1426bd390(AuthenticationFlow* flow, FlowMethod method);
ResumeCallback FUN_1426bd300(AuthenticationFlow* flow, FlowMethod method);
UniquePtr<ListRequiredLegalDocumentsRequest> FUN_1426bcdc0(ListRequiredLegalDocumentsRequest* request);
UniquePtr<BaseHttpRequest> FUN_1425e0700(SessionResumeTokenRequest* request);
// The transport settings passed by value to the transport factory.
// Q14: a pointer-sized struct (not a literal 0) so the argument reuses the zero register.
struct TransportOptions
{
	TransportOptions()
		: m_settings(0)
	{
	}

	void* m_settings;
};

UniquePtr<HttpTransport> FUN_142647d80(UniquePtr<BaseHttpRequest>&& request, TransportOptions options);
UniquePtr<Job> FUN_1425eede0(UniquePtr<HttpTransport>&& transport);

void AuthenticationFlow::FUN_1426c0970(unsigned __int64 requestId, SessionAuthResult&& result,
	unsigned __int64 error, const HttpResponseInfo& info)
{
	GlobalInfo globalInfo;
	// Q14: the provider comes from the inline accessor at each use; a cached local changes the checks.
	AccountAuthenticationStatus& status = GetUserProvider()->m_status;
	if (GetUserProvider() && GetUserProvider()->m_holder && GetUserProvider()->m_holder->m_user)
	{
		if (error == 0)
		{
			User* user = m_userProvider->m_holder->m_user;
			InternalUser* internalUser = user->m_internal;
			FUN_1425fdca0(internalUser, &result);
			FUN_1425ff630(internalUser->m_externalAccountInfo, result.m_externalAccountInfo);
			AssignShortText(internalUser->m_accountId, result.m_accountId.c_str(), result.m_accountId.size());
			AssignShortText(internalUser->m_battleTag, result.m_battleTag.c_str(), result.m_battleTag.size());
			internalUser->m_region.Assign(result.m_region.c_str(), result.m_region.size());
			FUN_1426bf970(&status, 0, &info);
			status.m_state = 0;

			// Q14: the session type is filled into a temporary inside the condition, which gives the
			// entry-time construction flag and lets its slot be reused by the request allocation.
			if ((!m_features->IsEnabled(1) || !FUN_14264bc40(&globalInfo)->m_legalAccepted) &&
				FUN_1426c0050(&result, Optional<SessionType>()) == (SessionType)2)
			{
				Submit(FUN_142647d80(FUN_1426bcdc0(_impl::Memory::New<ListRequiredLegalDocumentsRequest>(user,
					&globalInfo, FUN_14264bb30(&globalInfo), FUN_1425de000(),
					FUN_1426bd390(this, &AuthenticationFlow::FUN_1426c13b0))), TransportOptions()));
			}
			else
			{
				m_retryTime += m_retryInterval;
			}

			Submit(FUN_1425eede0(FUN_142647d80(FUN_1425e0700(_impl::Memory::New<SessionResumeTokenRequest>(
				(void*)&globalInfo, (void*)user, (void*)&FUN_1426bd300(this, &AuthenticationFlow::FUN_1426c1480))), TransportOptions())));
		}
		else
		{
			FUN_1426bf970(&status, error, &info);
			status.m_state = 1;
			if (!m_userProvider->GetPendingError())
				m_userProvider->m_lastError = error;
			m_retryTime += m_retryInterval;
		}
	}
	else
	{
		HttpResponseInfo emptyInfo;
		status.m_error = 0x3000000000008ui64;
		status.m_status = emptyInfo.m_status;
		status.m_code = emptyInfo.m_code;
		status.m_message.Assign(emptyInfo.m_message.m_text);
		status.m_detail.Assign(emptyInfo.m_detail.m_text);
		status.m_state = 1;
	}
}
}   // namespace f4m_1426c0970

// @f4 0x1426c0e40
namespace f4m_1426c0e40 {
// The legal-documents request constructor's callback parameter type.
struct CbBase_1426bb620
{
	virtual ~CbBase_1426bb620()
	{
	}
};

// The bnet heap's release function, read on its own by the string destructor.
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet
{
	class LegalDocument;
	class AuthenticationFlow;
	class Job;
	class HttpTransport;
	class BaseHttpRequest;

	// The allocation and release functions of the bnet heap.
	class Allocator
	{
	public:
		void* (*m_allocate)(size_t size);
		void (*m_release)(void* memory);
	};

	namespace _impl
	{
		template <class T>
		class StdAllocator
		{
		};

		class Memory
		{
		public:
			static void* Allocate(size_t size)
			{
				return s_allocator.m_allocate(size);
			}

			static void Release(void* memory)
			{
				DAT_1465a34c0(memory);
			}

			template <class T, class A1, class A2, class A3>
			static T* New(const A1& a1, const A2& a2, const A3& a3)
			{
				return ::new (Allocate(sizeof(T))) T(a1, a2, a3);
			}

			template <class T, class A1, class A2, class A3, class A4, class A5>
			static T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5)
			{
				return ::new (Allocate(sizeof(T))) T(a1, a2, a3, a4, a5);
			}

		private:
			static Allocator s_allocator;
		};

		namespace _detail
		{
			template <class T, int Capacity, bool FlagA, bool FlagB, class Alloc>
			class FixedString
			{
			public:
				~FixedString()
				{
					if (m_begin)
						Memory::Release(m_begin);
				}

				void Reset()
				{
					m_length = 0;
					m_buffer[0] = 0;
					m_end = m_begin;
				}

				const T* c_str() const
				{
					return m_capacityEnd == m_begin ? m_buffer : m_begin;
				}

				// Q14: a second text accessor using pointer-difference non-zero check for the rcx cmov form.
				const T* data() const
				{
					return (m_capacityEnd - m_begin) != 0 ? m_begin : m_buffer;
				}

				unsigned __int64 size() const
				{
					return m_length;
				}

				void Assign(const T* text, unsigned __int64 length)
				{
					Reset();
					Append(text, length);
				}

				void Assign(const T* text)
				{
					Reset();
					Append(text);
				}

			private:
				void Append(const T* text, unsigned __int64 length);
				void Append(const T* text);

				T* m_begin;
				T* m_end;
				T* m_capacityEnd;
				unsigned __int64 m_length;
				T m_buffer[Capacity];
			};
		}

		template <int Capacity, bool FlagA, bool FlagB, class Alloc>
		class FixedString : public _detail::FixedString<char, Capacity, FlagA, FlagB, Alloc>
		{
		};

		template <class T, int Capacity, bool Flag, class Alloc>
		class FixedVector
		{
		};

		class AsyncOperation;

		template <class T, class E>
		class Observable
		{
		};

		// A handle on an asynchronous operation; dropping it releases the observation.
		template <class T>
		class Observer
		{
		public:
			~Observer()
			{
				Release();
			}

			void Release();

			void* m_observable;
			unsigned __int64 unknown008;
			unsigned __int64 unknown010;
		};
	}

	enum BNetError
	{
	};

	// A text block of the response: its length and its characters.
	struct ResponseText
	{
		unsigned __int64 m_length;
		char m_text[0x208];
	};

	struct ResponseDetail
	{
		unsigned __int64 m_length;
		char m_text[0x200];
	};

	class HttpResponseInfo
	{
	public:
		HttpResponseInfo()
			: m_status(-1), m_code(-1)
		{
			m_message.m_length = 0;
			m_message.m_text[0] = 0;
			m_detail.m_length = 0;
			m_detail.m_text[0] = 0;
		}

		int m_status;
		int m_code;
		unsigned __int64 unknown008;
		ResponseText m_message;
		ResponseDetail m_detail;
	};

	template <class T>
	class UniquePtr
	{
	public:
		UniquePtr(UniquePtr&& other)
			: m_ptr(other.m_ptr), m_deleter(other.m_deleter)
		{
			other.m_ptr = 0;
			other.m_deleter = 0;
		}

		template <class U>
		UniquePtr(UniquePtr<U>&& other)
			: m_ptr(other.m_ptr), m_deleter(other.m_deleter)
		{
			other.m_ptr = 0;
			other.m_deleter = 0;
		}

		~UniquePtr()
		{
			if (m_deleter)
				m_deleter(m_ptr);
			m_ptr = 0;
		}

		void* m_ptr;
		void (*m_deleter)(void*);

	private:
		UniquePtr(const UniquePtr&);
		UniquePtr& operator=(const UniquePtr&);
	};

	typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
	typedef _impl::FixedString<40, true, true, _impl::StdAllocator<char> > ResumeToken;
	typedef _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > OperationObserver;

	template <class R, class I>
	class Callback;

	template <>
	class Callback<UniquePtr<LegalDocumentList>, HttpResponseInfo> : public CbBase_1426bb620
	{
	public:
		virtual ~Callback()
		{
		}

		__int64 m_requestId;
		bool m_done;
		UniquePtr<LegalDocumentList> m_data;
		unsigned __int64 unknown028;
		HttpResponseInfo m_info;
	};

	template <>
	class Callback<ResumeToken, HttpResponseInfo> : public CbBase_1426bb620
	{
	public:
		virtual ~Callback()
		{
		}

		__int64 m_requestId;
		bool m_done;
		ResumeToken m_data;
		unsigned __int64 unknown060;
		HttpResponseInfo m_info;
	};

	// The completion callback handed to the operation started after the session is resumed.
	class OperationCallback
	{
	public:
		virtual ~OperationCallback()
		{
		}

		__int64 m_requestId;
		bool m_done;
		unsigned __int64 unknown018;
		HttpResponseInfo m_info;
	};

	template <class C, class T>
	class CallbackBind : public C
	{
	public:
		T* m_object;
		void (T::*m_method)();
	};

	class ListRequiredLegalDocumentsRequest
	{
	public:
		ListRequiredLegalDocumentsRequest(const void* user, const void* globalInfo, unsigned int country,
			unsigned int platform, const CbBase_1426bb620& callback);

		static void* operator new(size_t size)
		{
			return _impl::Memory::Allocate(size);
		}

		static void operator delete(void* memory)
		{
			_impl::Memory::Release(memory);
		}

		unsigned char m_requestData[0x22668];
	};

	class SessionResumeTokenRequest
	{
	public:
		SessionResumeTokenRequest(void* globalInfo, void* user, void* callback);

		static void* operator new(size_t size)
		{
			return _impl::Memory::Allocate(size);
		}

		static void operator delete(void* memory)
		{
			_impl::Memory::Release(memory);
		}

		unsigned char m_requestData[0x22668];
	};

	class Product
	{
	public:
		unsigned char unknown000[0x588];
		bool m_legalAccepted;
		unsigned char unknown589[0x17];
		unsigned __int64 m_entitlements;
		unsigned char unknown5a8[0x8c];
		bool m_hasEntitlements;
	};

	class GlobalInfo
	{
	public:

	};

	// The empty selector handed to the completion-callback factory.
	struct OperationHandler
	{
	};

	enum SessionType
	{
	};

	template <class T>
	class __declspec(align(8)) Optional
	{
	public:
		Optional()
		{
		}

		~Optional()
		{
		}


		T& Value()
		{
			return *reinterpret_cast<T*>(m_storage);
		}

		const T& Value() const
		{
			return *reinterpret_cast<const T*>(m_storage);
		}

		bool operator==(T value) const
		{
			return m_hasValue && Value() == value;
		}

		unsigned char m_storage[sizeof(T)];
		bool m_hasValue;
	};

	class InternalUser
	{
	public:
		unsigned __int64 unknown000;
		unsigned __int64 unknown008;
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_accountId;
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_battleTag;
		_impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_region;
		unsigned char unknown100[0xc78];
		unsigned char m_externalAccountInfo[0x138];
	};

	class SessionAuthResult
	{
	public:
		Optional<SessionType> FUN_1426c0050() const;

		unsigned char m_token[0x800];
		unsigned char m_externalAccountInfo[0x138];
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_accountId;
		_impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_battleTag;
		_impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_region;
	};

	class AccountAuthenticationStatus
	{
	public:
		int m_state;
		unsigned __int64 m_error;
		int m_status;
		int m_code;
		_impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_message;
		_impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_detail;
	};

	class User
	{
	public:
		InternalUser* m_internal;
	};

	class UserHolder
	{
	public:
		User* m_user;
	};

	class UserProvider
	{
	public:
		virtual void unknown000();
		virtual void unknown008();
		virtual void unknown010();
		virtual void* GetPendingError();

		unsigned __int64 unknown008_;
		unsigned __int64 unknown010_;
		UserHolder* m_holder;
		unsigned __int64 unknown020;
		unsigned __int64 m_lastError;
		unsigned char unknown030[0x258];
		AccountAuthenticationStatus m_status;
	};

	class FeatureProvider
	{
	public:
		virtual bool IsEnabled(int feature);
	};

	class FlowBase
	{
	public:
		virtual ~FlowBase();

		unsigned __int64 unknown008;
		unsigned __int64 unknown010;
	};

	class JobSubmitter
	{
	public:
		virtual void Submit(UniquePtr<Job> job);
	};

	class AuthenticationFlow : public FlowBase, public JobSubmitter
	{
	public:
		// src: PDB 1.10.155
		void OnSessionAuthenticated(unsigned __int64 requestId, SessionAuthResult&& result, unsigned __int64 error,
			const HttpResponseInfo& info);
		void FUN_1426c13b0();

		UserProvider* GetUserProvider() const
		{
			return m_userProvider;
		}
		void FUN_1426c1480();

		unsigned char unknown020[0x128];
		UserProvider* m_userProvider;
		unsigned __int64 unknown150;
		FeatureProvider* m_features;
		unsigned char unknown160[0x14];
		float m_retryTime;
		float m_retryInterval;
	};

	typedef void (AuthenticationFlow::*FlowMethod)();
	typedef CallbackBind<Callback<UniquePtr<LegalDocumentList>, HttpResponseInfo>, AuthenticationFlow> LegalCallback;
	typedef CallbackBind<Callback<ResumeToken, HttpResponseInfo>, AuthenticationFlow> ResumeCallback;
}

using namespace bnet;

// The account-name sink told about the signed-in account.
class AccountNameSink;
extern AccountNameSink* DAT_1466a3978;

void FUN_1425fdca0(InternalUser* user, SessionAuthResult* result);
void FUN_1425fb470(AccountNameSink* sink, const char* accountId);
Product* FUN_14264bc40(GlobalInfo* globalInfo);
unsigned int FUN_14264bb30(GlobalInfo* globalInfo);
void FUN_1425ab850(ResumeToken* text, const char* characters, unsigned __int64 length);

inline void AssignShortText(ResumeToken& text, const char* characters, unsigned __int64 length)
{
	text.Reset();
	FUN_1425ab850(&text, characters, length);
}
void FUN_1425ff630(void* destination, const void* source);
void FUN_1426bf970(AccountAuthenticationStatus* status, unsigned __int64 error, const HttpResponseInfo* info);
unsigned int FUN_1425de000();
LegalCallback FUN_1426bd390(AuthenticationFlow* flow, FlowMethod method);
ResumeCallback FUN_1426bd300(AuthenticationFlow* flow, FlowMethod method);
OperationCallback FUN_1426bd2b0(const OperationHandler& handler);
OperationObserver FUN_142607d90(User* user, bool notify, const OperationCallback& callback);
UniquePtr<ListRequiredLegalDocumentsRequest> FUN_1426bcdc0(ListRequiredLegalDocumentsRequest* request);
UniquePtr<BaseHttpRequest> FUN_1425e0700(SessionResumeTokenRequest* request);
// The transport settings passed by value to the transport factory.
// Q14: a pointer-sized struct (not a literal 0) so the argument reuses the zero register.
struct TransportOptions
{
	TransportOptions()
		: m_settings(0)
	{
	}

	void* m_settings;
};

UniquePtr<HttpTransport> FUN_142647d80(UniquePtr<BaseHttpRequest>&& request, TransportOptions options);
UniquePtr<Job> FUN_1425eede0(UniquePtr<HttpTransport>&& transport);

// src: PDB 1.10.155
void AuthenticationFlow::OnSessionAuthenticated(unsigned __int64 requestId, SessionAuthResult&& result,
	unsigned __int64 error, const HttpResponseInfo& info)
{
	GlobalInfo globalInfo;
	OperationHandler handler;
	// Q14: the provider comes from the inline accessor at each use; a cached local changes the checks.
	AccountAuthenticationStatus& status = GetUserProvider()->m_status;
	if (GetUserProvider() && GetUserProvider()->m_holder && GetUserProvider()->m_holder->m_user)
	{
		if (error != 0 && error != 0x5000000000015ui64)
		{
			FUN_1426bf970(&status, error, &info);
			status.m_state = 1;
			if (!m_userProvider->GetPendingError())
				m_userProvider->m_lastError = error;
			m_retryTime += m_retryInterval;
		}
		else
		{
			User* user = m_userProvider->m_holder->m_user;
			InternalUser* internalUser = user->m_internal;
			FUN_1425fdca0(internalUser, &result);
			FUN_1425ff630(internalUser->m_externalAccountInfo, result.m_externalAccountInfo);
			AssignShortText(internalUser->m_accountId, result.m_accountId.c_str(), result.m_accountId.size());
			AssignShortText(internalUser->m_battleTag, result.m_battleTag.c_str(), result.m_battleTag.size());
			internalUser->m_region.Assign(result.m_region.c_str(), result.m_region.size());
			FUN_1425fb470(DAT_1466a3978, internalUser->m_accountId.data());
			FUN_1426bf970(&status, error, &info);
			status.m_state = 0;

			// The session type comes back by value; its slot is shared with the response pointer and
			// the request allocation.
			if ((!m_features->IsEnabled(1) || !FUN_14264bc40(&globalInfo)->m_legalAccepted) &&
				result.FUN_1426c0050() == (SessionType)2)
			{
				Submit(FUN_142647d80(FUN_1426bcdc0(_impl::Memory::New<ListRequiredLegalDocumentsRequest>(user,
					&globalInfo, FUN_14264bb30(&globalInfo), FUN_1425de000(),
					FUN_1426bd390(this, &AuthenticationFlow::FUN_1426c13b0))), TransportOptions()));
			}
			else
			{
				m_retryTime += m_retryInterval;
			}

			Submit(FUN_1425eede0(FUN_142647d80(FUN_1425e0700(_impl::Memory::New<SessionResumeTokenRequest>(
				(void*)&globalInfo, (void*)user, (void*)&FUN_1426bd300(this, &AuthenticationFlow::FUN_1426c1480))), TransportOptions())));

			if (FUN_14264bc40(&globalInfo)->m_hasEntitlements && FUN_14264bc40(&globalInfo)->m_entitlements != 0)
				FUN_142607d90(user, true, FUN_1426bd2b0(handler));
		}
	}
	else
	{
		HttpResponseInfo emptyInfo;
		status.m_error = 0x3000000000008ui64;
		status.m_status = emptyInfo.m_status;
		status.m_code = emptyInfo.m_code;
		status.m_message.Assign(emptyInfo.m_message.m_text);
		status.m_detail.Assign(emptyInfo.m_detail.m_text);
		status.m_state = 1;
	}
}
}   // namespace f4m_1426c0e40
