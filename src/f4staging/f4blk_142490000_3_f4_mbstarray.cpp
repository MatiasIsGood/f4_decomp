// src/f4staging/f4blk_142490000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142493f30
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142493f30 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingLockData;
class BSNavmeshInfo;

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long uiRefCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        RefCountPolicy::Release(pObject);
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& arDest) const;

    void Clear() {
        T* pData = static_cast<T*>(this->QBuffer());
        if (pData) {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pData[i].~T();
            }
            this->size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->QBuffer())[auiIndex];
    }
};

template <>
BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();

template <class Allocator>
struct BSNavmeshInfoPathBase {
    BSTArray<const BSNavmeshInfo*, Allocator> NavmeshInfoA;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, Allocator> DoorsA;
};

struct BSScrapNavmeshInfoPath : public BSNavmeshInfoPathBase<BSScrapArrayAllocator> {
    BSScrapNavmeshInfoPath();
};

class BSPathing {
public:
    enum DOOR_LOCK_DISPOSITION {
        DOOR_LOCK_DISPOSITION_0 = 0
    };

    bool BuildNavmeshInfoPathUsingPrecomputedPaths(
        BSPathingLockData* apActorLockData,
        NiPoint3 const& arStartLocation,
        BSNavmeshInfo const* apStartMesh,
        NiPoint3 const& arGoalLocation,
        BSNavmeshInfo const* apGoalMesh,
        BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
        BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
};

class BSNavmeshInfoSearch {
public:
    virtual ~BSNavmeshInfoSearch();

    bool Pathfind(
        BSPathingLockData* apActorLockData,
        NiPoint3 const& arStartLocation,
        BSNavmeshInfo const* apStartMesh,
        NiPoint3 const& arGoalLocation,
        BSNavmeshInfo const* apGoalMesh,
        BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
        BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition,
        bool abReverse);
};

class BSPrecomputedNavmeshInfoSearch : public BSNavmeshInfoSearch {
public:
    BSPrecomputedNavmeshInfoSearch();
    virtual ~BSPrecomputedNavmeshInfoSearch();

    uint8_t m_data[0x238];
};

class BSPrecomputedNavmeshInfoPathMap {
public:
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* GetPrecomputedPath(
        const BSNavmeshInfo* apStart,
        const BSNavmeshInfo* apGoal) const;
};

extern BSPrecomputedNavmeshInfoPathMap* DAT_146593d78;

namespace BSPrecomputedNavmeshInfoPathUtils {
    bool ReversePath(const BSScrapNavmeshInfoPath& arSource, BSScrapNavmeshInfoPath& arDest);
    bool MergePaths(const BSScrapNavmeshInfoPath& arFirst, const BSScrapNavmeshInfoPath& arSecond, BSScrapNavmeshInfoPath& arDest);
    bool MergePaths(const BSScrapNavmeshInfoPath& arFirst, const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arMiddle, const BSScrapNavmeshInfoPath& arSecond, BSScrapNavmeshInfoPath& arDest);
}

// src: PC_PDB_2019 0x142493f30
bool BSPathing::BuildNavmeshInfoPathUsingPrecomputedPaths(
    BSPathingLockData* apActorLockData,
    NiPoint3 const& arStartLocation,
    BSNavmeshInfo const* apStartMesh,
    NiPoint3 const& arGoalLocation,
    BSNavmeshInfo const* apGoalMesh,
    BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
    BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition)
{
    BSPrecomputedNavmeshInfoSearch searchToStartOfPrecomputed;
    bool bFoundPath = searchToStartOfPrecomputed.Pathfind(
        apActorLockData,
        arStartLocation,
        apStartMesh,
        arGoalLocation,
        apGoalMesh,
        arOutNavmeshInfoPath,
        aeDoorLockDisposition,
        false);

    if (bFoundPath) {
        const BSNavmeshInfo* pStartPrecomputed = arOutNavmeshInfoPath.NavmeshInfoA[arOutNavmeshInfoPath.NavmeshInfoA.size - 1];
        if (pStartPrecomputed != apGoalMesh) {
            BSScrapNavmeshInfoPath pathToStart;
            arOutNavmeshInfoPath.NavmeshInfoA.CopyTo(pathToStart.NavmeshInfoA);
            arOutNavmeshInfoPath.DoorsA.CopyTo(pathToStart.DoorsA);
            arOutNavmeshInfoPath.NavmeshInfoA.Clear();
            arOutNavmeshInfoPath.DoorsA.Clear();

            BSScrapNavmeshInfoPath pathToGoal;
            BSPrecomputedNavmeshInfoSearch searchToGoalOfPrecomputed;
            bFoundPath = searchToGoalOfPrecomputed.Pathfind(
                apActorLockData,
                arGoalLocation,
                apGoalMesh,
                arStartLocation,
                apStartMesh,
                pathToGoal,
                aeDoorLockDisposition,
                true);

            if (bFoundPath) {
                const BSNavmeshInfo* pGoalPrecomputed = pathToGoal.NavmeshInfoA[pathToGoal.NavmeshInfoA.size - 1];
                if (pGoalPrecomputed != apStartMesh) {
                    if (pStartPrecomputed == pGoalPrecomputed) {
                        bFoundPath = BSPrecomputedNavmeshInfoPathUtils::MergePaths(pathToStart, pathToGoal, arOutNavmeshInfoPath);
                    } else {
                        const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pPrecomputedPath =
                            DAT_146593d78->GetPrecomputedPath(pStartPrecomputed, pGoalPrecomputed);
                        bFoundPath = (pPrecomputedPath != 0);
                        if (bFoundPath) {
                            bFoundPath = BSPrecomputedNavmeshInfoPathUtils::MergePaths(
                                pathToStart, *pPrecomputedPath, pathToGoal, arOutNavmeshInfoPath);
                        }
                    }
                } else {
                    bFoundPath = BSPrecomputedNavmeshInfoPathUtils::ReversePath(pathToGoal, arOutNavmeshInfoPath);
                }
            }
        }
    }

    return bFoundPath;
}
}   // namespace f4m_142493f30
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
