// src/f4staging/f4blk_141890000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"

// @f4 0x141897050
namespace f4m_141897050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkStreamWriter
{
    uint8_t unknown000[0x10];
};

struct hkWin32StreamWriter
{
    hkStreamWriter base;
    void* handle;
};

void FUN_141897050(hkWin32StreamWriter* writer)
{
    HANDLE fileHandle = (HANDLE)writer->handle;
    if (fileHandle != INVALID_HANDLE_VALUE)
        FlushFileBuffers(fileHandle);
}
}   // namespace f4m_141897050

// @f4 0x141897070
namespace f4m_141897070 {
// src: PC_PDB_2019 0x141897070

// The Havok boolean wrapper and the Win32 stream writer are not part of the shared headers, so
// the part of them this override needs is declared here.

// The engine's own boolean: one byte, handed back through the caller's buffer so the wrapper
// behaves like the class it is.
class hkBool
{
public:
    hkBool(bool value) : m_bool(value ? 1 : 0)
    {
    }

    hkBool(const hkBool& other) : m_bool(other.m_bool)
    {
    }

    char m_bool;
};

// A stream writer that hands its bytes to a Win32 file handle.
class hkWin32StreamWriter
{
public:
    virtual hkBool isOk() const;

    unsigned __int64 m_state;     // 0x08
    void* m_handle;               // 0x10
};

// The writer is usable as long as its handle is not the invalid handle value.
hkBool hkWin32StreamWriter::isOk() const
{
    return hkBool(m_handle != (void*)-1);
}
}   // namespace f4m_141897070

// @f4 0x1418970d0
namespace f4m_1418970d0 {
extern "C" __declspec(dllimport) unsigned int __stdcall DAT_142c17478(
    void* hFile, int lDistanceToMove, int* lpDistanceToMoveHigh, unsigned int dwMoveMethod);

// src: PC_PDB_2019 0x1418970d0
class hkWin32StreamWriter {
public:
    virtual int tell() const;
private:
    void* unk08;
    void* m_handle;
};

int hkWin32StreamWriter::tell() const
{
    unsigned int pos = DAT_142c17478(m_handle, 0, nullptr, 1);
    unsigned int result = 0xffffffff;
    if (pos != result) result = pos;
    return (int)result;
}
}   // namespace f4m_1418970d0

// @f4 0x141897100
namespace f4m_141897100 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141896fa0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141897100(hkObj* self, uint32_t flags) {
    FUN_141896fa0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141897100

// @f4 0x141897160
namespace f4m_141897160 {
unsigned char* FUN_141897160(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141897160

// @f4 0x141897210
namespace f4m_141897210 {
void FUN_1416550c0(void* dst, int value, int size) throw();

class hkBool
{
public:
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    virtual ~hkStreamWriter();
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString);
    virtual ~hkBufferedStreamWriter();

    hkStreamWriter* m_stream;           // 0x10
    char* m_buf;                        // 0x18
    int m_bufSize;                      // 0x20
    int m_bufCapacity;                  // 0x24
    hkBool m_ownBuffer;                 // 0x28
};

// src: PC_PDB_2019 0x141897210
hkBufferedStreamWriter::hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString)
{
    m_stream = 0;
    m_buf = (char*)mem;
    m_bufSize = 0;
    m_bufCapacity = memoryIsString ? memSize - 1 : memSize;
    m_ownBuffer.m_bool = 0;
    if (memoryIsString)
        FUN_1416550c0(mem, 0, memSize);
}
}   // namespace f4m_141897210

// @f4 0x141897270
namespace f4m_141897270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }
    static void alignedFree(hkMemoryAllocator& allocator, void* p) throw();

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkStreamWriter : public hkReferencedObject
{
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkBufferedStreamWriter() throw();
    virtual void flush() throw();

    hkStreamWriter* m_stream;           // 0x10
    char* m_buf;                        // 0x18
    int m_bufSize;                      // 0x20
    int m_bufCapacity;                  // 0x24
    bool m_ownBuffer;                   // 0x28
};

// src: PC_PDB_2019 0x141897270
hkBufferedStreamWriter::~hkBufferedStreamWriter() throw()
{
    flush();
    if (m_stream)
        m_stream->removeReference();
    if (m_ownBuffer)
    {
        char* buf = m_buf;
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), buf);
    }
}
}   // namespace f4m_141897270

