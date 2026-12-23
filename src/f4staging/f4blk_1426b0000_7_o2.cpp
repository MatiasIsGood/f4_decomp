// src/f4staging/f4blk_1426b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <windows.h>
#include <winhttp.h>

// @f4 0x1426b7120
namespace f4m_1426b7120 {
struct HttpHeader_1426b6fa0 { char data[0x2040]; };

struct HeaderList_1426b6fa0 {
    HttpHeader_1426b6fa0* heapData;
    HttpHeader_1426b6fa0* heapEnd;
    unsigned long long pad10;
    unsigned long long count;
    HttpHeader_1426b6fa0 inlineData[1];

    HttpHeader_1426b6fa0* begin() { return heapData != heapEnd ? heapData : inlineData; }
    HttpHeader_1426b6fa0* end() { return heapData != heapEnd ? heapData + count : inlineData + count; }
};

struct Request_1426b6fa0 {
    char pad[0x1198];
    HeaderList_1426b6fa0 headers;
};

struct WinHttpTransport_1426b6fa0 {
    char pad[0x48];
    Request_1426b6fa0* request;
};

bool WinHttpTransport_AddHeader(WinHttpTransport_1426b6fa0* transport, const HttpHeader_1426b6fa0* header);

bool FUN_1426b7120(WinHttpTransport_1426b6fa0* transport)
{
    HeaderList_1426b6fa0* list = &transport->request->headers;
    HttpHeader_1426b6fa0* it = list->begin();
    HttpHeader_1426b6fa0* end = list->end();
    for (; it != end; ++it) {
        if (!WinHttpTransport_AddHeader(transport, it))
            return false;
    }
    return true;
}
}   // namespace f4m_1426b7120

// @f4 0x1426b7200
namespace f4m_1426b7200 {
// Tries to take the shared lock (state from FUN_1426d8cc0, flag at +0x28) once: on success the state records the
// current holder (+0x20 = +0x10). Returns whether this object holds it (remembered at +0x60). Real names unknown.

struct SharedState1426b7200
{
    bool TryLock() { return _InterlockedExchange(&locked, 1) == 0; }

    char unk00[0x10];
    void* current;        // 10
    char unk18[0x20 - 0x18];
    void* holder;         // 20
    long locked;          // 28
};

SharedState1426b7200* FUN_1426d8cc0();

struct Locker1426b7200
{
    bool TryAcquire();

    char unk00[0x60];
    bool acquired;   // 60
};

bool Locker1426b7200::TryAcquire()
{
    if (!acquired) {
        acquired = FUN_1426d8cc0()->TryLock();
        if (acquired) {
            SharedState1426b7200* state = FUN_1426d8cc0();
            state->holder = state->current;
        }
    }
    return acquired;
}
}   // namespace f4m_1426b7200

// @f4 0x1426b7280
namespace f4m_1426b7280 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_1426b7280;

struct DynArray_1426b7280;
extern void FUN_142598ad0(DynArray_1426b7280* self, size_t count);
extern void FUN_142598ce0(DynArray_1426b7280* self, size_t count);

static inline void Construct_1426b7280(Elem_1426b7280* dst, const Elem_1426b7280& src) { if (dst) *dst = src; }

