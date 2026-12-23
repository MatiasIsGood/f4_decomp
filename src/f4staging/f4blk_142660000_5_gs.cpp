// src/f4staging/f4blk_142660000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <utility>
#include <stdexcept>
#include <new>

// @f4 0x142665120
namespace f4m_142665120 {
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14305dea8[];

size_t FUN_14259b740(const char*);

namespace bnet
{
class BdkMemoryLogT;
enum LoggerSeverity { kWarning = 4 };
struct Logger
{
    template<class LogType>
    static void Log(LoggerSeverity severity, const char* source, ...);
};

namespace _impl
{
struct JsonBuilder
{
    void AddSeparator();
};
}

struct SchemeString
{
    void* storage;
    size_t length;
    char text[0x200];

    void FUN_1425fc510(const char* source, size_t count);

    void Assign(const char* source)
    {
        length = 0;
        text[0] = '\0';
        FUN_1425fc510(source, FUN_14259b740(source));
    }
};

struct ExternalIdProvider
{
    unsigned char accountFields[0x248];
    SchemeString scheme;
};
}

template<size_t Capacity>
struct FixedString
{
    char* data;
    char* write;
    char* end;
    size_t capacity;
    char buffer[Capacity];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~FixedString()
    {
        if (data)
            DAT_1465a34c0(data);
    }
};

class __declspec(align(16)) DynFixedString_142684670
{
public:
    union
    {
        struct { char* data; char* write; };
        __m128i pointers;
    };
    char* end;
    size_t capacity;
    char buffer[0xfb0];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~DynFixedString_142684670()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            pointers = _mm_setzero_si128();
            end = 0;
        }
    }
};

DynFixedString_142684670 BuildSecondaryIdsPath(int scheme);

typedef FixedString<0x710> EscapedId;
EscapedId FUN_142674f30(const char* id);

struct JsonWriter : bnet::_impl::JsonBuilder
{
    void BeginObject();

    unsigned char state[0x1070];
};

void FUN_142675770(JsonWriter*, const char*);
void FUN_1426072c0(JsonWriter*, const char*, size_t);
void FUN_142675a40(JsonWriter*);
void FUN_142676060(JsonWriter*);


struct CbBase_142664e80;

namespace bnet
{
struct ExternalIds
{
    const char* const* items;
    size_t count;
};

class HttpResponseInfo;
class ExternalIdAccountInfo;
template<class T, class Info> class Callback;
template<class T> class UniquePtr;

namespace _impl
{
template<class T> class StdAllocator;
template<class T, int Capacity, bool Grow, class Allocator> class FixedVector;
}

template<class Completion>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* path,
                unsigned int options, const CbBase_142664e80& callback, bool deferred);
    virtual ~HttpRequest();

    unsigned char httpState[0x215d0];
    JsonWriter writer;
    ExternalIdProvider* response;
    unsigned char callbackState[0x10];
    uint64_t flags;
};

typedef HttpRequest<Callback<UniquePtr<_impl::FixedVector<ExternalIdAccountInfo, 4, true,
    _impl::StdAllocator<ExternalIdAccountInfo> > >, HttpResponseInfo> > RetrieveAccountHttpRequest;

void FUN_14267e850(RetrieveAccountHttpRequest*);
void FUN_14267e8f0(RetrieveAccountHttpRequest*);
void FUN_14267eda0(RetrieveAccountHttpRequest*, const char*, bool);
void FUN_14267e8d0(RetrieveAccountHttpRequest*, const char*);

inline void AppendEscapedId(JsonWriter& json, const EscapedId& escaped)
{
    const char* text = escaped.CStr();
    if (!text)
    {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= kWarning && DAT_1438b09d8 >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = FUN_14259b740(text);
        FUN_1426072c0(&json, text, length);
    }
}

struct ExternalServiceRetrieveAccountRequest : RetrieveAccountHttpRequest
{
    ExternalServiceRetrieveAccountRequest(const void* context, const char* authorization, int scheme,
                                          const ExternalIds& ids, const CbBase_142664e80& callback);
    virtual ~ExternalServiceRetrieveAccountRequest();
};

