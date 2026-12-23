// src/f4staging/f4blk_142850000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142850100
namespace f4m_142850100 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kOther)
    {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }

    float x, y, z;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_lRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    volatile long m_lRefCount;  // 08
};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    char pad10[0x60 - 0x10];
    NiPoint3 m_kLocalTranslate;  // 60
    char pad6c[0xa0 - 0x6c];
    NiPoint3 m_kWorldTranslate;  // A0
    char padac[0x108 - 0xac];
    unsigned __int64 m_uFlags;   // 108
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    BSTArrayIterator(T* p) : m_p(p) {}
    T& operator*() const { return *m_p; }
    BSTArrayIterator& operator++() { ++m_p; return *this; }
    bool operator!=(const BSTArrayIterator& kOther) const { return m_p != kOther.m_p; }

    T* m_p;
};

// A BSTArray of scene objects kept by DrawWorld.
struct ObjectArray {
    typedef BSTArrayIterator<NiPointer<NiAVObject> > iterator;

    iterator begin()
    {
        NiPointer<NiAVObject>* first = static_cast<NiPointer<NiAVObject>*>(alloc.data);
        if (!base.size)
            first = 0;
        return iterator(first);
    }

    iterator end()
    {
        NiPointer<NiAVObject>* last = 0;
        if (base.size)
            last = static_cast<NiPointer<NiAVObject>*>(alloc.data) + base.size;
        return iterator(last);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

enum BSVisitControl {
    BSVC_CONTINUE = 0
};

class BSGeometry;

// BSVisit::TraverseScenegraphGeometries<lambda>
template <class F>
struct BSVisit_FUN_142858440 {
    static BSVisitControl Call(NiAVObject* apAVObject, const F& visitor);
};

template <class F>
inline BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const F& visitor)
{
    return BSVisit_FUN_142858440<F>::Call(apAVObject, visitor);
}

class BSThreadStagesManager {
public:
    static void SetThreadStage(unsigned int uiStage);
};

class BSShaderManager {
public:
    static void SetRenderMode(unsigned int uiMode);
};

struct EyeHolder {
    char pad00[0x28];
    NiAVObject* pEyeObject;  // 28
};

struct AccumulatorState {
    char pad000[0x30c];
    NiPoint3 kEyePosition;  // 30C
};

extern ObjectArray DAT_1467239c8;          // first-person objects moved into the world
extern NiPoint3 DAT_1467232e0;             // saved camera position
extern NiAVObject* DAT_1467232f8;          // the camera
extern unsigned int DAT_14672326c;         // saved thread stage
extern EyeHolder* DAT_146723238;
extern AccumulatorState* DAT_1467231b0;

namespace DrawWorld {
    void Restore1stPersonToWorld();
}

// src: PC_PDB_2019 0x142850100
void DrawWorld::Restore1stPersonToWorld()
{
    for (NiPointer<NiAVObject>& spObject : DAT_1467239c8) {
        spObject->m_uFlags &= ~0x800ull;
        TraverseScenegraphGeometries(spObject, [](BSGeometry*) -> BSVisitControl { return BSVC_CONTINUE; });
    }

    if (DAT_1467239c8.alloc.data) {
        NiPointer<NiAVObject>* pItem = static_cast<NiPointer<NiAVObject>*>(DAT_1467239c8.alloc.data);
        uint32_t uiCount = DAT_1467239c8.base.size;
        if (uiCount) {
            for (size_t i = uiCount; i; --i) {
                pItem->~NiPointer<NiAVObject>();
                ++pItem;
            }
        }
        DAT_1467239c8.alloc.Deallocate();
        DAT_1467239c8.base.size = 0;
    }

    DAT_1467232f8->m_kWorldTranslate = DAT_1467232e0;
    BSThreadStagesManager::SetThreadStage(DAT_14672326c);
    DAT_1467231b0->kEyePosition = DAT_146723238->pEyeObject->m_kLocalTranslate;
    BSShaderManager::SetRenderMode(0);
}
}   // namespace f4m_142850100
