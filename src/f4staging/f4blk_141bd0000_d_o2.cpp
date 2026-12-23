// src/f4staging/f4blk_141bd0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141bdd000
namespace f4m_141bdd000 {
class NiNode;
class NiRTTI;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiTransform { float m_rotation[3][4]; NiPoint3 m_translation; float m_scale; };
struct NiBound { NiPoint3 m_center; float m_radius; };

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class NiCollisionGroup {
public:
    class Record {
    public:
        enum Propagation { ON_SUCCESS, ON_FAILURE, ALWAYS, NEVER };

        Record(NiAVObject* root, NiAVObject* object, int depth, int maxDepth)
            : m_pkRoot(root), m_pkObject(object), m_iDepth(depth), m_iMaxDepth(maxDepth)
        {
            m_bPropagated = false;
            m_ePropagation = ALWAYS;
        }

        bool m_bPropagated;
        Propagation m_ePropagation;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iDepth;
        int m_iMaxDepth;
    };
};

namespace NiCollisionTraversals {
int TestCollisions(float time, NiCollisionGroup::Record& record0, NiCollisionGroup::Record& record1, bool& collision);

// src: PC_PDB_2019 0x141bdd000
int TestCollisionsForRecord1(NiNode* node, float time, NiCollisionGroup::Record& record0,
                             NiCollisionGroup::Record& record1, bool& collision)
{
    const unsigned int count = node->GetArrayCount();
    for (unsigned int index = 0; index < count; ++index) {
        NiAVObject* child = node->GetAt(index);
        if (child) {
            NiCollisionGroup::Record childRecord(record1.m_pkRoot, child, record1.m_iDepth, record1.m_iMaxDepth);
            if (TestCollisions(time, record0, childRecord, collision) == 1)
                return 1;
        }
    }
    return 0;
}
}
}   // namespace f4m_141bdd000

// @f4 0x141bdd0e0
namespace f4m_141bdd0e0 {
class NiAVObject;

class NiCollisionGroup {
public:
    class Record {
    public:
        enum Propagation { ON_SUCCESS, ON_FAILURE, ALWAYS, NEVER };

        bool m_bPropagated;
        Propagation m_ePropagation;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iDepth;
        int m_iMaxDepth;
    };
};

class NiCollisionData {
public:
    enum CollisionTest {
        OBB_VS_OBB,
        OBB_VS_TRI,
        OBB_VS_ABV,
        OBB_VS_NIBOUND,
        TRI_VS_TRI,
        TRI_VS_ABV,
        TRI_VS_NIBOUND,
        ABV_VS_ABV,
        ABV_VS_NIBOUND,
        NIBOUND_VS_NIBOUND
    };

