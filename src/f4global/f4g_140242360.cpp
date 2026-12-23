#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "PowerUtils_GridConnection.h"
#include <new>
#include <memory>

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}
namespace BSCRC32 {
    void GenerateCRC(unsigned& hash, unsigned value, unsigned seed);
    void GenerateCRC(unsigned& hash, uint64_t value, unsigned seed);
}

class TESBoundObject : public TESForm {};
class TESObjectACTI {
public:
    static bool IsSwitch(const TESForm*);
};

class BGSKeyword;
extern BGSKeyword* DAT_1458df800;
extern ActorValueInfo* DAT_1458df838;
extern unsigned DAT_1436dbbb8;
extern unsigned int DAT_1458e0a98;
extern BSFixedString DAT_1458e0a90;
extern BSFixedString DAT_1458e0aa0;
extern BSFixedString DAT_1458e0aa8;
namespace OutTrueRef { extern BSFixedString DAT_1458e0aa8; }
extern BSFixedString DAT_1458e0ab0;
namespace OutFalseRef { extern BSFixedString DAT_1458e0ab0; }
extern BSFixedString DAT_1458e0ab8;
extern "C" int __cdecl atexit(void (__cdecl*)(void));
void __cdecl FUN_142b60180();
void __cdecl FUN_142b60170();
void __cdecl FUN_142b60250();
void __cdecl FUN_142b60240();
void __cdecl FUN_142b60260();


// Slot one of the reference's keyword interface takes a keyword and a context.
struct KeywordQueries {
    virtual ~KeywordQueries();
    virtual bool HasKeyword(const BGSKeyword*, const void*) const;
};

// Expose the reference's protected graph notification without adding fields.
struct GraphEvents : TESObjectREFR {
    using IAnimationGraphManagerHolder::NotifyAnimationGraphImpl;
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned reserve = 0) {
        if (reserve)
            this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), reserve, sizeof(T));
    }
    const T* begin() const {
        T* first = static_cast<T*>(this->data);
        if (!this->size)
            first = 0;
        return first;
    }
    const T* end() const {
        T* last = 0;
        if (this->size)
            last = static_cast<T*>(this->data) + this->size;
        return last;
    }
    unsigned Find(const T& item) const {
        unsigned found = UINT32_MAX;
        unsigned i = 0;
        if (i < this->size) {
            T* cursor = static_cast<T*>(this->data);
            for (; i < this->size && found == UINT32_MAX; ++i, ++cursor) {
                if (*cursor == item)
                    found = i;
            }
        }
        return found;
    }

    void Add(const T& item) {
        unsigned index;
        // Q14: The allocator functor expires before the new element is constructed.
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
            index = this->AddUninitialized(allocator, this->capacity, sizeof(T));
        }
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(item);
    }
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
    void Clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSScrapArray() { Clear(); }
};

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    ScrapHeap* heap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned bytes) const;
};

template<class K, class V, class Entry, class Alloc, unsigned BlockSize, unsigned Flags>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry entries[6];
        Node* children[7];
        unsigned count;
    };
    unsigned size;
    unsigned capacity;
    Node* root;
    Node* freeList;

    BSTBTreePolicy() : size(0), capacity(6), root(0), freeList(0) {
        Node* node = static_cast<Node*>(this->Allocate(BlockSize));
        node->count = 0;
        node->children[0] = 0;
        root = node;
    }
    ~BSTBTreePolicy();
    bool QContainsKeyImpl(const K& key) const;
    bool SetAtImpl(const K& key, const V& value);

    // Q14: The queue and output tests search the tree directly. Input tests call QContainsKeyImpl.
    bool Contains(const K& key) const {
        const Node* node = root;
        while (node) {
            unsigned left = 0;
            unsigned right = node->count;
            if (right) {
                do {
                    unsigned mid = (left + right) >> 1;
                    if (key <= node->entries[mid].key)
                        right = mid;
                    else
                        left = mid + 1;
                } while (left < right);
                if (right < node->count && node->entries[right].key == key)
                    return true;
            }
            node = node->children[right];
        }
        return false;
    }
};

template<class T>
class BSTScrapSet {
public:
    struct Entry { T key; };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Tree;
    Tree tree;
    bool Insert(const T& key) { return tree.SetAtImpl(key, key); }
};

