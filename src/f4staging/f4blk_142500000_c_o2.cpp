// src/f4staging/f4blk_142500000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14250c060
namespace f4m_14250c060 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentPathFollowerStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_1425040b0(void* memory);  // MovementAgentPathFollowerStandard's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentPathFollowerStandard on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
    if (memory) {
        return FUN_1425040b0(memory);
    }
    return 0;
}
}   // namespace f4m_14250c060

// @f4 0x14250c0b0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14250c0b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_14250c0b0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14250c0b0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14250c0d0
namespace f4m_14250c0d0 {
// Does nothing (an empty override or callback).
void FUN_14250c0d0()
{
}
}   // namespace f4m_14250c0d0

// @f4 0x14250c0e0
namespace f4m_14250c0e0 {
// FUN_14250c0e0: entry a_index of the pointer array at +0x10, or null when a_index is not below the count at +0x20.
// src: reasoned (name unknown)
struct Object_14250c0e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void**   data;  // 10
    uint32_t capacity;  // 18
    uint32_t unk1C;  // 1C
    uint32_t count;  // 20

    void* FUN_14250c0e0(uint32_t a_index);
};

void* Object_14250c0e0::FUN_14250c0e0(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_14250c0e0

// @f4 0x14250c100
namespace f4m_14250c100 {
struct CheckEndReachedFunctorMapper;

// src: RTTI (slot 1 of the anonymous-namespace CheckEndReachedFunctorMapper's vtable); the function's name is not
// known. Returns the index of the key in the mapper's pointer table (+0x10, count at +0x20), or -1.
int FUN_14250c100(CheckEndReachedFunctorMapper* object, void* key)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    uint32_t count = *reinterpret_cast<const uint32_t*>(bytes + 0x20);
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i) {
        if ((*reinterpret_cast<void* const* const*>(bytes + 0x10))[i] == key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_14250c100

// @f4 0x14250c140
namespace f4m_14250c140 {
float FUN_14250c140(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x88);
}
}   // namespace f4m_14250c140

// @f4 0x14250c150
namespace f4m_14250c150 {
struct Object_14250c150
{
    bool FUN_14250c150() const;

    uint8_t unk00[0x30];
    void* value; // 0x30
};

// Compares the field with zero.
bool Object_14250c150::FUN_14250c150() const
{
    return value != NULL;
}
}   // namespace f4m_14250c150

// @f4 0x14250c160
namespace f4m_14250c160 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14250c160 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14250c160(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14250c160::FUN_14250c160(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14250c160

// @f4 0x14250c220
namespace f4m_14250c220 {
struct Stream_14250c220 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Hands each of the point's three 32-bit values to the stream's second virtual function in turn; answers true.
bool FUN_14250c220(Stream_14250c220* stream, uint32_t* point)
{
    stream->Transfer(point);
    stream->Transfer(point + 1);
    stream->Transfer(point + 2);
    return true;
}
}   // namespace f4m_14250c220

// @f4 0x14250c260
namespace f4m_14250c260 {
class IMovementQueryPathFollowing;

void FUN_14250c260(IMovementQueryPathFollowing*)
{
}
}   // namespace f4m_14250c260

// @f4 0x14250c270
namespace f4m_14250c270 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_142536d40(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14250c270 {
    volatile long refCount;
    uint8_t unk04[0x16c];
    uint8_t unk170[0x8];
};

extern "C" void FUN_14250c270(Cls_14250c270* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        FUN_141b41e60(self->unk170);
        FUN_142536d40(const_cast<long*>(&self->refCount) + 1);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_14250c270

// @f4 0x14250c2e0
namespace f4m_14250c2e0 {
struct FUN_140281900_Struct
{
    void** vtable;
};

typedef void (*FUN_140281900_VFunc)(void*, float);

extern "C" bool FUN_14250c2e0(FUN_140281900_Struct* self, float* values)
{
    FUN_140281900_VFunc fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}
}   // namespace f4m_14250c2e0

// @f4 0x14250c330
namespace f4m_14250c330 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFieldsCAnd0And28(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 12) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    return fields;
}
}   // namespace f4m_14250c330

// @f4 0x14250c350
namespace f4m_14250c350 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* manager, unsigned* state) throw();
void FUN_141b10fc0(void* base) throw();
void FUN_141b11250(void* allocator) throw();
void FUN_141b111f0(void* allocator) throw();

class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned) throw();
};

struct Bucket : BSTArrayHeapAllocator, BSTArrayBase
{
    void destroy() throw()
    {
        if (data)
        {
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

class BSNavmeshGrid
{
public:
    unsigned iGridSize;              // 0x00
    float fColumnSectionLen;         // 0x04
    float fRowSectionLen;            // 0x08
    NiPoint3 GridBoundsMin;          // 0x0c
    NiPoint3 GridBoundsMax;          // 0x18
    Bucket* GridData;                // 0x28

    void Clear();  // src: PC_PDB_2019 0x14250c350
};

void BSNavmeshGrid::Clear()
{
    Bucket* b = GridData;
    if (b)
    {
        void* block = (char*)b - 8;
        int n = *(int*)block;
        Bucket* slot = b + n;
        while (--n >= 0)
        {
            --slot;
            slot->destroy();
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(block, false);
        GridData = 0;
    }
    iGridSize = 0;
    *(unsigned*)&GridBoundsMin.x = 0x7f7fffff;
}
}   // namespace f4m_14250c350

// @f4 0x14250c510
namespace f4m_14250c510 {
void FUN_14250d510();

void FUN_14250c510(void)
{
    FUN_14250d510();
    return;
}
}   // namespace f4m_14250c510

// @f4 0x14250c520
namespace f4m_14250c520 {
void FUN_14250d130();

void FUN_14250c520(void)
{
    FUN_14250d130();
    return;
}
}   // namespace f4m_14250c520

// @f4 0x14250c8c0
namespace f4m_14250c8c0 {
// BSTArray<unsigned short, BSTArrayHeapAllocator> — layout from matched functions
class BSTArray_unsigned_short :
    public BSTArrayHeapAllocator,
    public BSTArrayBase
{
};

// src: PDB 1.10.155 (NiPoint3 = 3 floats, 12 bytes each)
class BSNavmeshGrid
{
public:
    unsigned int iGridSize;            // 00
    float fColumnSectionLen;           // 04
    float fRowSectionLen;              // 08
    char pad_0C[0x1C];                 // 0C
    BSTArray_unsigned_short* GridData; // 28
};

// BSNavmeshGrid::IsTriangleInGridCell  // src: PDB 1.10.155
bool FUN_14250c8c0(BSNavmeshGrid* self, unsigned short aiTriangle, unsigned int aiIndex)
{
    BSTArray_unsigned_short* pArray = &self->GridData[aiIndex];
    int iFound = -1;
    uint32_t iSize = pArray->size;
    uint32_t i = 0;
    if (iSize == 0)
        goto done;
    __int64 byteOffset = 0;
scan:
    if (iFound != -1)
        goto done;
    if (*((unsigned short*)((char*)pArray->data + byteOffset)) == aiTriangle)
        iFound = (int)i;
    ++i;
    byteOffset += 2;
    if (i < iSize)
        goto scan;
done:
    return iFound != -1;
}
}   // namespace f4m_14250c8c0

// @f4 0x14250c920
namespace f4m_14250c920 {
struct Vec3_14250c920
{
    float x, y, z;
    Vec3_14250c920(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct GridMap_14250c920
{
    float pad0;
    float scaleX;
    float scaleY;
    float offsetX;
    float offsetY;
    float height;

    Vec3_14250c920 FUN_14250c920(uint32_t x, uint32_t y) const;
};

Vec3_14250c920 GridMap_14250c920::FUN_14250c920(uint32_t x, uint32_t y) const
{
    return Vec3_14250c920((float)x * scaleX + offsetX, (float)y * scaleY + offsetY, height);
}
}   // namespace f4m_14250c920

// @f4 0x14250caf0
namespace f4m_14250caf0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void* vf1(float);
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(int) throw();
    virtual void vf5();
    virtual void* vf6(int) throw();
};

struct Object2
{
    uint32_t m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    uint8_t pad24[4];
    void FUN_14250caf0(Object* __restrict apArg2);
    void* __restrict m28;
};

void Object2::FUN_14250caf0(Object* apArg2)
{
    apArg2->vf4((&this->m0)[0]);
    apArg2->vf1((&this->m4)[0]);
    apArg2->vf1(this->m8);
    apArg2->vf1(((&this->mc)[0]));
    auto t2 = this->m10;
    apArg2->vf1(t2);
    apArg2->vf1((&this->m14)[0]);
    apArg2->vf1(this->m18);
    apArg2->vf1(this->m1c);
    apArg2->vf1(this->m20);
    if ((this->m0 * this->m0) != 0)
    {
        int32_t r14;
        r14 = 0;
        unsigned __int64 r15 = (unsigned int)(this->m0 * this->m0);
        void* rbp;
        do
        {
            rbp = (&this->m28)[0];
            uint32_t esi;
            esi = (*(int32_t*)(0x10u + ((uint8_t*)rbp) + r14));
            auto t1 = (uint8_t*)rbp;
            apArg2->vf4((*(int*)(t1 + r14 + 0x10)));
            if (esi)
            {
                unsigned __int64 rsi;
                uint64_t rbx = 0;
                rsi = (unsigned int)esi;
                do
                {
                    apArg2->vf6((*(uint16_t*)((uint8_t*)(*(void**)((uint8_t*)rbp + r14)) + rbx)));
                    rbx = rbx + 0x2;
                    rsi = rsi - 1;
                } while (0 != (rsi));
            }
            r14 = 0x18 + r14;
            r15 = r15 - 1u;
        } while (0 != (r15));
    }
}
}   // namespace f4m_14250caf0

// @f4 0x14250cfd0
namespace f4m_14250cfd0 {
struct HeapArray_14250cfd0 {
    uint64_t unk00;             
    uint16_t* elements;         
};

struct SortFunctor_14250cfd0 {
    bool operator()(const uint16_t& a, const uint16_t& b) const {
        if (a > b) return false;
        if (b > a) return true;
        return false;
    }
};

// src: PC_PDB_2019 0x14250cfd0
void FUN_14250cfd0(HeapArray_14250cfd0* arArray, uint32_t auiStart, uint32_t auiEnd, SortFunctor_14250cfd0 arFunctor)
{
    uint32_t root = auiStart;
    uint32_t index = auiStart;
    uint32_t child = index * 2 + 1;
    uint16_t rootValue = arArray->elements[root];
    while (child < auiEnd)
    {
        uint32_t rightChild = child + 1;
        if (rightChild < auiEnd && arFunctor(arArray->elements[child], arArray->elements[rightChild]))
            child = rightChild;
        if (!arFunctor(arArray->elements[child], rootValue))
        {
            arArray->elements[root] = arArray->elements[child];
            root = child;
            child = child * 2 + 1;
        }
        else
        {
            break;
        }
    }
    arArray->elements[root] = rootValue;
}
}   // namespace f4m_14250cfd0