// @f4 0x141897310
namespace f4m_141897310 {
struct Object_141897310
{
    uint8_t unk00[0x18];
    uint8_t* data;      
    int position;       
    int capacity;       
};

void FUN_1416550a0(void* destination, const void* source, uint32_t size);
int FUN_1418975a0(Object_141897310* buffer);

int FUN_141897310(Object_141897310* buffer, const uint8_t* source, int size)
{
    int remaining = size;
    int available = buffer->capacity - buffer->position;

    while (remaining > available)
    {
        FUN_1416550a0(buffer->data + buffer->position, source, available);
        buffer->position += available;
        int oldPosition = buffer->position;
        source += available;
        remaining -= available;
        if (FUN_1418975a0(buffer) != oldPosition)
        {
            return size - remaining;
        }
        available = buffer->capacity - buffer->position;
    }

    FUN_1416550a0(buffer->data + buffer->position, source, remaining);
    buffer->position += remaining;
    return size;
}
}   // namespace f4m_141897310

// @f4 0x1418973c0
namespace f4m_1418973c0 {
class hkClass;

struct hkBool
{
    char m_bool;
};

class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int write(const void* buf, int nbytes) = 0;
    virtual void flush() {}
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual void flush();

protected:
    int flushBuffer();

    hkStreamWriter* m_stream;
    char*           m_buf;
    int             m_bufSize;
    int             m_bufCapacity;
    hkBool          m_ownBuffer;
};

// src: PC_PDB_2019 0x1418973c0
void hkBufferedStreamWriter::flush()
{
    flushBuffer();
    if (m_stream)
    {
        m_stream->flush();
    }
}
}   // namespace f4m_1418973c0

// @f4 0x1418973f0
namespace f4m_1418973f0 {
struct Provider_1418973f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint8_t* unk20(uint8_t* out);
};

struct Container_1418973f0
{
    uint64_t unk00;
    uint64_t unk08;
    Provider_1418973f0* provider;
    uint64_t unk18;
    uint32_t firstCount;
    uint32_t secondCount;
};

uint8_t* FUN_1418973f0(Container_1418973f0* container, uint8_t* result)
{
    uint8_t local;
    uint8_t* found;
    Provider_1418973f0* provider = container->provider;

    if (provider != 0)
    {
        found = provider->unk20(&local);
    }
    else
    {
        uint32_t count = container->firstCount;
        uint32_t other = container->secondCount;
        local = (count != other);
        found = &local;
    }

    *result = *found;
    return result;
}
}   // namespace f4m_1418973f0

// @f4 0x141897450
namespace f4m_141897450 {
struct Provider_141897450
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Holder_141897450
{
    uint64_t unk00;
    uint64_t unk08;
    Provider_141897450* provider;
};

extern "C" bool* FUN_141897450_getFlag(Provider_141897450* provider, bool* out);

bool* FUN_141897450(Holder_141897450* holder, bool* result)
{
    Provider_141897450* provider = holder->provider;
    bool localFlag;
    bool* found;

    if (provider != 0)
    {
        void** vtable = (void**)provider->unk00;
        found = ((bool* (*)(Provider_141897450*, bool*))vtable[7])(provider, &localFlag);
    }
    else
    {
        localFlag = true;
        found = &localFlag;
    }

    *result = *found;
    return result;
}
}   // namespace f4m_141897450

// @f4 0x1418974a0
namespace f4m_1418974a0 {
// FUN_1418974a0: 155 bytes, hkBufferedStreamWriter, virtual function slot 8.
// Real name (PC_PDB_2019): hkBufferedStreamWriter::seek
// Declaration: virtual hkResult hkBufferedStreamWriter::seek(int relOffset, hkStreamWriter::SeekWhence whence)
// Decorated: ?seek@hkBufferedStreamWriter@@UEAA?AUhkResult@@HW4SeekWhence@hkStreamWriter@@@Z
// Original source file: Havok/Common/Base/System/Io/Writer/Buffered/hkBufferedStreamWriter.cpp
// Tag it: // src: PC_PDB_2019 0x1418974a0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1418974a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: Havok (hkBool: a bool stored as a char)
class hkBool
{
public:
    char m_bool;
};

// src: Havok (hkResultEnum / hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkClass;
class hkStatisticsCollector;

// src: Havok (hkStreamWriter virtual interface)
class hkStreamWriter
{
public:
    enum SeekWhence
    {
        STREAM_SET = 0,
        STREAM_CUR = 1,
        STREAM_END = 2
    };

