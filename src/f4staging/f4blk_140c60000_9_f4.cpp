// src/f4staging/f4blk_140c60000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140c69390
namespace f4m_140c69390 {
// src: PC_PDB_2019 0x140c69390

extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedDecrement(long volatile*);

class HandleManager {};
class ProjectileLaunchData {};

class NiRefObject_140c69390 {
public:
    virtual ~NiRefObject_140c69390();
    virtual void DeleteThis();

    void IncRef() {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_refCount;
};

template <class T, class HM>
class BSPointerHandleManagerInterface {};

template <class T>
class BSPointerHandleSmartPointer;

class Projectile {
public:
    struct FindMatchingProjectileFunctor {
        bool operator()(
            const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& proj,
            const ProjectileLaunchData& data) const;
    };
    uint8_t m_unk00[0x20];
    NiRefObject_140c69390 m_refObj;
};

template <class T>
class BSPointerHandleSmartPointer {
public:
    BSPointerHandleSmartPointer() : m_ptr(0) {}
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& rhs) : m_ptr(rhs.m_ptr) {
        if (m_ptr) {
            m_ptr->m_refObj.IncRef();
        }
    }
    ~BSPointerHandleSmartPointer() {
        if (m_ptr) {
            m_ptr->m_refObj.DecRef();
        }
    }

    BSPointerHandleSmartPointer& operator=(const BSPointerHandleSmartPointer& rhs) {
        Projectile* old = m_ptr;
        Projectile* next = rhs.m_ptr;
        if (old != next) {
            if (next) {
                next->m_refObj.IncRef();
            }
            m_ptr = next;
            if (old) {
                old->m_refObj.DecRef();
            }
        }
        return *this;
    }

    Projectile* m_ptr;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjHandlePtr;

template <class T>
struct SimpleArray_140c69390 {
    __forceinline uint32_t FindMatch(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor) const {
        uint32_t idx = 0xFFFFFFFFu;
        uint32_t count = m_size;
        for (uint32_t i = 0; i < count; ++i) {
            if (idx != 0xFFFFFFFFu) {
                break;
            }
            if (functor(m_data[i], data)) {
                idx = i;
            }
        }
        return idx;
    }

    T* m_data;
    uint32_t m_capacity;
    uint32_t m_pad0C;
    uint32_t m_size;
    uint32_t m_pad14;
};

class ProjectileManager_140c69390 {
public:
    ProjHandlePtr FindMatching_140c69390(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor);

    uint8_t m_unk00[0x08];
    SimpleArray_140c69390<ProjHandlePtr> m_arr08;
    SimpleArray_140c69390<ProjHandlePtr> m_arr20;
    uint8_t m_unk38[0x50 - 0x38];
    BSSpinLock m_lock;
};

ProjHandlePtr ProjectileManager_140c69390::FindMatching_140c69390(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    ProjHandlePtr result;
    uint32_t idx = m_arr08.FindMatch(data, functor);
    if (idx < m_arr08.m_size) {
        result = m_arr08.m_data[idx];
    } else {
        idx = m_arr20.FindMatch(data, functor);
        if (idx < m_arr20.m_size) {
            result = m_arr20.m_data[idx];
        }
    }
    return result;
}
}   // namespace f4m_140c69390
