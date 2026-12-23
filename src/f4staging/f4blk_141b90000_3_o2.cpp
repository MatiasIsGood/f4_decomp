// src/f4staging/f4blk_141b90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b93590
namespace f4m_141b93590 {
extern "C" void FUN_141b8f6d0(float* out);

struct FUN_141b93590_Struct {
    float* unk00;
    float* unk08;
    float* unk10;
};

extern "C" void FUN_141b93590(FUN_141b93590_Struct* self)
{
    float z = *self->unk10;
    float y = *self->unk08;
    float x = *self->unk00;
    float out[3];
    out[0] = x;
    out[1] = y;
    out[2] = z;
    FUN_141b8f6d0(out);
}
}   // namespace f4m_141b93590

// @f4 0x141b93740
namespace f4m_141b93740 {
namespace BSResource
{
    class Location;

    class Stream
    {
    public:
        virtual ~Stream();
        virtual uint32_t DoOpen();

        // Sets flag bits atomically.
        void SetFlags(uint32_t mask)
        {
            uint32_t previous;
            do
            {
                previous = flags;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), previous | mask, previous)) != previous);
        }

        // Drops one reference (counted in the upper 20 bits); returns the remaining count bits.
        uint32_t DecRef()
        {
            uint32_t current = flags;
            uint32_t expected;
            uint32_t desired;
            do
            {
                expected = current;
                desired = expected - 0x1000;
                current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), desired, expected));
            } while (current != expected);
            return desired & 0xfffff000;
        }

        uint32_t totalSize;
        uint32_t flags;
    };
}

struct StreamPointer
{
    BSResource::Stream* object;

    void Reset()
    {
        if (object)
        {
            BSResource::Stream* old = object;
            object = 0;
            if (old->DecRef() == 0)
                delete old;
        }
    }
};

void FUN_141b3f180(void* stream);
uint32_t FUN_141b7d440(const char* fileName, StreamPointer& stream, bool writable, BSResource::Location* location);
extern const void* DAT_142e14278[];

class BSResourceNiBinaryStream
{
public:
    const void* const* vtable;
    uint64_t absolutePosition;
    StreamPointer stream;
    void* buffer;
    uint64_t unk20;
    uint32_t lastError;

    BSResourceNiBinaryStream* FUN_141b93740(const char* fileName, bool writable, BSResource::Location* location, bool fullReadHint);
};

// Opens the named resource stream; on failure the stream reference is dropped and the error kept.
BSResourceNiBinaryStream* BSResourceNiBinaryStream::FUN_141b93740(const char* fileName, bool writable, BSResource::Location* location, bool fullReadHint)
{
    FUN_141b3f180(this);
    vtable = DAT_142e14278;
    StreamPointer* slot = &stream;
    slot->object = 0;
    buffer = 0;
    unk20 = 0;
    lastError = 0;
    lastError = FUN_141b7d440(fileName, stream, writable, location);
    BSResource::Stream* opened = stream.object;
    if (lastError == 0)
    {
        uint32_t mode = fullReadHint ? 0xe : 0xa;
        opened->SetFlags(mode);
        lastError = opened->DoOpen();
    }
    else
    {
        stream.Reset();
    }
    return this;
}
}   // namespace f4m_141b93740

// @f4 0x141b93b20
namespace f4m_141b93b20 {
// A binary stream over a resource file: the open stream at 0x10.  src: modding community (F4SE BSResourceNiBinaryStream)
class BSResourceNiBinaryStream {
public:
    bool IsValid();

    void* vtable;
    void* unk08;
    void* stream;
};

// True while the stream has an open file behind it.  src: modding community (F4SE 0.6.23)
bool BSResourceNiBinaryStream::IsValid()
{
    return stream != 0;
}
}   // namespace f4m_141b93b20

// @f4 0x141b93b30
namespace f4m_141b93b30 {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0
};

// Where a seek counts from.  src: modding community (CommonLibF4 BSResource::SeekMode)
enum SeekMode {
    kSet = 0,
    kCurrent = 1,
    kEnd = 2
};