    virtual ~hkStreamWriter();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector* collector, const hkClass* cls) const;
    virtual hkBool isOk() const = 0;
    virtual int write(const void* buf, int nbytes) = 0;
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

    unsigned int m_memSizeAndFlags;     // 08 hkReferencedObject
    int m_referenceCount;
};

// src: PC_PDB_2019 0x1418974a0
class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual hkResult seek(int relOffset, SeekWhence whence);

protected:
    int flushBuffer();

    hkStreamWriter* m_stream;           // 10
    char* m_buf;                        // 18
    int m_bufSize;                      // 20
    int m_bufCapacity;                  // 24
    hkBool m_ownBuffer;                 // 28
};

hkResult hkBufferedStreamWriter::seek(int relOffset, SeekWhence whence)
{
    if (m_stream)
    {
        flushBuffer();
        return m_stream->seek(relOffset, whence);
    }
    else
    {
        int absOffset = -1;
        switch (whence)
        {
        case STREAM_SET:
            absOffset = relOffset;
            break;
        case STREAM_CUR:
            absOffset = m_bufSize + relOffset;
            break;
        case STREAM_END:
            absOffset = m_bufSize - relOffset;
            break;
        default:
            break;
        }
        hkResult result = HK_SUCCESS;
        if (absOffset < 0)
        {
            absOffset = 0;
            result = HK_FAILURE;
        }
        else if (absOffset > m_bufCapacity)
        {
            result = HK_FAILURE;
            absOffset = m_bufCapacity;
        }
        m_bufSize = absOffset;
        return result;
    }
}
}   // namespace f4m_1418974a0

// @f4 0x141897550
namespace f4m_141897550 {
struct VirtualSource_141897550
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual int32_t unk48() = 0;
};

struct Owner_141897550
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    VirtualSource_141897550* source;    
    uint64_t unk18;                     
    int32_t value;                      
};

int32_t FUN_141897550(Owner_141897550* owner)
{
    int32_t delta;
    if (owner->source != 0) {
        delta = owner->source->unk48();
        if (delta < 0)
            return -1;
    } else {
        delta = 0;
    }
    return owner->value + delta;
}
}   // namespace f4m_141897550

// @f4 0x141897590
namespace f4m_141897590 {
unsigned char* FUN_141897590(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141897590

// @f4 0x1418975a0
namespace f4m_1418975a0 {
// Push the accumulated write buffer out through the wrapped stream. The buffer is handed to the
// stream in chunks, each chunk starting where the previous write stopped, until the whole buffer
// has been accepted. A write that accepts nothing stops the flush and reports the partial count
// without clearing the buffer, so the unwritten tail is still there for the caller. A fully
// flushed buffer is reset to an empty length.
// src: PC_PDB_2019 0x1418975a0

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual int calcNumSerializedBytes() const;
    virtual void serialize(void* pStream);
    virtual void serializeAll(void* pStream);
    virtual const char* getClassName() const;

    int m_referenceCount;
};

class hkStreamWriter : public hkReferencedObject {
public:
    virtual int write(const void* pBuffer, int iSizeInBytes);
    virtual int writeString(const char* pString);
};

class hkBool {
public:
    char m_bool;
};

class hkBufferedStreamWriter : public hkStreamWriter {
public:
    hkStreamWriter* m_stream;
    char* m_buf;
    int m_bufSize;
    int m_bufCapacity;
    hkBool m_ownBuffer;

protected:
    int flushBuffer();
};

int hkBufferedStreamWriter::flushBuffer() {
    if (m_stream != NULL) {
        const int iSize = m_bufSize;
        int iTotal = 0;

        while (iTotal < iSize) {
            const int iWritten = m_stream->write(m_buf + iTotal, iSize - iTotal);
            iTotal += iWritten;
            if (iWritten == 0) {
                return iTotal;
            }
        }

        m_bufSize = 0;
        return iTotal;
    }

    return 0;
}
}   // namespace f4m_1418975a0

// @f4 0x141897610
namespace f4m_141897610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141897610(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141897610

// @f4 0x141897660
namespace f4m_141897660 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141897270(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141897660(hkObj* self, uint32_t flags) {
    FUN_141897270(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141897660

// @f4 0x1418976c0
namespace f4m_1418976c0 {
extern unsigned char DAT_145b07280[];

void* FUN_1418976c0()
{
    return DAT_145b07280;
}
}   // namespace f4m_1418976c0

// @f4 0x1418976d0
namespace f4m_1418976d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x13];
    unsigned char m13; // +0x13
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned short m10; // +0x10
    unsigned char m12; // +0x12
    unsigned char m13; // +0x13
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

extern unsigned char DAT_142dcd738[];

Object2* FUN_1418976d0(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m13;
    apArg1->m8 = 0xffff0001;
    apArg1->m13 = value;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142dcd738;
    apArg1->m12 = 0;
    apArg1->m18 = 0;
    apArg1->m14 = 0;
    apArg1->m10 = 0;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace f4m_1418976d0

// @f4 0x141897710
namespace f4m_141897710 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1414d8550(ConstructedObject* object);

extern const char DAT_142dcd738;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141897710(ConstructedObject* object)
{
    FUN_1414d8550(object);
    object->vtable = &DAT_142dcd738;
    return object;
}
}   // namespace f4m_141897710

// @f4 0x141897740
namespace f4m_141897740 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_141897740(Object* apArg1)
{
    apArg1->m30->vf6();
}
}   // namespace f4m_141897740

// @f4 0x141897760
namespace f4m_141897760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void FUN_141897760(Object* apArg1)
{
    apArg1->m30->vf7();
}
}   // namespace f4m_141897760

// @f4 0x141897780
namespace f4m_141897780 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void FUN_141897780(Object* apArg1)
{
    apArg1->m30->vf8();
}
}   // namespace f4m_141897780

// @f4 0x1418977a0
namespace f4m_1418977a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void FUN_1418977a0(Object* apArg1)
{
    apArg1->m30->vf9();
}
}   // namespace f4m_1418977a0

