// src/f4staging/f4blk_1426b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x1426bb1d0
namespace f4m_1426bb1d0 {
struct Delegate { void* pValue; void* pCallback; };
struct Event { int iCode; Delegate kDelegate; };
class EventSink { public: virtual void Process(Delegate* apDelegate); };
struct ManagerBase { char unk00[0x10]; EventSink kSink; };
struct Source { char unk00[0x120]; char kField[1]; };
extern ManagerBase* DAT_1466a3978;
Source* FUN_1426baf50(void* a, void* b) throw();
Delegate* FUN_1425aed20(Delegate* apDelegate, void* aValue) throw();
void FUN_1425ada70(void* a, void* b) throw();
// src: PC_PDB_2019 0x1426bb1d0
void* FUN_1426bb1d0(void* a, void* b, void* c)
{
    Event e;
    e.iCode = 0;
    Source* p = FUN_1426baf50(a, c);
    ManagerBase* m = DAT_1466a3978;
    Delegate* d = FUN_1425aed20(&e.kDelegate, p);
    m->kSink.Process(d);
    FUN_1425ada70(b, p ? (void*)p->kField : 0);
    return b;
}
}   // namespace f4m_1426bb1d0

// @f4 0x1426bb260
namespace f4m_1426bb260 {
class CallbackBind_1426bb260;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590fb0
{
public:
    ~FUN_142590fb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bb260Ptr
{
public:
    ~CallbackBind_1426bb260Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bb260* m_ptr;
    void (*m_deleter)(CallbackBind_1426bb260*);
};

CallbackBind_1426bb260Ptr FUN_1426ba650(CallbackBind_1426bb260& source);
FUN_142590fb0 FUN_1426ba9f0(CallbackBind_1426bb260Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426bb260.
class CallbackBind_1426bb260
{
public:
    virtual FUN_142590fb0 MakePtr();
};

// src: PDB 1.10.155 0x1426bb260
FUN_142590fb0 CallbackBind_1426bb260::MakePtr()
{
    return FUN_1426ba9f0(FUN_1426ba650(*this));
}
}   // namespace f4m_1426bb260

// @f4 0x1426bb2c0
namespace f4m_1426bb2c0 {
extern const unsigned __int64 DAT_143049710;

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
// The callback passes the error on as a 64-bit value.  // src: PDB 1.10.155
enum BNetError : __int64;

struct HttpResponseInfo
{
    int m_status;
    int m_code;
    char m_serverMessage[544];
    char m_additionalInformation[544];
};

template<class T> class UniquePtr
{
public:
    UniquePtr(UniquePtr&& kOther) : pObject(kOther.pObject), pDeleter(kOther.pDeleter)
    {
        kOther.pObject = 0;
        kOther.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* operator->() const { return pObject; }

    T* pObject;
    void (*pDeleter)(T*);
};

// Slots from the callback base vtable (slot 1 is the call entry point).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call();
};

template<class Result, class Info> class Callback : public BaseCallback
{
public:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    BNetError m_error;
    Info m_status;
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator
{
};

struct IPool;
struct SharedMutex;

struct PooledBuffer
{
    IPool* m_pool;
    unsigned char* m_buffer;
    unsigned __int64 m_size;
    unsigned __int64 m_allocatedSize;
    bool m_usingPool;

    void FUN_1426daa50(unsigned __int64 uiNewSize);
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString
{
public:
    std::vector<Char> m_dynamicBuffer;
    unsigned __int64 m_length;
    Char m_buffer[Capacity];
};
}

template<unsigned Capacity, bool Overflow, bool Terminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Overflow, Terminate, Allocator>
{
};
}

class IDownloader;

struct FileChunk
{
    IDownloader* m_fileDownloader;
    _impl::SharedMutex* m_fileDownloaderMutex;
    unsigned char* m_buffer;
    unsigned __int64 m_bytesRead;
    unsigned __int64 m_bytesToRead;
    bool m_chunkRequested;

    bool IsDownloadCompleted() const
    {
        if (m_bytesToRead == DAT_143049710)
            return m_bytesRead == 0;
        return m_bytesToRead == 0;
    }

