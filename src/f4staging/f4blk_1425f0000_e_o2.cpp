// src/f4staging/f4blk_1425f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <vector>

// @f4 0x1425fe080
namespace f4m_1425fe080 {
// vftable of bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>.  src: RTTI
extern const void* const DAT_14304e2d8[];

struct PendingResult1425fe080 {
    void Reset()
    {
        result = NULL;
        id = -1;
    }

    void* result;  // 00
    int64_t id;    // 08
};

struct Request1425fe080 {
    char data[0xa28];
};
// The request's constructor.
void FUN_1425fea60(Request1425fe080* request);

// Stand-in for bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>.
struct AuthCallback1425fe080 {
    const void* const* vftable;  // 000
    void* context;               // 008
    bool enabled;                // 010
    char pad011[7];
    Request1425fe080 request;    // 018
    PendingResult1425fe080 pending;  // A40
    char padA50[8];
    void* bufferA58;             // A58
    bool flagA60;                // A60
    char padA61[0x207];
    void* bufferC68;             // C68
    bool flagC70;                // C70

    AuthCallback1425fe080* FUN_1425fe080(const AuthCallback1425fe080& other);
};

// Constructor from another callback's target (context and enabled flag); the request and results start empty.
AuthCallback1425fe080* AuthCallback1425fe080::FUN_1425fe080(const AuthCallback1425fe080& other)
{
    vftable = DAT_14304e2d8;
    context = other.context;
    enabled = other.enabled;
    FUN_1425fea60(&request);
    pending.Reset();
    bufferA58 = NULL;
    flagA60 = false;
    bufferC68 = NULL;
    flagC70 = false;
    return this;
}
}   // namespace f4m_1425fe080

// @f4 0x1425fe0f0
namespace f4m_1425fe0f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xa27];
    void* ma40; // +0xa40
    __int64 ma48; // +0xa48
    uint8_t pada50[0x8];
    void* ma58; // +0xa58
    unsigned char ma60; // +0xa60
    uint8_t pada61[0x207];
    void* mc68; // +0xc68
    unsigned char mc70; // +0xc70
};

extern unsigned char DAT_14304e2d8[];
void FUN_1425fea60(void*);

void* FUN_1425fe0f0(Object* apArg1)
{
    apArg1->m8 = -1;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_14304e2d8;
    FUN_1425fea60(&apArg1->m18);
    apArg1->ma40 = 0;
    (&apArg1->ma48)[0] = -1;
    apArg1->ma58 = 0;
    apArg1->ma60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc70 = 0;
    return apArg1;
}
}   // namespace f4m_1425fe0f0

// @f4 0x1425fe370
namespace f4m_1425fe370 {
extern "C" void FUN_1425fdff0(void* self);
extern "C" void* DAT_14304e310;

struct CallbackWrapper_1425fe370 {
    uint64_t unk00;
    uint8_t unk08[0xe68];
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
};

extern "C" CallbackWrapper_1425fe370* FUN_1425fe370(CallbackWrapper_1425fe370* self, CallbackWrapper_1425fe370* other)
{
    FUN_1425fdff0(self);
    *(void**)self = &DAT_14304e310;
    self->unkE70 = other->unkE70;
    self->unkE78 = other->unkE78;
    self->unkE80 = other->unkE80;
    return self;
}
}   // namespace f4m_1425fe370

// @f4 0x1425fe3d0
namespace f4m_1425fe3d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xa27];
    void* ma40; // +0xa40
    __int64 ma48; // +0xa48
    uint8_t pada50[0x8];
    void* ma58; // +0xa58
    unsigned char ma60; // +0xa60
    uint8_t pada61[0x207];
    void* mc68; // +0xc68
    unsigned char mc70; // +0xc70
    uint8_t padc71[0x1ff];
    void* me70; // +0xe70
    void* me78; // +0xe78
    void* me80; // +0xe80
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char DAT_14304e2d8[];
extern unsigned char DAT_14304e310[];
void FUN_1425fea60(void*, void*);

