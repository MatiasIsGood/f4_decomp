// src/f4staging/f4blk_1424d0000_a_f4_mbstarray-nipoint3a-nirefobjectdecref.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include <new>

// @f4 0x1424da6d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace f4m_1424da6d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

static inline void SetRow(NiPoint4& row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static __forceinline void CopyRotation(NiMatrix3& dest, const NiMatrix3& src) {
    SetRow(dest.m_pEntry[0], src.m_pEntry[0].v.x, src.m_pEntry[0].v.y, src.m_pEntry[0].v.z,
           src.m_pEntry[0].v.w);
    {
        const float w = src.m_pEntry[1].v.w;
        const float y = src.m_pEntry[1].v.y;
        SetRow(dest.m_pEntry[1], src.m_pEntry[1].v.x, y, src.m_pEntry[1].v.z, w);
    }
    {
        const float w = src.m_pEntry[2].v.w;
        const float y = src.m_pEntry[2].v.y;
        SetRow(dest.m_pEntry[2], src.m_pEntry[2].v.x, y, src.m_pEntry[2].v.z, w);
    }
}

namespace BSNavmeshMath {
struct OrientedBoundingBox {
    NiTransform Transform;
    NiPoint3 MinLocalPos, MaxLocalPos;
};
struct AxisAlignedBoundingBox {
    NiPoint3 Min, Max;
};
} // namespace BSNavmeshMath

template <class T> class NiPointer {
public:
    NiPointer(T* p) : m_pObject(p) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    void* pColObj;
    void* spCoverData;
    NiPoint3A Center;
    float hkRot[4];
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin, OriginalMax;
    NiPoint3A BoxMin, BoxMax;
    NiPoint3A aabbMin, aabbMax;
    NiPoint3A Rotation;
    char tail[0x150 - 0x110];
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* ptr;
    BSTArrayIterator(T* p) : ptr(p) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++() {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& o) const { return ptr != o.ptr; }
};

template <class T> class NavArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    typedef BSTArrayIterator<T> iterator;
    T* items() const { return static_cast<T*>(data); }
    bool empty() const { return size == 0; }
    __forceinline iterator begin() const { return empty() ? 0 : items(); }
    __forceinline iterator end() const { return empty() ? 0 : items() + size; }
    __forceinline void Clear() {
        if (data) {
            T* item = items();
            for (unsigned int i = 0, count = size; i < count; ++i, ++item)
                item->~T();
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Add(const T& arItem) {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            index = AddUninitialized(static_cast<const IAllocatorFunctor&>(functor), capacity, sizeof(T));
        }
        if (index != 0xffffffff) {
            T* slot = new (&items()[index]) T(arItem);
            // Both stores belong to the successful construction path.
            if (slot)
                slot->m_pObject = arItem.m_pObject;
        }
    }
};

class BSNavmeshInfo;
class BSNavmesh;
struct BSTScatterTableDefaultHashPolicy;
template <class T, class H> class BSTSet;
extern BSNavmeshInfo* FUN_1424acdf0(const BSNavmesh* self);
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    void ApplyActivePrecuts(const BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy>& arActivePrecutIDsA);
    void UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut);
    BSNavmeshInfo* QNavmeshInfo() const { return FUN_1424acdf0(this); }
    char data10[0x1e8 - 0xc];
    BSNavmeshInfo* pNavmeshInfo;
    char data1f0[0x208 - 0x1f0];
};

class TESChildCell {
public:
    virtual void* GetChildCell() = 0;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsInitiallyDisabled() const { return (iFormFlags >> 11) & 1; }
};

template <class T> class NavmeshPointer {
public:
    NavmeshPointer() : ptr(0) {}
    ~NavmeshPointer() {
        T* p = ptr;
        if (p) {
            long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount));
            if (!remaining)
                delete p;
        }
    }
    T* get() const { return ptr; }
    T* ptr;
};

class BSNavmeshInfo {
public:
    char data00[0x5a];
    unsigned char uiFlags;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void Unknown1();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int aiID);
};
extern BSNavmeshInfoMap* DAT_145a05f90;

template <class T, class H> class BSTSet {
    char table[0x30];
};
class NavMeshObstacleManager {
public:
    char data00[0x38];
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> ActivePrecuts;
};
extern NavMeshObstacleManager* DAT_1458e0ae8;

class NavMeshObstacleManagerAutoLock {
public:
    NavMeshObstacleManagerAutoLock();
    ~NavMeshObstacleManagerAutoLock();
};

