// src/f4staging/f4blk_141bc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141bce5f0
namespace f4m_141bce5f0 {
class NiTransform;

class NiAVObject
{
public:
    void* vtable;
    unsigned char unk08[0x20];
    NiAVObject* parent;
};

struct NiSkinInstance
{
    void* vtable;
    unsigned char unk08[0x18];
    NiAVObject* skeleton;
    NiAVObject** bones;

    NiAVObject* GetLowestCommonAncestor(NiAVObject* first, NiAVObject* second) const;
    void GetBoneToRPHelper(NiAVObject* bone, NiAVObject* ancestor, NiTransform& result) const;

    // src: PDB 1.10.155
    void GetBoneToRootParentTransform(NiTransform& result, unsigned int index) const;
};

void NiSkinInstance::GetBoneToRootParentTransform(NiTransform& result, unsigned int index) const
{
    NiAVObject* bone = bones[index];
    NiAVObject* ancestor;

    if (!skeleton)
        ancestor = 0;
    else
    {
        ancestor = bone;
        while (ancestor)
        {
            if (ancestor == skeleton)
                goto done;
            ancestor = ancestor->parent;
        }
        ancestor = GetLowestCommonAncestor(bone, skeleton->parent);
    }

done:
    GetBoneToRPHelper(bone, ancestor, result);
}
}   // namespace f4m_141bce5f0

// @f4 0x141bce670
namespace f4m_141bce670 {
struct Matrix44 {
    uint32_t f0;
    float f1, f2, f3;
    uint32_t f4;
    float f5, f6, f7;
    uint32_t f8;
    float f9, f10, f11;
    uint32_t f12, f13, f14, f15;
};

struct BoneNode {
    uint64_t unused00, unused08, unused10, unused18, unused20;
    BoneNode* parent;
    Matrix44 localTransform;
};

void FUN_141b8fdd0(Matrix44* out);
Matrix44* FUN_1401a0d00(Matrix44* accumulated, Matrix44* result, Matrix44* local);

void FUN_141bce670(void* owner, BoneNode* node, BoneNode* end, Matrix44* out)
{
    if (node == end)
        FUN_141b8fdd0(out);
    else
    {
        FUN_141bce670(owner, node->parent, end, out);
        Matrix44 result;
        Matrix44* r = FUN_1401a0d00(out, &result, &node->localTransform);
        for (int i = 0; i < 3; ++i) {
            uint32_t* src = (uint32_t*)((char*)r + i*16);
            uint32_t* dst = (uint32_t*)((char*)out + i*16);
            uint32_t a = src[0]; float d = *(float*)&src[3], c = *(float*)&src[2], b = *(float*)&src[1];
            dst[0] = a; *(float*)&dst[1] = b; *(float*)&dst[2] = c; *(float*)&dst[3] = d;
        }
        out->f12 = r->f12; out->f13 = r->f13; out->f14 = r->f14; out->f15 = r->f15;
    }
}
}   // namespace f4m_141bce670

// @f4 0x141bce750
namespace f4m_141bce750 {
struct Node
{
    uint8_t unknown000[0x28];
    Node* next;
};

Node* FUN_141bce750(Node* object, Node* first, Node* second)
{
    while (second != 0) {
        Node* current = first;
        if (first != 0) {
            do {
                if (current == second)
                    return current;
                current = current->next;
            } while (current != 0);
        }
        second = second->next;
    }
    return 0;
}
}   // namespace f4m_141bce750

// @f4 0x141bce780
namespace f4m_141bce780 {
class NiSkinInstance;

void FUN_141bce780(NiSkinInstance*)
{
}
}   // namespace f4m_141bce780

// @f4 0x141bce790
namespace f4m_141bce790 {
// src: PC_PDB_2019 0x141bce790 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

class NiRTTI;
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
class NiControllerManager;
class NiObjectGroup;
class NiStream;

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39
// (overload groups in descending slot order), static members, the size, 0x10)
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

// src: PDB 1.10.155 (class NiAVObject, base)
class NiAVObject : public NiObject
{
};

// src: PDB 1.10.155 (class template NiPointer over NiSkinData: the member and operator->)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>&);
    NiPointer(T0* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr);
    T0* operator->() const { return m_pObject; }