void* FUN_1425fe3d0(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = -1;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_14304e2d8;
    FUN_1425fea60(&apArg1->m18, apArg2);
    apArg1->ma40 = 0;
    (&apArg1->ma48)[0] = -1;
    apArg1->ma58 = 0;
    apArg1->ma60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc70 = 0;
    apArg1->m0 = DAT_14304e310;
    apArg1->me70 = apArg2->m0;
    apArg1->me78 = apArg2->m8;
    apArg1->me80 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1425fe3d0

// @f4 0x1425fe470
namespace f4m_1425fe470 {
struct AuthenticationFlow;

struct CallbackHeader
{
    const void* vtable;
    int64_t requestId;
    bool cancelled;
};

struct ResponseState
{
    uint8_t storage[0xa28];
};

template <size_t Capacity>
struct InlineText
{
    uint64_t length;
    char text[Capacity];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct ResponseMetadata
{
    uint64_t completionTime;
    int64_t responseId;
    uint64_t responseFlags;

    void Reset()
    {
        memset(&completionTime, 0, sizeof(completionTime));
        responseId = -1;
    }
};

struct CallbackMethod
{
    void* function;
    intptr_t thisAdjustment;
};

struct AuthenticationCallback
{
    CallbackHeader header;
    ResponseState response;
    ResponseMetadata metadata;
    InlineText<0x208> responseText;
    InlineText<0x200> diagnosticText;
    AuthenticationFlow* receiver;
    CallbackMethod method;
};

extern const void* DAT_14304e2d8[];
extern const void* DAT_14304e310[];
void FUN_1425fea60(ResponseState* response);

AuthenticationCallback* FUN_1425fe470(AuthenticationCallback* callback, const AuthenticationCallback& source)
{
    callback->header.vtable = DAT_14304e2d8;
    callback->header.requestId = source.header.requestId;
    callback->header.cancelled = source.header.cancelled;
    FUN_1425fea60(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->header.vtable = DAT_14304e310;
    callback->receiver = source.receiver;
    callback->method = source.method;
    return callback;
}
}   // namespace f4m_1425fe470

// @f4 0x1425fe520
namespace f4m_1425fe520 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, int Capacity, int Grow, int Terminate, class Allocator>
class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[Capacity];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
    void copyFrom(const FixedString& other) { Append(other.data(), other.size()); }
private:
    void Append(const C*, size_t);
};
} } }

class InlineStringValue32 : public bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> > {
public:
    InlineStringValue32(const InlineStringValue32& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue32::InlineStringValue32(const InlineStringValue32& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    copyFrom(other);
}
}   // namespace f4m_1425fe520

// @f4 0x1425fe580
namespace f4m_1425fe580 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString40 {
    StringHeapStorage heap;
    size_t length;
    char local[40];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_1425ab850(const char*, size_t);
    InlineString40(const InlineString40& other);
};

// src: reasoned from inline character capacity and string append
InlineString40::InlineString40(const InlineString40& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_1425ab850(other.data(), other.size());
}
}   // namespace f4m_1425fe580

// @f4 0x1425fe5e0
namespace f4m_1425fe5e0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString2000 {
    StringHeapStorage heap;
    size_t length;
    char local[2000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_1425ffab0(const char*, size_t);
    InlineString2000(const InlineString2000& other);
};

// src: reasoned from inline character capacity and string append
InlineString2000::InlineString2000(const InlineString2000& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_1425ffab0(other.data(), other.size());
}
}   // namespace f4m_1425fe5e0

// @f4 0x1425fe640
namespace f4m_1425fe640 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, int Capacity, int Grow, int Terminate, class Allocator>
class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[Capacity];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
    void copyFrom(const FixedString& other) { Append(other.data(), other.size()); }
private:
    void Append(const C*, size_t);
};
} } }

class InlineStringViewCopy32 : public bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> > {
public:
    InlineStringViewCopy32(const InlineStringViewCopy32& other);
};

