// src/f4staging/f4blk_141940000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141941000
namespace f4m_141941000 {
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

void FUN_141941000(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141941000

// @f4 0x141941060
namespace f4m_141941060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141940b80(void* self);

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

hkObj* target_141941060(hkObj* self, uint32_t flags) {
    FUN_141940b80(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141941060

// @f4 0x1419410d0
namespace f4m_1419410d0 {
void FUN_1419410d0()
{
}
}   // namespace f4m_1419410d0

// @f4 0x1419410e0
namespace f4m_1419410e0 {
extern unsigned char DAT_145b07e10[];

void* FUN_1419410e0()
{
    return DAT_145b07e10;
}
}   // namespace f4m_1419410e0

// @f4 0x1419410f0
namespace f4m_1419410f0 {
void FUN_1419410f0()
{
}
}   // namespace f4m_1419410f0

// @f4 0x141941100
namespace f4m_141941100 {
// src: PC_PDB_2019 0x141941100
class hkBool
{
public:
    char m_bool;
};

extern void* DAT_142dd8640; // hkIArchive vtable (unnamed in the symbol map)

// hkBaseObject's vtable pointer is written by hand because the game's vtable has no symbol.
class hkReferencedObject
{
public:
    hkReferencedObject(void** vtable) : m_countAndSize(0xFFFF0001) { vtbl = vtable; }
    void** vtbl;
    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                long old = m_countAndSize;
                long updated = ((old + 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
        }
    }
    union
    {
        mutable volatile long m_countAndSize; // 0x08
        struct
        {
            unsigned short m_referenceCount;  // 0x08
            unsigned short m_memSizeAndFlags; // 0x0A
        };
    };
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    T* m_pntr;
};

class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(hkStreamReader* sb, hkBool bs);
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

hkIArchive::hkIArchive(hkStreamReader* sb, hkBool bs) : hkReferencedObject(&DAT_142dd8640), m_streamReader(sb), m_byteSwap(bs)
{
}
}   // namespace f4m_141941100

// @f4 0x141941200
namespace f4m_141941200 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int DAT_145b02960;
extern unsigned char DAT_142dd8640[];
void* FUN_1419357e0(void*, void*, int, int);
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

Object* FUN_141941200(Object* apArg1, void* apArg2, int apArg3, unsigned char apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dd8640;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = apArg4;
    Object2* result = (Object2*)TlsGetValue(DAT_145b02960);
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_1419357e0(result2, apArg2, apArg3, 0 + 2);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_141941200

// @f4 0x141941360
namespace f4m_141941360 {
class hkStreamReader;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

class hkIArchive : public hkReferencedObject {
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
    void readArrayFloat32(double* buf, int nelem);

    hkStreamReader* m_streamReader;
    char m_byteSwap;
};

// src: PC_PDB_2019 0x141941360
void hkIArchive::readArrayFloat32(double* buf, int nelem)
{
    for (int i = 0; i < nelem; ++i) {
        float f;
        readArrayGeneric(&f, sizeof(float), 1);
        buf[i] = f;
    }
}
}   // namespace f4m_141941360

// @f4 0x1419413e0
namespace f4m_1419413e0 {
// src: PC_PDB_2019 0x1419413e0

class hkStreamReader {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(void* buf, int nbytes);
};

class hkIArchive {
public:
    void readArrayGeneric(void* array, int elemSize, int numElem);

    uint8_t m_unk00[0x10];
    hkStreamReader* m_streamReader;
    uint8_t m_byteSwap;
};

static inline void swapBytes(uint8_t& a, uint8_t& b) {
    uint8_t tmp = a;
    a = b;
    b = tmp;
}

void hkIArchive::readArrayGeneric(void* array, int elemSize, int numElem) {
    m_streamReader->read(array, elemSize * numElem);
    if (m_byteSwap) {
        switch (elemSize) {
        case 2: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 2) {
                swapBytes(p[0], p[1]);
            }
            break;
        }
        case 4: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 4) {
                swapBytes(p[0], p[3]);
                swapBytes(p[1], p[2]);
            }
            break;
        }
        case 8: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 8) {
                swapBytes(p[0], p[7]);
                swapBytes(p[1], p[6]);
                swapBytes(p[2], p[5]);
                swapBytes(p[3], p[4]);
            }
            break;
        }
        }
    }
}
}   // namespace f4m_1419413e0

