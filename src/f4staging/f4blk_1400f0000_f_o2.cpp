// src/f4staging/f4blk_1400f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400ff050
namespace f4m_1400ff050 {
// FUN_1400ff050: 101 bytes.
// Real name (PC_PDB_2019): TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius
// Declaration: bool TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(BSScrapArray<TESBoundObject*> const& arBaseObjectsA, NiPoint3 const& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
// Decorated: ?CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius@TES@@QEBA_NAEBV?$BSScrapArray@PEAVTESBoundObject@@@@AEBVNiPoint3@@MAEAV?$BSScrapArray@V?$NiPointer@VTESObjectREFR@@@@@@@Z
// Locals: filterBaseObject, collectRefs
// Original source file: Shared/FileIO/TES.cpp
// Tag it: // src: PC_PDB_2019 0x1400ff050   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1400ff050` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1400ff050
class TESBoundObject;
class TESObjectREFR;
template <class T> class NiPointer { public: T* m_pObject; };
template <class T> class BSScrapArray {
public:
    T* pBuffer;
    unsigned int uiBufferSize;
    void* pAllocator;
    unsigned int uiSize;
};

namespace {
struct FilterBaseObject {
    const BSScrapArray<TESBoundObject*>* pBaseObjects;
    BSScrapArray<NiPointer<TESObjectREFR> >** ppOutRefs;
};
struct CollectRefs {
    const FilterBaseObject* pFilter;
    const NiPoint3* pCenter;
    float fRadius;
    float fRadiusSquared;
    bool bFirst;
    bool bSecond;
};
}

void FUN_140103360(const class TES* pTES, CollectRefs* const& rCollect, const NiPoint3& arCenter, float afRadius);

class TES {
public:
    bool CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const;
};

bool TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
{
    BSScrapArray<NiPointer<TESObjectREFR> >* pOutRefs = &arOutRefsA;
    FilterBaseObject filterBaseObject = { &arBaseObjectsA, &pOutRefs };
    CollectRefs collectRefs = { &filterBaseObject, &arCenter, afRadius, afRadius * afRadius, true, false };
    CollectRefs* pCollectRefs = &collectRefs;
    FUN_140103360(this, pCollectRefs, arCenter, afRadius);
    return arOutRefsA.uiSize > 0;
}
}   // namespace f4m_1400ff050

// @f4 0x1400ff0c0
namespace f4m_1400ff0c0 {
// FUN_1400ff050: 101 bytes.
// Real name (PC_PDB_2019): TES::CollectAllReferencesWithKeywordsWithinRadius
// Declaration: bool TES::CollectAllReferencesWithKeywordsWithinRadius(BSScrapArray<BGSKeyword*> const& arBaseObjectsA, NiPoint3 const& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
// Decorated: ?CollectAllReferencesWithKeywordsWithinRadius@TES@@QEBA_NAEBV?$BSScrapArray@PEAVBGSKeyword@@@@AEBVNiPoint3@@MAEAV?$BSScrapArray@V?$NiPointer@VTESObjectREFR@@@@@@@Z
// Locals: filterBaseObject, collectRefs
// Original source file: Shared/FileIO/TES.cpp
// Tag it: // src: PC_PDB_2019 0x1400ff050   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1400ff050` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1400ff050
class BGSKeyword;
class TESObjectREFR;
template <class T> class NiPointer { public: T* m_pObject; };
template <class T> class BSScrapArray {
public:
    T* pBuffer;
    unsigned int uiBufferSize;
    void* pAllocator;
    unsigned int uiSize;
};

namespace {
struct FilterBaseObject {
    const BSScrapArray<BGSKeyword*>* pBaseObjects;
    BSScrapArray<NiPointer<TESObjectREFR> >** ppOutRefs;
};
struct CollectRefs {
    const FilterBaseObject* pFilter;
    const NiPoint3* pCenter;
    float fRadius;
    float fRadiusSquared;
    bool bFirst;
    bool bSecond;
};
}

void FUN_140102f80(const class TES* pTES, CollectRefs* const& rCollect, const NiPoint3& arCenter, float afRadius);

class TES {
public:
    bool CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const;
};

bool TES::CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
{
    BSScrapArray<NiPointer<TESObjectREFR> >* pOutRefs = &arOutRefsA;
    FilterBaseObject filterBaseObject = { &arBaseObjectsA, &pOutRefs };
    CollectRefs collectRefs = { &filterBaseObject, &arCenter, afRadius, afRadius * afRadius, true, false };
    CollectRefs* pCollectRefs = &collectRefs;
    FUN_140102f80(this, pCollectRefs, arCenter, afRadius);
    return arOutRefsA.uiSize > 0;
}
}   // namespace f4m_1400ff0c0

