// src/f4staging/f4blk_141ba0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141baf060
namespace f4m_141baf060 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baf060 {
    uint8_t unk00[0x38];
    void* ptr38;
};

extern "C" void FUN_141baf060(Cls_141baf060* self)
{
    void* p = self->ptr38;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, true);
    self->ptr38 = nullptr;
}
}   // namespace f4m_141baf060

// @f4 0x141baf0c0
namespace f4m_141baf0c0 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_141baf0c0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u40;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, true);
	apThis->u40 = 0;
}
}   // namespace f4m_141baf0c0

// @f4 0x141baf120
namespace f4m_141baf120 {
class NiColorA {
public:
    float r, g, b, a;
};

extern "C" const NiColorA DAT_143848cb0;

class NiGeometryData {
public:
    template <class T> struct TPtrAllocation {
        T* ptr;
    };
    char niObjectStorage[16];
    unsigned short m_usVertices, m_usID, m_usDirtyFlags, m_usDataFlags;
    char boundAndArrays[40];
    TPtrAllocation<NiColorA> ColorA;

    void CreateColors(bool bInitialize);
};

// src: PC_PDB_2019 0x141baf120
void NiGeometryData::CreateColors(bool bInitialize)
{
    if (!ColorA.ptr) {
        const unsigned int bytes = m_usVertices * sizeof(NiColorA);
        NiColorA* colors = static_cast<NiColorA*>(
            MemoryManager::Instance().Allocate(bytes, __alignof(NiColorA), true));
        if (colors && bytes)
            memset(colors, 0, bytes);
        ColorA.ptr = colors;
    }
    if (bInitialize) {
        const TPtrAllocation<NiColorA> allocation = ColorA;
        for (unsigned short i = 0; i < m_usVertices; ++i) {
            allocation.ptr[i] = DAT_143848cb0;
        }
    }
}
}   // namespace f4m_141baf120

// @f4 0x141baf220
namespace f4m_141baf220 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct SlotBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t count;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t flags;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void** slots;
};

// Allocates the slot table on first use (marking it owned) and optionally clears it.
void FUN_141baf220(SlotBlock* block, bool clear) {
    if (!block->slots) {
        uint32_t size = block->count * 8;
        block->slots = static_cast<void**>(GetMemoryManager().Allocate(size, 4, true));
        block->flags |= 1;
    }
    if (clear) {
        memset(block->slots, 0, block->count * sizeof(void*));
    }
}
}   // namespace f4m_141baf220

// @f4 0x141baf2c0
namespace f4m_141baf2c0 {
struct NiPoint2 {
    float x;
    float y;
};

struct NiGeometryData {
    uint8_t pad00[0x10];
    uint16_t m_usVertices;
    uint16_t m_usID;
    uint16_t m_usDirtyFlags;
    uint16_t m_usDataFlags;
    uint8_t pad18[0x30];
    NiPoint2* TextureA;
    uint8_t pad50[0x20];

    void AppendTextureSet(NiPoint2* pkSet);
};

extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    extern void FUN_141b0f450(void* initState, int* state);
    extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool clear);
}

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);

// src: PC_PDB_2019 0x141baf2c0
void NiGeometryData::AppendTextureSet(NiPoint2* pkSet)
{
    if (TextureA == nullptr) {
        uint32_t byteCount = (uint32_t)m_usVertices << 3;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        NiPoint2* textureSet = (NiPoint2*)FUN_141b0efd0(&DAT_1438cc980, byteCount, 4, true);
        uint64_t copySize = (uint64_t)m_usVertices << 3;
        m_usDataFlags |= 1;
        TextureA = textureSet;
        memcpy_s(textureSet, copySize, pkSet, copySize);
    }
}
}   // namespace f4m_141baf2c0

// @f4 0x141baf350
namespace f4m_141baf350 {
class NiPoint3;
class NiPoint2;
class NiColorA;

class NiBound {
public:
    void ComputeFromData(int count, const NiPoint3* points);

private:
    float center[3];
    float radius;
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void* allocation, bool aligned);

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

inline void NiFree(void* allocation)
{
    MemoryManager::Instance().Deallocate(allocation, true);
}

class NiObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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

private:
    unsigned int refCount;
};

class NiGeometryData : public NiObject {
public:
    enum DataFlags { TextureSetMask = 1, PreservedDataFlags = 0xffe };

    template <class T>
    class TPtrAllocation {
    public:
        T* data;
    };

    virtual unsigned short GetVertexCount() const;

    void Replace(unsigned short count, TPtrAllocation<NiPoint3> vertices,
        TPtrAllocation<NiPoint3> normals, TPtrAllocation<NiColorA> colors,
        TPtrAllocation<NiPoint2> texCoords, unsigned short textureSets, DataFlags flags);

private:
    template <class T>
    static void DeallocateArray(TPtrAllocation<T>& allocation)
    {
        NiFree(allocation.data);
        allocation.data = 0;
    }

