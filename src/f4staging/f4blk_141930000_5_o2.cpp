// src/f4staging/f4blk_141930000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141935140
namespace f4m_141935140 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd7568[];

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

void* FUN_141935140(Object* apArg1)
{
    apArg1->m0 = DAT_142dd7568;
    HkRemoveReference(apArg1->m10);
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141935140

// @f4 0x141935400
namespace f4m_141935400 {
// A one-word status value; zero means success.
struct hkResult
{
    int m_enum;
};

// Stream sink: writes a run of bytes and reports how many it accepted.
class hkStreamWriter
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int write(void const* data, int dataLen);
};

class hkPlatformObjectWriter
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    hkResult* writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen);
};

// src: PC_PDB_2019 0x141935400
hkResult* hkPlatformObjectWriter::writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen)
{
    result->m_enum = writer->write(data, dataLen) != dataLen;
    return result;
}
}   // namespace f4m_141935400

// @f4 0x141935440
namespace f4m_141935440 {
// src: PC_PDB_2019 0x141935440

// The layout rules a structure is serialized with.
class hkStructureLayout
{
public:
    enum LayoutRules
    {
        RULES_UNKNOWN
    };

    LayoutRules m_rules; // 0x00
};

// Havok's object copier: it owns the layout the serializers ask it for.
class hkObjectCopier
{
public:
    unsigned char unknown_00[0x14]; // 0x00: copier state
    hkStructureLayout m_layout;     // 0x14
};

class hkPlatformObjectWriter
{
public:
    hkStructureLayout const& getLayout() const;

private:
    unsigned char unknown_00[0x10]; // 0x00: writer base state
    hkObjectCopier* m_copier;       // 0x10
    void* m_cache;                  // 0x18
};

// The layout rules the writer's copier carries.
hkStructureLayout const& hkPlatformObjectWriter::getLayout() const
{
    return m_copier->m_layout;
}
}   // namespace f4m_141935440

// @f4 0x141935450
namespace f4m_141935450 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142dd7508[];

Object* FUN_141935450(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dd7508;
    return apArg1;
}
}   // namespace f4m_141935450

