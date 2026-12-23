// src/f4staging/f4blk_140760000_f_f4_mbsintrusiverefcounted-bsscraparray-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x14076f4b0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14076f4b0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell();
};
class PathingCell : public BSPathingCell {};
class BSPathing;
class TESWorldSpace;
class NavMeshArray;
class TESObjectCELL : public TESForm {
public:
    void *fullNameTable;
    const char *fullName;
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    void *spExtraList;
    void *pCellData;
    class TESObjectLAND *pCellLand;
    float fWaterHeight;
    NavMeshArray *pNavMeshes;
    BSTArray<class TESObjectREFR *, BSTArrayHeapAllocator> ReferencesA;
    void *spAutoWater;
    unsigned char WaterSet[48];
    BSSpinLock kSpinLock;
    TESWorldSpace *pWorldSpace;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    long *refs() { return reinterpret_cast<long *>(&uiRefCount); }
};
class TESChildCell {
public:
    virtual ~TESChildCell();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    bool deleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    explicit BSTSmartPointer(T *ptr) : pPtr(ptr) { Acquire(ptr); }
    BSTSmartPointer() : pPtr(0) {}
    static void Acquire(T *ptr) {
        if (ptr) _InterlockedIncrement(ptr->refs());
    }
    BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
        Acquire(other.pPtr);
    }
    template<class U> explicit BSTSmartPointer(const BSTSmartPointer<U> &other) : pPtr(other.pPtr) {
        if (other.pPtr) _InterlockedIncrement(other.pPtr->refs());
    }
    ~BSTSmartPointer() {
        T *ptr = pPtr;
        if (ptr && ptr->DecRef() == 0) delete ptr;
    }
    T *operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer &other) const { return pPtr == other.pPtr; }
};
typedef BSTSmartPointer<BSNavmesh> MeshPtr;
typedef BSTSmartPointer<BSPathingCell> CellPtr;

extern BSReadWriteLock DAT_145a05fd0;
extern const float DAT_142c86928;
extern BSPathing *DAT_1458ceb18;
struct NavMeshReadLock {
    NavMeshReadLock() { DAT_145a05fd0.LockForRead(); }
    ~NavMeshReadLock() { DAT_145a05fd0.UnlockRead(); }
};
class NavMeshArray {
public:
    BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> NavMeshes;
    __forceinline BSTSmartPointer<NavMesh> operator[](unsigned i) const {
        NavMeshReadLock lock;
        if (i >= NavMeshes.size) return BSTSmartPointer<NavMesh>();
        return static_cast<BSTSmartPointer<NavMesh> *>(NavMeshes.data)[i];
    }
};

class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    void *pConnectedDoorsA;
    unsigned *pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;

    unsigned short Count() const {
        return static_cast<unsigned short>(usAdjacentMeshCount + AdjacentDynamicMeshesA.size);
    }
    unsigned GetAdjacentMesh(unsigned short index) const {
        unsigned id = 0;
        if (index < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) id = pAdjacentMeshesA[index];
        } else {
            index -= usAdjacentMeshCount;
            if (index < AdjacentDynamicMeshesA.size)
                id = static_cast<unsigned *>(AdjacentDynamicMeshesA.data)[index];
        }
        return id;
    }
};
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void UnknownSlot1();
    virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *DAT_145a05f90;

extern const CellPtr &FUN_142489a50(const BSPathingLocation *self);
extern TESObjectCELL *FUN_140776520(const PathingCell *self);
extern void FUN_1403b1080(const TESObjectCELL *self, int &arX, int &arY);
extern bool FUN_14248f400(const BSPathing *self, const NiPoint3 &bound1Min, const NiPoint3 &bound1Max,
                          const NiPoint3 &bound2Min, const NiPoint3 &bound2Max);
extern TESWorldSpace *FUN_140008880(const TESObjectCELL *self);
extern TESObjectCELL *FUN_140066950(const TESWorldSpace *self, unsigned auiKey);
extern NavMeshArray *FUN_1403b1690(TESObjectCELL *self);
extern bool FUN_142489a90(BSPathingLocation *self);
extern bool FUN_142489830(const BSPathingLocation *self, MeshPtr &arRetNavMesh);
extern BSNavmeshInfo *FUN_1424acdf0(const BSNavmesh *self);
extern bool FUN_14250edb0(const BSNavmeshInfo *self, MeshPtr &aReturnNavMeshPtr);
// Returns the address of spParentCell, which the caller dereferences before GetCell.
extern const CellPtr &FUN_1424acde0(const BSNavmesh *self);
extern bool FUN_1424b1cd0(const BSNavmesh *self, NiPoint3 &aRetMin, NiPoint3 &aRetMax);

class CellList : public BSTArray<TESObjectCELL *, BSScrapArrayAllocator> {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
    CellList() { InitialReserve(Functor(this), 25, sizeof(TESObjectCELL *)); }
    ~CellList() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    TESObjectCELL *operator[](unsigned i) const {
        return static_cast<TESObjectCELL **>(data)[i];
    }
    void Add(TESObjectCELL *cell) {
        unsigned index = AddUninitialized(Functor(this), capacity, sizeof(cell));
        new (static_cast<TESObjectCELL **>(data) + index) TESObjectCELL *(cell);
    }
};

