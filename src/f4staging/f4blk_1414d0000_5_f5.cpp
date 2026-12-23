// src/f4staging/f4blk_1414d0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414d50b0
namespace f4m_1414d50b0 {
struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

template <typename T>
class LocalArray : public hkArray<T> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline LocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~LocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
};

namespace hkAlgorithm {
    template <typename T>
    class less {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename Cmp>
    void quickSortRecursive(T* pArr, int lo, int hi, Cmp cmp);

    template <typename T, typename Cmp>
    __forceinline void quickSort(T* pArr, int size, Cmp cmp) {
        if (size > 1) {
            quickSortRecursive(pArr, 0, size - 1, cmp);
        }
    }

    template <typename T>
    __forceinline void quickSort(T* pArr, int size) {
        quickSort(pArr, size, less<T>());
    }
}

template <typename Storage>
struct hkBitFieldStorage {
    Storage m_words;
    int m_numBits;
};

template <typename Storage>
class hkBitFieldBase {
public:
    Storage m_storage;

    void setSizeAndFill(int startBit, int numBits, int fillValue);

    __forceinline void set(int idx) {
        m_storage.m_words[idx >> 5] |= (1u << (idx & 0x1f));
    }
};

template <typename T>
class hkSignal1 {
public:
    void* m_slots;
    void fire(T arg);
};

class hknpActionManager;

class hknpAction : public hkReferencedObject {
public:
    virtual void getBodyIds(const hknpBodyId*& idsOut, int& numIdsOut) const;
    virtual void v5();
    virtual void v6();
    virtual void onAdded(hknpActionManager* mgr);
};

class hknpActionManager {
public:
    hkUint8 m_pad0[0x18];
    hkArray<hkRefPtr<hknpAction> > m_actions;
    hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > m_bodyFlags;
    hkSignal1<hknpAction*> m_actionAddedSignal;

    hkResult addAction(hknpAction* action);
};

hkResult hknpActionManager::addAction(hknpAction* action) {
    int idx = m_actions.indexOf(action);
    if (idx == -1) {
        const hknpBodyId* bodyIds = 0;
        int numBodyIds = 0;
        action->getBodyIds(bodyIds, numBodyIds);

        if (numBodyIds > 0) {
            LocalArray<hknpBodyId> sortedIds(numBodyIds);
            sortedIds.append(bodyIds, numBodyIds);
            hkAlgorithm::quickSort((hkUint32*)sortedIds.begin(), numBodyIds);
            hkUint32 maxId = sortedIds[numBodyIds - 1].m_serialAndIndex;
            if (maxId >= (hkUint32)m_bodyFlags.m_storage.m_numBits) {
                m_bodyFlags.setSizeAndFill(0, (int)maxId + 1, 0);
            }
            for (int i = 0; i < numBodyIds; ++i) {
                m_bodyFlags.set((int)sortedIds[i].m_serialAndIndex);
            }
        }

        m_actions.pushBack(action);
        action->onAdded(this);
        m_actionAddedSignal.fire(action);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1414d50b0
