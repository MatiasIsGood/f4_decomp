// src/f4staging/f4blk_1424d0000_9_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x1424d98f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424d98f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


struct MemoryContextScope {
    MemoryContextScope(uint32_t uiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = uiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(0) {
        if (apPtr) {
            apPtr->IncRefCount();
            pPtr = apPtr;
        }
    }
    BSTSmartPointer& operator=(T* apPtr) {
        if (pPtr != apPtr) {
            if (pPtr && pPtr->DecRefCount() == 0)
                delete pPtr;
            if (apPtr)
                apPtr->IncRefCount();
            pPtr = apPtr;
        }
        return *this;
    }
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p) {
            if (p->DecRefCount() == 0)
                delete p;
        }
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() { Clear(); }

    T* begin() {
        if (!size)
            return 0;
        return reinterpret_cast<T*>(this->QBuffer());
    }
    T* end() {
        if (!size)
            return 0;
        return reinterpret_cast<T*>(this->QBuffer()) + size;
    }

    void Clear() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& aVal) const {
        uint32_t uiFound = 0xFFFFFFFF;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiFound == 0xFFFFFFFF; ++i) {
            if (reinterpret_cast<const T*>(this->data)[i] == aVal)
                uiFound = i;
        }
        return uiFound;
    }

    void AddUnique(const T& aVal) {
        if (Find(aVal) == 0xFFFFFFFF) {
            uint32_t uiIdx;
            {
                BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
                uiIdx = AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
            }
            if (uiIdx != 0xFFFFFFFF) {
                T* pSlot = &reinterpret_cast<T*>(this->QBuffer())[uiIdx];
                if (pSlot)
                    ::new (pSlot) T(aVal);
            }
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    T* begin() {
        T* p = reinterpret_cast<T*>(this->data);
        if (!size)
            p = 0;
        return p;
    }
};

class TESObjectCELL;
class BSNavmesh;
class BSNavmeshInfo;
class NavMeshInfo;
class NavMesh;

BSNavmeshInfo* FUN_1424acdf0(BSNavmesh* apNavmesh);

class TESChildCell {
public:
    virtual ~TESChildCell();
};

struct BSNavmeshExternalConnection {
    uint32_t uiUnk00;
    uint32_t uiNavmeshID;
    uint32_t uiUnk08;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;

    uint32_t uiRefCount;          // +0x08 (NavMesh +0x30)
    uint8_t pad0c[0x34];          // +0x0c..+0x3f
    BSTArray<BSNavmeshExternalConnection> ExternalConnectionsA; // +0x40 (NavMesh +0x68)

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRefCount() { return static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }
    BSNavmeshInfo* QNavmeshInfo() { return FUN_1424acdf0(this); }
};

class BSNavmeshInfo {
public:
    uint32_t uiNavmeshID;         // +0x00
    uint8_t pad04[0x14];          // +0x04..+0x17
    uint32_t* pStaticAdj;         // +0x18
    BSTArray<uint32_t> DynamicAdjA; // +0x20 (size 0x18 -> ends at +0x38)
    uint8_t pad38[2];             // +0x38..+0x39
    uint16_t usStaticAdjCount;    // +0x3a
    uint8_t pad3c[4];             // +0x3c..+0x3f
    BSNavmesh* pNavmesh;          // +0x40
    uint8_t pad48[0x12];          // +0x48..+0x59
    uint8_t cFlags;               // +0x5a
    uint8_t pad5b[5];             // +0x5b..+0x5f

    void RemoveAdjacentDynamicMesh(uint32_t auiID);
    void SetNavMesh(BSNavmesh* apNavmesh);

    uint16_t GetAdjacentCount() const {
        return static_cast<uint16_t>(DynamicAdjA.size + usStaticAdjCount);
    }

    uint32_t GetAdjacentID(uint16_t ausIndex) const {
        if (ausIndex < usStaticAdjCount) {
            if (pStaticAdj)
                return pStaticAdj[ausIndex];
            return 0;
        }
        uint16_t usDyn = static_cast<uint16_t>(ausIndex - usStaticAdjCount);
        if (usDyn < DynamicAdjA.size)
            return reinterpret_cast<const uint32_t*>(DynamicAdjA.data)[usDyn];
        return 0;
    }
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    void SetNavMesh(NavMesh* apNavmesh);
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void SetNavMeshInfo(NavMeshInfo* apInfo);
    bool UpdateNavMeshInfo();
};

class NavMeshArray {
public:
    BSTArray<BSTSmartPointer<NavMesh> > NavmeshesA;

    void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
};

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
    void SetNavMeshArray(NavMeshArray* apArray);
    bool AddNavmesh(const BSTSmartPointer<NavMesh>& aspNavmesh);
    bool RemoveNavmesh(const BSTSmartPointer<NavMesh>& aspNavmesh);
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void unk08();
    virtual NavMeshInfo* GetNavmeshInfo(uint32_t auiID);
};

