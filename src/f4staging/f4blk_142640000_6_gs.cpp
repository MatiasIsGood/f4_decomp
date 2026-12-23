// src/f4staging/f4blk_142640000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>
#include <cstdint>

// @f4 0x142646b60
namespace f4m_142646b60 {
extern void (*DAT_1465a34c0)(void *);
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern void FUN_142577820(int, const char *, ...);
extern size_t FUN_14259b740(const char *);
extern size_t FUN_14259b760(const wchar_t *);

namespace bnet {
template <class T> class HeapAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef HeapAllocator<U> other;
  };
  HeapAllocator() {}
  template <class U> HeapAllocator(const HeapAllocator<U> &) {}
  T *allocate(size_t count);
  void deallocate(T *memory, size_t) { DAT_1465a34c0(memory); }
};

struct FixedString;
extern void FUN_142594590(FixedString *, const char *, size_t);
extern void FUN_142620720(FixedString *, const wchar_t *, size_t);
// The storage of an empty string.
struct StringStorage {
  std::vector<char, HeapAllocator<char>> heap;
  size_t length;
  char buffer[256];

  StringStorage() : length(0) {
    buffer[0] = 0;
    heap.clear();
  }
};
struct FixedString : StringStorage {
  const char *data() const { return heap.capacity() ? heap.data() : buffer; }
  FixedString() {}
  void append(const char *text) {
    FUN_142594590(this, text, FUN_14259b740(text));
  }
  FixedString(const wchar_t *text) {
    FUN_142620720(this, text, FUN_14259b760(text) + 1);
  }
  void append(const FixedString &text) {
    FUN_142594590(this, text.data(), text.length);
  }
};
struct StatusMessage {
  size_t capacity, length;
  char buffer[256];
  void assign(const char *text);
};
extern void FUN_14257a330(StatusMessage *, const char *, size_t);
__forceinline void StatusMessage::assign(const char *text) {
  length = 0;
  buffer[0] = 0;
  if (!text) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
      FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
    return;
  }
  FUN_14257a330(this, text, FUN_14259b740(text));
}
struct EndpointConfig;
struct HttpConnection {
  void *session;
  void *handle;
  unsigned char secure;
  uint64_t FUN_14267d280(const EndpointConfig &, unsigned *);
};
struct EndpointConfig {
  std::vector<wchar_t, HeapAllocator<wchar_t>> heap;
  size_t length;
  wchar_t name[256];
  char connectionData[0x20];
  unsigned short port;
  unsigned char secure;
  int state;
  const wchar_t *address() const {
    return heap.capacity() > 0 ? heap.data() : name;
  }
};
struct Endpoint {
  EndpointConfig config;
  char requestData[0xa68 - 0x248];
  HttpConnection connection;
};
struct EndpointCollection {
  std::vector<Endpoint, HeapAllocator<Endpoint>> endpoints;
  size_t count;
  Endpoint local[20];
  Endpoint *begin() { return !endpoints.empty() ? endpoints.data() : local; }
  Endpoint *end() {
    return !endpoints.empty() ? endpoints.data() + count : local + count;
  }
};
struct ConnectionJob {
  virtual ~ConnectionJob();
  virtual void start();
  virtual void cancel();
  virtual void update();
  virtual void report(uint64_t);
  char jobState[0x178];
  EndpointCollection connections;
  char service[0xd46c - 0x1a0 - 20 * 0xa80];
  unsigned options;
  uint64_t lastError;
  StatusMessage message;
};
extern void FUN_142642880(ConnectionJob *);

} // namespace bnet
void FUN_142646b60(bnet::ConnectionJob *job) {
  using namespace bnet;
  FUN_142642880(job);
  for (Endpoint *p = job->connections.begin(), *end = job->connections.end();
       p != end; ++p) {
    if (p->config.state != 0)
      continue;
    uint64_t error = p->connection.FUN_14267d280(p->config, &job->options);
    if (error) {
      job->report(error);
      FixedString message;
      message.append("Could not connect to ");
      message.append(FixedString(p->config.address()));
      const char *text = message.data();
      job->lastError = error;
      job->message.assign(text);
    }
  }
}
}   // namespace f4m_142646b60

// @f4 0x142646db0
namespace f4m_142646db0 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString: the heap vector, the length and the characters in place.
template <unsigned N>
struct Text_142646db0 {
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// The map's IdentityRecord (0xa68 bytes): its strings; the copy constructor is out of line.
struct IdentityRecord_142644040 {
    IdentityRecord_142644040(const IdentityRecord_142644040& arOther);

