// src/f4staging/f4blk_141ba0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint4.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x141ba13a0
namespace f4m_141ba13a0 {
struct RefCounted_141ba13a0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                       
};

struct Guard_141ba13a0
{
    RefCounted_141ba13a0* object;        
    int32_t state;                       
};

struct DeferredContext_141ba13a0
{
    void** valueSlot;                    
    Guard_141ba13a0* guard;              
};

void FUN_141ba2d90(void* manager, DeferredContext_141ba13a0* context);

struct Manager_141ba13a0
{
    bool FUN_141ba13a0(void* value, Guard_141ba13a0* guard);
};

bool Manager_141ba13a0::FUN_141ba13a0(void* value, Guard_141ba13a0* guard)
{
    void* manager = this;
    RefCounted_141ba13a0* object = guard->object;
    if (object != nullptr)
    {
        guard->object = nullptr;
        long count0 = _InterlockedDecrement(&object->refCount);
        if (count0 == 0)
            object->unk08();
    }

    guard->state = -1;

    DeferredContext_141ba13a0 deferred;
    deferred.guard = guard;
    deferred.valueSlot = &value;

    FUN_141ba2d90(manager, &deferred);

    return guard->object != nullptr;
}
}   // namespace f4m_141ba13a0

// @f4 0x141ba1420
namespace f4m_141ba1420 {
// src: PC_PDB_2019 (NiRefObject, reduced)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    NiPointer& operator=(T* pObject)
    {
        T* old = m_pObject;
        if (old != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSFixedString;

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject : public NiRefObject
{
public:
    char pad_10[0x108 - 0x10];
    unsigned __int64 m_uFlags;

    bool IsFlattened() const { return (m_uFlags >> 50) & 1; }
};

// src: PC_PDB_2019
class BSFlattenedBoneRef
{
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PC_PDB_2019
class BSFlattenedBoneTree : public NiAVObject
{
public:
    struct FlattenedBone
    {
        char pad_00[0x88];
        NiAVObject* pExternalObject;
        char pad_90[0x98 - 0x90];
        bool bExternal;
        char pad_99[0xa0 - 0x99];
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);

    char pad_110[0x140 - 0x110];
    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
};

// src: PC_PDB_2019 (the lambda of GetBoneByName, as a functor)
struct GetBoneByNameVisitor
{
    const BSFixedString& rName;
    BSFlattenedBoneRef& rOutRef;
    BSFlattenedBoneTree*& rpBoneTree;

    GetBoneByNameVisitor(const BSFixedString& arName, BSFlattenedBoneRef& arOutRef, BSFlattenedBoneTree*& arpBoneTree)
        : rName(arName), rOutRef(arOutRef), rpBoneTree(arpBoneTree) {}
    GetBoneByNameVisitor(const GetBoneByNameVisitor& arOther)
        : rName(arOther.rName), rOutRef(arOther.rOutRef), rpBoneTree(arOther.rpBoneTree) {}
};

extern "C" int FUN_141ba2cc0(NiAVObject* apObject, GetBoneByNameVisitor aFunctor);

// src: PC_PDB_2019 0x141ba1420
bool BSFlattenedBoneTree::GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef)
{
    arOutRef.spBaseObj = 0;
    arOutRef.iBone = -1;
    BSFlattenedBoneTree* pboneTree = 0;
    FUN_141ba2cc0(apRoot, GetBoneByNameVisitor(arName, arOutRef, pboneTree));
    if (pboneTree && !arOutRef.spBaseObj && pboneTree->IsFlattened()) {
        for (int i = 0; !arOutRef.spBaseObj && i < pboneTree->iBoneCount; ++i) {
            FlattenedBone& bone = pboneTree->pBoneA[i];
            if (bone.bExternal)
                GetBoneByName(bone.pExternalObject, arName, arOutRef);
        }
    }
    return arOutRef.spBaseObj != 0;
}
}   // namespace f4m_141ba1420

// @f4 0x141ba1510
namespace f4m_141ba1510 {
struct Arg1;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

unsigned __int64 FUN_141ba1f70(unsigned __int64, unsigned int);
unsigned int FUN_141ba1860(unsigned __int64, void*);
void FUN_141ba1590(unsigned __int64, unsigned int);
void FUN_141ba4720(Arg1*);

unsigned char FUN_141ba1510(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	unsigned __int64 r0 = FUN_141ba1f70(auiArg0, 1);
	if (r0)
	{
	unsigned int r1 = FUN_141ba1860(r0, &apArg1->k10);
	if ((int)((unsigned int)r1) < 0)
	{
	return 0;
	}
	FUN_141ba1590(r0, (unsigned int)r1);
	return 1;
	}
	FUN_141ba4720(apArg1);
	return 0;
	}
	}
	return 0;
}
}   // namespace f4m_141ba1510

