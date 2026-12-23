// src/f4staging/f4blk_1425a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>

// @f4 0x1425ae1f0
namespace f4m_1425ae1f0 {
namespace FUN_1425a7e40 { struct Base { Base(uint64_t,uint64_t,uint32_t); }; }
struct Held_1425ae1f0 {
    uint64_t value;
    Held_1425ae1f0() : value(0) {}
};
// Two slots that are emptied when the client goes away.
struct UserSlot_1425ae1f0
{
    UserSlot_1425ae1f0() : p(0) {}
    ~UserSlot_1425ae1f0() { p = 0; }
    void* p;
    char text[0x100];
};
struct HeaderSlot_1425ae1f0
{
    HeaderSlot_1425ae1f0() : p(0) {}
    ~HeaderSlot_1425ae1f0() { p = 0; }
    void* p;
    char text[0x80];
};
struct OptionalTimeout_1425ae1f0
{
    OptionalTimeout_1425ae1f0(const __int64& aValue) : hasValue(true) { value = aValue; }
    ~OptionalTimeout_1425ae1f0() { if (hasValue) hasValue = false; }
    __int64 value;
    bool hasValue;
};
struct Object_1425ae1f0 : FUN_1425a7e40::Base {
    uint64_t unk00; uint64_t unk08; Held_1425ae1f0 unk10; uint64_t unk18;
    uint32_t unk20; uint32_t unk24; void (*unk28)(); uint32_t unk30; uint32_t unk34;
    UserSlot_1425ae1f0 unk38; HeaderSlot_1425ae1f0 unk140;
    uint32_t unk1c8; uint16_t unk1cc; uint8_t unk1ce[0xa]; uint64_t unk1d8;
    uint8_t unk1e0; uint8_t unk1e1[0xf]; uint8_t unk1f0; uint8_t unk1f1[0x7];
    OptionalTimeout_1425ae1f0 unk1f8; uint32_t unk208;
    uint8_t unk20c[0xc]; uint64_t unk218; uint8_t unk220; uint8_t unk221[0x10f];
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint32_t unk350;

    Object_1425ae1f0(uint64_t a2, uint64_t a3, uint32_t a4, uint8_t a5);
};
extern __int64 DAT_1438b0ad8;
void FUN_14259b490();
uint32_t FUN_1425de020();
void FUN_1425ae720(void* self);

Object_1425ae1f0::Object_1425ae1f0(uint64_t a2, uint64_t a3, uint32_t a4, uint8_t a5) : FUN_1425a7e40::Base(a2,a3,a4),
      unk18(a3), unk20(2), unk28(FUN_14259b490), unk30(a4), unk1c8(10), unk1cc(0), unk1d8(0),
      unk1f8((unk1e0 = 0, unk1f0 = a5, DAT_1438b0ad8)), unk208(226), unk218(0)
{
    unk220 = 0;
    unk330 = 0;
    unk338 = 0;
    unk340 = 0;
    unk348 = 0;
    unk350 = FUN_1425de020();
    FUN_1425ae720(this);
    unk10.value = 0;
}
}   // namespace f4m_1425ae1f0

// @f4 0x1425ae2f0
namespace f4m_1425ae2f0 {
// src: reasoned. A bnet client-settings object: logging callback/level, a 30 s timeout read from a global default,
// and a few buffers, set up by its constructor; no name is known, so the class keeps its FUN_ address.
// Field names other than the logging callback and the timeout are guesses from their initial values.

// The base part's constructor and destructor (not yet named).
void FUN_1425a7e70(void* apThis);

// The owned request handle; released by its destructor.
struct RequestHandle_1425ae2f0
{
    RequestHandle_1425ae2f0() : p(0) {}

    void* p;
};

// Logging callback (prints "(%s, line %d ) %s : %s").
void FUN_14259b490(const char* apFile, int aLine, const char* apFunc, const char* apMessage);

int FUN_1425de020();                    // returns the default protocol version
extern __int64 DAT_1438b0ad8;           // default timeout (ms)

struct ClientBase_1425ae2f0
{
    ClientBase_1425ae2f0() { FUN_1425a7e70(this); }

