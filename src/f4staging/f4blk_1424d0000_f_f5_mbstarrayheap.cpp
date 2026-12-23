// src/f4staging/f4blk_1424d0000_f_f5_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1424dfe70
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1424dfe70 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern float DAT_142c48d60; // src: PDB 1.10.155 0x142c48d60

// src: PDB 1.10.155 (base, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the dereference and the arrow): the count is the
// object's reference-counted base
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    ~BSTSmartPointer();

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    T* m_pObject;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the pointer member, the pointer constructor, the
// destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the pointer member, the pointer constructor, the
// destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray();
    ~BSTArray();

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const;
};

// src: PDB 1.10.155 (class BSScrapArray: base BSTArray over the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BSPathingCell;
class BSNavmeshInfo;
class BSNavmeshCoverEdge;
class BSNavmeshObstacleUndoData;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshClosedDoorInfo;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshWaypoint;
class TESObjectCELL;

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x30)
struct BSNavmeshGrid
{
    BSNavmeshGrid();

    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};

// src: PDB 1.10.155 (member at its offset, the size, 0xc)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155 (static member, members at their offsets, GetFlag with its parameter, the size, 0x18)
struct BSNavmeshTriangle
{
    bool GetFlag(unsigned int aFlag) const { return (TriangleFlags >> aFlag) & 1; }

    static float fMinHeightS;

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, GetTriangleCount, GetVertex and
// GetTriangle_Safe with their parameters, ClearDisabledTriangleLinks, LinkAdjacentTriangleEdges and ClipByPlane
// with its parameters, the members at their offsets and the size, 0x208; the maps are gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned int GetTriangleCount() const { return Triangles.size; }
    BSNavmeshVertex* GetVertex(unsigned short asVertexIndex);
    BSNavmeshTriangle* GetTriangle_Safe(unsigned short asTriangleIndex);
    void ClearDisabledTriangleLinks();
    void LinkAdjacentTriangleEdges();
    void ClipByPlane(const NiPoint3& arPlaneNormal, const float afPlaneDistance, const float afVertWeldDistance);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    unsigned char unknown0a0[0x30];
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;
    unsigned char unknown118[0x8];
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    unsigned char unknown138[0x90];
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
};

// src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
class TESChildCell
{
public:
    virtual ~TESChildCell();
    virtual TESObjectCELL* GetSaveParentCell() const = 0;
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, the overrides declared, the size, 0x230)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    NavMesh();

    virtual ~NavMesh();
    virtual void Save();
    virtual bool SavesBefore(TESForm* apForm);
    virtual bool SavesBefore(FORM* apGroupFORM);
    virtual void ProcessBeforeSave();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;

    // src: PDB 1.10.155 0x14073dab0 (NavMesh::GetParentCell)
    TESObjectCELL* FUN_14073dab0() const;
};

// src: PDB 1.10.155 (base class TESFullName: base, virtual slots 7 to 8 in descending slot order, the overrides
// declared, static members, the size, 0x10, the gap named by its offset)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned char unknown008[0x8];
};

class BSNonReentrantSpinLock;
class GameSettingCollection;
class TESWorldSpace;
template <class TPointee, class THandleBase> class BSPointerHandle;
template <class T0> class BSSimpleList;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class SettingT;
class TESObjectREFR;

// src: PDB 1.10.155 (bases, the constructor, methods GetDataX and GetDataY, the member at its offset, static
// members, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESObjectCELL();

    int GetDataX() const;
    int GetDataY() const;

    static const unsigned int uiTypeID;
    static const TESObjectCELL* pOptWorldSearchCell;
    static TESWorldSpace* pOptWorldFound;
    static int iNodeCullFlags;
    static SettingT<GameSettingCollection> sDefaultCellName;
    static SettingT<GameSettingCollection> fSeenDataUpdateRadius;
    static SettingT<GameSettingCollection> iHoursToClearCorpses;
    static SettingT<GameSettingCollection> iHoursToRespawnCell;
    static SettingT<GameSettingCollection> iHoursToRespawnCellCleared;
    static SettingT<GameSettingCollection> fSkyCellRefProcessDistanceMult;
    static SettingT<GameSettingCollection> sDefaultInteriorCubeMapName;
    static float fLodFadeTime;
    static float fLodFadeThreshold;
    static float fLodFadeInThreshold;
    static float fLodFadeOutThreshold;
    static bool bLoadingTempData;
    static BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > AutoWaterReflectList;
    static BSNonReentrantSpinLock AutoWaterListLock;
    static const unsigned int uiMAX_CELL_NAME_LENGTH;
    static const unsigned int sMaxHeightXYGranularity;

    unsigned char unknown030[0x10];
    unsigned short sCellFlags;
    unsigned char unknown042[0xae];
};

