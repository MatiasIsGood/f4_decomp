// src/f4staging/f4blk_141bd0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141bd3000
namespace f4m_141bd3000 {
struct Object2;

struct NiParticlesData {
    void* vtable;
    uint64_t refCount;
    bool m_bIsOldRotatingParticlesObject;
    uint8_t pad11[0x1];
    uint16_t m_usVertices;
    int16_t m_usActive;
    uint8_t pad16[0xa];
    float boundX;
    float boundY;
    float boundZ;
    float boundRadius;
    void* m_pkRotations;
    void* pPositions;
    void* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    void* m_pkRotationAxes;
    void* m_pkSubTextureOffsets;
    uint8_t* m_pucTextureIndices;
    uint32_t m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    uint16_t usFlags;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int8_t DAT_142e1a2f8[];
void* FUN_141b94ee0(Object2*) throw();
NiParticlesData* FUN_141bd3000(NiParticlesData* self)
{
    auto t3 = (Object2*)self;
    FUN_141b94ee0((t3));
    auto t2 = (void**)self;
    (t2)[0] = DAT_142e1a2f8;
    auto t1 = (int8_t*)self;
    *(int32_t*)(0x12 + (t1)) = 0;
    self->boundX = DAT_145c08da0;
    self->boundY = DAT_145c08da4;
    self->boundZ = DAT_145c08da8;
    (&self->boundRadius)[0] = 0.0f;
    self->m_pkRotations = 0;
    self->pPositions = 0;
    self->pColors = 0;
    self->m_pfRadii = 0;
    self->m_pfSizes = 0;
    self->m_pfRotationAngles = 0;
    self->m_pkRotationAxes = 0;
    self->m_pkSubTextureOffsets = 0;
    self->m_pucTextureIndices = 0;
    (&self->m_uiSubTextureOffsetCount)[0] = 0;
    self->fAspectRatio = 1.0f;
    self->usFlags = 0;
    self->m_bIsOldRotatingParticlesObject = false;
    self->fSpeedToAspectAspect2 = 1.0f;
    self->fSpeedToAspectSpeed1 = 1.0f;
    self->fSpeedToAspectSpeed2 = 1.0f;
    return self;
}
}   // namespace f4m_141bd3000

// @f4 0x141bd30b0
namespace f4m_141bd30b0 {
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* DAT_142e1a2f8;
extern "C" void* DAT_142c4cc38;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" volatile long DAT_145c08e70;

struct Cls_141bd30b0 {
    void* vtable;
    uint8_t unk08[0x28];
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

extern "C" void FUN_141bd30b0(Cls_141bd30b0* self)
{
    self->vtable = &DAT_142e1a2f8;
    FUN_141b3d920(self->unk38);
    FUN_141b3d920(self->unk40);
    FUN_141b3d920(self->unk48);
    FUN_141b3d920(self->unk50);
    FUN_141b3d920(self->unk58);

    void* p30 = self->unk30;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p30, false);

    void* p60 = self->unk60;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p60, false);

    if (self->unk70 != nullptr) {
        FUN_141b3d920(self->unk70);
    }
    if (self->unk68 != nullptr) {
        FUN_141b3d920(self->unk68);
    }

    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141bd30b0

// @f4 0x141bd31a0
namespace f4m_141bd31a0 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" uint8_t DAT_142c49db8[];

struct Cls_141bd31a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x20];
    uint8_t unk30[0x20];
};

struct FunctorHolder_141bd31a0 {
    void* vtbl;
    void* allocator;
};

