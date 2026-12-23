// src/f4staging/f4blk_141e10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141e18060
namespace f4m_141e18060 {
// src: RTTI (hclClothData : hkReferencedObject) and Havok's class shape: default constructor with an empty name and
// six empty arrays (hkArray default: no data, size 0, DONT_DEALLOCATE capacity flag).

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;   // 08
};

class hkStringPtr;
hkStringPtr* FUN_1414b0120(hkStringPtr* string) throw();   // hkStringPtr()

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    hkStringPtr() { FUN_1414b0120(this); }

    const char* m_stringAndFlag;
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: RTTI (hclClothData)
class hclClothData : public hkReferencedObject
{
public:
    hclClothData();
    virtual ~hclClothData();

    hkStringPtr m_name;                       // 10
    hkArray<void*> m_simClothDatas;           // 18
    hkArray<void*> m_bufferDefinitions;       // 28
    hkArray<void*> m_transformSetDefinitions; // 38
    hkArray<void*> m_operators;               // 48
    hkArray<void*> m_clothStateDatas;         // 58
    hkArray<void*> m_actions;                 // 68
};

hclClothData::hclClothData()
{
}
}   // namespace f4m_141e18060

// @f4 0x141e180f0
namespace f4m_141e180f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern unsigned DAT_145b02960;
extern void* DAT_142e86fe8[];extern void* DAT_142c4a7c0[];
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;
struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Ref {virtual void Delete(unsigned);virtual void v1();virtual void v2();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
inline void Reset(Ref*& p){if(p)p->Drop();p=0;}
struct Pool {virtual void v0();virtual void v1();virtual void Free(void*,unsigned);};struct TLS {void* fields[11];Pool* pool;};
inline void PoolFree(void* p,unsigned bytes){((TLS*)TlsGetValue(DAT_145b02960))->pool->Free(p,bytes);}
extern Heap DAT_14382a4c8;
struct RefArray {Ref** data;int count,capacity;void Clear(){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*8);data=0;capacity=0x80000000u;}};
struct Part{void* data;void FUN_1414b01c0();};
struct Object{void** vtable;void* p8;Part part;RefArray a,b,c,d,e,f;void FUN_141e180f0();};
void Object::FUN_141e180f0(){vtable=DAT_142e86fe8;
for(int i=0;i<a.count;++i)a.data[i]->Drop();
for(int i=0;i<d.count;++i)d.data[i]->Drop();
for(int i=0;i<e.count;++i)e.data[i]->Drop();
for(int i=0;i<f.count;++i)f.data[i]->Drop();
for(int i=0;i<b.count;++i)b.data[i]->Drop();
for(int i=0;i<c.count;++i)c.data[i]->Drop();
f.Clear();e.Clear();d.Clear();c.Clear();b.Clear();a.Clear();part.FUN_1414b01c0();vtable=DAT_142c4a7c0;}
}   // namespace f4m_141e180f0

// @f4 0x141e184d0
namespace f4m_141e184d0 {
extern "C" int FUN_141654880(void* a, uint64_t b);

struct Cls_141e184d0 {
    uint8_t unk00[0x28];
    void** unk28;
    int count;
};

struct Elem_141e184d0 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    int unk18;
    int unk1c;
};

extern "C" int FUN_141e184d0(Cls_141e184d0* self, void* rdx, int r8d, int r9d)
{
    int ebx = 0;
    if (self->count > 0) {
        int esi = 0;
        do {
            Elem_141e184d0* rdi = reinterpret_cast<Elem_141e184d0*>(self->unk28[esi]);
            uint64_t rdxv = rdi->unk10 & 0xfffffffffffffffeULL;
            if (FUN_141654880(rdx, rdxv) == 0 &&
                rdi->unk18 == r8d &&
                rdi->unk1c == r9d) {
                return ebx;
            }
            ++ebx;
            ++esi;
        } while (ebx < self->count);
    }
    return -1;
}
}   // namespace f4m_141e184d0

