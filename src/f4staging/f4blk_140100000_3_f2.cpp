// src/f4staging/f4blk_140100000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140103170
namespace f4m_140103170 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* DAT_145aa4288;
// Width of one exterior cell in world units.
extern float DAT_142c86928;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult FUN_140103e40(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = FUN_140103e40(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(DAT_142c86928, DAT_142c86928);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103170
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = DAT_145aa4288->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103170

// @f4 0x140103360
namespace f4m_140103360 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* DAT_145aa4288;
// Width of one exterior cell in world units.
extern float DAT_142c86928;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult FUN_140103ee0(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = FUN_140103ee0(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(DAT_142c86928, DAT_142c86928);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103360
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = DAT_145aa4288->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103360

// @f4 0x140103550
namespace f4m_140103550 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* DAT_145aa4288;
// Width of one exterior cell in world units.
extern float DAT_142c86928;

namespace {
class FindClosestReference;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> > ClosestByRadiusFilter;
typedef ForEachReferenceFunc<ClosestByRadiusFilter> ClosestByRadiusFunc;

// TESObjectCELL::ForEachReference<ClosestByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult FUN_140103f80(TESObjectCELL* pCell, const ClosestByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult ClosestByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = FUN_140103f80(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(DAT_142c86928, DAT_142c86928);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103550
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = DAT_145aa4288->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const ClosestByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103550

// @f4 0x140103740
namespace f4m_140103740 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* DAT_145aa4288;
// Width of one exterior cell in world units.
extern float DAT_142c86928;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult FUN_140104020(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = FUN_140104020(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(DAT_142c86928, DAT_142c86928);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103740
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = DAT_145aa4288->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103740

// @f4 0x140103930
namespace f4m_140103930 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
template <class T> class NiPointer
{
public:
    T* m_pObject;
};
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();   // signature unknown
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

// The TES singleton.
extern TES* DAT_145aa4288;
// Width of one exterior cell in world units.
extern float DAT_142c86928;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult FUN_1401040c0(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = FUN_1401040c0(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(DAT_142c86928, DAT_142c86928);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103930
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = DAT_145aa4288->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}


template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace f4m_140103930
