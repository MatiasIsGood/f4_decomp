// src/f4staging/f4blk_1427d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1427d04c0
namespace f4m_1427d04c0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* data;
    unsigned int capacity;
};

void FUN_141b114f0(BSTAlignedHeapArrayAllocatorBase* allocator);

template <class T>
class BSTAlignedArray
{
public:
    BSTAlignedArray()
    {
        FUN_141b114f0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

struct BSShaderPropertyLightData
{
    BSShaderPropertyLightData() : iShadowAccumFlags(-1), uiLightListFence(0), uiShadowLightCount(0) {}

    int iShadowAccumFlags;
    unsigned int uiLightListFence;
    unsigned int uiShadowLightCount;
    BSTArray<void*> LightListA;
};

class NiNode
{
public:
    NiNode(unsigned int uiNumChildren);
    virtual ~NiNode();

    char nodeState[0x138];
};

// The shared symbol map binds the settings reset called at the end of this constructor under this name.
struct Settings;
void ResetSettingsDefaults(Settings* settings);

struct NiBound;

class BSFadeNode : public NiNode
{
public:
    struct FlattenedGeometryData;

    BSFadeNode();
    virtual ~BSFadeNode();

    BSShaderPropertyLightData kLightData;
    BSTArray<FlattenedGeometryData> kGeomArray;
    BSTAlignedArray<NiBound> MergedGeomBounds;
    float fNearDistSqr;
    float fFarDistSqr;
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};

// src: PC_PDB_2019 0x1427d04c0
BSFadeNode::BSFadeNode() : NiNode(0)
{
    ResetSettingsDefaults(reinterpret_cast<Settings*>(this));
}
}   // namespace f4m_1427d04c0

// @f4 0x1427d0560
namespace f4m_1427d0560 {
class NiNode;
class BSFadeNode;
class NiAVObject;
class NiObjectNET;
class NiTimeController;
class NiControllerManager;
class NiCollisionObject;
class NiAVObjectPalette;
class NiSwitchNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiExtraDataContainer;
class BSLight;

// src: PC_PDB_2019 NiRTTI
struct NiRTTI
{
    const char *m_pcName;
    const NiRTTI *m_pkBaseRTTI;
};

// src: PC_PDB_2019 NiRefObject
class NiRefObject
{
  public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
    }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)))
            DeleteThis();
    }
    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 NiPointer<NiNode>
