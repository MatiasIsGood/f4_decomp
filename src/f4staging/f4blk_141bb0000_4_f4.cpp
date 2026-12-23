// src/f4staging/f4blk_141bb0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141bb4190
namespace f4m_141bb4190 {
// src: PDB 1.10.155 (the lambda's call operator and its name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; the template parameter name T is ours; bytes with no
// member names are gaps named by their offset)

// src: PDB 1.10.155 (class NiPoint4: its member, the size, 0x10)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (class NiMatrix3: its member, the static members, the size, 0x30)
class NiMatrix3
{
public:
    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (class NiTransform: its constructors, the static members, its members at their offsets, the size, 0x40)
class NiTransform
{
public:
    NiTransform(const NiTransform&);
    NiTransform(const NiMatrix3& arRotate, NiPoint3 aTranslate, float afScale);
    NiTransform();

    static NiPoint3A PlayerAdjust;
    static const NiTransform ZERO;
    static const NiTransform IDENTITY;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

template <class T> class NiPointer;

class BSDynamicTriShape;
class BSFadeNode;
class BSFlattenedBoneTree;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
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

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, gaps named by their offset)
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
    unsigned char unknown0b0[0x70];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending slot order), parameter names, static members, the size, 0x140, gaps named by their offset)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData& arData);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x20];
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<NiAVObject>: the constructors, the destructor,
// the two assignments, the conversion, the dereference, Acquire and Release with their parameter, the member,
// the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer<T>& arPtr);
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer();
    ~NiPointer() { Release(m_pObject); }

    NiPointer<T>& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer<T>& operator=(const NiPointer<T>& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const;
    T* operator->() const;
    T& operator*() const;
    bool operator==(T* apObject) const;
    bool operator==(const NiPointer<T>& arPtr) const;
    T* getPtr() const;

    static T* MoveConstructHelper(NiPointer<T>&& arPtr);
    void MoveAssignHelper(NiPointer<T>&& arPtr);

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

class BSFlattenedBoneSmartRef;

// src: PDB 1.10.155 (class BSFlattenedBoneRef: its constructors with their parameters, its members at their
// offsets, the size, 0x10; the copy assignment is the compiler-generated one)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef(const BSFlattenedBoneSmartRef& arSmartRef);
    BSFlattenedBoneRef(NiAVObject* apObj, int aiBone) : spBaseObj(apObj), iBone(aiBone) {}
    BSFlattenedBoneRef();

    void SetBaseObject(NiAVObject* apObj);
    void SetBoneIndex(int aiBone);
    bool QValid() const;
    NiAVObject* QBaseObject() const;
    int QBoneIndex() const;
    bool QIsRealObject() const;

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, parameter names, the nested struct, the members used,
// at their offsets, static members, the size, 0x180, gaps named by their offset)
class BSFlattenedBoneTree : public NiNode
{
public:
    // src: PDB 1.10.155 (struct BSFlattenedBoneTree::FlattenedBone: the destructor, its members at their offsets,
    // the size, 0xa0)
    struct FlattenedBone
    {
        ~FlattenedBone();

        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        unsigned char unknown099[0x7];
    };

    BSFlattenedBoneTree(unsigned int auiNumChildren);

    virtual ~BSFlattenedBoneTree();

    __forceinline int RecoverBoneIndex(const NiTransform* apBoneWorldTransform) const
    {
        unsigned __int64 uiIndex = -1;
        if (apBoneWorldTransform >= &pBoneA[0].Local && apBoneWorldTransform < &pBoneA[iBoneCount].Local)
        {
            uiIndex = (reinterpret_cast<unsigned __int64>(apBoneWorldTransform) -
                       reinterpret_cast<unsigned __int64>(&pBoneA[0].Local)) /
                      sizeof(FlattenedBone);
            if (apBoneWorldTransform != &pBoneA[uiIndex].World)
                uiIndex = -1;
        }
        return static_cast<int>(uiIndex);
    }

    static const NiRTTI ms_RTTI;

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    unsigned char unknown150[0x30];
};

// BSFlattenedBoneTree::ms_RTTI (src: PDB 1.10.155), read through its address placeholder
extern const NiRTTI DAT_145c08f18;

// src: PDB 1.10.155 (enumeration BSVisit::BSVisitControl, the enumerators)
namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is BSSkin::Instance::GetFlattenedBoneReference.
// src: PDB 1.10.155 (class BSSkin::Instance::GetFlattenedBoneReference::__l26::<lambda_19fcde819fd88690d42e58b084057a4c>:
// its captures in their order)
class lambda_19fcde819fd88690d42e58b084057a4c
{
public:
    NiAVObject*& pfromChild;
    const NiTransform*& pworldTransform;
    BSFlattenedBoneRef& arOutBoneRef;
    bool& bfound;

    lambda_19fcde819fd88690d42e58b084057a4c(NiAVObject*& apfromChild, const NiTransform*& apworldTransform,
                                             BSFlattenedBoneRef& arOutBoneRef, bool& bfound)
        : pfromChild(apfromChild), pworldTransform(apworldTransform), arOutBoneRef(arOutBoneRef), bfound(bfound)
    {
    }

    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;
};

// src: PDB 1.10.155 (the call operator of this closure)
BSVisit::BSVisitControl lambda_19fcde819fd88690d42e58b084057a4c::operator()(NiAVObject* apObject) const
{
    BSVisit::BSVisitControl eResult = BSVisit::Continue;

    if (apObject == pfromChild)
        eResult = BSVisit::SkipChildren;
    else if (pworldTransform == &apObject->m_kWorld)
    {
        arOutBoneRef = BSFlattenedBoneRef(apObject, -1);
        bfound = true;
        eResult = BSVisit::Stop;
    }
    else if (apObject)
    {
        if (apObject->GetRTTI() == &DAT_145c08f18)
        {
            int iBone = static_cast<BSFlattenedBoneTree*>(apObject)->RecoverBoneIndex(pworldTransform);
            if (iBone >= 0)
            {
                arOutBoneRef = BSFlattenedBoneRef(apObject, iBone);
                bfound = true;
                eResult = BSVisit::Stop;
            }
        }
    }

    return eResult;
}
}   // namespace f4m_141bb4190