// @f4 0x141e18570
namespace f4m_141e18570 {
struct Entry_141e18570
{
    char pad[0x10];
    uint64_t tagged;       // 0x10
};

struct Owner_141e18570
{
    char pad[0x58];
    Entry_141e18570** entries;   // 0x58
    int count;                   // 0x60
};

int FUN_141654880(void* ctx, uint64_t value);

int FUN_141e18570(Owner_141e18570* self, void* ctx)
{
    for (int i = 0; i < self->count; ++i) {
        if (!FUN_141654880(ctx, self->entries[i]->tagged & ~1ull))
            return i;
    }
    return -1;
}
}   // namespace f4m_141e18570

// @f4 0x141e185f0
namespace f4m_141e185f0 {
// The 32-bit word at +0x08 holds a 16-bit reference count and a 16-bit flag
// word in its halves.  src: reasoned name
union CountWord
{
    volatile long m_iWord;
    struct
    {
        volatile int16_t m_sRefCount;
        int16_t          m_sFlags;
    } m_parts;
};

// The per-object counters.  src: reasoned name
struct RefObject
{
    uint8_t   m_auGap00[0x08];
    CountWord m_count;        // +0x08
};

// The append-only list at +0x68: data, element count and capacity with flags.
// src: reasoned name
struct ObjectList
{
    void**   m_pData;         // +0x00
    int32_t  m_iSize;         // +0x08
    uint32_t m_uiCapacity;    // +0x0c
};

// The owning object.  src: reasoned name
struct Owner
{
    uint8_t    m_auGap00[0x68];
    ObjectList m_list;        // +0x68
};

// The shared allocator the list grows through.  src: reasoned name
extern "C" char DAT_14382a4d0[];

extern "C" void FUN_1414d7200(void* pAllocator, void* pList, uint32_t uiItemSize);

// Adds one to the low 16 bits of *pCounter, keeping the word above it intact.
// src: reasoned name
static __forceinline void IncrementRef16(volatile long* pCounter)
{
    for (;;)
    {
        int32_t iOld = *pCounter;
        int32_t iNext = (iOld & ~0xffff) | ((iOld + 1) & 0xffff);
        if (_InterlockedCompareExchange(pCounter, iNext, iOld) == iOld)
            break;
    }
}

// Keeps a reference on the object and appends it to the owner's list.
// src: reasoned name
void FUN_141e185f0(Owner* self, RefObject* pObject)
{
    if (pObject->m_count.m_parts.m_sFlags != 0)
        IncrementRef16(&pObject->m_count.m_iWord);

    ObjectList* pList = &self->m_list;
    if (pList->m_iSize == (int32_t)(pList->m_uiCapacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, pList, 8);

    pList->m_pData[pList->m_iSize++] = pObject;
}
}   // namespace f4m_141e185f0

// @f4 0x141e18700
namespace f4m_141e18700 {
// The four 16-byte default rows copied into the record.  src: reasoned name
extern "C" __m128 DAT_143828620;
extern "C" __m128 DAT_143828630;
extern "C" __m128 DAT_143828640;
extern "C" __m128 DAT_143828650;

// One 16-byte row: two doubles (8-byte alignment, so the copies are unaligned stores).
// src: reasoned name
struct Row {
    double a;
    double b;
};

// A record with a state word, a flag byte, a count and four 16-byte rows.
// src: reasoned name
struct Record {
    uint32_t state;    // 0x00
    uint8_t flag;      // 0x04
    uint8_t pad005[3];
    uint32_t count;    // 0x08
    Row row0;          // 0x10
    Row row1;          // 0x20
    Row row2;          // 0x30
    Row row3;          // 0x40
};

// Initialises the record with its default rows.  src: reasoned name
Record* FUN_141e18700(Record* self)
{
    uint8_t& flag = self->flag;
    self->state = 0;
    flag = 1;
    self->count = 0;
    self->row0 = *(const Row*)&DAT_143828620;
    self->row1 = *(const Row*)&DAT_143828630;
    self->row2 = *(const Row*)&DAT_143828640;
    self->row3 = *(const Row*)&DAT_143828650;
    return self;
}
}   // namespace f4m_141e18700

// @f4 0x141e18750
namespace f4m_141e18750 {
extern int32_t DAT_145b02960;
extern "C" void* (*DAT_142c175d0)(unsigned long);

int64_t FUN_141ddc030(int64_t, int64_t, uint32_t, void*);
void FUN_141654140(float*, float*, float*);
void FUN_141ddab90(int64_t);

struct Router
{
    virtual int64_t vf0();
    virtual int64_t vf1(int size);
};

void FUN_141e18750(int64_t aThis, uint32_t* options)
{
    void* tls = DAT_142c175d0(DAT_145b02960);
    Router* router = *(Router**)((uint8_t*)tls + 0x58);
    int64_t block = router->vf1(0x60);
    int64_t inst = (block != 0) ? FUN_141ddc030(block, aThis, *(uint32_t*)options, (uint32_t*)((uint8_t*)options + 0x10)) : block;
    if (*(uint8_t*)((uint8_t*)options + 4) != 0)
    {
        int32_t i = 0;
        if (0 < *(int32_t*)((uint8_t*)aThis + 0x20))
        {
            int64_t off = 0;
            do
            {
                int64_t sim = *(int64_t*)(*(int64_t*)(inst + 0x20) + off);
                if (sim != 0)
                {
                    int j = 0;
                    int64_t sd = *(int64_t*)(*(int64_t*)(aThis + 0x18) + off);
                    int64_t table = *(int64_t*)(*(int64_t*)((uint8_t*)sd + 0xd8) + (int64_t)*(int32_t*)((uint8_t*)options + 8) * 8);
                    uint32_t n = *(uint32_t*)((uint8_t*)sd + 0x40);
                    if (n != 0)
                    {
                        do
                        {
                            int64_t o = (int64_t)j * 0x10;
                            FUN_141654140((float*)(*(int64_t*)(sim + 0x18) + o), (float*)((uint8_t*)options + 0x10), (float*)(*(int64_t*)(table + 0x18) + o));
                            FUN_141654140((float*)(*(int64_t*)(sim + 0x28) + o), (float*)((uint8_t*)options + 0x10), (float*)(*(int64_t*)(table + 0x18) + o));
                            j++;
                        } while ((uint32_t)j < n);
                    }
                    FUN_141ddab90(sim);
                }
                i++;
                off += 8;
            } while (i < *(int32_t*)((uint8_t*)aThis + 0x20));
        }
    }
}
}   // namespace f4m_141e18750

// @f4 0x141e189f0
namespace f4m_141e189f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141e189f0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e189f0

// @f4 0x141e18a80
namespace f4m_141e18a80 {
// hclBuffer::hclBuffer (src: RTTI vtable name stored). Clears the element descriptors and
// resets both transforms to identity.

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() { memSizeAndRefCount = 0xffff0001; }
    virtual ~hkReferencedObject();
    uint32_t memSizeAndRefCount;  // +0x08
};

struct Matrix4 {
    __m128 col0;
    __m128 col1;
    __m128 col2;
    __m128 col3;
};

class hclBuffer : public hkReferencedObject {
public:
    hclBuffer();
    virtual ~hclBuffer();

