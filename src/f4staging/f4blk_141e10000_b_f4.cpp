// src/f4staging/f4blk_141e10000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"

// @f4 0x141e1b920
namespace f4m_141e1b920 {
extern __declspec(thread) int DAT_146a8c9c0;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class AutoMemContext {
public:
    AutoMemContext(int eContext) {
        eOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() {
        DAT_146a8c9c0 = eOldContext;
    }

private:
    int eOldContext;
};

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    uint32_t uiFilter;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : pCurrent(0) {}
    BSTArrayIterator(T* p) : pCurrent(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& rhs) const { return pCurrent != rhs.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

extern void FUN_141e1c940(void* pArray, uint32_t uiIndex, uint32_t uiCount);

template <class T, class Alloc>
class CollisionBSTArray : public Alloc, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(pBuffer));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(pBuffer) + size);
    }

    iterator RemoveAt(iterator it) {
        uint32_t uiIndex = static_cast<uint32_t>(it.pCurrent - static_cast<T*>(pBuffer));
        FUN_141e1c940(this, uiIndex, 1);
        if (size == 0) {
            return iterator();
        }
        return iterator(static_cast<T*>(pBuffer) + uiIndex);
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& func) {
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++it) {
            if (func(*it) == BSContainer::kAbort) {
                return BSContainer::kAbort;
            }
        }
        return BSContainer::kContinue;
    }

    template <class Pred>
    void ConditionalRemove(const Pred& pred) {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(); it != end() && eResult == BSContainer::kContinue; ) {
            bool bRemove = false;
            eResult = pred(*it, bRemove);
            if (bRemove) {
                it = RemoveAt(it);
            } else {
                ++it;
            }
        }
    }
};

struct hknpCollisionResult {
    struct BodyInfo {
        uint32_t m_bodyId;
        uint32_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<size_t> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

class bhkTrapListener {
public:
    virtual ~bhkTrapListener();
    virtual bool contactPointAddedCallback(const hknpCollisionResult& result) = 0;
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& result) = 0;
};

class bhkWorld {
public:
    uint8_t unk00[0x160];
    bhkTrapListener* pTrapListener;

    bhkTrapListener* GetTrapListener() const { return pTrapListener; }
};

class hknpBSWorld {
public:
    uint8_t unk00[0x6d0];
    bhkWorld* pBhkWorld;

    bhkWorld* GetBhkWorld() const { return pBhkWorld; }
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

extern const hknpBSWorld* FUN_141d7f860(bhkNPCollisionObject* pColObj);

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    void reset() {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hits.clear();
    }

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    struct __declspec(align(16)) CollisionData {
        uint32_t eColState;
        uint32_t unk04[3];
        hknpCollisionResult Point;
        bhkNPCollisionObject* spColObj;
        uint64_t unk78;
    };

    struct CollisionHandlerFunc {
        BSContainer::ForEachResult operator()(CollisionData& data) {
            const hknpBSWorld* pWorld = FUN_141d7f860(data.spColObj);
            bhkWorld* pBhkWorld = pWorld ? pWorld->GetBhkWorld() : 0;
            if (pBhkWorld) {
                CFilter filter = data.spColObj->GetCollisionFilterInfo();
                uint32_t uiLayer = filter.uiFilter & 0x7f;
                bool isTrap = (uiLayer == 14 || uiLayer == 16);
                bhkTrapListener* pListener = isTrap ? pBhkWorld->GetTrapListener() : 0;
                if (pListener) {
                    if (data.eColState == 0) {
                        pListener->contactPointAddedCallback(data.Point);
                    } else if (data.eColState == 1) {
                        pListener->contactPointRemovedCallback(data.Point);
                    }
                }
            } else if (pWorld) {
                data.eColState = 1;
            }
            return BSContainer::kContinue;
        }
    };

    void handleCollisions();

private:
    uint32_t CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    CollisionBSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CollisionA;
};

struct CollisionRemovalPredicate {
    BSContainer::ForEachResult operator()(bhkCharacterPointCollector::CollisionData& data, bool& bRemove) const {
        bRemove = (data.eColState == 1);
        if (!bRemove) {
            data.eColState = 1;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x141e1b920
void bhkCharacterPointCollector::handleCollisions() {
    AutoMemContext context(0x39);
    hknpAllHitsCollector::reset();

    CollisionHandlerFunc handler;
    CollisionA.ForEach(handler);

    CollisionRemovalPredicate predicate;
    CollisionA.ConditionalRemove(predicate);
}
}   // namespace f4m_141e1b920