    T0* m_pObject;
};

class NiSkinPartition;
class NiTransform;

// src: PDB 1.10.155 (class BSGeometrySegmentFlagData: the constructors, the copy assignment, the static
// members, the size, 0x38, gaps named by their offset)
class BSGeometrySegmentFlagData
{
public:
    BSGeometrySegmentFlagData(const BSGeometrySegmentFlagData& arOther);
    BSGeometrySegmentFlagData();
    BSGeometrySegmentFlagData& operator=(const BSGeometrySegmentFlagData& arOther);

    static const BSFixedString SegmentBoneDefaultC;
    static const BSFixedString SegmentBoneDisabledC;

    unsigned char unknown000[0x30];
    BSFixedString BaseBoneName;
};

// src: PDB 1.10.155 (class NiSkinData: base, the members at their offsets, the size, 0x60, and GetBoneCount)
class NiSkinData : public NiObject
{
public:
    class BoneData;

    unsigned int GetBoneCount() const { return m_uiBones; }

    unsigned char unknown010[0x40];
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PDB 1.10.155 (class NiSkinInstance: base, the constructors, the destructor, the static member, the
// members at their offsets, the size, 0x98)
class NiSkinInstance : public NiObject
{
public:
    NiSkinInstance();
    NiSkinInstance(NiSkinInstance& arInstance, NiCloningProcess& kCloning);
    NiSkinInstance(NiSkinData*, NiAVObject*, NiAVObject**);

    virtual ~NiSkinInstance();

protected:
    bool NeedClone(NiCloningProcess& kCloning) const;

public:
    static const NiRTTI ms_RTTI;

    NiPointer<NiSkinData> m_spSkinData;
    NiPointer<NiSkinPartition> m_spSkinPartition;
    NiAVObject* m_pkRootParent;
    NiAVObject** m_ppkBones;
    const NiTransform** m_ppkBoneWorldTransforms;
    unsigned int m_uiFrameID;
    unsigned int m_uiNumMatrices;
    unsigned int m_uiNumRegisters;
    unsigned int m_uiAllocatedSize;
    void* m_pvBoneMatrices;
    void* m_pvPrevBoneMatrices;
    void* m_pvSkinToWorldWorldToSkinMatrix;
    BSGeometrySegmentFlagData visdata;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiHash;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, HashToIndex, HashToEntry, GetAt and
// the members at their offsets)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pEntry = 0;
        if (apTable)
        {
            const EntryType* pCurr = HashToEntry(apTable, aHashValue);
            if (pCurr && pCurr->pNext)
            {
                do
                {
                    if (pCurr->QKey() == aKey)
                    {
                        pEntry = pCurr;
                        break;
                    }
                    pCurr = pCurr->pNext;
                } while (pCurr && pCurr != pTerminator);
            }
        }
        return pEntry;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and QContainsKeyImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    bool QContainsKeyImpl(const KeyType& aKey) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        return this->GetAt(pTable, uiHash, aKey) != 0;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and QContainsKey)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

    bool QContainsKey(const KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }
};

// src: PDB 1.10.155 (class template BSTHashMap: the base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class NiObjectNET and its enumerators)
class NiObjectNET
{
public:
    enum CopyType
    {
        COPY_NONE = 0,
        COPY_EXACT = 1,
        COPY_UNIQUE = 2
    };
};

// src: PDB 1.10.155 (class NiCloningProcess: its nested table type, the members at their offsets, the size, 0x78)
class NiCloningProcess
{
public:
    // src: PDB 1.10.155 (struct template NiCloningProcess::TableType: the base, the size, 0x28)
    template <class TLookup, class TStored>
    struct TableType : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>
    {
    };

