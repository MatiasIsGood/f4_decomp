// src/f4staging/f4blk_142600000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>

// @f4 0x1426068e0
namespace f4m_1426068e0 {
extern void (*DAT_1465a34c0)(void*);

struct FixedFormatBuffer
{
    char* allocated;
    char* writeHead;
    char* allocationEnd;
    size_t length;
    char inlineBuffer[0x710];

    ~FixedFormatBuffer()
    {
        if (allocated)
            DAT_1465a34c0(allocated);
    }

    const char* GetText() const
    {
        if (allocationEnd != allocated)
            return allocated;
        return inlineBuffer;
    }
};

FixedFormatBuffer FUN_142674d40(int value);

// The growing half of the text, emptied as it is made.
struct TextBytes
{
    TextBytes() : length(0), failed(false) { bytes.clear(); }

    std::vector<char> bytes;
    size_t length;
    bool failed;
};

class DynamicTextBuffer : private TextBytes
{
public:
    DynamicTextBuffer(int value);
    void FUN_1426074b0(const char* text, size_t length);

private:
    void Clear()
    {
        length = 0;
        failed = false;
        bytes.clear();
    }

    void Assign(const FixedFormatBuffer& text)
    {
        Clear();
        const size_t textLength = text.length;
        const char* contents = text.GetText();
        FUN_1426074b0(contents, textLength);
    }
};

// src: reasoned from the decimal formatter and buffer initialization
DynamicTextBuffer::DynamicTextBuffer(int value)
{
    Assign(FUN_142674d40(value));
}
}   // namespace f4m_1426068e0

// @f4 0x1426069a0
namespace f4m_1426069a0 {
extern void (*DAT_1465a34c0)(void* object);

struct Buffer_1426069a0
{
    void* data;
    uint8_t unk08[8];
    void* bufferPtr;
    uint8_t unk18[8];
    uint8_t buffer[0x710];

    void* Get() const
    {
        void* value = data;
        if (bufferPtr == value)
            value = (void*)buffer;
        return value;
    }

    ~Buffer_1426069a0()
    {
        if (data)
            DAT_1465a34c0(data);
    }
};

void FUN_142675480(void* object, void* data, void* source, void* extra);
void FUN_142675300(void* object, void* data);
Buffer_1426069a0 FUN_142674cd0(void* source);
void FUN_142607250(void* object, void* value);

void FUN_1426069a0(void* object, void* data, void* source, void* extra)
{
    FUN_142675480(object, data, source, extra);
    FUN_142675300(object, data);

    FUN_142607250(object, FUN_142674cd0(source).Get());
}
}   // namespace f4m_1426069a0

// @f4 0x142606a30
namespace f4m_142606a30 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void FUN_142675480(void* self);
void FUN_142675300(void* self, void* a);
void FUN_142607250(void* self, const char* s);

struct Text_142674f30;
Text_142674f30 FUN_142674f30(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_142674f30
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_142674f30()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void FUN_142606a30(void* self, void* a, __int64 v)
{
    FUN_142675480(self);
    FUN_142675300(self, a);
    FUN_142607250(self, FUN_142674f30(v).c_str());
}
}   // namespace f4m_142606a30

// @f4 0x142606ac0
namespace f4m_142606ac0 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void FUN_142675480(void* self);
void FUN_142675300(void* self, void* a);
void FUN_142607250(void* self, const char* s);

struct Text_142685a00;
Text_142685a00 FUN_1426068e0(int v, int b);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_142685a00
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_142685a00()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void FUN_142606ac0(void* self, void* a, int v)
{
    FUN_142675480(self);
    FUN_142675300(self, a);
    FUN_142607250(self, FUN_1426068e0(v, 0).c_str());
}
}   // namespace f4m_142606ac0

// @f4 0x142606b50
namespace f4m_142606b50 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void FUN_142675480(void* self);
void FUN_142675300(void* self, void* a);
void FUN_142607250(void* self, const char* s);

struct Text_1426750a0;
Text_1426750a0 FUN_1426750a0(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_1426750a0
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_1426750a0()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void FUN_142606b50(void* self, void* a, __int64 v)
{
    FUN_142675480(self);
    FUN_142675300(self, a);
    FUN_142607250(self, FUN_1426750a0(v).c_str());
}
}   // namespace f4m_142606b50

// @f4 0x142606be0
namespace f4m_142606be0 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void FUN_142675480(void* self);
void FUN_142675300(void* self, void* a);
void FUN_142607250(void* self, const char* s);

struct Text_1426750f0;
Text_1426750f0 FUN_1426750f0(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_1426750f0
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_1426750f0()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void FUN_142606be0(void* self, void* a, __int64 v)
{
    FUN_142675480(self);
    FUN_142675300(self, a);
    FUN_142607250(self, FUN_1426750f0(v).c_str());
}
}   // namespace f4m_142606be0