// src: reasoned from inline character capacity and string append
InlineStringViewCopy32::InlineStringViewCopy32(const InlineStringViewCopy32& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    copyFrom(other);
}
}   // namespace f4m_1425fe640

// @f4 0x1425fe6a0
namespace f4m_1425fe6a0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineStringValue40 {
    StringHeapStorage heap;
    size_t length;
    char local[40];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_1425ab850(const char*, size_t);
    InlineStringValue40(const InlineStringValue40& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue40::InlineStringValue40(const InlineStringValue40& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_1425ab850(other.data(), other.size());
}
}   // namespace f4m_1425fe6a0

// @f4 0x1425fe700
namespace f4m_1425fe700 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineStringValue2000 {
    StringHeapStorage heap;
    size_t length;
    char local[2000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_1425ffab0(const char*, size_t);
    InlineStringValue2000(const InlineStringValue2000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2000::InlineStringValue2000(const InlineStringValue2000& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_1425ffab0(other.data(), other.size());
}
}   // namespace f4m_1425fe700

// @f4 0x1425fe820
namespace f4m_1425fe820 {
// bnet::ResumeFlow constructor (class and vtable names from RTTI): a Sequence<NonThreadSafe, ErrorPropagation> job
// with a second polymorphic base at +0x120, a cloned callback, a copied 8-byte value and an atomic flag.

// vtables  src: RTTI
extern const void* const DAT_14304dbf8[];   // Sequence<NonThreadSafe, ErrorPropagation>, Job part
extern const void* const DAT_14304dc48[];   // Sequence<NonThreadSafe, ErrorPropagation>, IJobCollection part
extern const void* const DAT_14304e258[];   // ResumeFlow, Job part
extern const void* const DAT_14304e2a8[];   // ResumeFlow, IJobCollection part
extern const void* const DAT_14304e2b8[];   // ResumeFlow, base at +0x120

void FUN_1425fbc10(void* job);
void FUN_1425fbc90(void* base);
void FUN_142600390(void* flow, void* context);

// The job collection the sequence builds on (constructed out of line).
struct ResumeFlowJobBase
{
    ResumeFlowJobBase() { FUN_1425fbc10(this); }
    ~ResumeFlowJobBase();

    const void* const* vftableJob;             // 00
    char m_unk08[0x10];
    const void* const* vftableJobCollection;   // 18
    char m_unk20[0x100];
};

// bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>
struct ResumeFlowSequence : ResumeFlowJobBase
{
    ResumeFlowSequence()
    {
        vftableJob = DAT_14304dbf8;
        vftableJobCollection = DAT_14304dc48;
    }
};

// The second base at +0x120 (constructed out of line).
struct ResumeFlowSecondBase
{
    ResumeFlowSecondBase() { FUN_1425fbc90(this); }
    ~ResumeFlowSecondBase();

    const void* const* vftable;   // 00
    void* owner;                  // 08
    char m_unk10[0x18];
};

struct ResumeFlowCallback
{
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void CloneInto(ResumeFlowCallback** apDest) const;   // slot 4

    void* owner;   // 08
};

// Holds a clone of the callback it is built from.
struct ResumeFlowCallbackHolder
{
    ResumeFlowCallbackHolder(const ResumeFlowCallback& aCallback) { aCallback.CloneInto(&pCallback); }
    ~ResumeFlowCallbackHolder();

    ResumeFlowCallback* pCallback;   // 00
    void* pStorage;                  // 08
};

// bnet::ResumeFlow
struct ResumeFlow : ResumeFlowSequence, ResumeFlowSecondBase
{
    // Installs ResumeFlow's vtables once its bases are built; returns the callback to clone.
    const ResumeFlowCallback& InstallVtables(const ResumeFlowCallback& aCallback)
    {
        vftableJob = DAT_14304e258;
        vftableJobCollection = DAT_14304e2a8;
        vftable = DAT_14304e2b8;
        return aCallback;
    }

    ResumeFlow(void* apContext, const unsigned __int64& aValue, const ResumeFlowCallback& aCallback);

    ResumeFlowCallbackHolder callback;   // 148
    unsigned __int64 value;              // 158
    unsigned __int64 pending;            // 160
    volatile long state;                 // 168
};

ResumeFlow::ResumeFlow(void* apContext, const unsigned __int64& aValue, const ResumeFlowCallback& aCallback)
    : callback(InstallVtables(aCallback)), value(aValue), pending(0)
{
    _InterlockedExchange(&state, 0);
    void* pOwner = owner;
    callback.pCallback->owner = pOwner;
    FUN_142600390(this, apContext);
}
}   // namespace f4m_1425fe820

// @f4 0x1425fe900
namespace f4m_1425fe900 {
class StringBuffer
{
public:
    StringBuffer(const StringBuffer& other);
    ~StringBuffer();

private:
    char storage[0x800];
};

namespace bnet
{
namespace FUN_1425febf0
{
class SessionExternalAccountInfo
{
public:
    SessionExternalAccountInfo(const SessionExternalAccountInfo& other);
    ~SessionExternalAccountInfo();

private:
    char storage[0x130];
};
}

using FUN_1425febf0::SessionExternalAccountInfo;

namespace _impl
{
template <class Char>
class StdAllocator : public std::allocator<Char>
{
public:
    template <class Other>
    struct rebind { typedef StdAllocator<Other> other; };

    Char* allocate(size_t count);
    void deallocate(Char* data, size_t count);
};

namespace _detail
{
template <class Char, int Capacity, bool Fixed, bool Grow, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& other) : length(0)
    {
        buffer[0] = '\0';
        overflow.clear();
        Copy(other);
    }

private:
    const char* Data() const
    {
        return overflow.capacity() ? overflow.data() : buffer;
    }

    void Copy(const FixedString& other)
    {
        FUN_1425ab850(other.Data(), other.length);
    }

    void FUN_1425ab850(const char* data, uint64_t size);
    void Append(const char* data, uint64_t size);

    std::vector<Char, Allocator> overflow;
    uint64_t length;
    Char buffer[Capacity];
};

template <>
inline void FixedString<char, 64, true, true, StdAllocator<char> >::Copy(
    const FixedString& other)
{
    const uint64_t size = other.length;
    Append(other.Data(), size);
}

typedef FixedString<char, 40, true, true, StdAllocator<char> > SmallString;
typedef FixedString<char, 64, true, true, StdAllocator<char> > AccountString;
}
}

struct OptionalAccountValue
{
    unsigned int value;
    bool present;

    OptionalAccountValue(const OptionalAccountValue& other) : present(other.present)
    {
        if (other.present)
            value = other.value;
    }
    ~OptionalAccountValue();
};

class SessionAuthResult
{
public:
    SessionAuthResult(const SessionAuthResult& other);

private:
    StringBuffer response;
    SessionExternalAccountInfo externalAccount;
    OptionalAccountValue accountValue;
    _impl::_detail::SmallString accountName;
    _impl::_detail::SmallString accountRegion;
    _impl::_detail::AccountString accountToken;
};

// src: reasoned from the session account record and string copies
SessionAuthResult::SessionAuthResult(const SessionAuthResult& other)
    : response(other.response), externalAccount(other.externalAccount),
      accountValue(other.accountValue), accountName(other.accountName),
      accountRegion(other.accountRegion), accountToken(other.accountToken)
{
}
}
}   // namespace f4m_1425fe900

// @f4 0x1425fea60
namespace f4m_1425fea60 {
// bnet::SessionAuthResult  // src: PDB 1.10.155
struct SessionAuthResult
{
    volatile __int64 m_status;
    volatile __int64 m_statusEnd;
    volatile __int64 m_code;
    volatile __int64 m_codeEnd;
    volatile char m_hasError;
    volatile char m_gap0[0x7f0 - 0x21];

