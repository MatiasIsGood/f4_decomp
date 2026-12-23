// src/f4staging/f4blk_1426b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b9090
namespace f4m_1426b9090 {
void FUN_1426b9600(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426b9090(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426b9600(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426b9090

// @f4 0x1426b90d0
namespace f4m_1426b90d0 {
struct DynArray_1426b7280
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t pad10[8];
    uint64_t count;
};

extern "C" void FUN_1426b7280(DynArray_1426b7280* array, uint64_t newCount);
extern "C" void FUN_1426b9230(DynArray_1426b7280* array, uint8_t* value);

// src: PC_PDB_2019 0x1426b90d0
void FUN_1426b90d0(DynArray_1426b7280* array, uint8_t* value)
{
    uint8_t* end = array->end;
    uint8_t* current = value;

    if (array->begin != end) {
        FUN_1426b9230(array, current);
        array->count = (uint64_t)(array->end - array->begin);
        return;
    }

    uint64_t newCount = array->count + 1;
    if (newCount > 0xfa0) {
        FUN_1426b7280(array, newCount);
        FUN_1426b9230(array, current);
        array->count = (uint64_t)(array->end - array->begin);
        return;
    }

    uint8_t* target = (uint8_t*)array + 0x1f + newCount;
    if (target) {
        *target = *current;
    }
    ++array->count;
}
}   // namespace f4m_1426b90d0

// @f4 0x1426b9140
namespace f4m_1426b9140 {
// A growable character buffer: two pointers bound the active range, a count
// tracks the number of stored characters, and short content lives inline.
struct CharBuffer {
    char* begin;         // 0x00
    char* end;           // 0x08
    uint64_t reserved;   // 0x10
    uint64_t count;      // 0x18
    char storage[0xFA0]; // 0x20
};

extern "C" {
void FUN_14261eb30(CharBuffer* buffer, const char* text);
void FUN_1426b7440(CharBuffer* buffer, uint64_t count);
}

// Appends one character to a buffer, growing it when the inline capacity is
// exceeded.  FUN_1426b9140
void FUN_1426b9140(CharBuffer* buffer, const char* text)
{
    if (buffer->begin != buffer->end) {
        FUN_14261eb30(buffer, text);
        buffer->count = (uint64_t)(buffer->end - buffer->begin);
        return;
    }
    uint64_t need = buffer->count + 1;
    if (need > 0xFA0) {
        FUN_1426b7440(buffer, need);
    } else {
        char* slot = (char*)buffer + need + 0x1f;
        if (slot != nullptr) {
            *slot = *text;
        }
        ++buffer->count;
        return;
    }
    FUN_14261eb30(buffer, text);
    buffer->count = (uint64_t)(buffer->end - buffer->begin);
}
}   // namespace f4m_1426b9140

// @f4 0x1426b91b0
namespace f4m_1426b91b0 {
extern void FUN_14260e0f0(void* self, uint64_t newCap);
extern void FUN_1426105b0(void* self, const uint64_t* val);

void FUN_1426b91b0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x3) {
            FUN_14260e0f0(self, nextCount);
            FUN_1426105b0(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1426105b0(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426b91b0

// @f4 0x1426b9230
namespace f4m_1426b9230 {
extern "C" void FUN_142598ce0(void* self, uint32_t count);

struct Buffer_14261eb30 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_1426b9230(Buffer_14261eb30* self, uint8_t* pos)
{
    uint8_t* end = self->end;
    if (pos < end && self->begin <= pos) {
        uint64_t offset = (uint64_t)(pos - self->begin);
        if (end == self->capacity) {
            FUN_142598ce0(self, 1);
        }
        uint8_t* write = self->end;
        if (write == nullptr) {
            goto tail;
        }
        *write = *(self->begin + offset);
        ++self->end;
        return;
    }
    if (end == self->capacity) {
        FUN_142598ce0(self, 1);
    }
    uint8_t* write = self->end;
    if (write == nullptr) {
        goto tail;
    }
    *write = *pos;
tail:
    ++self->end;
}
}   // namespace f4m_1426b9230

// @f4 0x1426b92c0
namespace f4m_1426b92c0 {
extern "C" {
extern uint64_t DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int level, const char* fmt, const char* tag);
void FUN_142598ad0(void* buf, uint64_t cap);
}

struct _1426b92c0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 160 bytes.
// src: reasoned name
void ReserveWithLog_1426b92c0(_1426b92c0_Buf* s, uint64_t count) {
    if (count <= 0xa0) return;
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598ad0(s, count);
    }
}
}   // namespace f4m_1426b92c0

// @f4 0x1426b9350
namespace f4m_1426b9350 {
// String with a 128-byte inline buffer; switches to the heap when it outgrows it.
class SmallString_1426b9350
{
public:
    void FUN_14259b0e0(size_t capacity);    // makes room on the heap for capacity bytes
    void FUN_1426b9350(size_t length);

    char* data;             // 0x00
    void* pad08;
    char* localData;        // 0x10: points at buffer
    size_t length;          // 0x18
    char buffer[0x80];      // 0x20
};

// Resizes the string to length, zero-filling any growth inside the inline buffer.
void SmallString_1426b9350::FUN_1426b9350(size_t newLength)
{
    if (localData - data != 0)    // data has moved off the inline buffer
    {
        FUN_14259b0e0(newLength + 1);
    }
    else if (newLength > 0x7F)
    {
        FUN_14259b0e0(newLength + 1);
        memcpy(data, buffer, length + 1);
    }
    else if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
    }
    else
    {
        buffer[newLength] = 0;
    }
    length = newLength;
}
}   // namespace f4m_1426b9350

// @f4 0x1426b9400
namespace f4m_1426b9400 {
namespace bnet { namespace _impl {
    template <class T> class StdAllocator {};
} }

namespace std {
    template <class T, class A>
    class vector
    {
    public:
        void resize(size_t newSize);
        T* first;
        T* last;
        T* end;
    };
}

class DynArray_1426b7280 : public std::vector<char, bnet::_impl::StdAllocator<char> >
{
public:
    void MigrateToDynamic(size_t newSize);
    size_t size;                // 0x18
    char inlineData[0xfa0];     // 0x20
};

void FUN_1426b9400(DynArray_1426b7280* self, size_t newSize)
{
    if (self->first == self->last)
    {
        size_t oldSize = self->size;
        if (newSize > oldSize)
        {
            if (newSize > 0xfa0)
            {
                self->MigrateToDynamic(newSize);
                self->resize(newSize);
                self->size = self->last - self->first;
            }
            else
            {
                for (size_t i = oldSize; i < newSize; ++i)
                    ::new (&self->inlineData[i]) char(0);
                self->size = newSize;
            }
        }
        else
            self->size = newSize;
    }
    else
    {
        self->resize(newSize);
        self->size = self->last - self->first;
    }
}
}   // namespace f4m_1426b9400

// @f4 0x1426b94a0
namespace f4m_1426b94a0 {
struct DynArray_1426b7360
{
    uint8_t* m00;
    uint8_t* m08;
    uint8_t pad10[8];
    uint64_t m18;
    uint8_t data[1];

    void MigrateToDynamic(uint64_t count);
};

void FUN_14261eea0(DynArray_1426b7360* array, uint64_t count);

// src: RTTI
void FUN_1426b94a0(DynArray_1426b7360* array, uint64_t count)
{
    if (array->m00 != array->m08)
    {
        FUN_14261eea0(array, count);
        array->m18 = (uint64_t)(array->m08 - array->m00);
        return;
    }
    uint64_t size = array->m18;
    if (count > size)
    {
        if (count > 0x1fa0)
        {
            array->MigrateToDynamic(count);
            goto call_path;
        }
        if (size < count)
        {
            uint8_t* fill = array->data + size;
            uint64_t remaining = count - size;
            do
            {
                if (fill)
                    *fill = 0;
                ++fill;
                --remaining;
            } while (remaining != 0);
        }
        array->m18 = count;
        return;
    }
    array->m18 = count;
    return;

call_path:
    FUN_14261eea0(array, count);
    array->m18 = (uint64_t)(array->m08 - array->m00);
}
}   // namespace f4m_1426b94a0

// @f4 0x1426b9540
namespace f4m_1426b9540 {
// src: PDB 1.10.155

struct bnet__impl__StdAllocator_uchar
{
};

struct std__vector_uchar
{
    unsigned char *_Myfirst;
    unsigned char *_Mylast;
    unsigned char *_Myend;
};

struct bnet__impl__FixedVector_uchar_4000 : std__vector_uchar
{
    unsigned __int64 m_size;
    unsigned char m_buffer[4000];
};

void FUN_1426b7440(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize);
void FUN_14261eea0(std__vector_uchar *vec, unsigned __int64 newSize);

unsigned char *FUN_1426b9540(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize)
{
    unsigned char *result = vec->_Mylast;
    if (vec->_Myfirst != result)
    {
        FUN_14261eea0(vec, newSize);
        unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
        vec->m_size = count;
        return (unsigned char *)count;
    }
    unsigned __int64 mSize = vec->m_size;
    if (newSize > mSize)
    {
        if (newSize > 0xFA0)
        {
            FUN_1426b7440(vec, newSize);
            FUN_14261eea0(vec, newSize);
            unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
            vec->m_size = count;
            return (unsigned char *)count;
        }
        unsigned char *p = result;
        if (mSize < newSize)
        {
            p = vec->m_buffer + mSize;
            unsigned __int64 count = newSize - mSize;
            do
            {
                if (p)
                    *p = 0;
                p++;
                count--;
            }
            while (count);
        }
        vec->m_size = newSize;
        return p;
    }
    vec->m_size = newSize;
    return result;
}
}   // namespace f4m_1426b9540

// @f4 0x1426b9600
namespace f4m_1426b9600 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9600 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x9f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_1426b92c0(DynFixedString_1426b9600* self, size_t needed);

int DynFixedString_1426b9600::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_1426b92c0(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426b9600

// @f4 0x1426b9870
namespace f4m_1426b9870 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1426b9870(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1426b9870

// @f4 0x1426b9880
namespace f4m_1426b9880 {
void FUN_1426b9940(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426b9880(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426b9940(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426b9880

// @f4 0x1426b98b0
namespace f4m_1426b98b0 {
extern "C" {
extern uint64_t DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int level, const char* fmt, const char* tag);
void FUN_142598ad0(void* buf, uint64_t cap);
}

struct _1426b98b0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 40 bytes.
// src: reasoned name
void ReserveWithLog_1426b98b0(_1426b98b0_Buf* s, uint64_t count) {
    if (count <= 0x28) return;
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598ad0(s, count);
    }
}
}   // namespace f4m_1426b98b0

// @f4 0x1426b9940
namespace f4m_1426b9940 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9940 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x28];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x27);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_1426b98b0(DynFixedString_1426b9940* self, size_t needed);

int DynFixedString_1426b9940::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_1426b98b0(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426b9940

// @f4 0x1426b9a20
namespace f4m_1426b9a20 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class BaseCallback;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::BaseCallback> FUN_1426b9a20(
    bnet::UniquePtr<bnet::BaseCallback>&& ptr,
    void (*newDeleter)(bnet::BaseCallback*))
{
    bnet::UniquePtr<bnet::BaseCallback> tmp(ptr.Release(), newDeleter);
    bnet::UniquePtr<bnet::BaseCallback> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_1426b9a20

// @f4 0x1426b9a50
namespace f4m_1426b9a50 {
extern const char DAT_1425fbb30[];
void FUN_1426b9a20(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1426b9a50(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426b9a20(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_1426b9a50

// @f4 0x1426b9a80
namespace f4m_1426b9a80 {
struct GlobalInfo;

struct JsonBuilder
{
    char m_json[4096];
    char m_editionStack[24];
};

struct _FUN_1426d9f70
{
    const void* const* vftable;
    char gap_08[0x215d0];

    ~_FUN_1426d9f70();
    _FUN_1426d9f70(GlobalInfo* info, const char* url, void* callback);
};

struct SessionRefreshRequest : _FUN_1426d9f70
{
    JsonBuilder m_builder;

    SessionRefreshRequest(char* token, GlobalInfo& info, char* clientId, void* unused, void* callback);
};

extern const void* const DAT_14306efb8[];
extern const char DAT_14306edf8[];
extern const char DAT_14305d108[];
extern const char DAT_14306a8f8[];

void FUN_142675f20(JsonBuilder* builder);
void FUN_142606a30(JsonBuilder* builder, const char* key, const char* value);
void FUN_142676060(JsonBuilder* builder);

// src: RTTI
SessionRefreshRequest::SessionRefreshRequest(char* token, GlobalInfo& info, char* clientId, void* unused, void* callback)
    : _FUN_1426d9f70(&info, DAT_14306edf8, callback)
{
    vftable = DAT_14306efb8;
    FUN_142675f20(&m_builder);
    FUN_142606a30(&m_builder, DAT_14305d108, token);

    if (clientId != 0 && *clientId != 0)
        FUN_142606a30(&m_builder, DAT_14306a8f8, clientId);

    FUN_142676060(&m_builder);
}
}   // namespace f4m_1426b9a80

// @f4 0x1426b9b40
namespace f4m_1426b9b40 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426b9b40 {
    ~Member_1426b9b40() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426b9b40 {
    void* vftable;
    ~Base_1426b9b40() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426b9b40 : public Base_1426b9b40 {
    char unk08[0x215d0];
    Member_1426b9b40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426b9b40();
};

// src: PDB 1.10.155
HttpRequest_1426b9b40::~HttpRequest_1426b9b40() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9b40

// @f4 0x1426b9ba0
namespace f4m_1426b9ba0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426b9ba0 {
    ~Member_1426b9ba0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426b9ba0 {
    void* vftable;
    ~Base_1426b9ba0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426b9ba0 : public Base_1426b9ba0 {
    char unk08[0x215d0];
    Member_1426b9ba0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426b9ba0();
};

// src: PDB 1.10.155
HttpRequest_1426b9ba0::~HttpRequest_1426b9ba0() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9ba0

// @f4 0x1426b9c00
namespace f4m_1426b9c00 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426b9c00 {
    ~Member_1426b9c00() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426b9c00 {
    void* vftable;
    ~Base_1426b9c00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426b9c00 : public Base_1426b9c00 {
    char unk08[0x215d0];
    Member_1426b9c00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426b9c00();
};

// src: PDB 1.10.155
HttpRequest_1426b9c00::~HttpRequest_1426b9c00() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9c00

// @f4 0x1426b9c80
namespace f4m_1426b9c80 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426b9c80 {
    ~Member_1426b9c80() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426b9c80 {
    void* vftable;
    ~Base_1426b9c80() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426b9c80 : public Base_1426b9c80 {
    char unk08[0x215d0];
    Member_1426b9c80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426b9c80() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9c80(HttpRequest_1426b9c80* p, unsigned int flags) {
    p->~HttpRequest_1426b9c80();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426b9c80

// @f4 0x1426b9d00
namespace f4m_1426b9d00 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426b9d00 {
    ~Member_1426b9d00() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426b9d00 {
    void* vftable;
    ~Base_1426b9d00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426b9d00 : public Base_1426b9d00 {
    char unk08[0x215d0];
    Member_1426b9d00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426b9d00() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9d00(HttpRequest_1426b9d00* p, unsigned int flags) {
    p->~HttpRequest_1426b9d00();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426b9d00

// @f4 0x1426b9d80
namespace f4m_1426b9d80 {
struct Inner_1426916c0 {
    char pad00[0xc70];
    char member[1];  // C70
};
struct Object_1426916c0 {
    char pad00[0x22648];
    Inner_1426916c0* inner;  // 22648
};
void* FUN_14267f480(Object_1426916c0* object);

// The member at +0xc70 of the inner object, or FUN_14267f480's answer when there is none.
void* FUN_1426b9d80(Object_1426916c0* object)
{
    Inner_1426916c0* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return FUN_14267f480(object);
}
}   // namespace f4m_1426b9d80

// @f4 0x1426b9da0
namespace f4m_1426b9da0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426b9da0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426b9da0

// @f4 0x1426b9dc0
namespace f4m_1426b9dc0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426b9dc0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426b9dc0

// @f4 0x1426b9dd0
namespace f4m_1426b9dd0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426b9dd0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426b9dd0

// @f4 0x1426b9de0
namespace f4m_1426b9de0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426b9de0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426b9de0

// @f4 0x1426b9df0
namespace f4m_1426b9df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426b9df0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426b9df0

// @f4 0x1426b9e00
namespace f4m_1426b9e00 {
extern "C" {
    extern void FUN_14260caf0(void* rcx);
}

struct FUN_1426b9e00_Object
{
    uint8_t unk00[0x22648];
    void* ptr;
};

struct FUN_1426b9e00_Inner
{
    uint8_t unk00[0xc68];
    uint64_t unk0c68;
};

extern "C" void FUN_1426b9e00(FUN_1426b9e00_Object* self)
{
    FUN_1426b9e00_Inner* inner = (FUN_1426b9e00_Inner*)self->ptr;
    if (inner->unk0c68 == 0)
    {
        FUN_1426b9e00_Inner* arg_rcx = (FUN_1426b9e00_Inner*)((uint8_t*)inner + 0xc60);
        uint64_t* field_0x08 = (uint64_t*)((uint8_t*)arg_rcx + 0x8);
        *field_0x08 = 0;
        arg_rcx->unk00[0x10] = 0;
        FUN_14260caf0(arg_rcx);
    }
}
}   // namespace f4m_1426b9e00

// @f4 0x1426b9e30
namespace f4m_1426b9e30 {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void FUN_1426b9e30(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426b9e30

// @f4 0x1426b9e40
namespace f4m_1426b9e40 {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;
template <class R, class A> class Callback;

struct Session_1426b9e40 {
    char pad[0xa40];
    uint64_t value;
};

void FUN_1426b9a50(void* a, Session_1426b9e40** b, uint64_t c, uint64_t d, int e);

template <class T>
class HttpRequest {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void* FUN_1426b9e40(void* a, uint64_t b, uint64_t c);

    char pad08[0x22640];
    Session_1426b9e40* session;     // 0x22648
};

template <class T>
void* HttpRequest<T>::FUN_1426b9e40(void* a, uint64_t b, uint64_t c)
{
    session->value = b;
    FUN_1426b9a50(a, &session, b, c, 0);
    return a;
}

template class HttpRequest<Callback<SessionAuthResult, HttpResponseInfo> >;

}
}   // namespace f4m_1426b9e40

// @f4 0x1426b9e90
namespace f4m_1426b9e90 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426b9e90(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426b9e90

// @f4 0x1426b9ea0
namespace f4m_1426b9ea0 {
void FUN_1426b9ea0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426b9ea0

// @f4 0x1426b9eb0
namespace f4m_1426b9eb0 {
struct Object_1426b9eb0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426b9eb0(const Object_1426b9eb0* object)
{
    return object->value;
}
}   // namespace f4m_1426b9eb0

// @f4 0x1426b9ec0
namespace f4m_1426b9ec0 {
extern unsigned char DAT_143059e48[];
extern unsigned char DAT_14306a8f8[];
extern unsigned char DAT_14306f028[];
extern unsigned char DAT_14306f0c8[];
void FUN_142606a30(__int64, __int64, __int64);
__int64 FUN_14264bc40(__int64);
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e760(__int64);
void FUN_14267e9b0(__int64);
void FUN_1426d9f70(__int64, __int64, __int64);

struct M0_1426b9ec0_FUN_1426b9c00 { __int64 d[1]; M0_1426b9ec0_FUN_1426b9c00(__int64 p0, __int64 p1) { FUN_1426d9f70((__int64)this, p0, p1); } ~M0_1426b9ec0_FUN_1426b9c00(); };
struct C_1426b9ec0 {
    M0_1426b9ec0_FUN_1426b9c00 m0;
    C_1426b9ec0(__int64 value, __int64 value2);
};
C_1426b9ec0::C_1426b9ec0(__int64 value, __int64 value2)
    : m0(value2, (__int64)DAT_14306f028)
{
    __int64 self = (__int64)this;
    __int64 value5;
    *(__int64*)self = (__int64)DAT_14306f0c8;
    FUN_14267e760(self);
    FUN_14267e9b0(self);
    __int64 value3 = self + 136664;
    FUN_142675f20(value3);
    __int64 value4 = self + 136664;
    FUN_142606a30(value4, (__int64)DAT_143059e48, value);
    __int64 ptr = FUN_14264bc40(value2);
    __int64 ptr2 = ptr + 504;
    if (ptr2 != 0) {
        if (*(unsigned char*)ptr2 != 0) {
            value5 = self + 136664;
            FUN_142606a30(value5, (__int64)DAT_14306a8f8, ptr2);
        }
    }
    __int64 value6 = self + 136664;
    FUN_142676060(value6);
}
}   // namespace f4m_1426b9ec0

// @f4 0x1426b9f90
namespace f4m_1426b9f90 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426b9f90 {
    ~Member_1426b9f90() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426b9f90 {
    void* vftable;
    ~Base_1426b9f90() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426b9f90 : public Base_1426b9f90 {
    char unk08[0x215d0];
    Member_1426b9f90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426b9f90();
};

// src: PDB 1.10.155
HttpRequest_1426b9f90::~HttpRequest_1426b9f90() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9f90

// @f4 0x1426b9ff0
namespace f4m_1426b9ff0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426b9ff0 {
    ~Member_1426b9ff0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426b9ff0 {
    void* vftable;
    ~Base_1426b9ff0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426b9ff0 : public Base_1426b9ff0 {
    char unk08[0x215d0];
    Member_1426b9ff0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426b9ff0() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9ff0(HttpRequest_1426b9ff0* p, unsigned int flags) {
    p->~HttpRequest_1426b9ff0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426b9ff0