class NavMeshInfoMapBasePad {
public:
    virtual ~NavMeshInfoMapBasePad();
    uint8_t pad08[0x18];
};

class NavMeshInfoMap : public NavMeshInfoMapBasePad, public BSNavmeshInfoMap {
public:
    void RemoveNavMeshInfo(uint32_t auiID);
    void AddNavMeshInfo(NavMeshInfo* apInfo);
};

extern BSNavmeshInfoMap* DAT_145a05f90;

template <class T>
struct BSTArrayIter {
    T* p;
    BSTArrayIter(T* ap) : p(ap) {}
    T& operator*() { return *p; }
    void operator++() { ++p; }
    bool operator!=(const BSTArrayIter& o) const { return p != o.p; }
};

struct EmptyFunctor {};

void FUN_1424e1b20(void* apArray, const EmptyFunctor& arFunctor, bool abFlag);
TESObjectCELL* FUN_14073dab0(NavMesh* apNavmesh);
void FUN_140154080(TESForm* apForm, bool abDisabled);
void FUN_1424e01c0(NavMesh* apOld, NavMesh* apNew);

namespace DynamicNavmesh {
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            NavMeshInfo* pInfo;
            NavMesh* pNewNavmesh;
            uint8_t pad10[0x20];
        };

        struct InjectedNavmeshRecord {
            uint8_t pad00[0x10];
            BSNavmeshInfo* pInfo;
            BSTSmartPointer<NavMesh> spNavmesh;
        };

        uint8_t pad00[0x50];
        BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA; // +0x50
        BSTArray<InjectedNavmeshRecord> InjectedNavmeshesA;             // +0x68
        BSTArray<NavMeshInfo*> PreviousInjectedNavmeshesA;              // +0x80
        HANDLE HasWork;                                                 // +0x98
        HANDLE WorkComplete;                                            // +0xa0
        void* spBuildTask;                                              // +0xa8
        bool Exiting;                                                   // +0xb0

        void Finish();
    };
}

