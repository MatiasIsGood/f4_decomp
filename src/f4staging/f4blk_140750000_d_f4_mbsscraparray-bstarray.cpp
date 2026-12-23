// src/f4staging/f4blk_140750000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>

// @f4 0x14075d6b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14075d6b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    T* begin()
    {
        T* p = static_cast<T*>(this->data);
        if (!size)
            p = 0;
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRefCount(); }
    template <class T>
    static __forceinline void Release(T* object) { object->DecRefCount(); }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (apObject)
            Manager::Acquire(apObject);
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh : public NiRefObject {
public:
    bool GetBounds(NiPoint3& arMin, NiPoint3& arMax) const;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)))
            delete this;
    }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

extern BSReadWriteLock DAT_145a05fd0;

class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> {
public:
    uint32_t GetSize() const { return size; }
    __forceinline BSTSmartPointer<NavMesh> GetNavMesh(uint32_t auiIndex)
    {
        BSAutoReadLock lock(DAT_145a05fd0);
        NavMesh* pNavMesh = auiIndex >= size ? 0 : (*this)[auiIndex].pPtr;
        return BSTSmartPointer<NavMesh>(pNavMesh);
    }
};

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    uint64_t unk010[0x1a];
    NiPoint3 kBoundsMin;
    uint32_t unk0ec;
    NiPoint3 kBoundsMax;
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPathing {
public:
    bool DoAABBsOverlap(const NiPoint3& arMinA, const NiPoint3& arMaxA, const NiPoint3& arMinB, const NiPoint3& arMaxB) const;
};

extern BSPathing* DAT_1458cd038;

void FUN_14075d420(const NiPointer<BSNavmeshObstacleData>& apData, BSScrapArray<TESObjectCELL*>& arCells);

// src: PC_PDB_2019 0x14075d6b0
bool FUN_14075d6b0(const NiPointer<BSNavmeshObstacleData>& apData, BSScrapArray<BSTSmartPointer<NavMesh> >& arReturnNavMeshArray)
{
    BSScrapArray<TESObjectCELL*> cells;
    FUN_14075d420(apData, cells);
    for (TESObjectCELL** it = cells.begin(), ** itEnd = cells.end(); it != itEnd; ++it) {
        // Q14: the loop walks the list through a reference to its position
        TESObjectCELL**& iter = it;
        NavMeshArray* pNavMeshArray = (*iter)->GetNavMeshArray();
        if (pNavMeshArray) {
            for (uint32_t i = 0; i < pNavMeshArray->GetSize(); ++i) {
                BSTSmartPointer<NavMesh> spNavMesh = pNavMeshArray->GetNavMesh(i);
                NiPoint3 navmeshMax;
                NiPoint3 navmeshMin;
                if (spNavMesh->GetBounds(navmeshMin, navmeshMax) && !spNavMesh->IsDeleted()) {
                    navmeshMax.z += 128.0f;
                    if (DAT_1458cd038->DoAABBsOverlap(navmeshMin, navmeshMax, apData->kBoundsMin, apData->kBoundsMax))
                        arReturnNavMeshArray.Add(spNavMesh);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_14075d6b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
