// src/f4staging/f4blk_1405b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1405b2250
namespace f4m_1405b2250 {
class BSFixedString;
class HandleManager;
class NiAVObject;
class TESObjectREFR;

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;
extern const uint32_t DAT_1436e408c;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    void DecRefCount() { handleRefObject.DecRefCount(); }

private:
    unsigned char formState[0x20];
    BSHandleRefObject handleRefObject;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}

    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct BSTDefaultScatterTable;
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits>
class BSTScatterTableBase {
protected:
    typedef typename Traits::Entry Entry;
    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeIndex(0), endOfChain(reinterpret_cast<const Entry*>(&DAT_1436e408c)), entries(0) {}
    ~BSTScatterTableBase();

private:
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const Entry* endOfChain;
    uint64_t tableState;
    Entry* entries;
};

struct BSTHashMapHeader {
    uint64_t hashMapState;
};

template <class Key, class Value, class Table>
class BSTHashMap : private BSTHashMapHeader,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                       BSTScatterTableDefaultHashPolicy<Key>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class TESNPC {
    typedef BSPointerHandle<TESObjectREFR> ReferenceHandle;
    typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

public:
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const NiPoint3* weight) const;
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const BoneScaleMap* scales, bool applyToChildren) const;
    void FillBoneScaleMap(NiAVObject* root, BoneScaleMap*& scales, const NiPoint3* weight) const;
    const NiPoint3& GetWeight(const TESObjectREFR& reference, NiPoint3& weight) const;
};

// src: PC_PDB_2019 0x1405b2250
void TESNPC::ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const NiPoint3* weight) const {
    BoneScaleMap scaleMap;
    NiPointer<TESObjectREFR> resolvedReference;
    BoneScaleMap* scales = &scaleMap;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(reference, resolvedReference);
    TESObjectREFR* const object = resolvedReference.pointer;

    if (!weight && object) {
        NiPoint3 referenceWeight;
        referenceWeight = DAT_145c08da0;
        GetWeight(*object, referenceWeight);
        FillBoneScaleMap(root, scales, &referenceWeight);
    } else {
        FillBoneScaleMap(root, scales, weight);
    }
    ScaleSkinBones(reference, root, scales, false);
    if (object)
        object->DecRefCount();
}
}   // namespace f4m_1405b2250

// @f4 0x1405b26d0
namespace f4m_1405b26d0 {
// src: PC_PDB_2019 0x1405b26d0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, virtual slots and layouts of
// the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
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
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (members, the constructor from a string, the destructor and its parameter); a private
// stand-in because the shared BSFixedString header declares no members
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, the assignment and its parameter)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    operator TObject*() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class, members, the assignment and its parameter)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        float fw = arRhs.w;
        float fz = arRhs.z;
        float fy = arRhs.y;
        float fx = arRhs.x;
        x = fx;
        y = fy;
        z = fz;
        w = fw;
        return *this;
    }

    // align(16): measured need; the function differs on both unit flag sets without it
    __declspec(align(16)) float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155 (class, the copy constructor and its parameter, static members and the entry array; the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&aRhs.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&aRhs.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&aRhs.m_pEntry[2].x));
    }

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (class, members m_Rotate, m_Translate and m_fScale; the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39)
class NiObject : public NiRefObject
{
public:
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
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

// src: PDB 1.10.155 (base, the destructor, members; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (base, virtual slots 40 to 57, members m_pkParent, m_kLocal and m_kWorld; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char unknown0b0[0x70];
};

// src: PDB 1.10.155 (members, the destructor, GetSize and GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters, overload pairs in descending slot
// order, member m_kChildren; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

class BSFlattenedBoneRef;

// The identity rotation constant (src: PDB 1.10.155, the static member NiMatrix3::IDENTITY), which the shared
// map does not name
extern const NiMatrix3 DAT_143848810;

// src: PDB 1.10.155 (class, base over NiNode, the nested FlattenedBone struct and its members, GetBoneByName
// and SetBoneRotate and their parameters, members iBoneCount, iExpandedBoneCount and pBoneA; the size, 0x180)
class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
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

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);
    void SetBoneRotate(int aiBone, const NiMatrix3& kRot);

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    unsigned char unknown150[0x30];
};

// src: PDB 1.10.155 (class, members spBaseObj and iBone, the default constructor, GetRotate and SetRotate
// and their parameters; the size, 0x10)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : spBaseObj(), iBone(-1) {}

    const NiMatrix3& GetRotate() const
    {
        const NiMatrix3* pRotate = &DAT_143848810;
        if (spBaseObj)
        {
            if (iBone >= 0)
            {
                const BSFlattenedBoneTree::FlattenedBone& rBone = static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->pBoneA[iBone];
                if (rBone.spGBNode)
                    pRotate = &rBone.spGBNode->m_kLocal.m_Rotate;
                else
                    pRotate = &rBone.Local.m_Rotate;
            }
            else
                pRotate = &spBaseObj->m_kLocal.m_Rotate;
        }
        return *pRotate;
    }

    void SetRotate(const NiMatrix3& arRotate) const
    {
        if (spBaseObj)
        {
            if (iBone >= 0)
                static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->SetBoneRotate(iBone, arRotate);
            else
                spBaseObj->m_kLocal.m_Rotate = arRotate;
        }
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (class BSUtilities: GetFlattenedBoneTree and NonUniformScaleAVObject and their parameters)
class BSUtilities
{
public:
    static BSFlattenedBoneTree* GetFlattenedBoneTree(NiAVObject* apObj);
    static void NonUniformScaleAVObject(NiMatrix3& arRot, float afXMult, float afYMult, float afZMult);
};

// src: PDB 1.10.155 (class TESNPC: ScaleSkinBone and its parameters)
class TESNPC
{
public:
    static void ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale);
};

// Scale the named bone's rotation by the given scale's Y and Z (its X stays): on a flattened bone tree the bone
// is reached by name through the tree's bone reference, and without one through the object's own named child.
void TESNPC::ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale)
{
    BSFixedString cboneName(apBoneName);
    BSFlattenedBoneTree* pBoneTree = BSUtilities::GetFlattenedBoneTree(apRoot);
    if (pBoneTree && pBoneTree->iBoneCount != 0)
    {
        for (unsigned int uiBone = 0; uiBone < static_cast<unsigned int>(pBoneTree->iBoneCount); ++uiBone)
        {
            BSFlattenedBoneRef foundBone;
            if (BSFlattenedBoneTree::GetBoneByName(pBoneTree, cboneName, foundBone))
            {
                NiMatrix3 rot = foundBone.GetRotate();
                BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
                foundBone.SetRotate(rot);
            }
        }
    }
    else
    {
        NiAVObject* pBone = apRoot->GetObjectByName(cboneName);
        if (pBone)
        {
            NiMatrix3 rot = pBone->m_kLocal.m_Rotate;
            BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
            pBone->m_kLocal.m_Rotate = rot;
        }
    }
}
}   // namespace f4m_1405b26d0
