// src/f4staging/f4blk_142670000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x14267f250
namespace f4m_14267f250 {
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern void FUN_142577820(int, const char*, ...);
extern size_t FUN_14259b740(const char*);
extern size_t FUN_14259b760(const wchar_t*);

namespace bnet {
class FixedWideString;
extern void FUN_14267ef10(FixedWideString*, const wchar_t*, size_t);
extern void FUN_14260edc0(FixedWideString*, const char*, size_t);
extern void FUN_14260c570(FixedWideString*, const FixedWideString&);
template<class T> class HeapAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef HeapAllocator<U> other; };
    HeapAllocator() {}
    template<class U> HeapAllocator(const HeapAllocator<U>&) {}
    T* allocate(size_t count);
    void deallocate(T* memory, size_t) { DAT_1465a34c0(memory); }
};
class FixedWideString {
    std::vector<wchar_t, HeapAllocator<wchar_t> > heap;
public:
    size_t length;
    wchar_t buffer[2000];
    bool hasHeapStorage() const { return heap.capacity() > 0; }
    const wchar_t* data() const { return hasHeapStorage() ? heap.data() : buffer; }
    FixedWideString(const wchar_t* text) : length(0) {
        buffer[0] = 0;
        heap.clear();
        if (!text) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
            return;
        }
        FUN_14267ef10(this, text, FUN_14259b760(text));
    }
    FixedWideString(const char* text) : length(0) {
        buffer[0] = 0;
        heap.clear();
        FUN_14260edc0(this, text, FUN_14259b740(text) + 1);
    }
    FixedWideString(const FixedWideString& rhs) : length(0) {
        buffer[0] = 0;
        heap.clear();
        if (rhs.hasHeapStorage()) {
            FUN_14260c570(this, rhs);
            length = rhs.length;
        } else {
            FUN_14267ef10(this, rhs.buffer, rhs.length);
        }
    }
    void append(const FixedWideString& rhs) { FUN_14267ef10(this, rhs.data(), rhs.length); }
};
struct ContentLocation {
    char metadata[0x120];
    FixedWideString root;
};
class ContentProvider {
public:
    virtual ~ContentProvider();
    virtual unsigned count() const = 0;
    virtual const ContentLocation& location(unsigned index) const = 0;
};
}
bnet::FixedWideString FUN_14267f250(const bnet::ContentProvider* provider, unsigned index, const char* name) {
    if (provider) {
        bnet::FixedWideString path(provider->location(index).root.data());
        path.append(bnet::FixedWideString(name));
        return path;
    }
    return bnet::FixedWideString(name);
}
}   // namespace f4m_14267f250