// A resource stream: its size at 0x8, flags at 0xc (bit 0: size unknown), slot 9 seeks.  src: modding community (CommonLibF4 BSResource::Stream)
class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t bytes, uint64_t& read) const;
    virtual ErrorCode DoReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const;
    virtual ErrorCode DoWrite(const void* buffer, uint64_t bytes, uint64_t& written) const;
    virtual ErrorCode DoSeek(int64_t offset, SeekMode whence, uint64_t& position) const;

    uint32_t totalSize;
    uint32_t flags;
};

// A binary stream over a resource file: the stream at 0x10, its read buffer at 0x18, the position at 0x20, the last error at 0x28.  src: modding community (CommonLibF4 BSResourceNiBinaryStream)
class BSResourceNiBinaryStream {
public:
    void Seek(int64_t delta);

    void* vtable;
    uint64_t unk08;
    Stream* stream;
    void* buffer;
    uint64_t streamPos;
    ErrorCode lastError;
};

// Moves the position: within the buffer (clamped to a known size), else through the stream.  src: modding community (F4SE 0.6.23)
void BSResourceNiBinaryStream::Seek(int64_t delta)
{
    if (buffer) {
        streamPos += delta;
        if (!(stream->flags & 1) && streamPos > stream->totalSize) {
            streamPos = stream->totalSize;
        }
    } else {
        lastError = stream->DoSeek(delta, kCurrent, streamPos);
    }
}
}   // namespace f4m_141b93b30

// @f4 0x141b93b90
namespace f4m_141b93b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_141b93b90(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141b93b90

// @f4 0x141b93ba0
namespace f4m_141b93ba0 {
struct SBTraits_141b93ba0;

class Stream_141b93ba0
{
public:
    char pad[8];
    uint32_t size;      // 0x08
};

class StreamBuffer_141b93ba0
{
public:
    uint32_t FUN_141b94170(void*& arpBuffer, uint64_t& auiReadSize, uint64_t auiPos) throw();

    char pad[0x30];
    uint32_t flags;     // 0x30
};

struct BufferInfo_141b93ba0
{
    void* pvBuffer;                 // 0x00
    uint64_t uiTotalSize;           // 0x08
    uint64_t uiBufferAllocSize;     // 0x10
    uint64_t uiBufferReadSize;      // 0x18
    uint64_t uiBufferPos;           // 0x20
    uint64_t uiStreamPos;           // 0x28
};

class BSResourceNiBinaryStream_141b93ba0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void FUN_141b93ba0(BufferInfo_141b93ba0& aInfo);

    char pad08[8];
    Stream_141b93ba0* spStream;         // 0x10
    StreamBuffer_141b93ba0* pBuffer;    // 0x18
    uint64_t uiStreamPos;               // 0x20
    uint32_t eLastError;                // 0x28
};

void BSResourceNiBinaryStream_141b93ba0::FUN_141b93ba0(BufferInfo_141b93ba0& aInfo)
{
    aInfo.pvBuffer = 0;
    aInfo.uiTotalSize = spStream ? spStream->size : 0;
    if (pBuffer)
    {
        eLastError = pBuffer->FUN_141b94170(aInfo.pvBuffer, aInfo.uiBufferReadSize, uiStreamPos);
        aInfo.uiBufferAllocSize = aInfo.uiBufferReadSize;
        pBuffer->flags &= ~1u;
    }
    else
    {
        aInfo.uiBufferAllocSize = 0;
        aInfo.uiBufferReadSize = 0;
        aInfo.uiBufferPos = 0;
    }
    aInfo.uiStreamPos = (uint32_t)uiStreamPos;
}
}   // namespace f4m_141b93ba0

