// src/f4staging/f4blk_1405b0000_2_f4_mbsfixedstring-nipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x1405b2380
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1405b2380 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405b2380 (function name, parameter names and the locals)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; untouched ranges are gaps named by their offset)
// The body builds on another contributor's attempt at this row, rewritten with the PDB's names and layouts.

class NiAVObject;
class NiNode;
class NiObjectNET;
class TESNPC;

// src: PDB 1.10.155 (namespace, GenerateCRC and its parameters)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: PDB 1.10.155 (class, the member, DecRefCount reached through the base)
template <class TMember>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator TMember*() const { return m_pObject; }
    TMember* operator->() const { return m_pObject; }

    TMember* m_pObject;   // 00
};

// src: PDB 1.10.155 (class template, operator[] and the members this function uses)
template <class TElement, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(this->data)[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return static_cast<const TElement*>(this->data)[auiIndex]; }
};

// src: PDB 1.10.155 (entry struct and the storage members at their offsets)
template <class TMapKey, class TMapValue>
struct BSTScatterTableEntry
{
    TMapKey key;        // 00
    TMapValue value;    // 08
    BSTScatterTableEntry* pNext;   // 18
};

template <class TMapKey, class TMapValue>
struct BSTDefaultScatterTable;

template <class TMapKey, class TMapValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<TMapKey, TMapValue> Entry;

    Entry* GetAtEntry(Entry* apTable, unsigned int auiHash, const TMapKey& arKey) const
    {
        Entry* pFound = 0;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const TMapKey& arKey, TMapValue& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pEntry = GetAtEntry(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
        {
            arValue.x = pEntry->value.x;
            arValue.y = pEntry->value.y;
            arValue.z = pEntry->value.z;
        }
        return bFound;
    }

    unsigned char unknown000[0xc];
    unsigned int uiSize;          // 0c
    unsigned char unknown010[0x4];
    Entry* pTerminator;           // 18
    unsigned char unknown020[0x8];
    Entry* pTable;                // 28
};

// the PDB has no operator== for BSFixedString: compare the interned pointers (RULING 66.4)
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

// src: PDB 1.10.155 (class, the member at 0x10, GetName)
class NiObjectNET : public NiRefObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 10
    unsigned char unknown018[0x108];
};

class NiAVObject : public NiObjectNET
{
};

class BSFlattenedBoneRef;

// src: PDB 1.10.155 (class, nested struct FlattenedBone with its member, the members at their offsets, GetBoneByTransform)
class BSFlattenedBoneTree : public NiAVObject
{
public:
    struct FlattenedBone
    {
        unsigned char unknown000[0x90];
        BSFixedString Name;   // 90
        unsigned char unknown098[0x8];
    };

    static bool GetBoneByTransform(const NiAVObject* apRootParent, const NiTransform* const apTransform,
                                   BSFlattenedBoneRef& arRef);

    unsigned char unknown120[0x20];
    int iBoneCount;       // 140
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;   // 148
    unsigned char unknown150[0x30];
};

// src: PDB 1.10.155 (function name; the shared empty interned string, built on first use)
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PDB 1.10.155 (class, members at their offsets, GetName)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : iBone(-1) {}

    const BSFixedString& GetName() const
    {
        const BSFixedString* pName = &BSShaderDataEmptyPath();
        if (spBaseObj)
        {
            if (iBone >= 0)
                pName = &static_cast<BSFlattenedBoneTree*>(spBaseObj.m_pObject)->pBoneA[iBone].Name;
            else
                pName = &spBaseObj->GetName();
        }
        return *pName;
    }

    NiPointer<NiAVObject> spBaseObj;   // 00
    int iBone;                          // 08
};

class NiNode : public NiAVObject
{
};

// a .data global with no name in the shared map: the neck bone's name (cneckBoneName, src: PDB 1.10.155)
extern BSFixedString DAT_1459daf28;

namespace BSSkin
{
    class BoneData;

    // src: PDB 1.10.155 (class, members at their offsets, SetScales)
    class Instance : public NiRefObject
    {
    public:
        void SetScales(const NiPoint3A* apScales, unsigned int auiBoneCount);
        unsigned int QNumBones() const { return BoneTransA.size; }
        const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& QBones() const { return BoneA; }
        const BSTArray<const NiTransform*, BSTArrayHeapAllocator>& QBoneTransforms() const { return BoneTransA; }
        const NiAVObject* QRootParent() const { return pRootParent; }

        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;            // 10
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;      // 28
        NiPointer<BoneData> spBoneData;                                      // 40
        const NiAVObject* pRootParent;                                       // 48
        unsigned char unknown050[0x70];
    };
}

// src: PDB 1.10.155 (class, the static member)
class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apTargetSkin,
                               const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable >* apBoneScaleMap,
                               const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable >* apScaleModifiers,
                               const NiPoint3* apNeckFatAdjustment);
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable > BoneScaleMap;

// src: PC_PDB_2019 0x1405b2380
void TESNPC::ScaleSkinBones(BSSkin::Instance* apTargetSkin, const BoneScaleMap* apBoneScaleMap,
                            const BoneScaleMap* apScaleModifiers, const NiPoint3* apNeckFatAdjustment)
{
    unsigned int uiBoneCount = apTargetSkin->QNumBones();
    if (uiBoneCount && apBoneScaleMap)
    {
        MemoryManager::AutoScrapBuffer kscaleBuf(uiBoneCount * sizeof(NiPoint3A), 16);
        NiPoint3A* pScales = static_cast<NiPoint3A*>(kscaleBuf.pPtr);
        for (unsigned int uiBoneIndex = 0; uiBoneIndex < uiBoneCount; ++uiBoneIndex)
        {
            const NiAVObject* pBone = apTargetSkin->QBones()[uiBoneIndex];
            NiPoint3 kScale;
            kScale.x = 0.0f;
            kScale.y = 1.0f;
            kScale.z = 1.0f;

            BSFixedString name;
            if (pBone)
            {
                name = pBone->GetName();
            }
            else
            {
                BSFlattenedBoneRef ref;
                if (BSFlattenedBoneTree::GetBoneByTransform(apTargetSkin->QRootParent(), apTargetSkin->QBoneTransforms()[uiBoneIndex], ref))
                    name = ref.GetName();
            }

            if (name.QLength())
            {
                apBoneScaleMap->GetAt(name, kScale);
                if (apNeckFatAdjustment && name == DAT_1459daf28)
                {
                    kScale.y += apNeckFatAdjustment->y;
                    kScale.z += apNeckFatAdjustment->z;
                    kScale.x = 1.0f;
                }

                if (apScaleModifiers)
                {
                    NiPoint3 kModifier;
                    if (apScaleModifiers->GetAt(name, kModifier))
                    {
                        kScale.y += kModifier.y;
                        kScale.z += kModifier.z;
                        kScale.x = 1.0f;
                    }
                }
            }

            pScales[uiBoneIndex] = kScale;
        }
        apTargetSkin->SetScales(pScales, uiBoneCount);
    }
    else
    {
        apTargetSkin->SetScales(0, 0);
    }
}
}   // namespace f4m_1405b2380
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