// src: RTTI and request path
ExternalServiceRetrieveAccountRequest::ExternalServiceRetrieveAccountRequest(
    const void* context, const char* authorization, int scheme,
    const ExternalIds& ids, const CbBase_142664e80& callback)
    : RetrieveAccountHttpRequest(1, context, BuildSecondaryIdsPath(scheme).CStr(), 1, callback, false)
{
    if (!*authorization)
    {
        flags = 0x1000000000002ULL;
        ExternalIdProvider* provider = response;
        if (provider->scheme.length == 0)
            provider->scheme.Assign(DAT_14305dea8);
    }

    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267eda0(this, authorization, false);
    FUN_14267e8d0(this, "application/json");

    JsonWriter& json = writer;
    json.BeginObject();
    FUN_142675770(&json, "external_id");
    const char* const* current = ids.items;
    const char* const* end = current + ids.count;
    for (; current != end; ++current)
    {
        const char* id = *current;
        json.AddSeparator();
        AppendEscapedId(json, FUN_142674f30(id));
    }
    FUN_142675a40(&json);
    FUN_142676060(&json);
}
}
}   // namespace f4m_142665120

// @f4 0x142665ad0
namespace f4m_142665ad0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142665ad0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142665ad0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142665ad0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142665ad0() : ptr(0), len(0) {}
    ~NetStringBase_142665ad0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142665ad0 : NetStringBase_142665ad0 {
    wchar_t buf[48];

    NetString48_142665ad0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142665ad0() {}
};

NetString2000_142665ad0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142665ad0& name, const NetString2000_142665ad0& val);

struct HttpRequest_142665ad0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142665ad0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142665ad0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142665ad0

// @f4 0x142665cf0
namespace f4m_142665cf0 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
enum BNetError : unsigned long long { MissingField = 0x2000000000005ULL };
class ElementNode;
namespace _impl {
template <class T, int Capacity, int Grow, class Allocator> class FixedVector;
template <class T> class StdAllocator;
}
typedef _impl::FixedVector<const ElementNode *, 32, 1, _impl::StdAllocator<const ElementNode *> >
    AccountNodes;
void FUN_142626b60(AccountNodes &, size_t);
void FUN_142626cf0(AccountNodes &, size_t);
void FUN_142666220(AccountNodes &, size_t);

namespace _impl {
template <class T> class StdAllocator {};
template <class T, int Capacity, int Grow, class Allocator> class FixedVector {
public:
  T *first;
  T *last;
  T *limit;
  size_t count;
  unsigned char local[sizeof(T) * Capacity];

  FixedVector() : first(0), last(0), limit(0), count(0) {}
  T *LocalData() { return reinterpret_cast<T *>(local); }
  T &At(size_t i) {
    if (first != last)
      return first[i];
    return LocalData()[i];
  }
  T *Begin() { return first == last ? LocalData() : first; }
  T *End() {
    if (first != last)
      return first + count;
    return LocalData() + count;
  }

  void Reserve(size_t n) {
    if (n > (first != last ? size_t(limit - first) : Capacity) && size_t(limit - first) < n) {
      if (n > size_t(-1) / sizeof(T))
        std::_Xlength_error("vector<T> too long");
      FUN_142626b60(*this, n);
    }
  }
  __forceinline void AppendDynamic(const T &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        FUN_142626cf0(*this, 1);
      new (last) T(first[index]);
    } else {
      if (last == limit)
        FUN_142626cf0(*this, 1);
      new (last) T(value);
    }
    ++last;
  }
  __forceinline void PushBack(const T &value) {
    if (first != last) {
      AppendDynamic(value);
      count = last - first;
    } else {
      size_t needed = count + 1;
      if (needed > Capacity) {
        FUN_142666220(*this, needed);
        AppendDynamic(value);
        count = last - first;
      } else {
        new (LocalData() + (needed - 1)) T(value);
        ++count;
      }
    }
  }