    volatile __int64 m_account0;
    volatile __int64 m_account1;
    volatile __int64 m_account2;
    volatile __int64 m_account3;
    volatile __int64 m_account4;
    volatile __int64 m_account5;
    volatile char m_accountValid;
    volatile char m_gap1[0x860 - 0x821];

    volatile __int64 m_persona0;
    volatile __int64 m_persona1;
    volatile __int64 m_persona2;
    volatile __int64 m_persona3;
    volatile char m_personaValid;
    volatile char m_gap2[0x8a0 - 0x881];

    volatile __int64 m_session0;
    volatile __int64 m_session1;
    volatile __int64 m_session2;
    volatile __int64 m_session3;
    volatile char m_sessionValid;
    volatile char m_gap3[0x8e8 - 0x8c1];

    volatile __int64 m_token0;
    volatile __int64 m_token1;
    volatile __int64 m_token2;
    volatile __int64 m_token3;
    volatile char m_tokenValid;
    volatile char m_gap4[0x934 - 0x909];

    volatile char m_resumeValid;
    volatile char m_gap5[3];
    volatile __int64 m_resume0;
    volatile __int64 m_resume1;
    volatile __int64 m_resume2;
    volatile __int64 m_resume3;
    volatile char m_resumeEnd;
    volatile char m_gap6[0x980 - 0x959];