    void* positions;        // +0x10
    int32_t positionStride; // +0x18
    uint8_t positionType;   // +0x1c
    int32_t positionFlag;   // +0x20
    void* triangles;        // +0x28
    int32_t triangleCount;  // +0x30
    uint8_t triangleType;   // +0x34
    uint8_t triangleFlags;  // +0x35
    void* normals;          // +0x38
    int32_t normalStride;   // +0x40
    uint8_t normalType;     // +0x44
    int32_t normalFlag;     // +0x48
    void* tangents;         // +0x50
    int32_t tangentStride;  // +0x58
    uint8_t tangentType;    // +0x5c
    int32_t tangentFlag;    // +0x60
    void* bitangents;       // +0x68
    int32_t bitangentStride;// +0x70
    uint8_t bitangentType;  // +0x74
    int32_t bitangentFlag;  // +0x78
    Matrix4 transform0;     // +0x80
    Matrix4 transform1;     // +0xc0
};

hclBuffer::hclBuffer()
{
    positions = 0;
    positionStride = 0;
    positionType = 0;
    positionFlag = 0;
    triangles = 0;
    triangleCount = 0;
    triangleType = 0;
    triangleFlags = 0;
    normals = 0;
    normalStride = 0;
    normalType = 0;
    normalFlag = 0;
    tangents = 0;
    tangentStride = 0;
    tangentType = 0;
    tangentFlag = 0;
    bitangents = 0;
    bitangentStride = 0;
    bitangentType = 0;
    bitangentFlag = 0;
    transform0.col0 = DAT_143828620;
    transform0.col1 = DAT_143828630;
    transform0.col2 = DAT_143828640;
    transform0.col3 = DAT_143828650;
    transform1.col0 = DAT_143828620;
    transform1.col1 = DAT_143828630;
    transform1.col2 = DAT_143828640;
    transform1.col3 = DAT_143828650;
}
}   // namespace f4m_141e18a80