    static CollisionTest GetCollisionTestType(NiAVObject* object0, NiAVObject* object1);
};

namespace NiCollisionUtils {
bool TriToBndVolTestIntersect(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);
}

namespace NiCollisionTraversals {
int Test_NIBOUNDvsNIBOUND(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);
bool Test_OBBvsOBB(float time, NiAVObject* object0, NiAVObject* object1, NiCollisionGroup::Record& record0,
                   NiCollisionGroup::Record& record1);
bool Test_OBBvsTRI(float time, NiAVObject* object0, NiAVObject* object1, NiCollisionGroup::Record& record0,
                   NiCollisionGroup::Record& record1);
int Test_OBBvsABV(float time, NiAVObject* object0, NiAVObject* object1, NiCollisionGroup::Record& record0,
                  NiCollisionGroup::Record& record1, bool& collision);
int Test_TRIvsTRI(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);
int Test_ABVvsABV(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);

// src: PC_PDB_2019 0x141bdd0e0
int TestHandleCollisions(float time, NiCollisionGroup::Record& record0, NiCollisionGroup::Record& record1,
                         bool& collision)
{
    NiAVObject* object0 = record0.m_pkObject;
    NiAVObject* object1 = record1.m_pkObject;
    switch (NiCollisionData::GetCollisionTestType(object0, object1)) {
    case NiCollisionData::NIBOUND_VS_NIBOUND:
    case NiCollisionData::OBB_VS_NIBOUND:
    case NiCollisionData::ABV_VS_NIBOUND:
        return Test_NIBOUNDvsNIBOUND(time, object0, object1, collision);
    case NiCollisionData::OBB_VS_OBB:
        if (Test_OBBvsOBB(time, object0, object1, record0, record1))
            collision = true;
        return 1;
    case NiCollisionData::OBB_VS_TRI:
        if (Test_OBBvsTRI(time, object0, object1, record0, record1))
            collision = true;
        return 1;
    case NiCollisionData::OBB_VS_ABV:
        return Test_OBBvsABV(time, object0, object1, record0, record1, collision);
    case NiCollisionData::TRI_VS_TRI:
        return Test_TRIvsTRI(time, object0, object1, collision);
    case NiCollisionData::TRI_VS_ABV:
    case NiCollisionData::TRI_VS_NIBOUND:
        return NiCollisionUtils::TriToBndVolTestIntersect(time, object0, object1, collision);
    case NiCollisionData::ABV_VS_ABV:
        return Test_ABVvsABV(time, object0, object1, collision);
    default:
        return 0;
    }
}
}
}   // namespace f4m_141bdd0e0

// @f4 0x141bdd240
namespace f4m_141bdd240 {
// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionTraversals.cpp:1016-1149
// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionGroup.h:82-112, CoreLibs/NiCollision/NiCollisionData.h:77-97
// src: PC_PDB_2019 0x141bdd240 NiCollisionTraversals::PropagateCollisions

class NiAVObject;
class NiNode;
class NiCollisionObject;
class NiTimeController;
class NiBoundingVolume;
class NiOBBRoot;
class NiRTTI;

// src: PC_PDB_2019 NiPointer<T> (T* m_pObject)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> > (NiTArray layout: m_pBase at +8, m_usSize at +18)
// src: Gamebryo 2.6 CoreLibs/NiMain/NiTArray.h, CoreLibs/NiMain/NiTArray.inl:43,135
template <class T>
class NiTObjectArray
{
public:
    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* m_pad00;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// Virtual order from the game's NiObject vftable: GetRTTI at slot 2, the
// IsNode overload group at slots 3-4 (const first in the table).
// src: PC_PDB_2019 NiObject::IsNode 0x140037620 (returns 0) and NiNode::IsNode 0x14018b390 (returns this)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;                        // 0x10
    NiPointer<NiTimeController> m_spControllers;  // 0x18
    void* pExtra;                                 // 0x20
};

// src: PC_PDB_2019 NiAVObject (0x120); m_spCollisionObject at 0x100
// src: Gamebryo 2.6 CoreLibs/NiMain/NiAVObject.h:136,275, CoreLibs/NiMain/NiAVObject.inl:325-328
class NiAVObject : public NiObjectNET
{
public:
    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

    NiNode* m_pkParent;                           // 0x28
    unsigned char pad_0030[0x100 - 0x30];
    NiPointer<NiCollisionObject> m_spCollisionObject;  // 0x100
    unsigned char pad_0108[0x120 - 0x108];
};

// src: PC_PDB_2019 NiNode (0x140); m_kChildren at 0x120
// src: Gamebryo 2.6 CoreLibs/NiMain/NiNode.inl:40-63 (the FO4 GetAt has no bounds check: the matched
// FindCollisionsForRecord0 at 0x141bdd5a0 loops straight from the count to the child load)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const
    {
        return m_kChildren.GetAt(uiIndex);
    }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 0x120
    unsigned char pad_0138[0x140 - 0x138];
};

class NiCollisionObject : public NiObject
{
public:
    NiAVObject* m_pkSceneObject;  // 0x10
};