    volatile __int64 m_result0;
    volatile __int64 m_result1;
    volatile __int64 m_result2;
    volatile __int64 m_result3;
    volatile char m_resultValid;
    volatile char m_gap7[0x9c8 - 0x9a1];

    volatile __int64 m_detail0;
    volatile __int64 m_detail1;
    volatile __int64 m_detail2;
    volatile __int64 m_detail3;
    volatile char m_detailValid;

    SessionAuthResult* FUN_1425fea60();
};

SessionAuthResult* SessionAuthResult::FUN_1425fea60()
{
    m_status = 0;
    m_statusEnd = 0;
    m_code = 0;
    m_codeEnd = 0;
    m_hasError = 0;
    m_statusEnd = m_status;

    m_account0 = 0;
    m_account1 = 0;
    m_account2 = 0;
    m_account3 = 0;
    m_account4 = 0;
    m_account5 = 0;
    m_accountValid = 0;
    m_account3 = m_account2;

    m_persona0 = 0;
    m_persona1 = 0;
    m_persona2 = 0;
    m_persona3 = 0;
    m_personaValid = 0;
    m_persona1 = m_persona0;

    m_session0 = 0;
    m_session1 = 0;
    m_session2 = 0;
    m_session3 = 0;
    m_sessionValid = 0;
    m_session1 = m_session0;

    m_token0 = 0;
    m_token1 = 0;
    m_token2 = 0;
    m_token3 = 0;
    m_tokenValid = 0;
    m_token1 = m_token0;

    m_resumeValid = 0;
    m_resume0 = 0;
    m_resume1 = 0;
    m_resume2 = 0;
    m_resume3 = 0;
    m_resumeEnd = 0;
    m_resume1 = m_resume0;

    m_result0 = 0;
    m_result1 = 0;
    m_result2 = 0;
    m_result3 = 0;
    m_resultValid = 0;
    m_result1 = m_result0;

    m_detail0 = 0;
    m_detail1 = 0;
    m_detail2 = 0;
    m_detail3 = 0;
    m_detailValid = 0;
    m_detail1 = m_detail0;

    return this;
}
}   // namespace f4m_1425fea60

// @f4 0x1425febf0
namespace f4m_1425febf0 {
void FUN_142594c00(void* self, const char* data, unsigned __int64 length);
void FUN_1425bf7b0(void* self, const char* data, unsigned __int64 length);
void FUN_1425ab850(void* self, const char* data, unsigned __int64 length);

template <int K>
struct Callee;

template <>
struct Callee<0>
{
	static void call(void* self, const char* data, unsigned __int64 length) { FUN_142594c00(self, data, length); }
};

template <>
struct Callee<1>
{
	static void call(void* self, const char* data, unsigned __int64 length) { FUN_1425bf7b0(self, data, length); }
};

template <>
struct Callee<2>
{
	static void call(void* self, const char* data, unsigned __int64 length) { FUN_1425ab850(self, data, length); }
};

// The heap block of a string, freed when copying the text fails.
struct HeapBlock
{
	char* volatile data;
	char* volatile end;
	char* cap;

