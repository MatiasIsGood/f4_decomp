// src/f4staging/f4blk_140290000_d_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14029ddd0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14029ddd0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PDB 1.10.155 0x14029ddd0 (the target)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots and template arguments of the stand-in types; template parameter names are ours; bytes with no member names are gaps named by their offset)
class BSCombinedTriShape;
class BSDynamicTriShape;
class BSFadeNode;
class BSFlattenedBoneTree;
class BSGeometry;
class BSGeometrySegmentData;
class BSLines;
class BSMergeInstancedTriShape;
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
class NiTransform;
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
class BSGeometrySegmentSharedData;
template <class T> class NiPointer;
template <class T> class BSTSmartPointerIntrusiveRefCount;
class NiExtraData;
class NiExtraDataContainer;
class NiProperty;
class NiTimeController;
namespace BSSkin
{
    class Instance;
}
// src: PDB 1.10.155 (class, member, method and parameter names, the size, 0x8)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned __int64 aMask) const { return (Flags & aMask) != 0; }

    unsigned __int64 Flags;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<BSGeometrySegmentData> (the parameter names are ours), the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>&);
    NiPointer(T0* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr);

    T0* m_pObject;
};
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

    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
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

    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }
    bool QNoDismember() const { return ((m_uFlags.Flags >> 20) & 1) != 0; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, static members, the size, 0xc0, gaps named by their offset)
namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        Instance();

        static const NiRTTI ms_RTTI;

        BSTArray<NiAVObject const*, BSTArrayHeapAllocator> BoneA;
        BSTArray<NiTransform const*, BSTArrayHeapAllocator> BoneTransA;
        unsigned char unknown040[0x80];
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda in FindSkinnedBoneIndex: its captures in their order and its call operator)
class lambda_8f881acc21f704ae5ecdcf7d9954108e
{
public:
    unsigned int operator()(const BSFixedString& arBoneName) const;

    const BSFlattenedBoneTree*& pbonetree;
    BSSkin::Instance*& apSkinInstance;
};

// src: PC_PDB_2019 0x14029df10 (the closure type and its call operator, declared only: the game's instance runs only inside this function)
class BSBoneByTransformFinder
{
public:
    BSContainer::ForEachResult operator()(const NiTransform* const& arTrans) const;

    const BSFlattenedBoneTree*& pbonetree;
    const BSFixedString& arBoneName;
    unsigned int& uiboneindex;
};

// src: PDB 1.10.155 0x14029ddd0 (the lambda's call operator)
unsigned int lambda_8f881acc21f704ae5ecdcf7d9954108e::operator()(const BSFixedString& arBoneName) const
{
    unsigned int uiboneindex = 0;

    if (pbonetree)
    {
        BSBoneByTransformFinder finder = { pbonetree, arBoneName, uiboneindex };
        apSkinInstance->BoneTransA.ForEach(finder);
    }
    else
    {
        for (const NiAVObject* pBone : apSkinInstance->BoneA)
        {
            if (pBone && pBone->GetName().pData == arBoneName.pData)
                break;

            ++uiboneindex;
        }
    }

    return uiboneindex != apSkinInstance->BoneTransA.size ? uiboneindex : 0xffffffff;
}
}   // namespace f4m_14029ddd0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