// @f4 0x1418977c0
namespace f4m_1418977c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void FUN_1418977c0(Object* apArg1)
{
    apArg1->m30->vf10();
}
}   // namespace f4m_1418977c0

// @f4 0x1418977e0
namespace f4m_1418977e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
};


void FUN_1418977e0(Object* apArg1)
{
    apArg1->m30->vf11();
}
}   // namespace f4m_1418977e0

// @f4 0x141897800
namespace f4m_141897800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void FUN_141897800(Object* apArg1)
{
    apArg1->m30->vf12();
}
}   // namespace f4m_141897800

// @f4 0x141897820
namespace f4m_141897820 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void FUN_141897820(Object* apArg1)
{
    apArg1->m30->vf13();
}
}   // namespace f4m_141897820

// @f4 0x141897840
namespace f4m_141897840 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};


void FUN_141897840(Object* apArg1)
{
    apArg1->m30->vf14();
}
}   // namespace f4m_141897840

// @f4 0x141897860
namespace f4m_141897860 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f;

namespace hkcdGsk
{
    struct Cache;
}

class DecoratedShape
{
public:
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
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual int unknown078(const hkVector4f& direction, const hkVector4f& direction2, const hkcdGsk::Cache* cache, bool enabled, unsigned int count, hkVector4f& result, int& index);
};

class hknpDecoratorShape
{
public:
    uint8_t unknown000[0x30];
    DecoratedShape* decorated;
};

int FUN_141897860(const hknpDecoratorShape* object, const hkVector4f& direction, const hkVector4f& direction2, const hkcdGsk::Cache* cache, bool enabled, unsigned int count, hkVector4f& result, int& index)
{
    DecoratedShape* shape = object->decorated;
    return shape->unknown078(direction, direction2, cache, enabled, count, result, index);
}
}   // namespace f4m_141897860

// @f4 0x141897880
namespace f4m_141897880 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};


void FUN_141897880(Object* apArg1)
{
    apArg1->m30->vf16();
}
}   // namespace f4m_141897880

// @f4 0x1418978a0
namespace f4m_1418978a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void FUN_1418978a0(Object* apArg1)
{
    apArg1->m30->vf17();
}
}   // namespace f4m_1418978a0

// @f4 0x1418978c0
namespace f4m_1418978c0 {
// addr: 0x1418978c0
// src: reasoned from the virtual table layout

// Collision shape base: the key-mask factory is slot 18 of its virtual table, at 0x90.
class hknpShape1418978c0
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
    virtual void Unk_78();
    virtual void Unk_80();
    virtual void Unk_88();
    virtual void FUN_1418978c0(int a_key, float a_x, float a_y, int a_flags);   // 0x90

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it decide what its key mask looks like.
class hknpDecoratorShape1418978c0 : public hknpShape1418978c0
{
public:
    virtual void FUN_1418978c0(int a_key, float a_x, float a_y, int a_flags);