	HeapBlock() { data = 0; end = 0; cap = 0; }
	~HeapBlock();
};

template <int N, int K>
struct FS
{
	HeapBlock heap;
	unsigned __int64 len;
	char bytes[N];

	~FS();
	FS(const FS& other) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, other.len);
	}
	FS(const FS& other, bool) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		unsigned __int64 n = other.len;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, n);
	}
};

namespace bnet {

class SessionExternalAccountInfo
{
public:
	FS<64, 0> a;
	FS<32, 1> b;
	FS<40, 2> c;
	FS<40, 2> d;

	SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int unused = 0);
};

// src: PC_PDB_2019 0x1425febf0
SessionExternalAccountInfo::SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int)
	: a(other.a), b(other.b), c(other.c), d(other.d, false)
{
}

} // namespace bnet
}   // namespace f4m_1425febf0

// @f4 0x1425fed30
namespace f4m_1425fed30 {
struct CharVector {
    char* first;
    char* last;
    char* end;

    CharVector() : first(0), last(0), end(0) {}
    ~CharVector();

    void Clear() { last = first; }
};

class FixedString {
public:
    FixedString(const FixedString& source);

private:
    const char* CStr() const {
        return heap.end != heap.first ? heap.first : inlineBuffer;
    }

    void FUN_1425ffab0(const char* text, size_t size);

    CharVector heap;
    size_t length;
    char inlineBuffer[2000];
};

inline FixedString::FixedString(const FixedString& source) : heap(), length(0)
{
    inlineBuffer[0] = 0;
    heap.Clear();
    FUN_1425ffab0(source.CStr(), source.length);
}

class StringBuffer {
public:
    StringBuffer(const StringBuffer& source);

private:
    FixedString text;
    size_t readPosition;
    size_t writePosition;
};

// src: reasoned name (string buffer copy constructor)
StringBuffer::StringBuffer(const StringBuffer& source)
    : text(source.text), readPosition(source.readPosition), writePosition(source.writePosition)
{
}
}   // namespace f4m_1425fed30

// @f4 0x1425fedb0
namespace f4m_1425fedb0 {
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void FUN_1425ff040();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.FUN_1425ff040(); }
    Result m_result;
};

}

void FUN_1425fedb0(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_1425fedb0

// @f4 0x1425fedf0
namespace f4m_1425fedf0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425fedf0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425fedf0

// @f4 0x1425fee00
namespace f4m_1425fee00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425fee00(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425fee00

// @f4 0x1425fee10
namespace f4m_1425fee10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void FUN_1425ff040();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.FUN_1425ff040(); }
    Result m_result;
};

}

void FUN_1425fee10(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_1425fee10

// @f4 0x1425fee50
namespace f4m_1425fee50 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425fee50(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425fee50

// @f4 0x1425fee60
namespace f4m_1425fee60 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425fee60(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425fee60

// @f4 0x1425fee70
namespace f4m_1425fee70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425fee70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425fee70

// @f4 0x1425feeb0
namespace f4m_1425feeb0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425feeb0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425feeb0

// @f4 0x1425feef0
namespace f4m_1425feef0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425feef0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425feef0

// @f4 0x1425fef30
namespace f4m_1425fef30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425fef30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425fef30

// @f4 0x1425fef70
namespace f4m_1425fef70 {
extern void FUN_1425fc630(void*);
extern void FUN_1425fc150(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425fc150);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_FUN_1425ec3a0 { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { FUN_1425fc630(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class FUN_1425fef70 : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~FUN_1425fef70(); };
// src: RTTI ResumeFlow destructor and its Job, IJobCollection and operation vtables, 0x1425fef70
FUN_1425fef70::~FUN_1425fef70(){FUN_1425fc630(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_1425fef70
