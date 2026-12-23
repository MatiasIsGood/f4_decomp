// src/f4staging/f4blk_141e10000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "Setting.h"

// @f4 0x141e1c030
namespace f4m_141e1c030 {
// src: PC_PDB_2019 0x141e1c030
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned int m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

class bhkCharacterPointCollector {
public:
    enum bhkCollisionObjectState {
        COLLISION_OBJECT_NEW, COLLISION_OBJECT_REMOVED, COLLISION_OBJECT_UNTOUCHED
    };

    struct CollisionData {
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiRefObject* spColObj;

        ~CollisionData() {
            if (spColObj)
                spColObj->DecRefCount();
        }
    };
};

typedef bhkCharacterPointCollector::CollisionData CollisionData;
static_assert(sizeof(CollisionData) == 128, "collision record size");

class BSTAlignedHeapArrayAllocatorBase {
public:
    void* pBuffer;
    unsigned int iAllocSize;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};

template<int Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};

template<class T> class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* item) : pCurrent(item) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }
protected:
    const T* pCurrent;
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct CollisionRemovalPredicate {
    BSContainer::ForEachResult operator()(CollisionData& item, bool& removed) const {
        removed = item.eColState == bhkCharacterPointCollector::COLLISION_OBJECT_REMOVED;
        if (!removed)
            item.eColState = bhkCharacterPointCollector::COLLISION_OBJECT_REMOVED;
        return BSContainer::Continue;
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* buffer() { return static_cast<T*>(pBuffer); }
    Iterator begin() { if (!size) return Iterator(0);
        return Iterator(buffer()); }
    Iterator end() { return Iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned int index, unsigned int count);

    Iterator RemoveAt(Iterator where) {
        unsigned int index = static_cast<unsigned int>(&*where - buffer());
        Remove(index, 1);
        if (!size) return Iterator(0);
        return Iterator(buffer() + index);
    }

    Iterator RemoveFast(Iterator where) {
        unsigned int index = static_cast<unsigned int>(&*where - buffer());
        unsigned int tail = size - index - 1;
        unsigned int moveCount = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(buffer(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        if (!size) return Iterator(0);
        return Iterator(buffer() + index);
    }

    template<class Predicate>
    void ConditionalRemove(const Predicate& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x141e1c030
template<> template<>
void BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConditionalRemove(
    const CollisionRemovalPredicate& aFunctor, bool abRemoveFast)
{
    Iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_141e1c030

// @f4 0x141e1cf30
namespace f4m_141e1cf30 {
// src: PC_PDB_2019 0x141e1cf30

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct hknpCharacterProxyCinfo;
class bhkCharacterProxy;


class hknpCharacterProxy : public hkReferencedObject {
public:
    hknpCharacterProxy(const hknpCharacterProxyCinfo& arInfo);

    unsigned char unknown10[0xd0 - 0x10];
    hkVector4f kVectorD0;                     // 0xd0
    unsigned char unknownE0[0x130 - 0xe0];
};

class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
    hknpBSCharacterProxy(const hknpCharacterProxyCinfo& arInfo) : hknpCharacterProxy(arInfo), pOwner(0)
    {
        kVectorD0.set(0.0f, 0.0f, 1.0f, 0.0f);
        bFlag = false;
    }
    virtual ~hknpBSCharacterProxy();

    bhkCharacterProxy* pOwner;   // 0x130
    bool bFlag;                  // 0x138
};

class NiObject {
public:
    virtual ~NiObject();

    unsigned int uiRefCount;   // 0x08
};

class bhkCharacterProxy : public NiObject {
public:
    void Init(const hknpCharacterProxyCinfo& arInfo);

    hkRefPtr<hkReferencedObject> spProxyNP;   // 0x10
};

void bhkCharacterProxy::Init(const hknpCharacterProxyCinfo& arInfo)
{
    MemoryContextScope Context(0x38);
    hknpBSCharacterProxy* pProxy = new hknpBSCharacterProxy(arInfo);
    pProxy->pOwner = this;
    spProxyNP.setAndDontIncrementRefCount(pProxy);
}
}   // namespace f4m_141e1cf30
