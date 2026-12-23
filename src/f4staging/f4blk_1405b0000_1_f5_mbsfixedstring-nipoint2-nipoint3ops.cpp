// src/f4staging/f4blk_1405b0000_1_f5_mbsfixedstring-nipoint2-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include <string.h>

// @f4 0x1405b1900
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1405b1900 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiAVObject;
class TESRace;

extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern char DAT_1436e408c;

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

void* AllocateDefaultAlignedBytes(size_t auiSize);

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

namespace BGSCharacterMorph
{
struct BoneBaseScales;
}

struct BoneBaseScalesEntry
{
    BSFixedString key;
    BGSCharacterMorph::BoneBaseScales* value;
    BoneBaseScalesEntry* pNext;
};

template <class K, class V, class Table> class BSTHashMap;
struct BSTDefaultScatterTable;

// Q14: the race's bone-base-scale map, with the scatter table's inline lookup
template <> class BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>
{
public:
    // Q14: force-inlined lookup that keeps the found flag (setne/test)
    __forceinline bool GetAt(const BSFixedString& arKey, BGSCharacterMorph::BoneBaseScales*& arValue) const
    {
        const BoneBaseScalesEntry* pEntry;
        const bool bFound = Find(arKey, pEntry);
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    BoneBaseScalesEntry* GetEntryAt(unsigned int auiHash) const { return pEntries ? &pEntries[auiHash & (uiCapacity - 1)] : 0; }

    bool Find(const BSFixedString& arKey, const BoneBaseScalesEntry*& arpFound) const
    {
        const unsigned int uiHash = Hash(arKey);
        arpFound = 0;
        const BoneBaseScalesEntry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key.pData == arKey.pData)
                {
                    arpFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
        return arpFound != 0;
    }

    uint64_t unk00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    BoneBaseScalesEntry* pSentinel;
    uint64_t uiAllocatorPad;
    BoneBaseScalesEntry* pEntries;
};

struct BoneScaleEntry
{
    BSFixedString key;
    NiPoint3 value;
    BoneScaleEntry* pNext;
};

struct NoOpPreviousValueFunctor
{
};

class BoneScaleTable;
void FUN_1400b37d0(const BSFixedString& arKey, const NiPoint3& arValue); // the kernel's NoOpFunctor
bool FUN_14032fd40(BoneScaleTable* apTable, BoneScaleEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, const NiPoint3& arValue, NoOpPreviousValueFunctor& arFunctor); // the kernel's SetAt
void FUN_1403306e0(BoneScaleTable* apTable); // the table's Rehash

// Q14: the NiPoint3 scatter table with its inline clear and insert loop (the kernel calls by their bound names)
class BoneScaleTable
{
public:
    static void NoOpFunctor(const BSFixedString& arKey, const NiPoint3& arValue) { FUN_1400b37d0(arKey, arValue); }
    bool SetAt(BoneScaleEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, const NiPoint3& arValue, NoOpPreviousValueFunctor& arFunctor) { return FUN_14032fd40(this, apEntries, auiHash, arKey, arValue, arFunctor); }
    void Rehash() { FUN_1403306e0(this); }

    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    // Q14: force-inlined, as the game inlines it here
    __forceinline void Clear()
    {
        if (pEntries)
        {
            BoneScaleEntry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->key.~BSFixedString();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    void Insert(const BSFixedString& arKey, const NiPoint3& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(pEntries, uiHash, arKey, arValue, kFunctor))
            Rehash();
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    uint64_t uiAllocatorPad;
    BoneScaleEntry* pEntries;
};

template <> class BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>
{
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }

    BSTHashMap()
    {
        kTable.uiCapacity = 0;
        kTable.uiFree = 0;
        kTable.uiGood = 0;
        kTable.pSentinel = &DAT_1436e408c;
        kTable.pEntries = 0;
    }

    uint64_t unk00;
    BoneScaleTable kTable;
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : uiIndex(0xffffffff) {}

    NiPointer<NiRefObject> spTree;
    unsigned int uiIndex;
};

struct BSFlattenedBone
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88;
    BSFixedString kName;
    uint64_t unk98;
};

class BSFlattenedBoneTree
{
public:
    static bool GetBoneByName(NiAVObject* apTree, const BSFixedString& arName, BSFlattenedBoneRef& arRef);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    unsigned int uiNumBones;
    unsigned int unk144;
    BSFlattenedBone* pBones;
};

class BSUtilities
{
public:
    static BSFlattenedBoneTree* GetFlattenedBoneTree(NiAVObject* apObject);
};

class TESRace
{
public:
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>* GetBoneBaseScales(SEX aeSex) const;
};

class TESNPC;

// Q14: the closure of the bone-scale lambda (its call is out of line in the game)
struct GetBoneScalesFn
{
    const NiPoint3** ppweight;
    float* pdelta;
    NiPoint3* pscales;
    TESRace** pprace;
    const TESNPC* pthis;
};
void FUN_1405c24f0(GetBoneScalesFn* apFn, const BSFixedString& arName, BGSCharacterMorph::BoneBaseScales* apBase);

// Q14: the closure of the scene-graph lambda
struct ScaleBonesFn
{
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>** ppboneBaseScales;
    GetBoneScalesFn* pfnGetBoneScales;
    NiPoint3* pscales;
    BoneScaleMap** pparpMap;
};
void FUN_1405ca6c0(NiAVObject* apRoot, ScaleBonesFn& arFn);

class TESNPC
{
public:
    SEX GetSex();
    void FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap*& arpMap, const NiPoint3* apWeight) const;

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    TESRace* pFormRace;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    NiPoint3 MorphWeight;
};