    BSTHashMap<NiObject*, NiObject*, TableType> m_kCloneMap;
    BSTHashMap<NiObject*, bool, TableType> m_kProcessMap;
    NiObjectNET::CopyType m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

// src: PC_PDB_2019 0x141bce790
bool NiSkinInstance::NeedClone(NiCloningProcess& kCloning) const
{
    if (kCloning.m_kCloneMap.QContainsKey(m_pkRootParent))
        return true;
    const unsigned int uiBoneCount = m_spSkinData->GetBoneCount();  // Q14: the bone count read once, kept for the bytes (the PDB lists no such local; GetBoneCount in the loop condition makes the target DIFFER)
    for (unsigned int uiBone = 0; uiBone < uiBoneCount; ++uiBone)
    {
        if (kCloning.m_kCloneMap.QContainsKey(m_ppkBones[uiBone]))
            return true;
    }
    return false;
}
}   // namespace f4m_141bce790

// @f4 0x141bce8b0
namespace f4m_141bce8b0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& ruiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

void* NiMalloc(unsigned __int64 uiSize);

class NiAVObject;
class NiCloningProcess;

class NiTransform
{
public:
    float m_fRotate[12];
    float m_fTranslate[3];
    float m_fScale;
};

class NiObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiAVObject : public NiObject
{
public:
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
    NiTransform m_kWorld;  // +0x70
};

class NiSkinData : public NiObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    unsigned int m_uiBones;  // +0x58
};

class NiSkinPartition;

// Clone map of NiCloningProcess: entries {key, value, next} of 0x18 bytes, ended by a sentinel.
class NiCloneMap
{
public:
    struct Entry
    {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool GetAt(NiObject* pkKey, NiObject*& rpkValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)pkKey, 0);
        Entry* pkFound = 0;
        if (m_pkEntries)
        {
            Entry* pkEntry = &m_pkEntries[uiHash & (m_uiCapacity - 1)];
            if (pkEntry && pkEntry->next)
            {
                do
                {
                    if (pkEntry->key == pkKey)
                    {
                        pkFound = pkEntry;
                        break;
                    }
                    pkEntry = pkEntry->next;
                } while (pkEntry && pkEntry != m_pkSentinel);
            }
        }
        bool bFound = pkFound != 0;
        if (bFound)
            rpkValue = pkFound->value;
        return bFound;
    }

    uint64_t unk0;
    uint32_t unk8;
    unsigned int m_uiCapacity;  // +0x0c
    uint64_t unk10;
    Entry* m_pkSentinel;  // +0x18
    uint64_t unk20;
    Entry* m_pkEntries;  // +0x28
};

class NiCloningProcess
{
public:
    NiCloneMap m_kCloneMap;
};

class NiSkinInstance : public NiObject
{
public:
    void PostCopy(NiSkinInstance* pkSkinInstance, NiCloningProcess& kCloning);

    NiPointer<NiSkinData> m_spSkinData;            // +0x10
    NiPointer<NiSkinPartition> m_spSkinPartition;  // +0x18
    NiAVObject* m_pkRootParent;                    // +0x20
    NiAVObject** m_ppkBones;                       // +0x28
    const NiTransform** m_ppkBoneWorldTransforms;  // +0x30
};

// src: PC_PDB_2019 0x141bce8b0
void NiSkinInstance::PostCopy(NiSkinInstance* pkSkinInstance, NiCloningProcess& kCloning)
{
    NiObject* pkClone;
    if (kCloning.m_kCloneMap.GetAt(m_pkRootParent, pkClone))
        pkSkinInstance->m_pkRootParent = (NiAVObject*)pkClone;
    else
        pkSkinInstance->m_pkRootParent = m_pkRootParent;

    unsigned int uiBones = m_spSkinData.m_pObject->m_uiBones;
    pkSkinInstance->m_ppkBones = (NiAVObject**)NiMalloc(sizeof(NiAVObject*) * uiBones);
    for (unsigned int i = 0; i < uiBones; i++)
    {
        NiAVObject* pkBone;
        if (kCloning.m_kCloneMap.GetAt(m_ppkBones[i], pkClone))
            pkBone = (NiAVObject*)pkClone;
        else
            pkBone = m_ppkBones[i];
        pkSkinInstance->m_ppkBones[i] = pkBone;
    }

    uiBones = pkSkinInstance->m_spSkinData.m_pObject->m_uiBones;
    pkSkinInstance->m_ppkBoneWorldTransforms = (const NiTransform**)NiMalloc(sizeof(NiTransform*) * uiBones);
    for (unsigned int i = 0; i < uiBones; i++)
    {
        NiAVObject* pkBone = pkSkinInstance->m_ppkBones[i];
        pkSkinInstance->m_ppkBoneWorldTransforms[i] = pkBone ? &pkBone->m_kWorld : 0;
    }
}
}   // namespace f4m_141bce8b0