    void* pImpl;      // 00
    void* pOwner;     // 08
};

// Two slots that are emptied when the client goes away.
struct UserSlot_1425ae2f0
{
    UserSlot_1425ae2f0() : p(0) {}
    ~UserSlot_1425ae2f0() { p = 0; }
    void* p;
    char text[0x100];
};
struct HeaderSlot_1425ae2f0
{
    HeaderSlot_1425ae2f0() : p(0) {}
    ~HeaderSlot_1425ae2f0() { p = 0; }
    void* p;
    char text[0x80];
};
struct OptionalTimeout_1425ae2f0
{
    OptionalTimeout_1425ae2f0(const __int64& aValue) : hasValue(true) { value = aValue; }
    ~OptionalTimeout_1425ae2f0() { if (hasValue) hasValue = false; }
    __int64 value;
    bool hasValue;
};
class FUN_1425ae2f0_Client : public ClientBase_1425ae2f0
{
public:
    FUN_1425ae2f0_Client();
    void FUN_1425ae720();   // resets the connection state

    RequestHandle_1425ae2f0 request;                      // 010
    void* pResponse;                                      // 018
    int logTarget;                                        // 020
    void (*pLogCallback)(const char*, int, const char*, const char*);   // 028
    int logLevel;                                         // 030
    UserSlot_1425ae2f0 url;                               // 038
    HeaderSlot_1425ae2f0 host;                            // 140
    int maxRedirects;                                     // 1c8
    short port;                                           // 1cc
    char unknown1ce[0x1d8 - 0x1ce];
    void* pProxy;                                         // 1d8
    char proxyName[0x10];                                 // 1e0
    char proxyUser[0x8];                                  // 1f0
    OptionalTimeout_1425ae2f0 timeout;                    // 1f8
    int bufferSize;                                       // 208
    char unknown20c[0x218 - 0x20c];
    void* pCertificate;                                   // 218
    char certificatePath[0x330 - 0x220];                  // 220
    void* pCallbacks[4];                                  // 330
    int protocolVersion;                                  // 350
};

// src: reasoned 0x1425ae2f0
FUN_1425ae2f0_Client::FUN_1425ae2f0_Client()
    : pResponse(0), logTarget(2), pLogCallback(FUN_14259b490), logLevel(4), maxRedirects(10), port(0), pProxy(0),
      timeout((proxyName[0] = 0, proxyUser[0] = 0, DAT_1438b0ad8)), bufferSize(0xe2), pCertificate(0)
{
    certificatePath[0] = 0;
    pCallbacks[0] = 0;
    pCallbacks[1] = 0;
    pCallbacks[2] = 0;
    pCallbacks[3] = 0;
    protocolVersion = FUN_1425de020();
    FUN_1425ae720();
    request.p = 0;
}
}   // namespace f4m_1425ae2f0

// @f4 0x1425ae430
namespace f4m_1425ae430 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Arg1* FUN_1425ae430(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apArg1->u0 = auiArg0;
	apArg1->u8 = auiArg2;
	return apArg1;
}
}   // namespace f4m_1425ae430

// @f4 0x1425ae440
namespace f4m_1425ae440 {
// std::bitset<20>::test  // src: PDB 1.10.155

namespace std { __declspec(dllimport) void __cdecl _Xout_of_range(const char* msg); }

struct bitset20 {
    unsigned long _Array[1];
    __declspec(noreturn) void _Xran() const;
    bool test(unsigned __int64 pos) const;
};

__declspec(noreturn) inline void bitset20::_Xran() const
{
    std::_Xout_of_range("invalid bitset<N> position");
}

bool bitset20::test(unsigned __int64 pos) const
{
    if (0x14 <= pos)
        _Xran();
    return (_Array[pos / 32] & (1u << pos % 32)) != 0;
}
}   // namespace f4m_1425ae440

// @f4 0x1425ae4a0
namespace f4m_1425ae4a0 {
// std::bitset<20>::reference: the set and the bit position.
struct Reference_1425ae4a0
{
    bool FUN_1425ae4a0() const; // operator bool

    std::bitset<20>* bits;     // 0x00
    size_t           position; // 0x08
};

bool Reference_1425ae4a0::FUN_1425ae4a0() const
{
    return bits->test(position);
}
}   // namespace f4m_1425ae4a0

// @f4 0x1425ae510
namespace f4m_1425ae510 {
// src: bitset<20> scan; reports whether any flag bit is set.
struct FlagSet20 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    std::bitset<20> flags;

    bool FUN_1425ae510();
};