extern "C" Cls_141bd31a0* FUN_141bd31a0(Cls_141bd31a0* self, uint32_t count, const uint32_t* src)
{
    self->unk00 = src[0];
    self->unk04 = src[1];
    self->unk08 = src[2];

    uint8_t* a = self->unk10;
    *reinterpret_cast<void**>(a) = nullptr;
    *reinterpret_cast<void**>(a + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(a + 0x10) = 0;
    FUN_141b10d00(a + 0x18);

    void* vtbl = DAT_142c49db8;
    FunctorHolder_141bd31a0 f1;
    f1.vtbl = vtbl;
    f1.allocator = a;
    FUN_141b10d50(a + 0x18, &f1, count, 2);

    uint8_t* b = self->unk30;
    *reinterpret_cast<void**>(b) = nullptr;
    *reinterpret_cast<void**>(b + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(b + 0x10) = 0;
    FUN_141b10d00(b + 0x18);

    f1.vtbl = vtbl;
    f1.allocator = b;
    FUN_141b10d50(b + 0x18, &f1, count, 4);

    return self;
}
}   // namespace f4m_141bd31a0

// @f4 0x141bd3270
namespace f4m_141bd3270 {
// Builds the render order for a particle system: the vertices are first given the
// identity order 0..auiActive-1, then a depth per vertex is produced by projecting
// the vertex position onto the sort direction, and the order is sorted by that depth
// so the list can be drawn back to front. Depth sorting only makes sense with more
// than one vertex, and sorting zero or one vertex would be wasted work.


class NiPoint3 {
public:
    // Dot product: the projection of this point onto another.
    float operator*(const NiPoint3& point) const {
        return x*point.x+y*point.y+z*point.z;
    }
    float x, y, z;
};
class UshortArrayScrap : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    void clear() { if (data) size=0; }
    unsigned short& operator[](unsigned int index) { return static_cast<unsigned short*>(data)[index]; }
};
class FloatArrayScrap : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    void clear() { if (data) size=0; }
    float& operator[](unsigned int index) { return static_cast<float*>(data)[index]; }
};
class NiParticlesData {
public:
    class SortData {
    public:
        NiPoint3 SortDir;              // direction the depths are measured along
        UshortArrayScrap usRenderOrderA;   // vertex indices, back to front
        FloatArrayScrap fDepthA;           // depth of each vertex
        void Sort(unsigned int auiActive, const NiPoint3* apVerts);
    protected:
        void QuickSort(int left, int right);
    };
};

// src: PC_PDB_2019 0x141bd3270
void NiParticlesData::SortData::Sort(unsigned int auiActive, const NiPoint3* apVerts) {
    // Start from the identity order, so a failed or skipped sort still draws every vertex.
    usRenderOrderA.clear();
    usRenderOrderA.SetSize(auiActive);
    for (unsigned int index=0; index<auiActive; ++index)
        usRenderOrderA[index]=static_cast<unsigned short>(index);

    if (auiActive>1) {
        // One depth per vertex: how far along the sort direction it sits.
        fDepthA.clear();
        fDepthA.SetSize(auiActive);
        for (unsigned int index=0, count=auiActive; index<count; ++index)
            fDepthA[index]=SortDir*apVerts[index];

        // Order the indices by those depths, farthest first.
        QuickSort(0,auiActive-1);
    }
}
}   // namespace f4m_141bd3270