    hknpShape1418978c0* m_coreShape;          // 0x30
};

void hknpDecoratorShape1418978c0::FUN_1418978c0(int a_key, float a_x, float a_y, int a_flags)
{
    m_coreShape->FUN_1418978c0(a_key, a_x, a_y, a_flags);
}
}   // namespace f4m_1418978c0

// @f4 0x1418978e0
namespace f4m_1418978e0 {
// Havok shape types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x1418978e0

class hknpShapeKeyMask;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const void* transform, void* aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int numVertices) const;
    virtual void getSupportingVertex(const void* direction, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, void* plane, int& index) const;
    virtual int getFaceVertices(int face, int numVertices, void* plane, void* vertices) const;
    virtual int getSupportingFace(const void* direction, const void* point, int face, bool accept, int numVertices,
                                  void* vertices, int& index) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int flags, void* writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;

private:
    void* m_shapeData[4]; // 0x10
};

class hknpDecoratorShape : public hknpShape
{
public:
    virtual hknpShapeKeyMask* createShapeKeyMask() const;

private:
    const hknpShape* m_coreShape; // 0x30
    int m_coreShapeSize;          // 0x38
};

hknpShapeKeyMask* hknpDecoratorShape::createShapeKeyMask() const
{
    return m_coreShape->createShapeKeyMask();
}
}   // namespace f4m_1418978e0

// @f4 0x141897900
namespace f4m_141897900 {
// Havok shape types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x141897900

class hknpShapeKeyMask;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig;

    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const void* transform, void* aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int numVertices) const;
    virtual void getSupportingVertex(const void* direction, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, void* plane, int& index) const;
    virtual int getFaceVertices(int face, int numVertices, void* plane, void* vertices) const;
    virtual int getSupportingFace(const void* direction, const void* point, int face, bool accept, int numVertices,
                                  void* vertices, int& index) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int flags, void* writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int numShapeKeys, int flags, const GetShapeKeysConfig& config) const;

private:
    void* m_shapeData[4]; // 0x10
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape; // 0x30
    int m_coreShapeSize;          // 0x38
};

extern "C" int FUN_141897900(const hknpDecoratorShape* self, unsigned int* shapeKeys, int numShapeKeys, int flags,
                             const hknpShape::GetShapeKeysConfig& config)
{
    return self->m_coreShape->getShapeKeys(shapeKeys, numShapeKeys, flags, config);
}
}   // namespace f4m_141897900

// @f4 0x141897920
namespace f4m_141897920 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void FUN_141897920(Object* apArg1)
{
    apArg1->m30->vf21();
}
}   // namespace f4m_141897920

// @f4 0x141897940
namespace f4m_141897940 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
};


void FUN_141897940(Object* apArg1)
{
    apArg1->m30->vf26();
}
}   // namespace f4m_141897940

// @f4 0x141897960
namespace f4m_141897960 {
// src: PC_PDB_2019 0x141897960

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through, so the names
// are all the declaration needs.

class hknpCollisionQueryContext;
class hknpRayCastQuery;
class hknpQueryFilterData;
class hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The ray cast is slot 22 of that table, at 0xb0.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
    virtual void Unk_78();
    virtual void Unk_80();
    virtual void Unk_88();
    virtual void Unk_90();
    virtual void Unk_98();
    virtual void Unk_a0();
    virtual void Unk_a8();

    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;   // 0xb0

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                                     const hknpQueryFilterData& targetShapeFilterData,
                                     const hknpShapeQueryInfo& targetShapeInfo,
                                     hknpCollisionQueryCollector* collector) const
{
    m_coreShape->castRayImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace f4m_141897960

// @f4 0x141897980
namespace f4m_141897980 {
// src: PC_PDB_2019 0x141897980

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through.

class hknpCollisionQueryContext;
class hknpAabbQuery;
class hknpShapeQueryInfo;
class hknpQueryFilterData;
class hkAabb;
class hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The box query is slot 23 of that table, at 0xb8.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
    virtual void Unk_78();
    virtual void Unk_80();
    virtual void Unk_88();
    virtual void Unk_90();
    virtual void Unk_98();
    virtual void Unk_a0();
    virtual void Unk_a8();
    virtual void Unk_b0();

    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;   // 0xb8

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo,
                                       hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    m_coreShape->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, hits,
                               nmpInOut);
}
}   // namespace f4m_141897980

