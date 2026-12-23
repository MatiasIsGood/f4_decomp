// src/f4staging/f4blk_141740000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141749080
namespace f4m_141749080 {
extern uint64_t FUN_1414ff3b0(uint64_t);
extern uint64_t FUN_141654840(uint64_t, uint64_t);

bool FUN_141749080(int64_t argument1)
{
  uint64_t value1;
  int value2;

  value1 = FUN_1414ff3b0((uint64_t)(*(uint64_t *)(argument1 + 8)));
  value2 = (int)FUN_141654840((uint64_t)(value1), (uint64_t)("hkRootLevelContainer"));
  return value2 == 0;
}
}   // namespace f4m_141749080

// @f4 0x1417492a0
namespace f4m_1417492a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


void FUN_1414b01c0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1417492a0(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_1417492a0

// @f4 0x141749310
namespace f4m_141749310 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
};

void FUN_141749310(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141749310

// @f4 0x141749350
namespace f4m_141749350 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class T>
class hkRefPtr
{
public:
    T* m_pntr;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
public:
    void operator=(const hkRefVariant& other);
};

// src: PC_PDB_2019 0x141749350
void hkRefVariant::operator=(const hkRefVariant& other)
{
    if (this != &other)
    {
        hkReferencedObject* newObject = other.m_pntr;
        if (newObject)
            newObject->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = newObject;
    }
}
}   // namespace f4m_141749350

