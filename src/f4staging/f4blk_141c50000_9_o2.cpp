// src/f4staging/f4blk_141c50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x141c590b0
namespace f4m_141c590b0 {
// src: PC_PDB_2019 0x141c590b0

class BSTriShape {
public:
    virtual ~BSTriShape();
    virtual void Delete();

    void IncRefCount() {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            Delete();
    }

private:
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_object(object) {}

    T* m_object;
};

template <class T>
class NiTNewInterface {};

template <class T, class Alloc>
class NiTArray {
public:
    unsigned int AddFirstEmpty(const T& element);
};

class NiPSysMeshEmitter {
public:
    void AddGeometryEmitter(BSTriShape* pkGeomEmitter);

private:
    char reservedBeforeChanged[0xa0];
    bool bGeomListChanged;
    char reservedBeforeEmitters[0xf];
    NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > m_kGeomEmitterArray;
};

void NiPSysMeshEmitter::AddGeometryEmitter(BSTriShape* pkGeomEmitter) {
    if (!pkGeomEmitter)
        return;

    NiPointer<BSTriShape> emitter(pkGeomEmitter);
    pkGeomEmitter->IncRefCount();
    m_kGeomEmitterArray.AddFirstEmpty(emitter);
    pkGeomEmitter->DecRefCount();
    bGeomListChanged = true;
}
}   // namespace f4m_141c590b0

// @f4 0x141c59110
namespace f4m_141c59110 {
struct RefObject_141c59110
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;

    long refCount;
};

struct OwnerObject_141c59110
{
    uint8_t unk00[0xc8];
    void* listener;
};

void FUN_141c5b9e0(void* self, RefObject_141c59110** object);

void FUN_141c59110(OwnerObject_141c59110* owner, RefObject_141c59110* object)
{
    if (object != 0)
    {
        RefObject_141c59110* current = object;
        _InterlockedIncrement(&object->refCount);
        FUN_141c5b9e0((uint8_t*)owner + 0xc8, &current);
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk08();
    }
}
}   // namespace f4m_141c59110

// @f4 0x141c593e0
namespace f4m_141c593e0 {
struct Emitter_141c593e0 {
    char pad[0xa0];
    bool dirty;
    float value;
    bool enabled;
};

void FUN_141c5a0e0(Emitter_141c593e0* self);

float FUN_141c593e0(Emitter_141c593e0* self)
{
    if (self->enabled) {
        if (self->dirty) {
            FUN_141c5a0e0(self);
            self->dirty = false;
        }
        return powf(self->value * 0.00004f, 0.33333f);
    }
    return 1.0f;
}
}   // namespace f4m_141c593e0

// @f4 0x141c59440
namespace f4m_141c59440 {
extern "C" float powf(float, float);

class NiPSysMeshEmitter
{
    char pad0[0x98];
protected:
    bool bGeomListChanged;            // 0xA0
    float fSurfaceArea;               // 0xA4
    bool bUseEmitterSizeAdjustments;  // 0xA8
    void RecomputeCDFs();
    virtual float QRadiusMultiplier();
};

// src: PC_PDB_2019 0x141c59440
float NiPSysMeshEmitter::QRadiusMultiplier()
{
    if (bUseEmitterSizeAdjustments)
    {
        if (bGeomListChanged)
        {
            RecomputeCDFs();
            bGeomListChanged = false;
        }

        return powf(fSurfaceArea * 4e-5f, 0.33333f);
    }

    return 1.0f;
}
}   // namespace f4m_141c59440

// @f4 0x141c594a0
namespace f4m_141c594a0 {
struct Mesh_141c594a0
{
    char pad000[0x140];
    void* data;                 // 0x140
};

struct Slot_141c594a0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class NiPSysMeshEmitter_141c594a0
{
public:
    void FUN_141c594a0(void* a, void* b);

    void FUN_141c595a0(Mesh_141c594a0* mesh, Slot_141c594a0* slot, void* a, void* b);
    void FUN_141c59ce0(Mesh_141c594a0* mesh, void* a, void* b);
    void FUN_141c59e00(Mesh_141c594a0* mesh, Slot_141c594a0* slot, void* a, void* b);
    void FUN_141c5a0e0();

    char pad000[0x70];
    void* source;               // 0x70
    char pad078[0x10];
    Slot_141c594a0* slots;      // 0x88
    char pad090[0x10];
    uint8_t dirty;              // 0xa0
    char pad0a1[0x17];
    Mesh_141c594a0** meshes;    // 0xb8
    char pad0c0[4];
    uint16_t meshCount;         // 0xc4
    char pad0c6[0x1e];
    uint32_t mode;              // 0xe4
};

uint32_t FUN_141c5ab70(void* source, uint32_t count);

void NiPSysMeshEmitter_141c594a0::FUN_141c594a0(void* a, void* b)
{
    uint32_t count = meshCount;
    if (count)
    {
        if (dirty)
        {
            FUN_141c5a0e0();
            dirty = 0;
        }
        uint32_t index = FUN_141c5ab70(source, count);
        if (index < meshCount)
        {
            Mesh_141c594a0* mesh = meshes[index];
            if (mesh)
            {
                void* data = mesh->data;
                switch (mode)
                {
                case 1:
                case 3:
                    if (data)
                        FUN_141c59e00(mesh, &slots[index], a, b);
                    else
                        FUN_141c595a0(mesh, &slots[index], a, b);
                    break;
                case 2:
                case 4:
                    break;
                default:
                    if (data)
                        FUN_141c59ce0(mesh, a, b);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_141c594a0