bool FlagSet20::FUN_1425ae510()
{
    bool found = false;
    for (int i = 0; !found && i < 20; ++i)
        found = flags.test(i);
    return found;
}
}   // namespace f4m_1425ae510

// @f4 0x1425ae590
namespace f4m_1425ae590 {
struct Object_1425ae590
{
    bool FUN_1425ae590(int position) const;

    uint8_t        unk00[0x14];
    std::bitset<20> flags; // 0x14
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object_1425ae590::FUN_1425ae590(int position) const
{
    return flags.test(position);
}
}   // namespace f4m_1425ae590

// @f4 0x1425ae610
namespace f4m_1425ae610 {
struct InlineBufferPair {
    uint64_t state00;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint32_t requestedCount;
};

void FUN_1425ae720(InlineBufferPair* buffers);

InlineBufferPair* FUN_1425ae610(InlineBufferPair* buffers, uint32_t count)
{
    buffers->requestedCount = count;
    FUN_1425ae720(buffers);
    return buffers;
}
}   // namespace f4m_1425ae610

// @f4 0x1425ae640
namespace f4m_1425ae640 {
struct BitsetOwner;

struct FlagBitset : std::bitset<20> {
    std::bitset<20>::reference FUN_1425ae430(size_t aPos);
};

extern void FUN_1425ae7c0(BitsetOwner* apOwner, int aIndex);

struct BitsetOwner {
    uint64_t unk00;
    uint64_t unk08;
    FlagBitset m_bits;
    std::bitset<20> m_savedBits;

    BitsetOwner* FUN_1425ae640(int aIndex, bool abValue);
};

BitsetOwner* BitsetOwner::FUN_1425ae640(int aIndex, bool abValue) {
    m_bits.set(static_cast<size_t>(aIndex), abValue);
    m_savedBits.reset();
    m_savedBits = m_bits;
    for (size_t i = 0; i < 20; ++i) {
        if (m_bits.FUN_1425ae430(i)) {
            FUN_1425ae7c0(this, static_cast<int>(i));
        }
    }
    return this;
}
}   // namespace f4m_1425ae640

// @f4 0x1425ae720
namespace f4m_1425ae720 {
extern uint64_t DAT_1465a31d8;
extern uint32_t DAT_1465a31e4;

// Element types whose default constructor copies a global default value.
struct Element8_1425ae720
{
    uint64_t uiValue;
    Element8_1425ae720() : uiValue(DAT_1465a31d8) {}
};

struct Element4_1425ae720
{
    uint32_t uiValue;
    Element4_1425ae720() : uiValue(DAT_1465a31e4) {}
};

// Fixed-capacity array: a size followed by inline storage for N elements.
template <class T, size_t N>
struct FixedArray_1425ae720
{
    size_t uiSize;
    T data[N];

    // Grows by default-constructing the new elements (only up to the capacity), or shrinks by lowering the size.
    void Resize(size_t auiNewSize)
    {
        if (auiNewSize > uiSize)
        {
            if (auiNewSize <= N)
            {
                for (size_t i = uiSize; i < auiNewSize; ++i)
                    new (&data[i]) T;
                uiSize = auiNewSize;
            }
        }
        else
        {
            uiSize = auiNewSize;
        }
    }
};

struct Table_1425ae720
{
    uint8_t unk00[0x30];
    uint32_t uiCount;                                     // 30
    FixedArray_1425ae720<Element8_1425ae720, 32> kArray8; // 38
    FixedArray_1425ae720<Element4_1425ae720, 32> kArray4; // 140

    void ResizeArraysToCount();
};

// src: reasoned name (resizes both fixed arrays to the shared count at +0x30)
void Table_1425ae720::ResizeArraysToCount()
{
    kArray8.Resize(uiCount);
    kArray4.Resize(uiCount);
}
}   // namespace f4m_1425ae720

// @f4 0x1425ae7c0
namespace f4m_1425ae7c0 {
std::bitset<20> FUN_1425e6b60();

// stand-in for the std::bitset<20> whose operator[] was not inlined
struct FlagBits : public std::bitset<20> {
    reference FUN_1425ae430(size_t pos);
};

struct Target_1425ae7c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    FlagBits bits;