    BNetError FUN_1425de0f0(unsigned char* pucBuffer, unsigned __int64 uiSize);
};

struct LegalDocumentContent
{
    _impl::PooledBuffer m_buffer;
};

// src: PDB 1.10.155 bnet::Network: the callback queue is at 0x3b0.
class Network
{
public:
    char m_unknown000[0x3b0];
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
};

// src: PDB 1.10.155 bnet::Network instance
extern Network* DAT_1466a3978;

// src: PDB 1.10.155
class LegalDocument
{
    int m_id;
    _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_url;
    _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_type;
    _impl::FixedString<40, 1, 1, _impl::StdAllocator<char> > m_name;
    UniquePtr<LegalDocumentContent> m_docContent;
    bool m_contentDownloaded;
    UniquePtr<Callback<bnet_std::void_t, HttpResponseInfo> > m_contentDownloadCB;
    unsigned __int64 m_totalBytesDownloaded;

public:
    void OnChunkDownloaded(unsigned __int64 uiOperationId, UniquePtr<FileChunk>&& chunk, BNetError error,
        HttpResponseInfo& responseInfo);
};

// src: PDB 1.10.155 0x1426bb2c0 bnet::LegalDocument::OnChunkDownloaded
void LegalDocument::OnChunkDownloaded(unsigned __int64 uiOperationId, UniquePtr<FileChunk>&& chunk,
    BNetError error, HttpResponseInfo& responseInfo)
{
    if (error == BNetError(0))
    {
        m_totalBytesDownloaded += chunk.pObject->m_bytesRead;
        if (chunk->IsDownloadCompleted())
        {
            m_docContent->m_buffer.m_buffer[m_totalBytesDownloaded] = 0;
            m_contentDownloaded = true;
            {
                UniquePtr<BaseCallback> pPosted(
                    reinterpret_cast<UniquePtr<BaseCallback>&&>(m_contentDownloadCB));
                // Q14: the queue address goes through a temporary so the null test is on the address itself.
                struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &DAT_1466a3978->callbacks };
                if (q.p)
                    q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
                else
                    pPosted->Call();
            }
        }
        else
        {
            m_docContent->m_buffer.FUN_1426daa50(m_totalBytesDownloaded + 51201);
            chunk->FUN_1425de0f0(m_docContent->m_buffer.m_buffer + m_totalBytesDownloaded, 51200);
        }
    }
    else
    {
        m_contentDownloadCB->m_error = error;
        {
            UniquePtr<BaseCallback> pPosted(
                reinterpret_cast<UniquePtr<BaseCallback>&&>(m_contentDownloadCB));
            // Q14: the queue address goes through a temporary so the null test is on the address itself.
            struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &DAT_1466a3978->callbacks };
            if (q.p)
                q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
    }
}
}
}   // namespace f4m_1426bb2c0

// @f4 0x1426bb430
namespace f4m_1426bb430 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bb430(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bb430

// @f4 0x1426bb620
namespace f4m_1426bb620 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426bb620;
void FUN_14260e0f0(SmallVec_1426bb620* self, size_t cap);
void FUN_142610640(SmallVec_1426bb620* self, const char* const* val);

struct SmallVec_1426bb620 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_1426bb620 {
    uint8_t unk00[0x18];
    ~CbSlot_1426bb620();
};

struct CbBase_1426bb620 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426bb620 Clone() const;
};

struct Member215d8_1426bb620;
void FUN_142674c80(Member215d8_1426bb620* self);
struct Member215d8_1426bb620 {
    uint8_t unk00[0x1070];
    Member215d8_1426bb620() { FUN_142674c80(this); }
    ~Member215d8_1426bb620();
};

struct HttpRequestBase_1426bb620;
void FUN_14267e320(HttpRequestBase_1426bb620* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426bb620 {
    virtual ~HttpRequestBase_1426bb620();
    uint8_t unk08[0x1158];
    SmallVec_1426bb620 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426bb620(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426bbfe0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class LegalDocument;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426bb620 {
public:
    Member215d8_1426bb620 m_215d8;
    CbSlot_1426bb620 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426bb620& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426bb620& cb, bool a7)
    : HttpRequestBase_1426bb620(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426bbfe0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426bb620

// @f4 0x1426bbe20
namespace f4m_1426bbe20 {
extern "C" {
    extern void* DAT_14306f658;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426bbe20 {
    ~Member_1426bbe20() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426bbe20 {
    void* vftable;
    ~Base_1426bbe20() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426bbe20 : public Base_1426bbe20 {
    char unk08[0x215d0];
    Member_1426bbe20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426bbe20();
};

// src: PDB 1.10.155
HttpRequest_1426bbe20::~HttpRequest_1426bbe20() {
    vftable = &DAT_14306f658;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426bbe20

// @f4 0x1426bbe80
namespace f4m_1426bbe80 {
extern "C" {
    extern void* DAT_14306f658;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426bbe80 {
    ~Member_1426bbe80() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426bbe80 {
    void* vftable;
    ~Base_1426bbe80() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426bbe80 : public Base_1426bbe80 {
    char unk08[0x215d0];
    Member_1426bbe80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426bbe80();
};

// src: PDB 1.10.155
HttpRequest_1426bbe80::~HttpRequest_1426bbe80() {
    vftable = &DAT_14306f658;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426bbe80

// @f4 0x1426bbee0
namespace f4m_1426bbee0 {
extern "C" {
    extern void* DAT_14306f658;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426bbee0 {
    ~Member_1426bbee0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426bbee0 {
    void* vftable;
    ~Base_1426bbee0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426bbee0 : public Base_1426bbee0 {
    char unk08[0x215d0];
    Member_1426bbee0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426bbee0() {
        vftable = &DAT_14306f658;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426bbee0(HttpRequest_1426bbee0* p, unsigned int flags) {
    p->~HttpRequest_1426bbee0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426bbee0

// @f4 0x1426bbf60
namespace f4m_1426bbf60 {
extern "C" {
    extern void* DAT_14306f658;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426bbf60 {
    ~Member_1426bbf60() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426bbf60 {
    void* vftable;
    ~Base_1426bbf60() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426bbf60 : public Base_1426bbf60 {
    char unk08[0x215d0];
    Member_1426bbf60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426bbf60() {
        vftable = &DAT_14306f658;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426bbf60(HttpRequest_1426bbf60* p, unsigned int flags) {
    p->~HttpRequest_1426bbf60();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426bbf60