// @f4 0x1418979a0
namespace f4m_1418979a0 {
// src: PC_PDB_2019 0x1418979a0

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through.

class hknpCollisionQueryContext;
class hknpAabbQuery;
class hknpShapeQueryInfo;
class hknpQueryFilterData;
class hkAabb;
class hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The box query override this decorator answers is slot 25, at 0xc8.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
    virtual void Unk_78();
    virtual void Unk_80();
    virtual void Unk_88();
    virtual void Unk_90();
    virtual void Unk_98();
    virtual void Unk_a0();
    virtual void Unk_a8();
    virtual void Unk_b0();
    virtual void Unk_b8();
    virtual void Unk_c0();

    virtual void FUN_1418979a0(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;   // 0xc8

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void FUN_1418979a0(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::FUN_1418979a0(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo,
                                       hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    m_coreShape->FUN_1418979a0(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, hits,
                               nmpInOut);
}
}   // namespace f4m_1418979a0

// @f4 0x1418979c0
namespace f4m_1418979c0 {
struct Target {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24(int,int,int,int,int) = 0;
};
struct DecoratorShape {
    long long unk00, unk08, unk10, unk18, unk20, unk28;
    Target* target;
};
void FUN_1418979c0(DecoratorShape* shape,int a,int b,int c,int d,int e) { shape->target->vf24(a,b,c,d,e); }
}   // namespace f4m_1418979c0

// @f4 0x1418979e0
namespace f4m_1418979e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
};


void FUN_1418979e0(Object* apArg1)
{
    apArg1->m30->vf27();
}
}   // namespace f4m_1418979e0

// @f4 0x141897a00
namespace f4m_141897a00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28(void*);
};


void* FUN_141897a00(Object* apArg1, void* apArg2)
{
    apArg1->m30->vf28(apArg2);
    return apArg2;
}
}   // namespace f4m_141897a00

// @f4 0x141897a20
namespace f4m_141897a20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141897a20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141897a20

// @f4 0x141897a70
namespace f4m_141897a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// The base of every physics shape; its destructor lives elsewhere.
class hknpShape : public hkReferencedObject {
public:
    hknpShape();
    virtual ~hknpShape();

    char m_shapeData[0x30 - 0x10];
};

// A shape that wraps another shape.  src: PC_PDB_2019 (64 bytes)
class hknpDecoratorShape : public hknpShape {
public:
    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hknpDecoratorShape* object = static_cast<hknpDecoratorShape*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hknpDecoratorShape) : object->m_memSize);
    }

    const hknpShape* m_coreShape;
    int m_coreShapeSize;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x141897a70
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hknpDecoratorShape>(void*);
}   // namespace f4m_141897a70

// @f4 0x141897ad0
namespace f4m_141897ad0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned int m18; // +0x18
    int m1c; // +0x1c
    unsigned int m20; // +0x20
    int m24; // +0x24
    unsigned int m28; // +0x28
};

void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_141897ad0(Object* apArg1)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00(&apArg1->m10);
    apArg1->m18 = 0xffffffff;
    apArg1->m1c = 0x7f7fffff;
    apArg1->m20 = 0xff7fffff;
    apArg1->m24 = 0x7f7fffff;
    apArg1->m28 = 0xff7fffff;
    return apArg1;
}
}   // namespace f4m_141897ad0