    unsigned short vertexCount;
    unsigned short streamState[2];
    unsigned short dataFlags;
    unsigned char geometryState[8];
    NiBound bound;
    TPtrAllocation<NiPoint3> vertexAllocation;
    TPtrAllocation<NiPoint3> normalAllocation;
    TPtrAllocation<NiColorA> colorAllocation;
    TPtrAllocation<NiPoint2> textureAllocation;
};

// src: PC_PDB_2019 0x141baf350
void NiGeometryData::Replace(unsigned short count, TPtrAllocation<NiPoint3> vertices,
    TPtrAllocation<NiPoint3> normals, TPtrAllocation<NiColorA> colors,
    TPtrAllocation<NiPoint2> texCoords, unsigned short textureSets, DataFlags flags)
{
    if (vertices.data != vertexAllocation.data) {
        DeallocateArray(vertexAllocation);
        vertexAllocation = vertices;
    }
    if (normals.data != normalAllocation.data) {
        DeallocateArray(normalAllocation);
        normalAllocation = normals;
    }
    if (colors.data != colorAllocation.data) {
        DeallocateArray(colorAllocation);
        colorAllocation = colors;
    }
    if (texCoords.data != textureAllocation.data) {
        DeallocateArray(textureAllocation);
        textureAllocation = texCoords;
    }

    vertexCount = count;
    dataFlags &= PreservedDataFlags;
    dataFlags |= static_cast<unsigned short>((textureSets & TextureSetMask) | flags);

    const unsigned short boundCount = GetVertexCount();
    if (boundCount != 0 && vertexAllocation.data)
        bound.ComputeFromData(boundCount, vertexAllocation.data);
}
}   // namespace f4m_141baf350

// @f4 0x141baf4f0
namespace f4m_141baf4f0 {
// src: reasoned; the linked record keeps a lock byte at +0x17
struct Record_141baf4f0 {
    char unk00[0x17];
    bool locked;  // 17
};

struct Object_141baf4f0 {
    char unk00[0x14];
    unsigned short flags;      // 14
    char unk16[0x4a];
    Record_141baf4f0* record;  // 60
};

// src: reasoned; replaces bits 12-14 of the flags unless the linked record is locked. Name unknown.
void FUN_141baf4f0(Object_141baf4f0* object, unsigned short bits)
{
    Record_141baf4f0* record = object->record;
    if (!record || !record->locked) {
        object->flags &= 0x8fff;
        object->flags |= bits;
    }
}
}   // namespace f4m_141baf4f0

// @f4 0x141baf520
namespace f4m_141baf520 {
// Shared state; a non-zero byte at 0x17 locks the dirty flags.
struct SharedState
{
    uint8_t unknown00[0x17];
    bool locked;  // 0x17
};

struct DirtyTracked
{
    uint8_t unknown00[0x14];
    uint16_t dirtyFlags;  // 0x14
    uint8_t unknown16[0x4a];
    SharedState* shared;  // 0x60

    void FUN_141baf520(uint16_t flags);
};

// Marks the given flags (low twelve bits) dirty unless the shared state is locked.
void DirtyTracked::FUN_141baf520(uint16_t flags)
{
    if (!shared || !shared->locked)
        dirtyFlags |= flags & 0xFFF;
}
}   // namespace f4m_141baf520

// @f4 0x141baf550
namespace f4m_141baf550 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x60.  src: reasoned name
struct Holder {
    char unknown000[0x60];
    RefObject* object;