// src: PC_PDB_2019 NiCollisionData (0x78); field offsets from the PDB layout
// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionData.inl (GetPropagationMode, GetCollisionMode)
// The FO4 CollisionMode values differ from Gamebryo 2.6: the constructor at
// 0x141be0e50 stores 3 in m_eCollisionMode (NOTEST) and 2 in m_ePropagationMode.
class NiCollisionData : public NiCollisionObject
{
public:
    enum PropagationMode
    {
        PROPAGATE_ON_SUCCESS,
        PROPAGATE_ON_FAILURE,
        PROPAGATE_ALWAYS,
        PROPAGATE_NEVER,
        PROPAGATIONMODE_POS
    };

    enum CollisionMode
    {
        USE_OBB = 0,
        USE_TRI = 1,
        USE_ABV = 2,
        NOTEST = 3,
        USE_NIBOUND = 4
    };

    PropagationMode GetPropagationMode() const { return m_ePropagationMode; }
    CollisionMode GetCollisionMode() const { return m_eCollisionMode; }

    NiPoint3 m_kLocalVelocity;        // 0x18
    NiPoint3 m_kWorldVelocity;        // 0x24
    PropagationMode m_ePropagationMode;  // 0x30
    CollisionMode m_eCollisionMode;      // 0x34
    NiBoundingVolume* m_pkModelABV;      // 0x38
    NiBoundingVolume* m_pkWorldABV;      // 0x40
    NiOBBRoot* m_pkOBBRoot;              // 0x48
    void* m_pfnCollideCallback;          // 0x50
    void* m_pvCollideCallbackData;       // 0x58
    NiPoint3* m_pkWorldVertex;           // 0x60
    NiPoint3* m_pkWorldNormal;           // 0x68
    bool m_bWorldVerticesNeedUpdate;     // 0x70
    bool m_bWorldNormalsNeedUpdate;      // 0x71
    unsigned short m_usNumVertices;      // 0x72
    unsigned short m_usNumTriangles;     // 0x74
    bool m_bAuxCallbacks;                // 0x76
};

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionData.h:29-30 (written as an inline function)
inline NiCollisionData* NiGetCollisionData(NiAVObject* pkNode) { return (NiCollisionData*)(pkNode->GetCollisionObject()); }

class NiCollisionGroup
{
public:
    enum { CONTINUE_COLLISIONS, TERMINATE_COLLISIONS, BREAKOUT_COLLISIONS };

    // src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionGroup.h:82-112
    class Record
    {
    public:
        enum IntersectCacheMode { NO_INTERSECT = 0, INTERSECT, NEED_TEST };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth,
            int iBinSize)
        {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

        bool m_bLocked;                  // 0x00
        IntersectCacheMode m_eIntersectCache;  // 0x04

    protected:
        NiAVObject* m_pkRoot;            // 0x08
        NiAVObject* m_pkObject;          // 0x10
        int m_iMaxDepth;                 // 0x18
        int m_iBinSize;                  // 0x1c
    };
};

namespace NiCollisionTraversals
{

int FindCollisions(float fDeltaTime,
    NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1);

int FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1);

int FindCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1);

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionTraversals.cpp:944-964
inline bool ShouldPropagationOccur(NiCollisionData::PropagationMode ePropagation,
    bool bCollisionSuccess)
{
    switch (ePropagation)
    {
        case NiCollisionData::PROPAGATE_ALWAYS:
            return true;
        case NiCollisionData::PROPAGATE_ON_SUCCESS:
            if (bCollisionSuccess)
                return true;
            break;
        case NiCollisionData::PROPAGATE_ON_FAILURE:
            if (!bCollisionSuccess)
                return true;
            break;
        default:
            break;
    }

    return false;
}

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionTraversals.cpp:1016-1149
int PropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, bool bCollisionSuccess)
{
    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

        if (pkCD1)
        {
            // Essentially we never lock down conditionals, but instead pass
            // along to their immediate children.
            if ((pkCD1->GetPropagationMode() == NiCollisionData::
                PROPAGATE_ON_SUCCESS && bCollisionSuccess) ||
                (pkCD1->GetPropagationMode() == NiCollisionData::
                PROPAGATE_ON_FAILURE && !bCollisionSuccess))
            {
                NiNode* pkNode = (NiNode*)pkObj1;
                unsigned int uiTotalCnt = pkNode->GetArrayCount();

                // Propagate to children.
                for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
                {
                    NiAVObject* pkChild = pkNode->GetAt(uiCnt);

                    if (pkChild == NULL)
                        continue;

                    NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
                        pkChild, kRecord0.GetMaxDepth(),
                        kRecord0.GetBinSize());

                    if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) ==
                        NiCollisionGroup::TERMINATE_COLLISIONS)
                    {
                        return NiCollisionGroup::TERMINATE_COLLISIONS;
                    }
                }

                return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }

        // Begin the lock down.
        kRecord0.m_bLocked = true;
        if (PropagateCollisions(fDeltaTime, kRecord0, kRecord1,
            bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            kRecord0.m_bLocked = false;
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
        kRecord0.m_bLocked = false;
    }

    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        if (!pkObj1 || !pkObj1->IsNode())
            return NiCollisionGroup::CONTINUE_COLLISIONS;

        bool bPropagate;

        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

        if (pkCD1)
        {
            NiCollisionData::PropagationMode ePropagation1 =
                pkCD1->GetPropagationMode();

            if (pkCD1->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation1 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else bPropagate = true;
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation1,
                    bCollisionSuccess);
            }
        }
        else bPropagate = true;

        if (bPropagate)
            return FindCollisionsForRecord0((NiNode*)pkObj1, fDeltaTime,
                kRecord0, kRecord1);
    }
    else
    {
        NiAVObject* pkObj2 = kRecord1.GetAVObject();

        bool bPropagate;

        NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

        if (pkCD2)
        {
            NiCollisionData::PropagationMode ePropagation2 =
                pkCD2->GetPropagationMode();

            if (!pkObj2 || !pkObj2->IsNode())
                bPropagate = false;
            else if (pkCD2->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation2 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else bPropagate = true;
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation2,
                    bCollisionSuccess);
            }
        }
        else bPropagate = true;

        if (bPropagate)
            return FindCollisionsForRecord1((NiNode*)pkObj2, fDeltaTime,
                kRecord0, kRecord1);
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;  // Didn't need propagation.
}

}
}   // namespace f4m_141bdd240

// @f4 0x141bdd440
namespace f4m_141bdd440 {
// src: PC_PDB_2019 0x141bdd440

extern const NiPoint3 DAT_145c08da0;
class NiCollisionData { public: char collisionState[0x34]; int mode; };
class NiAVObject { public: char sceneState[0x100]; NiCollisionData* collision; };
class NiCollisionGroup {
public:
    class Record {
    public:
        bool locked;
        int cacheMode;
        NiAVObject* root;
        NiAVObject* object;
        int maxDepth, binSize;
    };
    class Intersect {
    public:
        NiAVObject* root0;
        NiAVObject* root1;
        NiAVObject* object0;
        NiAVObject* object1;
        float time;
        NiPoint3 point, normal0, normal1;
        void* triangle0;
        void* triangle1;
        Intersect() : root0(0),root1(0),object0(0),object1(0),
            point(DAT_145c08da0),normal0(DAT_145c08da0),normal1(DAT_145c08da0),triangle0(0),triangle1(0) { time = 0.0f; }
    };
};
namespace NiCollisionTraversals {
typedef NiCollisionGroup::Record Record;
int FindCollisionDataAndCollisions(float,Record&,Record&);
int PropagateCollisions(float,Record&,Record&,bool);
int HandleCollisions(float,Record&,Record&,NiCollisionGroup::Intersect&,bool&);
int FindCollisions(float fDeltaTime,Record& kRecord0,Record& kRecord1) {
    NiCollisionData* first = kRecord0.object->collision;
    NiCollisionData* second = kRecord1.object->collision;
    if (!first || !second) return FindCollisionDataAndCollisions(fDeltaTime,kRecord0,kRecord1);
    int mode0 = first->mode;
    int mode1 = second->mode;
    bool bCollision = false;
    if (mode0 == 3 || mode1 == 3) {
        bCollision = true;
    } else {
        NiCollisionGroup::Intersect kIntr;
        int result = HandleCollisions(fDeltaTime,kRecord0,kRecord1,kIntr,bCollision);
        if (result == 1) return result;
    }
    return PropagateCollisions(fDeltaTime,kRecord0,kRecord1,bCollision);
}
}
}   // namespace f4m_141bdd440