// @f4 0x141e18b50
namespace f4m_141e18b50 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void FUN_141e18b50(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141e18b50

// @f4 0x141e18b60
namespace f4m_141e18b60 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8AndC(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint16_t*>(fields + 12) = 0;
    return fields;
}
}   // namespace f4m_141e18b60

// @f4 0x141e18b70
namespace f4m_141e18b70 {
// A small state block cleared by its constructor: an object pointer, a count,
// a flag byte and a second count.  src: reasoned name
struct StateBlock {
    void* object;      // 0x00
    uint32_t count;    // 0x08
    uint8_t flag;      // 0x0C
    uint32_t limit;    // 0x10

    StateBlock();
};

StateBlock::StateBlock()
    : object(0), count(0), flag(0), limit(0)
{
}
}   // namespace f4m_141e18b70

// @f4 0x141e18b90
namespace f4m_141e18b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokObject;
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* BlockAlloc(int32_t size);
    virtual void BlockFree(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    HavokAllocator* temporary;
    HavokAllocator* heap;
    HavokAllocator* debug;
    HavokAllocator* solver;
    void* userData;
    uint64_t stackAllocatorState[6];
    HavokAllocator* objectAllocator;
};

struct HavokObject
{
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;

    HavokObject* FUN_141e18b90(uint32_t flags);
};

extern unsigned long DAT_145b02960;
void FUN_141e18b50(HavokObject* object);

