// src/f4staging/f4blk_142640000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x142643170
namespace f4m_142643170 {
void FUN_142642c50(uint32_t error);

void FUN_142643170()
{
    uint32_t error = GetLastError();
    FUN_142642c50(error);
}
}   // namespace f4m_142643170

// @f4 0x142643190
namespace f4m_142643190 {
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();
int FUN_142643380(int socketError);

int FUN_142643190()
{
    return FUN_142643380(WSAGetLastError());
}
}   // namespace f4m_142643190

// @f4 0x142643380
namespace f4m_142643380 {
unsigned __int64 FUN_142643380(int error) {
    const unsigned __int64 socketError = 0x1c000000000000ULL;
    switch (error) {
    case 0: return 0;
    case 6: // WSA_INVALID_HANDLE
        return socketError;
    case 8: // WSA_NOT_ENOUGH_MEMORY
        return socketError + 1;
    case 87: // WSA_INVALID_PARAMETER
        return socketError + 2;
    case 10004: // WSAEINTR
        return socketError + 3;
    case 10013: // WSAEACCES
        return socketError + 4;
    case 10014: // WSAEFAULT
        return socketError + 5;
    case 10022: // WSAEINVAL
        return socketError + 6;
    case 10024: // WSAEMFILE
        return socketError + 7;
    case 10035: // WSAEWOULDBLOCK
        return socketError + 8;
    case 10036: // WSAEINPROGRESS
        return socketError + 9;
    case 10037: // WSAEALREADY
        return socketError + 10;
    case 10038: // WSAENOTSOCK
        return socketError + 11;
    case 10040: // WSAEMSGSIZE
        return socketError + 12;
    case 10041: // WSAEPROTOTYPE
        return socketError + 13;
    case 10043: // WSAEPROTONOSUPPORT
        return socketError + 14;
    case 10044: // WSAESOCKTNOSUPPORT
        return socketError + 15;
    case 10047: // WSAEAFNOSUPPORT
        return socketError + 16;
    case 10048: // WSAEADDRINUSE
        return socketError + 17;
    case 10049: // WSAEADDRNOTAVAIL
        return socketError + 18;
    case 10050: // WSAENETDOWN
        return socketError + 19;
    case 10051: // WSAENETUNREACH
        return socketError + 20;
    case 10053: // WSAECONNABORTED
        return socketError + 21;
    case 10054: // WSAECONNRESET
        return socketError + 22;
    case 10055: // WSAENOBUFS
        return socketError + 23;
    case 10056: // WSAEISCONN
        return socketError + 24;
    case 10060: // WSAETIMEDOUT
        return socketError + 25;
    case 10061: // WSAECONNREFUSED
        return socketError + 26;
    case 10093: // WSANOTINITIALISED
        return socketError + 27;
    case 10104: // WSAEINVALIDPROCTABLE
        return socketError + 28;
    case 10105: // WSAEINVALIDPROVIDER
        return socketError + 29;
    case 10106: // WSAEPROVIDERFAILEDINIT
        return socketError + 30;
    case 10109: // WSATYPE_NOT_FOUND
        return socketError + 31;
    case 11001: // WSAHOST_NOT_FOUND
        return socketError + 32;
    case 11002: // WSATRY_AGAIN
        return socketError + 33;
    case 11003: // WSANO_RECOVERY
        return socketError + 34;
    case 11004: // WSANO_DATA
        return socketError + 35;
    default: return 0x1000000000000ULL;
    }
}
}   // namespace f4m_142643380

// @f4 0x142643670
namespace f4m_142643670 {
// src: RTTI
// bnet::AcquirableFreeLessHeap::AcquirableFreeLessHeap

extern "C" void* (*DAT_1465a34b8)(size_t);

namespace bnet {
    class IHeap {
    public:
        virtual void* allocate(size_t size) = 0;
        virtual void deallocate(void* ptr) = 0;
        virtual ~IHeap() {}
    };