    void FUN_1425ae7c0(uint32_t index);
};

void Target_1425ae7c0::FUN_1425ae7c0(uint32_t)
{
    std::bitset<20> newBits = FUN_1425e6b60();
    if (newBits.any()) {
        for (size_t i = 0; i < 20; ++i) {
            if (newBits.test(i) && !bits.FUN_1425ae430(i))
                FUN_1425ae7c0((uint32_t)i);
        }
        bits |= newBits;
    }
}
}   // namespace f4m_1425ae7c0

// @f4 0x1425ae8f0
namespace f4m_1425ae8f0 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message); // src: the msvcp import
}

// std::bitset<N>::_Xran: throws out_of_range.
__declspec(noreturn) void FUN_1425ae8f0()
{
    std::_Xout_of_range("invalid bitset<N> position");
}
}   // namespace f4m_1425ae8f0

// @f4 0x1425aea90
namespace f4m_1425aea90 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xout_of_range(const char*); }

struct Bitset20 {
    Bitset20& FUN_1425aea90(size_t position, bool value);

    uint32_t words[1];
};

// src: VS2012 <bitset> (bitset<20>::set(pos, val))
Bitset20& Bitset20::FUN_1425aea90(size_t position, bool value) {
    if (20 <= position) {
        std::_Xout_of_range("invalid bitset<N> position");
    }
    if (value) {
        words[position / 32] |= static_cast<uint32_t>(1) << position % 32;
    } else {
        words[position / 32] &= ~(static_cast<uint32_t>(1) << position % 32);
    }
    return *this;
}
}   // namespace f4m_1425aea90

// @f4 0x1425aebb0
namespace f4m_1425aebb0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425aee80(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425aebb0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425aee80);
}
}   // namespace f4m_1425aebb0