extern void FUN_141b13830(void* self);
extern void FUN_1424e3a20(void* self);
struct ScrapArenaAllocator {
    void* heap;
    ScrapArenaAllocator() { FUN_141b13830(this); }
};
template <class T> struct BSTObjectArena : ScrapArenaAllocator {
    struct Page {
        T entries[32];
        Page* next;
    };
    struct Iterator {
        T* entry;
        Page* block;
        Iterator(T* p, Page* c) : entry(p), block(c) {}
        T& operator*() const { return *entry; }
        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        Iterator& operator++() {
            if (++entry >= block->entries + 32) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
            return *this;
        }
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { FUN_1424e3a20(this); }
    __forceinline Iterator end() const {
        T* limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + 32 && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    __forceinline Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};
struct NavMeshRef {
    NavMesh* ptr;
};
typedef BSTObjectArena<NavMeshRef> NavMeshArena;

namespace DynamicNavmesh {
struct OperationRecord {
    unsigned int uiParentID;
    unsigned char Layer;
    BSNavmeshMath::OrientedBoundingBox Bounds;
    NavMesh* spNavmeshToInject;
    BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
    NavArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA, spUndercutObstaclesA;
};
struct PrecutActivationRecord {
    unsigned int PrecutID;
    BSNavmeshMath::OrientedBoundingBox Bounds;
    bool SetActive;
};
class BuildTask {
public:
    long refCount;
    NavArray<OperationRecord> BuildOperationsA;
    NavArray<PrecutActivationRecord> BuildPrecutTogglesA;
    NavArray<unsigned int> BuildNewNavmeshesToPrecutA;
};
class BuildThread {
public:
    struct NavmeshReplacementRecord {
        void* pInfo;
        NavMesh* spNewNavmesh;
        NavMesh* spOriginalNavmesh;
        NavArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
    };

private:
    void CreateRecordsForOverlappedNavmeshes();

    char thread[0xa8];
    BuildTask* spBuildTask;
    bool Exiting;
};
} // namespace DynamicNavmesh

// The output is a single intrusive pointer released at the end of each iteration.
extern bool FUN_14250edb0(const BSNavmeshInfo* self, NavmeshPointer<BSNavmesh>& aReturnNavMeshPtr);
// The call passes the address of a single NavMesh pointer in both loops.
extern DynamicNavmesh::BuildThread::NavmeshReplacementRecord& FUN_1424da2c0(DynamicNavmesh::BuildThread* self,
                                                                            const NavMeshRef* arspNavmesh);
// The output arena holds pages of 32 single-pointer entries.
extern void FUN_14073e620(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                          NavMeshArena& arOUTOverlappingNavmeshesA);
// Both obstacle calls use the heap array layout with one pointer per element.
extern void FUN_140758bf0(unsigned int aRefID, bool abGatherAll,
                          NavArray<NiPointer<BSNavmeshObstacleData>>& arOUTspObstaclesA);
// The destination is the obstacle array embedded in the replacement record.
extern bool FUN_1424e17d0(NavArray<NiPointer<BSNavmeshObstacleData>>* self,
                          NavArray<NiPointer<BSNavmeshObstacleData>>& arDestArray);
extern BSNavmeshMath::AxisAlignedBoundingBox& FUN_1424c4760(BSNavmeshMath::AxisAlignedBoundingBox& arResult,
                                                            const BSNavmeshMath::OrientedBoundingBox& arBox);
extern BSNavmeshObstacleData* FUN_1424fae00(BSNavmeshObstacleData* self);

static __forceinline BSNavmeshObstacleData* CreateObstacleData() {
    void* memory = MemoryManager::Instance().Allocate(sizeof(BSNavmeshObstacleData), 16, true);
    return memory ? FUN_1424fae00(static_cast<BSNavmeshObstacleData*>(memory)) : 0;
}

static __forceinline float NiMax(float a, float b) {
    return a > b ? a : b;
}

// src: PC_PDB_2019 0x1424da6d0
void DynamicNavmesh::BuildThread::CreateRecordsForOverlappedNavmeshes() {
    NavMeshObstacleManagerAutoLock autoLock;

    NavArray<unsigned int>& ids = spBuildTask->BuildNewNavmeshesToPrecutA;
    BSTArrayIterator<unsigned int> idIt = ids.begin();
    for (auto idEnd = ids.end(); idIt != idEnd; ++idIt) {
        BSNavmeshInfo* pInfo = DAT_145a05f90->GetNavMeshInfoFixID(*idIt);
        if (pInfo) {
            NavmeshPointer<BSNavmesh> spnavmesh;
            FUN_14250edb0(pInfo, spnavmesh);
            if (spnavmesh.get()) {
                NavMesh* pNavmesh = static_cast<NavMesh*>(spnavmesh.get());
                NavMeshRef navmeshRef;
                navmeshRef.ptr = pNavmesh;
                if (pNavmesh)
                    _InterlockedIncrement(reinterpret_cast<long*>(&pNavmesh->uiRefCount));
                NavmeshReplacementRecord& record = FUN_1424da2c0(this, &navmeshRef);
                if (pNavmesh && _InterlockedDecrement(reinterpret_cast<long*>(&pNavmesh->uiRefCount)) == 0)
                    delete pNavmesh;
                record.spOriginalNavmesh->ApplyActivePrecuts(DAT_1458e0ae8->ActivePrecuts);
            }
        }
    }

    NavArray<OperationRecord>& operations = spBuildTask->BuildOperationsA;
    for (OperationRecord& op : operations) {
        op.spObstaclesA.Clear();
        NavMeshArena overlappedNavmeshesA;
        BSNavmeshMath::AxisAlignedBoundingBox aabb;
        FUN_1424c4760(aabb, op.Bounds);
        FUN_14073e620(aabb.Min, aabb.Max, overlappedNavmeshesA);
        FUN_140758bf0(op.uiParentID, false, op.spObstaclesA);
        if (op.spObstaclesA.size == 0) {
            NiPointer<BSNavmeshObstacleData> spObstacle(CreateObstacleData());
            CopyRotation(spObstacle->Orientation, op.Bounds.Transform.m_Rotate);
            spObstacle->Center = op.Bounds.Transform.m_Translate;
            spObstacle->BoxMin = op.Bounds.MinLocalPos;
            spObstacle->BoxMax = op.Bounds.MaxLocalPos;
            spObstacle->aabbMin = aabb.Min;
            spObstacle->aabbMax = aabb.Max;
            op.spObstaclesA.Add(spObstacle);
        } else if (op.spNavmeshToInject) {
            NiPointer<BSNavmeshObstacleData> spObstacle(CreateObstacleData());
            CopyRotation(spObstacle->Orientation, op.Bounds.Transform.m_Rotate);
            spObstacle->Center = op.Bounds.Transform.m_Translate;
            spObstacle->BoxMin = op.NavmeshBounds.Min;
            spObstacle->BoxMax = op.NavmeshBounds.Max;
            spObstacle->aabbMin = aabb.Min;
            spObstacle->aabbMax = aabb.Max;
            op.spObstaclesA.Add(spObstacle);
        }

        BSTArrayIterator<NiPointer<BSNavmeshObstacleData>> obstacleIt = op.spObstaclesA.begin();
        for (auto obstacleEnd = op.spObstaclesA.end(); obstacleIt != obstacleEnd; ++obstacleIt) {
            (*obstacleIt)->aabbMax.z = NiMax((*obstacleIt)->aabbMax.z - 16.0f, (*obstacleIt)->aabbMin.z);
            (*obstacleIt)->BoxMax.z = NiMax((*obstacleIt)->BoxMax.z - 16.0f, (*obstacleIt)->BoxMin.z);
        }

        for (NavMeshArena::Iterator nav = overlappedNavmeshesA.begin(), navEnd = overlappedNavmeshesA.end();
             nav != navEnd; ++nav) {
            if (!(*nav).ptr->IsInitiallyDisabled() && !(*nav).ptr->IsDeleted() && (*nav).ptr->QNavmeshInfo() &&
                !((*nav).ptr->QNavmeshInfo()->uiFlags & 0x80)) {
                NavmeshReplacementRecord& record = FUN_1424da2c0(this, &*nav);
                FUN_1424e17d0(&op.spObstaclesA, record.spObstaclesA);
            }
        }
    }

    NavArray<PrecutActivationRecord>& toggles = spBuildTask->BuildPrecutTogglesA;
    for (PrecutActivationRecord& toggle : toggles) {
        BSNavmeshMath::AxisAlignedBoundingBox worldAABB;
        FUN_1424c4760(worldAABB, toggle.Bounds);
        NavMeshArena navmeshesA;
        FUN_14073e620(worldAABB.Min, worldAABB.Max, navmeshesA);
        for (NavMeshArena::Iterator nav = navmeshesA.begin(), navEnd = navmeshesA.end(); nav != navEnd; ++nav) {
            if (!(*nav).ptr->IsInitiallyDisabled() && !(*nav).ptr->IsDeleted() && (*nav).ptr->QNavmeshInfo() &&
                !((*nav).ptr->QNavmeshInfo()->uiFlags & 0x80)) {
                NavmeshReplacementRecord& record = FUN_1424da2c0(this, &*nav);
                record.spOriginalNavmesh->UpdatePrecutState(toggle.PrecutID, toggle.SetActive);
            }
        }
    }
}
}   // namespace f4m_1424da6d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
