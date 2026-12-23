// src/f4staging/f4blk_141350000_b_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x14135b6d0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14135b6d0 {
#define NIPOINT3_SPECIAL_MEMBERS   // the engine's NiPoint3 has constructors: GetPositionWithNode builds its result in place

class NiAVObject;

// The collision filter word; its low seven bits are the collision layer, the high 16 the system group.  src: PC_PDB_2019 (CFilter)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    unsigned int GetSystemGroup() const { return uiFilter >> 16; }   // src: reasoned name

    unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);   // src: PC_PDB_2019 0x141d7f370
    CFilter GetCollisionFilterInfo() const;                                       // src: PC_PDB_2019 0x141d80640
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);         // src: PC_PDB_2019 0x141d8ce70
}

// src: reasoned layout (0xe0 bytes on the stack; the destructor 0x1400203f0 releases only the reference at +0xc0)
class bhkPickData
{
public:
    bhkPickData(CFilter aFilter, const NiPoint3& arStart, const NiPoint3& arEnd);   // src: PC_PDB_2019 0x140105f20

    unsigned char pad_0000[0xc0];
    hkRefPtr<hkReferencedObject> spResult;   // 0xc0
    unsigned char pad_00c8[0x18];
};

class TES
{
public:
    NiAVObject* Pick(bhkPickData& arPickData);   // src: PC_PDB_2019 0x1400fbe70
};

extern TES* DAT_145aa4288;   // the TES singleton

// src: PC_PDB_2019 (TESObjectREFR; only the slot this function calls is named, the others keep their index)
class TESObjectREFR : public TESForm
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);   // src: PC_PDB_2019 0x140408580
};

namespace GameScript
{
    namespace
    {
        NiPoint3 GetPositionWithNode(const TESObjectREFR& arRefr, const BSFixedString& asNode);   // src: PC_PDB_2019 0x14135c030
    }

    bool DirectLOSToTarget(const TESObjectREFR* apViewerRefr, const BSFixedString& asViewerNode, TESObjectREFR* apTargetRefr,
                           const BSFixedString& asTargetNode, bool& arbPickPerformed);
}

// src: PC_PDB_2019 0x14135b6d0
bool GameScript::DirectLOSToTarget(const TESObjectREFR* apViewerRefr, const BSFixedString& asViewerNode, TESObjectREFR* apTargetRefr,
                                   const BSFixedString& asTargetNode, bool& arbPickPerformed)
{
    arbPickPerformed = false;
    bool bResult = false;   // Q14: declared after the out flag is cleared (declared first, its zero register is stored there)
    if (apViewerRefr && apTargetRefr)
    {
        NiPoint3 kStart = GetPositionWithNode(*apViewerRefr, asViewerNode);
        NiPoint3 kEnd = GetPositionWithNode(*apTargetRefr, asTargetNode);
        arbPickPerformed = true;

        bhkNPCollisionObject* pViewerCollision = bhkUtilFunctions::FindFirstCollisionObject(apViewerRefr->Get3D());
        // Q14: the filter is declared after the collision lookup (declared before it, its zero lives across the call in a
        // saved register instead of the game's edx)
        CFilter kViewerFilter;
        if (pViewerCollision)
            kViewerFilter = pViewerCollision->GetCollisionFilterInfo();
        CFilter kPickFilter;
        kPickFilter.uiFilter = (kViewerFilter.GetSystemGroup() << 16) | 0x29;   // the viewer's system group, layer 41 (line of sight)

        bhkPickData kPickData(kPickFilter, kStart, kEnd);
        NiAVObject* pHit = DAT_145aa4288->Pick(kPickData);
        TESObjectREFR* pHitRefr = TESObjectREFR::FindReferenceFor3D(pHit);
        if (pHitRefr == apTargetRefr)
        {
            bResult = true;
        }
        else if (!pHitRefr && pHit)
        {
            bhkNPCollisionObject* pHitCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(pHit);
            if (pHitCollision)
            {
                const CFilter kHitFilter = pHitCollision->GetCollisionFilterInfo();   // Q14: a named copy (read through the returned
                                                                                      // pointer, only the high word is loaded)
                const unsigned int uiGroup = kHitFilter.GetSystemGroup();
                bResult = uiGroup != 1 && uiGroup != 7;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14135b6d0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