// @f4 0x141ba1590
namespace f4m_141ba1590 {
class NiNode;

// Stand-in for NiAVObject (PC_PDB_2019 size 0x120): the scene graph object, NiObjectNET's name and the transforms.
class NiAVObject : public NiRefObject
{
public:
    void DetachFromScenegraph();   // 0x141ba4720

    BSFixedString m_kName;                 // 0x10
    void* m_spControllers;                 // 0x18
    void* m_ppkExtra;                      // 0x20
    NiNode* m_pkParent;                    // 0x28
    NiTransform m_kLocal;                  // 0x30
    NiTransform m_kWorld;                  // 0x70
    NiPoint4 m_kWorldBound;                // 0xb0
    NiTransform m_kPreviousWorld;          // 0xc0
    void* m_spCollisionObject;             // 0x100
    uint64_t m_uFlags;                     // 0x108
    void* m_pUserData;                     // 0x110
    float m_fFadeAmount;                   // 0x118
    uint8_t m_eMultType;                   // 0x11c
    uint8_t m_ucMeshLODFadingLevel;        // 0x11d
    uint8_t m_ucCurrentMeshLODLevel;       // 0x11e
    uint8_t m_ucPreviousMeshLODLevel;      // 0x11f
};

// Stand-in for NiNode's child array (NiTObjectArray<NiPointer<NiAVObject>>, 0x18 bytes with its own vftable).
class NiAVObjectChildArray
{
public:
    virtual ~NiAVObjectChildArray();
    NiAVObject** m_pBase;                  // +0x08
    uint16_t m_usMaxSize;                  // +0x10
    uint16_t m_usSize;                     // +0x12
    uint16_t m_usESize;                    // +0x14
    uint16_t m_usGrowBy;                   // +0x16
};

// Stand-in for NiNode (PC_PDB_2019 size 0x140).
class NiNode : public NiAVObject
{
public:
    NiAVObjectChildArray m_kChildren;      // 0x120
    uint32_t DirtyState;                   // 0x138
    float fMeshLODFadeAmount;              // 0x13c
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& a_crc, uint64_t a_data, unsigned int a_seed);   // 0x141b10830
}

struct ScatterTableEntry141ba29f0;

// Stand-in for BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ...>>: the bookkeeping of the bone
// name map and the removal's `this` (0x141ba29f0 takes the entry array, the hash, the key and, by reference, a
// pointer to the int that receives the removed value). The names of the bookkeeping fields are reasoned from that
// function: the bucket count masks the hash, the sentinel ends every chain.
struct ScatterTableKernel141ba29f0
{
    uint32_t unk00;                                  // 0x00
    uint32_t m_uiBucketCount;                        // 0x04
    uint32_t m_uiFreeCount;                          // 0x08
    uint32_t unk0C;                                  // 0x0c
    ScatterTableEntry141ba29f0* m_pkSentinel;        // 0x10
    void* unk18;                                     // 0x18
    ScatterTableEntry141ba29f0* m_pkEntries;         // 0x20

    bool Remove(const BSFixedString& a_key, unsigned int* a_value);
    // Q14: the form that takes the caller's own pointer to the out value (the loop below sets it once, before it runs).
    bool Remove(const BSFixedString& a_key, unsigned int* a_value, unsigned int** a_functor);
};

// Stand-in for BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> (0x30 bytes): the bone name map.
struct ScatterTable141ba29f0
{
    virtual ~ScatterTable141ba29f0();

    ScatterTableKernel141ba29f0 m_kernel;            // 0x08
};

bool FUN_141ba29f0(
    ScatterTableKernel141ba29f0* kernel,
    ScatterTableEntry141ba29f0* entries,
    unsigned int hash,
    const BSFixedString* key,
    unsigned int** functor);