    class FreeLessHeap : public IHeap {
    public:
        FreeLessHeap(size_t capacity)
            : m_buffer(DAT_1465a34b8(capacity))
            , m_capacity(capacity)
            , m_current(m_buffer)
        {
        }
        virtual ~FreeLessHeap();
        virtual void* allocate(size_t size);
        virtual void deallocate(void* ptr);

        void* m_buffer;
        size_t m_capacity;
        void* m_current;
    };

    class AcquirableFreeLessHeap : public IHeap {
    public:
        AcquirableFreeLessHeap(size_t capacity);
        virtual ~AcquirableFreeLessHeap();
        virtual void* allocate(size_t size);
        virtual void deallocate(void* ptr);

        FreeLessHeap m_heap;
        long m_lock;
    };

    AcquirableFreeLessHeap::AcquirableFreeLessHeap(size_t capacity)
        : m_heap(capacity)
    {
        _InterlockedExchange(&m_lock, 0);
    }
}
}   // namespace f4m_142643670

// @f4 0x1426436e0
namespace f4m_1426436e0 {
extern void* DAT_143057c50[];
extern "C" void* (*DAT_1465a34b8)(void*);

struct SubObj { unsigned char pad; ~SubObj(); };

struct FreeLessHeap {
    void** vptr;
    void* heap;
    void* source;
    void* current;
    SubObj sub;

    // src: PC_PDB_2019 0x1426436e0
    FreeLessHeap(void* allocator);
};

FreeLessHeap::FreeLessHeap(void* allocator)
{
    vptr = (void**)DAT_143057c50;
    void* result = DAT_1465a34b8(allocator);
    heap = result;
    source = allocator;
    current = result;
}
}   // namespace f4m_1426436e0

// @f4 0x142643740
namespace f4m_142643740 {
// Memory free callback used by the Bethesda.net heap objects.
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

// src: PDB 1.10.155
class IHeap {
public:
    virtual ~IHeap() {}
};

// src: PDB 1.10.155
class FreeLessHeap : public IHeap {
public:
    virtual ~FreeLessHeap();

private:
    void* m_memory;
};

// src: PDB 1.10.155  ??1FreeLessHeap@bnet@@UEAA@XZ
FreeLessHeap::~FreeLessHeap()
{
    f4m_142643740::DAT_1465a34c0(m_memory);
}

} // namespace bnet
}   // namespace f4m_142643740

// @f4 0x142643780
namespace f4m_142643780 {
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { DAT_1465a34c0(backing); }
};

// src: RTTI
struct __declspec(novtable) AcquirableFreeLessHeap : IHeap {
    FreeLessHeap heap;
    virtual ~AcquirableFreeLessHeap() {}
    AcquirableFreeLessHeap* FUN_142643780(uint32_t flags);
};
}

bnet::AcquirableFreeLessHeap* bnet::AcquirableFreeLessHeap::FUN_142643780(uint32_t flags)
{
    this->AcquirableFreeLessHeap::~AcquirableFreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142643780

// @f4 0x1426437f0
namespace f4m_1426437f0 {
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { DAT_1465a34c0(backing); }
    FreeLessHeap* FUN_1426437f0(uint32_t flags);
};
}

bnet::FreeLessHeap* bnet::FreeLessHeap::FUN_1426437f0(uint32_t flags)
{
    this->FreeLessHeap::~FreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1426437f0

// @f4 0x142643850
namespace f4m_142643850 {
struct HandlerSlot_142643850 {
    void* vtable;   
};

struct DispatchState_142643850 {
    void* unk00;    
    HandlerSlot_142643850* handlerSlot; 
};

void FUN_142643850(DispatchState_142643850* state)
{
    typedef void (*Handler)(HandlerSlot_142643850*);
    Handler handler = static_cast<Handler>(state->handlerSlot->vtable);
    handler(reinterpret_cast<HandlerSlot_142643850*>(reinterpret_cast<char*>(state) + 8));
}
}   // namespace f4m_142643850

// @f4 0x142643860
namespace f4m_142643860 {
extern uint64_t (*DAT_1465a34b8)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_142643860(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 + arg2 <= (value2 + value3))) {
        return DAT_1465a34b8(arg2, arg2, value1 + arg2, value1);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value1 + arg2;
    return value1;
}
}   // namespace f4m_142643860

