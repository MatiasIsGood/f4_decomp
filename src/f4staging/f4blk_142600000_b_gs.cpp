// src/f4staging/f4blk_142600000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14260b1f0
namespace f4m_14260b1f0 {
extern const char DAT_142dd13c0[];          // "error"
extern const char DAT_14304f5e0[];          // "product_id"
extern const char DAT_1430501f8[];          // "application/json"
extern const unsigned char DAT_142c4bb83[]; // request options handed to the HTTP request base
extern const unsigned char DAT_1430502a8[]; // CollectErrorRequest vftable
extern void (*DAT_1465a34c0)(void*);        // deallocator

void FUN_14260aed0(void* request, unsigned int service, void* context, const void* options,
                   int version, void* callback, bool deferred);
void FUN_14267e800(void* request);
void FUN_14267e8d0(void* request, const char* contentType);
void FUN_142676060(void* writer);
void FUN_142675f20(void* writer);
void FUN_142606be0(void* writer, const char* key, unsigned __int64 value);
void FUN_142606a30(void* writer, const char* key, const char* value);
unsigned __int64 FUN_14259b740(const char* text);
void FUN_14260edc0(void* body, const char* text, unsigned __int64 length);

namespace bnet_std
{
struct void_t;
}

namespace bnet
{
struct GlobalInfo;
struct HttpResponseInfo;

template <class Result, class Response>
class Callback;

namespace _impl
{
// src: reasoned from the heap pointers and the inline text the string code touches
template <class Char>
struct StringStorage
{
    Char* begin;
    Char* end;
    Char* capacityEnd;
};

// Empty storage: the string owns no heap text and its inline text holds the terminator.
template <class Char>
void RestartStorage(StringStorage<Char>& storage);

template <class Char>
struct StringStart
{
    StringStorage<Char> storage;
    unsigned __int64 length;
};

template <class Char, unsigned int Capacity>
struct FixedStringBase
{
    StringStart<Char> start;
    Char text[Capacity];

    const Char* c_str() const
    {
        return start.storage.capacityEnd == start.storage.begin ? text : start.storage.begin;
    }
};

template <class Char, unsigned int Capacity>
struct FixedString : FixedStringBase<Char, Capacity>
{
    void Init()
    {
        this->start.storage.begin = 0;
        this->start.storage.end = 0;
        this->start.storage.capacityEnd = 0;
        this->start.length = 0;
        this->text[0] = 0;
        RestartStorage(this->start.storage);
    }

    // Stores another string into this one with its terminator.
    void Set(const FixedStringBase<char, 4016>& text)
    {
        const char* characters = text.c_str();
        FUN_14260edc0(this, characters, FUN_14259b740(characters) + 1);
    }

    ~FixedString()
    {
        Char* heap = this->start.storage.begin;
        if (heap)
            DAT_1465a34c0(heap);
    }
};

// A string that leaves its storage empty when it is destroyed.
template <class Char, unsigned int Capacity>
struct ClearedString : FixedStringBase<Char, Capacity>
{
    ~ClearedString()
    {
        Char* heap = this->start.storage.begin;
        if (heap)
        {
            DAT_1465a34c0(heap);
            this->start.storage.begin = 0;
            this->start.storage.end = 0;
            this->start.storage.capacityEnd = 0;
        }
    }
};

// The request body is built as one JSON document.
class JsonBuilder
{
public:
    FixedStringBase<char, 4096> document;

private:
    char state[0x70];
};

FixedString<char, 1504> FUN_14260e620(const char* json, const char* platform);
ClearedString<char, 4016> FUN_14260d680(const char* signature);
}

namespace EventLog
{
namespace
{
// src: PDB 1.10.155
class HttpRequest
{
public:
    HttpRequest(unsigned int service, void* context, const void* options, unsigned int version,
                void* callback, bool deferred)
    {
        FUN_14260aed0(this, service, context, options, version, callback, deferred);
    }