  ~FixedVector() {
    if (first)
      DAT_1465a34c0(first);
  }
};
} // namespace _impl
class ElementNode {
public:
  enum ErrorCode { Success };
  struct Elements {
    size_t count;
    const ElementNode *items;
    size_t capacity;
    const ElementNode *begin() const { return items; }
    const ElementNode *end() const { return items + count; }
  };
  char elementHeader[48];
  Elements elements;
};
typedef const ElementNode *Node;
struct MoveIteratorTag {};
extern Node *FUN_1426254b0(Node *first, Node *last, Node *dest, _impl::StdAllocator<Node> &allocator,
                            Node *valueType, MoveIteratorTag category);

// @f4-second-body 0x142626b60
void FUN_142626b60(AccountNodes &nodes, size_t capacity) {
  _impl::StdAllocator<Node> allocator;
  Node *block = static_cast<Node *>(DAT_1465a34b8(capacity * sizeof(Node)));
  try {
    FUN_1426254b0(nodes.first, nodes.last, block, allocator, 0, MoveIteratorTag());
  } catch (...) {
    DAT_1465a34c0(block);
    throw;
  }
  size_t oldSize = nodes.last - nodes.first;
  if (nodes.first)
    DAT_1465a34c0(nodes.first);
  nodes.limit = block + capacity;
  nodes.last = block + oldSize;
  nodes.first = block;
}

// @f4-second-body 0x142626cf0
void FUN_142626cf0(AccountNodes &nodes, size_t extra) {
  if (size_t(nodes.limit - nodes.last) < extra) {
    const size_t maxSize = size_t(-1) / sizeof(Node);
    size_t size = nodes.last - nodes.first;
    if (maxSize - size < extra)
      std::_Xlength_error("vector<T> too long");
    size_t needed = size + extra;
    size_t capacity = nodes.limit - nodes.first;
    capacity = maxSize - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < needed)
      capacity = needed;
    FUN_142626b60(nodes, capacity);
  }
}

// @f4-second-body 0x142666220
void FUN_142666220(AccountNodes &nodes, size_t needed) {
  if (size_t(nodes.limit - nodes.first) < needed) {
    if (needed > size_t(-1) / sizeof(Node))
      std::_Xlength_error("vector<T> too long");
    FUN_142626b60(nodes, needed);
  }
  for (size_t i = 0; i < nodes.count; ++i)
    nodes.AppendDynamic(nodes.LocalData()[i]);
}

extern ElementNode::ErrorCode FUN_14269fb20(const ElementNode *, const char *, const ElementNode **, unsigned);
// The array reader receives the element as its first argument and fills the caller's node vector.
// @f4-second-body 0x142662bd0
ElementNode::ErrorCode FUN_142662bd0(const ElementNode *root, const char *key, AccountNodes &output) {
  if (output.first != output.last)
    output.last = output.first;
  output.count = 0;
  const ElementNode *array;
  ElementNode::ErrorCode result = FUN_14269fb20(root, key, &array, 2);
  if (result == ElementNode::Success) {
    const ElementNode *item = array->elements.begin();
    output.Reserve(array->elements.count);
    for (; item != array->elements.end(); ++item)
      output.PushBack(item);
  }
  return result;
}

