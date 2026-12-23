// src/f4staging/f4blk_140e80000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140e863f0
namespace f4m_140e863f0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    uint8_t _pad[0x20];
    BSHandleRefObject refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* p = rhs.m_pObject;
        if (p) {
            p->refCount.IncRefCount();
        }
        m_pObject = p;
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->refCount.DecRefCount();
        }
    }

    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }

    template <class T>
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : m_pObject(rhs.m_pObject) {
        RefCount::Acquire(m_pObject);
    }

    ~BSTSmartPointer() {
        RefCount::Release(m_pObject);
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    volatile long uiRefCount;

    bool GetActor(NiPointer<Actor>& outActor) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int idx = AddUninitialized(functor, capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            ::new (static_cast<T*>(data) + idx) T(item);
        }
        return idx;
    }
};

extern "C" {
extern Actor* DAT_1459d6fd0;
}

struct CollectRidersFunctor {
    BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>* riders;

    uint32_t operator()(BSTSmartPointer<RefrInteraction> arspInteraction) const;
};

// src: PC_PDB_2019 0x140e863f0
uint32_t CollectRidersFunctor::operator()(BSTSmartPointer<RefrInteraction> arspInteraction) const {
    NiPointer<Actor> sprider;
    arspInteraction->GetActor(sprider);
    if (sprider.m_pObject && sprider.m_pObject != DAT_1459d6fd0) {
        riders->Add(sprider);
    }
    return 1;
}
}   // namespace f4m_140e863f0
