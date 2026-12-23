// src/f4staging/f4blk_1426d0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <vector>

// @f4 0x1426d8560
namespace f4m_1426d8560 {
// Strings and data the function reads.
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_1430682a8[];  // "price_id"
extern const char DAT_143073250[];  // "associated_media"
extern const char DAT_143078304[];  // "tag"
extern const char DAT_143078308[];  // "ConvertPrice"
extern const char DAT_143078318[];  // "ConvertPrice: \"price_id\" had invalid value %lld"
extern const char DAT_143078348[];  // "amount"
extern const char DAT_143078350[];  // "original_amount"
extern const char DAT_143078360[];  // "sale"
extern const char DAT_143078368[];  // "start_time"
extern const char DAT_143078378[];  // "end_time"

struct ElementNode;
struct AssociatedMedia;

// src: PDB 1.10.155 bnet::BNetError is a 64-bit error code.
struct BNetError
{
    unsigned __int64 code;
};

// src: PDB 1.10.155 bnet::_impl::FixedString<512,0,0,bnet::_impl::StdAllocator<char> >
struct ServerMessage
{
    __int64 m_begin;
    __int64 m_end;
    __int64 m_capacity;
    __int64 m_length;
    char m_buffer[512];
};

// A character range inside the parsed document.  // src: PDB 1.10.155 bnet::JsonSubString
struct JsonSubString
{
    const char* m_begin;
    const char* m_end;
};

// src: PDB 1.10.155 bnet::_impl::FixedString<16,1,0,bnet::_impl::StdAllocator<char> >
struct CurrencyString
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    size_t m_length;
    char m_buffer[16];

    CurrencyString() : m_begin(0), m_capacity(0)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_end = m_begin;
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedString<80,1,1,bnet::_impl::StdAllocator<char> >
struct CurrencyExternalId
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    size_t m_length;
    char m_buffer[80];

    CurrencyExternalId() : m_begin(0), m_capacity(0)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_end = m_begin;
    }
};

// src: PDB 1.10.155 bnet::_impl::_detail::FixedString<char,512,0,0,...>::format
char FUN_142694bc0(ServerMessage* message, const char* format, ...);
// src: PDB 1.10.155 bnet::VCCS::Currency::Info::~Info(void)
void FUN_1426121d0(void* self);

// src: PDB 1.10.155 bnet::VCCS::Currency::Info, 0x0d8 bytes
struct StringRecord_142611f30
{
    CurrencyString m_currency;                // 0x000
    CurrencyString m_currencyType;            // 0x030
    int m_currencyId;                         // 0x060
    CurrencyExternalId m_currencyExternalId;  // 0x068

    StringRecord_142611f30()
    {
    }

    // src: PDB 1.10.155 Info::Info(Info&) and Info::operator=(Info&)
    StringRecord_142611f30(const StringRecord_142611f30& other);
    StringRecord_142611f30& operator=(const StringRecord_142611f30& other);

    ~StringRecord_142611f30()
    {
        FUN_1426121d0(this);
    }
};

typedef StringRecord_142611f30 CurrencyInfo;

// src: PDB 1.10.155 bnet::detail::Optional<bnet::VCCS::Currency::Info>
struct CurrencyInfoSlot
{
    unsigned char m_data[216];  // std::_Align_type<double,216>
    bool m_hasData;             // 0x0d8

    CurrencyInfo* Get()
    {
        return reinterpret_cast<CurrencyInfo*>(m_data);
    }