// @f4 0x141bb4980
namespace f4m_141bb4980 {
class NiObject : public NiRefObject {
protected:
    NiObject();
    ~NiObject() override;
};

class BSTAlignedHeapArrayAllocatorBase {
public:
    BSTAlignedHeapArrayAllocatorBase();

protected:
    ~BSTAlignedHeapArrayAllocatorBase();

private:
    void* data;
    uint32_t capacity;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class AlignedStorage : public BSTAlignedHeapArrayAllocatorBase {};
};

extern "C" BSTArrayBase* FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray {
    Allocator allocator;

public:
    BSTArrayBase storage;

    BSTArray()
    {
        FUN_141b10d00(&storage);
    }

    ~BSTArray();
};

class BSSkin {
public:
    struct BoundTransform;

    class BoneData : public NiObject {
    public:
        BoneData();
        ~BoneData() override;

    private:
        BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::AlignedStorage> transforms;
    };
};

static_assert(sizeof(BSSkin::BoneData) == 0x28, "Bone data layout");

// src: PC_PDB_2019 0x141bb4980
BSSkin::BoneData::BoneData() {}
}   // namespace f4m_141bb4980

// @f4 0x141bb4b20
namespace f4m_141bb4b20 {
extern "C" volatile long DAT_145c08e70;
extern "C" void FUN_141b10fc0(BSTArrayBase* p);

class BSTAlignedHeapArrayAllocatorBase {
public:
    void* pData;
    uint32_t uiAllocSize;
    uint32_t pad0C;

    void Deallocate();
protected:
    ~BSTAlignedHeapArrayAllocatorBase();
};

class NiRefObject {
public:
    uint32_t uiRefCount;
    uint32_t pad0C;

    virtual ~NiRefObject() {
        _InterlockedDecrement(&DAT_145c08e70);
    }
};

struct BoneDataArray : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase {
    ~BoneDataArray() {
        if (pData) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace BSSkin {

class __declspec(novtable) BoneData : public NiRefObject {
public:
    BoneDataArray kBones;

    virtual ~BoneData();
};

BoneData::~BoneData() {
}

}
}   // namespace f4m_141bb4b20