// @f4 0x1400ff130
namespace f4m_1400ff130 {
// src: PC_PDB_2019 0x1400ff130 (TES::FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float DAT_142c48d68;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int FUN_140103550(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool FUN_1400ff130(const void* self, const void* arBaseObjectsA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = DAT_142c48d68;

    FilterBaseObjectStub inner;
    inner.m_pBaseObjects = arBaseObjectsA;
    inner.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &inner;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    FUN_140103550(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace f4m_1400ff130

// @f4 0x1400ff1d0
namespace f4m_1400ff1d0 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SharedNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted counted;

};

struct NodeRef {
    SharedNode* node;
};

struct NodeList {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    NodeRef* begin() { return static_cast<NodeRef*>(allocator.data); }
};

struct SearchOrigin {
    uint64_t origin;
    NodeList** list;
};

struct SearchFilter {
    SearchOrigin* origin;
    uint64_t target;
    float radius;
    float radiusSquared;
    bool exact;
    bool unused;
};

struct Visitor {
    SearchFilter* filter;
};

struct Space;

BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);
uint32_t FUN_141b12c80(uint32_t limit);
void FUN_140103360(Space* space, Visitor* visitor, uint64_t target, float radius);

// Collects candidates within a radius into a temporary list, picks one at random into the output.
bool FUN_1400ff1d0(Space* space, uint64_t origin, uint64_t target, float radius, NodeRef* out)
{
    NodeList list;
    list.allocator.heap = 0;
    list.allocator.data = 0;
    list.allocator.capacity = 0;
    FUN_141b10d00(&list.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list.allocator);
    FUN_141b10d50(&list.base, &functor, 0x20, 8);
    NodeList* listPtr = &list;
    SearchOrigin searchOrigin = { origin, &listPtr };
    SearchFilter filter = { &searchOrigin, target, radius, radius * radius, true, false };
    Visitor visitor = { &filter };
    FUN_140103360(space, &visitor, target, radius);
    if (list.base.size != 0) {
        uint32_t index = FUN_141b12c80(list.base.size);
        SharedNode* previous = out->node;
        SharedNode* chosen = list.begin()[index].node;
        if (previous != chosen) {
            if (chosen)
                chosen->counted.IncRef();
            out->node = chosen;
            if (previous)
                previous->counted.DecRef();
        }
    }
    bool found = out->node != 0;
    if (list.allocator.data) {
        NodeRef* it = list.begin();
        if (list.base.size) {
            size_t n = list.base.size;
            do {
                if (it->node)
                    it->node->counted.DecRef();
                ++it;
                --n;
            } while (n);
        }
        FUN_141b114b0(&list.allocator);
        list.base.size = 0;
    }
    FUN_141b10fc0(&list.base);
    return found;
}
}   // namespace f4m_1400ff1d0

// @f4 0x1400ff360
namespace f4m_1400ff360 {
// twin propagate: copied from matched 0x1400ff130 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400ff360 (bool TES::FindClosestReferenceWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword *>& arKeywordA)), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float DAT_142c48d68;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int FUN_140103170(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool FUN_1400ff360(const void* self, const void* arBaseObjectsA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = DAT_142c48d68;