struct BSTObjectArenaScrapAlloc { ScrapHeap *pScrapHeap; };
template<class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator {
    struct Page { T entries[N]; Page *next; };
    Page *pHead, **ppTail, *pCurr, *pAvail;
    T *pCurrAddPos, *pCurrHeadPos;
    void *Reserve();
public:
    unsigned Size;
    struct iterator {
        T *pos;
        Page *page;
        iterator(T *p, Page *b) : pos(p), page(b) {}
        iterator(const iterator &it) : pos(it.pos), page(it.page) {}
        T &operator*() const { return *pos; }
        bool operator!=(const iterator &it) const { return pos != it.pos; }
        iterator &operator++() {
            if (++pos >= page->entries + N) {
                page = page->next;
                if (page) pos = page->entries;
            }
            return *this;
        }
    };
    iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
    iterator end() const {
        T *p = pCurrAddPos;
        if (pCurr && p >= pCurr->entries + N && pCurr->next)
            p = pCurr->next->entries;
        return iterator(p, 0);
    }
    template<class U> unsigned Add(const U &item) {
        new (Reserve()) T(item);
        return Size - 1;
    }
    unsigned Find(const T &item) const {
        unsigned index = 0;
        for (const T &entry : *this) {
            if (entry == item) return index;
            ++index;
        }
        return ~0u;
    }
};
typedef BSTObjectArena<MeshPtr, BSTObjectArenaScrapAlloc, 32> MeshArena;

static inline TESObjectCELL *GetCell(const CellPtr &cell) {
    return FUN_140776520(static_cast<PathingCell *>(cell.pPtr));
}

// The external specialization retains the call signature of the local template.
template<class Container>
bool FindNavmeshesForLocation(BSPathingLocation &, float, Container &, bool);
template<>
// src: PC_PDB_2019 0x14076f4b0
bool FindNavmeshesForLocation<MeshArena>(BSPathingLocation &aLocation, float afRadius,
                                         MeshArena &arRetNavMeshes, bool abConnected) {
    const NiPoint3 &center = aLocation.Location;
    TESObjectCELL *cell = GetCell(FUN_142489a50(&aLocation));
    bool found = cell != 0;
    if (found) {
        NiPoint3 searchAABBMin(center.x - afRadius, center.y - afRadius, -FLT_MAX);
        NiPoint3 searchAABBMax(center.x + afRadius, center.y + afRadius, FLT_MAX);
        if (!abConnected) {
            CellList cells;
            if (!cell->IsInterior()) {
                int icellx, icelly;
                FUN_1403b1080(cell, icellx, icelly);
                for (int x = icellx - 1; x < icellx + 2; ++x) {
                    for (int y = icelly - 1; y < icelly + 2; ++y) {
                        NiPoint3 cellmin(float(int(unsigned(x) << 12)), float(int(unsigned(y) << 12)), -FLT_MAX);
                        NiPoint3 cellmax(cellmin.x + DAT_142c86928, cellmin.y + DAT_142c86928, FLT_MAX);
                        if (FUN_14248f400(DAT_1458ceb18, cellmin, cellmax, searchAABBMin, searchAABBMax)) {
                            TESWorldSpace *world = FUN_140008880(cell);
                            unsigned key = (unsigned(short(x)) << 16) | static_cast<unsigned short>(y);
                            cells.Add(FUN_140066950(world, key));
                        }
                    }
                }
            } else {
                cells.Add(GetCell(FUN_142489a50(&aLocation)));
            }
            found = cells.size != 0;
            if (found) {
                for (unsigned i = 0; i < cells.size; ++i) {
                    TESObjectCELL *current = cells[i];
                    if (current && FUN_1403b1690(current)) {
                        for (unsigned j = 0; j < FUN_1403b1690(current)->NavMeshes.size; ++j) {
                            if (!(*FUN_1403b1690(current))[j]->deleted())
                                arRetNavMeshes.Add((*FUN_1403b1690(current))[j]);
                        }
                    }
                }
            }
        } else {
            MeshPtr spmesh;
            found = FUN_142489a90(&aLocation) && FUN_142489830(&aLocation, spmesh) &&
                    FUN_1424acdf0(spmesh.pPtr) && arRetNavMeshes.Add(spmesh) != ~0u;
        }
        found = found && arRetNavMeshes.Size != 0;
        if (found) {
            for (const MeshPtr &entry : arRetNavMeshes) {
                BSNavmesh *mesh = entry.pPtr;
                MeshPtr spmesh(mesh);
                unsigned count = FUN_1424acdf0(mesh)->Count();
                for (unsigned short i = 0; i < count; ++i) {
                    BSNavmeshInfoMap *map = DAT_145a05f90;
                    BSNavmeshInfo *info = map->GetNavMeshInfo(FUN_1424acdf0(mesh)->GetAdjacentMesh(i));
                    if (!info) continue;
                    MeshPtr spotherMesh;
                    if (FUN_14250edb0(info, spotherMesh) && arRetNavMeshes.Find(spotherMesh) == ~0u) {
                        TESObjectCELL *other = GetCell(FUN_1424acde0(spotherMesh.pPtr));
                        if (other && ((cell->IsInterior() && other == cell) ||
                            (!cell->IsInterior() && FUN_140008880(cell) == (other->IsInterior() ? 0 : other->pWorldSpace)))) {
                            NiPoint3 boundsMin, boundsMax;
                            if (FUN_1424b1cd0(spotherMesh.pPtr, boundsMin, boundsMax) &&
                                FUN_14248f400(DAT_1458ceb18, boundsMin, boundsMax, searchAABBMin, searchAABBMax))
                                arRetNavMeshes.Add(spotherMesh);
                        }
                    }
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_14076f4b0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
