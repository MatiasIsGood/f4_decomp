// src/f4staging/f4blk_141be0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x141be1000
namespace f4m_141be1000 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141be1000(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141be1000(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141be1000

// @f4 0x141be1030
namespace f4m_141be1030 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141be1030(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141be1030(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141be1030

// @f4 0x141be1060
namespace f4m_141be1060 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141be1060(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141be1060(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141be1060

// @f4 0x141be1100
namespace f4m_141be1100 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCollisionData;

void FUN_141be03c0(NiCollisionData* object);  // NiCollisionData's destructor

// src: RTTI (slot 0 of NiCollisionData's vtable, .?AVNiCollisionData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCollisionData* object, unsigned int flags)
{
    FUN_141be03c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141be1100

// @f4 0x141be1180
namespace f4m_141be1180 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a730;

class NiCollisionData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiCollisionData::GetRTTI() const
{
    return &DAT_145c0a730;
}
}   // namespace f4m_141be1180

// @f4 0x141be1190
namespace f4m_141be1190 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Float3
{
    float x;
    float y;
    float z;
};

struct Object
{
    Float3 FUN_141be1190();
};

Float3 Object::FUN_141be1190()
{
    Float3 result;
    result.x = DAT_145c08da0;
    result.y = DAT_145c08da4;
    result.z = DAT_145c08da8;
    return result;
}
}   // namespace f4m_141be1190

// @f4 0x141be11c0
namespace f4m_141be11c0 {
// lea rax, [rcx + 0x24]. // src: reasoned name

void* FUN_141be11c0(void* self)
{
    return (char*)self + 0x24;
}
}   // namespace f4m_141be11c0

// @f4 0x141be11d0
namespace f4m_141be11d0 {
struct UnkObject {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
    uint8_t unk71;
};

void FUN_141be11d0(UnkObject* self) {
    self->unk71 = 1;
}
}   // namespace f4m_141be11d0

// @f4 0x141be11e0
namespace f4m_141be11e0 {
struct UnkObject {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void FUN_141be11e0(UnkObject* self) {
    self->unk70 = 1;
}
}   // namespace f4m_141be11e0

// @f4 0x141be11f0
namespace f4m_141be11f0 {
struct Object_141be11f0
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

// Sets the 32-bit field at offset 0x34.
void FUN_141be11f0(Object_141be11f0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141be11f0

// @f4 0x141be1200
namespace f4m_141be1200 {
struct Self141be1200 {
    void* f000;
    float value;
};

// src: reasoned - float accessor at offset 0x8
void FUN_141be1200(Self141be1200* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141be1200

// @f4 0x141be1210
namespace f4m_141be1210 {
struct Object_141be1210
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Sets the 32-bit field at offset 0x30.
void FUN_141be1210(Object_141be1210* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141be1210

// @f4 0x141be1220
namespace f4m_141be1220 {
// src: REASONED copies the observed fields in order.
void CopyDword0To1CAnd4To20And8To24(uint32_t* dest, const uint32_t* src) {
    dest[7] = src[0];
    dest[8] = src[1];
    dest[9] = src[2];
}
}   // namespace f4m_141be1220

// @f4 0x141be1240
namespace f4m_141be1240 {
// src: PDB 1.10.155 (members, TestIntersect)
class NiBound
{
public:
    static bool TestIntersect(float fTime, const NiBound& kB0, const NiPoint3& kV0, const NiBound& kB1,
                              const NiPoint3& kV1);

    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (TestIntersect)
class NiBoundingVolume
{
public:
    static bool TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0,
                              const NiBoundingVolume& kBV1, const NiPoint3& kVel1);
};

// NiBoundingVolume::ConvertToSphereBV_Fast (src: PDB 1.10.155), which the shared map does not name: a sphere
// bounding volume for the bound
NiBoundingVolume* FUN_141bf38d0(const NiBound& kBound);

// src: PDB 1.10.155 (member)
template <class Pointee>
class NiPointer
{
public:
    operator Pointee*() const { return m_pObject; }

private:
    Pointee* m_pObject;
};

// src: PDB 1.10.155 (class): only its size is known here
class NiCollisionObject
{
private:
    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (base, members, GetModelSpaceABV, GetWorldSpaceABV, GetWorldVelocity)
class NiCollisionData : public NiCollisionObject
{
public:
    NiBoundingVolume* GetModelSpaceABV() const { return m_pkModelABV; }
    NiBoundingVolume* GetWorldSpaceABV() const { return m_pkWorldABV; }
    const NiPoint3& GetWorldVelocity() const { return m_kWorldVelocity; }

private:
    NiPoint3 m_kLocalVelocity;
    NiPoint3 m_kWorldVelocity;
    uint8_t unknown030[0x8];
    NiBoundingVolume* m_pkModelABV;
    NiBoundingVolume* m_pkWorldABV;
};

// src: PDB 1.10.155 (members, GetWorldBound, GetCollisionObject): only the world bound and the collision object are
// used here
class NiAVObject
{
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }
    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown000[0xB0];
    NiBound m_kWorldBound;
    uint8_t unknown0C0[0x40];
    NiPointer<NiCollisionObject> m_spCollisionObject;
};

namespace NiCollisionUtils
{
    // Whether the bounding volumes of pkObj1 and pkObj2 meet within fTime: each object's own world volume where it has
    // one, otherwise a sphere around its world bound; when neither has one, the world bounds themselves.
    bool BoundingVolumeTestIntersect(float fTime, NiAVObject* pkObj1, NiAVObject* pkObj2)
    {
        NiCollisionData* firstData = static_cast<NiCollisionData*>(pkObj1->GetCollisionObject());
        NiCollisionData* secondData = static_cast<NiCollisionData*>(pkObj2->GetCollisionObject());

        if (!firstData || !secondData)
        {
            return false;
        }

        if (firstData->GetModelSpaceABV())
        {
            if (secondData->GetModelSpaceABV())
            {
                return NiBoundingVolume::TestIntersect(fTime, *firstData->GetWorldSpaceABV(),
                                                       firstData->GetWorldVelocity(), *secondData->GetWorldSpaceABV(),
                                                       secondData->GetWorldVelocity());
            }
            else
            {
                return NiBoundingVolume::TestIntersect(fTime, *firstData->GetWorldSpaceABV(),
                                                       firstData->GetWorldVelocity(),
                                                       *FUN_141bf38d0(pkObj2->GetWorldBound()),
                                                       secondData->GetWorldVelocity());
            }
        }
        else
        {
            if (secondData->GetModelSpaceABV())
            {
                return NiBoundingVolume::TestIntersect(fTime, *FUN_141bf38d0(pkObj1->GetWorldBound()),
                                                       firstData->GetWorldVelocity(), *secondData->GetWorldSpaceABV(),
                                                       secondData->GetWorldVelocity());
            }
            else
            {
                return NiBound::TestIntersect(fTime, pkObj1->GetWorldBound(), firstData->GetWorldVelocity(),
                                              pkObj2->GetWorldBound(), secondData->GetWorldVelocity());
            }
        }
    }
}
}   // namespace f4m_141be1240

// @f4 0x141be1360
namespace f4m_141be1360 {
struct NiBound {
    NiPoint3 center;
    float radius;
};
struct NiBoundingVolume;
struct NiCollisionData {
    char collisionState[0x24];
    NiPoint3 worldVelocity;
    char boundsState[8];
    NiBoundingVolume* modelVolume;
    NiBoundingVolume* worldVolume;
};
struct NiAVObject {
    char transformState[0xb0];
    NiBound worldBound;
    char sceneState[0x40];
    NiCollisionData* collision;
};

extern NiBoundingVolume* FUN_141bf38d0(const NiBound&);
extern bool FUN_141bf3690(float, const NiBoundingVolume&, const NiPoint3&,
                          const NiBoundingVolume&, const NiPoint3&, float&, NiPoint3&,
                          bool, NiPoint3&, NiPoint3&);
extern bool FUN_141bb2160(float, const NiBound&, const NiPoint3&,
                          const NiBound&, const NiPoint3&, float&, NiPoint3&,
                          bool, NiPoint3&, NiPoint3&);

bool FUN_141be1360(float maxTime, NiAVObject* first, NiAVObject* second,
                   float& contactTime, NiPoint3& point, bool wantNormals,
                   NiPoint3& firstNormal, NiPoint3& secondNormal) {
    NiCollisionData* a = first->collision;
    NiCollisionData* b = second->collision;
    if (!a || !b)
        return false;
    if (a->modelVolume) {
        if (b->modelVolume) {
            const NiBoundingVolume* volumeA = a->worldVolume;
            const NiBoundingVolume* volumeB = b->worldVolume;
            return FUN_141bf3690(maxTime, *volumeA, a->worldVelocity, *volumeB, b->worldVelocity,
                                contactTime, point, wantNormals, firstNormal, secondNormal);
        }
        const NiBoundingVolume* volumeA = a->worldVolume;
        return FUN_141bf3690(maxTime, *volumeA, a->worldVelocity, *FUN_141bf38d0(second->worldBound), b->worldVelocity,
                                contactTime, point, wantNormals, firstNormal, secondNormal);
    }
    if (b->modelVolume) {
        const NiBoundingVolume* volumeB = b->worldVolume;
        return FUN_141bf3690(maxTime, *FUN_141bf38d0(first->worldBound), a->worldVelocity, *volumeB, b->worldVelocity,
                                contactTime, point, wantNormals, firstNormal, secondNormal);
    }
    return FUN_141bb2160(maxTime, first->worldBound, a->worldVelocity,
                        second->worldBound, b->worldVelocity,
                        contactTime, point, wantNormals, firstNormal, secondNormal);
}
}   // namespace f4m_141be1360

// @f4 0x141be1580
namespace f4m_141be1580 {
class NiAVObject;

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // +0x00
    NiPoint3 m_Translate;  // +0x30
    float m_fScale;        // +0x3c
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject
{
public:
    virtual ~NiObject();
    uint32_t m_uiRefCount;  // +0x08
};

class NiCollisionObject : public NiObject
{
public:
    NiAVObject* m_pkSceneObject;  // +0x10
};

class NiCollisionData : public NiCollisionObject
{
public:
    NiPoint3 m_kLocalVelocity;   // +0x18
    NiPoint3 m_kWorldVelocity;   // +0x24
    uint32_t m_ePropagationMode; // +0x30
    uint32_t m_eCollisionMode;   // +0x34
    void* m_pkModelABV;          // +0x38
    void* m_pkWorldABV;          // +0x40
    void* m_pfnCollideCallback;  // +0x48
    void* m_pvCollideCallbackData; // +0x50
    void* m_pkMesh;              // +0x58
    NiPoint3* m_pkWorldVertex;   // +0x60
    NiPoint3* m_pkWorldNormal;   // +0x68
    uint16_t m_usNumVertices;    // +0x70
    uint16_t m_usTriangleCount;  // +0x72
    uint16_t m_usActiveTriangleCount; // +0x74

    unsigned short GetActiveTriangleCount() const { return m_usActiveTriangleCount; }
    const NiPoint3& GetWorldVelocity() const { return m_kWorldVelocity; }
    bool GetWorldTriangle(unsigned short usTriangle, NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2);
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;     // +0x10
    void* m_spControllers;   // +0x18
    void* m_ppkExtra;        // +0x20
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                       // +0x28
    NiTransform m_kLocal;                     // +0x30
    NiTransform m_kWorld;                     // +0x70
    NiBound m_kWorldBound;                    // +0xb0
    NiTransform m_kPreviousWorld;             // +0xc0
    NiCollisionObject* m_spCollisionObject;   // +0x100
    uint64_t m_uFlags;                        // +0x108
    uint64_t uiUserData;                      // +0x110
    float fFadeAmount;                        // +0x118
    uint8_t eMultType;                        // +0x11c
    uint8_t cMeshLODFadingLevel;              // +0x11d
    uint8_t ucCurrentMeshLODLevel;            // +0x11e
    uint8_t ucPreviousMeshLODLevel;           // +0x11f

    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }
};

class NiTriIntersect
{
public:
    NiTriIntersect(NiPoint3* apkP[3], const NiPoint3& rkV0, NiPoint3* apkQ[3], const NiPoint3& rkV1);
    bool Test(float fTMax);

    float m_afState[152];  // intersection workspace, layout not recovered
};

namespace NiCollisionGroup
{
    enum { CONTINUE_COLLISIONS = 0 };
}

namespace NiCollisionUtils
{
int TriTriTestIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool& bCollision);

// src: PC_PDB_2019 0x141be1580
int TriTriTestIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool& bCollision)
{
    NiCollisionData* pkData1 = (NiCollisionData*)pkGeom1->GetCollisionObject();
    NiCollisionData* pkData2 = (NiCollisionData*)pkGeom2->GetCollisionObject();
    if (!pkData1 || !pkData2)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    unsigned short usTris1 = pkData1->GetActiveTriangleCount();
    unsigned short usTris2 = pkData2->GetActiveTriangleCount();

    for (unsigned short i1 = 0; i1 < usTris1; i1++)
    {
        for (unsigned short i2 = 0; i2 < usTris2; i2++)
        {
            NiPoint3* apkP[3];
            if (!pkData1->GetWorldTriangle(i1, apkP[0], apkP[1], apkP[2]))
                continue;

            NiPoint3* apkQ[3];
            if (!pkData2->GetWorldTriangle(i2, apkQ[0], apkQ[1], apkQ[2]))
                continue;

            NiTriIntersect kTI(apkP, pkData1->GetWorldVelocity(), apkQ, pkData2->GetWorldVelocity());
            if (kTI.Test(fTime))
            {
                bCollision = true;
                return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}
}   // namespace f4m_141be1580

// @f4 0x141be16f0
namespace f4m_141be16f0 {
class NiAVObject;

class NiCollisionGroup
{
public:
    enum
    {
        CONTINUE_COLLISIONS = 0,
        TERMINATE_COLLISIONS = 1,
        BREAKOUT_COLLISIONS = 2
    };

    class Intersect
    {
    public:
        NiAVObject* pkRoot0;      // +0x0
        NiAVObject* pkRoot1;      // +0x8
        NiAVObject* pkObj0;       // +0x10
        NiAVObject* pkObj1;       // +0x18
        float fTime;              // +0x20
        NiPoint3 kPoint;          // +0x24
        NiPoint3 kNormal0;        // +0x30
        NiPoint3 kNormal1;        // +0x3c
        const NiPoint3** appkTri1; // +0x48
        const NiPoint3** appkTri2; // +0x50
    };
};

class NiCollisionObject;

class NiCollisionData
{
public:
    enum PropagationMode
    {
        PROPAGATE_ON_SUCCESS,
        PROPAGATE_ON_FAILURE,
        PROPAGATE_ALWAYS,
        PROPAGATE_NEVER
    };

    bool GetWorldTriangle(unsigned short usTriangle, NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2);
    int FindCollisionProcessing(NiCollisionGroup::Intersect& kIntr, PropagationMode ePropagationMode1,
        PropagationMode ePropagationMode2);

    void* vtbl;                       // +0x0
    uint32_t m_uiRefCount;            // +0x8
    NiAVObject* m_pkSceneObject;      // +0x10
    uint64_t unk18;
    uint32_t unk20;
    NiPoint3 m_kWorldVelocity;        // +0x24
    PropagationMode m_ePropagationMode; // +0x30
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;
    unsigned short m_usTriangles;     // +0x74
};

template <class T> class NiPointer
{
public:
    T* m_pObject;
};

class NiAVObject
{
public:
    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    NiPointer<NiCollisionObject> m_spCollisionObject; // +0x100
};

class NiTriIntersect
{
public:
    NiTriIntersect(NiPoint3** const apkP, const NiPoint3& kV0, NiPoint3** const apkQ, const NiPoint3& kV1);
    bool Find(float fTMax, float& fTime, NiPoint3& kIntr, bool bCalcNormals, NiPoint3* pkNormal0,
        NiPoint3* pkNormal1);

    uint8_t m_aucData[0x260];
};

namespace NiCollisionUtils
{
int TriTriFindIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool bCalcNormals,
    NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

// src: PC_PDB_2019 0x141be16f0
int NiCollisionUtils::TriTriFindIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool bCalcNormals,
    NiCollisionGroup::Intersect& kIntr, bool& bCollision)
{
    NiCollisionData* pkData1 = (NiCollisionData*)pkGeom1->m_spCollisionObject.m_pObject;
    NiCollisionData* pkData2 = (NiCollisionData*)pkGeom2->m_spCollisionObject.m_pObject;
    if (!pkData1 || !pkData2)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    unsigned short usTris1 = pkData1->m_usTriangles;
    unsigned short usTris2 = pkData2->m_usTriangles;
    for (unsigned short i1 = 0; i1 < usTris1; i1++)
    {
        for (unsigned short i2 = 0; i2 < usTris2; i2++)
        {
            NiPoint3* apkP[3];
            if (!pkData1->GetWorldTriangle(i1, apkP[0], apkP[1], apkP[2]))
                continue;

            NiPoint3* apkQ[3];
            if (!pkData2->GetWorldTriangle(i2, apkQ[0], apkQ[1], apkQ[2]))
                continue;

            NiTriIntersect kTI(apkP, pkData1->m_kWorldVelocity, apkQ, pkData2->m_kWorldVelocity);
            if (kTI.Find(fTime, kIntr.fTime, kIntr.kPoint, bCalcNormals, &kIntr.kNormal0, &kIntr.kNormal1))
            {
                kIntr.appkTri1 = (const NiPoint3**)apkP;
                kIntr.appkTri2 = (const NiPoint3**)apkQ;
                bCollision = true;

                int iRet = pkData1->FindCollisionProcessing(kIntr, pkData1->m_ePropagationMode,
                    pkData2->m_ePropagationMode);
                if (iRet == NiCollisionGroup::TERMINATE_COLLISIONS)
                    return NiCollisionGroup::TERMINATE_COLLISIONS;
                if (iRet == NiCollisionGroup::BREAKOUT_COLLISIONS)
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}   // namespace f4m_141be16f0

// @f4 0x141be18d0
namespace f4m_141be18d0 {
struct CollisionPoint {
  float x, y, z;
  void set(const CollisionPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct CollisionTransform {
  struct Row {
    float x, y, z, w;
    void set(const Row &v) {
      x = v.x;
      y = v.y;
      z = v.z;
      w = v.w;
    }
  };
  Row rotation[3];
  CollisionPoint translate;
  float scale;
  CollisionTransform() : scale(1.0f) {}
  void set(const CollisionTransform &other) {
    rotation[0].set(other.rotation[0]);
    rotation[1].set(other.rotation[1]);
    rotation[2].set(other.rotation[2]);
    translate.set(other.translate);
    scale = other.scale;
  }
};
struct CollisionVolume;
struct VolumeMethods {
  void (*precedingMethods[5])();
  void (*update)(CollisionVolume *, CollisionVolume *,
                 const CollisionTransform &);
};
struct CollisionVolume {
  const VolumeMethods *methods;
};
struct CollisionData {
  char baseFields[0x24];
  CollisionPoint velocity;
  int propagation;
  unsigned mode;
  CollisionVolume *modelVolume, *worldVolume;
  char geometry[0x18];
  void *vertices;
  char vertexInfo[0xc];
  unsigned short triangleCount;
};
struct SceneObject {
  char baseFields[0x70];
  CollisionTransform world;
  char properties[0x50];
  CollisionData *collision;
};
struct TriangleView {
  const CollisionPoint *a, *b, *c;
};
extern void FUN_141be04b0(CollisionData *);
extern void FUN_141be04c0(CollisionData *);
extern bool FUN_141be0d40(CollisionData *, unsigned short,
                          const CollisionPoint *&, const CollisionPoint *&,
                          const CollisionPoint *&);
extern bool FUN_141bf37f0(float, CollisionVolume *, const CollisionPoint &,
                          const CollisionPoint *, const CollisionPoint *,
                          const CollisionPoint *, const CollisionPoint &);
extern int FUN_141be0930(CollisionData *, int, int);

bool FUN_141be18d0(float step, SceneObject *first, SceneObject *second,
                  bool &hit) {
  CollisionData *firstData = first->collision;
  CollisionData *secondData = second->collision;
  CollisionData *mesh;
  CollisionData *solid;
  CollisionTransform world;
  if (firstData->mode > 1) {
    mesh = secondData;
    solid = firstData;
    world.set(first->world);
  } else {
    mesh = firstData;
    solid = secondData;
    world.set(second->world);
  }
  if (!solid->modelVolume)
    return false;
  if (!mesh->vertices)
    FUN_141be04b0(mesh);
  FUN_141be04c0(mesh);
  CollisionVolume *volume = solid->worldVolume;
  volume->methods->update(volume, solid->modelVolume, world);
  int count = mesh->triangleCount;
  for (unsigned short index = 0; index < count; ++index) {
    TriangleView triangle;
    if (FUN_141be0d40(mesh, index, triangle.a, triangle.b, triangle.c) &&
        FUN_141bf37f0(step, volume, solid->velocity, triangle.a, triangle.b,
                      triangle.c, mesh->velocity)) {
      hit = true;
      int action =
          FUN_141be0930(mesh, mesh->propagation, solid->propagation);
      if (action == 1)
        return true;
    }
  }
  return false;
}
}   // namespace f4m_141be18d0

// @f4 0x141be1be0
namespace f4m_141be1be0 {
struct CollisionPoint {
  float x, y, z;
  void set(const CollisionPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct CollisionTransform {
  struct Row {
    float x, y, z, w;
    void set(const Row &v) {
      x = v.x;
      y = v.y;
      z = v.z;
      w = v.w;
    }
  };
  Row rotation[3];
  CollisionPoint translate;
  float scale;
  CollisionTransform() : scale(1.0f) {}
  void set(const CollisionTransform &other) {
    rotation[0].set(other.rotation[0]);
    rotation[1].set(other.rotation[1]);
    rotation[2].set(other.rotation[2]);
    translate.set(other.translate);
    scale = other.scale;
  }
};
struct CollisionVolume;
struct VolumeMethods {
  void (*precedingMethods[5])();
  void (*update)(CollisionVolume *, CollisionVolume *,
                 const CollisionTransform &);
};
struct CollisionVolume {
  const VolumeMethods *methods;
};
struct CollisionData {
  char baseFields[0x24];
  CollisionPoint velocity;
  int propagation;
  unsigned mode;
  CollisionVolume *modelVolume, *worldVolume;
  char geometry[0x18];
  void *vertices;
  char vertexInfo[0xc];
  unsigned short triangleCount;
};
struct SceneObject {
  char baseFields[0x70];
  CollisionTransform world;
  char properties[0x50];
  CollisionData *collision;
};
struct TriangleView {
  const CollisionPoint *a, *b, *c;
};
struct CollisionResult {
  char objects[0x20];
  float time;
  CollisionPoint point, normalA, normalB;
  TriangleView *triangleA, *triangleB;
};
extern void FUN_141be04b0(CollisionData *);
extern void FUN_141be04c0(CollisionData *);
extern bool FUN_141be0d40(CollisionData *, unsigned short,
                          const CollisionPoint *&, const CollisionPoint *&,
                          const CollisionPoint *&);
extern bool FUN_141bf3850(float, CollisionVolume *, const CollisionPoint &,
                          const CollisionPoint *, const CollisionPoint *,
                          const CollisionPoint *, const CollisionPoint &,
                          float &, CollisionPoint &, bool, CollisionPoint &,
                          CollisionPoint &);
extern int FUN_141be0720(CollisionData *, CollisionResult &, int, int);

int FUN_141be1be0(float step, SceneObject *first, SceneObject *second,
                  bool normals, CollisionResult &result, bool &hit) {
  CollisionData *firstData = first->collision;
  CollisionData *secondData = second->collision;
  CollisionData *mesh;
  CollisionData *solid;
  CollisionTransform world;
  if (firstData->mode > 1) {
    mesh = secondData;
    solid = firstData;
    world.set(first->world);
  } else {
    mesh = firstData;
    solid = secondData;
    world.set(second->world);
  }
  if (!solid->modelVolume)
    return 0;
  if (!mesh->vertices)
    FUN_141be04b0(mesh);
  FUN_141be04c0(mesh);
  CollisionVolume *volume = solid->worldVolume;
  volume->methods->update(volume, solid->modelVolume, world);
  int count = mesh->triangleCount;
  for (unsigned short index = 0; index < count; ++index) {
    TriangleView triangle;
    if (FUN_141be0d40(mesh, index, triangle.a, triangle.b, triangle.c) &&
        FUN_141bf3850(step, volume, solid->velocity, triangle.a, triangle.b,
                      triangle.c, mesh->velocity, result.time, result.point,
                      normals, result.normalA, result.normalB)) {
      if (mesh == firstData)
        result.triangleA = &triangle;
      else
        result.triangleB = &triangle;
      hit = true;
      int action =
          FUN_141be0720(mesh, result, mesh->propagation, solid->propagation);
      if (action == 1)
        return 1;
      if (action == 2)
        break;
    }
  }
  return 0;
}
}   // namespace f4m_141be1be0

// @f4 0x141be1f50
namespace f4m_141be1f50 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    float SqrLength() const { return x * x + y * y + z * z; }
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject {
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    unsigned char m_stateBeforeWorldBound[0xb0];
    NiBound m_kWorldBound;
};

namespace NiCollisionUtils {
    bool FindBoundIntersect(NiAVObject* object, const NiPoint3& origin, const NiPoint3& direction);
}

// src: PC_PDB_2019 0x141be1f50
bool NiCollisionUtils::FindBoundIntersect(NiAVObject* object, const NiPoint3& origin,
                                          const NiPoint3& direction)
{
    const NiBound& bound = object->GetWorldBound();
    const NiPoint3 offset = origin - bound.m_kCenter;
    const float distance = offset.SqrLength() - bound.m_fRadius * bound.m_fRadius;
    if (!(distance > 0.0f))
        return true;

    const float projection = direction.Dot(offset);
    if (projection >= 0.0f)
        return false;
    return projection * projection >= direction.SqrLength() * distance;
}
}   // namespace f4m_141be1f50