inline bool ScatterTableKernel141ba29f0::Remove(const BSFixedString& a_key, unsigned int* a_value)
{
    // Q14: the key's string pointer is read before the out value is set: this order is what the game's code keeps.
    uint64_t data = reinterpret_cast<uint64_t>(a_key.pData);
    unsigned int crc;
    *a_value = 0xFFFFFFFF;
    BSCRC32::GenerateCRC(crc, data, 0);
    unsigned int* functor = a_value;
    return FUN_141ba29f0(this, m_pkEntries, crc, &a_key, &functor);
}

inline bool ScatterTableKernel141ba29f0::Remove(const BSFixedString& a_key, unsigned int* a_value, unsigned int** a_functor)
{
    // Q14: as above, the key's string pointer is read first.
    uint64_t data = reinterpret_cast<uint64_t>(a_key.pData);
    unsigned int crc;
    *a_value = 0xFFFFFFFF;
    BSCRC32::GenerateCRC(crc, data, 0);
    return FUN_141ba29f0(this, m_pkEntries, crc, &a_key, a_functor);
}

class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform m_kLocal;               // 0x00
        NiTransform m_kWorld;               // 0x40
        int16_t sParentIndex;               // 0x80 (negative: no parent)
        int16_t sFirstChild;                // 0x82 (negative: no child)
        uint16_t usChildCount;              // 0x84
        int16_t sNextSibling;               // 0x86 (negative: last sibling)
        NiAVObject* m_spObject;             // 0x88
        BSFixedString m_kName;              // 0x90
        uint8_t ucPad98;                    // 0x98

        void Clear();   // 0x141ba2380
    };

    int iBoneCount;                         // 0x140
    int iExpandedBoneCount;                 // 0x144
    FlattenedBone* pBoneA;                  // 0x148
    ScatterTable141ba29f0 BoneMap;          // 0x150

    void RemoveBone(unsigned int aBoneIndex);
};

// src: PC_PDB_2019 0x141ba1590
// Takes one bone out of the tree: unlinks it from its parent, then removes each of its children (scene graph
// object, name map entry) and clears it, and does the same with the bone itself.
void BSFlattenedBoneTree::RemoveBone(unsigned int aBoneIndex)
{
    FlattenedBone& bone = pBoneA[aBoneIndex];

    // Unlink the bone from its parent.
    if (bone.sParentIndex >= 0) {
        FlattenedBone& parent = pBoneA[bone.sParentIndex];
        if (parent.sFirstChild == aBoneIndex) {
            parent.sFirstChild = bone.sNextSibling;
        } else {
            for (unsigned int i = 0; i < parent.usChildCount; ++i) {
                FlattenedBone& firstChild = pBoneA[parent.sFirstChild];
                if (firstChild.sNextSibling == aBoneIndex) {
                    firstChild.sNextSibling = bone.sNextSibling;
                    break;
                }
            }
        }
        --parent.usChildCount;
    }

    // Remove the children. Q14: a guarded do-while with the pointer to the map's out value set up once, before
    // the loop: this is the shape the game's code has (the pointer's store sits in the loop preheader).
    unsigned int i = 0;
    unsigned int index;                    // the value the map hands back; not used
    int16_t child = bone.sFirstChild;
    if (i < bone.usChildCount) {
        unsigned int* pIndex = &index;
        do {
            FlattenedBone& childBone = pBoneA[child];
            child = childBone.sNextSibling;
            if (childBone.m_spObject) {
                childBone.m_spObject->DetachFromScenegraph();
            }
            BoneMap.m_kernel.Remove(childBone.m_kName, &index, &pIndex);
            childBone.Clear();
        } while (++i < bone.usChildCount);
    }

    // Remove the bone itself.
    if (bone.m_spObject) {
        bone.m_spObject->DetachFromScenegraph();
    }

    BoneMap.m_kernel.Remove(bone.m_kName, &index);
    bone.Clear();
}
}   // namespace f4m_141ba1590

// @f4 0x141ba1790
namespace f4m_141ba1790 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct NiRefObject {
    virtual ~NiRefObject() throw();
    virtual void DeleteThis();
    volatile long refCount;
};

struct BoneRef_FUN_141ba1790
{
    ~BoneRef_FUN_141ba1790() throw()
    {
        NiRefObject* n = node;
        if (n && AtomicDecrement(&n->refCount) == 0)
            n->DeleteThis();
    }
    NiRefObject* node;
};