// @f4 0x141bdd5a0
namespace f4m_141bdd5a0 {
class NiAVObject;

struct NiPointer141bdd5a0
{
    NiAVObject* m_pObject;
};

struct NiTObjectArray141bdd5a0
{
    void* pad00;
    NiPointer141bdd5a0* ppObjects;
    uint16_t uMaxSize;
    uint16_t uSize;
    uint16_t uElementSize;
    uint8_t pad16[10];
};

class NiNode
{
public:
    uint8_t pad00[0x120];
    NiTObjectArray141bdd5a0 m_kChildren;
    uint8_t pad138[0x38];
};

namespace NiCollisionGroup
{
    class Record
    {
    public:
        bool m_bLocked;
        uint8_t pad01[3];
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
}

namespace NiCollisionTraversals
{
    int FindCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
    int FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
}

// src: PC_PDB_2019 0x141bdd5a0
int NiCollisionTraversals::FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
{
    uint32_t count = pkNode->m_kChildren.uSize;
    uint32_t index = 0;
    if (count != 0)
    {
        size_t offset = 0;
        do
        {
            NiAVObject* pkChild = *(NiAVObject**)((uint8_t*)pkNode->m_kChildren.ppObjects + offset);
            if (pkChild != nullptr)
            {
                NiCollisionGroup::Record kNewRecord0;
                kNewRecord0.m_pkObject = pkChild;
                kNewRecord0.m_bLocked = false;
                kNewRecord0.m_eIntersectCache = 2;
                kNewRecord0.m_pkRoot = kRecord0.m_pkRoot;
                kNewRecord0.m_iMaxDepth = kRecord0.m_iMaxDepth;
                kNewRecord0.m_iBinSize = kRecord0.m_iBinSize;

                if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) == 1)
                {
                    return 1;
                }
            }
            ++index;
            offset += 8;
        } while (index < count);
    }
    return 0;
}
}   // namespace f4m_141bdd5a0

// @f4 0x141bdd670
namespace f4m_141bdd670 {
// Gamebryo scene-graph and collision types used by the traversal helpers.
// src: PDB 1.10.155
struct NiAVObject;

template <class T>
struct NiPointer {
    T* m_pObject;
};

template <class T>
struct NiTArray {
    void* vftable;
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

struct NiNode {
    void* vftable;        // NiRefObject
    uint8_t pad8[0x118];  // NiObjectNET / NiAVObject members
    NiTArray<NiPointer<NiAVObject>> m_kChildren;
};

struct NiCollisionGroup {
    struct Record {
        enum IntersectCacheMode {
            NO_INTERSECT = 0,
            NEED_TEST = 2,
        };