// @f4 0x1425aebe0
namespace f4m_1425aebe0 {
extern "C" {
    extern const void* const DAT_143038530[];
    extern const void* const DAT_1430430a0[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425aebb0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425aebe0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425aebe0 {
    size_t status;
    uint64_t state;
    RespText_1425aebe0<0x208> textBuf;
    RespText_1425aebe0<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425aebe0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp_1425aebe0 resp;

    CallbackBase_1425aebe0(const CallbackBase_1425aebe0& o)
        : vtbl(DAT_143038530), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425aebe0 : CallbackBase_1425aebe0 {
    DerivedCB_1425aebe0(const CallbackBase_1425aebe0& o)
        : CallbackBase_1425aebe0(o)
    {
        vtbl = DAT_1430430a0;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425aebe0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425aebe0(const CallbackBase_1425aebe0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425aebe0::CallbackHandle_1425aebe0(const CallbackBase_1425aebe0* src, void* a3, void* a4)
{
    FUN_1425aebb0(this, new (src, a3, a4, 0) DerivedCB_1425aebe0(*src));
}
}   // namespace f4m_1425aebe0

// @f4 0x1425aec80
namespace f4m_1425aec80 {
extern "C" {
    extern const void* const DAT_143038530[];
    extern const void* const DAT_1430430a0[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425aebb0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425aec80 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425aec80 {
    size_t status;
    uint64_t state;
    RespText_1425aec80<0x208> textBuf;
    RespText_1425aec80<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425aec80 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp_1425aec80 resp;

    CallbackBase_1425aec80(const CallbackBase_1425aec80& o)
        : vtbl(DAT_143038530), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425aec80 : CallbackBase_1425aec80 {
    DerivedCB_1425aec80(const CallbackBase_1425aec80& o)
        : CallbackBase_1425aec80(o)
    {
        vtbl = DAT_1430430a0;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425aec80 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425aec80(const CallbackBase_1425aec80* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425aec80::CallbackHandle_1425aec80(const CallbackBase_1425aec80* src, void* a3, void* a4)
{
    FUN_1425aebb0(this, new (src, a3, a4, 0) DerivedCB_1425aec80(*src));
}
}   // namespace f4m_1425aec80

// @f4 0x1425aed20
namespace f4m_1425aed20 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425aeeb0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425aed20(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425aeeb0);
}
}   // namespace f4m_1425aed20

// @f4 0x1425aed90
namespace f4m_1425aed90 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425aed90(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aed90

// @f4 0x1425aedc0
namespace f4m_1425aedc0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425aedc0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aedc0

// @f4 0x1425aedf0
namespace f4m_1425aedf0 {
void FUN_1425afa20(void* object);

extern void (*DAT_1465a34c0)(void*);

void FUN_1425aedf0(void* object)
{
    if (object == NULL)
        return;
    FUN_1425afa20(object);
    DAT_1465a34c0(object);
}
}   // namespace f4m_1425aedf0

// @f4 0x1425aee20
namespace f4m_1425aee20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425aee20(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aee20

// @f4 0x1425aee50
namespace f4m_1425aee50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425aee50(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aee50

// @f4 0x1425aee80
namespace f4m_1425aee80 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425aee80(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aee80

// @f4 0x1425aeeb0
namespace f4m_1425aeeb0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425aeeb0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aeeb0

// @f4 0x1425aeee0
namespace f4m_1425aeee0 {
// bnet's allocation hooks
extern void* (*DAT_1465a34b8)(unsigned __int64 uiSize);
extern void (*DAT_1465a34c0)(void* pMemory);

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE = 0
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x200> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();

        static void* operator new(unsigned __int64 uiSize) { return DAT_1465a34b8(uiSize); }
        static void operator delete(void* pMemory) { DAT_1465a34c0(pMemory); }
    };

    struct CallbackTarget
    {
        CallbackTarget(const CallbackTarget& rhs) : pOwner(rhs.pOwner), bActive(rhs.bActive) {}

        void* pOwner;
        bool bActive;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        // copies only the target; the result and reply start empty
        Callback(const Callback& rhs) : kTarget(rhs.kTarget) {}
        virtual Callback* Clone() const;

        CallbackTarget kTarget;
        Result kResult;

        // the request's reply: a copy starts with none
        struct Reply
        {
            Reply() : pUserData(0) {}

            void* pUserData;
            Response kResponse;
        } kReply;
    };

    class EmptyTerminationCB : public Callback<BNetError, HttpResponseInfo>
    {
    public:
        virtual Callback<BNetError, HttpResponseInfo>* Clone() const;
    };

    // 0x1425aeee0
    Callback<BNetError, HttpResponseInfo>* EmptyTerminationCB::Clone() const
    {
        return new EmptyTerminationCB(*this);
    }
}
}   // namespace f4m_1425aeee0

// @f4 0x1425aef50
namespace f4m_1425aef50 {
// bnet's allocation hooks
extern void* (*DAT_1465a34b8)(unsigned __int64 uiSize);
extern void (*DAT_1465a34c0)(void* pMemory);

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE = 0
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x200> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();

        static void* operator new(unsigned __int64 uiSize) { return DAT_1465a34b8(uiSize); }
        static void operator delete(void* pMemory) { DAT_1465a34c0(pMemory); }
    };

    struct CallbackTarget
    {
        CallbackTarget(const CallbackTarget& rhs) : pOwner(rhs.pOwner), bActive(rhs.bActive) {}

        void* pOwner;
        bool bActive;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        // copies only the target; the result and reply start empty
        Callback(const Callback& rhs) : kTarget(rhs.kTarget) {}
        virtual Callback* FUN_1425aef50() const;

        CallbackTarget kTarget;
        Result kResult;

        // the request's reply: a copy starts with none
        struct Reply
        {
            Reply() : pUserData(0) {}

            void* pUserData;
            Response kResponse;
        } kReply;
    };

    class EmptyTerminationCB : public Callback<BNetError, HttpResponseInfo>
    {
    public:
        virtual Callback<BNetError, HttpResponseInfo>* FUN_1425aef50() const;
    };

    // 0x1425aef50
    Callback<BNetError, HttpResponseInfo>* EmptyTerminationCB::FUN_1425aef50() const
    {
        return new EmptyTerminationCB(*this);
    }
}
}   // namespace f4m_1425aef50

// @f4 0x1425aefc0
namespace f4m_1425aefc0 {
extern "C" { extern void* const DAT_1465a34b8; }

// src: placement-new with out-of-line throwing ctor (FUN_1425f9730)
namespace FUN_1425f9730 {
struct Obj {
  Obj(void*, int, void*, void*, void*, void*, void*);
};
}

void* FUN_1425aefc0(void* a1, int* a2, void* a3, void* a4, void* a5, void* a6, void** a7) {
  return new (((void* (*)(size_t))DAT_1465a34b8)(0x1c820))
      FUN_1425f9730::Obj(a1, *a2, a3, a4, a5, a6, *a7);
}
}   // namespace f4m_1425aefc0