// @f4 0x141941500
namespace f4m_141941500 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_141941500(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_141941500

// @f4 0x141941520
namespace f4m_141941520 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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


void* FUN_141941520(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->vf4(&tmp)->m0 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141941520

// @f4 0x141941560
namespace f4m_141941560 {
// FUN_141941560: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_141941560(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141941560

// @f4 0x141941570
namespace f4m_141941570 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkStreamReader : public hkReferencedObject
{
};

class hkIArchive : public hkReferencedObject
{
public:
    void setStreamReader(hkStreamReader* newBuf);


    hkRefPtr<hkStreamReader> m_streamReader;
};

// src: PC_PDB_2019 0x141941570
void hkIArchive::setStreamReader(hkStreamReader* newBuf)
{
    m_streamReader = newBuf;
}
}   // namespace f4m_141941570

// @f4 0x141941610
namespace f4m_141941610 {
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

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkIArchive : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141941610 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkIArchive::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace f4m_141941610

// @f4 0x141941660
namespace f4m_141941660 {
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

extern void FUN_1419412e0(hkReferencedObject* self);

void* FUN_141941660(hkReferencedObject* self, unsigned int flags)
{
    FUN_1419412e0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141941660

// @f4 0x1419416c0
namespace f4m_1419416c0 {
extern uint64_t FUN_1416549e0(uint64_t);

void FUN_1419416c0(int64_t *argument1,int64_t argument2)
{
  int value1;

  *argument1 = argument2;
  value1 = (int)FUN_1416549e0((uint64_t)(argument2));
  argument1[1] = (int64_t)value1 + *argument1;
  return;
}
}   // namespace f4m_1419416c0

// @f4 0x1419416f0
namespace f4m_1419416f0 {
struct CharRange_1419416f0 {
    char* begin;   
    char* end;     
};

void FUN_1416549c0(char* dest, const char* src, int length);
int FUN_141654a60(char* buffer, int base);

int FUN_1419416f0(CharRange_1419416f0* range)
{
    int length = (int)range->end - (int)range->begin;
    if (length > 0x14)
        return 0;

    char buffer[0x20];
    FUN_1416549c0(buffer, range->begin, length);
    buffer[range->end - range->begin] = 0;
    return FUN_141654a60(buffer, 10);
}
}   // namespace f4m_1419416f0

// @f4 0x1419417d0
namespace f4m_1419417d0 {
struct StringRange_1419417d0
{
    const uint8_t* begin;                    
    const uint8_t* end;                      
};

bool* FUN_1419417d0(StringRange_1419417d0* range, bool* result, const uint8_t* text)
{
    const uint8_t* current = range->begin;
    const uint8_t* last = range->end;
    while (current < last)
    {
        uint8_t c = *text;
        if (c == 0)
            break;
        if (*current != c)
        {
            *result = false;
            return result;
        }
        ++current;
        ++text;
    }
    bool equal = (current == last && *text == 0);
    *result = equal;
    return result;
}
}   // namespace f4m_1419417d0

// @f4 0x141941820
namespace f4m_141941820 {
struct hkSubString
{
    hkBool operator==(const hkSubString& rhs) const;
    int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 0x141941820
hkBool hkSubString::operator==(const hkSubString& rhs) const
{
    if (m_start == rhs.m_start)
        return hkBool(m_end == rhs.m_end);
    const int len = length();
    if (len != rhs.length())
        return hkBool(false);
    const char* a = m_start;
    const char* b = rhs.m_start;
    for (int i = 0; i < len; ++i)
    {
        if (a[i] != b[i])
            return hkBool(false);
    }
    return hkBool(true);
}
}   // namespace f4m_141941820

// @f4 0x141941890
namespace f4m_141941890 {
extern void FUN_14174d6f0(uint64_t, uint64_t, uint32_t);

uint64_t FUN_141941890(uint64_t argument1,int *argument2)
{
  FUN_14174d6f0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)argument2), (uint32_t)(argument2[2] - *argument2));
  return argument1;
}
}   // namespace f4m_141941890

// @f4 0x1419419e0
namespace f4m_1419419e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de0828[];
extern unsigned char DAT_14382a4d0[];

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

void* FUN_1419419e0(Object* apArg1)
{
    apArg1->m0 = DAT_142de0828;
    HkRemoveReference(apArg1->m30);
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, value & 0x3fffffff);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419419e0

// @f4 0x141941a90
namespace f4m_141941a90 {
uint32_t FUN_1416549e0(void* arg);

void FUN_141941b60(void* self, void* data, void* context, uint32_t value);

void* FUN_141941a90(void* self, void* data, void* context)
{
    uint32_t value = FUN_1416549e0(context);
    FUN_141941b60(self, data, context, value);
    return data;
}
}   // namespace f4m_141941a90

// @f4 0x141941ae0
namespace f4m_141941ae0 {
class hkStreamReader;

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		hkBool matchAndConsume(const char* text);
		hkBool match(const char* text, int len);
		inline void advance(int numChars = 1);
		__forceinline int getPostSize() const { return int(m_buffer.end() - m_pos); }

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
void hkParserBuffer::advance(int numChars)
{
	int postSize = getPostSize();
	if (numChars <= postSize)
	{
		m_pos += numChars;
	}
}

// src: PC_PDB_2019 0x141941ae0
hkBool hkParserBuffer::matchAndConsume(const char* text)
{
	int len = hkString::strLen(text);
	if (match(text, len))
	{
		advance(len);
		return true;
	}
	return false;
}
}   // namespace f4m_141941ae0

// @f4 0x141941b60
namespace f4m_141941b60 {
class hkStreamReader;

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		hkBool match(const char* text, int len);
		__forceinline int getPostSize() const { return int(m_buffer.end() - m_pos); }
		inline int requirePostSize(int size);
		int read(int size);

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
inline int hkParserBuffer::requirePostSize(int size)
{
	int postSize = getPostSize();
	if (size <= postSize)
	{
		return postSize;
	}
	else
	{
		read(size - postSize);
		return getPostSize();
	}
}

// src: PC_PDB_2019 0x141941b60
hkBool hkParserBuffer::match(const char* text, int len)
{
	if (requirePostSize(len) < len)
	{
		return false;
	}
	return hkString::strNcmp(m_pos, text, len) == 0;
}
}   // namespace f4m_141941b60

// @f4 0x141941c00
namespace f4m_141941c00 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator singleton

struct hkResult {
    hkResult(int e = 0) : m_enum(e) {}
    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int numElem, int elemSize);
};

class hkStreamReader {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int read(void* buf, int nbytes);
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int c = getCapacity() * 2;
            return hkArrayUtil::_reserve(DAT_14382a4d0, this, n < c ? c : n, sizeof(T));
        }
        return hkResult(0);
    }
    T* expandBy(int n)
    {
        int oldsize = m_size;
        reserve(m_size + n);
        m_size += n;
        return m_data + oldsize;
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    int memSizeAndRefs;
    int pad;
};

class hkParserBuffer : public hkReferencedObject {
public:
    int read(int size);

    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

// src: PC_PDB_2019 0x141941c00
int hkParserBuffer::read(int size)
{
    char* oldData = m_buffer.m_data;
    int bufferSize = m_buffer.m_size;
    if (size < 256)
        size = 256;
    char* dst = m_buffer.expandBy(size + 1);
    int nRead = m_reader->read(dst, size);
    m_buffer.m_data[bufferSize + nRead] = 0;
    m_buffer.m_size = bufferSize + nRead;
    if (m_buffer.m_data != oldData)
        m_pos += m_buffer.m_data - oldData;
    return m_buffer.m_size - bufferSize;
}
}   // namespace f4m_141941c00

// @f4 0x141941cd0
namespace f4m_141941cd0 {
struct BufferState_141941cd0 {
    uint8_t unk00[0x14];      
    int32_t offset;            
    uint8_t* end;              
    uint8_t* base;             
    uint8_t unk28[0x10];      
    uint32_t lineCount;        
    uint32_t linePos;          
};

void FUN_141941cd0(BufferState_141941cd0* state)
{
    uint8_t* end = state->end;
    for (uint8_t* current = state->base + state->offset; current < end; ++current)
    {
        uint8_t c = *current;
        if (c == '\r' || c == '\n')
        {
            ++state->lineCount;
            state->linePos = 0;
        }
    }
    state->offset = static_cast<int32_t>(state->end - state->base);
}
}   // namespace f4m_141941cd0

// @f4 0x141941d10
namespace f4m_141941d10 {
extern void FUN_1416550b0(uint64_t, uint64_t, uint32_t);

void FUN_141941d10(int64_t argument1)
{
  int value1;

  value1 = *(int *)(argument1 + 0x14);
  *(int *)(argument1 + 0x10) = value1;
  if (0x400 < value1) {
    FUN_1416550b0((uint64_t)(*(int64_t *)(argument1 + 0x20)), (uint64_t)(*(int64_t *)(argument1 + 0x20) + (int64_t)value1), (uint32_t)(*(int *)(argument1 + 0x28) - value1));
    value1 = *(int *)(argument1 + 0x28) - *(int *)(argument1 + 0x10);
    *(int *)(argument1 + 0x28) = value1;
    *(uint8_t *)((int64_t)value1 + *(int64_t *)(argument1 + 0x20)) = 0;
    value1 = *(int *)(argument1 + 0x10);
    *(uint32_t *)(argument1 + 0x10) = 0;
    *(int64_t *)(argument1 + 0x18) = *(int64_t *)(argument1 + 0x18) - (int64_t)value1;
    *(int *)(argument1 + 0x14) = *(int *)(argument1 + 0x14) - value1;
  }
  return;
}
}   // namespace f4m_141941d10

// @f4 0x141941d70
namespace f4m_141941d70 {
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

void FUN_141941d70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141941d70

// @f4 0x141941dc0
namespace f4m_141941dc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419419e0(void* self);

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

hkObj* target_141941dc0(hkObj* self, uint32_t flags) {
    FUN_1419419e0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141941dc0

// @f4 0x141941e50
namespace f4m_141941e50 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141941e50
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template char* hkArray<char, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_141941e50

// @f4 0x141941ee0
namespace f4m_141941ee0 {
// src: PC_PDB_2019 0x141941ee0

class hkReferencedObject {
public:
    void* m_vtable;
    int m_referenceCount;
    int m_pad;
};

struct hkContainerHeapAllocator {
};

// The array's data pointer is read first: it holds the pointer at +0x28 and the size at +0x20.
template <class T, class Allocator>
class hkArray {
public:
    int availableFrom(char* pos) const { return m_size + (int)(m_data - pos); }

    int m_size;  // 20
    int m_capacityAndFlags;  // 24
    T* m_data;  // 28
};

class hkStreamReader;

class hkParserBuffer : public hkReferencedObject {
public:
    int requirePostSize(int size);

    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

// hkParserBuffer::read, the callee at 0x141941c00.
void FUN_141941c00(hkParserBuffer* buffer, int size);

int hkParserBuffer::requirePostSize(int size)
{
    int available = m_buffer.availableFrom(m_pos);
    if (size > available)
    {
        FUN_141941c00(this, size - available);
        available = m_buffer.availableFrom(m_pos);
    }
    return available;
}
}   // namespace f4m_141941ee0

// @f4 0x141941f10
namespace f4m_141941f10 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    int mb0; // +0xb0
};

int FUN_141942dc0(void*);

void FUN_141941f10(Object* apArg1)
{
    apArg1->mb0 = FUN_141942dc0(apArg1);
}
}   // namespace f4m_141941f10

// @f4 0x141941fd0
namespace f4m_141941fd0 {
class hkStreamReader;

// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:
		__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
		__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
		__forceinline hkSubString() : m_start(0), m_end(0) {}

		const char* m_start;
		const char* m_end;
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const;

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
__forceinline hkSubString hkParserBuffer::getLexeme(int startIndex, int endIndex) const
{
	const char* base = m_buffer.begin() + m_bufferStart;
	return hkSubString(base + startIndex, base + endIndex);
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const { return m_buffer.getLexeme(startIndex, endIndex); }

	protected:
		hkParserBuffer m_buffer;
		int m_state;
};

// Havok 2014.1 hkXmlStreamParser.h
class hkXmlStreamParser : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_ERROR,
			TOKEN_EOF,
		};

		hkSubString getBlockName() const;

	protected:
		struct SubString
		{
			int m_start;
			int m_end;
		};

		hkStringMap<int> m_attribMap;
		hkArray<const char*> m_keys;
		hkArray<char> m_keyStorage;
		hkXmlLexAnalyzer m_lex;
		hkArray<SubString> m_lexemes;
		Token m_token;
};

// src: PC_PDB_2019 0x141941fd0
hkSubString hkXmlStreamParser::getBlockName() const
{
	if (m_lexemes.getSize() > 0)
	{
		const SubString& sub = m_lexemes[0];
		return m_lex.getLexeme(sub.m_start, sub.m_end);
	}
	return hkSubString();
}
}   // namespace f4m_141941fd0