    void* vftable;
    char requestState[0x215d0];
    _impl::JsonBuilder writer;
};

class CollectErrorRequest : public HttpRequest
{
public:
    CollectErrorRequest(GlobalInfo& globalInfo, unsigned __int64 productId, char* platform,
                        char* error, Callback<bnet_std::void_t, HttpResponseInfo>& callback);

    _impl::FixedString<wchar_t, 2000> requestBody;
};

CollectErrorRequest::CollectErrorRequest(GlobalInfo& globalInfo, unsigned __int64 productId,
                                         char* platform, char* error,
                                         Callback<bnet_std::void_t, HttpResponseInfo>& callback)
    : HttpRequest(14, &globalInfo, DAT_142c4bb83, 1, &callback, false)
{
    vftable = (void*)DAT_1430502a8;

    requestBody.Init();

    FUN_14267e800(this);
    FUN_14267e8d0(this, DAT_1430501f8);

    FUN_142675f20(&writer);
    if (productId)
        FUN_142606be0(&writer, DAT_14304f5e0, productId);
    FUN_142606a30(&writer, DAT_142dd13c0, error);
    FUN_142676060(&writer);

    requestBody.Set(_impl::FUN_14260d680(
        _impl::FUN_14260e620(writer.document.c_str(), platform).c_str()));
}
}
}
}

namespace bnet
{
namespace _impl
{
template <class Char>
void RestartStorage(StringStorage<Char>& storage)
{
    storage.end = storage.begin;
}
}
}
}   // namespace f4m_14260b1f0

// @f4 0x14260b3b0
namespace f4m_14260b3b0 {
extern "C" void* DAT_1430503e8[];
extern "C" void (*DAT_1465a34c0)(void*);

struct String_14260b3b0
{
    char* begin;
    char* unk08;
    char* end;
    uint64_t unk18;
    char sso[0x10];

    const char* c_str() const
    {
        return (end == begin) ? sso : begin;
    }
};

struct JsonWriter_14260b3b0;
struct RequestBase_14260b3b0;
struct EncodedString_14260b3b0;

extern "C" void FUN_14260b570(RequestBase_14260b3b0* request, void* context, void* arg7, void* arg4);
extern "C" void FUN_14267e800(RequestBase_14260b3b0* request);
extern "C" void FUN_14267e8d0(RequestBase_14260b3b0* request, const char* contentType);
extern "C" void FUN_142675f20(JsonWriter_14260b3b0* writer);
extern "C" void FUN_142606be0(JsonWriter_14260b3b0* writer, const char* key, const char* value);
extern "C" void* FUN_142607960(uint32_t environment);
extern "C" void FUN_142606a30(JsonWriter_14260b3b0* writer, const char* key, void* value);
extern "C" void FUN_142675770(JsonWriter_14260b3b0* writer, const char* key);
extern "C" void FUN_142676240(JsonWriter_14260b3b0* writer);
extern "C" void FUN_142675d90(JsonWriter_14260b3b0* writer, const char* key);
extern "C" void FUN_142606f50(void* context, JsonWriter_14260b3b0* writer, void* value, const char* productId, void* extra);
extern "C" void FUN_142675370(JsonWriter_14260b3b0* writer, const char* key, void* value);
extern "C" void FUN_142676060(JsonWriter_14260b3b0* writer);
extern "C" void FUN_142675a40(JsonWriter_14260b3b0* writer);
EncodedString_14260b3b0 FUN_14260e620(const char* text, void* arg4);
void FUN_14260f170(RequestBase_14260b3b0* request, const char* text);

struct JsonWriter_14260b3b0
{
    String_14260b3b0 text;