// @f4 0x141897b20
namespace f4m_141897b20 {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool Good() const;
    virtual void Seek(int);
    virtual size_t Tell() const;
    virtual void SetEndianSwap(bool);
    virtual size_t DoRead(void*, size_t);
    size_t m_uiAbsoluteCurrentPos;
    template<class T> void Read(T& value) { m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value)); }
};
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned);
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};
struct BSSpeedSampleStateData {
    struct SpeedSample { float input, speed; };
    struct DirectionSampleData { BSTArray<SpeedSample> samples; float direction; };
    BSTArray<DirectionSampleData> DirSampleA;
    int iState;
    float fDirectionMin, fDirectionMax, fInputSpeedMin, fInputSpeedMax;
    void LoadBinary(NiBinaryStream& arStream);
};
extern bool FUN_141b10ff0(BSTArrayHeapAllocator*, unsigned, unsigned);
extern bool FUN_141b11070(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
template<> inline bool BSTArray<BSSpeedSampleStateData::SpeedSample>::SetSize(unsigned count) {
    if (!count) {
        if (data) size = 0;
    } else if (count != size && count > capacity) {
        bool ok;
        if (capacity == 0) ok = FUN_141b10ff0(this, count, sizeof(BSSpeedSampleStateData::SpeedSample));
        else ok = FUN_141b11070(this, count, size, 0, 0, sizeof(BSSpeedSampleStateData::SpeedSample));
        if (!ok) return false;
    }
    size = count;
    return true;
}

// src: PC_PDB_2019 0x141897b20
void BSSpeedSampleStateData::LoadBinary(NiBinaryStream& arStream) {
    unsigned uinumDirections = 0, uinumSpeedSamples = 0;
    arStream.Read(iState);
    arStream.Read(fDirectionMin);
    arStream.Read(fDirectionMax);
    arStream.Read(fInputSpeedMin);
    arStream.Read(fInputSpeedMax);
    arStream.Read(uinumDirections);
    DirSampleA.SetSize(uinumDirections);
    for (unsigned row = 0; row < uinumDirections; ++row) {
        arStream.Read(DirSampleA[row].direction);
        arStream.Read(uinumSpeedSamples);
        DirSampleA[row].samples.SetSize(uinumSpeedSamples);
        for (unsigned i = 0; i < uinumSpeedSamples; ++i) {
            SpeedSample* speeds = static_cast<SpeedSample*>(DirSampleA[row].samples.data);
            arStream.Read(speeds[i].input);
            speeds = static_cast<SpeedSample*>(DirSampleA[row].samples.data);
            arStream.Read(speeds[i].speed);
        }
    }
}
}   // namespace f4m_141897b20

// @f4 0x141897d10
namespace f4m_141897d10 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141897d10(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141897d10

// @f4 0x141897d30
namespace f4m_141897d30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_141897d30(Object* apArg1)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141897d30

// @f4 0x141897d50
namespace f4m_141897d50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_141897d50(Object* apArg1)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141897d50

// @f4 0x141897d90
namespace f4m_141897d90 {
void FUN_141b10fd0(void* object);
void FUN_141b10d00(void* object);

struct Entry_141897d90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Owner_141897d90
{
    Entry_141897d90* entries;
};

void FUN_141897d90(Owner_141897d90* owner, uint32_t index, uint32_t count)
{
    Entry_141897d90* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            FUN_141b10fd0(entry);
            FUN_141b10d00(&entry->unk10);
        }
        ++entry;
    }
}
}   // namespace f4m_141897d90

// @f4 0x141897df0
namespace f4m_141897df0 {
struct DirectionSampleData : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint64_t m18;
};

extern "C" void FUN_1416f2a40(void*, uint32_t, uint32_t);
extern "C" void FUN_141897d90(void*, uint32_t, uint32_t);
extern "C" void FUN_141b10fc0(void*);
extern "C" bool FUN_141b10ff0(void*, uint32_t, uint32_t);
extern "C" bool FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void FUN_141b11250(void*);

class BSTArray_DirectionSampleData : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool FUN_141897df0(uint32_t aiNewSize);
};

bool BSTArray_DirectionSampleData::FUN_141897df0(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                DirectionSampleData* entry = (DirectionSampleData*)data;
                uint64_t count = size;
                do
                {
                    if (entry->data != nullptr)
                    {
                        entry->Deallocate();
                        entry->size = 0;
                    }
                    FUN_141b10fc0((BSTArrayBase*)entry);
                    FUN_141b11250((BSTArrayHeapAllocator*)entry);
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = FUN_141b10ff0(this, aiNewSize, 0x20);
            }
            else
            {
                result = FUN_141b11070(this, aiNewSize, oldSize, 0, 0, 0x20);
            }
            if (result)
            {
                FUN_141897d90(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            FUN_1416f2a40(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            FUN_141897d90(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace f4m_141897df0

// @f4 0x141897ef0
namespace f4m_141897ef0 {
struct NiPoint2
{
    float x;
    float y;
};

extern "C" bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                               uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x141897ef0
template <>
bool BSTArray<NiPoint2, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
            success = true;
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                success = FUN_141b10ff0(this, aiNewSize, sizeof(NiPoint2));
            else
                success = FUN_141b11070(this, aiNewSize, oldSize, 0, 0, sizeof(NiPoint2));
        }
    }

    return CommitSize(aiNewSize, success);
}
}   // namespace f4m_141897ef0
