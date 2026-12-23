// src/f4staging/f4blk_141ba0000_0_f4_mbsfixedstring-bsscraparray-bstarray-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include <new>

// @f4 0x141ba0ad0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_141ba0ad0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

class NiRTTI;
class NiObject;
class NiCollisionObject;
class NiTimeController;
class NiAVObject;
class NiNode;
class BSExtraDataArray;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiVal, unsigned int auiSeed);
    inline unsigned int HashPtr(unsigned __int64 auiVal) { unsigned int c; GenerateCRC(c, auiVal, 0); return c; }
}

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};

template <class K, class T, class Storage>
struct BSTScatterTableEntry {
    K key;
    T value;
    BSTScatterTableEntry* pNext;
};

template <class K, class T, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef T mapped_type;
    typedef BSTScatterTableEntry<K, T, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& aKey, const typename Traits::mapped_type& aVal, Functor& aFunctor) {
        if (!apEntries)
            return false;
        unsigned int uiSize = reinterpret_cast<unsigned int*>(this)[1];
        unsigned int& rFreeCount = reinterpret_cast<unsigned int*>(this)[2];
        unsigned int& rFreeIdx = reinterpret_cast<unsigned int*>(this)[3];
        typename Traits::entry_type* pSentinel = reinterpret_cast<typename Traits::entry_type**>(this)[2];
        unsigned int uiMask = uiSize - 1;
        typename Traits::entry_type* pHome = &apEntries[auiHash & uiMask];
        if (!pHome->pNext) {
            pHome->key = aKey;
            pHome->value = aVal;
            pHome->pNext = pSentinel;
            --rFreeCount;
            return true;
        }
        typename Traits::entry_type* pCur = pHome;
        do {
            if (pCur->key.pData == aKey.pData) {
                pCur->value = aVal;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur != pSentinel);
        if (!rFreeCount)
            return false;
        unsigned int uiProbe = rFreeIdx;
        while (apEntries[uiProbe].pNext) {
            uiProbe = (uiProbe + 1) & uiMask;
        }
        rFreeIdx = uiProbe;
        typename Traits::entry_type* pFree = &apEntries[uiProbe];
        unsigned int uiOtherHash = BSCRC32::HashPtr(reinterpret_cast<unsigned __int64>(pHome->key.pData));
        typename Traits::entry_type* pOtherHome = &apEntries[uiOtherHash & uiMask];
        if (pOtherHome == pHome) {
            pFree->key = aKey;
            pFree->value = aVal;
            pFree->pNext = pHome->pNext;
            pHome->pNext = pFree;
        } else {
            typename Traits::entry_type* pPrev = pOtherHome;
            while (pPrev->pNext != pHome) {
                pPrev = pPrev->pNext;
            }
            pFree->key = pHome->key;
            pFree->value = pHome->value;
            pFree->pNext = pHome->pNext;
            pPrev->pNext = pFree;
            pHome->key = aKey;
            pHome->value = aVal;
            pHome->pNext = pSentinel;
        }
        --rFreeCount;
        return true;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    BSTScatterTableBase() : uiSize(0), uiFreeCount(0), uiFreeOffset(0), pSentinel(0), pEntries(0) {}
protected:
    ~BSTScatterTableBase();
public:
    unsigned int uiPad0;                    // +0x00
    unsigned int uiSize;                    // +0x04
    unsigned int uiFreeCount;               // +0x08
    unsigned int uiFreeOffset;              // +0x0c
    const void* pSentinel;                  // +0x10
    unsigned char pad18[0x08];              // +0x18
    typename Traits::entry_type* pEntries;  // +0x20

private:
    friend class BSFlattenedBoneTree;
    void Rehash();
};

template <class K, class T, int MinSize = 8>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
    K, T,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, T, BSTScatterTableDefaultKVStorage> >,
    MinSize> > {
};

typedef BSTScatterTableTraits<
    BSFixedString, int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage> >,
    8> BoneNameMapTraits;

typedef BSTScatterTableTraits<
    NiObject*, NiObject*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >,
    256> CloneMapTraits;

typedef BSTScatterTableTraits<
    NiObject*, bool,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >,
    256> ProcessMapTraits;

extern unsigned char DAT_1436d8ca8;
extern unsigned char DAT_1436d8cac;
extern unsigned char DAT_143827bd4;
extern unsigned char DAT_143848a90;
extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern unsigned int DAT_145c08ea0;
extern unsigned char DAT_1438488fc;
extern NiRTTI DAT_145c08ec0;

class BSReadWriteLockScope {
public:
    BSReadWriteLock* pLock;
    BSReadWriteLockScope(BSReadWriteLock* apLock) : pLock(apLock) {
        pLock->LockForRead();
    }
    ~BSReadWriteLockScope() {
        if (pLock)
            pLock->UnlockRead();
    }
};

class NiExtraDataSet {
public:
    unsigned char pad0[0x10];
    unsigned int usSize;        // +0x10
    unsigned char pad14[0x04];
    BSReadWriteLock kLock;      // +0x18

    unsigned int GetSize() {
        BSReadWriteLockScope lock(&kLock);
        return usSize;
    }
};

class NiCloningProcess {
public:
    unsigned char pad00[0x08];
    BSTScatterTable<NiObject*, NiObject*, 256> kCloneMap;     // +0x08 (0x28B)
    unsigned char pad30[0x08];
    BSTScatterTable<NiObject*, bool, 256> kProcessMap;        // +0x38 (0x28B)
    unsigned int eCopyType;                            // +0x60
    unsigned char cAppendChar;                         // +0x64
    unsigned char pad65[0x03];
    NiPoint3 kScale;                                   // +0x68

    NiCloningProcess() {
        kCloneMap.pSentinel = &DAT_1436d8ca8;
        kProcessMap.pSentinel = &DAT_1436d8cac;
        eCopyType = DAT_145c08ea0;
        cAppendChar = DAT_1438488fc;
        kScale.x = DAT_1438487d0;
        kScale.y = DAT_1438487d4;
        kScale.z = DAT_1438487d8;
    }
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const; // slot 2 (+0x10)
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* pkSceneObject; // +0x10
    virtual void _cpad_3();
    virtual void _cpad_4();
    virtual void _cpad_5();
    virtual void _cpad_6();
    virtual void _cpad_7();
    virtual void _cpad_8();
    virtual void _cpad_9();
    virtual void _cpad_10();
    virtual void _cpad_11();
    virtual void _cpad_12();
    virtual void _cpad_13();
    virtual void _cpad_14();
    virtual void _cpad_15();
    virtual void _cpad_16();
    virtual void _cpad_17();
    virtual void _cpad_18();
    virtual void _cpad_19();
    virtual void _cpad_20();
    virtual void _cpad_21();
    virtual void _cpad_22();
    virtual void _cpad_23();
    virtual void _cpad_24();
    virtual void _cpad_25();
    virtual void _cpad_26();
    virtual void _cpad_27();
    virtual void _cpad_28();
    virtual void _cpad_29();
    virtual void _cpad_30();
    virtual void _cpad_31();
    virtual void _cpad_32();
    virtual void _cpad_33();
    virtual void _cpad_34();
    virtual void _cpad_35();
    virtual void _cpad_36();
    virtual void _cpad_37();
    virtual void _cpad_38();
    virtual void _cpad_39();
    virtual void SetSceneGraphObject(NiAVObject* pkNewObject); // +0x140
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;           // +0x10
    NiTimeController* m_spControllers; // +0x18
    NiExtraDataSet* m_spExtraData;  // +0x20
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;             // +0x28
    NiTransform m_kLocal;           // +0x30
    NiTransform m_kWorld;           // +0x70
    unsigned char padb0[0x50];
    NiPointer<NiCollisionObject> m_spCollisionObject; // +0x100
    unsigned char pad108[0x18];

    void CopyMembers(NiAVObject* pkDest, NiCloningProcess& kCloning);
};

class NiNode : public NiAVObject {
public:
    unsigned char pad120[0x08];
    NiAVObject** m_pChildren;       // +0x128
    unsigned short m_usAllocSize;   // +0x130
    unsigned short m_usNumChildren; // +0x132
    unsigned short m_usGrowBy;      // +0x134
    unsigned char pad136[0x0a];

    NiNode(unsigned int uiInitialSize);
};

template <class T>
inline T* NiDynamicCast(NiObject* pkObj) {
    return (pkObj && pkObj->GetRTTI() == &DAT_145c08ec0) ? static_cast<T*>(pkObj) : 0;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
    unsigned int QSize() const { return this->size; }
    bool Reserve(unsigned int auiCount) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return this->InitialReserve(functor, auiCount, sizeof(T));
    }
    unsigned int AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
};