    void BeginObject() { FUN_142675f20(this); }
    void BeginObjectValue() { FUN_142676240(this); }
    void EndArray() { FUN_142675a40(this); }
    void EndObject() { FUN_142676060(this); }
    void AddString(const char* key, const char* value) { FUN_142606be0(this, key, value); }
    void AddValue(const char* key, void* value) { FUN_142606a30(this, key, value); }
    void BeginArray(const char* key) { FUN_142675770(this, key); }
    void BeginNamedObject(const char* key) { FUN_142675d90(this, key); }
    void AddPayload(const char* key, void* value) { FUN_142675370(this, key, value); }
};

struct Message_14260b3b0
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct MessageArray_14260b3b0
{
    Message_14260b3b0* data;
    size_t count;
};

struct EncodedString_14260b3b0
{
    char* begin;
    char* unk08;
    char* end;
    uint64_t unk18;
    char sso[0x5e0];

    ~EncodedString_14260b3b0()
    {
        if (begin)
            DAT_1465a34c0(begin);
    }

    const char* c_str() const
    {
        return (end == begin) ? sso : begin;
    }
};

struct RequestBase_14260b3b0
{
    void* vtable;
    uint8_t unk08[0x215d0];
    JsonWriter_14260b3b0 writer;

    RequestBase_14260b3b0(void* context, void* arg7, void* arg4)
    {
        FUN_14260b570(this, context, arg7, arg4);
    }

    ~RequestBase_14260b3b0();

    void Prepare() { FUN_14267e800(this); }
    void SetContentType(const char* contentType) { FUN_14267e8d0(this, contentType); }
    void AssignLogData(const char* text) { FUN_14260f170(this, text); }
};

// src: reasoned (bnet EventLog CollectLogRequest constructor)
struct Request_14260b3b0 : public RequestBase_14260b3b0
{
    Request_14260b3b0(void* context, const char* productId, void* arg4,
        uint32_t environment, MessageArray_14260b3b0* messages, void* arg7);
};

Request_14260b3b0::Request_14260b3b0(void* context, const char* productId, void* arg4,
    uint32_t environment, MessageArray_14260b3b0* messages, void* arg7)
    : RequestBase_14260b3b0(context, arg7, arg4)
{
    vtable = DAT_1430503e8;
    Prepare();
    SetContentType("application/json");

    writer.BeginObject();
    if (productId)
        writer.AddString("product_id", productId);
    writer.AddValue("environment", FUN_142607960(environment));
    writer.BeginArray("messages");

    Message_14260b3b0* item = messages->data;
    Message_14260b3b0* end = item + messages->count;
    for (; item != end; ++item)
    {
        writer.BeginObjectValue();
        writer.BeginNamedObject("logdata");
        FUN_142606f50(context, &writer, item->unk00, productId, item->unk08);
        writer.AddPayload("payload", item->unk10);
        writer.EndObject();
        writer.EndObject();
    }
    writer.EndArray();
    writer.EndObject();

    AssignLogData(FUN_14260e620(writer.text.c_str(), arg4).c_str());
}
}   // namespace f4m_14260b3b0

// @f4 0x14260b5f0
namespace f4m_14260b5f0 {
extern const char DAT_142c4bb83;
extern void (*DAT_1465a34c0)(void*);

struct CbBase_142625850;

// src: reasoned from the allocated and inline string representations
template <class Char>
struct StringSpan
{
    Char* begin;
    Char* end;
};

template <class Char>
struct StringAllocation
{
    StringSpan<Char> used;
    Char* capacityEnd;

    void Release()
    {
        if (used.begin) {
            DAT_1465a34c0(used.begin);
            used.begin = nullptr;
            used.end = nullptr;
            capacityEnd = nullptr;
        }
    }
};

template <class Char, size_t Capacity>
struct InlineString
{
    StringAllocation<Char> allocation;
    size_t inlineSize;
    Char inlineText[Capacity];

    const Char* CStr() const
    {
        return allocation.capacityEnd == allocation.used.begin ? inlineText : allocation.used.begin;
    }