        bool m_bLocked;
        IntersectCacheMode m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

// NiCollisionTraversals::FindCollisions // src: PDB 1.10.155
int FUN_141bdd440(float fDeltaTime, NiCollisionGroup::Record* kRecord0,
                  NiCollisionGroup::Record* kRecord1);

// Scans the node's children: builds a record for each child and asks whether
// its subtree collides with kRecord0. Returns 1 on the first collision found.
// src: PDB 1.10.155
namespace NiCollisionTraversals {

int FindCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
                             NiCollisionGroup::Record* kRecord0,
                             NiCollisionGroup::Record* kRecord1)
{
    unsigned int usSize = pkNode->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < usSize; ++i) {
        NiAVObject* pkChild = pkNode->m_kChildren.m_pBase[i].m_pObject;
        if (pkChild != nullptr) {
            NiCollisionGroup::Record kNewRecord1;
            kNewRecord1.m_pkRoot = kRecord1->m_pkRoot;
            kNewRecord1.m_iMaxDepth = kRecord1->m_iMaxDepth;
            kNewRecord1.m_iBinSize = kRecord1->m_iBinSize;
            kNewRecord1.m_pkObject = pkChild;
            kNewRecord1.m_bLocked = false;
            kNewRecord1.m_eIntersectCache = NiCollisionGroup::Record::NEED_TEST;
            if (FUN_141bdd440(fDeltaTime, kRecord0, &kNewRecord1) == 1)
                return 1;
        }
    }
    return 0;
}

} // namespace NiCollisionTraversals
}   // namespace f4m_141bdd670

// @f4 0x141bdd740
namespace f4m_141bdd740 {
// src: PC_PDB_2019 0x141bdd740 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiNode;
class NiCollisionObject;

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiSwitchNode::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI DAT_145c09000;

// src: PDB 1.10.155 (member)
template <class Pointee>
class NiPointer
{
public:
    operator Pointee*() const { return m_pObject; }

private:
    Pointee* m_pObject;
};

// src: PDB 1.10.155 (virtual slots 0 to 4, members, GetCollisionObject): only the collision object is used here
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    // the compiler orders overloaded virtual functions in reverse: the const IsNode is slot 3, this one slot 4
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown008[0xF8];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint8_t unknown108[0x18];
};

// src: PDB 1.10.155 (members, GetSize, GetAt)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base, members, GetArrayCount, GetAt)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// src: PDB 1.10.155 (base, members, GetIndex)
class NiSwitchNode : public NiNode
{
public:
    int GetIndex() const { return m_iIndex; }

private:
    uint8_t unknown140[0x4];
    int m_iIndex;
};

// src: PDB 1.10.155 (nested class, members, the constructor and its parameters, the accessors, the enumerators with
// their literal values)
class NiCollisionGroup
{
public:
    class Record
    {
    public:
        enum IntersectCacheMode
        {
            NO_INTERSECT = 0,
            INTERSECT = 1,
            NEED_TEST = 2
        };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
        {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

    private:
        bool m_bLocked;
        IntersectCacheMode m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

namespace NiCollisionTraversals
{
    int FindCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);

    // Whether a node in the pair stands in for its children: the first record's node without collision data of its
    // own is searched child by child against the second (a switch node only through its active child), otherwise the
    // second record's node the same way against the first. 1 stops the search, 0 lets it go on.
    int FindCollisionDataAndCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
                                       NiCollisionGroup::Record& kRecord1)
    {
        NiAVObject* firstObject = kRecord0.GetAVObject();

        if (firstObject->GetCollisionObject() == 0 && firstObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(firstObject);

            unsigned int start = 0;
            unsigned int end = node->GetArrayCount();

            for (const NiRTTI* rtti = firstObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &DAT_145c09000)
                {
                    start = static_cast<NiSwitchNode*>(firstObject)->GetIndex();
                    end = start + 1;
                    break;
                }
            }

            for (unsigned int i = start; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), child, kRecord0.GetMaxDepth(),
                                                     kRecord0.GetBinSize());
                if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        NiAVObject* secondObject = kRecord1.GetAVObject();

        if (secondObject->GetCollisionObject() == 0 && secondObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(secondObject);

            unsigned int start = 0;
            unsigned int end = node->GetArrayCount();

            for (const NiRTTI* rtti = secondObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &DAT_145c09000)
                {
                    start = static_cast<NiSwitchNode*>(secondObject)->GetIndex();
                    end = start + 1;
                    break;
                }
            }

