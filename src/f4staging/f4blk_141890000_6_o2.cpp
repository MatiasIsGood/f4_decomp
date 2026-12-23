// src/f4staging/f4blk_141890000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdio.h>
#include <windows.h>

// @f4 0x141896380
namespace f4m_141896380 {
int FUN_141896380(const char* str)
{
    int count = 0;
    uint8_t c = (uint8_t)*str;
    while (c != 0)
    {
        if ((c & 0xc0) != 0x80)
            ++count;
        ++str;
        c = (uint8_t)*str;
    }
    return count;
}
}   // namespace f4m_141896380

// @f4 0x1418963b0
namespace f4m_1418963b0 {
int FUN_1418963b0(uint8_t* out, uint16_t ch)
{
    if (ch <= 0x7f)
    {
        out[0] = (uint8_t)ch;
        return 1;
    }

    if (ch <= 0x7ff)
    {
        out[0] = (uint8_t)((ch >> 6) | 0xc0);
        out[1] = (uint8_t)((ch & 0x3f) | 0x80);
        return 2;
    }

    out[0] = (uint8_t)((ch >> 12) | 0xe0);
    out[1] = (uint8_t)(((ch >> 6) & 0x3f) | 0x80);
    out[2] = (uint8_t)((ch & 0x3f) | 0x80);
    return 3;
}
}   // namespace f4m_1418963b0

// @f4 0x141896410
namespace f4m_141896410 {
namespace hkUtf8
{
int utf8FromWide(char* const utf8, wchar_t c);

// src: PC_PDB_2019 0x141896410
int utf8FromWide(char* dst, int dstSize, wchar_t const* src, int srcCount)
{
    if (dstSize)
        *dst = 0;
    int len = 0;
    for (unsigned int i = 0; src[i] != 0 && i < (unsigned int)srcCount; ++i)
    {
        char buf[4];
        int charLen = utf8FromWide(buf, src[i]);
        if (len + charLen < dstSize)
        {
            for (int j = 0; j < charLen; ++j)
                dst[len + j] = buf[j];
            dst[len + charLen] = 0;
        }
        len += charLen;
    }
    return len + 1;
}
}
}   // namespace f4m_141896410

// @f4 0x1418964e0
namespace f4m_1418964e0 {
namespace hkUtf8
{
    class Iterator
    {
    public:
        Iterator(const char* s) : m_cur(s), m_char(-1) {}
        bool advance(int* numBytes = 0);
        const char* m_cur;
        int m_char;
    };

    int wideFromUtf8(wchar_t* dst, int dstCap, const char* src, int srcCount);
}

// src: PC_PDB_2019 0x1418964e0
int hkUtf8::wideFromUtf8(wchar_t* dst, int dstCap, const char* src, int srcCount)
{
    int n = 0;
    Iterator it(src);
    while (it.advance())
    {
        if (n < dstCap)
            dst[n] = (wchar_t)it.m_char;
        n++;
    }
    if (n < dstCap)
        dst[n] = 0;
    else if (dstCap != 0)
        dst[dstCap - 1] = 0;
    return n + 1;
}
}   // namespace f4m_1418964e0

// @f4 0x141896670
namespace f4m_141896670 {
struct Object;

extern unsigned char DAT_14382a4c8[];
void FUN_1414d7140(void*, void*, Object*, int, int);
void FUN_1414d7200(void*, Object*, int);
__declspec(noalias) int FUN_141896380(const char* __restrict);
bool FUN_141896790(void*, int);

struct Iterator
{
    const char* m_utf8;
    int m_current;
};

struct Object
{
    wchar_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    __forceinline void reserve(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int dummy;
            FUN_1414d7140(&dummy, DAT_14382a4c8, this, n < cap2 ? cap2 : n, 2);
        }
    }

    __forceinline void popBack()
    {
        m_size--;
    }
};

struct WideFromUtf8
{
    Object m_wide;

    WideFromUtf8* FUN_141896670(const char* __restrict s);
};