namespace
{
    // src: PC_PDB_2019 0x1424df6b0
    void PartitionNavmeshInCells(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                  BSScrapArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> >& arOutNewNavmeshesA);

    // src: PC_PDB_2019 0x1424deee0
    void DisableTriangle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, const unsigned short ausTriIndex);

    // src: PC_PDB_2019 0x1424df160
    void LinkCrossCellTriangleEdges(BSScrapArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> >& arspNavmeshes);

    // src: PC_PDB_2019 0x1424dfe70
    void BreakNavmeshAlongCellBoundaries(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                          BSScrapArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> >& arOutNewNavmeshesA)
    {
        PartitionNavmeshInCells(arspNavmesh, arOutNewNavmeshesA);

        for (BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spNavmesh : arOutNewNavmeshesA)
        {
            TESObjectCELL* pCell = spNavmesh->FUN_14073dab0();
            if (!pCell || (pCell->sCellFlags & 1))
                continue;

            float fCellX = static_cast<float>(pCell->GetDataX() << 12);
            float fCellY = static_cast<float>(pCell->GetDataY() << 12);

            float fMaxX = fCellX + 4096.0f; // Q14: the cell's maximum x bound, kept for the bytes (the PDB lists no such local); 837 B with the named bounds, 869 B with the bound expressions written inline at each compare
            float fMaxY = fCellY + 4096.0f; // Q14: the cell's maximum y bound, kept for the bytes (the PDB lists no such local); see the maximum x bound: the two are measured together

            float fclipDistances[4];
            NiPoint3 clipNormals[4] = { { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } };

            fclipDistances[0] = -fCellX;
            fclipDistances[1] = fMaxX;
            fclipDistances[2] = -fCellY;
            fclipDistances[3] = fMaxY;

            for (unsigned int uiClipIndex = 0; uiClipIndex < 4; ++uiClipIndex)
                spNavmesh->ClipByPlane(clipNormals[uiClipIndex], fclipDistances[uiClipIndex], DAT_142c48d60);

            fMaxX += DAT_142c48d60;
            fMaxY += DAT_142c48d60;
            fCellX -= DAT_142c48d60;
            fCellY -= DAT_142c48d60;

            unsigned short usTriangleCount = static_cast<unsigned short>(spNavmesh->GetTriangleCount());
            for (unsigned short usTriangleIndex = 0; usTriangleIndex < usTriangleCount; ++usTriangleIndex)
            {
                BSNavmeshTriangle* pTriangle = &spNavmesh->Triangles[usTriangleIndex];
                if (!pTriangle || pTriangle->GetFlag(5))
                    continue;

                for (unsigned int uiVertexIndex = 0; uiVertexIndex < 3; ++uiVertexIndex)
                {
                    BSNavmeshVertex* pVertex = &spNavmesh->Vertices[pTriangle->Vertices[uiVertexIndex]];
                    if (pVertex &&
                        (pVertex->Location.x > fMaxX || pVertex->Location.x < fCellX ||
                         pVertex->Location.y > fMaxY || pVertex->Location.y < fCellY ||
                         pVertex->Location.z > FLT_MAX || pVertex->Location.z < -FLT_MAX))
                    {
                        DisableTriangle(spNavmesh, usTriangleIndex);
                        break;
                    }
                }
            }
        }

        for (BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spNavmesh : arOutNewNavmeshesA)
        {
            spNavmesh->ClearDisabledTriangleLinks();
            spNavmesh->LinkAdjacentTriangleEdges();
        }

        LinkCrossCellTriangleEdges(arOutNewNavmeshesA);
    }
}
}   // namespace f4m_1424dfe70
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
