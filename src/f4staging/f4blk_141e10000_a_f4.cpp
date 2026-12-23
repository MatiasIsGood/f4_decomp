// src/f4staging/f4blk_141e10000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x141e1af90
namespace f4m_141e1af90 {
extern const hkSimdFloat32 DAT_143828670;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned bodyID;
        unsigned short materialID;
        unsigned shapeKey, filterInfo;
        unsigned __int64 userData;
    };
    hkVector4f position, normal;
    float fraction;
    BodyInfo queryBody, hitBody;
    unsigned queryType, hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
protected:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
public:
    virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
public:
    virtual ~hknpAllHitsCollector() { reset(); }
    virtual void reset() {
        m_earlyOutThreshold = DAT_143828670;
        m_hits.clear();
    }
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (!count) DeleteThis();
    }
};
template<class T> struct NiPointer {
    T* ptr;
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
};
class BSTAlignedHeapArrayAllocatorBase {
public:
    void* data;
    unsigned int capacity;
};
extern void FUN_141b11720(BSTAlignedHeapArrayAllocatorBase* self);
template<int Alignment> struct BSTAlignedHeapArrayAllocator { class Allocator; };
template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
};
class bhkWorld;
class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    struct CollisionData {
        hknpCollisionResult hit;
        hkVector4f contact;
        NiPointer<NiRefObject> object;
        char result[8];
    };
    unsigned CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator> CollisionA;
    virtual ~bhkCharacterPointCollector();
};

// src: PC_PDB_2019 0x141e1af90
bhkCharacterPointCollector::~bhkCharacterPointCollector()
{
    MemoryContextScope context(0x39);
    auto& collisions = CollisionA;
    CollisionData* items = static_cast<CollisionData*>(collisions.data);
    if (items) {
        const unsigned count = collisions.size;
        if (count) {
            const size_t elementCount = count;
            for (size_t i = 0; i < elementCount; ++i)
                items[i].~CollisionData();
        }
        FUN_141b11720(&collisions);
        collisions.size = 0;
    }
}
}   // namespace f4m_141e1af90