    void Set(CurrencyInfo& value)
    {
        if (m_hasData)
            *Get() = value;
        else
        {
            new (Get()) CurrencyInfo(value);
            m_hasData = true;
        }
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia,1,1,...>
struct AssociatedMediaArray
{
    unsigned char m_data[0x518];
};

// src: PDB 1.10.155 bnet::_impl::FixedString<200,1,1,bnet::_impl::StdAllocator<char> >
struct PriceTag
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    __int64 m_length;
    char m_buffer[200];
};

// src: PDB 1.10.155 bnet::VCCS::Price
struct Price
{
    int m_id;                          // 0x000
    unsigned __int64 m_amount;         // 0x008
    unsigned __int64 m_originalAmount; // 0x010
    bool m_isOnSale;                   // 0x018
    PriceTag m_tag;                    // 0x020
    __int64 m_startTime;               // 0x108
    __int64 m_endTime;                 // 0x110
    AssociatedMediaArray m_media;      // 0x118
    CurrencyInfoSlot m_currencyInfo;   // 0x630
};

// The reader every conversion helper in this file carries: the name it reports errors under, the node it
// reads, where the error goes and where the message goes.  // src: PDB 1.10.155 bnet::ConversionUtil
struct ConvertBase
{
    const char* m_readerName;
    ElementNode* m_node;
    BNetError* m_error;
    ServerMessage* m_message;

    ConvertBase(const char* readerName, ElementNode& node, BNetError& error, ServerMessage& message)
        : m_readerName(readerName), m_node(&node), m_error(&error), m_message(&message)
    {
    }
};

bool FUN_1426de890(ConvertBase* self, const char* fieldName, __int64& value, bool required);
bool FUN_1426de990(ConvertBase* self, const char* fieldName, unsigned __int64& value, bool required);
bool FUN_1426de750(ConvertBase* self, const char* fieldName, bool& value, bool required);
void FUN_1426d0740(ConvertBase* self, const char* fieldName,
                   void (*convert)(ElementNode&, AssociatedMedia&, BNetError&, ServerMessage&),
                   AssociatedMediaArray& value, bool required);
// src: PDB 1.10.155 bnet::VCCS::Converter::ConvertAssociatedMedia
void FUN_1426d8290(ElementNode& node, AssociatedMedia& media, BNetError& error, ServerMessage& message);
// src: PDB 1.10.155 bnet::VCCS::Currency::Converter::ConvertInfo
void FUN_1426d83e0(ElementNode* node, CurrencyInfo* info, BNetError& error, ServerMessage& message);
// src: PDB 1.10.155 bnet::ElementNode::GetString
int FUN_1426a0030(ElementNode* self, const char* fieldName, JsonSubString& value);
// src: PDB 1.10.155 bnet::JsonSubString::CopyTo<bnet::_impl::FixedString<200,1,1,...> >
void FUN_1426c97c0(JsonSubString* self, PriceTag& value);
// src: PDB 1.10.155 bnet::ElementNode::GetInteger
int FUN_14269f8a0(ElementNode* self, const char* fieldName, int& value);
// src: PDB 1.10.155 bnet::ElementNode::GetNode
int FUN_14269fb10(ElementNode* self, const char* fieldName, ElementNode** value);

namespace bnet
{
namespace VCCS
{
struct Converter
{
    // src: PDB 1.10.155
    static void ConvertPrice(ElementNode& node, Price& price, BNetError& error, ServerMessage& message);
};
}
}

// src: PDB 1.10.155 (bnet::VCCS::Converter::ConvertPrice) 0x1426d8560
void bnet::VCCS::Converter::ConvertPrice(ElementNode& node, Price& price, BNetError& error,
                                         ServerMessage& message)
{
    ConvertBase priceIdConverter(DAT_143078308, node, error, message);
    ConvertBase amountConverter(DAT_143078308, node, error, message);
    ConvertBase saleConverter(DAT_143078308, node, error, message);
    ConvertBase mediaConverter(DAT_143078308, node, error, message);

    error.code = 0;

    {
        __int64 priceId = 0;
        if (!FUN_1426de890(&priceIdConverter, DAT_1430682a8, priceId, false))
            return;

        if (priceId < 0)
        {
            error.code = 0x2000000000006ui64;
            FUN_142694bc0(&message, DAT_143078318, priceId);
            return;
        }

        price.m_id = static_cast<int>(priceId);
    }

    if (!FUN_1426de990(&amountConverter, DAT_143078348, price.m_amount, false))
        return;

    if (!FUN_1426de990(&amountConverter, DAT_143078350, price.m_originalAmount, false))
        return;

    if (!FUN_1426de750(&saleConverter, DAT_143078360, price.m_isOnSale, false))
        return;

    {
        JsonSubString tag;
        tag.m_begin = 0;
        tag.m_end = 0;
        if (FUN_1426a0030(&node, DAT_143078304, tag) == 0)
            FUN_1426c97c0(&tag, price.m_tag);
    }

    FUN_1426d0740(&mediaConverter, DAT_143073250, FUN_1426d8290, price.m_media, true);

    int startTime = 0;
    if (FUN_14269f8a0(&node, DAT_143078368, startTime) == 0)
        price.m_startTime = static_cast<__int64>(startTime) * 10000000;

    int endTime = 0;
    if (FUN_14269f8a0(&node, DAT_143078378, endTime) == 0)
        price.m_endTime = static_cast<__int64>(endTime) * 10000000;

    {
        CurrencyInfo info;
        bool ok = false;
        {
            ElementNode* priceNode;
            if (FUN_14269fb10(&node, reinterpret_cast<const char*>(DAT_142c4bb83), &priceNode) == 0)
            {
                FUN_1426d83e0(priceNode, &info, error, message);
                ok = error.code == 0;
            }
        }
        if (ok)
            price.m_currencyInfo.Set(info);
    }
}
}   // namespace f4m_1426d8560

