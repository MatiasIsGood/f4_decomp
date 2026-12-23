#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <new>
#include <string.h>

// The game is a release build: its units were compiled with NDEBUG, so DirectXMath's inline asserts are not in its code.
#ifndef NDEBUG
#define NDEBUG
#endif

#include <DirectXMath.h>

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141cc4870, 0x141cc34a0 (function names and parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no
// member names are gaps named by their offset)
class BSIStream;
class BSMultiBound;
class NiColorA;
class NiFrustumPlanes;
class NiPlane;
class NiCollisionObject;
class NiFrustum;
class NiCamera;
template <class T> class NiPointer;
template <class T, class TOwner> class NiTFlags;
template <class T, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (class ScrapHeap: Deallocate)
class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the destructor, begin, end, operator[],
// QAllocSize, AddUninitialized, Add, SetAllocSize and Clear with its parameter; the Add forms are the game's)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    unsigned int QAllocSize() const { return TAllocator::QAllocSize(); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    bool SetAllocSize(unsigned int auiNewAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), auiNewAllocSize, sizeof(T));
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no
// member names are gaps named by their offset)
class BSCombinedTriShape;
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSGeometrySegmentData;
class BSInstanceTriShape;
class BSLines;
class BSMergeInstancedTriShape;
class BSMultiBoundNode;
class BSMultiIndexTriShape;
class BSMultiStreamInstanceTriShape;
class BSNonReentrantSpinLock;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiBound;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
namespace BSGraphics
{
    class IndexBuffer;
}


// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);

    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    unsigned char unknown010[0x18];
};


// src: PDB 1.10.155 (the constructors, the copy assignment, parameter names, members at their offsets, static members, the size, 0x10)
class NiPoint4
{
public:
    // src: PDB 1.10.155 (members at their offsets, the size, 0x10)
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    NiPoint4(const NiPoint4& arRhs);
    NiPoint4(__m128);
    NiPoint4(const NiPoint3& pt, float fW);
    NiPoint4(float fX, float fY, float fZ, float fW);
    NiPoint4();
    const NiPoint4& operator=(const NiPoint4& arRhs);

    static const NiPoint4 ZERO;

    union
    {
        NiPoint4::NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (the constructors, members at their offsets, static members, the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs);
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2);
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2);
    NiMatrix3(bool);
    NiMatrix3();

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, static members, the size, 0x40)
class NiTransform
{
public:
    NiTransform(const NiTransform& aRhs);
    NiTransform(const __m128& col0, const __m128& col1, const __m128& col2, const __m128& ts);
    NiTransform(const NiMatrix3& arRotate, NiPoint3 aTranslate, float afScale);
    NiTransform();

    static NiPoint3A PlayerAdjust;
    static const NiTransform ZERO;
    static const NiTransform IDENTITY;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (the constructor, the copy assignment, members at their offsets, static members, the size, 0x10)
class NiBound
{
public:
    NiBound();
    const NiBound& operator=(const NiBound& aRhs);

    static float ms_fFuzzFactor;
    static float ms_fTolerance;

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<NiCollisionObject> (the parameter names are ours), the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer<T>&);
    NiPointer(T* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T>& operator=(const NiPointer<T>&);

    T* m_pObject;
};

// src: PDB 1.10.155 (the class template, from its instance NiTFlags<unsigned __int64, NiAVObject> (the parameter names are ours), the constructors, members at their offsets, the size, 0x8)
template <class T, class TOwner>
class NiTFlags
{
public:
    NiTFlags();
    NiTFlags(const T& arValue);

    T Flags;
};


// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, members at their offsets)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};


// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 58 to 65 (overload groups in descending slot order), parameter names, static members, the size, 0x160, gaps named by their offset)
class BSGeometry : public NiAVObject
{
protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();

    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData*);
    virtual BSGraphics::IndexBuffer* GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape* IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x40];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, parameter names, static members, the size, 0x170, gaps named by their offset)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape();
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual ~BSTriShape();

    static const NiRTTI ms_RTTI;

    unsigned char unknown160[0x10];
};

// src: PDB 1.10.155 (base, the constructors, virtual slots 66 to 71 (overload groups in descending slot order), parameter names, static members, the size, 0x170)
class BSInstanceTriShape : public BSTriShape
{
public:
    BSInstanceTriShape();
    BSInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual void BeginAddingInstances(unsigned int) = 0;
    virtual void AddInstances(unsigned int, unsigned short*) = 0;
    virtual void DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator>&) = 0;
    virtual bool GetIsAddingInstances() const = 0;
    virtual unsigned int AddGroup(unsigned int, unsigned short*, unsigned int, float) = 0;
    virtual void RemoveGroup(unsigned int) = 0;

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, the overrides declared, parameter names, members at their offsets, static members, the size, 0x1b0)
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape
{
public:
    struct GroupAttachTask;
    struct InstanceGroup;

    BSMultiStreamInstanceTriShape(const BSMultiStreamInstanceTriShape&);
    BSMultiStreamInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape(BSTriShape* apTriShape, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape();
    const BSMultiStreamInstanceTriShape& operator=(const BSMultiStreamInstanceTriShape&);

    virtual ~BSMultiStreamInstanceTriShape();
    virtual void BeginAddingInstances(unsigned int auiFloatsPerInstance);
    virtual void AddInstances(unsigned int auiInstanceCount, unsigned short* apfInstanceData);
    virtual void DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles);
    virtual bool GetIsAddingInstances() const;
    virtual unsigned int AddGroup(unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance, float afBoundRadius);
    virtual void RemoveGroup(unsigned int auiIndex);

    bool CullGroups(const DirectX::XMFLOAT4* apPlanes, const NiCamera* apCamera) const;
    void AddGroupQueued(unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance,
                         BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles, float afBoundRadius);

    static const NiRTTI ms_RTTI;
    static bool bQueuedGroupAttach;
    static BSNonReentrantSpinLock AddGroupLock;
    static BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> GroupAttachQueue;

    BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance;
    unsigned int uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount;
    unsigned int uiCurrentGroupFloatsPerInstance;
    unsigned int uiActiveGroupCount;
};