namespace {
    struct ChildBoneAccum {
        short sParent;      // +0x00
        short sFirstChild;  // +0x02
        short sNumChildren; // +0x04
        short sNextSibling; // +0x06
        NiNode* pNode;      // +0x08
        bool b0;            // +0x10
        bool b1;            // +0x11
        bool b2;            // +0x12
        unsigned char pad13[5];
    };

    void TraverseChildGraph(BSScrapArray<ChildBoneAccum>& arAccum, int aiParent, const NiNode* apNode);
    inline int CanFlatten(const NiNode* apNode) {
        if (!apNode->m_spControllers && !apNode->m_spCollisionObject) {
            NiExtraDataSet* pExtra = apNode->m_spExtraData;
            if (!pExtra || static_cast<unsigned short>(pExtra->GetSize()) == 0)
                return 1;
        }
        return 0;
    }
    inline void AddNodeToAccum(BSScrapArray<ChildBoneAccum>& arAccum, int aiParent, int& aiPrevSibling, NiNode* apNode) {
        int bCanFlatten = CanFlatten(apNode);
        unsigned char bFlag = static_cast<unsigned char>(bCanFlatten);
        unsigned int uiIdx = arAccum.AddUninitialized();
        ChildBoneAccum& entry = arAccum[uiIdx];
        entry.sParent = static_cast<short>(aiParent);
        entry.sFirstChild = -1;
        entry.sNumChildren = 0;
        entry.sNextSibling = -1;
        entry.pNode = apNode;
        entry.b0 = (bFlag == 0);
        entry.b1 = false;
        entry.b2 = false;
        if (aiParent >= 0) {
            ChildBoneAccum& parent = arAccum[aiParent];
            if (parent.sNumChildren++ == 0)
                parent.sFirstChild = static_cast<short>(uiIdx);
        }
        if (aiPrevSibling >= 0) {
            arAccum[aiPrevSibling].sNextSibling = static_cast<short>(uiIdx);
        }
        aiPrevSibling = static_cast<int>(uiIdx);
        TraverseChildGraph(arAccum, static_cast<int>(uiIdx), apNode);
    }
}