struct DynArray_1426b7280 {
    Elem_1426b7280* m_first;
    Elem_1426b7280* m_last;
    Elem_1426b7280* m_end;
    size_t m_inlineSize;
    Elem_1426b7280 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b7280::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598ad0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426b7280& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142598ce0(this, 1);
            }
            Construct_1426b7280(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142598ce0(this, 1);
            }
            Construct_1426b7280(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426b7280

// @f4 0x1426b7360
namespace f4m_1426b7360 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_1426b7360;

struct DynArray_1426b7360;
extern void FUN_14261e710(DynArray_1426b7360* self, size_t count);
extern void FUN_14261e7a0(DynArray_1426b7360* self, size_t count);

static inline void Construct_1426b7360(Elem_1426b7360* dst, const Elem_1426b7360& src) { if (dst) *dst = src; }

struct DynArray_1426b7360 {
    Elem_1426b7360* m_first;
    Elem_1426b7360* m_last;
    Elem_1426b7360* m_end;
    size_t m_inlineSize;
    Elem_1426b7360 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b7360::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14261e710(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426b7360& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7360(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7360(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426b7360

// @f4 0x1426b7440
namespace f4m_1426b7440 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_1426b7440;

struct DynArray_1426b7440;
extern void FUN_14261e710(DynArray_1426b7440* self, size_t count);
extern void FUN_14261e7a0(DynArray_1426b7440* self, size_t count);

static inline void Construct_1426b7440(Elem_1426b7440* dst, const Elem_1426b7440& src) { if (dst) *dst = src; }

struct DynArray_1426b7440 {
    Elem_1426b7440* m_first;
    Elem_1426b7440* m_last;
    Elem_1426b7440* m_end;
    size_t m_inlineSize;
    Elem_1426b7440 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b7440::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14261e710(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426b7440& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7440(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7440(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426b7440

// @f4 0x1426b7520
namespace f4m_1426b7520 {
extern "C" void* DAT_142c18230;
extern "C" void* DAT_142c17560;
extern "C" void FUN_1426b6f30(void* self);

struct Cls_1426b7520 {
    uint8_t unk00[0x78];
    void* handle;
    volatile long unk80;
    uint8_t unk84[8];
    volatile long unk8c;
    uint32_t unk90;
};

extern "C" void FUN_1426b7520(Cls_1426b7520* self)
{
    if (self->handle != nullptr) {
        long old = _InterlockedExchange(&self->unk80, 1);
        if (old == 0) {
            typedef int(__stdcall* CloseFn)(void*);
            int ok = reinterpret_cast<CloseFn>(DAT_142c18230)(self->handle);
            if (ok != 0) {
                return;
                _InterlockedExchange(&self->unk8c, 0);
            }
            typedef uint32_t(__stdcall* ErrFn)();
            uint32_t err = reinterpret_cast<ErrFn>(DAT_142c17560)();
            if (self->unk90 == 0 && err != 0) {
                self->unk90 = err;
                FUN_1426b6f30(self);
            }
            _InterlockedExchange(&self->unk8c, 0);
        }
    }
}
}   // namespace f4m_1426b7520

// @f4 0x1426b7580
namespace f4m_1426b7580 {
uint32_t FUN_1426b7580(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x84);
}
}   // namespace f4m_1426b7580

// @f4 0x1426b7900
namespace f4m_1426b7900 {
namespace bnet {

// src: RTTI
class BaseHttpRequest {
public:
    virtual void UnmappedVirtual0();
    virtual void UnmappedVirtual1();
    virtual void UnmappedVirtual2();
    virtual void UnmappedVirtual3();
    virtual void UnmappedVirtual4();
    virtual const char* GetSetupErrorDetails(int first, int second); // src: setup error message
    virtual void UnmappedVirtual6();
    virtual void UnmappedVirtual7();
    virtual void UnmappedVirtual8();
    virtual void UnmappedVirtual9();
    virtual void UnmappedVirtual10();
    virtual const wchar_t* GetRequestTarget(); // src: setup error message

    // Unmapped request state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    int method; // src: request label lookup
};

// src: RTTI
class WinHttpTransport {
public:
    virtual void UnmappedVirtual0();
    virtual void StartRequest(); // src: checks setup status before dispatching the request

private:
    int64_t setupError; // src: setup error message
    // Unmapped transport state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    int64_t dispatchStatus; // src: status saved before dispatch
    uint64_t : 64;
    BaseHttpRequest* request; // src: setup error message
};

} // namespace bnet

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const wchar_t* const DAT_1438bb3d8[];

void FUN_1426d8c50(bnet::WinHttpTransport* transport);
void FUN_1426b8630(bnet::WinHttpTransport* transport);
const char* FUN_142679dc0(int64_t error);
void FUN_1425ee650(int level, const char* format, ...);

void bnet::WinHttpTransport::StartRequest()
{
    FUN_1426d8c50(this);
    if (_InterlockedOr64(&setupError, 0) != 0) {
        if (!DAT_1465a22c8 || DAT_1438b09d4 > 1 || DAT_1438b09d8 < 0) {
            return;
        }
        BaseHttpRequest* currentRequest = request;
        const wchar_t* methodName = DAT_1438bb3d8[currentRequest->method];
        const int64_t error = _InterlockedOr64(&setupError, 0);
        FUN_1425ee650(1, "Setup error %s in request [%ls %ls]: %s",
                      FUN_142679dc0(error), methodName,
                      currentRequest->GetRequestTarget(),
                      currentRequest->GetSetupErrorDetails(0, 0));
    } else {
        dispatchStatus = _InterlockedOr64(&setupError, 0);
        FUN_1426b8630(this);
    }
}
}   // namespace f4m_1426b7900

// @f4 0x1426b7a40
namespace f4m_1426b7a40 {
class Source_1426b7a40 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual char* Base();  // slot 9
};
struct Object_1426b7a40 {
    char pad00[0x48];
    Source_1426b7a40* source;  // 48
};

// Address of 32 KB page index in the source's memory.
char* FUN_1426b7a40(Object_1426b7a40* object, size_t index)
{
    return object->source->Base() + (index << 15);
}
}   // namespace f4m_1426b7a40

// @f4 0x1426b7a60
namespace f4m_1426b7a60 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual uint64_t unknown050();
};

struct Container
{
    uint8_t unknown000[0x48];
    Object* object;
};

uint64_t FUN_1426b7a60(Container* container)
{
    Object* object = container->object;
    uint64_t flags = object->unknown050();
    uint64_t above = (flags & 0x7fff) > 0;
    uint64_t value = object->unknown050();
    return (value >> 0xf) + above;
}
}   // namespace f4m_1426b7a60

// @f4 0x1426b7aa0
namespace f4m_1426b7aa0 {
// Where the data comes from; its eleventh virtual function reports the total size in bytes.
class DataSource {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual uint64_t GetSize() throw();
};

// The number of 0x8000-byte blocks needed for everything in the source.
static uint64_t CountBlocks(DataSource* source) throw()
{
    return (source->GetSize() >> 15) + ((source->GetSize() & 0x7FFF) > 0 ? 1 : 0);
}

struct BlockReader {
    uint32_t FUN_1426b7aa0(uint64_t block) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    DataSource* source;
};

// The size of the given block: nothing past the end, what is left over for the last block, a full block otherwise.
uint32_t BlockReader::FUN_1426b7aa0(uint64_t block) throw()
{
    uint64_t count = CountBlocks(source);
    if (block >= count) {
        return 0;
    }
    if (block == count - 1) {
        uint32_t rest = static_cast<uint32_t>(source->GetSize()) & 0x7FFF;
        if (rest == 0) {
            rest = 0x8000;
        }
        return rest;
    }
    return 0x8000;
}
}   // namespace f4m_1426b7aa0

// @f4 0x1426b7b90
namespace f4m_1426b7b90 {
template <class T>
inline const T& Min_1426b7b90(const T& a, const T& b) { return b < a ? b : a; }

class Provider_1426b7b90
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual uint64_t GetValue();    // slot 10 (+0x50)
};

class Transport_1426b7b90
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool IsDone();          // slot 5 (+0x28)
};

class Secondary_1426b7b90
{
public:
    float FUN_1426b7b90();

    char pad00[0x30];
    Provider_1426b7b90* provider;   // 0x30
    char pad38[0x2fc8];
    uint64_t counter;               // 0x3000
};

float Secondary_1426b7b90::FUN_1426b7b90()
{
    Transport_1426b7b90* primary = (Transport_1426b7b90*)((char*)this - 0x18);
    float result = 0.0f;
    if (primary->IsDone())
        result = 1.0f;
    else if (provider->GetValue())
    {
        uint64_t c = counter;
        float maxRatio = 0.99f;
        float ratio = (float)c / (float)provider->GetValue();
        result = Min_1426b7b90(ratio, maxRatio);
    }
    return result;
}
}   // namespace f4m_1426b7b90

// @f4 0x1426b7cf0
namespace f4m_1426b7cf0 {
struct Source
{
    uint8_t pad0[0x68];
    uint64_t value; // +0x68
    uint8_t hasValue; // +0x70
};

struct Dest
{
    uint64_t value; // +0x0
    uint8_t hasValue; // +0x8
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

Dest* FUN_1426b7cf0(Source* src, Dest* dst)
{
    ZeroCell cell;
    cell.value = 0;
    dst->hasValue = src->hasValue;
    if (src->hasValue)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace f4m_1426b7cf0

// @f4 0x1426b7dc0
namespace f4m_1426b7dc0 {
struct Cls_1426b7dc0 {
    void* vtable;
    uint8_t unk08[0x30];
    void* unk38;
    uint8_t unk40[0x18];
    void* unk58;
};

struct Cls_1426b7dc0_arg {
    void* vtable;
};

extern "C" void* FUN_1426b7dc0(Cls_1426b7dc0* self, Cls_1426b7dc0_arg** arg)
{
    void* obj = *reinterpret_cast<void**>(arg);
    void** vtbl = *reinterpret_cast<void***>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(vtbl[3])(obj);
    self->unk38 = result;
    void* obj2 = *reinterpret_cast<void**>(arg);
    void** vtbl2 = *reinterpret_cast<void***>(obj2);
    void* result2 = reinterpret_cast<void*(*)(void*)>(vtbl2[3])(obj2);
    if (result2 != nullptr) {
        void* obj3 = *reinterpret_cast<void**>(arg);
        void** vtbl3 = *reinterpret_cast<void***>(obj3);
        void* result3 = reinterpret_cast<void*(*)(void*)>(vtbl3[3])(obj3);
        void** selfVtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, void*)>(selfVtbl[4])(self, result3);
    }
    void* p = self->unk58;
    if (p != nullptr) {
        void** vtbl4 = *reinterpret_cast<void***>(p);
        return reinterpret_cast<void*(*)(void*, void*)>(vtbl4[3])(p, arg);
    }
    void* obj4 = *reinterpret_cast<void**>(arg);
    void** vtbl5 = *reinterpret_cast<void***>(obj4);
    return reinterpret_cast<void*(*)(void*)>(vtbl5[1])(obj4);
}
}   // namespace f4m_1426b7dc0

// @f4 0x1426b7e40
namespace f4m_1426b7e40 {
extern "C" __declspec(dllimport) int __stdcall WinHttpReadData(void* request, void* buffer, unsigned long toRead, unsigned long* bytesRead);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

// bnet-style fixed string: std::vector<char> storage + length + inline buffer (see work/0x14268e6f0)
class FixedString_1426b7e40
{
public:
    void FUN_1426b94a0(size_t len);     // Resize
    char* data() { return m_data.empty() ? m_buffer : &m_data[0]; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

struct HttpRequest_1426b7e40
{
    char pad0[0x78];
    void* request;                      // 0x78
    char pad80[0x90 - 0x80];
    uint32_t error;                     // 0x90
    char pad94[0x1058 - 0x94];
    FixedString_1426b7e40 response;     // 0x1058

    void FUN_1426b6f30();               // finish
    void FUN_1426b7e40(uint32_t count);
};

void HttpRequest_1426b7e40::FUN_1426b7e40(uint32_t count)
{
    if (count == 0)
    {
        FUN_1426b6f30();
        return;
    }
    size_t offset = response.length();
    response.FUN_1426b94a0(offset + count);
    if (!WinHttpReadData(request, response.data() + offset, count, 0))
    {
        unsigned long err = GetLastError();
        if (error == 0 && err != 0)
        {
            error = err;
            FUN_1426b6f30();
        }
    }
}
}   // namespace f4m_1426b7e40

// @f4 0x1426b7f00
namespace f4m_1426b7f00 {
// bnet::impl::Vector<uchar, StdAllocator<uchar>>: begin, end, capacity end.
struct uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;

    void _Reserve(uint64_t uiCount);
};

// Byte buffer: inline storage while the vector is empty, the vector after it grows (guessed layout).
struct ByteVector_1426b7f00 : uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint64_t uiSize;
    uint8_t aInline[0xFA0];     // FUN_1426b9540 switches to the vector above 0xFA0 bytes
};

// Http request wrapper (guessed name); only the fields this function touches are named.
struct HttpRequest_1426b7f00 {
    uint64_t uiUnknown00;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    HINTERNET hRequest;
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    uint32_t uiError;
    uint32_t uiUnknown94;       // meaning unknown
    ByteVector_1426b7f00 kHeaders;
};

void FUN_1426b6f30(HttpRequest_1426b7f00* pRequest);
void FUN_1426b9540(ByteVector_1426b7f00* pVector, uint64_t uiLength);

// src: reasoned: the WinHttp status callback calls it for WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE (0x20000)
void HttpRequest_OnHeadersAvailable(HttpRequest_1426b7f00* pRequest)
{
    ByteVector_1426b7f00* pBuffer = &pRequest->kHeaders;

    // Clear the header buffer, then append one zero byte.
    uint8_t* pBegin = pBuffer->pBegin;
    if (pBegin != pBuffer->pEnd)
        pBuffer->pEnd = pBegin;
    uint8_t* pEnd = pBuffer->pEnd;
    pBuffer->uiSize = 0;
    uint8_t ucValue = 0;

    if (pBegin != pEnd) {
        uint8_t* pValue = &ucValue;
        if (pValue >= pEnd || pBegin > pValue) {
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = ucValue;
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        } else {
            // The value lives inside the vector: keep its offset across a reallocation.
            ptrdiff_t iOffset = pValue - pBegin;
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = *(pBuffer->pBegin + iOffset);
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        }
    } else {
        uint8_t* pDest = pBuffer->aInline;
        if (pDest)
            *pDest = ucValue;
        ++pBuffer->uiSize;
    }

    DWORD uiLength = 0;
    WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, WINHTTP_NO_OUTPUT_BUFFER, &uiLength, WINHTTP_NO_HEADER_INDEX);
    DWORD uiLastError = GetLastError();
    if (uiLastError != ERROR_INSUFFICIENT_BUFFER && pRequest->uiError == 0 && uiLastError != 0) {
        pRequest->uiError = uiLastError;
        FUN_1426b6f30(pRequest);
    }

    if (uiLength != 0) {
        FUN_1426b9540(pBuffer, uiLength);
        uint8_t* pData = pBuffer->pBegin;
        if (pData == pBuffer->pEnd)
            pData = pBuffer->aInline;
        if (pData) {
            if (!WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, pData, &uiLength, WINHTTP_NO_HEADER_INDEX)) {
                DWORD uiQueryError = GetLastError();
                if (pRequest->uiError == 0 && uiQueryError != 0) {
                    pRequest->uiError = uiQueryError;
                    FUN_1426b6f30(pRequest);
                }
            }
        }
    }

    if (!WinHttpQueryDataAvailable(pRequest->hRequest, 0)) {
        DWORD uiDataError = GetLastError();
        if (pRequest->uiError == 0 && uiDataError != 0) {
            pRequest->uiError = uiDataError;
            FUN_1426b6f30(pRequest);
        }
    }
}
}   // namespace f4m_1426b7f00
