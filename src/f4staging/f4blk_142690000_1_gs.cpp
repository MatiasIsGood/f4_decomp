// src/f4staging/f4blk_142690000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142691290
namespace f4m_142691290 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_142c4c18c[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& FUN_1425e5c50(const char*, ...);
};
class DynFixedString_142684670;
void FUN_1426848d0(DynFixedString_142684670*, const char*, const char*);
// src: the catalog_id query key and numeric formatter in the target.
void FUN_142691290(DynFixedString_142684670* path, int id)
{
    FUN_1426848d0(path, "catalog_id", CatalogNumber().FUN_1425e5c50(DAT_142c4c18c, id).Data());
}
}   // namespace f4m_142691290

// @f4 0x142691330
namespace f4m_142691330 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode FUN_14269fb10(const char* apName, ElementNode** appChild) const;
};

// An error text for the caller.  src: f4decomp_symbols.json (ConvertCatalogItem), layout from the code
struct ErrorMessage {
    ErrorMessage() : uiSize(0) { acText[0] = 0; }

    uint64_t uiUnused;
    size_t uiSize;
    char acText[0x200];
};

namespace VCCS {

// A catalog item of a reply.  src: f4decomp_symbols.json (ConvertCatalogItem), size from the code
struct CatalogItem {
    char acData[0x4bd8];
};

// Reads a catalog item element.  src: f4decomp_symbols.json
void ConvertCatalogItem(ElementNode* apNode, CatalogItem* apItem, uint64_t* apError, ErrorMessage* apMessage);

}  // namespace VCCS

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;

public:
    UniquePtr() {}
    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
};

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


// A unique pointer built by the SDK's out-of-line constructor (MakeBNetUniquePtr_14268d510).
template <class T>
class UniquePtrTemp_FUN_14268d510 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_14268d510(T* apObject);
};

}  // namespace bnet

// The array nodes of a reply (a vector of pointers).
struct Unknown142691330Nodes {
    Unknown142691330Nodes() : m_pFirst(0), m_pLast(0), m_pEnd(0) {}
    ~Unknown142691330Nodes()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    bnet::ElementNode** m_pFirst;
    bnet::ElementNode** m_pLast;
    bnet::ElementNode** m_pEnd;
};

// One catalog item of the list.  src: f4decomp_symbols.json (Vec_142692520::push_back)
struct Item_142692520 : bnet::VCCS::CatalogItem {
};

// A new catalog item, built by its out-of-line constructor.  src: f4decomp_symbols.json
struct Context_14268bbf0 : Item_142692520 {
    Context_14268bbf0();
    ~Context_14268bbf0() throw() { FUN_14268c030(this); }

    // Destroys the item (its out-of-line destructor).
    static void FUN_14268c030(Context_14268bbf0* apItem);
};

// The catalog items.  src: f4decomp_symbols.json (Vec_142692520::push_back)
struct Vec_142692520 {
    Vec_142692520() : m_pFirst(0), m_pLast(0), m_pEnd(0) {}

    Item_142692520* end() { return m_pLast; }
    Item_142692520& back() { return *(end() - 1); }

    void push_back(const Item_142692520& arItem);
    // Reserves room for the count.
    void FUN_142692600(size_t auiCount);

    Item_142692520* m_pFirst;
    Item_142692520* m_pLast;
    Item_142692520* m_pEnd;
};

// The request's context, copied into the reply.
struct Unknown142691330Context {
    uint64_t uiUnk00;
    uint64_t uiUnk08;
};

// The reply's data: the catalog items and the request's context.
struct Unknown142691330Data {
    Unknown142691330Data(bnet::UniquePtr<Vec_142692520>&& arItems, const Unknown142691330Context& arContext)
        : spItems(static_cast<bnet::UniquePtr<Vec_142692520>&&>(arItems)), kContext(arContext)
    {
    }

    Unknown142691330Data& operator=(Unknown142691330Data&& arOther)
    {
        spItems = static_cast<bnet::UniquePtr<Vec_142692520>&&>(arOther.spItems);
        kContext = arOther.kContext;
        return *this;
    }

    bnet::UniquePtr<Vec_142692520> spItems;     // 00
    Unknown142691330Context kContext;           // 10
};

