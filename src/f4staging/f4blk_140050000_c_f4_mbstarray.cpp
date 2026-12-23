// src/f4staging/f4blk_140050000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include <new>

// @f4 0x14005c490
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14005c490 {
#define BSTARRAY_SPECIAL_MEMBERS

// The engine heap allocation of the classes' operator new.
static inline void* AllocateFromManager(unsigned __int64 size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 (Havok hknp types: the members this function uses)
class hknpShape : public hkReferencedObject {
};

struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };
enum hknpBodySpuFlags { HKNP_BODY_SPU_FLAG_NONE = 0 };

class hknpBodyCinfo {
public:
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkFlags<hknpBodySpuFlags, hkUint8> m_spuFlags;
    hkRefPtr<hkReferencedObject> m_localFrame;
};

class hknpMaterial {
public:
    hknpMaterial();
    hknpMaterial(const hknpMaterial& other);

    void setDynamicFriction(hkReal friction) { m_dynamicFriction.setReal<false>(friction); }

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUint8 m_triggerManifoldTolerance;
    hkUint16 m_pad12;
    hkHalf m_dynamicFriction;
    char materialState[0x38];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

// src: PC_PDB_2019 (bhkPhysicsSystem, 0x28 bytes)
class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

// src: PC_PDB_2019 (bhkNPCollisionObject, 0x30 bytes): a reference-counted Gamebryo object
class bhkNPCollisionObject : public NiRefObject {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);

    char objectState[0x20];
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members used here, as in the verified AppendTo 0x14021f2b0)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) const { return static_cast<T*>(this->data)[index]; }
    unsigned Size() const { return this->size; }

    // Adds an item built from arg (the array converts it after making room).
    template <class Arg>
    unsigned int Add(const Arg& arg)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->data) + uiIndex) T(arg);
        return uiIndex;
    }

private:
    // src: PC_PDB_2019 (BSTArray::AddUninitialized(), private, no arguments)
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};

extern __declspec(align(16)) const __m128 DAT_1458cf180;    // the game-to-Havok scale, in every lane
extern __declspec(align(16)) const __m128 DAT_142c49380;    // the x, y, z lane mask
extern float DAT_1458cf164;                                 // the heightfield rotation angle
// src: PC_PDB_2019 (NiPoint3A, the 16-byte aligned point; the private copy is aligned as the game's temporaries are)
__declspec(align(16)) class NiPoint3A {
public:
    NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    // The point in Havok units, w cleared.  src: reasoned name
    hkVector4f ToHavok() const
    {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), DAT_1458cf180), DAT_142c49380);
        return result;
    }
    float x, y, z;
};

// src: PC_PDB_2019 (CellHfCollision; CreateData: the members this function reads)
class CellHfCollision : public NiRefObject {
public:
    struct CreateData {
        char unk00[0xc];
        NiPoint3 origin;
        float fSizeX;
        float fSizeY;
        char unk20[0x24];
        float fFriction;
        unsigned uiFilterInfo;
    };

    void AddCollisionObjForShape(BSTArray<hkRefPtr<const hknpShape> >& arspShapeA, const CreateData& arData);

    BSTArray<NiPointer<bhkNPCollisionObject> > CollisionA;
};

// src: PC_PDB_2019 0x14005c490
void CellHfCollision::AddCollisionObjForShape(BSTArray<hkRefPtr<const hknpShape> >& arspShapeA, const CreateData& arData)
{
    hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);

    hknpBodyCinfo bodyCInfo;
    bodyCInfo.m_collisionFilterInfo = arData.uiFilterInfo;
    bodyCInfo.m_motionId = hknpMotionId::invalid();

    hknpMaterial mat;
    mat.setDynamicFriction(arData.fFriction);
    data->m_materials.pushBack(mat);

    for (unsigned i = 0; i < arspShapeA.Size(); ++i) {
        hknpBodyCinfo geomCInfo(bodyCInfo);
        if (arspShapeA[i]) {
            geomCInfo.m_collisionFilterInfo = 0x10011;
            geomCInfo.m_motionId = hknpMotionId::invalid();
            geomCInfo.m_shape = arspShapeA[i];
            data->m_materials.expandOne();
            data->m_referencedObjects.pushBack(arspShapeA[i].val());
            data->m_bodyCinfos.pushBack(geomCInfo);
            CollisionA.Add(new bhkNPCollisionObject(i, *system));
        }
    }

    float halfAngle = DAT_1458cf164 * 0.5f;
    float s = sinf(halfAngle);
    float c = cosf(halfAngle);
    float y = 0.0f;
    unsigned index = 0;
    for (unsigned row = 0; row < 2; ++row) {
        float x = -arData.fSizeX;
        for (unsigned column = 0; column < 2; ++column) {
            hknpBodyCinfo& body = data->m_bodyCinfos[index++];
            if (body.m_shape) {
                NiPoint3A pos(arData.origin);
                pos.x += x;
                pos.y += y;
                body.m_position = pos.ToHavok();
                body.m_orientation(0) = s;
                body.m_orientation(1) = 0.0f;
                body.m_orientation(2) = 0.0f;
                body.m_orientation(3) = c;
            }
            x += arData.fSizeX;
        }
        y += arData.fSizeY;
    }
    data->removeReference();
}
}   // namespace f4m_14005c490
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