// @f4 0x141b93c40
namespace f4m_141b93c40 {
struct Cls_141b93c40 {
    void** vtbl;
    uint8_t unk08[8];
};

extern "C" uint32_t FUN_141b93c40(Cls_141b93c40* self, char* dest, uint32_t count, int terminator)
{
    uint32_t written = 0;
    if (count != 0 && dest != nullptr) {
        uint32_t remaining = count - 1;
        char ch = 0;
        if (remaining != 0) {
            do {
                void** vtbl = self->vtbl;
                --remaining;
                uint64_t n = reinterpret_cast<uint64_t(*)(Cls_141b93c40*, char*, uint32_t)>(vtbl[5])(self, &ch, 1);
                *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += n;
                if (n == 0) {
                    break;
                }
                if (static_cast<int>(ch) == terminator) {
                    break;
                }
                *dest = ch;
                ++dest;
                ++written;
            } while (remaining != 0);
        }
        *dest = 0;
    }
    return written;
}
}   // namespace f4m_141b93c40

// @f4 0x141b93ce0
namespace f4m_141b93ce0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_141b93ce0(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x8) : 0; }
}   // namespace f4m_141b93ce0

// @f4 0x141b93d00
namespace f4m_141b93d00 {
class Source_141b93d00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint32_t Read(void* buffer, uint64_t size, uint64_t* bytesRead);   // 0x30

    char pad08[4];
    uint32_t flags;     // 0x0c
};

uint32_t FUN_141b94510(void* stream, void* buffer, uint64_t position, uint64_t size, uint64_t* bytesRead) throw();

// src: RTTI (BSResourceNiBinaryStream), virtual slot 5
class BSResourceNiBinaryStream_141b93d00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void FUN_141b93d00(void* buffer, uint64_t size);

    char pad08[8];
    Source_141b93d00* source;   // 0x10
    void* stream;               // 0x18
    uint64_t position;          // 0x20
    uint32_t status;            // 0x28
};

void BSResourceNiBinaryStream_141b93d00::FUN_141b93d00(void* buffer, uint64_t size)
{
    uint64_t bytesRead = 0;
    if (stream)
    {
        status = FUN_141b94510(stream, buffer, position, size, &bytesRead);
        position += bytesRead;
    }
    else
    {
        uint32_t result;
        if (source->flags & 1)
            result = 8;
        else
            result = source->Read(buffer, size, &bytesRead);
        position += bytesRead;
        status = result;
    }
}
}   // namespace f4m_141b93d00

// @f4 0x141b93d90
namespace f4m_141b93d90 {
enum ErrorCode : int {
    EC_UNSUPPORTED = 8
};

struct Stream;

struct StreamVTable {
    void* reserved[8];
    ErrorCode (*doWrite)(Stream* self, const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64* uiwrite);
};

struct Stream {
    StreamVTable* vtable;
    unsigned char reserved[4];
    unsigned char uiFlags;
};

struct BufferType {
    ErrorCode writeAt(const void* apBuffer, unsigned __int64 uiStreamPos, unsigned __int64 auiBytes, unsigned __int64& uiwrite);
};

struct BSResourceNiBinaryStream {
    unsigned char base[0x10];
    Stream* spStream;
    BufferType* pBuffer;
    unsigned __int64 uiStreamPos;
    ErrorCode eLastError;
    unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
};

extern "C" int FUN_141b947b0(BufferType* buffer, const void* apBuffer, unsigned __int64 uiStreamPos, unsigned __int64 auiBytes, unsigned __int64* uiwrite);

unsigned __int64 BSResourceNiBinaryStream::DoWrite(const void* apBuffer, unsigned __int64 auiBytes) // src: PC_PDB_2019 0x141b93d90
{
    unsigned __int64 uiwrite = 0;
    ErrorCode status;
    BufferType* pBuffer = this->pBuffer;
    if (pBuffer != nullptr)
    {
        status = (ErrorCode)FUN_141b947b0(pBuffer, apBuffer, this->uiStreamPos, auiBytes, &uiwrite);
    }
    else
    {
        Stream* pPtr = this->spStream;
        if ((pPtr->uiFlags & 1) != 0)
        {
            StreamVTable* vtable = pPtr->vtable;
            status = vtable->doWrite(pPtr, apBuffer, auiBytes, &uiwrite);
        }
        else
        {
            status = EC_UNSUPPORTED;
        }
    }

    this->uiStreamPos += uiwrite;
    this->eLastError = status;
    return uiwrite;
}
}   // namespace f4m_141b93d90