    void FUN_141baf550(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141baf550(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141baf550

// @f4 0x141baf590
namespace f4m_141baf590 {
// src: PDB 1.10.155
struct NiPoint2 {
    float x;
    float y;
};

// src: PDB 1.10.155
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155
struct NiBound {
    NiPoint3 center;
    float radius;
};

// src: PDB 1.10.155
template <typename T>
struct TPtrAllocation {
    T *Ptr;
};

// src: PDB 1.10.155
struct NiAdditionalGeometryData;

// src: PDB 1.10.155
struct NiObject {
    void **vtbl;
    void *refData; // pad to 0x10
};

// src: PDB 1.10.155
class NiGeometryData : public NiObject {
public:
    unsigned short m_usVertices;            // 0x10
    unsigned short m_usID;                  // 0x12
    unsigned short m_usDirtyFlags;          // 0x14
    unsigned short m_usDataFlags;           // 0x16
    char _pad18[0x8];                       // 0x18
    NiBound m_kBound;                       // 0x20
    TPtrAllocation<NiPoint3> VertexA;      // 0x30
    TPtrAllocation<NiPoint3> NormalA;       // 0x38
    TPtrAllocation<NiColorA> ColorA;        // 0x40
    TPtrAllocation<NiPoint2> TextureA;      // 0x48
    char _pad50[0x18];                      // 0x50 - BSReadWriteLock etc., not used here

    typedef unsigned short DataFlags;
};

void FUN_141bb1a90(NiBound *bound, unsigned short count, NiPoint3 *vertices);

// src: PDB 1.10.155 NiGeometryData::SetData
void FUN_141baf590(
    NiGeometryData *self,
    unsigned short usVertices,
    TPtrAllocation<NiPoint3> pkVertex,
    TPtrAllocation<NiPoint3> pkNormal,
    TPtrAllocation<NiColorA> pkColor,
    TPtrAllocation<NiPoint2> pkTexture,
    unsigned short usNumTextureSets,
    NiGeometryData::DataFlags eNBTMethod)
{
    unsigned short v9;
    NiPoint3 *Ptr;

    self->m_usVertices = usVertices;
    self->ColorA = pkColor;
    self->VertexA = pkVertex;
    self->TextureA = pkTexture;
    self->NormalA = pkNormal;
    self->m_usDataFlags &= 0xFFEu;
    self->m_usDataFlags |= (unsigned short)eNBTMethod | (usNumTextureSets & 1);
    v9 = ((unsigned short (__fastcall *)(NiGeometryData *))(*(void ***)self)[0x148 / 8])(self);
    if (v9 != 0) {
        Ptr = self->VertexA.Ptr;
        if (Ptr != 0) {
            FUN_141bb1a90(&self->m_kBound, v9, Ptr);
        }
    }
}
}   // namespace f4m_141baf590

// @f4 0x141baf650
namespace f4m_141baf650 {
extern "C" void* FUN_141b3d6c0(uint64_t size);
extern "C" void FUN_141bafde0(void* self, void* a, uint32_t b, uint32_t c, uint64_t d, uint64_t e, uint64_t f, uint64_t g);

struct Cls_141baf650 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[0x1e];
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" void FUN_141baf650(Cls_141baf650* self, void** out1, void** out2, uint8_t flags)
{
    uint32_t count = self->unk10;
    uint64_t size = static_cast<uint64_t>(count) * 2;
    void* p1 = FUN_141b3d6c0(size);
    *out1 = p1;
    void* p2 = FUN_141b3d6c0(size);
    *out2 = p2;

    uint16_t i = 0;
    if (static_cast<int32_t>(count) > 0) {
        do {
            uint16_t* arr = static_cast<uint16_t*>(*out1);
            arr[i] = i;
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(count));
    }

    uint64_t a = 0;
    uint64_t b = 0;
    uint64_t c = 0;
    uint64_t d = 0;
    if (flags & 1) {
        a = self->unk30;
    }
    if (flags & 2) {
        b = self->unk38;
    }
    if (flags & 4) {
        c = self->unk40;
    }
    if (flags & 8) {
        d = self->unk48;
    }

    FUN_141bafde0(self, *out1, 0, count - 1, a, b, c, d);

    uint16_t j = 0;
    if (static_cast<int32_t>(count) > 0) {
        do {
            uint16_t* arr1 = static_cast<uint16_t*>(*out1);
            uint16_t v = arr1[j];
            uint16_t* arr2 = static_cast<uint16_t*>(*out2);
            arr2[v] = j;
            ++j;
        } while (static_cast<int32_t>(j) < static_cast<int32_t>(count));
    }
}
}   // namespace f4m_141baf650

// @f4 0x141baf750
namespace f4m_141baf750 {
struct F3_141baf750 { float x, y, z; };
struct F4_141baf750 { float r, g, b, a; };
struct F2_141baf750 { float x, y; };

// src: PC_PDB_2019 0x141baf750
int FUN_141baf750(void* self, uint16_t v0, uint16_t v1,
                  const F3_141baf750* a0, const F3_141baf750* a1,
                  const F4_141baf750* a2, const F2_141baf750* a3)
{
    if (a0) {
        const float* p1 = &a0[v1].x;
        const float* p0 = &a0[v0].x;
        for (uint32_t i = 0; i < 3; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (a1) {
        const float* p1 = &a1[v1].x;
        const float* p0 = &a1[v0].x;
        for (uint32_t i = 0; i < 3; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (a2) {
        const float* p1 = &a2[v1].r;
        const float* p0 = &a2[v0].r;
        for (uint32_t i = 0; i < 4; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (a3) {
        const float* p1 = &a3[v1].x;
        const float* p0 = &a3[v0].x;
        for (uint32_t i = 0; i < 2; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141baf750

// @f4 0x141baf8c0
namespace f4m_141baf8c0 {
// src: PDB 1.10.155
struct NiGeometryData
{
  template <class T>
  struct TPtrAllocation
  {
    T* Ptr;
  };

  static TPtrAllocation<NiPoint3>* AllocateVertices(TPtrAllocation<NiPoint3>* result, unsigned int auiCount, unsigned int auiAlign, bool __formal);
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* cbuffer, unsigned* uiinitFence);
void* FUN_141b0efd0(unsigned char* cbuffer, unsigned __int64 uiBytes, unsigned int uiAlign, bool abClear);

// src: PDB 1.10.155
NiGeometryData::TPtrAllocation<NiPoint3>* NiGeometryData::AllocateVertices(
        TPtrAllocation<NiPoint3>* result,
        unsigned int auiCount,
        unsigned int auiAlign,
        bool __formal)
{
  unsigned int uiBytes = sizeof(NiPoint3) * auiCount;

  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

  result->Ptr = (NiPoint3*)FUN_141b0efd0(DAT_1438cc980, uiBytes, auiAlign, true);
  return result;
}
}   // namespace f4m_141baf8c0

// @f4 0x141baf930
namespace f4m_141baf930 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baf930 {
    void* data;
};

extern "C" Cls_141baf930* FUN_141baf930(Cls_141baf930* self, uint32_t count, uint32_t align)
{
    uint32_t size = count * 3 * 4;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    self->data = FUN_141b0efd0(&DAT_1438cc980, size, align, true);
    return self;
}
}   // namespace f4m_141baf930

// @f4 0x141baf9a0
namespace f4m_141baf9a0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* FUN_142936d38(void* dst, int val, uint64_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baf9a0 {
    void* data;
};

extern "C" Cls_141baf9a0* FUN_141baf9a0(Cls_141baf9a0* self, uint32_t count, uint32_t align)
{
    uint32_t size = count << 4;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, size, align, true);
    void* result = mem;
    if (mem != nullptr && size != 0) {
        FUN_142936d38(mem, 0, size);
        self->data = result;
    } else {
        self->data = result;
    }
    return self;
}
}   // namespace f4m_141baf9a0

// @f4 0x141bafa30
namespace f4m_141bafa30 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141bafa30 {
    void* data;
};

extern "C" Cls_141bafa30* FUN_141bafa30(Cls_141bafa30* self, uint32_t count, uint32_t align)
{
    uint32_t size = count * 8;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    self->data = FUN_141b0efd0(&DAT_1438cc980, size, align, true);
    return self;
}
}   // namespace f4m_141bafa30

// @f4 0x141bafaa0
namespace f4m_141bafaa0 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void FUN_141bafaa0(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafaa0

// @f4 0x141bafb00
namespace f4m_141bafb00 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void FUN_141bafb00(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafb00

// @f4 0x141bafb60
namespace f4m_141bafb60 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void FUN_141bafb60(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafb60

// @f4 0x141bafbc0
namespace f4m_141bafbc0 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void FUN_141bafbc0(Obj* self)
{
    void* p0 = self->p0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p0, true);
    self->p0 = 0;
}
}   // namespace f4m_141bafbc0

// @f4 0x141bafde0
namespace f4m_141bafde0 {
int FUN_141baf750(void* owner, uint16_t first, uint16_t second, const float* positions, const float* normals, const float* tangents, const float* coords);
int FUN_141bb0040(void* owner, uint16_t* items, int left, int right, const float* positions, const float* normals, const float* tangents, const float* coords);

// Sorts the 16-bit indices in items[left..right] with a quicksort whose ordering compares float
// attribute arrays (positions, normals, tangents, texture coordinates).
void FUN_141bafde0(void* owner, uint16_t* items, int left, int right, const float* positions, const float* normals, const float* tangents, const float* coords)
{
    if (right > left) {
        int low = left - 1;
        int high = right + 1;
        int pivot = FUN_141bb0040(owner, items, left, right, positions, normals, tangents, coords);
        for (;;) {
            do {
                --high;
            } while (FUN_141baf750(owner, pivot, items[high], positions, normals, tangents, coords) < 0);
            do {
                ++low;
            } while (FUN_141baf750(owner, items[low], pivot, positions, normals, tangents, coords) < 0);
            if (low >= high) {
                break;
            }
            uint16_t temp = items[low];
            items[low] = items[high];
            items[high] = temp;
        }
        if (high == right) {
            FUN_141bafde0(owner, items, left, high - 1, positions, normals, tangents, coords);
        }
        FUN_141bafde0(owner, items, left, high, positions, normals, tangents, coords);
        FUN_141bafde0(owner, items, high + 1, right, positions, normals, tangents, coords);
    }
}
}   // namespace f4m_141bafde0