// @f4 0x141bcea60
namespace f4m_141bcea60 {
void* FUN_141b3d6c0(uint64_t size);

struct Part_FUN_141bcea60 {
    uint64_t unk00;
};

struct Head_FUN_141bcea60 {
    uint8_t unk00[0x70];
};

struct Node_FUN_141bcea60 : Head_FUN_141bcea60, Part_FUN_141bcea60 {
};

struct Source_FUN_141bcea60 {
    uint8_t unk00[0x58];
    uint32_t count;  // +0x58
};

struct Owner_FUN_141bcea60 {
    uint8_t unk00[0x10];
    Source_FUN_141bcea60* source;  // +0x10
    uint8_t unk18[0x10];
    Node_FUN_141bcea60** nodes;    // +0x28
    Part_FUN_141bcea60** parts;    // +0x30
};

void FUN_141bcea60(Owner_FUN_141bcea60* owner)
{
    uint32_t count = owner->source->count;
    owner->parts = (Part_FUN_141bcea60**)FUN_141b3d6c0((uint64_t)count * 8);
    for (uint32_t i = 0; i < count; ++i) {
        owner->parts[i] = owner->nodes[i];
    }
}
}   // namespace f4m_141bcea60

// @f4 0x141bceb20
namespace f4m_141bceb20 {
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int DecRefCount() throw()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!uiCount)
            DeleteThis();
        return uiCount;
    }
    unsigned int m_uiRefCount;
};

class NiRTTI;
extern const NiRTTI DAT_145c08f18;

class NiNode;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const throw();
    virtual NiNode* IsNode() const throw();
    virtual NiNode* IsNodeMutable() throw();
};

class NiTransform {
public:
    char m_pad[0x30];
};

class NiAVObject : public NiObject {
public:
    char m_pad[0x70 - 0x10];
    NiTransform m_kWorld;
    char m_pad2[0x120 - 0xa0];
};

template <class T> class NiPointer {
public:
    NiPointer(T* apObject) throw() : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    __forceinline NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

template <class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray() throw();
    unsigned short GetSize() const throw() { return m_usSize; }
    T& GetAt(unsigned int uiIndex) throw() { return m_pBase[uiIndex]; }
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    char m_pad3[0x140 - 0x138];
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct BoneEntry {
        char m_pad[0x40];
        NiTransform m_kWorld;
        char m_pad2[0xa0 - 0x70];
    };
    int m_iNumBones;
    char m_pad3[4];
    BoneEntry* m_pBones;
};

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1, kSkipChildren = 2 };

}

struct FoundBone {
    NiPointer<NiAVObject> spObject;
    int iIndex;
};

namespace {
struct FindFlattenedBoneReferenceFromWorldPointer {
    const NiTransform* pWorld;
    NiAVObject* pSkip;
    FoundBone* pResult;

    __forceinline BSVisit::BSVisitControl operator()(NiAVObject* apObject) throw()
    {
        BSVisit::BSVisitControl eResult = BSVisit::kContinue;
        if (apObject == pSkip) {
            eResult = BSVisit::kSkipChildren;
        } else if (pWorld == &apObject->m_kWorld) {
            {
                NiPointer<NiAVObject> spObject(apObject);
                FoundBone& rResult = *pResult;
                rResult.spObject = apObject;
                rResult.iIndex = -1;
            }
            eResult = BSVisit::kStop;
        } else if (apObject && apObject->GetRTTI() == &DAT_145c08f18) {
            BSFlattenedBoneTree* pTree = static_cast<BSFlattenedBoneTree*>(apObject);
            const NiTransform* pCheck = pWorld;
            BSFlattenedBoneTree::BoneEntry* pBones = pTree->m_pBones;
            if ((const char*)pCheck >= (const char*)pBones && (const char*)pCheck < (const char*)(pBones + pTree->m_iNumBones)) {
                size_t uiIndex = ((const char*)pCheck - (const char*)pBones) / sizeof(BSFlattenedBoneTree::BoneEntry);
                int iIndex = (int)uiIndex;
                if (pCheck == &pBones[uiIndex].m_kWorld && iIndex >= 0) {
                    {
                        NiPointer<NiAVObject> spTree(pTree);
                        FoundBone& rResult = *pResult;
                        rResult.spObject = pTree;
                        rResult.iIndex = iIndex;
                    }
                    eResult = BSVisit::kStop;
                }
            }
        }
        return eResult;
    }
};
}

// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::FindFlattenedBoneReferenceFromWorldPointer>
BSVisit::BSVisitControl FUN_141bceb20(NiAVObject* apAVObject, FindFlattenedBoneReferenceFromWorldPointer& visitor) throw()
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject) {
        eResult = visitor(apAVObject);
        if (eResult == BSVisit::kSkipChildren) {
            eResult = BSVisit::kContinue;
        } else {
            NiNode* pNode = apAVObject->IsNodeMutable();
            if (pNode) {
                unsigned int uiSize = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiSize && eResult != BSVisit::kStop; ++i)
                    eResult = FUN_141bceb20(pNode->m_kChildren.GetAt(i).m_pObject, visitor);
            }
        }
    }
    return eResult;
}
}   // namespace f4m_141bceb20

// @f4 0x141bced20
namespace f4m_141bced20 {
// src: PC_PDB_2019 0x141bced20
// NiSkinInstance::NiSkinInstance (Gamebryo/CoreLibs/NiMain/NiSkinInstance.cpp): an unbound skin instance, no data,
// partition, root or bones, frame id -1, and empty segment visibility data.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();

    void* pData;
};

extern const BSFixedString DAT_145c08f00;   // an empty string shared by the segment data
extern const unsigned int DAT_1436dba00;    // 0xdeadbeef, the end-of-chain sentinel of empty scatter tables

// src: PC_PDB_2019 (NiPointer<T>, reduced to its null construction)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (NiObject, reduced)
class NiObject
{
protected:
    NiObject();

public:
    virtual ~NiObject();

    unsigned int m_uiRefCount;   // 08
};

class NiSkinData;
class NiSkinPartition;
class NiAVObject;
class NiTransform;

// src: PC_PDB_2019 (BSTScatterTable header: the slot counts, the sentinel and the entry block)
struct SegmentFlagTable
{
    SegmentFlagTable() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(&DAT_1436dba00), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;        // 0c
    unsigned int uiFree;            // 10
    unsigned int uiLastFree;        // 14
    const void* pSentinel;          // 18
    char pad20[0x28 - 0x20];
    void* pEntries;                 // 28
};

// src: PC_PDB_2019 (BSGeometrySegmentFlagData, reduced)
struct BSGeometrySegmentFlagData
{
    BSGeometrySegmentFlagData() : name(DAT_145c08f00) {}

    SegmentFlagTable flags;   // 00
    BSFixedString name;       // 30
};

class NiSkinInstance : public NiObject
{
public:
    NiSkinInstance();

    NiPointer<NiSkinData> m_spSkinData;                  // 10
    NiPointer<NiSkinPartition> m_spSkinPartition;        // 18
    NiAVObject* m_pkRootParent;                          // 20
    NiAVObject** m_ppkBones;                             // 28
    const NiTransform** m_ppkBoneWorldTransforms;        // 30
    unsigned int m_uiFrameID;                            // 38
    unsigned int m_uiNumMatrices;                        // 3c
    unsigned int m_uiNumRegisters;                       // 40
    unsigned int m_uiAllocatedSize;                      // 44
    void* m_pvBoneMatrices;                              // 48
    void* m_pvPrevBoneMatrices;                          // 50
    void* m_pvSkinToWorldWorldToSkinMatrix;              // 58
    BSGeometrySegmentFlagData visdata;                   // 60
};