// @f4 0x1426d8d90
namespace f4m_1426d8d90 {
extern void (*DAT_1465a34c0)(void *);
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern const char DAT_143038368[], DAT_1430383c0[], DAT_142dc9edc[];
extern const char DAT_143078438[], DAT_1430784c0[], DAT_1430784d8[],
    DAT_1430784e8[];
extern const wchar_t DAT_1430670f8[], DAT_143078460[], DAT_143078488[];
extern const wchar_t *DAT_1438bb3d8[];
extern void FUN_142577820(int logLevel, const char *format, ...);
extern void FUN_1425ee650(int logLevel, const char *format, ...);
extern size_t FUN_14259b760(const wchar_t *text);
extern int FUN_14259b7b0(const wchar_t *left, const wchar_t *right,
                         size_t count);

namespace bnet {

template <class T> struct StdAllocator : std::allocator<T> {
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  StdAllocator() {}
  template <class U> StdAllocator(const StdAllocator<U> &) {}
  T *allocate(size_t);
  void deallocate(T *data, size_t) { DAT_1465a34c0(data); }
};

template <class T, size_t N, bool Grow, bool StoreOverflow> struct FixedString;

template <class T, size_t N> struct FixedString<T, N, true, true> {
  std::vector<T, StdAllocator<T>> heap;
  size_t length;
  T buffer[N];

  FixedString() : length(0) {
    buffer[0] = 0;
    heap.clear();
  }
  const T *data() const { return heap.capacity() > 0 ? heap.data() : buffer; }
  bool operator==(const T *other) const {
    return FUN_14259b7b0(data(), other,
                         std::min(length + 1, FUN_14259b760(other) + 1)) == 0;
  }
};

template <size_t N> struct FixedString<char, N, false, false> {
  size_t capacity, length;
  char buffer[N];
  FixedString() : length(0) { buffer[0] = 0; }
  const char *data() const { return buffer; }
};
typedef FixedString<wchar_t, 128, true, true> ServerUrl;
typedef FixedString<char, 2000, true, true> RequestLine;
typedef FixedString<char, 2048, true, true> BodyLine;
typedef FixedString<char, 2000, false, false> HeaderLine;
typedef FixedString<char, 4096, false, false> RequestLog;

extern RequestLine &FUN_1426d9870(RequestLine *, const char *format, ...);
extern HeaderLine &FUN_1426d98a0(HeaderLine *, const char *format, ...);
extern BodyLine &FUN_1426d98d0(BodyLine *, const char *format, ...);
extern void FUN_1426d8a20(RequestLog *, const char *data, size_t count);

static __forceinline void append(RequestLog &log, const char *data,
                                 size_t chars) {
  const size_t requested = chars;
  if (data) {
    if (chars) {
      const size_t copied =
          std::min(sizeof(log.buffer) - 1 - log.length, requested);
      memcpy(log.buffer + log.length, data, copied);
      log.length += copied;
      log.buffer[log.length] = 0;
    }
  } else if (chars && DAT_1465a22c8 && DAT_1438b09d4 <= 4 &&
             DAT_1438b09d8 >= 0) {
    FUN_142577820(4, DAT_1430383c0, DAT_143038368);
  }
}

template <class String>
static __forceinline void appendFormatted(RequestLog &log,
                                          const String &formatted) {
  const size_t count = formatted.length;
  const char *text = formatted.data();
  append(log, text, count);
}

struct HttpHeader {
  FixedString<wchar_t, 48, true, true> name;
  FixedString<wchar_t, 4048, true, true> value;
};

struct RequestHeaders {
  std::vector<HttpHeader, StdAllocator<HttpHeader>> items;
  size_t count;
  HttpHeader local[16];
  const HttpHeader *begin() const {
    return !items.empty() ? items.data() : local;
  }
  const HttpHeader *end() const {
    return !items.empty() ? items.data() + count : local + count;
  }
};

class BaseHttpRequest {
public:
  struct Methods {
    void (*operations[7])();
    uint64_t (*requestId)(const BaseHttpRequest *);
    void (*operation)();
    const char *(*body)(const BaseHttpRequest *);
    size_t (*bodyLength)(const BaseHttpRequest *);
    const wchar_t *(*path)(const BaseHttpRequest *);
  } *methods;
  ServerUrl FUN_14267f740() const; // GetServerUrl
  char serviceData[0x198 - sizeof(Methods *)];
  int methodIndex;
  char requestOptions[0x1198 - 0x19c];
  RequestHeaders headers;
};

static __forceinline void appendRequest(RequestLog &log,
                                        const BaseHttpRequest &request,
                                        RequestLine &&line,
                                        const ServerUrl &url) {
  const wchar_t *server = url.data();
  const wchar_t *method = DAT_1438bb3d8[request.methodIndex];
  const RequestLine &formatted =
      FUN_1426d9870(&line, DAT_143078438, request.methods->requestId(&request),
                    method, server, request.methods->path(&request));
  const size_t count = formatted.length;
  FUN_1426d8a20(&log, formatted.data(), count);
}

class HttpTransport {
protected:
  void LogRequest(const BaseHttpRequest &request);
};

// src: PDB 1.10.155
void HttpTransport::LogRequest(const BaseHttpRequest &request) {
  RequestLog log;
  appendRequest(log, request, RequestLine(), request.FUN_14267f740());

  bool json = false, binary = false;
  for (const HttpHeader &header : request.headers) {
    if (header.name == DAT_1430670f8) { // Content-Type
      json = header.value == DAT_143078460;
      binary = header.value == DAT_143078488;
    }
    const wchar_t *value = header.value.data();
    const wchar_t *name = header.name.data();
    HeaderLine line;
    const HeaderLine &formatted =
        FUN_1426d98a0(&line, DAT_1430784c0, name, value);
    appendFormatted(log, formatted);
  }

  if (json) {
    HeaderLine line;
    const HeaderLine &formatted =
        FUN_1426d98a0(&line, DAT_1430784d8,
                      static_cast<int>(request.methods->bodyLength(&request)),
                      request.methods->body(&request));
    appendFormatted(log, formatted);
  } else if (binary) {
    BodyLine line;
    const BodyLine &formatted = FUN_1426d98d0(
        &line, DAT_1430784e8, request.methods->bodyLength(&request));
    appendFormatted(log, formatted);
  } else {
    const int limit = 1024;
    const int bodySize =
        static_cast<int>(request.methods->bodyLength(&request));
    BodyLine line;
    const int &length = std::min(bodySize, limit);
    const BodyLine &formatted = FUN_1426d98d0(&line, DAT_1430784d8, length,
                                              request.methods->body(&request));
    appendFormatted(log, formatted);
  }

  if (DAT_1465a22c8 && DAT_1438b09d4 <= 2 && DAT_1438b09d8 >= 1)
    FUN_1425ee650(2, DAT_142dc9edc, log.data());
}
} // namespace bnet
}   // namespace f4m_1426d8d90