            for (unsigned int i = start; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(), child, kRecord1.GetMaxDepth(),
                                                     kRecord1.GetBinSize());
                if (FindCollisions(fDeltaTime, kRecord0, kNewRecord1) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        return 0;
    }
}
}   // namespace f4m_141bdd740

// @f4 0x141bdd930
namespace f4m_141bdd930 {
// src: PC_PDB_2019 0x141bdd930 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiNode;
class NiCollisionObject;

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiSwitchNode::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI DAT_145c09000;

// src: PDB 1.10.155 (member)
template <class Pointee>
class NiPointer
{
public:
    operator Pointee*() const { return m_pObject; }

private:
    Pointee* m_pObject;
};

// src: PDB 1.10.155 (virtual slots 0 to 4, members, GetCollisionObject): only the collision object is used here
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    // the compiler orders overloaded virtual functions in reverse: the const IsNode is slot 3, this one slot 4
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown008[0xF8];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint8_t unknown108[0x18];
};

// src: PDB 1.10.155 (members, GetSize, GetAt)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base, members, GetArrayCount, GetAt)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// src: PDB 1.10.155 (base, members, GetIndex)
class NiSwitchNode : public NiNode
{
public:
    int GetIndex() const { return m_iIndex; }

private:
    uint8_t unknown140[0x4];
    int m_iIndex;
};

// src: PDB 1.10.155 (nested class, members, the constructor and its parameters, the accessors, the enumerators with
// their literal values)
class NiCollisionGroup
{
public:
    class Record
    {
    public:
        enum IntersectCacheMode
        {
            NO_INTERSECT = 0,
            INTERSECT = 1,
            NEED_TEST = 2
        };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
        {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

    private:
        bool m_bLocked;
        IntersectCacheMode m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

namespace NiCollisionTraversals
{
    int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
                       bool& bCollision);

    // Whether a node in the pair stands in for its children: the first record's node without collision data of its
    // own is tested child by child against the second (a switch node through the children up to its active one),
    // otherwise the second record's node the same way against the first; bCollision is set by the tests. 1 stops the
    // search, 0 lets it go on.
    int TestCollisionDataAndCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
                                       NiCollisionGroup::Record& kRecord1, bool& bCollision)
    {
        NiAVObject* firstObject = kRecord0.GetAVObject();

        if (firstObject->GetCollisionObject() == 0 && firstObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(firstObject);

            unsigned int end = node->GetArrayCount();

            // a switch node: the children up to its active one
            for (const NiRTTI* rtti = firstObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &DAT_145c09000)
                {
                    end = static_cast<NiSwitchNode*>(firstObject)->GetIndex() + 1;
                    break;
                }
            }

            for (unsigned int i = 0; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), child, kRecord0.GetMaxDepth(),
                                                     kRecord0.GetBinSize());
                if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1, bCollision) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        NiAVObject* secondObject = kRecord1.GetAVObject();

        if (secondObject->GetCollisionObject() == 0 && secondObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(secondObject);

            unsigned int end = node->GetArrayCount();

            // a switch node: the children up to its active one
            for (const NiRTTI* rtti = secondObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &DAT_145c09000)
                {
                    end = static_cast<NiSwitchNode*>(secondObject)->GetIndex() + 1;
                    break;
                }
            }

            for (unsigned int i = 0; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(), child, kRecord1.GetMaxDepth(),
                                                     kRecord1.GetBinSize());
                if (TestCollisions(fDeltaTime, kRecord0, kNewRecord1, bCollision) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        return 0;
    }
}
}   // namespace f4m_141bdd930