// @f4 0x141bd3580
namespace f4m_141bd3580 {
void FUN_141b3d920(void* memory);  // NiFree

struct Object_141bd3580 {
    char unk00[0x48];
    void* buffer;  // 48
};

// src: reasoned; frees the old +0x48 buffer (NiFree) and takes the new one. Name unknown.
void FUN_141bd3580(Object_141bd3580* object, void* buffer)
{
    FUN_141b3d920(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd3580

// @f4 0x141bd35b0
namespace f4m_141bd35b0 {
void FUN_141b3d920(void* memory);  // NiFree

struct Object_141bd35b0 {
    char unk00[0x50];
    void* buffer;  // 50
};

// src: reasoned; frees the old +0x50 buffer (NiFree) and takes the new one. Name unknown.
void FUN_141bd35b0(Object_141bd35b0* object, void* buffer)
{
    FUN_141b3d920(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd35b0

// @f4 0x141bd35e0
namespace f4m_141bd35e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141bd35e0 {
    uint8_t unk00[0x30];
    void* ptr30;
};

extern "C" void FUN_141bd35e0(Cls_141bd35e0* self, void* value)
{
    void* old = self->ptr30;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, old, false);
    self->ptr30 = value;
}
}   // namespace f4m_141bd35e0

// @f4 0x141bd3650
namespace f4m_141bd3650 {
void FUN_141b3d920(void* memory);  // NiFree

struct Object_141bd3650 {
    char unk00[0x58];
    void* buffer;  // 58
};

// src: reasoned; frees the old +0x58 buffer (NiFree) and takes the new one. Name unknown.
void FUN_141bd3650(Object_141bd3650* object, void* buffer)
{
    FUN_141b3d920(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd3650

// @f4 0x141bd3680
namespace f4m_141bd3680 {
struct Object;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_141bd3680(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u60;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u60 = auiArg1;
}
}   // namespace f4m_141bd3680

// @f4 0x141bd36f0
namespace f4m_141bd36f0 {
void FUN_141b3d920(void* memory);  // NiFree

struct Object_141bd36f0 {
    char unk00[0x70];
    void* buffer;  // 70
};

// src: reasoned; frees the old +0x70 buffer (NiFree) and takes the new one. Name unknown.
void FUN_141bd36f0(Object_141bd36f0* object, void* buffer)
{
    FUN_141b3d920(object->buffer);
    object->buffer = buffer;
}
}   // namespace f4m_141bd36f0

// @f4 0x141bd3720
namespace f4m_141bd3720 {
void NiFree(void* pointer);

struct Object
{
    uint8_t unknown000[0x68];
    void* unknown068;
    uint8_t unknown070[0x8];
    uint32_t unknown078;
};

void FUN_141bd3720(Object* object, void* replacement, uint32_t count)
{
    NiFree(object->unknown068);
    object->unknown068 = replacement;
    object->unknown078 = count < 0x100 ? count : 0x100;
}
}   // namespace f4m_141bd3720

// @f4 0x141bd3770
namespace f4m_141bd3770 {
struct NiColorA
{
    float r, g, b, a;
};

struct NiQuaternion
{
    float m_fW, m_fX, m_fY, m_fZ;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// NiParticlesData  // src: PDB 1.10.155
struct NiParticlesData
{
    char base[0x14];
    unsigned short m_usActive;      // 0x14
    char pad0[0x1a];                // 0x16 - 0x2f
    NiQuaternion *m_pkRotations;    // 0x30
    NiPoint3 *pPositions;           // 0x38
    NiColorA *pColors;              // 0x40
    float *m_pfRadii;               // 0x48
    float *m_pfSizes;               // 0x50
    float *m_pfRotationAngles;      // 0x58
    NiPoint3 *m_pkRotationAxes;     // 0x60
    char pad1[8];                   // 0x68 - 0x6f (m_pkSubTextureOffsets)
    unsigned char *m_pucTextureIndices; // 0x70
};

// NiParticlesData::RemoveParticle  // src: PDB 1.10.155
void FUN_141bd3770(NiParticlesData *thisPtr, unsigned short usParticle)
{
    unsigned short active = thisPtr->m_usActive;
    if (active != 0)
    {
        unsigned short last = active - 1;
        if (usParticle != last)
        {
            thisPtr->pPositions[usParticle] = thisPtr->pPositions[last];
            NiPoint3 *positions = thisPtr->pPositions;
            positions[last].x = DAT_145c08da0;
            positions[last].y = DAT_145c08da4;
            positions[last].z = DAT_145c08da8;

            NiColorA *pColors = thisPtr->pColors;
            if (pColors != nullptr)
            {
                pColors[usParticle] = pColors[last];
            }
            float *m_pfRadii = thisPtr->m_pfRadii;
            if (m_pfRadii != nullptr)
            {
                m_pfRadii[usParticle] = m_pfRadii[last];
            }
            float *m_pfSizes = thisPtr->m_pfSizes;
            if (m_pfSizes != nullptr)
            {
                m_pfSizes[usParticle] = m_pfSizes[last];
            }
            NiQuaternion *m_pkRotations = thisPtr->m_pkRotations;
            if (m_pkRotations != nullptr)
            {
                m_pkRotations[usParticle] = m_pkRotations[last];
            }
            float *m_pfRotationAngles = thisPtr->m_pfRotationAngles;
            if (m_pfRotationAngles != nullptr)
            {
                m_pfRotationAngles[usParticle] = m_pfRotationAngles[last];
            }
            NiPoint3 *m_pkRotationAxes = thisPtr->m_pkRotationAxes;
            if (m_pkRotationAxes != nullptr)
            {
                m_pkRotationAxes[usParticle] = m_pkRotationAxes[last];
            }
            if (thisPtr->m_pucTextureIndices != nullptr)
            {
                thisPtr->m_pucTextureIndices[usParticle] = thisPtr->m_pucTextureIndices[last];
            }
        }
        --thisPtr->m_usActive;
    }
}
}   // namespace f4m_141bd3770

// @f4 0x141bd38f0
namespace f4m_141bd38f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);

struct Object_141bd38f0
{
    char pad00[0x10];
    uint8_t flag;                       // 0x10
    char pad11[0x90 - 0x11];
};

Object_141bd38f0* FUN_141bd3000(void* memory) throw();

static inline Object_141bd38f0* Create_141bd38f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Object_141bd38f0* object = (Object_141bd38f0*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x90, 0, false);
    if (object)
        return FUN_141bd3000(object);
    return object;
}

Object_141bd38f0* FUN_141bd38f0()
{
    Object_141bd38f0* object = Create_141bd38f0();
    object->flag = 1;
    return object;
}
}   // namespace f4m_141bd38f0

// @f4 0x141bd3980
namespace f4m_141bd3980 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiParticlesData;

void FUN_141bd30b0(NiParticlesData* object);  // NiParticlesData's destructor

// src: RTTI (slot 0 of NiParticlesData's vtable, .?AVNiParticlesData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiParticlesData* object, unsigned int flags)
{
    FUN_141bd30b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bd3980

// @f4 0x141bd39e0
namespace f4m_141bd39e0 {
class NiParticlesData;

void FUN_141bd39e0(NiParticlesData*)
{
}
}   // namespace f4m_141bd39e0

// @f4 0x141bd39f0
namespace f4m_141bd39f0 {
// Does nothing (an empty override or callback).
void FUN_141bd39f0()
{
}
}   // namespace f4m_141bd39f0

// @f4 0x141bd3a00
namespace f4m_141bd3a00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
};

unsigned int FUN_141bd3a00(UnkObject* self) {
    return self->unk14;
}
}   // namespace f4m_141bd3a00

// @f4 0x141bd3a10
namespace f4m_141bd3a10 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a510;

class NiParticlesData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticlesData::GetRTTI() const
{
    return &DAT_145c0a510;
}
}   // namespace f4m_141bd3a10

// @f4 0x141bd3a20
namespace f4m_141bd3a20 {
struct Object_141bd3a20 {
    char unk00[0x12];
    unsigned short limit;    // 12
    unsigned short current;  // 14
};

// src: reasoned; sets the current value, capped at the limit. Name unknown.
void FUN_141bd3a20(Object_141bd3a20* object, unsigned short value)
{
    object->current = value <= object->limit ? value : object->limit;
}
}   // namespace f4m_141bd3a20

// @f4 0x141bd3a30
namespace f4m_141bd3a30 {
struct Ushort;  // ushort
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UshortArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 2  /* sizeof(ushort) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 2  /* sizeof(ushort) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141bd3a30

// @f4 0x141bd3ac0
namespace f4m_141bd3ac0 {
void FUN_141bb9fe0(void*);
void FUN_141bd2420(void*, void*);

void FUN_141bd3ac0(void* apArg1, void* apArg2)
{
    FUN_141bd2420(apArg1, apArg2);
    FUN_141bb9fe0(apArg2);
}
}   // namespace f4m_141bd3ac0

// @f4 0x141bd3af0
namespace f4m_141bd3af0 {
uint64_t FUN_141bd2b30();
uint64_t FUN_141bba1a0(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141bd3af0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141bd3af0(uint64_t arg1, uint64_t arg2)
{
    FUN_141bd2b30();
    const uint64_t callResult241 = FUN_141bba1a0(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue621 != 0) {
                return callResult241;
            } else {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult711 = reinterpret_cast<DispatchInterface141bd3af0_47*>(value291)->Invoke();
                return callResult711;
            }
        }
    }
}
}   // namespace f4m_141bd3af0

// @f4 0x141bd3b50
namespace f4m_141bd3b50 {
struct Object;
class Type1_90;

struct Object
{
	char pad00[0x90];
	Type1_90* p90;
};

class Type1_90
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29(unsigned __int64);
};

unsigned char FUN_141bd2b40();

unsigned char FUN_141bd3b50(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_141bd2b40();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	apThis->p90->V29(auiArg1);
	return 1;
}
}   // namespace f4m_141bd3b50

// @f4 0x141bd3ba0
namespace f4m_141bd3ba0 {
class BinaryStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void WriteMeshesData(const void* data);
};

struct ParticleMeshesData {
    char base[0x90];
    const void* meshesData;
};

extern void FUN_141bd2b50(ParticleMeshesData* particles, BinaryStream* stream);

void FUN_141bd3ba0(ParticleMeshesData* particles, BinaryStream* stream)
{
    FUN_141bd2b50(particles, stream);
    stream->WriteMeshesData(particles->meshesData);
}
}   // namespace f4m_141bd3ba0

// @f4 0x141bd3be0
namespace f4m_141bd3be0 {
// Sub-object reached through the mesh pointer; only its vtable is needed here.
struct NiAVObject;

typedef bool (*IsEqualFn)(const NiAVObject* object, const NiAVObject* other);

// The vtable slot the comparison calls: entry 31 at offset 0xf8.
struct NiAVObjectVtbl
{
    void* reserved[31];
    IsEqualFn IsEqual;
};

struct NiAVObject
{
    NiAVObjectVtbl* vtable;
};

// The compared particle data; the mesh pointer sits at offset 0x90.
struct NiParticleMeshesData
{
    char reserved[0x90];
    NiAVObject* mesh;
};

bool FUN_141bd2ea0(const NiParticleMeshesData* object, const NiParticleMeshesData* other);

bool FUN_141bd3be0(const NiParticleMeshesData* object, const NiParticleMeshesData* other)
{
    if (!FUN_141bd2ea0(object, other))
        return false;

    return object->mesh->vtable->IsEqual(object->mesh, other->mesh) != 0;
}
}   // namespace f4m_141bd3be0

// @f4 0x141bd3c40
namespace f4m_141bd3c40 {
// src: PC_PDB_2019 0x141bd3c40

class NiObject;

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* mgr, unsigned int* fence);
NiObject* FUN_141bd3ca0(void* mem);

class NiParticleMeshesData {
public:
    static NiObject* CreateObject();
};

NiObject* NiParticleMeshesData::CreateObject()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    NiObject* obj = (NiObject*)DAT_1438cc980.Allocate(160, 0, false);
    NiObject* res = obj ? FUN_141bd3ca0(obj) : obj;
    reinterpret_cast<unsigned char*>(res)[0x10] = 1;
    return res;
}
}   // namespace f4m_141bd3c40

// @f4 0x141bd3ca0
namespace f4m_141bd3ca0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    Object3* m90; // +0x90
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e1a488[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, unsigned char);
void FUN_141b0f450(void*, void*);
Object2* FUN_141b98920(void*, int);
void FUN_141bd3000(void*);

void* FUN_141bd3ca0(Object* apArg1)
{
    FUN_141bd3000(apArg1);
    apArg1->m0 = DAT_142e1a488;
    (&apArg1->m90)[0] = 0;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = FUN_141b0efd0(DAT_1438cc980, 0x140, 0x10, 1);
    Object2* value5 = 0;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)(FUN_141b98920(result3, 0));
        value5 = result4;
    }
    if ((void*)apArg1->m90 != (void*)value5)
    {
        Object3* value7 = apArg1->m90;
        if (value5 != 0)
        {
            void* value6 = apArg1->m90;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (Object3*)value6;
        }
        apArg1->m90 = (Object3*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m8);
            if (count0 == 0)
            {
                value7->vf1();
            }
        }
    }
    return apArg1;
}
}   // namespace f4m_141bd3ca0

// @f4 0x141bd3d50
namespace f4m_141bd3d50 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class Base_FUN_141bd30b0
{
public:
    virtual ~Base_FUN_141bd30b0() throw();
    char data[0x90 - 8];
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* o = p;
        if (o && AtomicDecrement(&o->m_uiRefCount) == 0)
            o->DeleteThis();
    }
    void Reset() throw()
    {
        if (p)
        {
            T* o = p;
            p = 0;
            if (AtomicDecrement(&o->m_uiRefCount) == 0)
                o->DeleteThis();
        }
    }
    T* p;
};

class NiParticleMeshesData : public Base_FUN_141bd30b0
{
public:
    virtual ~NiParticleMeshesData() throw();
    NiPointer<NiRefObject> meshes;      // 0x90
};

NiParticleMeshesData::~NiParticleMeshesData() throw()
{
    meshes.Reset();
}
}   // namespace f4m_141bd3d50

// @f4 0x141bd3de0
namespace f4m_141bd3de0 {
class ParticleMeshGroup {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void RemoveMesh(uint16_t index);
};

struct ParticleMeshesData {
    char base[0x12];
    uint16_t capacity;
    uint16_t activeCount;
    char reserved[0x7a];
    ParticleMeshGroup* group;
};

void FUN_141bd3de0(ParticleMeshesData* data, uint16_t first)
{
    for (uint16_t index = first; index < data->activeCount; ++index)
        data->group->RemoveMesh(index);

    const uint16_t capacity = data->capacity;
    data->activeCount = first <= capacity ? first : capacity;
}
}   // namespace f4m_141bd3de0

// @f4 0x141bd3e50
namespace f4m_141bd3e50 {
struct MeshNode_141bd3e50
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0(uint32_t index, MeshNode_141bd3e50** out);
    virtual void unk1f8(uint32_t index);
    virtual void unk200();
    virtual void unk208(uint32_t index, MeshNode_141bd3e50* mesh);

    long refCount;                       
};

struct Object_141bd3e50
{
    uint32_t unk00;                      
    uint32_t unk04;                      
    uint32_t unk08;                      
    uint32_t unk0c;                      
    uint32_t unk10;                      
    uint16_t particleCount;              
    uint16_t unk16;                      
    uint32_t unk18;                      
    uint32_t unk1c;                      
    uint32_t unk20;                      
    uint32_t unk24;                      
    uint32_t unk28;                      
    uint32_t unk2c;                      
    uint32_t unk30;                      
    uint32_t unk34;                      
    uint32_t unk38;                      
    uint32_t unk3c;                      
    uint32_t unk40;                      
    uint32_t unk44;                      
    uint32_t unk48;                      
    uint32_t unk4c;                      
    uint32_t unk50;                      
    uint32_t unk54;                      
    uint32_t unk58;                      
    uint32_t unk5c;                      
    uint32_t unk60;                      
    uint32_t unk64;                      
    uint32_t unk68;                      
    uint32_t unk6c;                      
    uint32_t unk70;                      
    uint32_t unk74;                      
    uint32_t unk78;                      
    uint32_t unk7c;                      
    uint32_t unk80;                      
    uint32_t unk84;                      
    uint32_t unk88;                      
    uint32_t unk8c;                      
    MeshNode_141bd3e50* meshNode;        
};

static inline void releaseRef_141bd3e50(MeshNode_141bd3e50* object)
{
    if (object != 0)
    {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->unk08();
    }
}

void FUN_141bd3770(Object_141bd3e50* self, uint16_t usParticle);

// src: PC_PDB_2019 0x141bd3e50
void FUN_141bd3e50(Object_141bd3e50* self, uint16_t usParticle)
{
    uint16_t last = (uint16_t)(self->particleCount - 1);

    if (usParticle == last)
    {
        self->meshNode->unk1f8(last);
    }
    else
    {
        MeshNode_141bd3e50* spLastMesh = 0;
        self->meshNode->unk1f0(last, &spLastMesh);
        uint32_t index = usParticle;
        self->meshNode->unk1f8(index);
        self->meshNode->unk208(index, spLastMesh);

        if (spLastMesh != 0)
        {
            MeshNode_141bd3e50* oldMesh = spLastMesh;
            spLastMesh = 0;
            releaseRef_141bd3e50(oldMesh);
        }
        releaseRef_141bd3e50(spLastMesh);
    }

    return FUN_141bd3770(self, usParticle);
}
}   // namespace f4m_141bd3e50

// @f4 0x141bd3ff0
namespace f4m_141bd3ff0 {
struct MemoryManager;

extern const void* const DAT_142e1a488[];
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

struct RefCountedHandle_141bd3ff0
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                                   
};

struct Object_141bd3ff0
{
    const void* const* vtable;                       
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
    uint64_t unk58;                                  
    uint64_t unk60;                                  
    uint64_t unk68;                                  
    uint64_t unk70;                                  
    uint64_t unk78;                                  
    uint64_t unk80;                                  
    uint64_t unk88;                                  
    RefCountedHandle_141bd3ff0* meshData;            
};

void FUN_141bd30b0(Object_141bd3ff0* object);
void FUN_141b0f450(MemoryManager*,int*);
void FUN_141b0f2e0(uint64_t* heap, Object_141bd3ff0* object, int mode);

void* FUN_141bd3ff0(Object_141bd3ff0* object, uint32_t flags)
{
    object->vtable = DAT_142e1a488;

    RefCountedHandle_141bd3ff0* handle = object->meshData;
    if (handle) {
        object->meshData = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->meshData;
    if (handle) {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    FUN_141bd30b0(object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((MemoryManager*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<uint64_t*>(&DAT_1438cc980), object, 0);
    }

    return object;
}
}   // namespace f4m_141bd3ff0