WideFromUtf8* WideFromUtf8::FUN_141896670(const char* __restrict s)
{
    m_wide.m_capacityAndFlags = 0x80000000;
    m_wide.m_data = 0;
    m_wide.m_size = 0;
    if (s)
    {
        m_wide.reserve(FUN_141896380(s) + 1);
        Iterator it;
        it.m_utf8 = s;
        it.m_current = -1;
        while (FUN_141896790(&it, 0))
        {
            if (m_wide.m_size == (m_wide.m_capacityAndFlags & 0x3fffffff))
            {
                FUN_1414d7200(DAT_14382a4c8, &m_wide, 2);
            }
            wchar_t* p = m_wide.m_data + m_wide.m_size;
            if (p)
            {
                *p = (wchar_t)it.m_current;
            }
            m_wide.m_size++;
        }
        if (m_wide.m_size == (m_wide.m_capacityAndFlags & 0x3fffffff))
        {
            FUN_1414d7200(DAT_14382a4c8, &m_wide, 2);
        }
        wchar_t* p = m_wide.m_data + m_wide.m_size;
        if (p)
        {
            *p = 0;
        }
        m_wide.m_size++;
        m_wide.popBack();
    }
    return this;
}
}   // namespace f4m_141896670

// @f4 0x1418968f0
namespace f4m_1418968f0 {
// src: PC_PDB_2019 0x1418968f0
bool FUN_1418968f0(unsigned char value, unsigned int* out) {
    if ((value & 0xE0) == 0xC0) {
        *out = value & 0xFFFFFF1F;
        return true;
    }
    return false;
}
}   // namespace f4m_1418968f0

// @f4 0x141896910
namespace f4m_141896910 {
bool FUN_141896910(unsigned char code, unsigned int* out) {
    if ((code & 0xF0) == 0xE0) {
        *out = code & ~0xF0;
        return true;
    }
    return false;
}
}   // namespace f4m_141896910

// @f4 0x141896930
namespace f4m_141896930 {
// src: PC_PDB_2019 0x141896930
bool FUN_141896930(unsigned char value, unsigned int* out) {
    if ((value & 0xF8) == 0xF0) {
        *out = value & 0xFFFFFF07;
        return true;
    }
    return false;
}
}   // namespace f4m_141896930

// @f4 0x141896950
namespace f4m_141896950 {
// src: PC_PDB_2019 0x141896950
bool FUN_141896950(unsigned char value, unsigned int* out) {
    if ((value & 0xFC) == 0xF8) {
        *out = value & 0xFFFFFF03;
        return true;
    }
    return false;
}
}   // namespace f4m_141896950

// @f4 0x141896970
namespace f4m_141896970 {
// src: PC_PDB_2019 0x141896970
bool FUN_141896970(unsigned char value, unsigned int* out) {
    if ((value & 0xFE) == 0xFC) {
        *out = value & 0xFFFFFF01;
        return true;
    }
    return false;
}
}   // namespace f4m_141896970

// @f4 0x141896990
namespace f4m_141896990 {
// FUN_141896990: 30 bytes.
// Real name (PC_PDB_2019): hkArrayUtil::constructWithCopy<wchar_t>
// Declaration: static void hkArrayUtil::constructWithCopy<wchar_t>(wchar_t* t, int n, wchar_t const& tcopy, hkTrait::TraitBool<0>)
// Decorated: ??$constructWithCopy@_W@hkArrayUtil@@SAXPEA_WHAEB_WU?$TraitBool@$0A@@hkTrait@@@Z
// Original source file: Havok/Common/Base/Container/String/hkUtf8.cpp
// Tag it: // src: PC_PDB_2019 0x141896990   (pack.json "pdb" has the layouts of the classes involved)
// Copies *tcopy into each of n wchar_t elements of t.

// hkTrait::TraitBool<0> (size 1, no fields) - from PDB 1.10.155; defined here
// as it is not part of the shared headers included by f4check.
namespace hkTrait
{
    template<int N>
    struct TraitBool
    {
    };
}

void __fastcall FUN_141896990(wchar_t *t, int n, wchar_t const& tcopy, hkTrait::TraitBool<0>)
{
    __int64 v4 = n;
    if (n > 0)
    {
        do
        {
            if (t != nullptr)
                *t = tcopy;
            ++t;
            --v4;
        }
        while (v4 != 0);
    }
}
}   // namespace f4m_141896990

