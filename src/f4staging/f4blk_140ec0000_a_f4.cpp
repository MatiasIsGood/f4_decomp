// src/f4staging/f4blk_140ec0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x140eca400
namespace f4m_140eca400 {
struct Sub_140eca400 { uint64_t pad0; void* key; };
struct Elem_140eca400 { Sub_140eca400* sub; uint64_t pad1; };
struct Ctx_140eca400 {
    void* target;
    int operator()(const Elem_140eca400& e, bool& remove) const {
        remove = (e.sub->key == target);
        return 1;
    }
};

struct Array_140eca400 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140eca400* Data() const { return static_cast<Elem_140eca400*>(data); }

    struct Iter {
        Elem_140eca400* ptr;
        Iter(Elem_140eca400* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_140eca400& ctx, bool fastRemove);
};

// Iterates array entries and removes elements whose nested object matches the context key.
// src: PC_PDB_2019 0x140eca400
void Array_140eca400::ForEachRemovable(Ctx_140eca400& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_140eca400));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140eca400));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_140eca400

// @f4 0x140eca550
namespace f4m_140eca550 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    uint32_t QHandleIndex() const {
        return static_cast<uint32_t>(m_uiRefCount) >> 11;
    }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsFollowing(Actor* apTarget);
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry {
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// @f4-second-body 0x140023870
template <>
inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const BSPointerHandle<Actor>& arHandle,
    NiPointer<Actor>& arSmartPointer)
{
    uint32_t uiHandle = arHandle.m_handle.m_handle;
    if (uiHandle) {
        uint32_t uiIndex = uiHandle & 0x1fffff;
        uint32_t uiAge = uiHandle & 0x3e00000;
        BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<Actor*>(static_cast<TESObjectREFR*>(entry.m_pObject));
        if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
            arSmartPointer->QHandleIndex() != uiIndex) {
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

class ExtraFollower {
public:
    struct FollowerInfo {
        BSPointerHandle<Actor> hFollower;
        float fFollowDistance;
    };
};

struct FollowerCheckFunctor {
    Actor* pTarget;
    uint32_t* pCount;

    bool operator()(const ExtraFollower::FollowerInfo& aInfo) const {
        bool bRemove = false;
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aInfo.hFollower, spActor);
        if (spActor && spActor->IsFollowing(pTarget)) {
            ++(*pCount);
        } else {
            bRemove = true;
        }
        return bRemove;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(T* apCurrent = 0) : pCurrent(apCurrent) {}
        ~const_iterator() {}

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        const T& operator*() const { return *pCurrent; }

        T* pCurrent;
    };

    class iterator : public const_iterator {
    public:
        iterator(T* apCurrent = 0) : const_iterator(apCurrent) {}
        ~iterator() {}

        iterator& operator++() {
            ++this->pCurrent;
            return *this;
        }

        T& operator*() const { return *this->pCurrent; }
    };

    T* Data() const {
        return static_cast<T*>(this->data);
    }

    iterator begin() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : Data());
    }

    iterator end() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : Data() + this->size);
    }

    iterator EraseFast(iterator aPos) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pCurrent - Data());
        uint32_t uiCount = 1;
        uint32_t uiRemaining = this->size - uiIndex - 1;
        if (uiRemaining < uiCount) {
            uiCount = uiRemaining;
        }
        MoveItems(this->data, uiIndex, this->size - uiCount, uiCount, sizeof(T));
        if (--this->size == 0) {
            return iterator(0);
        }
        return iterator(Data() + uiIndex);
    }

    iterator Erase(iterator aPos) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pCurrent - Data());
        if (this->size == 1) {
            if (this->data) {
                this->size = 0;
            }
        } else {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        if (this->size == 0) {
            return iterator(0);
        }
        return iterator(Data() + uiIndex);
    }

    // src: PC_PDB_2019 0x140eca550
    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140eca550
template <>
template <>
void BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::ConditionalRemove<FollowerCheckFunctor>(
    const FollowerCheckFunctor& aFunctor,
    bool abRemoveFast)
{
    iterator curr = begin();
    while (this != 0 && curr != end()) {
        if (aFunctor(*curr)) {
            if (abRemoveFast) {
                curr = EraseFast(curr);
            } else {
                curr = Erase(curr);
            }
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_140eca550

// @f4 0x140eca990
namespace f4m_140eca990 {
struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};

struct BGSBehaviorRootData {
    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

extern void FUN_141b41e60(BSFixedString*);

struct PlayerCharacter {
    typedef bool (*VisibilityQuery)(const PlayerCharacter*);
    const VisibilityQuery* virtualTable;

    bool Is3rdPersonVisible() const { return virtualTable[142](this); }
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct BehaviorRootPredicate {
    const PlayerCharacter* player;
    BSContainer::ForEachResult operator()(const BGSBehaviorRootData& root, bool& arbRemove) const {
        arbRemove = root.bFirstPerson != !player->Is3rdPersonVisible();
        return BSContainer::Continue;
    }
};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }
    const T* pCurrent;
};

template<class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* buffer() { return static_cast<T*>(this->QBuffer()); }
    Iterator at(unsigned index) {
        return Iterator(size == 0 ? nullptr : buffer() + index);
    }
    Iterator begin() { return Iterator(size == 0 ? nullptr : buffer()); }
    Iterator end() { return Iterator(size == 0 ? nullptr : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    template<class Predicate> void ConditionalRemove(const Predicate&, bool);
};

// src: PC_PDB_2019 0x140eca990
template<> template<>
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConditionalRemove(
    const BehaviorRootPredicate& aFunctor, bool abRemoveFast)
{
    Iterator current = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && current != end()) {
        bool shouldDelete = false;
        result = aFunctor(*current.pCurrent, shouldDelete);
        if (shouldDelete) {
            if (abRemoveFast) {
                unsigned index = static_cast<unsigned>(current.pCurrent - buffer());
                unsigned remaining = size - index - 1;
                unsigned moveCount = remaining < 1 ? remaining : 1;
                BGSBehaviorRootData& removed = buffer()[index];
                FUN_141b41e60(&removed.BehaviorRootFilename);
                FUN_141b41e60(&removed.IdleManagerRootToUse);
                MoveItems(buffer(), index, size - moveCount, moveCount, sizeof(removed));
                --size;
                current = at(index);
            } else {
                unsigned index = static_cast<unsigned>(current.pCurrent - buffer());
                Remove(index, 1);
                current = at(index);
            }
        } else {
            ++current;
        }
    }
}



}   // namespace f4m_140eca990