// @f4 0x142643890
namespace f4m_142643890 {
class FUN_142643890_Interface
{
public:
    virtual void Unk00();
    virtual void Run(); // 0x08
};

// Reasoned: forwards to the interface member at 0x8.
struct FUN_142643890_Owner
{
    void FUN_142643890();

    uint8_t           unk00[0x8];
    FUN_142643890_Interface part; // 0x8
};

void FUN_142643890_Owner::FUN_142643890()
{
    part.Run();
}
}   // namespace f4m_142643890

// @f4 0x1426438a0
namespace f4m_1426438a0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t, uint64_t, uint64_t);

void FUN_1426438a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (arg2 < value1) {
        DAT_1465a34c0(arg2, arg2, value1);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (arg2 < (value2 + value1)) {
        return;
    }
    DAT_1465a34c0(arg2, arg2, value1);
    return;
}
}   // namespace f4m_1426438a0

// @f4 0x1426438d0
namespace f4m_1426438d0 {
// Returns its argument unchanged.
void* FUN_1426438d0(void* object)
{
    return object;
}
}   // namespace f4m_1426438d0

// @f4 0x1426438e0
namespace f4m_1426438e0 {
void* FUN_1426438e0(void* value)
{
    return value;
}
}   // namespace f4m_1426438e0

// @f4 0x1426438f0
namespace f4m_1426438f0 {
// Returns its argument unchanged.
void* FUN_1426438f0(void* object)
{
    return object;
}
}   // namespace f4m_1426438f0

// @f4 0x142643900
namespace f4m_142643900 {
// Returns its argument unchanged.
void* FUN_142643900(void* object)
{
    return object;
}
}   // namespace f4m_142643900

// @f4 0x142643910
namespace f4m_142643910 {
// Returns its argument unchanged.
void* FUN_142643910(void* object)
{
    return object;
}
}   // namespace f4m_142643910

// @f4 0x142643920
namespace f4m_142643920 {
// Returns its argument unchanged.
void* FUN_142643920(void* object)
{
    return object;
}
}   // namespace f4m_142643920

// @f4 0x142643930
namespace f4m_142643930 {
// Returns its argument unchanged.
void* FUN_142643930(void* object)
{
    return object;
}
}   // namespace f4m_142643930

// @f4 0x142643940
namespace f4m_142643940 {
struct Holder_142643940
{
    void* first;        // 0x00
    void* second;       // 0x08
};

void* FUN_14259b740(void* p);

Holder_142643940* FUN_142643940(Holder_142643940* self, void* p)
{
    self->first = p;
    self->second = FUN_14259b740(p);
    return self;
}
}   // namespace f4m_142643940