struct JsonSubString {
  void *data;
  size_t length;
  JsonSubString() : data(0), length(0) {}
};
// Both fixed strings include their own bookkeeping before the string data.
struct AccountId {
  char state[0x48];
};
struct ExternalId {
  char state[0x60];
};
struct ExternalIdAccountInfo {
  AccountId id;
  ExternalId externalId;
};
// The resize call receives the vector base and a 64-bit count.
class AccountList;
extern void FUN_142667220(AccountList *, size_t);
class AccountList : public _impl::FixedVector<ExternalIdAccountInfo, 4, 1,
                                              _impl::StdAllocator<ExternalIdAccountInfo> > {
public:
  explicit AccountList(size_t n) { FUN_142667220(this, n); }
};
template <class T> class UniquePtr {
public:
  T *data;
  void (*release)(T *);
  UniquePtr(T *object, void (*deleter)(T *)) : data(object), release(deleter) {}
  UniquePtr(UniquePtr &&other) : data(other.data), release(other.release) {
    other.data = 0;
    other.release = 0;
  }
  ~UniquePtr() {
    if (release)
      release(data);
  }
  UniquePtr &operator=(UniquePtr &&other) {
    void (*oldRelease)(T *) = release;
    release = other.release;
    other.release = oldRelease;
    T *oldData = data;
    data = other.data;
    other.data = oldData;
    if (oldRelease)
      oldRelease(oldData);
    other.data = 0;
    return *this;
  }
};
typedef UniquePtr<AccountList> OwnedAccounts;
extern void FUN_142662ba0(AccountList *);
// @f4-second-body 0x142662b30
OwnedAccounts FUN_142662b30(AccountList *list) {
  return OwnedAccounts(list, FUN_142662ba0);
}
class BaseCallback {
public:
  char responseHeader[0x10];
  bool completed;
  OwnedAccounts accounts;
  BNetError status;
};

typedef UniquePtr<BaseCallback> RequestResult;
class HttpResponse {
public:
  int transport;
  int status;
};
extern int FUN_142682670(const HttpResponse *);
extern BNetError FUN_142679c70(int, int);
extern bool FUN_142682e30(const HttpResponse *);
extern const ElementNode &FUN_142682760(const HttpResponse &);
extern ElementNode::ErrorCode FUN_1426a0030(const ElementNode *, const char *, JsonSubString &);
// The two substring copies take distinct fixed-string destinations.
extern void FUN_1426629d0(const JsonSubString *, AccountId &);
extern void FUN_142662a80(const JsonSubString *, ExternalId &);
extern void FUN_142664200(ExternalIdAccountInfo *, ExternalIdAccountInfo *, ptrdiff_t);
class ExternalServiceRetrieveAccountRequest {
public:
  virtual ~ExternalServiceRetrieveAccountRequest();
  virtual void Start();
  virtual void Cancel();
  virtual void Complete();
  virtual RequestResult Error(BNetError status);
  virtual void Prepare();
  virtual void LogError(const char *);
  // The response arrives by reference after the request object.
  void FUN_142666610(const HttpResponse &);
  virtual RequestResult ApplyResponse(HttpResponse &&response);

  char requestState[0x22640];
  RequestResult result;
};

// src: PDB 1.10.155
RequestResult ExternalServiceRetrieveAccountRequest::ApplyResponse(HttpResponse &&response) {
  FUN_142666610(response);
  int status = response.status;
  BNetError error = FUN_142679c70(status, FUN_142682670(&response));
  if (FUN_142682e30(&response))
    return Error(error);
  AccountNodes nodes;
  if (FUN_142662bd0(&FUN_142682760(response), "accounts", nodes) != ElementNode::Success) {
    LogError("\"accounts\" not found in response");
    return Error(MissingField);
  }

  OwnedAccounts accounts =
      FUN_142662b30(new (DAT_1465a34b8(sizeof(AccountList))) AccountList(nodes.count));
  AccountList *list = accounts.data;
  for (size_t i = 0; i < nodes.count; ++i) {
    const ElementNode *node = nodes.At(i);
    JsonSubString id;
    if (FUN_1426a0030(node, "account_id", id)) {
      LogError("\"account_id\" not found in \"accounts\"");
      return Error(MissingField);
    }
    JsonSubString externalId;
    if (FUN_1426a0030(node, "external_id", externalId)) {
      LogError("\"external_id\" not found in \"accounts\"");
      return Error(MissingField);
    }
    FUN_1426629d0(&id, list->At(i).id);
    FUN_142662a80(&externalId, list->At(i).externalId);
  }

  ExternalIdAccountInfo *end = list->End();
  ExternalIdAccountInfo *begin = list->Begin();
  FUN_142664200(begin, end, end - begin);
  BaseCallback *data = result.data;
  data->completed = true;
  data->accounts = std::move(accounts);
  result.data->status = error;
  return std::move(result);
}
} // namespace bnet
}   // namespace f4m_142665cf0