    Text_142646db0<0x100> kFirst;    // 0x000
    Text_142646db0<0x100> kSecond;   // 0x120
    unsigned __int64 uiValue;        // 0x240
    Text_142646db0<0x800> kThird;    // 0x248
};

unsigned char* InitializeFields0And8And10_14267d1c0(unsigned char* apFields);   // the map's name for the extra part's constructor
void FUN_14267d1d0(unsigned char* apFields);                                      // its destructor

// The extra part of an entry: three fields, built and released out of line.
struct EntryExtra_142646db0 {
    EntryExtra_142646db0() { InitializeFields0And8And10_14267d1c0(reinterpret_cast<unsigned char*>(this)); }
    ~EntryExtra_142646db0() { FUN_14267d1d0(reinterpret_cast<unsigned char*>(this)); }

    void* apFields[3];
};

// One 0xa80-byte entry: the identity and its extra part.
struct IdentityEntry_142646db0 {
    explicit IdentityEntry_142646db0(const IdentityRecord_142644040& arRecord) : kRecord(arRecord) {}

    IdentityRecord_142644040 kRecord;   // 0x000
    EntryExtra_142646db0 kExtra;        // 0xa68
};

bool FUN_142644d60(const IdentityEntry_142646db0* apEntry, const IdentityRecord_142644040& arRecord);   // whether the entry is the identity

// A FixedVector of entries: the heap vector, the count and the entries in place.
struct EntryVector_142646db0 {
    IdentityEntry_142646db0& operator[](unsigned __int64 auiIndex) { return !kHeap.empty() ? kHeap[auiIndex] : acStatic[auiIndex]; }
    unsigned __int64 size() const { return uiCount; }
    void FUN_142647920(const IdentityEntry_142646db0& arEntry);   // push_back

    std::vector<IdentityEntry_142646db0, bnet::_impl::StdAllocator<IdentityEntry_142646db0> > kHeap;
    unsigned __int64 uiCount;
    IdentityEntry_142646db0 acStatic[1];
};

// The owner of the identity list.
struct IdentityList_142646db0 {
    unsigned __int64 FUN_142646db0(const IdentityRecord_142644040& arRecord);

    unsigned char acHeader[0x180];
    EntryVector_142646db0 kEntries;   // 0x180
};

// src: reasoned name 0x142646db0: the index of the entry for an identity, added at the end when it is new.
unsigned __int64 IdentityList_142646db0::FUN_142646db0(const IdentityRecord_142644040& arRecord) {
    for (unsigned __int64 i = 0; i < kEntries.size(); ++i) {
        if (FUN_142644d60(&kEntries[i], arRecord))
            return i;
    }
    kEntries.FUN_142647920(IdentityEntry_142646db0(arRecord));
    return kEntries.size() - 1;
}
}   // namespace f4m_142646db0

// @f4 0x142646f20
namespace f4m_142646f20 {
struct ConnectionItem_142646f20
{
    uint8_t unk00[0xa68];
    void* target;
    uint8_t unkA70[0x10];
};

struct LookupResult_142646f20
{
    uint32_t id;
    uint8_t flag;
};

struct ConnectionHolder_142646f20
{
    virtual bool unk00(int index) = 0;
    ConnectionItem_142646f20* begin;
    ConnectionItem_142646f20* end;
    uint64_t unk18;
    uint64_t unk20;
    ConnectionItem_142646f20 inlineElements[1];
    uint8_t unkAA8[0xc788];
    uint64_t indexArray[1];
};

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;

extern "C" LookupResult_142646f20* FUN_1425f4790(void* context, uint64_t* out);
extern "C" void FUN_1425ee650(int level, const char* message);

static inline void logWarning_142646f20(const char* message)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
        FUN_1425ee650(5, message);
}

static inline ConnectionItem_142646f20* findItem_142646f20(ConnectionHolder_142646f20* holder, uint64_t itemIndex)
{
    if (holder->begin != holder->end)
        return holder->begin + itemIndex;
    return holder->inlineElements + itemIndex;
}

void* FUN_142646f20(ConnectionHolder_142646f20* holder, uint32_t checkId, int index)
{
    uint8_t local[8];
    LookupResult_142646f20* info = FUN_1425f4790((uint8_t*)holder - 0x178, (uint64_t*)local);

    bool bad = true;
    if (info->flag)
        bad = (checkId != info->id);
    if (bad)
        logWarning_142646f20("Getting connection from another thread");

    if (!holder->unk00(index))
    {
        logWarning_142646f20("Server not activated");
        return &findItem_142646f20(holder, 0)->target;
    }
    else
    {
        uint64_t itemIndex = holder->indexArray[index];
        return &findItem_142646f20(holder, itemIndex)->target;
    }
}
}   // namespace f4m_142646f20
