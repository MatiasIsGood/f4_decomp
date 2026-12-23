// src/f4staging/f4blk_1426b0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426bb4b0
namespace f4m_1426bb4b0 {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc DAT_1465a34c0;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) DAT_1465a34c0(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void FUN_1426104d0(ElementStack* pStack, Element* pElement);
void FUN_14260cf40(TextBuffer* pBuffer, const char* pText);
unsigned __int64 FUN_14259b740(const char* pText);
void FUN_1426287e0(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void FUN_1426bb4b0(const char* pName, const StringRef& kValue);
};

void ElementWriter::FUN_1426bb4b0(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        FUN_1426104d0(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    FUN_14260cf40(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    FUN_1426287e0(&pTop->kValue, pText, FUN_14259b740(pText) + 1);
}
}   // namespace f4m_1426bb4b0

// @f4 0x1426bb720
namespace f4m_1426bb720 {
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_1438bbf98;

namespace bnet {

struct Buf_FUN_1426ba130
{
    Buf_FUN_1426ba130(void* a, void* g, void* p4, int p3);
    ~Buf_FUN_1426ba130() throw()
    {
        if (p) {
            DAT_1465a34c0(p);
            p = 0;
            q = 0;
            r = 0;
        }
    }
    const char* Text() const
    {
        const char* t = (const char*)p;
        if (r == t)
            t = inlineStorage;
        return t;
    }
    void* p;
    void* q;
    void* r;
    void* pad18;
    char inlineStorage[0xfb0];
};

struct HttpRequestBase_FUN_1426bb620
{
    HttpRequestBase_FUN_1426bb620(int kind, void* a, const char* b, int flag, void* extra, bool c);
    virtual void v0();
    virtual ~HttpRequestBase_FUN_1426bb620();
    char pad[0x215d8 - 8];
};

void FUN_14267e850(void* r);
void FUN_14267e8f0(void* r);

// src: PC_PDB_2019 (vtable ??_7ListRequiredLegalDocumentsRequest@bnet@@6B@)
struct ListRequiredLegalDocumentsRequest : HttpRequestBase_FUN_1426bb620
{
    ListRequiredLegalDocumentsRequest(void* a, int p3, void* p4, void* extra);
    virtual void v0();
};

ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(void* a, int p3, void* p4, void* extra)
    : HttpRequestBase_FUN_1426bb620(1, a, Buf_FUN_1426ba130(a, DAT_1438bbf98, p4, p3).Text(), 0, extra, false)
{
    FUN_14267e850(this);
    FUN_14267e8f0(this);
}

}
}   // namespace f4m_1426bb720

// @f4 0x1426bb800
namespace f4m_1426bb800 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* DAT_1438bbf98;
RequestString FUN_1426ba370(const char*, unsigned, unsigned, const char*, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void FUN_1426bb4b0(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, FUN_1426ba370(DAT_1438bbf98, platform, code, text, selector).Data(), 0, callback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
}
}
}   // namespace f4m_1426bb800

// @f4 0x1426bb900
namespace f4m_1426bb900 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* DAT_1438bbf98;
RequestString FUN_1426ba250(const void*, const char*, unsigned, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void FUN_1426bb4b0(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, FUN_1426ba250(service, DAT_1438bbf98, platform, code, selector).Data(), 0, callback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
}
}
}   // namespace f4m_1426bb900

// @f4 0x1426bb9f0
namespace f4m_1426bb9f0 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* DAT_1438bbf98;
RequestString FUN_1426ba130(const void*, const char*, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void FUN_1426bb4b0(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, FUN_1426ba130(service, DAT_1438bbf98, platform, selector).Data(), 0, callback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267ebd0(options);
}
}
}   // namespace f4m_1426bb9f0

// @f4 0x1426bbaf0
namespace f4m_1426bbaf0 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* DAT_1438bbf98;
RequestString FUN_1426ba370(const char*, unsigned, unsigned, const char*, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void FUN_1426bb4b0(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, FUN_1426ba370(DAT_1438bbf98, platform, code, text, selector).Data(), 0, callback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267ebd0(options);
}
}
}   // namespace f4m_1426bbaf0

// @f4 0x1426bbc00
namespace f4m_1426bbc00 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* DAT_1438bbf98;
RequestString FUN_1426ba250(const void*, const char*, unsigned, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void FUN_1426bb4b0(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, FUN_1426ba250(service, DAT_1438bbf98, platform, code, selector).Data(), 0, callback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267ebd0(options);
}
}
}   // namespace f4m_1426bbc00

// @f4 0x1426bbd10
namespace f4m_1426bbd10 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* DAT_1438bbf98;
RequestString FUN_1426ba250(const void*, const char*, unsigned, unsigned, unsigned);
extern const char DAT_143067048[];

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void FUN_1426bb4b0(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, FUN_1426ba250(service, DAT_1438bbf98, platform, code, selector).Data(), 0, callback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_1426bb4b0(DAT_143067048, &value);
}
}
}   // namespace f4m_1426bbd10

// @f4 0x1426bbfe0
namespace f4m_1426bbfe0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426bbfe0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426bbfe0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426bbfe0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426bbfe0() : ptr(0), len(0) {}
    ~NetStringBase_1426bbfe0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426bbfe0 : NetStringBase_1426bbfe0 {
    wchar_t buf[48];

    NetString48_1426bbfe0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426bbfe0() {}
};

NetString2000_1426bbfe0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426bbfe0& name, const NetString2000_1426bbfe0& val);

struct HttpRequest_1426bbfe0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426bbfe0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426bbfe0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426bbfe0