// @f4 0x141749400
namespace f4m_141749400 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int DAT_145b02960;
void FUN_1414b01c0(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_141749400(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Object2* result3 = (Object2*)TlsGetValue(DAT_145b02960);
        result3->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace f4m_141749400

// @f4 0x141749780
namespace f4m_141749780 {
void* FUN_1418e1fd0(void* arg);
void* FUN_1414ff3b0(void* arg);

struct State_141749780 {
    uint64_t unk00;
    uint64_t flags;
    uint64_t unk10;
};

void* FUN_141749780(State_141749780* state)
{
    if (FUN_1418e1fd0(&state->unk10) != 0) {
        void* result = FUN_1418e1fd0(&state->unk10);
        return FUN_1414ff3b0(result);
    }
    return (void*)(state->flags & 0xfffffffffffffffeULL);
}
}   // namespace f4m_141749780

// @f4 0x141749900
namespace f4m_141749900 {
void FUN_1414b01e0(void* self, void* arg);
void FUN_1418e1f40(void* self, void* a, void* b);
void* FUN_1418e1fd0(void* self);
void* FUN_1414ff3b0(void* self);

struct Obj_141749900 {
    void* unk00;
    void* unk08;
    char unk10[0x10];
};

void FUN_141749900(Obj_141749900* self, void* a, void* b, void* c)
{
    FUN_1414b01e0(self, a);
    FUN_1418e1f40(&self->unk10, b, c);
    void* result = FUN_1418e1fd0(&self->unk10);
    if (result != 0) {
        result = FUN_1414ff3b0(FUN_1418e1fd0(&self->unk10));
    }
    FUN_1414b01e0(&self->unk08, result);
}
}   // namespace f4m_141749900

// @f4 0x141749970
namespace f4m_141749970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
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
    virtual void* vf8(Object2*, int);
};


extern unsigned char DAT_142dc3388[];
void FUN_141749da0(void*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

Object* FUN_141749970(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dc3388;
    apArg1->m18 = (apArg2->vf8(apArg2, apArg3));
    FUN_141749da0(&apArg1->m20, apArg3);
    HkAddReference(apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141749970

// @f4 0x1417499f0
namespace f4m_1417499f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3388[];
void FUN_141749df0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_1417499f0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3388;
    HkRemoveReference(apArg1->m10);
    FUN_141749df0(&apArg1->m20);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1417499f0

// @f4 0x141749a70
namespace f4m_141749a70 {
struct BufferedStream_141749a70
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    void* reader;                    
    uint64_t unk18;                  
    uint8_t* buffer;                 
    int32_t position;                
    int32_t end;                     
    int32_t capacity;                
};
void FUN_1416550a0(void*,const void*,uint32_t);
int32_t FUN_141749e20(void* reader, uint8_t* buffer, int32_t capacity);

int32_t FUN_141749a70(BufferedStream_141749a70* stream, uint8_t* dest, int32_t count)
{
    int32_t available = stream->end - stream->position;
    int32_t remaining = count;
    int32_t totalRead = 0;

    if (count > available) {
        do {
            FUN_1416550a0((void*)(dest + totalRead), (const void*)(stream->buffer + stream->position), available);
            remaining -= available;
            totalRead += available;
            stream->position = 0;
            stream->end = 0;
            available = FUN_141749e20(stream->reader, stream->buffer, stream->capacity);
            if (available == 0)
                return totalRead;
            stream->end = available;
        } while (remaining > available);
    }

    FUN_1416550a0((void*)(dest + totalRead), (const void*)(stream->buffer + stream->position), remaining);
    stream->position += remaining;
    return totalRead + remaining;
}
}   // namespace f4m_141749a70

// @f4 0x141749b20
namespace f4m_141749b20 {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int skip(int nbytes);   // 30
};
int FUN_141749e20(hkStreamReader* sr, char* buf, int nbytes);   // refillBuffer (static)
class hkBufferedStreamReader : public hkStreamReader {
public:
    virtual int skip(int nbytes);
    uint64_t unk08;
    hkStreamReader* m_stream;   // 10
    uint64_t unk18;
    struct Buffer {
        char* begin;     // 20
        int current;     // 28
        int size;        // 2c
        int capacity;    // 30
    } m_buf;
};

// src: PC_PDB_2019 0x141749b20
int hkBufferedStreamReader::skip(int nbytes) {
    int buffered = m_buf.size - m_buf.current;
    int skipped = 0;
    if (nbytes > buffered) {
        m_buf.current = 0;
        m_buf.size = 0;
        nbytes -= buffered;
        int toSkip = nbytes / 512;
        int n = m_stream->skip(toSkip);
        if (n < toSkip)
            return n + buffered;
        nbytes -= toSkip;
        skipped = toSkip + buffered;
        buffered = FUN_141749e20(m_stream, m_buf.begin, m_buf.capacity);
        m_buf.size = buffered;
    }
    int n = nbytes < buffered ? nbytes : buffered;
    m_buf.current += n;
    return n + skipped;
}
}   // namespace f4m_141749b20

// @f4 0x141749bd0
namespace f4m_141749bd0 {
class hkStreamReader;
int FUN_141749e20(hkStreamReader* stream, void* buf, int n);   // refillBuffer

namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
    void memMove(void* dst, const void* src, int nbytes);
}

class hkStreamReader
{
public:
    virtual ~hkStreamReader();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual int peek(void* buf, int nbytes);
    char pad08[8];
};

class hkSeekableStreamReader : public hkStreamReader
{
};

class hkBufferedStreamReader : public hkSeekableStreamReader
{
public:
    virtual int peek(void* buf, int nbytes);

    enum { BUFFER_ALIGN = 512 };

    struct Buffer
    {
        char* m_data;
        int m_current;
        int m_valid;
        int m_capacity;
    };

    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    Buffer m_buf;
};

// src: PC_PDB_2019 0x141749bd0
int hkBufferedStreamReader::peek(void* buf, int nbytes)
{
    if (nbytes > m_buf.m_capacity - BUFFER_ALIGN)
        return -1;

    if (m_buf.m_current + nbytes > m_buf.m_valid)
    {
        int nleft = m_buf.m_valid - m_buf.m_current;
        int newStart = BUFFER_ALIGN - (nleft % BUFFER_ALIGN);
        if (newStart != m_buf.m_current && nleft != 0)
            hkMemUtil::memMove(m_buf.m_data + newStart, m_buf.m_data + m_buf.m_current, nleft);
        m_buf.m_current = newStart;
        m_buf.m_valid = newStart + nleft;
        m_buf.m_valid += FUN_141749e20(m_stream, m_buf.m_data + m_buf.m_valid, m_buf.m_capacity - m_buf.m_valid);
    }

    int n = m_buf.m_valid - m_buf.m_current;
    if (nbytes < n)
        n = nbytes;
    hkMemUtil::memCpy(buf, m_buf.m_data + m_buf.m_current, n);
    return n;
}
}   // namespace f4m_141749bd0

// @f4 0x141749cc0
namespace f4m_141749cc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* FUN_141749cc0(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m28 == apArg1->m2c)
    {
        if (apArg1->m10->vf4(&tmp)->m0 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141749cc0

// @f4 0x141749d10
namespace f4m_141749d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


Object* FUN_141749d10(Object* apArg1)
{
    return (apArg1->m18 != 0 ? apArg1 : 0);
}
}   // namespace f4m_141749d10

// @f4 0x141749d30
namespace f4m_141749d30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

enum hkSeekableStreamReader_SeekWhence
{
    SeekWhence_begin,
    SeekWhence_current,
    SeekWhence_end
};

struct hkResult
{
    uint64_t result;
};

struct hkStreamReader;

struct hkSeekableStreamReader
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
    virtual void unknown048(int offset, hkSeekableStreamReader_SeekWhence whence);
};

struct hkBufferedStreamReaderBuffer
{
    uint8_t unknown000[0x8];
};

struct hkBufferedStreamReader
{
    hkSeekableStreamReader unknown000;
    uint8_t unknown008[0x8];
    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    uint8_t unknown020[0x8];
    hkBufferedStreamReaderBuffer unknown028;
};

hkResult FUN_141749d30(hkBufferedStreamReader* object, uint64_t offset, hkSeekableStreamReader_SeekWhence whence)
{
    object->unknown028 = hkBufferedStreamReaderBuffer();
    object->m_seekStream->unknown048((int)offset, whence);
    hkResult result;
    result.result = offset;
    return result;
}
}   // namespace f4m_141749d30