// @f4 0x141bdde90
namespace f4m_141bdde90 {
struct Arg1;
struct Arg2;
struct Arg4;
struct Arg5;
struct Type4_100;
struct Type5_100;

struct Arg1
{
	char pad00[0x100];
	Type5_100* p100;
};

struct Arg2
{
	char pad00[0x100];
	Type4_100* p100;
};

struct Member20_Arg4
{
	char data[0x4];
};

struct Member24_Arg4
{
	char data[0xc];
};

struct Member30_Arg4
{
	char data[0xc];
};

struct Member3c_Arg4
{
	char data[0x8];
};

struct Arg4
{
	char pad00[0x20];
	Member20_Arg4 k20;
	Member24_Arg4 k24;
	Member30_Arg4 k30;
	Member3c_Arg4 k3c;
};

struct Arg5
{
	unsigned char u0;
};

struct Type4_100
{
	char pad00[0x30];
	unsigned int u30;
};

struct Type5_100
{
	char pad00[0x30];
	unsigned int u30;
};

unsigned char FUN_141be1360(void*, Arg1*, Arg2*, void*, void*, unsigned char, void*, void*);
unsigned int FUN_141be0720(Type5_100*, Arg4*, unsigned int, unsigned int);

unsigned int FUN_141bdde90(void*, Arg1* apArg1, Arg2* apArg2, unsigned char auiArg3, Arg4* apArg4, Arg5* apArg5)
{
	Type5_100* v0 = apArg1->p100;
	Type4_100* v1 = apArg2->p100;
	unsigned char r0 = FUN_141be1360(&apArg4->k30, apArg1, apArg2, &apArg4->k20, &apArg4->k24, (unsigned char)((unsigned char)auiArg3), &apArg4->k30, &apArg4->k3c);
	if ((unsigned char)r0)
	{
	apArg5->u0 = 1;
	return FUN_141be0720(v0, apArg4, v0->u30, v1->u30);

	}
	return 0;
}
}   // namespace f4m_141bdde90

// @f4 0x141bddf30
namespace f4m_141bddf30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiNode;
class NiAVObject;

class NiCollisionData
{
public:
    void* GetWorldVertices() const { return m_pkWorldVertex; }

    void FUN_141be04b0();   // NiCollisionData::UpdateWorldVertices
    void FUN_141be04c0();   // the second UpdateWorldVertices (named the same in the PDB)
    void CreateOBB(int iBinSize);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pkRoot1, NiAVObject* pkRoot2, NiAVObject* pkObj1, NiAVObject* pkObj2, int iMaxDepth1, int iMaxDepth2, bool& bCollision);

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
    void* m_pkWorldVertex;
};

class NiAVObject
{
public:
    uint64_t m_data[32];
    NiCollisionData* m_spCollisionObject;
};

class NiCollisionGroup
{
public:
    class Record
    {
    public:
        NiAVObject* GetRoot() const { return m_pkRoot; }
        NiAVObject* GetAVObject() const { return m_pkObject; }
        int GetMaxDepth() const { return m_iMaxDepth; }
        int GetBinSize() const { return m_iBinSize; }

        bool m_bLocked;
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

inline NiCollisionData* NiGetCollisionData(NiAVObject* pkObj)
{
    return pkObj->m_spCollisionObject;
}

namespace NiCollisionTraversals
{
    int Find_OBBvsTRI_141bddf30(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision);
}

// src: PC_PDB_2019 0x141bddf30
int NiCollisionTraversals::Find_OBBvsTRI_141bddf30(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkObj2);

    if (!pkData1->GetWorldVertices())
        pkData1->FUN_141be04b0();
    if (!pkData2->GetWorldVertices())
        pkData2->FUN_141be04b0();
    pkData1->FUN_141be04c0();
    pkData2->FUN_141be04c0();

    pkData1->CreateOBB(kRecord0.GetBinSize());
    pkData2->CreateOBB(kRecord1.GetBinSize());

    return pkData1->FindOBBCollisions(fDeltaTime, pkData2, kRecord0.GetRoot(), kRecord1.GetRoot(), kRecord0.GetAVObject(), kRecord1.GetAVObject(), kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision);
}
}   // namespace f4m_141bddf30