struct BoneEntry_141ba1790
{
    ~BoneEntry_141ba1790() throw() {}
    char pad[0x88];
    BoneRef_FUN_141ba1790 node;     // 0x88
    BSFixedString name;             // 0x90
    char tail[0x08];
};

struct BSAVObjectBase_FUN_141b989c0
{
    virtual ~BSAVObjectBase_FUN_141b989c0() throw();
    char reserved[0x138];
};

struct BoneArrayMember_FUN_1414aa060
{
    ~BoneArrayMember_FUN_1414aa060() throw();
    char reserved[8];
};

// src: RTTI
class BSFlattenedBoneTree : public BSAVObjectBase_FUN_141b989c0
{
public:
    virtual ~BSFlattenedBoneTree() throw();

    uint32_t boneCount;                 // 0x140
    uint32_t pad144;
    BoneEntry_141ba1790* bones;         // 0x148
    char pad150[8];
    BoneArrayMember_FUN_1414aa060 member;   // 0x158
};

BSFlattenedBoneTree::~BSFlattenedBoneTree() throw()
{
    uint32_t count = boneCount;
    if (count)
    {
        if (bones)
        {
            BoneEntry_141ba1790* e = bones;
            for (uint32_t n = count; n != 0; --n, ++e)
                e->~BoneEntry_141ba1790();
            BoneEntry_141ba1790* array = bones;
            if (array)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(array, true);
            }
        }
    }
}
}   // namespace f4m_141ba1790

// @f4 0x141ba1860
namespace f4m_141ba1860 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aullData, unsigned int auiSeed);
}

struct BoneMapEntry {
    BSFixedString Key;
    int Value;
    BoneMapEntry* pNext;
};

class BoneMapTable {
public:
    uint32_t uiUnk00;
    uint32_t uiUnk04;
    uint32_t uiUnk08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    BoneMapEntry* pTerminator;
    uint64_t ullUnk20;
    BoneMapEntry* pTable;

    unsigned int CalcHash(const BSFixedString& arKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }

    const BoneMapEntry* FindEntryInChain(const BoneMapEntry* apEntry, const BSFixedString& arKey) const {
        const BoneMapEntry* pResult = 0;
        if (apEntry != 0 && apEntry->pNext != 0) {
            do {
                if (apEntry->Key.pData == arKey.pData) {
                    pResult = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry != 0 && apEntry != pTerminator);
        }
        return pResult;
    }

    bool GetAt(const BSFixedString& arKey, int& arValue) const {
        unsigned int uiHash = CalcHash(arKey);
        const BoneMapEntry* pFound = 0;
        if (pTable != 0) {
            pFound = FindEntryInChain(&pTable[uiHash & (uiSize - 1)], arKey);
        }
        bool bFound = (pFound != 0);
        if (bFound) {
            arValue = pFound->Value;
        }
        return bFound;
    }
};

class NiNode {
public:
    uint64_t ullNodeData[40];
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct FlattenedBone;

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    BoneMapTable BoneMap;

    // src: PC_PDB_2019 0x141ba1860
    int GetBoneIndex(BSFixedString const& arBoneName) const;
};

// src: PC_PDB_2019 0x141ba1860
int BSFlattenedBoneTree::GetBoneIndex(BSFixedString const& arBoneName) const {
    int iResult = -1;
    int iIndex;
    if (BoneMap.GetAt(arBoneName, iIndex)) {
        if (iIndex >= 0 && iIndex < iBoneCount) {
            iResult = iIndex;
        }
    }
    return iResult;
}
}   // namespace f4m_141ba1860

// @f4 0x141ba1bc0
namespace f4m_141ba1bc0 {
extern "C" int FUN_141ba1860(void* self);
extern "C" void* FUN_141ba1910(void* self, uint32_t index, void* out);

extern "C" void* FUN_141ba1bc0(void* self, void* out, void* out2)
{
    int index = FUN_141ba1860(self);
    if (index >= 0) {
        return FUN_141ba1910(self, static_cast<uint32_t>(index), out2);
    }
    return nullptr;
}
}   // namespace f4m_141ba1bc0

