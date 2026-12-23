// src/f4staging/f4blk_141700000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141709d20
namespace f4m_141709d20 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void virtual01();
    virtual void virtual02();
    virtual void deleteThisReferencedObject() const;

    void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        mutable long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};

class hkbSymbolLinker;
class hkbBehaviorGraphStringData;

class hkbBehaviorGraphData {
public:
    char pad000[0x68];
    hkbBehaviorGraphStringData* m_stringData;  // 68
};

class hkBool {
public:
    hkBool& operator=(bool b)
    {
        m_bool = static_cast<char>(b);
        return *this;
    }
    char m_bool;
};

class hkbBehaviorGraph : public hkReferencedObject {
public:
    char pad010[0xb8];
    hkbBehaviorGraphData* m_data;  // c8
    char pad0d0[0xdb];
    hkBool m_isLinked;  // 1ab
};

template <class TYPE>
class hkRefPtr {
public:
    hkRefPtr(TYPE* e)
    {
        m_pntr = e;
        if (e) {
            e->addReference();
        }
    }
    hkRefPtr(const hkRefPtr& rp)
    {
        m_pntr = rp.m_pntr;
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
    }
    ~hkRefPtr()
    {
        TYPE* p = m_pntr;
        if (p) {
            p->removeReference();
        }
    }
    operator TYPE*() const { return m_pntr; }
    TYPE* operator->() const { return m_pntr; }
    TYPE* val() const { return m_pntr; }

    TYPE* m_pntr;
};

// One behavior graph loaded for a character.
struct LoadedBehavior {
    LoadedBehavior(const LoadedBehavior& rhs);

    hkRefPtr<hkbBehaviorGraph> spBehavior;
};

// The small-buffer block of a BSTSmallArray; bit 31 of the capacity marks the local buffer.
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() const { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;  // 00
    union {
        void* heap;
        char local[BUFFER_SIZE];
    };  // 08
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : item(0) {}
    BSTArrayIterator(T* item) : item(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : item(other.item) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other) {
            item = other.item;
        }
        return *this;
    }
    T& operator*() const { return *item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetItems() const { return static_cast<T*>(this->GetData()); }
    T& operator[](uint32_t index) { return GetItems()[index]; }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }
};

void FUN_141709d20(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker,
                   hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker);

class hkbBehaviorLinkingUtils {
public:
    static void linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorVariables(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorEvents(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorCharacterProperties(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);

private:
    static void linkSubBehavior(hkbBehaviorGraph& rootBehavior, hkbBehaviorGraph& subBehavior, hkbSymbolLinker* attributeLinker,
                                hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker,
                                hkbSymbolLinker* characterPropertyLinker);
    friend void FUN_141709d20(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker,
                              hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker,
                              hkbSymbolLinker* characterPropertyLinker);
};

// Links the root behavior's symbols, then each sub-behavior into the root.
void FUN_141709d20(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker,
                   hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker)
{
    if (!behaviors.empty()) {
        hkRefPtr<hkbBehaviorGraph> spRootBehavior = behaviors[0].spBehavior;
        if (spRootBehavior) {
            spRootBehavior->m_isLinked = true;
            if (spRootBehavior->m_data && spRootBehavior->m_data->m_stringData) {
                hkbBehaviorLinkingUtils::linkBehaviorAttributes(*spRootBehavior, *attributeLinker);
                hkbBehaviorLinkingUtils::linkBehaviorVariables(*spRootBehavior, *variableLinker);
                hkbBehaviorLinkingUtils::linkBehaviorEvents(*spRootBehavior, *eventLinker);
                hkbBehaviorLinkingUtils::linkBehaviorCharacterProperties(*spRootBehavior, *characterPropertyLinker);
            }
            BSTSmallArray<LoadedBehavior, 1>::iterator it;
            it = behaviors.begin();
            BSTSmallArray<LoadedBehavior, 1>::iterator itEnd = behaviors.end();
            for (; it != itEnd; ++it) {
                LoadedBehavior behavior(*it);
                if (behavior.spBehavior) {
                    hkbBehaviorLinkingUtils::linkSubBehavior(*spRootBehavior, *behavior.spBehavior, attributeLinker, variableLinker,
                                                             eventLinker, characterPropertyLinker);
                }
            }
        }
    }
}
}   // namespace f4m_141709d20