    ~InlineString()
    {
        allocation.Release();
    }
};

// src: shared symbol names for the writer and the wide string assignment
class JsonWriter
{
public:
    void BeginObject();
    const char* CStr() const { return text.CStr(); }

private:
    InlineString<char, 4096> text;
    // The remaining writer state is managed by the JSON methods.
    std::aligned_storage<0x70, 8>::type writerState;
};

class FixedWString_14260edc0
{
public:
    FixedWString_14260edc0()
        : allocation(), inlineSize(0)
    {
        inlineText[0] = L'\0';
        allocation.used.end = allocation.used.begin;
    }

    ~FixedWString_14260edc0() { allocation.Release(); }

    void AssignChar_14260edc0(const char* text, size_t length);

    void Assign(const char* text);

private:
    StringAllocation<wchar_t> allocation;
    size_t inlineSize;
    wchar_t inlineText[4048];
};

typedef InlineString<char, 1501> EncodedLog;

namespace bnet_std
{
struct void_t;
}

namespace bnet
{
class HttpResponseInfo;
template <class Result, class Response> class Callback;

// src: RTTI and the base constructor symbol
template <class Handler>
class HttpRequest
{
public:
    HttpRequest(unsigned int service, const void* context, const void* options,
                unsigned int version, const CbBase_142625850& callback, bool deferred);
    virtual ~HttpRequest();

protected:
    // The base constructor manages the HTTP state before the JSON writer.
    std::aligned_storage<0x215d0, 8>::type httpRequestState;
    JsonWriter writer;
};

// src: MakeCollectLogDataRequest return type
class Request : public InlineString<char, 4016>
{
};

Request MakeCollectLogDataRequest(const char* text);
}

void FUN_14267e800(void* request);
void FUN_14267e8d0(void* request, const char* contentType);
void FUN_142606be0(JsonWriter* writer, const char* key, const char* value);
void FUN_142606a30(JsonWriter* writer, const char* key, const char* value);
const char* FUN_142607960(int environment);
void FUN_142675d90(JsonWriter* writer, const char* key);
void FUN_142675370(JsonWriter* writer, const char* key, const char* value);
void FUN_142676060(JsonWriter* writer);
EncodedLog FUN_14260e620(const char* json, const void* context);
size_t FUN_14259b740(const char* text);

inline void FixedWString_14260edc0::Assign(const char* text)
{
    AssignChar_14260edc0(text, FUN_14259b740(text) + 1);
}

namespace bnet
{
namespace EventLog
{
namespace
{
typedef HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > CollectLogHttpRequest;

// src: RTTI
class CollectLogRequest : public CollectLogHttpRequest
{
public:
    CollectLogRequest(const void* client, const char* productId, const void* encodingContext,
                      const char* eventType, int environment, const char* header, const char* payload,
                      const CbBase_142625850& callback);
    virtual ~CollectLogRequest();

private:
    FixedWString_14260edc0 requestBody;
};

CollectLogRequest::CollectLogRequest(const void* client, const char* productId,
                                     const void* encodingContext, const char* eventType,
                                     int environment, const char* header, const char* payload,
                                     const CbBase_142625850& callback)
    : CollectLogHttpRequest(14, client, &DAT_142c4bb83, 1, callback, false)
{
    FUN_14267e800(this);
    FUN_14267e8d0(this, "application/json");

    writer.BeginObject();
    if (productId)
        FUN_142606be0(&writer, "product_id", productId);

    FUN_142606a30(&writer, "event_type", eventType);
    FUN_142606a30(&writer, "environment", FUN_142607960(environment));
    FUN_142675d90(&writer, "logdata");
    FUN_142675370(&writer, "header", header);
    FUN_142675370(&writer, "payload", payload);
    FUN_142676060(&writer);
    FUN_142676060(&writer);

    requestBody.Assign(MakeCollectLogDataRequest(
        FUN_14260e620(writer.CStr(), encodingContext).CStr()).CStr());
}
}
}
}
}   // namespace f4m_14260b5f0