    FilterBaseObjectStub inner;
    inner.m_pBaseObjects = arBaseObjectsA;
    inner.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &inner;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    FUN_140103170(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace f4m_1400ff360

// @f4 0x1400ff400
namespace f4m_1400ff400 {
// Returns zero.
int FUN_1400ff400()
{
    return 0;
}
}   // namespace f4m_1400ff400

// @f4 0x1400ff410
namespace f4m_1400ff410 {
class TESObjectCELL;

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

extern unsigned int DAT_1436d9b50;          // uGridsToLoad
extern unsigned int DAT_1436d4888;          // exterior cell buffer size
extern TESObjectCELL** DAT_1458d0908;       // PreloadedExtCellA data
extern unsigned int DAT_1458d0918;          // PreloadedExtCellA size

class TES
{
public:
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiGridX, int aiGridY);

    char pad00[0x18];
    GridCellArray* pGridCellA;              // 0x18
    char pad20[0x68 - 0x20];
    TESObjectCELL** pExteriorBuffer;        // 0x68
};

// src: PC_PDB_2019 0x1400ff410
bool TES::AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiGridX, int aiGridY)
{
    if (!apWorldSpace)
        return false;

    unsigned int uiHalf = DAT_1436d9b50 >> 1;
    int iStartX = aiGridX - uiHalf;
    int iStartY = aiGridY - uiHalf;
    for (unsigned int x = 0; x < DAT_1436d9b50; ++x)
    {
        for (unsigned int y = 0; y < DAT_1436d9b50; ++y)
        {
            GridCell* pGridCell = pGridCellA->Get(x, y);
            if (!pGridCell)
                continue;

            TESObjectCELL* pCell = pGridCell->pCell;
            if (!pCell)
            {
                pCell = apWorldSpace->GetCellFromKey(((short)(x + iStartX) << 16) | (unsigned short)(y + iStartY));
                if (!pCell)
                    return false;
            }

            bool bLoaded = false;
            for (unsigned int i = 0; i < DAT_1436d4888 && !bLoaded; ++i)
                bLoaded = pExteriorBuffer[i] == pCell;
            if (!bLoaded)
            {
                int iIndex = -1;
                for (unsigned int i = 0; i < DAT_1458d0918 && iIndex == -1; ++i)
                {
                    if (DAT_1458d0908[i] == pCell)
                        iIndex = i;
                }
                bLoaded = iIndex != -1;
            }
            if (!bLoaded)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1400ff410

// @f4 0x1400ff560
namespace f4m_1400ff560 {
extern "C" {
extern uint8_t DAT_1436d4db0;
extern void* DAT_145fff088;
extern void* DAT_1458cee90;

void FUN_141b48700(bool enabled);
void FUN_141caf2a0(bool enabled);
void FUN_14035de00(bool enabled);
void FUN_141ca45c0(void* subsystem, bool enabled);
void FUN_1400e57f0(void* subsystem, bool enabled);
}

// src: reasoned name from the inverted disable flag passed to five subsystem routines.
void SetSubsystemsDisabled(void*, bool disabled)
{
    if (DAT_1436d4db0) {
        const bool enabled = !disabled;
        FUN_141b48700(enabled);
        FUN_141caf2a0(enabled);
        FUN_14035de00(enabled);
        FUN_141ca45c0(DAT_145fff088, enabled);
        FUN_1400e57f0(DAT_1458cee90, enabled);
    }
}
}   // namespace f4m_1400ff560

// @f4 0x1400ff5d0
namespace f4m_1400ff5d0 {
class NiCamera;                 // src: PDB 1.10.155
class NiPoint3;                 // src: PDB 1.10.155
class NiNode;                   // src: PDB 1.10.155
class NiDirectionalLight;       // src: PDB 1.10.155
class NiFogProperty;            // src: PDB 1.10.155
class GridDistantArray;         // src: PDB 1.10.155
class TESDataHandler;           // src: PDB 1.10.155
class TESWorldSpace;            // src: PDB 1.10.155
class TESObjectCELL;
class GridCellArray;

// One entry of the loaded grid block.
struct GridCell                       // src: PDB 1.10.155
{
    TESObjectCELL* pCell;             // 0x00
};

class ExtraDataList                   // src: PDB 1.10.155
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

class TESObjectCELL                   // src: PDB 1.10.155
{
public:
    void Detach(bool abRemove, bool abUpdate);
    void AttachModels(bool abAttach);
    void RegisterCombinedObjectVisibility();

    char pad00[0x44];
    unsigned char cCellState;         // 0x44
    char pad45[0x03];
    ExtraDataList* spExtraList;       // 0x48
};

class GridCellArray                   // src: PDB 1.10.155
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
    void AttachToWorld(NiNode* apRoot, unsigned int auiX, unsigned int auiY);
};

class TESWorldSpace                   // src: PDB 1.10.155
{
public:
    void AttachPortalGraph();
    void DetachPortalGraph();
};

class BGSTerrainManager               // src: PDB 1.10.155
{
public:
    static void Show();
    static void Hide();
};

class NiUpdateData                    // src: PDB 1.10.155
{
public:
    float fTime;                      // 0x00
    NiCamera* pCamera;                // 0x08
    unsigned int Flags;               // 0x10
    unsigned int RenderObjects;       // 0x14
    unsigned int FadeNodeDepth;       // 0x18
};

class NiAVObject                      // src: PDB 1.10.155
{
public:
    void Update(NiUpdateData& akUpdateData);
};

class NiNode : public NiAVObject       // src: PDB 1.10.155
{
};

class TES                             // src: PDB 1.10.155
{
public:
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);

protected:
    void CullGridCells(bool abDisable, const NiPoint3* apPoint);

public:
    char pad00[0x10];                 // vtable, second event sink
    GridDistantArray* pGridDistantA;  // 0x10
    GridCellArray* pGridCellA;        // 0x18
    NiNode* pObjRoot;                 // 0x20
    NiNode* pLODLandRoot;             // 0x28
    NiNode* pObjLODWaterRoot;         // 0x30
    NiDirectionalLight* pObjLight;    // 0x38
    NiFogProperty* pObjFog;           // 0x40
    int iCurrentGridX;                // 0x48
    int iCurrentGridY;                // 0x4c
    int iCurrentQueuedX;              // 0x50
    int iCurrentQueuedY;              // 0x54
    TESObjectCELL* pInteriorCell;     // 0x58
    char pad60[0x78];
    TESWorldSpace* pWorldSpace;       // 0xd8
};

extern unsigned int DAT_1436d9b50;    // uGridsToLoad
extern TESDataHandler* DAT_1458cf080; // TESDataHandler::pinstanceS

void TES::CullGridCells(bool abDisable, const NiPoint3* apPoint) // src: PC_PDB_2019 0x1400ff5d0
{
    if (DAT_1458cf080 == nullptr)
        return;

    for (unsigned int uiX = 0; uiX < DAT_1436d9b50; ++uiX)
    {
        for (unsigned int uiY = 0; uiY < DAT_1436d9b50; ++uiY)
        {
            TESObjectCELL* pCell = pGridCellA->Get(uiX, uiY)->pCell;
            if (abDisable)
            {
                if (pCell != nullptr && pCell->cCellState == 8)
                    pCell->Detach(false, false);
            }
            else if (pCell != nullptr && pCell->cCellState == 4)
            {
                pGridCellA->AttachToWorld(pObjRoot, uiX, uiY);
                pCell->AttachModels(false);
                pCell->RegisterCombinedObjectVisibility();
            }
        }
    }

    if (abDisable)
    {
        TESObjectCELL* pInterior = pInteriorCell;
        if (pInterior == nullptr)
        {
            if (iCurrentGridX == 0x7FFFFFFF || iCurrentGridY == 0x7FFFFFFF)
                pInterior = nullptr;
            else
                pInterior = GetGridCellCell(iCurrentGridX, iCurrentGridY);
        }
        if (pInterior->spExtraList->GetInteriorLODWorldSpace() != nullptr)
            BGSTerrainManager::Show();
        else
            BGSTerrainManager::Hide();
    }
    else
    {
        BGSTerrainManager::Show();
    }

    if (pWorldSpace != nullptr)
    {
        if (abDisable)
            pWorldSpace->DetachPortalGraph();
        else
            pWorldSpace->AttachPortalGraph();
    }

    NiUpdateData kUpdateData;
    kUpdateData.pCamera = nullptr;
    kUpdateData.Flags = 0;
    kUpdateData.RenderObjects = 0;
    kUpdateData.FadeNodeDepth = 0;
    kUpdateData.fTime = 0.0f;
    pLODLandRoot->Update(kUpdateData);
}
}   // namespace f4m_1400ff5d0

// @f4 0x1400ff750
namespace f4m_1400ff750 {
struct UnkCellData_1400ff750;
struct UnkCellExtra_1400ff750;
struct UnkCellFactory_1400ff750;
struct UnkGridLoader_1400ff750;
struct UnkGridState_1400ff750;
struct UnkLoadQueue_1400ff750;

// A cell: only the fields this function reads or writes.
struct UnkCell_1400ff750
{
    void* vtable;                      // 00
    uint64_t unk08;                    // 08
    uint32_t unk10;                    // 10
    uint32_t formID;                   // 14
    uint64_t unk18;                    // 18
    uint64_t unk20;                    // 20
    uint64_t unk28;                    // 28
    uint64_t unk30;                    // 30
    uint64_t unk38;                    // 38
    uint16_t flags;                    // 40
    uint16_t unk42;                    // 42
    uint8_t unk44;                     // 44
    uint8_t unk45;                     // 45
};

// The world space the cell lives in: only the field this function reads.
struct UnkWorldSpace_1400ff750
{
    void* vtable;                      // 00
};

// The object that loads cells into the loaded grid.
struct UnkCellLoader_1400ff750
{
    void* vtable;                        // 00
    uint64_t unk08;                      // 08
    uint64_t unk10;                      // 10
    UnkGridLoader_1400ff750* grid;       // 18
    UnkGridState_1400ff750* gridState;   // 20
    uint64_t unk28;                      // 28
    uint64_t unk30;                      // 30
    uint64_t unk38;                      // 38
    uint64_t unk40;                      // 40
    uint64_t unk48;                      // 48
    uint64_t unk50;                      // 50
    uint64_t unk58;                      // 58
    uint64_t unk60;                      // 60
    uint64_t unk68;                      // 68
    uint64_t unk70;                      // 70
    uint64_t unk78;                      // 78
    uint64_t unk80;                      // 80
    uint64_t unk88;                      // 88
    uint64_t unk90;                      // 90
    uint64_t unk98;                      // 98
    uint64_t unkA0;                      // A0
    uint64_t unkA8;                      // A8
    uint64_t unkB0;                      // B0
    uint64_t unkB8;                      // B8
    uint8_t unkC0;                       // C0
    bool unkC1;                          // C1
    uint16_t unkC2;                      // C2
    uint32_t unkC4;                      // C4
    uint64_t unkC8;                      // C8
    uint64_t unkD0;                      // D0
    UnkWorldSpace_1400ff750* worldSpace; // D8
};

extern void* DAT_1458cf080;
extern UnkLoadQueue_1400ff750* DAT_1458d0ab8;
extern uint8_t DAT_14374a5c0;
extern const char DAT_142c4bb83[];

UnkCell_1400ff750* FUN_140492560(UnkWorldSpace_1400ff750* worldSpace, int32_t cellX, int32_t cellY);
void* FUN_140113480(void* factory, int32_t cellX, int32_t cellY, void* worldSpace, bool create);
void FUN_140495b00(UnkWorldSpace_1400ff750* worldSpace, UnkCell_1400ff750* cell);
void FUN_1403be470(UnkCell_1400ff750* cell, bool value);
UnkCellExtra_1400ff750* FUN_1403af4d0(UnkCell_1400ff750* cell);
void FUN_14037f750(UnkCellExtra_1400ff750* extra);
void FUN_1403754a0(void* cellList, UnkCell_1400ff750* cell);
bool FUN_1401d2db0(UnkGridLoader_1400ff750* grid, int32_t gridX, int32_t gridY);
void FUN_140100520(UnkCellLoader_1400ff750* loader, UnkCell_1400ff750* cell);
void FUN_1401007a0(UnkCellLoader_1400ff750* loader, UnkCell_1400ff750* cell);
int32_t FUN_1403b1060(UnkCell_1400ff750* cell);
int32_t FUN_1403b1040(UnkCell_1400ff750* cell);
int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_1401d2d70(UnkGridLoader_1400ff750* grid, int32_t gridX, int32_t gridY, UnkCell_1400ff750* cell);
void FUN_1401d3430(UnkGridLoader_1400ff750* grid, UnkGridState_1400ff750* state, int32_t gridX, int32_t gridY);
UnkCellData_1400ff750* FUN_1403b1530(UnkCell_1400ff750* cell);
void FUN_1403a08f0(UnkCellData_1400ff750* data, bool first, bool second);
void FUN_1403a3b70(UnkCellData_1400ff750* data, float* value);
float FUN_1403b4d40(UnkCell_1400ff750* cell);
void FUN_1407d12f0(UnkLoadQueue_1400ff750* queue, UnkCell_1400ff750* cell);
void FUN_14039f810(UnkCellData_1400ff750* data, bool value, bool other);

void FUN_1400ff750(UnkCellLoader_1400ff750* loader, int32_t gridX, int32_t gridY, int32_t cellX, int32_t cellY)
{
    if (loader->worldSpace == 0)
    {
        return;
    }

    UnkCell_1400ff750* cell = FUN_140492560(loader->worldSpace, cellX, cellY);
    if (cell == 0)
    {
        cell = static_cast<UnkCell_1400ff750*>(
            FUN_140113480(DAT_1458cf080, static_cast<int16_t>(cellX), static_cast<int16_t>(cellY),
                          loader->worldSpace, true));
        FUN_140495b00(loader->worldSpace, cell);
        FUN_1403be470(cell, true);
        UnkCellExtra_1400ff750* extra = FUN_1403af4d0(cell);
        if (extra != 0)
        {
            FUN_14037f750(extra);
        }
        FUN_1403754a0(reinterpret_cast<char*>(loader->worldSpace) + 0x258, cell);
    }

    if (FUN_1401d2db0(loader->grid, gridX, gridY))
    {
        if (cell != 0)
        {
            if (cell->flags & 1)
            {
                FUN_140100520(loader, cell);
            }
            else
            {
                FUN_1401007a0(loader, cell);
            }
        }
        return;
    }

    uint32_t formID = cell->formID;
    int32_t cellGridY = FUN_1403b1060(cell);
    int32_t cellGridX = FUN_1403b1040(cell);
    char message[260];
    FUN_1400431d0(message, sizeof(message), "Loading cell...%s (%i, %i) (%08X)", DAT_142c4bb83,
                  cellGridX, cellGridY, formID);
    FUN_1401d2d70(loader->grid, gridX, gridY, cell);
    FUN_1401d3430(loader->grid, loader->gridState, gridX, gridY);

    UnkCellData_1400ff750* data = FUN_1403b1530(cell);
    FUN_1403a08f0(data, true, true);
    float value;
    FUN_1403a3b70(FUN_1403b1530(cell), &value);

    // The loader marks the cell as pending while its data is below the limit.
    if (!(value >= FUN_1403b4d40(cell)))
    {
        cell->flags |= 2;
    }
    else
    {
        cell->flags &= ~2;
    }

    if (DAT_14374a5c0 != 0)
    {
        uint8_t shifted = static_cast<uint8_t>(cell->flags >> 1);
        if ((shifted & 1) && cell->unk45 == 0)
        {
            FUN_1407d12f0(DAT_1458d0ab8, cell);
        }
    }
    FUN_14039f810(data, loader->unkC1, false);
}
}   // namespace f4m_1400ff750