// @f4 0x14267f5a0
namespace f4m_14267f5a0 {
namespace bnet {
// src: RTTI ".?AVIHttpConnectionProvider@bnet@@"; slot names are reasoned.
struct IHttpConnectionProvider {
    virtual bool CanConnect(uint32_t id) = 0;
    virtual void* Connect(uint32_t argument, uint32_t id) = 0;
};
}

// Wide string with 0x80 characters of inline storage; the heap vector is used once it has capacity.
struct FixedStringW128_14267f5a0 {
    wchar_t* pBegin;
    wchar_t* pLast;
    wchar_t* pEnd;
    uint64_t length;
    wchar_t inlineText[0x80];
};

// Narrow string with 0x800 characters of inline storage (Append caps it at 0x7ff).
struct FixedString2048_14267f5a0 {
    char* pBegin;
    char* pLast;
    char* pEnd;
    uint64_t length;
    char inlineText[0x800];
};

struct HttpServer_14267f5a0;
void FUN_142644180(HttpServer_14267f5a0* server);
void FUN_1425f24f0(HttpServer_14267f5a0* server);

// Server address filled from the url text and handed to WinHttpConnect, 0xa70 bytes.
struct HttpServer_14267f5a0 {
    FixedStringW128_14267f5a0 host;     // +0x000, server name for WinHttpConnect
    FixedStringW128_14267f5a0 text120;  // +0x120, meaning unknown
    uint16_t port;                      // +0x240
    uint8_t secure;                     // +0x242, copied to the connection
    uint32_t uiUnknown244;              // meaning unknown
    FixedString2048_14267f5a0 path;     // +0x248, filled by FixedString Append
    uint64_t uiUnknownA68;              // meaning unknown
    HttpServer_14267f5a0() { FUN_142644180(this); }
    ~HttpServer_14267f5a0() { FUN_1425f24f0(this); }
};

struct Connection_14267f5a0 {
    uint64_t uiUnknown00;       // meaning unknown
};

struct Object_14267f5a0 {
    uint64_t uiUnknown00;
    uint32_t id;
    uint8_t useProvider;
    uint8_t ucUnknown0D;
    uint16_t usUnknown0E;
    char* urlBegin;             // +0x10, url text (narrow string with 0x80 inline characters)
    char* urlLast;
    char* urlEnd;
    uint64_t urlLength;
    char urlInline[0x80];       // +0x30
    uint8_t useUrl;
    uint8_t ucUnknownB1;
    uint16_t usUnknownB2;
    uint32_t uiUnknownB4;
    uint16_t port;
    uint16_t usUnknownBA;
    uint32_t uiUnknownBC;
    uint64_t uiUnknownC0;
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    uint64_t uiUnknownD8;
    uint64_t uiUnknownE0;
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    uint64_t uiUnknownF8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint64_t uiUnknown118;
    uint64_t uiUnknown120;
    uint64_t uiUnknown128;
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    bnet::IHttpConnectionProvider* provider;
    uint64_t source170;
    Connection_14267f5a0 connection;
    uint64_t field180;
    uint64_t uiUnknown188;
    uint64_t status;
};

extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_142c4bb83[];

void FUN_1425ee650(int level, const char* message);
void FUN_1426458d0(const char* url, uint16_t port, const char* format, HttpServer_14267f5a0* server);
void* FUN_14267d280(Connection_14267f5a0* connection, HttpServer_14267f5a0* server, uint64_t* source);

// src: reasoned from STRING "No connection provider or Url provided" and the WinHttpConnect callee
void* GetHttpConnection(Object_14267f5a0* self, uint32_t argument)
{
    if (self->provider && self->useProvider)
    {
        if (!self->provider->CanConnect(self->id))
        {
            self->status = 0x1000000000001ULL;
            return 0;
        }
        return self->provider->Connect(argument, self->id);
    }

    if (!self->useUrl)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
            FUN_1425ee650(5, "No connection provider or Url provided");
        self->status = 0x1000000000003ULL;
        return 0;
    }

    if (self->field180 == 0)
    {
        HttpServer_14267f5a0 server;
        const char* url = self->urlEnd == self->urlBegin ? self->urlInline : self->urlBegin;
        FUN_1426458d0(url, self->port, DAT_142c4bb83, &server);
        self->status = (uint64_t)FUN_14267d280(&self->connection, &server, &self->source170);
        if (self->status != 0)
            return 0;
    }
    return &self->connection;
}
}   // namespace f4m_14267f5a0

// @f4 0x14267fdd0
namespace f4m_14267fdd0 {
extern char DAT_142ec4358[8];
extern char DAT_142ec4360[8];
extern uint8_t DAT_142ec4368;

// src: PC_PDB_2019 0x14267fdd0
bool FUN_14267fdd0(const void* src, size_t len, void* dst, size_t dstSize)
{
    char table[17];
    memcpy(table, DAT_142ec4358, 8);
    memcpy(table + 8, DAT_142ec4360, 8);
    table[16] = static_cast<char>(DAT_142ec4368);

    if (dstSize < len * 2) {
        return false;
    }

    const uint8_t* s = static_cast<const uint8_t*>(src);
    uint8_t* d = static_cast<uint8_t*>(dst);

    for (size_t i = 0; i < len; ++i) {
        uint8_t b = s[i];
        d[i * 2] = static_cast<uint8_t>(table[b >> 4]);
        d[i * 2 + 1] = static_cast<uint8_t>(table[b & 0x0F]);
    }

    return true;
}
}   // namespace f4m_14267fdd0
