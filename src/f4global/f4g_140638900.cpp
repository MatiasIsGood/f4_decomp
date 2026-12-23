#define HK_MASKTOCMP_F DAT_142cbee00
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSSpinLock.h"
#include "BSPathingLocation.h"
#include <float.h>

class TES;
class TESWorldSpace;
class TESObjectCELL : public TESForm {
public:
    char fullName[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    char cellData[0x79];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

// The primary reference table continues after the form methods.
struct ReferenceLocationTable {
    void* formMethods[74];
    void* predestroy;
    void* preModelLoaderQueueing;
    void* getEditorLocation;
    bool (*GetEditorLocation)(TESObjectREFR*, NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
};

struct FindTriangleForLocationFilter {
    const void* vtable;
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float fMaxDistAbove, fMaxDistBelow;
};
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*);
};

extern TES* DAT_145aa4288;
extern Pathing* DAT_1458cd038;
extern const char DAT_142c49170;
extern float DAT_1459db74c;
extern const float DAT_1437187b0;
extern TESObjectCELL* FUN_1400f8c40(TES*, NiPoint3);
extern bool FUN_14248a810(BSPathingLocation*, FindTriangleForLocationFilter&);
extern TESObjectCELL* FUN_140d75490(Actor*);
extern bool FUN_14076b890(Pathing*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float&);
extern void FUN_1403bafb0(TESObjectCELL*, NiPoint3&, NiPoint3&, bool);
// The location destructor takes only the address of the returned object.
extern void FUN_1424891c0(BSPathingLocation*);

static __forceinline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

class LoadedAreaBound {
    void* vtable;
    hkAabb bounds;
    TESObjectCELL* cell;
protected:
    void FindWarpLocation(TESObjectREFR*, const NiPoint3&, NiPoint3&, const hkAabb&);
};

// src: PC_PDB_2019 0x140638900
void LoadedAreaBound::FindWarpLocation(TESObjectREFR* apRef, const NiPoint3& arCurLoc,
                                      NiPoint3& arWarpLoc, const hkAabb& arBodyAabb)
{
    TESForm* plocForm = 0;
    TESObjectCELL* parent = apRef ? apRef->pParentCell : 0;
    if (!parent || ((unsigned char)(parent->iFormFlags >> 13) & 1))
        parent = FUN_1400f8c40(DAT_145aa4288, arCurLoc);
    if (!parent)
        parent = cell;

    Actor* actor = apRef ? AsActor(apRef) : 0;
    NiPoint3 tmpLoc(arCurLoc);
    NiPoint3 rot;
    bool found = false;
    if (apRef) {
        FindTriangleForLocationFilterCheckDeltaZ filterToUse;
        filterToUse.vtable = &DAT_142c49170;
        filterToUse.fMaxDistAbove = FLT_MAX;
        filterToUse.fMaxDistBelow = FLT_MAX;
        BSPathingLocation pathingLoc = DAT_1458cd038->MakePathingLocation(tmpLoc, parent);
        if (FUN_14248a810(&pathingLoc, filterToUse) && pathingLoc.usTriangle != 0xffff) {
            tmpLoc = pathingLoc.Location;
            arWarpLoc = tmpLoc;
            found = true;
        } else if (actor) {
            if (FUN_140d75490(actor) == cell) {
                arWarpLoc = NiPoint3(actor->EditorLocCoord);
                found = true;
            }
        } else if ((*reinterpret_cast<ReferenceLocationTable**>(apRef))->GetEditorLocation(
                       apRef, tmpLoc, rot, plocForm, 0)) {
            TESObjectCELL* editorCell = FUN_1400f8c40(DAT_145aa4288, tmpLoc);
            if (editorCell && editorCell->cCellState == 8) {
                arWarpLoc = tmpLoc;
                found = true;
            }
        }
        FUN_1424891c0(&pathingLoc);
    }
    if (found) {
        hkVector4 warpLoc;
        warpLoc(0) = DAT_1459db74c * arWarpLoc.x;
        warpLoc(1) = DAT_1459db74c * arWarpLoc.y;
        warpLoc(2) = DAT_1459db74c * arWarpLoc.z;
        warpLoc(3) = 0.0f;
        found = bounds.containsPoint(warpLoc) > 0;
    }
    // Clamp the body to the loaded bounds when the preferred location is outside.
    if (!found) {
        hkVector4 low, high, offset;
        low.setSub(bounds.m_min, arBodyAabb.m_min);
        high.setSub(bounds.m_max, arBodyAabb.m_max);
        hkVector4 zero;
        zero.setZero();
        hkVector4Comparison below = low.greater(zero);
        offset.setSelect(below, low, zero);
        offset.setSelect(high.less(zero), high, offset);
        NiPoint3 delta;
        delta.x = offset.getComponent(0).getReal() * DAT_1437187b0;
        delta.y = offset.getComponent(1).getReal() * DAT_1437187b0;
        delta.z = offset.getComponent(2).getReal() * DAT_1437187b0;
        arWarpLoc = arCurLoc + delta;
        if (below.anyIsSet<hkVector4ComparisonMask::MASK_Z>()) {
            tmpLoc = arWarpLoc;
            float fheightNavMesh;
            if (apRef && FUN_14076b890(DAT_1458cd038, arWarpLoc, parent,
                                      (parent->sCellFlags & 1) ? 0 : parent->pWorldSpace, fheightNavMesh))
                arWarpLoc.z = fheightNavMesh + 0.1f;
            else if (parent)
                FUN_1403bafb0(parent, arWarpLoc, rot, false);
        }
    }
}