// @f4 0x141b93e70
namespace f4m_141b93e70 {
struct Sink_141b93e70
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void Write(void* context, uint64_t count, uint64_t* written);

    char pad08[4];
    uint32_t pad0c;
};

struct Buffer_141b93e70
{
    Sink_141b93e70* sink;       // 0x00
    uint64_t begin;             // 0x08
    uint64_t limit;             // 0x10
    uint64_t end;               // 0x18
    char pad20[8];
    void* context;              // 0x28
    uint32_t flags;             // 0x30

    void FUN_141b93e70();
};

void Buffer_141b93e70::FUN_141b93e70()
{
    if (flags & 2)
    {
        if (begin < end && end <= limit)
        {
            Sink_141b93e70* s = sink;
            uint64_t written = 0;
            if (s->pad0c & 1)
                s->Write(context, end - begin, &written);
        }
    }
}
}   // namespace f4m_141b93e70

// @f4 0x141b93ec0
namespace f4m_141b93ec0 {
struct Sub_141b93ec0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

struct Obj_141b93ec0 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
};

extern "C" void FUN_141b93ec0(Sub_141b93ec0* self)
{
    if ((self->unk30 & 2) == 0)
        return;
    uint64_t rdx = self->unk08;
    uint64_t r8 = self->unk18;
    if (rdx >= r8)
        return;
    if (r8 > self->unk10)
        return;
    Obj_141b93ec0* r10 = reinterpret_cast<Obj_141b93ec0*>(self->unk00);
    uint64_t local = 0;
    if ((r10->unk0c & 1) == 0)
        return;
    void** vtbl = *reinterpret_cast<void***>(r10);
    r8 -= rdx;
    uint64_t rdx2 = self->unk28;
    typedef void (*Fn)(Obj_141b93ec0*, uint64_t, uint64_t, uint64_t*);
    Fn fn = reinterpret_cast<Fn>(vtbl[8]);
    fn(r10, rdx2, r8, &local);
}
}   // namespace f4m_141b93ec0

// @f4 0x141b93f20
namespace f4m_141b93f20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSResourceNiBinaryStream;

void FUN_141b93a00(BSResourceNiBinaryStream* object);  // BSResourceNiBinaryStream's destructor

// src: RTTI (slot 0 of BSResourceNiBinaryStream's vtable, .?AVBSResourceNiBinaryStream@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResourceNiBinaryStream* object, unsigned int flags)
{
    FUN_141b93a00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b93f20

// @f4 0x141b93f80
namespace f4m_141b93f80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Device_141b93f80
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Write(void* handle, uint64_t size, void* result);   // slot 8

    uint8_t pad08[4];
    uint32_t flags;             // 0x0c
};

class Buffer_141b93f80
{
public:
    ~Buffer_141b93f80() throw()
    {
        if (flags & 2)
        {
            uint64_t begin = cursor;
            uint64_t end = limit;
            if (begin < end && end <= capacity)
            {
                void* result = 0;
                if (device->flags & 1)
                    device->Write(handle, end - begin, &result);
            }
        }
    }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_141b93f80(uint32_t deleteFlags);

    Device_141b93f80* device;   // 0x00
    uint64_t cursor;            // 0x08
    uint64_t capacity;          // 0x10
    uint64_t limit;             // 0x18
    uint64_t pad20;
    void* handle;               // 0x28
    uint32_t flags;             // 0x30
};

void* Buffer_141b93f80::FUN_141b93f80(uint32_t deleteFlags)
{
    this->Buffer_141b93f80::~Buffer_141b93f80();
    if (deleteFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141b93f80