// A value that may be unset.
template <class T>
struct Unknown142691330Optional {
    Unknown142691330Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142691330Callback {
    char acHeader[0x10];
    Unknown142691330Optional<Unknown142691330Data> kData;   // 10
    uint64_t uiResult;                                      // 38
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142691860::OnHttpError)
struct HttpResp_142691860 {
    // The HTTP-level error code.
    int FUN_142682670();
    // Whether the request failed.
    bool FUN_142682e30();
    // The parsed reply.
    const bnet::ElementNode* FUN_142682760();

    int iUnk00;
    int iStatus;    // 04
};

// Reads the named array of nodes.
__declspec(noalias) bnet::ElementNode::ErrorCode FUN_14268d5e0(const bnet::ElementNode* apNode, const char* apName,
    Unknown142691330Nodes* apNodes);
// The bnet result of an HTTP status.
uint64_t FUN_142679d60(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> FUN_14268d910(Unknown142691330Callback** appCallback);

// "platform.response" and its "not found" message, "item" and its "not found" message.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_142c4bb83[];
extern const char DAT_143069e28[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142691860::OnHttpError)
class ReqHandler_142691860 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142691860* apResp);

    // Handles the catalog reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_142691330(HttpResp_142691860* apResp);

    char acData[0x22640];
    Unknown142691330Callback* m_pCallback;      // 22648
    uint64_t auiUnk22650[3];                    // 22650
    Unknown142691330Context kContext;           // 22668
};

// Handles the catalog reply: reports HTTP errors, reads every catalog item into a new list and hands it over
// with the request's context.  src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142691860::FUN_142691330(HttpResp_142691860* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = FUN_142679d60(iStatus, apResp->FUN_142682670());
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    Unknown142691330Nodes kNodes;
    if (FUN_14268d5e0(apResp->FUN_142682760(), DAT_143052be8, &kNodes) != bnet::ElementNode::kOK) {
        SetError(DAT_143052c00);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_14268d510<Vec_142692520> spItems(new (DAT_1465a34b8(sizeof(Vec_142692520))) Vec_142692520);
    Vec_142692520* pItems = spItems.m_pObject;
    pItems->FUN_142692600(kNodes.m_pLast - kNodes.m_pFirst);
    for (bnet::ElementNode** pNode = kNodes.m_pFirst; pNode != kNodes.m_pLast; ++pNode) {
        bnet::ElementNode* pItem;
        if ((*pNode)->FUN_14269fb10(DAT_142c4bb83, &pItem) != bnet::ElementNode::kOK) {
            SetError(DAT_143069e28);
            return MakeResult(0x0002000000000005ull);
        }
        pItems->push_back(Context_14268bbf0());
        uint64_t uiError;
        bnet::ErrorMessage kMessage;
        bnet::VCCS::ConvertCatalogItem(pItem, &pItems->back(), &uiError, &kMessage);
        if (uiError != 0) {
            SetError(kMessage.acText);
            return MakeResult(uiError);
        }
    }
    {
        Unknown142691330Data kData(static_cast<bnet::UniquePtr<Vec_142692520>&&>(spItems), kContext);
        Unknown142691330Callback* pCallback = m_pCallback;
        pCallback->kData = static_cast<Unknown142691330Data&&>(kData);
    }
    m_pCallback->uiResult = uiResult;
    return FUN_14268d910(&m_pCallback);
}
}   // namespace f4m_142691330

// @f4 0x142691860
namespace f4m_142691860 {
struct FixedStr_142691860;
extern "C" void FUN_1425fc510(FixedStr_142691860* dst, const char* src, size_t len);

struct FixedStr_142691860 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142691860& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142691860 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142691860 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142691860 msg;
    FixedStr_142691860 detail;
};

struct ResultObj_142691860 {
    uint8_t pad[0x40];
    ErrorBlock_142691860 err;
};

struct HttpResp_142691860 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142691860 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142691860* result;

    void OnHttpError(HttpResp_142691860* resp);
};

extern "C" RawBody_142691860* FUN_142682790(HttpResp_142691860* resp, RawBody_142691860* out);
extern "C" void FUN_142608120(RawBody_142691860* body, FixedStr_142691860* out);
extern "C" uint32_t FUN_142682670(HttpResp_142691860* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142691860::OnHttpError(HttpResp_142691860* resp) {
    RawBody_142691860 rawBody;
    RawBody_142691860* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142691860 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142691860 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142691860* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142691860* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142691860* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142691860*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142691860*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142691860
