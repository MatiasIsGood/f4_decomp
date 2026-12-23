// src/f4staging/f4blk_141a60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141a68070
namespace f4m_141a68070 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArrayVector2f_141a68070;
};

struct hkVector2f_141a68070 { float x, y; };

struct hkLocalArrayVector2f_141a68070
{
    hkLocalArrayVector2f_141a68070(int capacity);

    hkVector2f_141a68070* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    hkVector2f_141a68070* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x141a68070
hkLocalArrayVector2f_141a68070::hkLocalArrayVector2f_141a68070(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = (capacity * (int)sizeof(hkVector2f_141a68070) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (hkVector2f_141a68070*)memory;
    m_localMemory = (hkVector2f_141a68070*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_141a68070

// @f4 0x141a68120
namespace f4m_141a68120 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a68120)

struct hkMemoryAllocator_141a68120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a68120 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a68120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a68120*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a68120<Elem_141a68120>;
}   // namespace f4m_141a68120

// @f4 0x141a68190
namespace f4m_141a68190 {
template <typename T> class hkLocalArray;

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <typename T> friend class hkLocalArray;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

class hkVector2f
{
public:
    float x, y;
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

extern uint32_t DAT_145b02960;
extern hkMemoryAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// src: PC_PDB_2019 0x141a68190
template <>
hkLocalArray<hkVector2f>::~hkLocalArray()
{
    hkVector2f* local = m_localMemory;
    if (local == m_data)
        m_size = 0;
    int bytes = (m_initialCapacity * (int)sizeof(hkVector2f) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        allocator->slowBlockFree(local, aligned);
    else
        allocator->current = (char*)local;
    int flags = m_capacityAndFlags;
    m_size = 0;
    if (flags >= 0)
    {
        hkMemoryAllocator& container = DAT_14382a4d0;
        container.bufFree(m_data, (flags & 0x3fffffff) * (int)sizeof(hkVector2f));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a68190

// @f4 0x141a68250
namespace f4m_141a68250 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141a68250(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141a68250

// @f4 0x141a682a0
namespace f4m_141a682a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141a682a0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a682a0

// @f4 0x141a68320
namespace f4m_141a68320 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a68320)

struct hkMemoryAllocator_141a68320 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a68320 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a68320 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a68320*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a68320<Elem_141a68320>;
}   // namespace f4m_141a68320

// @f4 0x141a68bf0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141a68bf0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatTwo DAT_142db9e90
extern const __declspec(align(16)) int DAT_142db9ea0[4];
extern const __declspec(align(16)) int DAT_142db9eb0[4];
extern const __declspec(align(16)) int DAT_142db9e90[4];

typedef struct
{
private:
    // src: PC_PDB_2019 0x141a68bf0
    static float projectVertexToLine(
        hkVector4f const& lineStart,
        hkVector4f const& lineEnd,
        hkVector4f const& point);
} hkbParametricMotionTriangulator;

float hkbParametricMotionTriangulator::projectVertexToLine(
    hkVector4f const& lineStart,
    hkVector4f const& lineEnd,
    hkVector4f const& point)
{
    hkVector4f d; d.setSub(lineEnd, lineStart);
    hkSimdFloat32 lineLength = d.length<3>();
    hkVector4f unitDir; unitDir.setMul(d, d.lengthInverse<3>());
    hkVector4f pvec; pvec.setSub(point, lineStart);
    hkSimdFloat32 proj = unitDir.dot<3>(pvec);
    return proj * lineLength.reciprocal();
}
}   // namespace f4m_141a68bf0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141a68d70
namespace f4m_141a68d70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_141a68d70(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
}
}   // namespace f4m_141a68d70

// @f4 0x141a68da0
namespace f4m_141a68da0 {
void FUN_1419aed50();

void FUN_141a68da0(void)
{
    FUN_1419aed50();
    return;
}
}   // namespace f4m_141a68da0

// @f4 0x141a68db0
namespace f4m_141a68db0 {
// src: PC_PDB_2019 0x141a68db0  hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase<hkaAnnotationTrack::Annotation>(hkFinishLoadedObjectFlag f)
struct FUN_141a68db0
{
    FUN_141a68db0();
};

FUN_141a68db0::FUN_141a68db0()
{
}
}   // namespace f4m_141a68db0

// @f4 0x141a68dc0
namespace f4m_141a68dc0 {
// src: PC_PDB_2019 0x141a68dc0  hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase<hkaAnnotationTrack::Annotation>(hkFinishLoadedObjectFlag f)
struct FUN_141a68dc0
{
    FUN_141a68dc0();
};

FUN_141a68dc0::FUN_141a68dc0()
{
}
}   // namespace f4m_141a68dc0

// @f4 0x141a68dd0
namespace f4m_141a68dd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01b0(void*);

void* FUN_141a68dd0(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a68dd0

// @f4 0x141a68df0
namespace f4m_141a68df0 {
void FUN_1414b01b0(void*);

void* FUN_141a68df0(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141a68df0

// @f4 0x141a68e60
namespace f4m_141a68e60 {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int finishing) : m_finishing(finishing) {}
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag f) throw();
    const char* m_stringAndFlag;
};

namespace hkxMesh {

class UserChannelInfo
{
public:
    UserChannelInfo(hkFinishLoadedObjectFlag f) throw() : m_name(f), m_className(f) {}
    virtual ~UserChannelInfo();

    uint64_t pad08[3];
    hkStringPtr m_name;         // 0x20
    hkStringPtr m_className;    // 0x28
};

}

// src: PC_PDB_2019 0x141a68e60
extern "C" void finishLoadedObjecthkxMeshUserChannelInfo(void* p, int finishing)
{
    if (p)
        new (p) hkxMesh::UserChannelInfo(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141a68e60

// @f4 0x141a68eb0
namespace f4m_141a68eb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a68eb0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a68eb0

// @f4 0x141a68ec0
namespace f4m_141a68ec0 {
// addr: 0x141a68ec0
// src: reasoned

extern void* DAT_142dff250;
extern void FUN_1414b01b0(void* object, uint32_t flags);

struct UserChannelInfo_141a68ec0
{
    void* vtable;
    uint8_t pad[0x18];
    uint8_t s1[8];
    uint8_t s2[8];
};

void* FUN_141a68ec0()
{
    UserChannelInfo_141a68ec0 info;
    info.vtable = &DAT_142dff250;
    FUN_1414b01b0(&info.s1, 0);
    FUN_1414b01b0(&info.s2, 0);
    return info.vtable;
}
}   // namespace f4m_141a68ec0

// @f4 0x141a68f00
namespace f4m_141a68f00 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141a88040(void* apThis);

void FUN_141a68f00(void* apThis)
{
	if (apThis)
		FUN_141a88040(apThis);
}
}   // namespace f4m_141a68f00

// @f4 0x141a68f20
namespace f4m_141a68f20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a68f20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a68f20

// @f4 0x141a68f30
namespace f4m_141a68f30 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };

struct hkxMesh
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    hkxMesh(hkFinishLoadedObjectFlag);
};

void* FUN_141a68f30()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkxMesh obj(flag);
    return obj.vtable;
}
}   // namespace f4m_141a68f30

// @f4 0x141a68ff0
namespace f4m_141a68ff0 {
void FUN_141a692b0(void* entry);

struct Entry_141a68ff0 {
    char unk00[0x18];
};

struct Table_141a68ff0 {
    Entry_141a68ff0 entries[1];
};

void FUN_141a68ff0(Table_141a68ff0* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_141a692b0(&table->entries[index]);
    }
}
}   // namespace f4m_141a68ff0