// @f4 0x142606f50
namespace f4m_142606f50 {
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

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N, bool B1, bool B2, class A>
class FixedString {
public:
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, A> kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Writes JSON text.
class JsonBuilder {
public:
    void AddSeparator();   // the comma before the next member
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String_142606f50;
typedef bnet::_impl::JsonBuilder JsonBuilder;

struct Context_142606f50;

// The settings the context returns (only the members read here).
struct ContextObject_142606f50
{
    uint8_t unk00[0x80];
    char acGameVersion[0x5b0];        // 0x080
    uint32_t uiPlatformId;            // 0x630
};

// The telemetry service (only the members read here).
struct Telemetry_142606f50
{
    uint8_t unk00[0x1c769];
    uint8_t ucEnvironment;            // 0x1c769
    String_142606f50 kSessionId;      // 0x1c770
};

extern Telemetry_142606f50* DAT_1466a3978;
extern const char DAT_142c4bb83[];

// A point in time, passed by value.
struct TimeValue_142606f50 { uint64_t uiValue; };

void FUN_14264ae70(TimeValue_142606f50 akTime, uint64_t* apSeconds, uint64_t* apMilliseconds);   // splits a time into seconds and milliseconds
ContextObject_142606f50* FUN_14264bc40(const Context_142606f50* apContext);                     // the context's settings
void FUN_142675d90(JsonBuilder* apBuilder, const char* apKey);                                    // opens an object member
void FUN_142606a30(JsonBuilder* apBuilder, const char* apKey, const char* apValue);               // adds a string member
void FUN_142606be0(JsonBuilder* apBuilder, const char* apKey, const char* apValue);               // adds the product id member
void FUN_142606ac0(JsonBuilder* apBuilder, const char* apKey, uint32_t auiValue);                 // adds a number member
void FUN_142606b50(JsonBuilder* apBuilder, const char* apKey, uint64_t auiValue);                 // adds a 64-bit number member
void FUN_142675300(JsonBuilder* apBuilder, const char* apKey);                                    // writes a member's key
void FUN_142607250(JsonBuilder* apBuilder, const char* apValue);                                  // writes a string value
void FUN_142676060(JsonBuilder* apBuilder);                                                       // closes the object
const char* FUN_142607670(uint8_t aucEnvironment);                                                // the environment's name
String_142606f50 FUN_142674cd0(int aiValue);                                                      // the text of an absent value ("null")

// src: reasoned name, 0x142606f50. Writes the "header" object of a telemetry event.
void FUN_142606f50(const Context_142606f50* apContext, JsonBuilder* apBuilder, uint64_t auiEventType,
                   const char* apProductId, TimeValue_142606f50 akTime)
{
    uint8_t ucEnvironment = DAT_1466a3978->ucEnvironment;
    uint64_t uiMilliseconds;
    uint64_t uiSeconds;
    FUN_14264ae70(akTime, &uiSeconds, &uiMilliseconds);
    ContextObject_142606f50* pObject = FUN_14264bc40(apContext);

    FUN_142675d90(apBuilder, "header");

    const char* pEventType;
    switch (auiEventType)
    {
    case 0: pEventType = "game_start"; break;
    case 1: pEventType = "game_stop"; break;
    case 2: pEventType = "login"; break;
    case 3: pEventType = "logout"; break;
    case 4: pEventType = "game_heartbeat"; break;
    default: pEventType = DAT_142c4bb83; break;
    }
    FUN_142606a30(apBuilder, "event_type", pEventType);
    FUN_142606be0(apBuilder, "product_id", apProductId);
    FUN_142606a30(apBuilder, "environment", FUN_142607670(ucEnvironment));
    FUN_142606ac0(apBuilder, "platform_id",
                  FUN_14264bc40(apContext)->uiPlatformId ? FUN_14264bc40(apContext)->uiPlatformId : 1);
    FUN_142606a30(apBuilder, "game_version", pObject->acGameVersion);

    apBuilder->AddSeparator();
    FUN_142675300(apBuilder, "player_ip");
    FUN_142607250(apBuilder, FUN_142674cd0(0).c_str());
    apBuilder->AddSeparator();
    FUN_142675300(apBuilder, "server_ip");
    FUN_142607250(apBuilder, FUN_142674cd0(0).c_str());
    apBuilder->AddSeparator();
    FUN_142675300(apBuilder, "server_source");
    FUN_142607250(apBuilder, FUN_142674cd0(0).c_str());
    apBuilder->AddSeparator();
    FUN_142675300(apBuilder, "server_version");
    FUN_142607250(apBuilder, FUN_142674cd0(0).c_str());

    FUN_142606b50(apBuilder, "timestamp", uiSeconds);
    FUN_142606b50(apBuilder, "timestamp_ms", uiMilliseconds);
    FUN_142606a30(apBuilder, "session_id", DAT_1466a3978->kSessionId.c_str());
    FUN_142676060(apBuilder);
}
}   // namespace f4m_142606f50