template <class T> class NiPointer
{
  public:
    NiPointer() : m_pObject(nullptr)
    {
    }
    NiPointer(T *object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object)
    {
        T *old = m_pObject;
        if (old != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const
    {
        return m_pObject;
    }
    T *get() const
    {
        return m_pObject;
    }
    T *m_pObject;
};

// src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject
{
  public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    virtual bool StreamCanSkip();
    virtual const NiRTTI *GetStreamableRTTI();
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup *GetGroup() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiControllerManager *IsNiControllerManager();
    bool IsKindOf(const NiRTTI *type) const
    {
        for (const NiRTTI *current = GetRTTI(); current; current = current->m_pkBaseRTTI)
            if (current == type)
                return true;
        return false;
    }
};

namespace BSStringPool
{
struct Entry;
}
// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject
{
  public:
    void MoveExtraDataFrom(NiObjectNET &);
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
};
extern void FUN_141b97810(NiObjectNET *, const BSFixedString &);

// src: PC_PDB_2019 NiPoint4
class NiPoint4
{
  public:
    NiPoint4 &operator=(const NiPoint4 &point)
    {
        Set(point.m_pt[0], point.m_pt[1], point.m_pt[2], point.m_pt[3]);
        return *this;
    }
    void Set(float x, float y, float z, float w)
    {
        m_pt[0] = x;
        m_pt[1] = y;
        m_pt[2] = z;
        m_pt[3] = w;
    }
    float m_pt[4];
};
// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
  public:
    NiPoint4 m_pEntry[3];
};
// src: PC_PDB_2019 NiTransform
class NiTransform
{
  public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
// src: PC_PDB_2019 NiBound
class NiBound
{
  public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
// src: PC_PDB_2019 NiTFlags<unsigned __int64,NiAVObject>
template <class T, class Owner> class NiTFlags
{
  public:
    bool GetBit(unsigned int bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }
    void SetBit(unsigned int bit, bool value)
    {
        if (value)
            Flags |= T(1) << bit;
        else
            Flags &= ~(T(1) << bit);
    }
    T Flags;
};

// src: PC_PDB_2019 NiCollisionObject
class NiCollisionObject : public NiObject
{
  public:
    virtual void SetSceneGraphObject(NiAVObject *);
    NiAVObject *m_pkSceneObject;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET
{
  public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData &);
    virtual void PerformOp(PerformOpFunc &);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject *GetObjectByName(const BSFixedString &);
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *);
    virtual void UpdateTransformAndBounds(NiUpdateData &);
    virtual void UpdateTransforms(NiUpdateData &);
    virtual void PreAttachUpdate(NiNode *, NiUpdateData &);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    void SetCollisionObject(NiCollisionObject *object)
    {
        m_spCollisionObject = object;
        if (m_spCollisionObject.get() && m_spCollisionObject->m_pkSceneObject != this)
            m_spCollisionObject->SetSceneGraphObject(this);
    }
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

// src: PC_PDB_2019 NiTimeController
class NiTimeController : public NiObject
{
  public:
    virtual void Start(float);
    virtual void Stop();
    virtual void Update(NiUpdateData &);
    virtual void SetTarget(NiObjectNET *);
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiObjectNET *m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// src: PC_PDB_2019 NiAVObjectPalette
class NiAVObjectPalette : public NiObject
{
  public:
    virtual NiAVObject *GetAVObject(const BSFixedString &) = 0;
    virtual void SetAVObject(const BSFixedString &, NiAVObject *) = 0;
    virtual void ResetAndFillFromScenegraph();
};
// src: PC_PDB_2019 0x141bc2a90
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
  public:
    virtual void SetScene(NiAVObject *);
};
// src: PC_PDB_2019 NiControllerManager
class NiControllerManager : public NiTimeController
{
  public:
    NiAVObjectPalette *GetObjectPalette() const
    {
        // The unshared manager layout places m_spObjectPalette at 0xc0.
        return reinterpret_cast<const NiPointer<NiAVObjectPalette> *>(reinterpret_cast<const char *>(this) + 0xc0)
            ->get();
    }
};

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >
template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray
{
  public:
    virtual ~NiTArray();
    T *m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>>
{
};
// src: PC_PDB_2019 BSTAtomicValue<unsigned int>
template <class T> class BSTAtomicValue
{
  public:
    T Value;
};

class MemoryManager
{
  public:
    void *Allocate(size_t, unsigned int, bool);

  protected:
    friend class NiNode;
    static void UpdateInitState(char *, unsigned int *);
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject
{
  public:
    explicit NiNode(unsigned int);
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject *, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject *);
    virtual void DetachChild(NiAVObject *);
    virtual void DetachChild(NiAVObject *, NiPointer<NiAVObject> &);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject> &);
    virtual void SetAt(unsigned int, NiAVObject *);
    virtual void SetAt(unsigned int, NiAVObject *, NiPointer<NiAVObject> &);
    virtual void UpdateUpwardPass(NiUpdateData &);
    static void *operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 16, true);
    }
    static void operator delete(void *);
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 BSTAlignedHeapArrayAllocatorBase
class BSTAlignedHeapArrayAllocatorBase
{
  public:
    BSTAlignedHeapArrayAllocatorBase();
    void *pBuffer;
    unsigned int iAllocSize;
};
// src: PC_PDB_2019 BSTAlignedHeapArrayAllocator<16>::Allocator
template <int Alignment> class BSTAlignedHeapArrayAllocator
{
  public:
    // The empty aligned allocator uses its base representation here.
    typedef BSTAlignedHeapArrayAllocatorBase Allocator;
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
inline void ConstructArrayAllocator(BSTArrayHeapAllocator *allocator)
{
    FUN_141b10fd0(allocator);
}
inline void ConstructArrayAllocator(BSTAlignedHeapArrayAllocatorBase *)
{
}
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    BSTArray()
    {
        ConstructArrayAllocator(static_cast<Allocator *>(this));
        // The count base follows the allocator in this unshared array template.
        FUN_141b10d00(reinterpret_cast<BSTArrayBase *>(reinterpret_cast<char *>(this) + sizeof(Allocator)));
    }
    ~BSTArray();
};
// src: PC_PDB_2019 BSShaderPropertyLightData
class BSShaderPropertyLightData
{
  public:
    BSShaderPropertyLightData() : uiLightListFence(~0u), uiShadowAccumFlags(0), uiLightListChanged(0)
    {
    }
    unsigned int uiLightListFence, uiShadowAccumFlags, uiLightListChanged;
    BSTArray<BSLight *, BSTArrayHeapAllocator> lLightList;
};

// src: PC_PDB_2019 BSFadeNode
class BSFadeNode : public NiNode
{
  public:
    BSFadeNode(NiNode *apNode);
    virtual ~BSFadeNode();
    void Init();
    class FlattenedGeometryData
    {
      public:
        NiBound kBound;
        NiPointer<BSGeometry> spGeometry;
        unsigned int uiFlags;
    };
    BSShaderPropertyLightData kLightData;
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> MergedGeomBounds;
    float fNearDistSqr, fFarDistSqr, fCurrentFade, fCurrentDecalFade;
    float fBoundRadius, fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA, fCurrentShaderLODLevel, fPreviousShaderLODLevel;
};
namespace BSNiNodeUtils
{
void ReparentSkinInstances(NiNode *, NiNode *);
}
extern const NiRTTI DAT_145c0a1f8, DAT_14609be78, DAT_14609a070, DAT_145c0a268;
extern BSFixedString *DAT_146721a08;

static_assert(sizeof(NiRefObject) == 16, "NiRefObject");
static_assert(sizeof(NiObjectNET) == 40, "NiObjectNET");
static_assert(sizeof(NiTransform) == 64, "NiTransform");
static_assert(sizeof(NiAVObject) == 288, "NiAVObject");
static_assert(sizeof(NiTimeController) == 72, "NiTimeController");
static_assert(offsetof(NiTimeController, m_spNext) == 64, "controller next");
static_assert(sizeof(NiNode) == 320, "NiNode");
static_assert(sizeof(BSShaderPropertyLightData) == 40, "light data");
static_assert(sizeof(BSFadeNode::FlattenedGeometryData) == 32, "geometry data");
static_assert(sizeof(BSFadeNode) == 448, "BSFadeNode");

// src: PC_PDB_2019 0x1427d0560
BSFadeNode::BSFadeNode(NiNode *apNode) : NiNode(0)
{
    NiNode *originalNode = apNode;
    NiPointer<NiNode> shell;
    FUN_141b97810(this, apNode->m_kName);
    m_uFlags.SetBit(10, apNode->m_uFlags.GetBit(10));
    m_uFlags.SetBit(12, apNode->m_uFlags.GetBit(12));
    if (apNode->IsKindOf(&DAT_145c0a1f8) || apNode->GetRTTI() == &DAT_14609be78 || apNode->IsKindOf(&DAT_14609a070))
    {
        NiNode *child = apNode;
        shell = new NiNode(0);
        apNode = shell.get();
        apNode->AttachChild(child, true);
        FUN_141b97810(child, *DAT_146721a08);
    }
    else
    {
        NiTimeController *lastManager = nullptr;
        for (NiTimeController *controller = apNode->m_spControllers.get(); controller;)
        {
            NiTimeController *next = controller->m_spNext.get();
            NiControllerManager *manager = controller->IsNiControllerManager();
            if (manager)
            {
                lastManager = controller;
                NiAVObjectPalette *palette = manager->GetObjectPalette();
                if (palette)
                {
                    NiDefaultAVObjectPalette *defaultPalette =
                        palette->IsKindOf(&DAT_145c0a268) ? static_cast<NiDefaultAVObjectPalette *>(palette) : nullptr;
                    if (defaultPalette)
                        defaultPalette->SetScene(this);
                }
            }
            else
                controller->SetTarget(this);
            controller = next;
        }
        if (lastManager)
            lastManager->NiTimeController::SetTarget(this);
        SetCollisionObject(apNode->m_spCollisionObject.get());
        apNode->SetCollisionObject(nullptr);
    }
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
    {
        NiAVObject *child = apNode->m_kChildren.m_pBase[i].get();
        if (child)
        {
            AttachChild(child, true);
            if (child->IsGeometry() || child->IsNiGeometry())
                child->m_uFlags.SetBit(10, m_uFlags.GetBit(10));
        }
    }
    BSNiNodeUtils::ReparentSkinInstances(this, this);
    m_kLocal.m_Translate = apNode->m_kLocal.m_Translate;
    m_kLocal.m_Rotate = apNode->m_kLocal.m_Rotate;
    // Clear the sign in single precision, preserving all magnitude bits.
    _mm_store_ss(&m_kLocal.m_fScale,
                 _mm_and_ps(_mm_load_ss(&apNode->m_kLocal.m_fScale), _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
    MoveExtraDataFrom(*originalNode);
    Init();
}
}   // namespace f4m_1427d0560
