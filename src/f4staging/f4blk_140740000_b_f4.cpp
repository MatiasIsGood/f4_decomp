// src/f4staging/f4blk_140740000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14074bf80
namespace f4m_14074bf80 {
// src: PC_PDB_2019 (class name; the lock calls are bound in the shared symbol map)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    volatile int iWriterThread;
    volatile int iLock;
};

// Holds a read lock for a scope.  src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock DAT_145a05fd0;   // the navmesh array lock.  Reasoned.

// src: PC_PDB_2019 (class name).  Reasoned layout: the reference count at +0x30.
class NavMesh {
public:
    virtual ~NavMesh();

    char Unknown08[0x28];
    volatile long iRefCount;   // +0x30
};

struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (class name and member name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr) {
            _InterlockedIncrement(&pPtr->iRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0) {
            delete pOld;
        }
    }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class name and member name)
class NavMeshArray {
public:
    unsigned int GetNavMeshIndex(BSTSmartPointer<NavMesh> apNavMesh);

    struct NavMeshList : public BSTArrayHeapAllocator, public BSTArrayBase {
        const BSTSmartPointer<NavMesh>& operator[](uint32_t auiIndex) const { return static_cast<const BSTSmartPointer<NavMesh>*>(data)[auiIndex]; }
    } NavMeshes;
};

// src: PC_PDB_2019 0x14074bf80
unsigned int NavMeshArray::GetNavMeshIndex(BSTSmartPointer<NavMesh> apNavMesh)
{
    BSAutoReadLock kLocker(DAT_145a05fd0);
    for (unsigned int i = 0; i < NavMeshes.size; ++i) {
        if (NavMeshes[i] == apNavMesh) {
            return i;
        }
    }
    return (unsigned int)-1;
}
}   // namespace f4m_14074bf80