// @f4 0x142643970
namespace f4m_142643970 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[2048];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue2048 : public FixedString {
public:
    InlineStringValue2048(const InlineStringValue2048& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2048::InlineStringValue2048(const InlineStringValue2048& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_142643970

// @f4 0x1426439f0
namespace f4m_1426439f0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (FUN_142644e60) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426439f0
{
public:
    FixedString_1426439f0(const FixedString_1426439f0& that);

private:
    void FUN_142644e60(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426439f0::FixedString_1426439f0(const FixedString_1426439f0& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142644e60(that.c_str(), that.length());
}
}   // namespace f4m_1426439f0

// @f4 0x142643a70
namespace f4m_142643a70 {
void FUN_14260c570(void* dst, void* src);
void FUN_142645050(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW128 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[128];

    FixedStringW128(FixedStringW128&& other);
};

FixedStringW128::FixedStringW128(FixedStringW128&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        FUN_14260c570(this, &other);
        length = other.length;
    } else {
        FUN_142645050(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_142643a70

// @f4 0x142643b00
namespace f4m_142643b00 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (FUN_142645050) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142643b00
{
public:
    FixedWString_142643b00(const FixedWString_142643b00& that);

private:
    void FUN_142645050(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142643b00::FixedWString_142643b00(const FixedWString_142643b00& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142645050(that.c_str(), that.length());
}
}   // namespace f4m_142643b00

// @f4 0x142643b90
namespace f4m_142643b90 {
void FUN_142643a70(void* apThis);

void* FUN_142643b90(void* apThis)
{
	FUN_142643a70(apThis);
	return apThis;
}
}   // namespace f4m_142643b90

// @f4 0x142643bb0
namespace f4m_142643bb0 {
class FixedWString_142643bb0;
void FUN_142645050(FixedWString_142643bb0* str, const wchar_t* text, size_t len);   // Append

// src: reasoned name, after FixedWString_142643b00 in the shared symbol map and its Append (FUN_142645050, which
// keeps up to 127 characters in the buffer): a wide string with a 128-character buffer that moves to a heap vector
// when it grows past it
class FixedWString_142643bb0
{
public:
    FixedWString_142643bb0(const FixedWString_142643bb0& rhs);
    ~FixedWString_142643bb0();

    const wchar_t* GetString() const { return kHeap.capacity() > 0 ? &kHeap[0] : cBuffer; }

    std::vector<wchar_t> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;             // +18
    wchar_t cBuffer[128];        // +20
};


// src: reasoned (copy constructor)
FixedWString_142643bb0::FixedWString_142643bb0(const FixedWString_142643bb0& rhs) :
    uiLength(0)
{
    cBuffer[0] = 0;
    kHeap.clear();
    size_t len = rhs.uiLength;
    FUN_142645050(this, rhs.GetString(), len);
}
}   // namespace f4m_142643bb0

// @f4 0x142643c40
namespace f4m_142643c40 {
void FUN_142643a70(void* apThis);

void* FUN_142643c40(void* apThis)
{
	FUN_142643a70(apThis);
	return apThis;
}
}   // namespace f4m_142643c40

// @f4 0x142643c60
namespace f4m_142643c60 {
class FixedWString_142643c60;
void FUN_142645050(FixedWString_142643c60* str, const wchar_t* text, size_t len);   // Append

// src: reasoned name, after FixedWString_142643b00 in the shared symbol map and its Append (FUN_142645050, which
// keeps up to 127 characters in the buffer): a wide string with a 128-character buffer that moves to a heap vector
// when it grows past it
class FixedWString_142643c60
{
public:
    FixedWString_142643c60(const FixedWString_142643c60& rhs);
    ~FixedWString_142643c60();

    const wchar_t* GetString() const { ptrdiff_t n = kHeap.capacity(); return n ? kHeap.data() : cBuffer; }

    std::vector<wchar_t> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;             // +18
    wchar_t cBuffer[128];        // +20
};


// src: reasoned (copy constructor)
FixedWString_142643c60::FixedWString_142643c60(const FixedWString_142643c60& rhs) :
    uiLength(0)
{
    cBuffer[0] = 0;
    kHeap.clear();
    size_t len = rhs.uiLength;
    FUN_142645050(this, rhs.GetString(), len);
}
}   // namespace f4m_142643c60

// @f4 0x142643cf0
namespace f4m_142643cf0 {
void FUN_142644aa0(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct Server_FUN_142644180
{
    unsigned char bytes[0xa68];

    Server_FUN_142644180();
    ~Server_FUN_142644180();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_DAT_1425f24f0 : Server_FUN_142644180
{
    using Server_FUN_142644180::Server_FUN_142644180;
    ~ServerElem_DAT_1425f24f0();
};

// src: reasoned - the owner of a 20-entry server array
struct C_142643cf0
{
    ServerElem_DAT_1425f24f0 m_servers[20];

    C_142643cf0(__int64 source);
};

C_142643cf0::C_142643cf0(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        FUN_142644aa0(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace f4m_142643cf0

// @f4 0x142643d80
namespace f4m_142643d80 {
void FUN_142644b70(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct Server_FUN_142644180
{
    unsigned char bytes[0xa68];

    Server_FUN_142644180();
    ~Server_FUN_142644180();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_DAT_1425f24f0 : Server_FUN_142644180
{
    using Server_FUN_142644180::Server_FUN_142644180;
    ~ServerElem_DAT_1425f24f0();
};

// src: reasoned - the owner of a 20-entry server array
struct C_142643d80
{
    ServerElem_DAT_1425f24f0 m_servers[20];

    C_142643d80(__int64 source);
};

C_142643d80::C_142643d80(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        FUN_142644b70(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace f4m_142643d80

// @f4 0x142643e10
namespace f4m_142643e10 {
extern const char DAT_142c4bb83[];   // empty string

unsigned __int64 FUN_14259b740(const char* apText);   // strlen
void FUN_142644180(void* apInfo);   // ConnectionInfo::ConnectionInfo
void FUN_1425f24f0(void* apInfo);   // ConnectionInfo::~ConnectionInfo
void FUN_142937244(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));   // eh vector constructor iterator
void FUN_1429372a8(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDestructor)(void*));   // eh vector destructor iterator

// The server's name as wide text.
class FixedWString_142645630 {
public:
    void AssignChar_142645630(const char* apText, unsigned __int64 auiLength);
};

// The game's unnamed ConnectionInfo constructor is at 0x142644180 and its unnamed destructor is at
// 0x1425f24f0; the namespace names make the compiler's constructor and destructor symbols resolve to them.
namespace _FUN_142644180 {
    struct ConnectionInfoBase {
        ConnectionInfoBase();
        unsigned char m_000[0x120];             // 0x000
        FixedWString_142645630 m_name;          // 0x120
        unsigned char m_121[0xa68 - 0x121];
    };
}

namespace _FUN_1425f24f0 {
    struct ConnectionInfo : public _FUN_142644180::ConnectionInfoBase {
        using _FUN_142644180::ConnectionInfoBase::ConnectionInfoBase;
        ~ConnectionInfo();
    };
}

namespace bnet {

// The services the library talks to.
enum class BNetServer {
    Count = 20
};

// src: PDB 1.10.155
// How to reach one server (0xa68 bytes).
typedef _FUN_1425f24f0::ConnectionInfo ConnectionInfo;

void FUN_142645ad0(const char* apHost, unsigned short ausProtocol, unsigned int auiPort, const char* apPath, ConnectionInfo* apInfo);
void FUN_1426458d0(const char* apHost, unsigned short ausProtocol, const char* apPath, ConnectionInfo* apInfo);

// One server as the configuration gives it (0x230 bytes).
struct ServerInfoEntry {
    char acHost[0x110];                     // 0x000
    char acName[0x100];                     // 0x110
    unsigned short usProtocol;              // 0x210
    unsigned int uiPort;                    // 0x214
    bool bHasPort;                          // 0x218
    unsigned char m_219[0x230 - 0x219];
};

// src: PDB 1.10.155
struct ServerInfo {
    unsigned char m_00[0x10];               // 0x00
    ServerInfoEntry kServers[20];           // 0x10
};

// The connection of every server, made from the configuration.
class ServerConnections {
public:
    explicit ServerConnections(const ServerInfo& arInfo);

private:
    ConnectionInfo m_kServers[20];
};

}   // namespace bnet

using namespace bnet;

// src: reasoned name 0x142643e10: makes the connection of every server from the configuration (ConnectionInfo.cpp).
ServerConnections::ServerConnections(const ServerInfo& arInfo)
{
    for (unsigned __int64 i = 0; i < static_cast<unsigned __int64>(BNetServer::Count); ++i) {
        const ServerInfoEntry& kEntry = arInfo.kServers[i];
        BNetServer server = static_cast<BNetServer>(i);
        if (kEntry.bHasPort) {
            unsigned int uiPort = kEntry.uiPort;
            unsigned short usProtocol = kEntry.usProtocol;
#line 200 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString_142645630* pName = &kInfo.m_name;
            pName->AssignChar_142645630(kEntry.acName, FUN_14259b740(kEntry.acName) + 1);
            FUN_142645ad0(kEntry.acHost, usProtocol, uiPort, DAT_142c4bb83, &kInfo);
        } else {
            unsigned short usProtocol = kEntry.usProtocol;
#line 195 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString_142645630* pName = &kInfo.m_name;
            pName->AssignChar_142645630(kEntry.acName, FUN_14259b740(kEntry.acName) + 1);
            FUN_1426458d0(kEntry.acHost, usProtocol, DAT_142c4bb83, &kInfo);
        }
    }
}
}   // namespace f4m_142643e10

// @f4 0x142643f80
namespace f4m_142643f80 {
// FixedString: bnet's string with a 0x800-character inline buffer (0x142644e60 is its Append).
class FixedStringBase
{
	public:
		// Q14: the header and the buffer's terminator are cleared as one block, then the cursor is reset from the data pointer
		FixedStringBase() { memset( this, 0, 0x21 ); pCur = pData; }
		~FixedStringBase();

		char* pData;          // 00
		char* pCur;           // 08
		char* pEnd;           // 10
		volatile size_t uiLength;      // 18 (Q14: read where the source reads it, before the data pointer is chosen)
		char acBuffer[0x80];  // 20
};

class FixedString : public FixedStringBase
{
	public:
		// Q14: the length is taken first and kept in a local, so the load precedes the buffer test of c_str()
		FixedString( const FixedString& arOther )
		{
			size_t uiLength = arOther.uiLength;
			Append( arOther.c_str(), uiLength );
		}
		~FixedString();

		const char* c_str() const { return pEnd == pData ? acBuffer : pData; }
		size_t length() const { return uiLength; }
		void Append( const char* apText, size_t auiLength );
};

namespace bnet
{
	struct FixedStringW128
	{
		FixedStringW128( FixedStringW128&& arOther );
		~FixedStringW128();

		uint8_t unk000[0x120];   // 000
	};
}

// A wide name whose constructor forwards to bnet::FixedStringW128's move constructor.
struct LabelT : bnet::FixedStringW128
{
	LabelT( bnet::FixedStringW128&& arOther )
		: bnet::FixedStringW128( static_cast<bnet::FixedStringW128&&>( arOther ) )
	{
	}
	~LabelT();
};

// A record of two wide names, three small values and a narrow string (0x142643f80 is its move constructor).
// src: reasoned name: the struct whose copy constructor the map binds at 0x142644040
struct IdentityRecord_142644040
{
	IdentityRecord_142644040( IdentityRecord_142644040&& arOther );

	bnet::FixedStringW128 Name;        // 000
	LabelT Label;                      // 120
	uint16_t usValue;                  // 240
	uint8_t ucValue;                   // 242
	uint32_t uiValue;                  // 244
	FixedString Text;                  // 248
};

// src: map size match 0x142643f80
IdentityRecord_142644040::IdentityRecord_142644040( IdentityRecord_142644040&& arOther )
	: Name( static_cast<bnet::FixedStringW128&&>( arOther.Name ) )
	, Label( static_cast<bnet::FixedStringW128&&>( arOther.Label ) )
	, usValue( arOther.usValue )
	, ucValue( arOther.ucValue )
	, uiValue( arOther.uiValue )
	, Text( arOther.Text )
{
}
}   // namespace f4m_142643f80