// src: PC_PDB_2019 0x1424d98f0
void DynamicNavmesh::BuildThread::Finish() {
    MemoryContextScope kMemCtx(0x4a);

    { EmptyFunctor kPred; FUN_1424e1b20(&CurrentNavmeshReplacementsA, kPred, true); }

    {
        BSTArrayIter<NavMeshInfo*> it1(PreviousInjectedNavmeshesA.begin());
        BSTArrayIter<NavMeshInfo*> end1(PreviousInjectedNavmeshesA.end());
        for (BSTArrayIter<NavMeshInfo*>* pit1 = &it1; *pit1 != end1; ++(*pit1)) {
            NavMeshInfo* pInfo = **pit1;
            if (!pInfo)
                continue;

            BSNavmesh* pMesh = pInfo->pNavmesh;
            BSTSmartPointer<NavMesh> spprevNavmesh;
            if (pMesh)
                spprevNavmesh = static_cast<NavMesh*>(pMesh);
            if (spprevNavmesh) {
                TESObjectCELL* pCell = FUN_14073dab0(spprevNavmesh);
                if (pCell)
                    pCell->RemoveNavmesh(spprevNavmesh);

                if (pInfo->cFlags & 0x80) {
                    int iCount = pInfo->GetAdjacentCount();
                    for (uint16_t i = 0; i < iCount; ++i) {
                        uint32_t uiAdjID = pInfo->GetAdjacentID(i);
                        if (uiAdjID) {
                            BSNavmeshInfo* pAdj = DAT_145a05f90->GetNavmeshInfo(uiAdjID);
                            if (pAdj)
                                pAdj->RemoveAdjacentDynamicMesh(spprevNavmesh->GetNavmeshID());
                        }
                    }
                }

                FUN_140154080(spprevNavmesh, true);
            }
        }
    }

    PreviousInjectedNavmeshesA.Clear();

    {
        BSTArrayIter<NavmeshReplacementRecord> it2(CurrentNavmeshReplacementsA.begin());
        BSTArrayIter<NavmeshReplacementRecord> end2(CurrentNavmeshReplacementsA.end());
        for (BSTArrayIter<NavmeshReplacementRecord>* pit2 = &it2; *pit2 != end2; ++(*pit2)) {
            NavmeshReplacementRecord& rIt = **pit2;
            BSTSmartPointer<NavMesh> spOld;
            if (rIt.pInfo->pNavmesh)
                spOld = static_cast<NavMesh*>(rIt.pInfo->pNavmesh);
            if (spOld) {
                FUN_1424e01c0(spOld, rIt.pNewNavmesh);
                rIt.pInfo->SetNavMesh(rIt.pNewNavmesh);
                FUN_140154080(spOld, true);
            }
        }
    }

    for (InjectedNavmeshRecord& rIt : InjectedNavmeshesA) {
        TESObjectCELL* pCell = FUN_14073dab0(rIt.spNavmesh);
        if (!pCell)
            continue;

        if (!pCell->GetNavMeshArray())
            pCell->SetNavMeshArray(new NavMeshArray());

        pCell->AddNavmesh(rIt.spNavmesh);

        NavMeshInfo* pInfo = DAT_145a05f90->GetNavmeshInfo(rIt.spNavmesh->iFormID);
        if (pInfo) {
            pInfo->BSNavmeshInfo::SetNavMesh(static_cast<BSNavmesh*>(rIt.spNavmesh.get()));
            rIt.spNavmesh->SetNavMeshInfo(pInfo);
            NavMeshInfoMap* pMap = static_cast<NavMeshInfoMap*>(DAT_145a05f90);
            pMap->RemoveNavMeshInfo(pInfo->uiNavmeshID);
            pMap->AddNavMeshInfo(pInfo);
        }

        rIt.spNavmesh->UpdateNavMeshInfo();
        rIt.pInfo = rIt.spNavmesh->QNavmeshInfo();
        rIt.spNavmesh->QNavmeshInfo()->cFlags |= 0x80;

        BSScrapArray<uint32_t> adjNavmeshes;
        for (BSNavmeshExternalConnection& rConn : rIt.spNavmesh->ExternalConnectionsA) {
            adjNavmeshes.AddUnique(rConn.uiNavmeshID);
        }

        for (BSTArrayIter<uint32_t> pAdjIt(adjNavmeshes.begin()), pAdjEnd(adjNavmeshes.end()); pAdjIt != pAdjEnd; ++pAdjIt) {
            BSNavmeshInfo* pAdj = DAT_145a05f90->GetNavmeshInfo(*pAdjIt);
            if (pAdj)
                pAdj->DynamicAdjA.AddUnique(rIt.spNavmesh->GetNavmeshID());
        }
    }

    ResetEvent(WorkComplete);
}
}   // namespace f4m_1424d98f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