HavokObject* HavokObject::FUN_141e18b90(uint32_t flags)
{
    FUN_141e18b50(this);
    if (flags & 1)
    {
        const uint16_t storedSize = allocationSize;
        int32_t size = 0x110;
        if (storedSize != 0xffff)
            size = storedSize;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->objectAllocator->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141e18b90

// @f4 0x141e18bf0
namespace f4m_141e18bf0 {
// A four-byte result returned through memory.
struct Result_141e18bf0
{
    Result_141e18bf0(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_141e18bf0
{
    Result_141e18bf0 FUN_141e18bf0();
};

// Always returns 0.
Result_141e18bf0 Object_141e18bf0::FUN_141e18bf0()
{
    return Result_141e18bf0(0);
}
}   // namespace f4m_141e18bf0

// @f4 0x141e18c00
namespace f4m_141e18c00 {
// A four-byte result returned through memory.
struct Result_141e18c00
{
    Result_141e18c00(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_141e18c00
{
    Result_141e18c00 FUN_141e18c00();
};

// Always returns 0.
Result_141e18c00 Object_141e18c00::FUN_141e18c00()
{
    return Result_141e18c00(0);
}
}   // namespace f4m_141e18c00

// @f4 0x141e18c10
namespace f4m_141e18c10 {
// FUN_141e18c10: walks the buffer definitions of a cloth setup and creates a runtime
// buffer for each one by its type; unknown types report an error.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;
extern "C" const char DAT_142e9acc0[];
extern "C" const char DAT_142e9ae50[];

class RefObject {
public:
    virtual ~RefObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();
    union {
        uint32_t sizeAndCount;  // +0x08
        struct {
            uint16_t refCount;  // +0x08
            uint16_t memSize;   // +0x0a
        };
    };
};

struct ResultFlag {
    char value;
    ResultFlag() {}
};

class BufferDef {
public:
    virtual ~BufferDef();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual ResultFlag Accept(RefObject* buffer);  // +0x28
    uint64_t unk08;
    uint64_t unk10;
    int32_t type;    // +0x18
    int32_t index;   // +0x1c
};

struct BufferDefList {
    uint8_t unk00[0x28];
    BufferDef** defs;  // +0x28
    int32_t count;     // +0x30
};

struct SourceArray {
    void** items;
    int32_t size;
    int32_t capacityAndFlags;
    void* operator[](int i) const { return items[i]; }
};

struct ClothData {
    uint64_t unk00;
    uint64_t unk08;
    BufferDefList* setup;  // +0x10
    uint64_t unk18;
    SourceArray sources;   // +0x20
};

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

class BufferInstantiator {
public:
    virtual ~BufferInstantiator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual RefObject* FindBufferA(BufferDef* def);              // +0x20
    virtual RefObject* FindBufferB(BufferDef* def);              // +0x28
    virtual void SetBufferA(int i, RefObject* buffer);           // +0x30
    virtual void SetBufferB(int i, RefObject* buffer);           // +0x38
    virtual void Begin();                                        // +0x40
    virtual void End();                                          // +0x48
    virtual void Rejected(int i);                                // +0x50
    virtual void Missing(int i);                                 // +0x58

    uint64_t unk08;
    ClothData** data;   // +0x10
    int32_t* result;    // +0x18
};

RefObject* FUN_141dda810(void* src);
RefObject* FUN_141dda970(void* src);
void FUN_141e19750(BufferInstantiator* self, int i, RefObject* buffer);
void FUN_141e196f0(BufferInstantiator* self, int i, RefObject* buffer);
void FUN_141e19910(BufferInstantiator* self, int i, RefObject* buffer);
RefObject* FUN_141fadd10(void* mem, BufferDef* def);
RefObject* FUN_141fadfa0(void* mem, BufferDef* def);
RefObject* FUN_141fae280(void* mem, BufferDef* def);
void FUN_1400273b0(RefObject* obj);
void FUN_1416de070(void* stream, char* buf, int size);
void FUN_14174d030(void* stream, const char* text);
int FUN_1416ddfb0(int id, const char* msg, const char* file, int line);
void FUN_1416de130(void* stream);

static inline void RemoveRef(RefObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->sizeAndCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->sizeAndCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThis();
    }
}

static inline void* AllocBlock(int size)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(DAT_145b02960);
    return tm->allocator->BlockAlloc(size);
}

void FUN_141e18c10(BufferInstantiator* self)
{
    self->Begin();
    ClothData* data = *self->data;
    BufferDefList* setup = data->setup;
    *self->result = 0;
    for (int i = 0; i < setup->count; ++i) {
        BufferDef* def = setup->defs[i];
        RefObject* buffer;
        switch (def->type) {
        case 1:
            buffer = FUN_141dda810(data->sources[def->index]);
            if (def->Accept(buffer).value) {
                FUN_141e19750(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 2:
            buffer = FUN_141dda970(data->sources[def->index]);
            if (def->Accept(buffer).value) {
                FUN_141e19750(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 4:
            buffer = self->FindBufferA(def);
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                self->SetBufferA(i, buffer);
            } else {
                self->Rejected(i);
                FUN_1400273b0(buffer);
            }
            break;
        case 5:
            buffer = self->FindBufferB(def);
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                self->SetBufferB(i, buffer);
            } else {
                self->Rejected(i);
                FUN_1400273b0(buffer);
            }
            break;
        case 6: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? FUN_141fadd10(mem, def) : 0;
            if (def->Accept(buffer).value) {
                FUN_141e196f0(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        }
        case 7: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? FUN_141fadfa0(mem, def) : 0;
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                FUN_141e19910(self, i, buffer);
            } else {
                self->Rejected(i);
                FUN_1400273b0(buffer);
            }
            break;
        }
        case 8: {
            void* mem = AllocBlock(0x110);
            buffer = mem ? FUN_141fae280(mem, def) : 0;
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                FUN_141e19910(self, i, buffer);
            } else {
                self->Rejected(i);
                FUN_1400273b0(buffer);
            }
            break;
        }
        default: {
            char buf[0x200];
            uint64_t stream[3];
            FUN_1416de070(stream, buf, 0x200);
            FUN_14174d030(stream, DAT_142e9ae50);
            FUN_1416ddfb0(0xabba38ad, buf, DAT_142e9acc0, 0x156);
            FUN_1416de130(stream);
            *self->result = 1;
            break;
        }
        }
    }
    self->End();
}
}   // namespace f4m_141e18c10