class BSFlattenedBoneTree : public NiNode {
public:
    struct FlattenedBoneTransform : public NiTransform {
        FlattenedBoneTransform() { m_fScale = 1.0f; }
        FlattenedBoneTransform& operator=(const NiTransform& r) {
            NiTransform::operator=(r);
            return *this;
        }
    };
    struct FlattenedBone {
        FlattenedBoneTransform m_kLocal;  // +0x00
        FlattenedBoneTransform m_kWorld;  // +0x40
        short sParent;                    // +0x80
        short sFirstChild;                // +0x82
        short sNumChildren;               // +0x84
        short sNextSibling;               // +0x86
        NiPointer<NiNode> spBone;         // +0x88
        BSFixedString sName;              // +0x90
    };

    static void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }
    static void* operator new[](size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }

    BSFlattenedBoneTree(unsigned int auiInitialSize)
        : NiNode(auiInitialSize), iNumBones(0), uiPad144(0), pBones(0) {
        kBoneMap.pSentinel = &DAT_143827bd4;
    }

    static NiAVObject* ConvertNodeTree(NiAVObject* apSrcRoot);

    int iNumBones;                  // +0x140
    unsigned int uiPad144;          // +0x144
    FlattenedBone* pBones;          // +0x148
    unsigned char pad150[0x08];     // +0x150
    BSTScatterTable<BSFixedString, int, 8> kBoneMap; // +0x158
};