// @f4 0x141ba1c10
namespace f4m_141ba1c10 {
class NiNode {};

struct FlattenedBone_141ba1c10
{
	char pad00[0x88];
	NiNode* object;
	char pad90[0x10];
};

class BSFlattenedBoneTree : public NiNode
{
	char pad0[0x148];
	FlattenedBone_141ba1c10* pBoneA; // src: PDB 1.10.155

public:
	NiNode* GetBoneNode(int aiBone) const; // src: PC_PDB_2019 0x141ba1c10
};

NiNode* BSFlattenedBoneTree::GetBoneNode(int aiBone) const
{
	NiNode* pkNode = nullptr;
	BSFlattenedBoneTree* pkResult = const_cast<BSFlattenedBoneTree*>(this);
	if (aiBone < 0)
		return pkResult;
	FlattenedBone_141ba1c10* bone = pkResult->pBoneA + aiBone;
	if (bone->object != nullptr)
		pkNode = bone->object;
	return pkNode;
}
}   // namespace f4m_141ba1c10

// @f4 0x141ba1c50
namespace f4m_141ba1c50 {
struct Slot_141ba1c50
{
    char pad00[0x88];
    void* object;               // 0x88
    char pad90[0xa0 - 0x90];
};

class Owner_141ba1c50
{
public:
    void* FUN_141ba1c50();
    int FUN_141ba1860();

    char pad00[0x148];
    Slot_141ba1c50* slots;      // 0x148
};

void* Owner_141ba1c50::FUN_141ba1c50()
{
    void* result = 0;
    int index = FUN_141ba1860();
    if (index >= 0)
    {
        Slot_141ba1c50* slot = (Slot_141ba1c50*)((char*)slots + (int64_t)index * sizeof(Slot_141ba1c50));
        if (slot->object)
            result = slot->object;
    }
    return result;
}
}   // namespace f4m_141ba1c50

// @f4 0x141ba1d10
namespace f4m_141ba1d10 {
void FUN_141b99210(void*, void*, int);
void FUN_141ba2090(void*);
void FUN_141ba2270(void*, void*, int);

void FUN_141ba1d10(void* apArg1, void* apArg2, int apArg3)
{
    FUN_141ba2270(apArg1, apArg2, apArg3);
    FUN_141b99210(apArg1, apArg2, apArg3);
    FUN_141ba2090(apArg1);
}
}   // namespace f4m_141ba1d10

// @f4 0x141ba1d60
namespace f4m_141ba1d60 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_141ba2270();
void FUN_141b99400(unsigned __int64, Arg1*, unsigned int);
void FUN_141ba2090(unsigned __int64);

void FUN_141ba1d60(unsigned __int64 auiArg0, Arg1* apArg1, unsigned int auiArg2)
{
	if (!((unsigned char)(apArg1->u10 >> 1) & 1))
	{
	FUN_141ba2270();
	}
	FUN_141b99400(auiArg0, apArg1, (unsigned int)auiArg2);
	FUN_141ba2090(auiArg0);
}
}   // namespace f4m_141ba1d60

// @f4 0x141ba1dc0
namespace f4m_141ba1dc0 {
void FUN_141b997a0(void*, void*, int);
void FUN_141ba2090(void*);
void FUN_141ba2270(void*, void*, int);

void FUN_141ba1dc0(void* apArg1, void* apArg2, int apArg3)
{
    FUN_141ba2270(apArg1, apArg2, apArg3);
    FUN_141b997a0(apArg1, apArg2, apArg3);
    FUN_141ba2090(apArg1);
}
}   // namespace f4m_141ba1dc0

// @f4 0x141ba1e10
namespace f4m_141ba1e10 {
void FUN_141b998d0(void*, void*);
void FUN_141ba2270(void*, void*);

void FUN_141ba1e10(void* apArg1, void* apArg2)
{
    FUN_141ba2270(apArg1, apArg2);
    FUN_141b998d0(apArg1, apArg2);
}
}   // namespace f4m_141ba1e10

// @f4 0x141ba1e40
namespace f4m_141ba1e40 {
// Shared headers

// Forward declarations
class NiRefObject;
class NiObject;
class NiObjectNET;
class NiAVObject;
class NiNode;
class BSFixedString;
class FlattenedBone;

// BSFixedString: a string reference (8 bytes)
class BSFixedString {
public:
    void* pData; // BSStringPool::Entry*
};

// NiRefObject: the base of the Ni hierarchy
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
};

// NiObject: empty extension of NiRefObject
class NiObject : public NiRefObject {
};

// NiObjectNET: adds name and controllers
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    void* m_spControllers; // NiPointer<NiTimeController>
    void* pExtra;          // NiExtraDataContainer*
};