template<class K, class V>
struct ScatterEntry {
    K key;
    V value;
    ScatterEntry* next;
};
template<class Entry>
struct ScatterStorage {
    unsigned hashState;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    struct Iterator {
        Entry* current;
        Entry* limit;
        Iterator(Entry* entries, unsigned count) : current(0), limit(0) {
            if (entries) {
                current = entries;
                limit = entries + count;
                while (!Done())
                    ++current;
            }
        }
        bool Done() const { return current >= limit || current->next; }
        void operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
        }
        explicit Iterator(Entry* entry) : current(entry), limit(entry) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        Entry* operator->() const { return current; }
    };
    unsigned Size() const { return capacity - freeCount; }
    Iterator begin() const { return Iterator(entries, capacity); }
    Iterator end() const {
        Entry* last;
        if (entries)
            last = entries + capacity;
        else
            last = 0;
        return Iterator(last);
    }

    template<class Key>
    Entry* Find(const Key& key, unsigned hash) const {
        Entry* result = 0;
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
    template<class Key, class Value>
    bool GetAt(const Key& key, unsigned hash, Value& value) const {
        Entry* entry = Find(key, hash);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }
};

template<class A, class B> struct GateInputPair { A ref; B state; };
template<class A, class B, class C>
struct BSTTuple3 : GateInputPair<A, B> { C visits; };
typedef BSTTuple3<TESObjectREFR*, float, unsigned> GateInput;
typedef BSTArray<GateInput, BSTArrayHeapAllocator> GateInputs;
typedef ScatterEntry<TESObjectREFR*, GateInputs*> GateEntry;
extern GateEntry DAT_1436dc3a8;
typedef BSTScrapSet<TESObjectREFR*> RefSet;
typedef BSScrapArray<TESObjectREFR*> RefQueue;

template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned operator()(K key) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};
template<class T> struct BSTScatterTableDefaultHashPolicy<T*> {
    unsigned operator()(T* key) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};
template<class K, class V, template<class, class> class Storage> struct BSTScatterTableEntry;
template<class Entry> struct BSTScatterTableHeapAllocator;
template<class K, class V, template<class, class> class Storage, class Hash, class Alloc, unsigned Initial>
struct BSTScatterTableTraits;
typedef BSTScatterTableTraits<TESObjectREFR*, GateInputs*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESObjectREFR*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR*, GateInputs*, BSTScatterTableDefaultKVStorage> >,
    8> GateTraits;

template<class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(TESObjectREFR* const&, GateInputs* const&);
};
template<class Traits> class BSTScatterTableBase : public ScatterStorage<GateEntry> {
protected:
    ~BSTScatterTableBase();
};
struct LogicGateMap {
    struct Table : BSTScatterTableBase<GateTraits> {};
    BSTScatterTableDefaultHashPolicy<TESObjectREFR*> policy;
    Table table;

