// src/f4staging/f4blk_141ab0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141abb6f0
namespace f4m_141abb6f0 {
class hkClass {
public:
    bool equals(const hkClass* other) const;
};

struct hkDefaultMemoryTracker {
    struct ClassAlloc {
        hkUint64 q[4];
    };
    virtual ~hkDefaultMemoryTracker();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual const hkClass* getClassType() const;

    hkUint8 m_pad[0x98];
    hkMapBase<hkUlong, ClassAlloc*> m_classMap;
};

class hkMemorySnapshot {
public:
    hkUint8 m_pad[0x60];
    void setAllocator(hkMemoryAllocator* a);
    void sort();
};

class hkMemorySystem {
public:
    static hkMemorySystem& getInstance();
    virtual ~hkMemorySystem();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void printStatistics(hkOstream& out);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual hkResult getMemorySnapshot(hkMemorySnapshot& snapshot);
};

struct hkArrayStreamWriter : public hkStreamWriter {
    hkArrayBase<char>* m_arr;
    hkMemoryAllocator* m_alloc;
    int m_offset;
    int m_ownerShip;

    inline hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator* alloc, int ownerShip)
        : m_arr(arr), m_alloc(alloc), m_offset(arr->getSize()), m_ownerShip(ownerShip) {
        m_arr->_reserve(*m_alloc, m_arr->getSize() + 1);
        (*m_arr)[m_arr->getSize()] = 0;
    }
    virtual ~hkArrayStreamWriter() {
        if (m_ownerShip == 0) {
            hkArrayBase<char>* a = m_arr;
            if (a) {
                hkMemoryRouter::getInstance().heap().blockFree(a, sizeof(hkArrayBase<char>));
            }
        }
    }
    virtual int write(const void*, int) { return 0; }
    virtual hkBool isOk() const { return true; }
};

namespace hkAlgorithm {
    template <typename T, typename Cmp>
    void quickSortRecursive(T* a, int lo, int hi, Cmp cmp);
}

extern "C" hkDefaultMemoryTracker* DAT_145b0d110;
extern "C" hkClass DAT_145b0d140;
extern "C" unsigned int DAT_141abbe50(const hkDefaultMemoryTracker::ClassAlloc& a, const hkDefaultMemoryTracker::ClassAlloc& b);

struct TrackerSnapshot {
    hkMemoryAllocator* m_alloc;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocs;
    hkMemorySnapshot m_snapshot;
    hkArrayBase<char> m_memStats;

    hkResult FUN_141abb6f0(hkMemorySystem* memSys, hkDefaultMemoryTracker* tracker);
};

hkResult TrackerSnapshot::FUN_141abb6f0(hkMemorySystem* memSys, hkDefaultMemoryTracker* tracker) {
    m_classAllocs._clearAndDeallocate(*m_alloc);

    if (!tracker) {
        tracker = DAT_145b0d110;
        if (!tracker || !DAT_145b0d140.equals(tracker->getClassType())) {
            return HK_FAILURE;
        }
    }

    if (!memSys) {
        memSys = &hkMemorySystem::getInstance();
    }

    m_snapshot.setAllocator(m_alloc);
    memSys->getMemorySnapshot(m_snapshot);
    m_snapshot.sort();

    {
        hkArrayStreamWriter sw(&m_memStats, m_alloc, 1);
        hkOstream os(&sw);
        memSys->printStatistics(os);
    }

    m_classAllocs._reserve(*m_alloc, tracker->m_classMap.getSize());
    m_classAllocs.clear();

    const hkMapBase<hkUlong, hkDefaultMemoryTracker::ClassAlloc*>& classMap = tracker->m_classMap;
    for (hkMapBase<hkUlong, hkDefaultMemoryTracker::ClassAlloc*>::Iterator it = classMap.getIterator();
         classMap.isValid(it);
         it = classMap.getNext(it)) {
        hkDefaultMemoryTracker::ClassAlloc* ca = classMap.getValue(it);
        m_classAllocs._expandOne(*m_alloc) = *ca;
    }

    if (m_classAllocs.getSize() > 1) {
        hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, unsigned int (*)(const hkDefaultMemoryTracker::ClassAlloc&, const hkDefaultMemoryTracker::ClassAlloc&)>(
            m_classAllocs.begin(), 0, m_classAllocs.getSize() - 1, DAT_141abbe50);
    }

    return HK_SUCCESS;
}
}   // namespace f4m_141abb6f0