// src: PDB 1.10.155 (base, the constructor, virtual slots 40 to 49 (overload groups in descending slot order), static members, the size, 0x18, gaps named by their offset)
class BSMultiBoundShape : public NiObject
{
public:
    enum BSMBIntersectResult;
    enum BSMBShapeType;

    BSMultiBoundShape();

    virtual BSMultiBoundShape::BSMBShapeType QType() const = 0;
    virtual float QMultiBoundRadius() const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound&) const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound&) const = 0;
    virtual bool WithinFrustum(const NiFrustumPlanes&) const = 0;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes&) const = 0;
    virtual void GetNiBound(NiBound&) const = 0;
    virtual bool GetPointWithin(const NiPoint3&) const;
    virtual void SetCenter(const NiPoint3&);
    virtual bool MoveToWorld(const NiTransform& akWorld);

    static const NiRTTI ms_RTTI;
    static NiColorA DebugVisColors[4];

    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (base, the constructors, virtual slot 50, the overrides declared, the members used, at their offsets, static members, the size, 0x40, gaps named by their offset)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    BSMultiBoundAABB(const NiPoint3& arCenter, const NiPoint3& arHalfExtents);
    BSMultiBoundAABB();

    virtual bool IntersectPlane(const NiPlane& aPlane) const;

    bool WithinPlanes(const DirectX::XMFLOAT4A* apPlanes) const;
    virtual BSMultiBoundShape::BSMBShapeType QType() const;
    virtual float QMultiBoundRadius() const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound& aTargetBound) const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound& aTargetBound) const;
    virtual bool WithinFrustum(const NiFrustumPlanes& aPlanes) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes) const;
    virtual void GetNiBound(NiBound& aBound) const;

    static const NiRTTI ms_RTTI;

    unsigned char unknown018[0x8];
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

// src: PDB 1.10.155 (struct, members at their offsets, the constructors, the destructor, the size, 0x60)
struct BSMultiStreamInstanceTriShape::InstanceGroup
{
    InstanceGroup(const BSMultiStreamInstanceTriShape::InstanceGroup&);
    InstanceGroup();
    InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream* apIStream, unsigned int auiFloatsPerInstance);
    InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance);
    ~InstanceGroup();
    const BSMultiStreamInstanceTriShape::InstanceGroup& operator=(const BSMultiStreamInstanceTriShape::InstanceGroup&);

    BSMultiBoundAABB Bound;
    void* pVertexStream;
    unsigned int uiNumTriangles;
    unsigned int uiInstanceCount;
    bool bVisible;
    bool bHidden;
    unsigned char unknown052[0xe];
};

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x1c)
class NiFrustum
{
public:
    NiFrustum(float fLeft, float fRight, float fTop, float fBottom, float fNear, float fFar, bool bOrtho);
    NiFrustum(bool bOrtho);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: PDB 1.10.155 (the class template, from its instance NiRect<float> (the parameter names are ours), the constructor, parameter names, members at their offsets, the size, 0x10)
template <class T>
class NiRect
{
public:
    NiRect(T left, T right, T top, T bottom);

    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, the members used, at their offsets, static members, the size, 0x1a0, gaps named by their offset)
class NiCamera : public NiAVObject
{
public:
    NiCamera();

    virtual ~NiCamera();

    static const NiRTTI ms_RTTI;

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRect<float> m_kPort;
    float m_fLODAdjust;
    unsigned char unknown198[0x8];
};


// BSMultiStreamInstanceTriShape::bQueuedGroupAttach (src: PDB 1.10.155), read through its placeholder
extern bool DAT_14384e520;


// src: PC_PDB_2019 0x141cc34a0 (function name and parameter)
void BSMultiStreamInstanceTriShape::DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    if (arHandles.size + uiCurrentGroupInstanceCount / uiMaxInstancesPerGroup > arHandles.QAllocSize())
        arHandles.SetAllocSize(arHandles.size + uiCurrentGroupInstanceCount / uiMaxInstancesPerGroup);

    for (unsigned int uiInstance = 0; uiInstance < uiCurrentGroupInstanceCount; uiInstance += uiMaxInstancesPerGroup)
    {
        unsigned int uiInstanceCount = uiCurrentGroupInstanceCount - uiInstance < uiMaxInstancesPerGroup
                                   ? uiCurrentGroupInstanceCount - uiInstance
                                   : uiMaxInstancesPerGroup;
        if (!DAT_14384e520)
        {
            unsigned int uiGroup = AddGroup(uiInstanceCount, pfInstanceDataBuffer + uiInstance * uiCurrentGroupFloatsPerInstance, uiCurrentGroupFloatsPerInstance, 30.0f);
            arHandles.Add(uiGroup);
        }
        else
        {
            AddGroupQueued(uiInstanceCount, pfInstanceDataBuffer + uiInstance * uiCurrentGroupFloatsPerInstance, uiCurrentGroupFloatsPerInstance, arHandles, 30.0f);
        }
    }

    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pfInstanceDataBuffer);
    pfInstanceDataBuffer = 0;
}