// @f4 0x141935470
namespace f4m_141935470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141935470(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141935470

// @f4 0x141935480
namespace f4m_141935480 {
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

void FUN_141935480(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141935480

// @f4 0x1419354b0
namespace f4m_1419354b0 {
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

void FUN_1419354b0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419354b0

// @f4 0x1419354e0
namespace f4m_1419354e0 {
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

void FUN_1419354e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419354e0

// @f4 0x141935530
namespace f4m_141935530 {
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

void FUN_141935530(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141935530

// @f4 0x141935580
namespace f4m_141935580 {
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

void FUN_141935580(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141935580

// @f4 0x1419355d0
namespace f4m_1419355d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141934e50(void* self);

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

hkObj* target_1419355d0(hkObj* self, uint32_t flags) {
    FUN_141934e50(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419355d0

// @f4 0x141935630
namespace f4m_141935630 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkObjectWriter : public hkReferencedObject {
public:
    virtual ~hkObjectWriter() {}
    void* FUN_141935630(unsigned int flags);
};

// src: PC_PDB_2019 0x141935630 (hkObjectWriter::`vector deleting destructor')
void* hkObjectWriter::FUN_141935630(unsigned int flags) {
    this->hkObjectWriter::~hkObjectWriter();
    if (flags & 1)
        hkObjectWriter::operator delete(this, sizeof(hkObjectWriter));
    return this;
}
}   // namespace f4m_141935630

// @f4 0x141935690
namespace f4m_141935690 {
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

extern void FUN_141935140(hkReferencedObject* self);

void* FUN_141935690(hkReferencedObject* self, unsigned int flags)
{
    FUN_141935140(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141935690

// @f4 0x1419356f0
namespace f4m_1419356f0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1419356f0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;
typedef void* VoidPtr;

template hkResult hkPointerMap<ConstVoidPtr, VoidPtr, hkContainerHeapAllocator>::get(ConstVoidPtr key, VoidPtr* out) const;
}   // namespace f4m_1419356f0

// @f4 0x141935770
namespace f4m_141935770 {
void FUN_141935770()
{
}
}   // namespace f4m_141935770

// @f4 0x141935780
namespace f4m_141935780 {
extern unsigned char DAT_145b07d20[];

void* FUN_141935780()
{
    return DAT_145b07d20;
}
}   // namespace f4m_141935780

// @f4 0x141935790
namespace f4m_141935790 {
extern unsigned char DAT_145b07cd0[];

void* FUN_141935790()
{
    return DAT_145b07cd0;
}
}   // namespace f4m_141935790

// @f4 0x1419357a0
namespace f4m_1419357a0 {
// src: PC_PDB_2019 0x1419357a0
void cleanupLoadedObjecthkClassEnumItem(void* p) {}
}   // namespace f4m_1419357a0

// @f4 0x1419357b0
namespace f4m_1419357b0 {
void FUN_1419357b0()
{
}
}   // namespace f4m_1419357b0

// @f4 0x1419357c0
namespace f4m_1419357c0 {
extern unsigned char DAT_145b07d70[];

void* FUN_1419357c0()
{
    return DAT_145b07d70;
}
}   // namespace f4m_1419357c0

// @f4 0x1419357d0
namespace f4m_1419357d0 {
void FUN_1419357d0()
{
}
}   // namespace f4m_1419357d0

// @f4 0x141935880
namespace f4m_141935880 {
extern const void* const DAT_142dd7f38[];
extern const void* const DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern void* (__stdcall* DAT_142c175d0)(uint32_t);

struct Object_141935880
{
    const void* const* vtable;   
    uint64_t unk08;
    uint64_t unk10;              
    uint64_t unk18;
    uint32_t unk20;              
};

void FUN_1414aea50(void* threadData, void* buffer);

void FUN_141935880(Object_141935880* reader)
{
    reader->vtable = DAT_142dd7f38;

    if (reader->unk20 <= 1)
    {
        void* buffer = (void*)reader->unk10;
        void* tls = DAT_142c175d0(DAT_145b02960);
        FUN_1414aea50(*(void**)((char*)tls + 0x58), buffer);
    }

    reader->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141935880

// @f4 0x1419358f0
namespace f4m_1419358f0 {
extern void FUN_1416550a0(uint64_t, uint64_t, uint32_t);

int FUN_1419358f0(int64_t argument1,uint64_t argument2,int argument3)
{
  int value1;
  int value2;

  value1 = *(int *)(argument1 + 0x1c) - *(int *)(argument1 + 0x18);
  value2 = argument3;
  if (value1 < argument3) {
    value2 = value1;
  }
  FUN_1416550a0((uint64_t)(argument2), (uint64_t)((int64_t)*(int *)(argument1 + 0x18) + *(int64_t *)(argument1 + 0x10)), (uint32_t)(value2));
  *(int *)(argument1 + 0x18) = *(int *)(argument1 + 0x18) + value2;
  if ((value2 == 0) && (argument3 != 0)) {
    *(uint8_t *)(argument1 + 0x24) = 1;
  }
  return value2;
}
}   // namespace f4m_1419358f0

// @f4 0x141935960
namespace f4m_141935960 {
// src: PC_PDB_2019 0x141935960
struct Buffer
{
    char m_gap0[0x18];
    int m_pos;
    int m_end;
    int m_gap1;
    unsigned char m_flag;
};

int FUN_141935960(Buffer* b, int n)
{
    int pos = b->m_pos;
    int space = b->m_end - pos;
    int take = space < n ? space : n;
    b->m_pos += take;
    if (take == 0 && n != 0) b->m_flag = 1;
    return take;
}
}   // namespace f4m_141935960

// @f4 0x141935990
namespace f4m_141935990 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x24];
    unsigned char m24; // +0x24
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141935990(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m24 == 0);
    return apArg2;
}
}   // namespace f4m_141935990

// @f4 0x1419359b0
namespace f4m_1419359b0 {
struct Stream_1419359b0
{
    uint64_t unk00;           
    uint64_t unk08;           
    const uint8_t* data;      
    int32_t position;         
    int32_t size;             
};

void FUN_1417c6070(void* destination, const void* source, int32_t count);

int32_t FUN_1419359b0(Stream_1419359b0* stream, void* destination, int32_t requested)
{
    int32_t position = stream->position;
    int32_t count = requested;
    int32_t remaining = stream->size - position;
    if (remaining < count)
        count = remaining;
    FUN_1417c6070(destination, stream->data + position, count);
    return count;
}
}   // namespace f4m_1419359b0

// @f4 0x1419359f0
namespace f4m_1419359f0 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
	hkResult(hkResultEnum b) : m_enum(b) {}
	hkResultEnum m_enum;
};

struct hkBool
{
	hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }
	char m_bool;
};

class hkSeekableStreamReader
{
public:
	enum SeekWhence { STREAM_SET = 0, STREAM_CUR = 1, STREAM_END = 2 };
	virtual hkResult seek(int relOffset, SeekWhence whence) = 0;
	uint64_t unk08;  // 08
};

class hkMemoryStreamReader : public hkSeekableStreamReader
{
public:
	virtual hkResult seek(int relOffset, SeekWhence whence);

	const char* m_buf;  // 10
	int m_current;      // 18
	int m_bufSize;      // 1C
	int unk20;          // 20
	hkBool m_isEof;     // 24
};

// src: PC_PDB_2019 0x1419359f0
hkResult hkMemoryStreamReader::seek(int relOffset, SeekWhence whence)
{
	int absOffset = -1;
	switch (whence) {
	case STREAM_SET:
		absOffset = relOffset;
		break;
	case STREAM_CUR:
		absOffset = m_current + relOffset;
		break;
	case STREAM_END:
		absOffset = m_bufSize - relOffset;
		break;
	}
	hkResult result = HK_SUCCESS;
	if (absOffset < 0) {
		absOffset = 0;
		result = HK_FAILURE;
	} else if (absOffset > m_bufSize) {
		absOffset = m_bufSize;
		result = HK_FAILURE;
	}
	m_current = absOffset;
	m_isEof = false;
	return result;
}
}   // namespace f4m_1419359f0

// @f4 0x141935a60
namespace f4m_141935a60 {
// src: PC_PDB_2019 0x141935a60  virtual int hkMemoryStreamReader::tell() const
struct FUN_141935a60
{
    uint8_t pad0[0x18];   // 0x00
    int value;                // 0x18
    int get() const;
};

int FUN_141935a60::get() const
{
    return value;
}
}   // namespace f4m_141935a60

// @f4 0x141935a70
namespace f4m_141935a70 {
int FUN_141935a70(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141935a70

// @f4 0x141935a80
namespace f4m_141935a80 {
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

void FUN_141935a80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141935a80

// @f4 0x141935ad0
namespace f4m_141935ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141935880(void* self);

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

hkObj* target_141935ad0(hkObj* self, uint32_t flags) {
    FUN_141935880(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141935ad0

// @f4 0x141935b30
namespace f4m_141935b30 {
struct hkTypeManager
{
    enum SubType : int
    {
        SUB_TYPE_INVALID = 0x0,
        SUB_TYPE_VOID = 0x1,
        SUB_TYPE_BYTE = 0x2,
        SUB_TYPE_REAL = 0x3,
        SUB_TYPE_INT = 0x4,
        SUB_TYPE_CSTRING = 0x5,
        SUB_TYPE_CLASS = 0x6,
        SUB_TYPE_POINTER = 0x7,
        SUB_TYPE_ARRAY = 0x8,
        SUB_TYPE_TUPLE = 0x9,
        SUB_TYPE_COUNT_OF = 0xA,
    };

    struct Type
    {
        SubType m_subType;  // offset 0
        Type* m_parent;     // offset 8
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;          // offset 16

        Type* findTerminal();
    };
};

// Returns the last type in the parent chain (the terminal ancestor).
hkTypeManager::Type* hkTypeManager::Type::findTerminal()  // src: PC_PDB_2019 0x141935b30
{
    Type* terminal = this;
    for (Type* parent = m_parent; parent != nullptr; parent = parent->m_parent)
        terminal = parent;
    return terminal;
}
}   // namespace f4m_141935b30

// @f4 0x141935b60
namespace f4m_141935b60 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    int m10; // +0x10
};


int FUN_141935b60(Object* apArg1)
{
    if (apArg1->m0 == 9)
    {
        return apArg1->m10;
    }
    return -1;
}
}   // namespace f4m_141935b60

// @f4 0x141935b80
namespace f4m_141935b80 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
};


void* FUN_141935b80(Object* apArg1)
{
    if (apArg1->m0 == 6)
    {
        return apArg1->m10;
    }
    return 0;
}
}   // namespace f4m_141935b80

// @f4 0x141935ba0
namespace f4m_141935ba0 {
int FUN_141935ed0();

int FUN_141935ba0()
{
    int result = FUN_141935ed0();
    return (result == -1 ? 0x7af1f32a : result);
}
}   // namespace f4m_141935ba0

// @f4 0x141935bc0
namespace f4m_141935bc0 {
void FUN_141935cf0();

void FUN_141935bc0(void)
{
    FUN_141935cf0();
    return;
}
}   // namespace f4m_141935bc0

// @f4 0x141935cb0
namespace f4m_141935cb0 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

void FUN_141935f80(void*, void*, void*);

void* FUN_141935cb0(void* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg3 == apArg1)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    FUN_141935f80(apArg2, apArg1, apArg3);
    return apArg2;
}
}   // namespace f4m_141935cb0

// @f4 0x141935cf0
namespace f4m_141935cf0 {
struct StringBuilder_141935cf0;

StringBuilder_141935cf0* FUN_14174d030(StringBuilder_141935cf0* builder, const char* text);
StringBuilder_141935cf0* FUN_14174d100(StringBuilder_141935cf0* builder, uint32_t value);

extern char DAT_142c4c164[];
extern char DAT_142c4c124[];
extern char DAT_142c4be78[];
extern char DAT_142c9c16c[];
extern char DAT_142db9554[];
extern char DAT_142db9558[];

struct TypeNode_141935cf0 {
    int32_t type;                          
    uint32_t unk04;                        
    TypeNode_141935cf0* next;              
    uint32_t value;                        
};

const char* FUN_141935b80(TypeNode_141935cf0* node);

void FUN_141935cf0(TypeNode_141935cf0* node, StringBuilder_141935cf0* builder)
{
    if (!node)
        return;

    do {
        switch (node->type) {
        case 0:
            FUN_14174d030(builder, DAT_142c4c164);
            break;
        case 1:
            FUN_14174d030(builder, "void");
            break;
        case 2:
            FUN_14174d030(builder, "byte");
            break;
        case 3:
            FUN_14174d030(builder, "real");
            break;
        case 4:
            FUN_14174d030(builder, DAT_142c4c124);
            break;
        case 5:
            FUN_14174d030(builder, "cstring");
            break;
        case 6: {
            const char* name = FUN_141935b80(node);
            if (name) {
                name = FUN_141935b80(node);
                FUN_14174d030(FUN_14174d030(builder, "class "), name);
            } else {
                FUN_14174d030(builder, "homogeneous/variant class");
            }
            break;
        }
        case 7:
            FUN_14174d030(builder, DAT_142c4be78);
            break;
        case 8:
            FUN_14174d030(builder, DAT_142c9c16c);
            break;
        case 9:
            FUN_14174d030(FUN_14174d100(FUN_14174d030(builder, DAT_142db9554), node->value), DAT_142db9558);
            break;
        }
        node = node->next;
    } while (node);
}
}   // namespace f4m_141935cf0

// @f4 0x141935e60
namespace f4m_141935e60 {
struct EntryArray_14193c860;

struct PtrArray_141935e60 {
    void** data;        
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct ListNode_141935e60 {
    uint64_t unk00;     
    ListNode_141935e60* next;  
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*, EntryArray_14193c860*, uint32_t);

void FUN_141935e60(ListNode_141935e60* node, PtrArray_141935e60* array)
{
    array->unk08 = 0;
    while (node != 0) {
        if (array->unk08 == (array->unk0c & 0x3fffffff))
            FUN_1414d7200(reinterpret_cast<uint32_t*>(&DAT_14382a4d0), reinterpret_cast<EntryArray_14193c860*>(array), 8);

        array->data[(int64_t)(int32_t)array->unk08] = node;
        array->unk08++;
        node = node->next;
    }
}
}   // namespace f4m_141935e60

// @f4 0x141935ed0
namespace f4m_141935ed0 {
struct ChainNode_141935ed0 {
    uint32_t unk00;                      
    uint32_t unk04;                      
    ChainNode_141935ed0* next;           
    uint32_t unk10;                      
};

uint32_t FUN_141935ed0(ChainNode_141935ed0* node)
{
    uint32_t hash = 0;
    do
    {
        hash = _rotl(hash, 1);
        uint32_t kind = node->unk00;
        hash ^= kind * 0x9e3779b1u;
        switch (kind)
        {
        case 6:
            hash ^= (uint32_t)(uintptr_t)node;
            break;
        case 9:
            hash ^= node->unk10;
            break;
        }
        node = node->next;
    } while (node != 0);
    return hash;
}
}   // namespace f4m_141935ed0

// @f4 0x141935f20
namespace f4m_141935f20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* FUN_141935f20(Object* apArg1, Object3* apArg2, Object2* apArg3)
{
    if (apArg1->m0 == apArg3->m0 && (void*)apArg1->m8 == (void*)apArg3->m8)
    {
        if (apArg1->m0 != 6)
        {
            if (apArg1->m0 != 9)
            {
                apArg2->m0 = 1;
                return apArg2;
            }
            apArg2->m0 = (apArg1->m10 == apArg3->m10);
            return apArg2;
        }
        apArg2->m0 = ((void*)(*(void**)&apArg1->m10) == (void*)(*(void**)&apArg3->m10));
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141935f20

// @f4 0x141935f80
namespace f4m_141935f80 {
// hkTypeManager::Type::_isEqual
// src: PC_PDB_2019 0x141935f80

class hkTypeManager {
public:
    enum SubType {
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type {
        SubType m_subType;  // 00
        Type* m_parent;     // 08

    protected:
        static hkBool __cdecl _isEqual(const Type* a, const Type* b);
    };
};

int FUN_141935b60(const hkTypeManager::Type* type);
const char* FUN_141935b80(const hkTypeManager::Type* type);

hkBool hkTypeManager::Type::_isEqual(const Type* a, const Type* b)
{
    while (a && b) {
        if (a->m_subType != b->m_subType) {
            return false;
        }
        switch (a->m_subType) {
        case SUB_TYPE_CLASS: {
            const char* nameA = FUN_141935b80(a);
            const char* nameB = FUN_141935b80(b);
            if (nameA == 0 || nameB == 0) {
                return true;
            }
            if (hkString::strCmp(nameA, nameB) != 0) {
                return false;
            }
            break;
        }
        case SUB_TYPE_TUPLE: {
            if (FUN_141935b60(a) != FUN_141935b60(b)) {
                return false;
            }
            break;
        }
        default:
            break;
        }
        a = a->m_parent;
        b = b->m_parent;
    }
    return a == 0 && b == 0;
}
}   // namespace f4m_141935f80