// src: PC_PDB_2019 0x141ba0ad0
NiAVObject* BSFlattenedBoneTree::ConvertNodeTree(NiAVObject* apSrcRoot)
{
    NiAVObject* pRet = apSrcRoot;
    if (!DAT_143848a90 || !apSrcRoot)
        return apSrcRoot;

    NiNode* pSrcRoot = NiDynamicCast<NiNode>(apSrcRoot);
    if (pSrcRoot) {

    BSScrapArray<ChildBoneAccum> srcInfoA;
    srcInfoA.Reserve(100);

    int iPrevSibling = -1;
    unsigned int uiNumChildren = pSrcRoot->m_usNumChildren;
    for (unsigned int i = 0; i < uiNumChildren; ++i) {
        NiNode* pChild = NiDynamicCast<NiNode>(pSrcRoot->m_pChildren[i]);
        if (!pChild)
            continue;

        AddNodeToAccum(srcInfoA, -1, iPrevSibling, pChild);
    }

    unsigned int uiCount = srcInfoA.QSize();
    unsigned int c0 = 0, c1 = 0, c2 = 0;
    for (unsigned int j = 0; j < uiCount; ++j) {
        if (srcInfoA[j].b0)
            ++c0;
        else if (srcInfoA[j].b1)
            ++c1;
        else if (srcInfoA[j].b2)
            ++c2;
    }
    if (c0 + c1 + c2 >= uiCount)
        return pRet;

    BSFlattenedBoneTree* pTree = new BSFlattenedBoneTree(pSrcRoot->m_usGrowBy);
    unsigned int uiNumBones = srcInfoA.QSize();
    pTree->iNumBones = static_cast<int>(uiNumBones);
    FlattenedBone* pBoneMem = static_cast<FlattenedBone*>(MemoryManager::Instance().Allocate(sizeof(FlattenedBone) * uiNumBones, 16, true));
    FlattenedBone* pCur = pBoneMem;
    unsigned int uiRem = uiNumBones;
    do {
        pCur = new (pCur) FlattenedBone();
        ++pCur;
    } while (--uiRem);
    pTree->pBones = pBoneMem;

    {
        NiPointer<NiCollisionObject> spCol = pSrcRoot->m_spCollisionObject;
        pSrcRoot->m_spCollisionObject = 0;
        if (pSrcRoot->m_spCollisionObject && pSrcRoot->m_spCollisionObject->pkSceneObject != pSrcRoot) {
            pSrcRoot->m_spCollisionObject->SetSceneGraphObject(pSrcRoot);
        }

        NiCloningProcess cloning;
        pSrcRoot->CopyMembers(pTree, cloning);

        pTree->m_spCollisionObject = spCol;
        if (pTree->m_spCollisionObject && pTree->m_spCollisionObject->pkSceneObject != pTree) {
            pTree->m_spCollisionObject->SetSceneGraphObject(pTree);
        }
    }

    unsigned int uiAttach = pSrcRoot->m_usNumChildren;
    for (unsigned int j = 0; j < uiAttach; ++j) {
        NiAVObject* pChild = pSrcRoot->m_pChildren[j];
        if (pChild) {
            (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*, bool)>(*reinterpret_cast<const char* const*>(pTree) + 0x1d0))(pTree, pChild, true);
        }
    }

    for (int i = pTree->iNumBones - 1; i >= 0; --i) {
        FlattenedBone& bone = pTree->pBones[i];
        const ChildBoneAccum& info = srcInfoA[i];
        NiNode* pBone = info.pNode;
        bone.m_kLocal = pBone->m_kLocal;
        bone.m_kWorld = pBone->m_kWorld;
        bone.sName = pBone->m_name;
        bone.sParent = info.sParent;
        bone.sFirstChild = info.sFirstChild;
        bone.sNumChildren = info.sNumChildren;
        bone.sNextSibling = info.sNextSibling;
        bone.spBone = 0;

        if (bone.sName.QLength()) {
            unsigned int h = BSCRC32::HashPtr(reinterpret_cast<unsigned __int64>(bone.sName.pData));
            BSTScatterTableKernel<BoneNameMapTraits>::NoOpPreviousValueFunctor kFunctor;
            BSTScatterTable<BSFixedString, int, 8>* pMap = &pTree->kBoneMap;
            if (!pMap->SetAt(pMap->pEntries, h, bone.sName, i, kFunctor)) {
                do {
                    pMap->Rehash();
                } while (!pMap->SetAt(pMap->pEntries, h, bone.sName, i, kFunctor));
            }
        }

        if (!info.b0 && !info.b1 && !info.b2) {
            (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*)>(*reinterpret_cast<const char* const*>(pBone->m_pkParent) + 0x1e8))(pBone->m_pkParent, pBone);
        } else {
            bone.spBone = pBone;
        }
    }

    NiNode* pParent = pSrcRoot->m_pkParent;
    if (pParent) {
        (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*)>(*reinterpret_cast<const char* const*>(pParent) + 0x1e8))(pParent, pSrcRoot);
        (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*, bool)>(*reinterpret_cast<const char* const*>(pParent) + 0x1d0))(pParent, pTree, true);
    }

        return pTree;
    }
    return pRet;
}
}   // namespace f4m_141ba0ad0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
