// src/f4staging/f4blk_140490000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140494260
namespace f4m_140494260 {
typedef uint64_t vfunc_t(...);

class TESWorldSpace;
class TESWorldSpace {
public:
    void ClearCellMap();
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline bool bit_0xe(uint32_t f) { return (f >> 0xe) & 1; }

// src: PC_PDB_2019 0x140494260
void TESWorldSpace::ClearCellMap()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v2;
    int v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x68);
    if (!bit_0xe(*(uint32_t *)(self + 0x10))) {
        if (*(int64_t *)(self + 0x68) != 0) {
            v3 = *(int *)(self + 0x4c);
            if (v3 != 0) {
                v4 = (int64_t *)(*(int64_t *)(self + 0x68) + 0x10);
                do {
                    v3 = v3 + -1;
                    if (*v4 != 0) {
                        v2 = (uint64_t *)v4[-1];
                        if (v2 != (uint64_t *)0x0) {
                            (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
                        }
                        *v4 = 0;
                    }
                    v4 = v4 + 3;
                } while (v3 != 0);
            }
        }
        else {
            *(uint32_t *)(self + 0x4c) = 0;
        }
        *(uint32_t *)(self + 0x50) = *(uint32_t *)(self + 0x4c);
        *(uint32_t *)(self + 0x54) = *(uint32_t *)(self + 0x4c);
    }
    return;
}
}   // namespace f4m_140494260

// @f4 0x140494d50
namespace f4m_140494d50 {
class BSPortalGraph : public NiRefObject {};
class NiNode : public NiRefObject {};
class BSMultiBound : public NiRefObject {};

class BSMultiBoundNode : public NiNode
{
public:
    char pad10[0x140 - 0x10];
    BSMultiBound* pMultiBound;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedExchangeAdd(&uiRefCount, -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESObjectREFR
{
public:
    void FreeMultiBound();

    void DecRefCount() { handleRefObject.DecRefCount(); }

    char pad00[0x20];
    BSHandleRefObject handleRefObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    void Acquire(const NiPointer& other)
    {
        if (other.pObject) {
            pObject = other.pObject;
            pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    void Reset()
    {
        T* object = pObject;
        if (object) {
            pObject = 0;
            object->DecRefCount();
        }
    }

    T* pObject;
};

extern "C" unsigned int DAT_1438cce04;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(DAT_1438cce04) {}
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& map)
        {
            Entry* current = 0;
            Entry* limit = 0;
            if (map.pEntries) {
                limit = map.pEntries + map.uiCapacity;
                current = map.pEntries;
                bool done = false;
                do {
                    if (current < limit && !current->pNext)
                        ++current;
                    else
                        done = true;
                } while (!done);
            }
            pCurrent = current;
            pLimit = limit;
        }
        explicit const_iterator(Entry* end) : pCurrent(end), pLimit(end) {}
        bool operator!=(const const_iterator& other) const { return pCurrent != other.pCurrent; }


        static __forceinline void Advance(Entry*& current, Entry* limit)
        {
            do {
                ++current;
            } while (current < limit && !current->pNext);
        }

        void Get(K& key, V& value) const
        {
            if (pCurrent) {
                key = pCurrent->key;
                value.Acquire(pCurrent->value);
            }
        }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;
    char pad10[0x18];
    Entry* pEntries;
};

typedef BSTHashMap<RefHandle, NiPointer<BSMultiBoundNode> > MultiboundRefMap;

class MultiboundEntryAdvance
{
public:
    __forceinline MultiboundEntryAdvance(MultiboundRefMap::Entry*& current, MultiboundRefMap::Entry* limit)
        : pCurrent(current), pLimit(limit) {}

    __forceinline void operator()() const
    {
        MultiboundRefMap::const_iterator::Advance(pCurrent, pLimit);
    }

private:
    MultiboundRefMap::Entry*& pCurrent;
    MultiboundRefMap::Entry* pLimit;
};

class ShadowSceneNode
{
public:
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;
    virtual void Reserved52() = 0;
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;
    virtual void Reserved55() = 0;
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;
    virtual void Reserved60() = 0;
    virtual void DetachChild(NiNode* child) = 0;

    void SetPortalGraph(BSPortalGraph* graph);

    char pad08[0x238 - 8];
    NiPointer<BSPortalGraph> spPortalGraph;
};

extern "C" ShadowSceneNode* DAT_146721b70;

class TESWorldSpace
{
public:
    void ClearPortalGraph();

    char pad00[0x160];
    NiPointer<BSPortalGraph> spPortalGraph;
    MultiboundRefMap* pMultiboundRefMap;
    void* pRefMultiboundMap;
    NiPointer<NiNode> spMultiboundNode;
    NiPointer<NiNode> spPortalSharedNode;
};

// src: PC_PDB_2019 0x140494d50
void TESWorldSpace::ClearPortalGraph()
{
    if (!spPortalGraph || spPortalGraph->GetRefCount() != 1)
        return;

    ShadowSceneNode* scene = DAT_146721b70;
    if (scene->spPortalGraph == spPortalGraph)
        scene->SetPortalGraph(0);

    spPortalGraph.Reset();
    DAT_146721b70->DetachChild(spMultiboundNode);
    DAT_146721b70->DetachChild(spPortalSharedNode);
    spMultiboundNode.Reset();
    spPortalSharedNode.Reset();

    if (pMultiboundRefMap) {
        auto iter = pMultiboundRefMap->begin();
        const auto limit = iter.pLimit;
        const auto end = pMultiboundRefMap->end();
        while (iter != end) {
            RefHandle href;
            NiPointer<BSMultiBoundNode> spNode;
            iter.Get(href, spNode);
            __forceinline MultiboundEntryAdvance(iter.pCurrent, limit)();

            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
            if (spref && spNode && spNode->pMultiBound->GetRefCount() == 2)
                spref->FreeMultiBound();
        }
    }
}
}   // namespace f4m_140494d50
