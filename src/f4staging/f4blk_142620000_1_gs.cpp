// src/f4staging/f4blk_142620000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142621ca0
namespace f4m_142621ca0 {
// bnet request classes; layouts and names from the 1.10.155 PDB. // src: PDB 1.10.155
struct UgcBrowseInfo;
struct GlobalInfo;
struct User;
struct Callback
{
    void* m_vptr;
};

extern const unsigned char DAT_143052b78[];
extern void (*DAT_1465a34c0)(void*);

// The dynamic character buffer of a bnet::_impl::FixedString: three pointers, freed through the allocator hook.
struct CharBuffer
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;

    __int64 capacity() const { return m_capacityEnd - m_begin; }

    ~CharBuffer()
    {
        if (m_begin)
        {
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacityEnd = 0;
        }
    }
};

// bnet::_impl::_detail::FixedString<char, 4000, 1, 0, bnet::_impl::StdAllocator<char> >
struct FixedString4000
{
    CharBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    char* c_str()
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }
};

struct Url
{
    FixedString4000 m_url;
    bool m_queryStarted;
    char m_querySeparator;

    char* c_str() { return m_url.c_str(); }
};

// The HttpRequest base constructor. // src: PDB 1.10.155
struct _FUN_142621a40
{
    void* m_vptr;
    _FUN_142621a40(int server, GlobalInfo& info, char* url, int method, Callback& callback, bool flag);
    ~_FUN_142621a40();
};

struct UgcBrowseRequest : _FUN_142621a40
{
    UgcBrowseRequest(User& user, GlobalInfo& info, char* a3, UgcBrowseInfo& browseInfo, char* a5, Callback& callback);
};

Url FUN_1426b50a0(char* a1, UgcBrowseInfo& a2, char* a3);
void FUN_14267e800(_FUN_142621a40* self);
void FUN_14267e8f0(_FUN_142621a40* self);
void FUN_14267eca0(_FUN_142621a40* self, User& user, bool flag);
void FUN_14267e950(_FUN_142621a40* self);

UgcBrowseRequest::UgcBrowseRequest(User& user, GlobalInfo& info, char* a3, UgcBrowseInfo& browseInfo, char* a5, Callback& callback)
    : _FUN_142621a40(6, info, FUN_1426b50a0(a3, browseInfo, a5).c_str(), 0, callback, 0)
{
    *(void**)this = (void*)DAT_143052b78;
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eca0(this, user, true);
    FUN_14267e950(this);
}
}   // namespace f4m_142621ca0

// @f4 0x142621da0
namespace f4m_142621da0 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

struct SmallString {
    char* heapBegin;
    char* heapCap;
    char* heapEnd;
    size_t length;
    char inlineBuf[4016];

    const char* c_str() const {
        return (heapEnd != heapBegin) ? heapBegin : inlineBuf;
    }

    ~SmallString() {
        if (heapBegin) {
            DAT_1465a34c0(heapBegin);
            heapBegin = 0;
            heapCap = 0;
            heapEnd = 0;
        }
    }
};

}  // namespace bnet

bnet::SmallString FUN_1426b4f20(void* endpoint, void* query, void* filter, void* paging);
void FUN_14267e800(void* self);
void FUN_14267e8f0(void* self);
void FUN_14267eca0(void* self, void* bodyData, bool owned);
void FUN_14267e950(void* self);

namespace FUN_142621a40 {
class HttpRequestBase {
public:
    HttpRequestBase(int requestType, void* clientContext, const char* url, uint32_t timeoutMs, void* responseCallback, bool useCache);
    virtual ~HttpRequestBase();
};
}  // namespace FUN_142621a40

namespace bnet {

// src: RTTI (??_7UgcBrowseRequest@bnet@@6B@)
class UgcBrowseRequest : public f4m_142621da0::FUN_142621a40::HttpRequestBase {
public:
    UgcBrowseRequest(
        void* bodyData,
        void* clientContext,
        void* endpoint,
        void* query,
        void* filter,
        void* paging,
        void* responseCallback);
};

UgcBrowseRequest::UgcBrowseRequest(
    void* bodyData,
    void* clientContext,
    void* endpoint,
    void* query,
    void* filter,
    void* paging,
    void* responseCallback)
    : f4m_142621da0::FUN_142621a40::HttpRequestBase(6, clientContext, FUN_1426b4f20(endpoint, query, filter, paging).c_str(), 0, responseCallback, false) {
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eca0(this, bodyData, true);
    FUN_14267e950(this);
}

}  // namespace bnet
}   // namespace f4m_142621da0