// NiAVObject: adds transforms and bounds
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    // Other fields not used in this function
};

// NiNode: adds children list
class NiNode : public NiAVObject {
public:
    virtual ~NiNode();
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

// FlattenedBone: a bone entry (not used in this function)
class FlattenedBone {
};

// BSFlattenedBoneTree: the bone tree
class BSFlattenedBoneTree : public NiNode {
public:
    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    // BSTHashMap<BSFixedString,int,BSTDefaultScatterTable> BoneMap;

    int GetBoneIndex(const BSFixedString& name) const;
    NiNode* GetOrCreateBoneNode(int index, bool& bdefer);
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

// src: PC_PDB_2019 0x141ba1e40
NiAVObject* BSFlattenedBoneTree::GetObjectByName(const BSFixedString& arName)
{
    bool bdefer = true;
    NiNode* result = nullptr;
    int index = GetBoneIndex(arName);
    if (index >= 0)
        result = GetOrCreateBoneNode(index, bdefer);
    NiNode* final_result = result;
    if (result == nullptr)
        final_result = (NiNode*)NiNode::GetObjectByName(arName);
    return final_result;
}
}   // namespace f4m_141ba1e40

// @f4 0x141ba1eb0
namespace f4m_141ba1eb0 {
// Searches a scene graph, down to the given depth, for a flattened bone tree.

class NiNode;

// Run-time type information of a scene graph class.  src: modding community (class name)
class NiRTTI {
public:
    const char* name;
    const NiRTTI* baseRTTI;
};

// Base of the scene graph objects.  src: PC_PDB_2019 (class name)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk_01();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** children;
    uint16_t childCapacity;
    uint16_t childSize;
    uint16_t childEffectiveSize;
    uint16_t childGrowBy;
};

// The run-time type information of BSFlattenedBoneTree.  src: reasoned name
extern NiRTTI DAT_145c08f18;

// src: PC_PDB_2019 (class name)
class BSFlattenedBoneTree : public NiNode {
public:
    // src: PC_PDB_2019 0x141ba1eb0
    static const BSFlattenedBoneTree* Find(const NiAVObject* object, int depth);
    // src: PC_PDB_2019 0x141ba1f70
    static BSFlattenedBoneTree* Find(NiAVObject* object, int depth);
};

// src: PC_PDB_2019 0x141ba1eb0
const BSFlattenedBoneTree* BSFlattenedBoneTree::Find(const NiAVObject* object, int depth)
{
    const BSFlattenedBoneTree* found = 0;
    if (object) {
        if (object->GetRTTI() == &DAT_145c08f18) {
            found = static_cast<const BSFlattenedBoneTree*>(object);
        } else if (depth > 0) {
            const NiNode* node = object->IsNode();
            if (node) {
                uint32_t i = 0;
                do {
                    if (i >= node->childSize) {
                        break;
                    }
                    found = Find(node->children[i++], depth - 1);
                } while (!found);
            }
        }
    }
    return found;
}
}   // namespace f4m_141ba1eb0

// @f4 0x141ba1f70
namespace f4m_141ba1f70 {
class NiRTTI;
class NiNode;

class NiAVObject
{
public:
    virtual void V00();
    virtual void V01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void V03();
    virtual NiNode* GetAsNiNode();
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad008[0x120];
    NiAVObject** m_pkChildren;
    unsigned short usMaxSize;
    unsigned short usSize;
};

extern const NiRTTI DAT_145c08f18;

class BSFlattenedBoneTree : public NiNode
{
public:
    static BSFlattenedBoneTree* Find(NiAVObject* apRoot, int aDepth);
};

// src: PC_PDB_2019 0x141ba1f70
BSFlattenedBoneTree* BSFlattenedBoneTree::Find(NiAVObject* apRoot, int aDepth)
{
    BSFlattenedBoneTree* result = nullptr;
    if (apRoot != nullptr) {
        if (apRoot->GetRTTI() == &DAT_145c08f18)
            result = (BSFlattenedBoneTree*)apRoot;
        else if (aDepth > 0) {
            NiNode* node = apRoot->GetAsNiNode();
            if (node != nullptr) {
                unsigned int index = 0;
                while (result == nullptr && index < node->usSize) {
                    NiAVObject* child = node->m_pkChildren[index];
                    result = Find(child, aDepth - 1);
                    ++index;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ba1f70