NiSkinInstance::NiSkinInstance()
    : m_pkRootParent(0), m_ppkBones(0), m_ppkBoneWorldTransforms(0), m_uiFrameID(0xffffffff), m_uiNumMatrices(0),
      m_uiNumRegisters(0), m_uiAllocatedSize(0), m_pvBoneMatrices(0), m_pvPrevBoneMatrices(0),
      m_pvSkinToWorldWorldToSkinMatrix(0)
{
}
}   // namespace f4m_141bced20

// @f4 0x141bcede0
namespace f4m_141bcede0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141bcede0(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141bcede0

// @f4 0x141bcee30
namespace f4m_141bcee30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141bcee30(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141bcee30

// @f4 0x141bcee70
namespace f4m_141bcee70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141bcee70(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141bcee70

// @f4 0x141bceeb0
namespace f4m_141bceeb0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bceeb0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bceeb0

// @f4 0x141bceef0
namespace f4m_141bceef0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141bceef0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141bceef0

// @f4 0x141bcef30
namespace f4m_141bcef30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bcef30(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bcef30

// @f4 0x141bcefb0
namespace f4m_141bcefb0 {
// A transform is 0xA0 bytes apart in the flattened bone array.
struct NiTransform_141bcefb0
{
    float data[13];
};

// NiAVObject layout used by this function (src: PDB 1.10.155).
struct NiAVObject_141bcefb0
{
    virtual void Unknown00() = 0;
    virtual void DeleteThis() = 0;
    virtual void* GetRTTI() = 0;

    volatile long m_uiRefCount;                     // 0x08
    char pad0C[0x64];                               // 0x0C
    NiTransform_141bcefb0 m_kWorld;                 // 0x70
    char padA4[0x9C];                               // 0xA4
    int32_t boneCount;                              // 0x140
    char pad144[4];                                 // 0x144
    char* boneArray;                                // 0x148
};

struct BoneRef_141bcefb0
{
    NiAVObject_141bcefb0* object;                   // 0x00
    int32_t bone;                                   // 0x08
};

struct Finder_141bcefb0
{
    const NiTransform_141bcefb0* worldTransform;    // 0x00
    NiAVObject_141bcefb0* fromChild;                // 0x08
    BoneRef_141bcefb0* outBoneRef;                  // 0x10

    int32_t operator()(NiAVObject_141bcefb0* apObject);
};

extern unsigned char DAT_145c08f18[];

static inline void AddRef(NiAVObject_141bcefb0* object)
{
    _InterlockedIncrement(&object->m_uiRefCount);
}

static inline void Release(NiAVObject_141bcefb0* object)
{
    uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&object->m_uiRefCount);
    if (newRefCount == 0)
        object->DeleteThis();
}

int32_t Finder_141bcefb0::operator()(NiAVObject_141bcefb0* apObject)
{
    int32_t result = 0;

    if (apObject == fromChild)
    {
        result = 2;
    }
    else if (worldTransform == &apObject->m_kWorld)
    {
        if (apObject)
            AddRef(apObject);
        BoneRef_141bcefb0* out = outBoneRef;
        result = -1;
        NiAVObject_141bcefb0* previous = out->object;
        if (previous != apObject)
        {
            if (apObject)
                AddRef(apObject);
            out->object = apObject;
            if (previous)
                Release(previous);
        }
        out->bone = result;
        if (apObject)
            Release(apObject);
        result = 1;
    }
    else if (apObject && apObject->GetRTTI() == DAT_145c08f18)
    {
        const char* transform = (const char*)worldTransform;
        char* bones = apObject->boneArray;
        if (transform >= bones && transform < bones + (int64_t)apObject->boneCount * 160)
        {
            size_t index = (size_t)(transform - bones) / 160;
            if (transform == bones + index * 160 + 0x40 && (int32_t)index >= 0)
            {
                AddRef(apObject);
                BoneRef_141bcefb0* out = outBoneRef;
                NiAVObject_141bcefb0* previous = out->object;
                if (previous != apObject)
                {
                    AddRef(apObject);
                    out->object = apObject;
                    if (previous)
                        Release(previous);
                }
                out->bone = (int32_t)index;
                Release(apObject);
                result = 1;
            }
        }
    }

    return result;
}
}   // namespace f4m_141bcefb0