// @f4 0x141749d60
namespace f4m_141749d60 {
class hkBool {
public:
    char m_bool;
};

struct hkResult {
    int m_enum;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void unk02();
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;
};

class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int nbytes);
};

class hkSeekableStreamReader : public hkStreamReader {
public:
    enum SeekWhence {
    };

    virtual hkSeekableStreamReader* isSeekTellSupported();
    virtual hkResult seek(int offset, SeekWhence whence) = 0;
    virtual int tell() const = 0;
};

class hkBufferedStreamReader : public hkSeekableStreamReader {
public:
    // The read-ahead buffer: bytes, read position, bytes held, capacity.
    struct Buffer {
        char* m_data;
        int m_position;
        int m_count;
        int m_capacity;
    };

    virtual int tell() const;

    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    Buffer m_buf;
};

// src: PC_PDB_2019 0x141749d60
int hkBufferedStreamReader::tell() const
{
    int childPos = m_seekStream->tell();
    if (childPos >= 0)
        return childPos - m_buf.m_count + m_buf.m_position;
    return -1;
}
}   // namespace f4m_141749d60

// @f4 0x141749da0
namespace f4m_141749da0 {
// addr: 0x141749da0
// src: reasoned from aligned heap allocation and buffer initialization

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;
extern "C" void* FUN_1414ae960(void* allocator, int size, int alignment);

struct MemoryRouter_141749da0
{
    uint8_t pad00[0x58];
    void* heap;
};

struct Buffer_141749da0
{
    char* begin;
    int current;
    int size;
    int capacity;
};

Buffer_141749da0* FUN_141749da0(Buffer_141749da0* self, int cap)
{
    MemoryRouter_141749da0* router = (MemoryRouter_141749da0*)TlsGetValue(DAT_145b02960);
    self->begin = (char*)FUN_1414ae960(router->heap, cap, 0x40);
    self->current = 0;
    self->size = 0;
    self->capacity = cap;
    return self;
}
}   // namespace f4m_141749da0

// @f4 0x141749df0
namespace f4m_141749df0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_141749df0(uint64_t *argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = *argument1;
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141749df0

// @f4 0x141749e20
namespace f4m_141749e20 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object2* vf4(void*, int);
    virtual int vf5(void*, int);
};

struct Object2
{
    unsigned char m0; // +0x0
};


int FUN_141749e20(Object* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    Object2* result = (Object2*)(apArg1->vf4(&tmp, apArg3));
    if (result->m0 == 0)
    {
        return 0;
    }
    int value5 = apArg3;
    int value6 = 0;
    if (apArg3 != 0)
    {
        int cur = apArg3;
        int cur2 = 0;
        int result2;
        do
        {
            result2 = apArg1->vf5((uint8_t*)apArg2 + (__int64)cur2, cur);
            if ((int)result2 <= 0)
            {
                return cur2;
            }
            cur = cur - result2;
            cur2 = cur2 + result2;
        } while ((cur) != 0);
        value5 = cur;
        value6 = cur2;
    }
    return value6;
}
}   // namespace f4m_141749e20

// @f4 0x141749ed0
namespace f4m_141749ed0 {
extern uint32_t DAT_145b02960;
extern void* DAT_142c175d0;

void FUN_1414ae960(void* threadData, uint32_t index, uint32_t value);

struct ThreadContext_141749ed0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* data;
};

void FUN_141749ed0(uint32_t value, uint32_t index)
{
    void* tls = ((void* (*)(uint32_t))DAT_142c175d0)(DAT_145b02960);
    ThreadContext_141749ed0* context = (ThreadContext_141749ed0*)tls;
    FUN_1414ae960(context->data, index, value);
}
}   // namespace f4m_141749ed0

// @f4 0x141749f10
namespace f4m_141749f10 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_141749f10(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141749f10

// @f4 0x141749f70
namespace f4m_141749f70 {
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

void FUN_141749f70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141749f70

// @f4 0x141749fc0
namespace f4m_141749fc0 {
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

void FUN_141749fc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141749fc0