    void Clear() {
        if (table.entries) {
            GateEntry* entry = table.entries;
            for (unsigned remaining = table.capacity; remaining--; ++entry) {
                if (entry->next) {
                    BSTScatterTableKernel<GateTraits>::NoOpFunctor(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            GateEntry* entries = table.entries;
            MemoryManager::Instance().Deallocate(entries, false);
            table.entries = 0;
            table.capacity = 0;
        } else {
            table.capacity = 0;
        }
        table.freeCount = 0;
        table.lastFree = 0;
    }

    LogicGateMap() {
        table.capacity = 0;
        table.freeCount = 0;
        table.lastFree = 0;
        table.entries = 0;
        table.sentinel = &DAT_1436dc3a8;
    }
};

namespace PowerUtils {

    struct ConnectionEntry {
        GridConnection connection;
        ConnectionEntry* next;
    };
    struct Connections {
        BSTScatterTableDefaultHashPolicy<GridConnection> policy;
        ScatterStorage<ConnectionEntry> table;
    };
    typedef ScatterEntry<unsigned, Connections*> AdjacencyEntry;
    struct GridMap {
        BSTScatterTableDefaultHashPolicy<unsigned> policy;
        ScatterStorage<AdjacencyEntry> table;
    };
    struct GridSaveLoadData;
    class PowerGrid {
        GridMap AdjacencyMap;
        BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
        unsigned LoadElement;
        BSTArray<unsigned, BSTArrayHeapAllocator> CurrentlyPoweredA;
        float fCapacity;
        float fLoad;

    public:
        float GetConditionalCapacity(const TESObjectREFR&);
        bool GatherPowered(RefSet&, const TESObjectREFR*, bool);
    };
    bool ItemInterruptsPower(TESObjectREFR&);
}

struct RadiatorTest {
    PowerUtils::PowerGrid* grid;
};
bool FUN_140202360(const RadiatorTest*, TESObjectREFR*);
bool FUN_140201210(const TESObjectREFR&);
enum LOGIC_OPERATION_VALUE : int { NoOperation = 0 };
unsigned FUN_1401fc230(LOGIC_OPERATION_VALUE operation, unsigned inputs, unsigned active);

struct InterruptTest {
    const TESObjectREFR*& overrideRef;
    bool& overrideState;
    RadiatorTest& radiator;

    bool operator()(TESObjectREFR* ref) const {
        bool interrupted = overrideRef && overrideRef->GetFormID() == ref->GetFormID()
            ? overrideState : PowerUtils::ItemInterruptsPower(*ref);
        if (!interrupted)
            interrupted = FUN_140202360(&radiator, ref);
        return interrupted;
    }
};

// Q14: Model the type-erased adjacency visitor and its heap-owned four-reference capture.
// The final virtual call releases either a heap target or the inline target.
struct NodeVisitor;
struct NodeFunction;
struct NodeVisitorOps {
    void* copy;
    void* move;
    void* invoke;
    void* type;
    void (*destroy)(NodeVisitor*, bool);
};
extern const NodeVisitorOps DAT_142c66788;
struct GatherNodes {
    InterruptTest& interrupts;
    RefQueue& queue;
    RefSet& processed;
    LogicGateMap& gates;
};
struct NodeVisitorBase {
    const NodeVisitorOps* ops;
    NodeVisitorBase() {
        const NodeVisitorOps** ap[1] = { &ops };
        *ap[0] = &DAT_142c66788;
    }
};
struct NodeVisitor : NodeVisitorBase {
    GatherNodes gather;
    std::allocator<NodeFunction> allocator;

    explicit NodeVisitor(const GatherNodes& nodes) : gather(nodes) {}
};
struct NodeFunction {
    void* inlineStorage[3];
    NodeVisitor* target;

    explicit NodeFunction(const GatherNodes& gather) {
        void* storage = MemoryManager::Instance().Allocate(sizeof(NodeVisitor), 0, false);
        if (!storage)
            std::_Xbad_alloc();
        target = new (storage) NodeVisitor(gather);
    }

    ~NodeFunction() {
        if (target)
            target->ops->destroy(target, target != static_cast<void*>(inlineStorage));
    }
};
struct VisitNode {
    NodeFunction* function;
};
void FUN_140224e50(ScatterStorage<PowerUtils::AdjacencyEntry>*, VisitNode*);

struct VisitPowerLink {
    TESObjectREFR*& ref;
    unsigned& result;
    RefQueue& queue;
    RefSet& processed;
};
void FUN_1402278c0(ExtraDataList*, VisitPowerLink*);
__forceinline void CallForEachPowerLink(TESObjectREFR* pRef, VisitPowerLink& v) {
    FUN_1402278c0(pRef->spExtraList.pPtr, &v);
}
__forceinline TESForm* GetObjRef(TESObjectREFR* pRef) {
    return pRef->data.pObjectReference;
}

class lambda_5067e6c8fd51c7001eb0ce0bf29ff504 {
public:
    TESObjectREFR*& ref;
    RefSet& processed;
    RefQueue& queue;
    int64_t operator()(const PowerUtils::GridConnection*);
};
struct GateInputEntry;
class lambda_752d96296264bc5b6a9f808d6546998f {
public:
    RefSet& processed;
    InterruptTest& interrupts;
    RefQueue& queue;
    bool& repeat;
    BSContainer::ForEachResult operator()(TESObjectREFR*, BSTArray<GateInputEntry, BSTArrayHeapAllocator>*) const;
};

// src: PC_PDB_2019 0x140242360
bool PowerUtils::PowerGrid::GatherPowered(RefSet& arPoweredItemSet,
    const TESObjectREFR* apOverrideRef, bool aOverrideState)
{
    // Q14: Look up each actor value before dispatching through the reference.
    auto gateOperation = [](TESObjectREFR* ref) -> LOGIC_OPERATION_VALUE {
        if (ref) {
            const ActorValueInfo& op = *ActorValue::QInstance().pLOGIC_OPERATION;
            return static_cast<LOGIC_OPERATION_VALUE>(static_cast<int>(ref->GetActorValue(op)));
        }
        return NoOperation;
    };

    auto logicOutput = [](TESObjectREFR* const& ref) -> float {
        const ActorValueInfo& info = *ActorValue::QInstance().pLOGIC_OUTPUT;
        return ref->GetActorValue(info);
    };

    RadiatorTest isUnconnectedRadiator = { this };
    InterruptTest interruptsPowerFn = { apOverrideRef, aOverrideState, isUnconnectedRadiator };

    // The first visit seeds the queue and records the input list for each gate.
    RefQueue nodeQueue(10);
    LogicGateMap logicGatesA;
    RefSet processedNodeSet;

    {
        GatherNodes gather = { interruptsPowerFn, nodeQueue, processedNodeSet, logicGatesA };
        NodeFunction visitor(gather);
        VisitNode visit = { &visitor };
        FUN_140224e50(&AdjacencyMap.table, &visit);
    }

    float capacity;
    if (apOverrideRef) {
        const TESObjectREFR& overrideRef = *apOverrideRef;
        const ActorValueInfo& generated = *ActorValue::QInstance().pPOWER_GENERATED;
        capacity = overrideRef.GetBaseActorValue(generated) > 0.0f && !aOverrideState
            ? GetConditionalCapacity(*apOverrideRef) : fCapacity;
    } else {
        capacity = fCapacity;
    }
    float load = 0.0f;
    bool repeatPass = false;
    if (capacity > 0.0f) {
        do {
            RefQueue visitedUnprocessedGateInputsA;
            for (unsigned i = 0; i < nodeQueue.size; ++i) {
                TESObjectREFR* prefr = nodeQueue[i];
                if (!prefr || processedNodeSet.tree.Contains(prefr))
                    continue;

                LOGIC_OPERATION_VALUE operation = gateOperation(prefr);
                if (operation != NoOperation && logicGatesA.table.Size() > 0) {
                    unsigned hash = logicGatesA.policy(prefr);
                    GateInputs* pinputsA;
                    logicGatesA.table.GetAt(prefr, hash, pinputsA);
                    float output = logicOutput(prefr);
                    if (pinputsA && pinputsA->size && output < 0.0f) {
                        unsigned inputCount = pinputsA->size;
                        unsigned active = 0;
                        unsigned resolved = 0;
                        unsigned interrupted = 0;
                        unsigned unpoweredGates = 0;
                        unsigned gates = 0;
                        GateInput* input = static_cast<GateInput*>(pinputsA->data);
                        GateInput* end = input + inputCount;
                        for (; input != end; ++input) {
                            // Negative states still need their source evaluated.
                            if (input->state >= 0.0f) {
                                ++resolved;
                                float value = logicOutput(input->ref);
                                if (gateOperation(input->ref) != NoOperation && value >= 0.0f) {
                                    ++gates;
                                    active += value > 0.0f;
                                    if (!arPoweredItemSet.tree.QContainsKeyImpl(input->ref))
                                        ++unpoweredGates;
                                } else if (input->state > 0.0f || (arPoweredItemSet.tree.QContainsKeyImpl(input->ref)
                                           && !interruptsPowerFn(input->ref))) {
                                    ++active;
                                }
                            } else if (processedNodeSet.tree.QContainsKeyImpl(input->ref)) {
                                bool on = false;
                                if (gateOperation(input->ref) != NoOperation) {
                                    ++gates;
                                    float value = logicOutput(input->ref);
                                    if (value >= 0.0f) {
                                        on = value > 0.0f;
                                        if (!arPoweredItemSet.tree.QContainsKeyImpl(input->ref))
                                            ++unpoweredGates;
                                        ++resolved;
                                    }
                                } else {
                                    bool blocked = interruptsPowerFn(input->ref);
                                    bool isSwitch = TESObjectACTI::IsSwitch(GetObjRef(input->ref));
                                    bool powered = arPoweredItemSet.tree.QContainsKeyImpl(input->ref)
                                        || FUN_140201210(*input->ref);
                                    if (powered && !blocked) {
                                        on = true;
                                    } else if (blocked || isSwitch) {
                                        ++interrupted;
                                    }
                                    ++resolved;
                                }
                                active += on ? 1 : 0;
                                input->state = on ? 1.0f : 0.0f;
                            } else {
                                bool isGate = gateOperation(input->ref) != NoOperation;
                                bool hasInputs = false;
                                if (isGate) {
                                    unsigned inputHash = logicGatesA.policy(input->ref);
                                    GateInputs* source = 0;
                                    hasInputs = logicGatesA.table.GetAt(input->ref, inputHash, source) && source->size;
                                }
                                if ((!isGate || hasInputs) && input->visits < DAT_1436dbbb8) {
                                    if (((FUN_140201210(*input->ref) || arPoweredItemSet.tree.QContainsKeyImpl(input->ref))
                                        && !ItemInterruptsPower(*input->ref)) || isGate) {
                                        visitedUnprocessedGateInputsA.Add(input->ref);
                                    }
                                    ++input->visits;
                                } else {
                                    input->state = 0.0f;
                                    if (gates & 1) {
                                        if (aOverrideState) processedNodeSet.Insert(input->ref);
                                        else processedNodeSet.Insert(input->ref);
                                    } else {
                                        if (aOverrideState) processedNodeSet.Insert(input->ref);
                                        else processedNodeSet.Insert(input->ref);
                                    }
                                    ++resolved;
                                }
                            }
                        }

                        if (inputCount == resolved) {
                        if (!arPoweredItemSet.tree.Contains(prefr)
                            && (active || (gates && (!unpoweredGates || unpoweredGates != gates))))
                            arPoweredItemSet.Insert(prefr);
                        if (gates && unpoweredGates && active >= unpoweredGates)
                            active -= unpoweredGates;

                        unsigned logicResult = FUN_1401fc230(operation, inputCount, active);
                        // Unpowered gates cannot supply a true output on their own.
                        if (unpoweredGates == inputCount || (!active && unpoweredGates == gates))
                            logicResult = 0;
                        const ActorValueInfo& nodeResultInfo = *ActorValue::QInstance().pLOGIC_OUTPUT;
                        prefr->SetActorValue(nodeResultInfo, static_cast<float>(logicResult));

                        if (!(DAT_1458e0a98 & 1)) {
                            DAT_1458e0a98 |= 1;
                            new (&DAT_1458e0a90) BSFixedString("InputIsTrue");
                            atexit(FUN_142b60180);
                        }
                        if (!(DAT_1458e0a98 & 2)) {
                            DAT_1458e0a98 |= 2;
                            new (&DAT_1458e0aa0) BSFixedString("InputIsFalse");
                            atexit(FUN_142b60170);
                        }
                        if (!(DAT_1458e0a98 & 4)) {
                            DAT_1458e0a98 |= 4;
                            new (&DAT_1458e0aa8) BSFixedString("OutputIsTrue");
                            atexit(FUN_142b60250);
                        }
                        if (!(DAT_1458e0a98 & 8)) {
                            DAT_1458e0a98 |= 8;
                            new (&DAT_1458e0ab0) BSFixedString("OutputIsFalse");
                            atexit(FUN_142b60240);
                        }
                        if (!(DAT_1458e0a98 & 0x10)) {
                            DAT_1458e0a98 |= 0x10;
                            new (&DAT_1458e0ab8) BSFixedString("Error");
                            atexit(FUN_142b60260);
                        }
                        static_cast<GraphEvents*>(prefr)->NotifyAnimationGraphImpl(active ? DAT_1458e0a90 : DAT_1458e0aa0);
                        const BSFixedString* pOut = &OutTrueRef::DAT_1458e0aa8;
                        if (!logicResult) pOut = &OutFalseRef::DAT_1458e0ab0;
                        static_cast<GraphEvents*>(prefr)->NotifyAnimationGraphImpl(*pOut);
                        if (interrupted < inputCount && (!unpoweredGates || unpoweredGates != inputCount)) {
                            VisitPowerLink visit = { prefr, logicResult, nodeQueue, processedNodeSet };
                            TESObjectREFR* __restrict pR = prefr;
                            FUN_1402278c0(pR->spExtraList.pPtr, &visit);
                        }
                        processedNodeSet.Insert(prefr);
                        }
                    } else {
                        arPoweredItemSet.Insert(prefr);
                        processedNodeSet.Insert(prefr);
                    }
                } else {
                    TESObjectREFR& ref = *prefr;
                    // Q14: a member call on the keyword interface base adjusts the pointer without a null test;
                    // the shared header does not declare that member, so the base is reached at its offset (0x50).
                    if (reinterpret_cast<const KeywordQueries*>(reinterpret_cast<const char*>(&ref) + 0x50)->HasKeyword(DAT_1458df800, 0)
                        || (DAT_1458df838 && ref.GetActorValue(*DAT_1458df838) != 0.0f)) {
                        const ActorValueInfo& powerRequired = *ActorValue::QInstance().pPOWER_REQUIRED;
                        load += prefr->GetBaseActorValue(powerRequired);
                    }
                    if (load <= capacity && !FUN_140202360(&isUnconnectedRadiator, prefr))
                        arPoweredItemSet.Insert(prefr);
                    if (!interruptsPowerFn(prefr)) {
                        unsigned id = prefr->GetFormID();
                        unsigned hash = AdjacencyMap.policy(id);
                        Connections* connections = 0;
                        if (AdjacencyMap.table.GetAt(id, hash, connections) && connections) {
                            lambda_5067e6c8fd51c7001eb0ce0bf29ff504 visit = { prefr, processedNodeSet, nodeQueue };
                            ScatterStorage<ConnectionEntry>& links = connections->table;
                            auto entry = links.begin();
                            auto end = links.end();
                            int result = BSContainer::Continue;
                            while (entry != end && result == BSContainer::Continue) {
                                result = static_cast<int>(visit(&entry->connection));
                                ++entry;
                            }
                        }
                    }
                    processedNodeSet.Insert(prefr);
                }
            }

            // Defer new input nodes to the next traversal.
            repeatPass = visitedUnprocessedGateInputsA.size != 0;
            struct ArrIt { TESObjectREFR* const* p; };
            ArrIt it = { visitedUnprocessedGateInputsA.begin() };
            TESObjectREFR* const* pEnd = visitedUnprocessedGateInputsA.end();
            for (; it.p != pEnd; ++it.p) {
                TESObjectREFR* ref = *it.p;
                if (processedNodeSet.tree.Contains(ref))
                    continue;
                if (nodeQueue.Find(ref) == UINT32_MAX)
                    nodeQueue.Add(ref);
            }
            visitedUnprocessedGateInputsA.Clear();

            if (!repeatPass && logicGatesA.table.Size() > 0) {
                lambda_752d96296264bc5b6a9f808d6546998f visit = {
                    processedNodeSet, interruptsPowerFn, nodeQueue, repeatPass
                };
                auto entry = logicGatesA.table.begin();
                GateEntry* pEndEntries;
                if (logicGatesA.table.freeCount & 1) pEndEntries = logicGatesA.table.entries;
                else pEndEntries = logicGatesA.table.entries;
                GateEntry* pEndLast;
                if (pEndEntries)
                    pEndLast = pEndEntries + logicGatesA.table.capacity;
                else
                    pEndLast = 0;
                ScatterStorage<GateEntry>::Iterator end(pEndLast);
                BSContainer::ForEachResult result = BSContainer::Continue;
                while (entry != end && result == BSContainer::Continue) {
                    // The visitor names the tuple array element GateInputEntry.
                    typedef BSTArray<GateInputEntry, BSTArrayHeapAllocator> VisitorInputs;
                    result = visit(entry->key, reinterpret_cast<VisitorInputs*>(entry->value));
                    ++entry;
                }
            }
        } while (repeatPass);
    }

    logicGatesA.Clear();
    return arPoweredItemSet.tree.size > 0;
}