// @f4 0x1418969b0
namespace f4m_1418969b0 {
// FUN_1418969b0: adds a byte offset to a buffer pointer.
char* FUN_1418969b0(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1418969b0

// @f4 0x1418969c0
namespace f4m_1418969c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1418969c0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1418969c0

// @f4 0x1418969e0
namespace f4m_1418969e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1418969e0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1418969e0

// @f4 0x141896a00
namespace f4m_141896a00 {
// src: PC_PDB_2019 0x141896a00
//
// hkUtf8::Iterator::Iterator: starts a walk over a UTF-8 string at its first
// byte, with the cached code point cleared.

namespace hkUtf8
{
class Iterator
{
public:
	Iterator(const char* s);

	const unsigned char* m_utf8;   // +0
	unsigned int m_current;        // +8
};

Iterator::Iterator(const char* s) : m_utf8((const unsigned char*)s), m_current(0xFFFFFFFF)
{
}
}
}   // namespace f4m_141896a00

// @f4 0x141896a10
namespace f4m_141896a10 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::FUN_141896a10(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void FUN_141896a10(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::FUN_141896a10(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::FUN_141896a10(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace f4m_141896a10

// @f4 0x141896a70
namespace f4m_141896a70 {
struct HashSlot_141896a70
{
    uint32_t value;
};

struct HashTable_141896a70
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141896a70* slot, void* key, HashTable_141896a70* table, int capacity, int mode);

HashSlot_141896a70* FUN_141896a70(HashTable_141896a70* table, HashSlot_141896a70* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141896a70

// @f4 0x141896ae0
namespace f4m_141896ae0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e27b0 (the real name: void hkArray<struct hknpMotionPropertiesId,struct hkContainerTempAllocator>::FUN_141896ae0(struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void FUN_141896ae0(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e27b0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::FUN_141896ae0(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::FUN_141896ae0(const hknpMotionPropertiesId& e);
}   // namespace f4m_141896ae0

// @f4 0x141896b40
namespace f4m_141896b40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_141896b40 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_141896b40 {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141896b40
template <>
hkResult hkArray<Elem_141896b40, Alloc_141896b40>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141896b40::get(), this, newCap, static_cast<int>(sizeof(Elem_141896b40)));
    }
    return hkResult(0);
}
}   // namespace f4m_141896b40

// @f4 0x141896c80
namespace f4m_141896c80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142dcd5e8[];

Object* FUN_141896c80(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dcd5e8;
    apArg1->m10 = apArg2;
    apArg1->m18 = (apArg2 != 0);
    return apArg1;
}
}   // namespace f4m_141896c80

// @f4 0x141896cb0
namespace f4m_141896cb0 {
extern void* DAT_142dcd5e8;
extern void* DAT_142c4a7c0;
extern void (*DAT_142c18008)(void* stream);

struct StreamReader_141896cb0 {
    void* vftable;      
    void* unk08;        
    void* file;         
};

void FUN_141896cb0(StreamReader_141896cb0* reader)
{
    reader->vftable = &DAT_142dcd5e8;
    if (reader->file != 0)
        DAT_142c18008(reader->file);
    reader->vftable = &DAT_142c4a7c0;
}
}   // namespace f4m_141896cb0

// @f4 0x141896cf0
namespace f4m_141896cf0 {
// hkStdioStreamReader (Havok): stream reader over a stdio file handle.
class hkStdioStreamReader
{
public:
    virtual int read(void* buf, int nbytes);

    int unk08;
    int unk0c;
    void* m_handle;
    char m_isOk;
};

// src: PC_PDB_2019 0x141896cf0
int hkStdioStreamReader::read(void* buf, int nbytes)
{
    int nread = (int)fread(buf, 1, nbytes, (FILE*)m_handle);
    if (nread <= 0)
    {
        m_isOk = false;
    }
    return nread;
}
}   // namespace f4m_141896cf0

// @f4 0x141896d30
namespace f4m_141896d30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141896d30(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    return apArg2;
}
}   // namespace f4m_141896d30

// @f4 0x141896d40
namespace f4m_141896d40 {
struct Stream_141896d40
{
    char unk00[0x10];
    FILE* file;
    bool ok;
};

int FUN_141896d40(Stream_141896d40* stream, void* buffer, int count)
{
    FILE* file = stream->file;
    int read = (int)fread(buffer, 1, (size_t)count, file);
    if (fseek(file, -read, 1) < 0 || read == 0)
        stream->ok = false;
    return read;
}
}   // namespace f4m_141896d40

// @f4 0x141896db0
namespace f4m_141896db0 {
struct FileHandle_141896db0
{
    uint64_t unk00;
    uint64_t unk08;
    void* stream;                     
    uint8_t succeeded;                
};

int* FUN_141896db0(FileHandle_141896db0* handle, int* result, int offset, int origin)
{
    if (fseek((FILE*)handle->stream, offset, origin) == 0) {
        handle->succeeded = 1;
        *result = 0;
    } else {
        *result = 1;
        handle->succeeded = 0;
    }
    return result;
}
}   // namespace f4m_141896db0

// @f4 0x141896e10
namespace f4m_141896e10 {
struct StreamHolder_141896e10
{
    uint64_t unk00;
    uint64_t unk08;
    FILE* file;     
};

long FUN_141896e10(StreamHolder_141896e10* holder)
{
    return ftell(holder->file);
}
}   // namespace f4m_141896e10

// @f4 0x141896e20
namespace f4m_141896e20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141896e20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141896e20

// @f4 0x141896e50
namespace f4m_141896e50 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void FUN_141896cb0(hkReferencedObject* self);

void* FUN_141896e50(hkReferencedObject* self, unsigned int flags)
{
    FUN_141896cb0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141896e50

// @f4 0x141896eb0
namespace f4m_141896eb0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_141896eb0;
struct Object2_141896eb0;
struct Object3_141896eb0;
struct Object4_141896eb0;

struct Object_141896eb0
{
    void* m0; // +0x0
};

struct Object2_141896eb0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3_141896eb0
{
    uint8_t pad0[0x58];
    Object4_141896eb0* m58; // +0x58
};

struct Object4_141896eb0
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct StackObj40_141896eb0
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4c8[];
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(void*, int, int, int, int, int, __int64);
Object_141896eb0* FUN_141896670(void*, void*);
void* FUN_141896f80(void*, void*);
extern "C" __declspec(dllimport) Object3_141896eb0* __stdcall TlsGetValue(int);

class hkWin32StreamWriter
{
public:
    static void* open(void* fname, int dwCreationDisposition);
};

// src: PC_PDB_2019 0x141896eb0
void* hkWin32StreamWriter::open(void* fname, int dwCreationDisposition)
{
    StackObj40_141896eb0 tmp;
    Object_141896eb0* result = (Object_141896eb0*)(FUN_141896670(&tmp, fname));
    void* result2 = CreateFileW(result->m0, 0x40000000, 0 + 1, 0, dwCreationDisposition, 0x80, 0);
    tmp.m8 = 0;
    if (tmp.mc >= 0)
    {
        ((Object2_141896eb0*)DAT_14382a4c8)->vf4(tmp.m0, (tmp.mc & 0x3fffffff) + (tmp.mc & 0x3fffffff));
    }
    if ((unsigned __int64)result2 != -1)
    {
        Object3_141896eb0* result4 = (Object3_141896eb0*)TlsGetValue(DAT_145b02960);
        void* result5 = result4->m58->vf1(0x18);
        void* value7 = 0;
        if (result5 != 0)
        {
            void* result6 = FUN_141896f80(result5, result2);
            value7 = result6;
        }
        return value7;
    }
    return 0;
}
}   // namespace f4m_141896eb0

// @f4 0x141896f80
namespace f4m_141896f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142dcd658[];

Object* FUN_141896f80(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dcd658;
    return apArg1;
}
}   // namespace f4m_141896f80

// @f4 0x141896fa0
namespace f4m_141896fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dcd658[];
void FUN_141896fd0(Object*);

void* FUN_141896fa0(Object* apArg1)
{
    apArg1->m0 = DAT_142dcd658;
    FUN_141896fd0(apArg1);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141896fa0

// @f4 0x141896fd0
namespace f4m_141896fd0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);  // src: PDB 1.10.155

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount;
};

class hkStreamWriter : public hkReferencedObject
{
};

class hkWin32StreamWriter : public hkStreamWriter
{
public:
    void* m_handle;

    void close();  // src: PC_PDB_2019 0x141896fd0
};

void hkWin32StreamWriter::close()
{
    if (m_handle != (void*)-1)
        CloseHandle(m_handle);
}
}   // namespace f4m_141896fd0

// @f4 0x141896ff0
namespace f4m_141896ff0 {
struct FileHandle_141896ff0 {
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
};

void FUN_141896fd0(FileHandle_141896ff0* file);

int FUN_141896ff0(FileHandle_141896ff0* file, const void* buffer, int length)
{
    void* handle = file->handle;
    if (handle == (void*)-1 || length <= 0)
        return 0;

    DWORD bytesWritten;
    LPOVERLAPPED overlapped = 0;
    WriteFile(handle, buffer, (DWORD)length, &bytesWritten, overlapped);
    if (bytesWritten == 0)
        FUN_141896fd0(file);

    return (int)bytesWritten;
}
}   // namespace f4m_141896ff0