// Q14: the 2D point's arithmetic as copy-then-modify (the game copies the left operand whole)
inline NiPoint2 operator*(const NiPoint2& arPt, float afScalar) { NiPoint2 kResult = arPt; kResult.x *= afScalar; kResult.y *= afScalar; return kResult; }
inline NiPoint2 operator+(const NiPoint2& arA, const NiPoint2& arB) { NiPoint2 kResult = arA; kResult.x += arB.x; kResult.y += arB.y; return kResult; }
inline NiPoint2 operator-(const NiPoint2& arA, const NiPoint2& arB) { NiPoint2 kResult = arA; kResult -= arB; return kResult; }
// Q14: the squared length summed into one accumulator (register of the sum)
inline float Length(const NiPoint2& arPt) { float fSq = arPt.x * arPt.x; fSq += arPt.y * arPt.y; return sqrtf(fSq); }

// src: PC_PDB_2019 0x1405b1900
void TESNPC::FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap*& arpMap, const NiPoint3* apWeight) const
{
    if (arpMap)
        arpMap->kTable.Clear();

    // Q14: the default scale read member-wise from its three floats
    NiPoint3 scales;
    scales.x = DAT_1438487d0;
    scales.y = DAT_1438487d4;
    scales.z = DAT_1438487d8;
    TESRace* prace = pFormRace;
    const NiPoint3* pweight = apWeight ? apWeight : &MorphWeight;

    float h = sqrtf(3.0f) * 0.5f;
    NiPoint2 p0(0.0f, h);
    NiPoint2 p1(1.0f, h);
    NiPoint2 p2(0.5f, 0.0f);
    NiPoint2 center = p0 * pweight->x + p2 * pweight->y + p1 * pweight->z;
    NiPoint2 tri = p2 + p0 + p1;
    float delta = (h - Length(center - tri * (1.0f / 3.0f))) / h;

    GetBoneScalesFn fnGetBoneScales = { &pweight, &delta, &scales, &prace, this };

    if (!prace)
        return;
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>* pboneBaseScales = prace->GetBoneBaseScales(const_cast<TESNPC*>(this)->GetSex());
    if (!pboneBaseScales)
        return;

    BSFlattenedBoneTree* pTree = BSUtilities::GetFlattenedBoneTree(apRoot);
    if (pTree && pTree->uiNumBones)
    {
        // Q14: a signed index compared unsigned (the bone offset is strength-reduced)
        for (int i = 0; (unsigned int)i < pTree->uiNumBones; ++i)
        {
            const BSFixedString& name = pTree->pBones[i].kName;
            const char* pName = name.QString();
            if (!pName)
                continue;
            size_t uiLength = strlen(pName);
            if (uiLength <= 5 || _stricmp(pName + uiLength - 5, "_skin"))
                continue;

            BSFlattenedBoneRef foundBone;
            if (BSFlattenedBoneTree::GetBoneByName(reinterpret_cast<NiAVObject*>(pTree), name, foundBone))
            {
                BGSCharacterMorph::BoneBaseScales* pbaseScales;
                if (pboneBaseScales->GetAt(name, pbaseScales))
                {
                    FUN_1405c24f0(&fnGetBoneScales, name, pbaseScales);
                    BSFixedString cname(pName);
                    if (!(scales.x == DAT_1438487d0 && scales.y == DAT_1438487d4 && scales.z == DAT_1438487d8))
                    {
                        if (!arpMap)
                            arpMap = new BoneScaleMap;
                        arpMap->kTable.Insert(cname, scales);
                    }
                }
            }
        }
    }
    else
    {
        ScaleBonesFn scaleBones = { &pboneBaseScales, &fnGetBoneScales, &scales, &arpMap };
        FUN_1405ca6c0(apRoot, scaleBones);
    }
}
}   // namespace f4m_1405b1900
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
