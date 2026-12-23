// src/f4staging/f4blk_140200000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140203090
namespace f4m_140203090 {
class DispatchInterface140203090_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_140203090(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = static_cast<uint32_t>(arg2);
    localState1.value2 = arg3;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (!(value4 != 0)) {
        std::_Xbad_function_call();
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140203090_28*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_140203090

// @f4 0x1402030e0
namespace f4m_1402030e0 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace PowerUtils {
struct GridConnection;
struct GridAdjacencyMapNode;
}

struct GridConnectionCallback;

struct GridConnectionCallbackVTable {
    GridConnectionCallback* (*copy)(const GridConnectionCallback*, void*);
    GridConnectionCallback* (*move)(GridConnectionCallback*, void*);
    BSContainer::ForEachResult (*invoke)(GridConnectionCallback*, const PowerUtils::GridConnection&);
    const std::type_info& (*targetType)(const GridConnectionCallback*);
    void (*destroy)(GridConnectionCallback*, bool);
};

struct GridConnectionCapture {
    PowerUtils::GridAdjacencyMapNode& node;
    void* context;

    GridConnectionCapture(PowerUtils::GridAdjacencyMapNode& node, void* context) : node(node), context(context) {}
};

struct GridConnectionCallback {
    const GridConnectionCallbackVTable* operations;
    GridConnectionCapture capture;

    GridConnectionCallback(const GridConnectionCallbackVTable& table, const GridConnectionCapture& capture)
        : operations(&table), capture(capture.node, capture.context)
    {
    }
};

struct GridCallbackStorage {
    std::aligned_storage<sizeof(GridConnectionCallback), __alignof(GridConnectionCallback)>::type buffer;
    GridConnectionCallback* callback;
};

struct GridSetConstVisitor {
    const GridCallbackStorage& callback;
};

struct GridSetShimFunctor {
    const GridSetConstVisitor& visitor;
};

class GridScatterTable {
public:
    void ForEachImpl(const GridSetShimFunctor& visitor) const;
};

namespace PowerUtils {
struct GridConnections {
    uintptr_t header;
    GridScatterTable table;
};

struct GridAdjacencyMapNode {
    uintptr_t key;
    GridConnections* connections;
};
}

extern char DAT_1438cc980; // src: PC_PDB_2019 cbuffer
extern unsigned DAT_1438cce00; // src: PC_PDB_2019 uiinitFence
extern const GridConnectionCallbackVTable DAT_142c66948;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

struct GridAdjacencyVisitor {
    void* context;

    BSContainer::ForEachResult FUN_1402030e0(PowerUtils::GridAdjacencyMapNode& arNode) const;
};

// src: PC_PDB_2019 0x1402030e0
BSContainer::ForEachResult GridAdjacencyVisitor::FUN_1402030e0(PowerUtils::GridAdjacencyMapNode& arNode) const
{
    GridConnectionCapture capture(arNode, context);
    void* memory = MemoryManager::GetSingleton().Allocate(32, 0, false);
    if (!memory)
        std::_Xbad_alloc();

    GridConnectionCallback* callback =
        new (memory) GridConnectionCallback(DAT_142c66948, capture);
    GridCallbackStorage storage;
    PowerUtils::GridConnections* connections = arNode.connections;
    storage.callback = callback;
    if (connections) {
        GridSetConstVisitor visitor = {storage};
        GridSetShimFunctor shim = {visitor};
        connections->table.ForEachImpl(shim);
    }

    if (storage.callback)
        storage.callback->operations->destroy(storage.callback, storage.callback != static_cast<void*>(&storage.buffer));

    return BSContainer::kContinue;
}
}   // namespace f4m_1402030e0

// @f4 0x1402031f0
namespace f4m_1402031f0 {
struct Form;
struct Target;
struct Source;

Form* FUN_140152c90(uint32_t formID);
bool FUN_140241670(Target* target, Form* form, Source* source, Form* previous, Form* current, bool flag);

// Visitor state: compares each looked-up form against the current one and records the result.
struct FormVisitor
{
    Form** first;     // 0x00
    Form** second;    // 0x08
    Form** current;   // 0x10
    bool* result;     // 0x18
    Target* target;   // 0x20
    Source* source;   // 0x28
    bool* flag;       // 0x30

    bool FUN_1402031f0(const uint32_t* formID);
};

// Looks up the form and evaluates it unless nothing changed; keeps visiting while the result is false.
bool FormVisitor::FUN_1402031f0(const uint32_t* formID)
{
    Form* form = FUN_140152c90(*formID);
    if (*first != *second || form != *current)
        *result = FUN_140241670(target, form, source, *second, *current, *flag);
    return !*result;
}
}   // namespace f4m_1402031f0

// @f4 0x140203280
namespace f4m_140203280 {
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142c66988[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_140224fd0(void*, void*);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

enum ForEachResult { Stop = 0, Continue = 1, SkipChildren = 2 };

struct GridAdjacencyMapNode
{
    uint32_t uiFormID;
    uint8_t pad4[0x4];
    void* pConnectionSet;
};

struct FuncVt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

struct Capture
{
    uint8_t* pFlag;
    void* state;
    void* arNode;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

struct GridSetShimFunctor
{
    FuncClass** ppfn;
};

struct CheckConsistencyLambda
{
    uint8_t* m0;
    uint64_t m8;

    ForEachResult FUN_140203280(GridAdjacencyMapNode& arNode) const;
};

ForEachResult CheckConsistencyLambda::FUN_140203280(GridAdjacencyMapNode& arNode) const
{
    Capture capture;
    capture.pFlag = m0;
    capture.state = (uint8_t*)this + 8;
    capture.arNode = &arNode;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    FuncImpl* impl = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, 0);
    if ((&impl)[0] == nullptr)
        std::_Xbad_alloc();

    ((void**)impl)[0] = (void*)&DAT_142c66988;
    (&impl->capture.pFlag)[0] = capture.pFlag;
    (&impl->capture.state)[0] = capture.state;
    (&impl->capture.arNode)[0] = capture.arNode;

    FuncClass fn;
    void* connectionSet = arNode.pConnectionSet;
    fn.impl = (FuncVt*)impl;
    if (connectionSet != nullptr)
    {
        FuncClass* pfn = &fn;
        GridSetShimFunctor shim;
        shim.ppfn = &pfn;
        FUN_140224fd0((uint8_t*)connectionSet + 8, &shim);
    }

    if (fn.impl != nullptr)
        fn.impl->destroy((void*)fn.impl != (void*)&fn);

    return *m0 ? Continue : Stop;
}
}   // namespace f4m_140203280

// @f4 0x140203380
namespace f4m_140203380 {
// src: PC_PDB_2019 0x140203380 (parameter type arGridConnection)
struct arGridConnection {
    uint32_t first;   // src: reasoned
    uint32_t second;  // src: reasoned
};

// src: reasoned
struct ConnectionGraph_140203380;

void FUN_14023f150(ConnectionGraph_140203380* graph, uint32_t from, uint32_t to, uint32_t data);

// Captures of the Workshop.cpp lambda (by reference). src: reasoned
struct Lambda_140203380 {
    uint32_t* node;                          // src: reasoned
    ConnectionGraph_140203380** graph;       // src: reasoned

    uint32_t FUN_140203380(const arGridConnection& connection) const;
};

// src: PC_PDB_2019 0x140203380 (<lambda>::operator())
uint32_t Lambda_140203380::FUN_140203380(const arGridConnection& connection) const {
    uint32_t self = *node;
    uint32_t other = connection.first;
    uint32_t data = connection.second;
    ConnectionGraph_140203380* target = *graph;
    if (self != other) {
        FUN_14023f150(target, self, other, data);
        FUN_14023f150(target, other, self, data);
    }
    return 1;
}
}   // namespace f4m_140203380

// @f4 0x1402034a0
namespace f4m_1402034a0 {
struct Object
{
    uint8_t pad0[0x20];
    uint8_t handleRef;
    uint8_t pad21[0x7];
    long refs;
    uint8_t pad2c[0xd4];
    void* extraData;
};

struct RefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long refs;
};

struct Handle
{
    int value;
};

class GridSaveArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct LinkVisitor
{
    Handle* firstEndpoint;
    volatile int* firstType;
    Handle* secondEndpoint;
    volatile int* secondType;
};

struct Scratch
{
    volatile int linkType1;
    volatile int linkType2;
    Handle currentHandle;
    Object* spconnector;
    Object* spinputItem;
    Object* __restrict itemArgument;
    LinkVisitor visitor;
};

struct VisitPowerLink
{
    Object** input;
    GridSaveArray** output;

    int FUN_1402034a0(void* connector, int linkType) const;
};

extern float DAT_142c4b1f0;
extern int DAT_1438cce04;

void* FUN_14000ab60(void*, void*);
void* FUN_14021ebc0(void*, void*, float, int);
void* FUN_140227a60(void*, void*);
unsigned char FUN_1403f4070(void*) throw();
Handle* FUN_140411410(void*, void*);

int VisitPowerLink::FUN_1402034a0(void* connector, int linkType) const
{
    Scratch scratch;
    Handle hendpoint2;
    Handle hendpoint1;

    if (linkType == 1)
    {
        scratch.spconnector = 0;
        FUN_14000ab60(connector, &scratch.spconnector);
        Object* object = scratch.spconnector;
        if (object != 0)
        {
            unsigned char spline = FUN_1403f4070(object);
            Object* releaseConnector = object;
            if (spline != 0)
            {
                int emptyHandle = DAT_1438cce04;
                scratch.linkType1 = 0;
                scratch.linkType2 = 0;
                hendpoint2.value = emptyHandle;
                hendpoint1.value = emptyHandle;
                void* extraData = object->extraData;
                scratch.visitor.firstEndpoint = &hendpoint1;
                scratch.visitor.firstType = &scratch.linkType1;
                scratch.visitor.secondEndpoint = &hendpoint2;
                scratch.visitor.secondType = &scratch.linkType2;
                FUN_140227a60(extraData, &scratch.visitor);

                Handle* current = FUN_140411410(*input, &scratch.currentHandle);
                Handle* first = &hendpoint1;
                Handle* second = &hendpoint2;
                int value = current->value;
                Handle* endpoint = hendpoint1.value == value ? second : first;
                (&scratch.spinputItem)[0] = 0;
                FUN_14000ab60(endpoint, &scratch.spinputItem);

                Object* original = object;
                if (scratch.spinputItem != 0)
                {
                    _InterlockedIncrement(&scratch.spinputItem->refs);
                    GridSaveArray** __restrict array = (&output)[0];
                    Object* item = scratch.spinputItem;
                    float weight = DAT_142c4b1f0;
                    GridSaveArray* saveArray = *array;
                    (&scratch.itemArgument)[0] = item;
                    FUN_14021ebc0(saveArray, &scratch.itemArgument, weight, 0);

                    RefObject* ref = (RefObject*)&item->handleRef;
                    long remaining = _InterlockedDecrement(&ref->refs);
                    if ((remaining & 0x3ff) == 0)
                        ref->DeleteThis();

                    original = scratch.spconnector;
                }
                releaseConnector = original;
            }

            RefObject* ref = (RefObject*)&releaseConnector->handleRef;
            long remaining = _InterlockedDecrement(&ref->refs);
            if ((remaining & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace f4m_1402034a0

// @f4 0x140203630
namespace f4m_140203630 {
// addr: 0x140203630
// src: PC_PDB_2019 0x140203630
// src: public symbol name, PC_PDB_2019 0x140203630

namespace PowerUtils {

struct GridSaveLoadData_140203630 {
    unsigned int first;
    unsigned int second;
    unsigned int third;
};

struct GridConnection_140203630 {
    unsigned int first;
    unsigned int second;
};

} // namespace PowerUtils

namespace BSContainer {
enum ForEachResult_140203630 {
    kStop = 0,
    kContinue = 1
};
}

struct BSTObjectArenaScrapAlloc_140203630 {};

template <class T, class Alloc, int N>
class BSTObjectArena_140203630 {
public:
    struct Page_140203630 {
        T entries[N];
        Page_140203630* next;
    };

    struct iterator_140203630 {
        T* item;
        Page_140203630* page;

        iterator_140203630(T* i, Page_140203630* p) : item(i), page(p) {}
        iterator_140203630(const iterator_140203630& rhs) : item(rhs.item), page(rhs.page) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator_140203630& rhs) const { return item != rhs.item; }
        iterator_140203630& operator++()
        {
            ++item;
            if (item >= page->entries + N) {
                page = page->next;
                if (page) {
                    item = page->entries;
                }
            }
            return *this;
        }
    };

    iterator_140203630 begin()
    {
        return head == tail ? end() : iterator_140203630(firstPage ? head : 0, firstPage);
    }

    iterator_140203630 end()
    {
        return iterator_140203630(Normalize(tail), 0);
    }

    T* Normalize(T* p)
    {
        if (lastPage && p >= lastPage->entries + N) {
            Page_140203630* n = lastPage->next;
            if (n) {
                p = n->entries;
            }
        }
        return p;
    }

    void* allocator;
    Page_140203630* firstPage;
    void* unk10;
    Page_140203630* lastPage;
    void* unk20;
    T* tail;
    T* head;
};

typedef BSTObjectArena_140203630<PowerUtils::GridSaveLoadData_140203630, BSTObjectArenaScrapAlloc_140203630, 32> GridSaveLoadArena_140203630;

// reserve a slot in the arena
void* FUN_14024b500(GridSaveLoadArena_140203630* arena);

struct GridConnectionLambda_140203630 {
    unsigned int* id;
    GridSaveLoadArena_140203630* arena;

    BSContainer::ForEachResult_140203630 FUN_140203630(const PowerUtils::GridConnection_140203630& conn) const;
};

BSContainer::ForEachResult_140203630 GridConnectionLambda_140203630::FUN_140203630(const PowerUtils::GridConnection_140203630& conn) const
{
    unsigned int key = *id;
    unsigned int other = conn.first;
    unsigned int extra = conn.second;
    GridSaveLoadArena_140203630& arena = *this->arena;
    int index = 0;
    const GridSaveLoadArena_140203630::iterator_140203630& first = arena.begin();
    for (GridSaveLoadArena_140203630::iterator_140203630 it = first, e = arena.end(); it != e; ++it) {
        PowerUtils::GridSaveLoadData_140203630& d = *it;
        if ((d.first == key && d.second == other) || (d.first == other && d.second == key)) {
            goto found;
        }
        ++index;
    }
    index = -1;
found:
    if (index == -1) {
        PowerUtils::GridSaveLoadData_140203630* added = static_cast<PowerUtils::GridSaveLoadData_140203630*>(FUN_14024b500(&arena));
        if (added) {
            added->first = key;
            added->second = other;
            added->third = extra;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140203630

// @f4 0x140203760
namespace f4m_140203760 {
// PowerUtils::GridConnection  // src: PDB 1.10.155
struct GridConnection {
    uint32_t uiConnection;   // +0x00 - the powered object
    uint32_t uiConnector;    // +0x04 - how the object is connected
};

// BSTScatterTableEntry<GridConnection, GridConnection, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct GridConnectionEntry {
    uint32_t uiConnection;              // +0x00
    uint32_t uiConnector;               // +0x04
    GridConnectionEntry* pNext;         // +0x08
};

// BSTScatterTableEntry<unsigned int, BSTSet<GridConnection> *, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct GridConnectionMapEntry;

// BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct GridConnectionSet {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionEntry* pTerminator;   // +0x18
    uint8_t pad20[8];
    GridConnectionEntry* pTable;        // +0x28
};

struct GridConnectionMapEntry {
    uint32_t Key;                       // +0x00
    uint32_t pad04;
    GridConnectionSet* Value;           // +0x08
    GridConnectionMapEntry* pNext;      // +0x10
};

// BSTHashMap<unsigned int, BSTSet<GridConnection> *, BSTDefaultScatterTable>  // src: PDB 1.10.155
struct GridAdjacencyMap {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionMapEntry* pTerminator;// +0x18
    uint8_t pad20[8];
    GridConnectionMapEntry* pTable;     // +0x28
};

// PowerUtils::PowerGrid, of which only the adjacency map is read here.  // src: PDB 1.10.155
struct PowerGrid {
    GridAdjacencyMap AdjacencyMap;      // +0x00
};

// Return type of the container functor this lambda is: BSContainer::ForEachResult,
// a four-byte enum.  // src: PDB 1.10.155
typedef unsigned int ForEachResult;

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b107a0(uint32_t* apCRC, uint32_t auiValue, uint32_t auiInitialCRC);
unsigned int* FUN_141b10830(uint32_t* apCRC, unsigned __int64 auiValue, uint32_t auiInitialCRC);

// Chain walk of the adjacency map: the set connected to one powered object.
struct GridAdjacencyMapLookup {
    static bool Find(GridAdjacencyMap* apMap, uint32_t auiHash, const uint32_t& aruiKey,
                     GridConnectionMapEntry*& apOut)
    {
        GridConnectionMapEntry* result = 0;
        GridConnectionMapEntry* entries = apMap->pTable;
        if (entries) {
            GridConnectionMapEntry* entry = &entries[auiHash & (apMap->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == aruiKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != apMap->pTerminator);
            }
        }
        apOut = result;
        return result != 0;
    }
};

// Chain walk of one adjacency set: is this connection listed for the object?
struct GridConnectionSetLookup {
    static unsigned int Contains(GridConnectionSet* apSet, uint32_t auiHash, const GridConnection& arConnection)
    {
        GridConnectionEntry* entries = apSet->pTable;
        if (entries) {
            GridConnectionEntry* entry = &entries[auiHash & (apSet->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->uiConnection == arConnection.uiConnection
                        && entry->uiConnector == arConnection.uiConnector)
                        return 1;
                    entry = entry->pNext;
                } while (entry && entry != apSet->pTerminator);
            }
        }
        return 0;
    }
};

// Closure of the inner lambda of PowerUtils::PowerGrid::CheckConsistency.
struct GridConnectionChecker {
    unsigned char* pFound;              // +0x00
    PowerGrid** ppGrid;                 // +0x08
    uint32_t* pGridID;                  // +0x10

    // src: PC_PDB_2019 0x140203760
    ForEachResult FUN_140203760(const GridConnection* apConnection);
};

// Reports whether the powered object of this grid is joined to the one the connection
// names, and leaves the answer in the captured flag.
ForEachResult GridConnectionChecker::FUN_140203760(const GridConnection* apConnection)
{
    PowerGrid* pGrid = *this->ppGrid;
    uint32_t uiConnHash;
    FUN_141b107a0(&uiConnHash, apConnection->uiConnection, 0);

    GridConnectionMapEntry* pMapEntry = NULL;
    bool hasEntry = GridAdjacencyMapLookup::Find(&pGrid->AdjacencyMap, uiConnHash,
                                                 apConnection->uiConnection, pMapEntry);
    unsigned int connected;
    GridConnectionSet* pSet;
    if ((hasEntry & hasEntry) != 0 && (pSet = pMapEntry->Value) != 0) {
        GridConnection connection;
        connection.uiConnection = *this->pGridID;
        connection.uiConnector = apConnection->uiConnector;
        uint32_t uiPairHash;
        FUN_141b10830(&uiPairHash, *reinterpret_cast<unsigned __int64*>(&connection), 0);
        connected = GridConnectionSetLookup::Contains(pSet, uiPairHash, connection);
    }
    else {
        connected = 0;
    }

    *this->pFound = (unsigned char)connected;
    return *this->pFound != 0;
}
}   // namespace f4m_140203760

// @f4 0x140203b40
namespace f4m_140203b40 {
struct Node {
    uint64_t keys[6];
    Node* children[1];
};

struct Root {
    uint8_t pad0[0x10];
    Node* head;
};

extern "C" void FUN_1402038f0(uint64_t key, uint8_t flag);

struct Tree {
    Root* root;
    uint64_t* last;
    uint32_t Visit(uint64_t key);
};

uint32_t Tree::Visit(uint64_t key)
{
    if (key) {
        Node* node = *(Node**)((uint8_t*)root + 0x10);
        while (node) {
            uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi) {
                uint32_t mid = (hi + lo) >> 1;
                if (!(key > ((uint64_t*)node)[mid])) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            if (hi < count) {
                if (((uint64_t*)node)[hi] == key) {
                    return 1;
                }
            }
            node = *(Node**)((uint8_t*)node + (uint64_t)hi * 8 + 0x30);
        }
        if (key != *last) {
            FUN_1402038f0(key, 1);
        }
    }
    return 1;
}
}   // namespace f4m_140203b40

// @f4 0x140203bf0
namespace f4m_140203bf0 {
struct Resource;

struct ResourceTreeNode
{
    Resource* keys[6];
    ResourceTreeNode* children[7];
    uint32_t count;
};

struct ResourceTree
{
    ResourceTreeNode* firstLeaf;
    ResourceTreeNode* lastLeaf;
    ResourceTreeNode* root;

    bool Contains(Resource* key) const
    {
        for (const ResourceTreeNode* node = root; node;)
        {
            const uint32_t count = node->count;
            uint32_t first = 0;
            uint32_t last = count;

            while (first < last)
            {
                const uint32_t middle = (first + last) / 2;
                if (key <= node->keys[middle])
                    last = middle;
                else
                    first = middle + 1;
            }

            if (last < count && node->keys[last] == key)
                return true;
            node = node->children[last];
        }
        return false;
    }
};

struct ResourceSlot
{
    Resource* resource;
};

struct ReleaseVisitor
{
    ResourceTree* retained;
    const ResourceSlot* exempt;
};

void FUN_1402038f0(Resource* resource, bool deferred);

uint32_t FUN_140203bf0(const ReleaseVisitor* visitor, Resource* resource)
{
    if (resource && !visitor->retained->Contains(resource) && resource != visitor->exempt->resource)
        FUN_1402038f0(resource, false);
    return 1;
}
}   // namespace f4m_140203bf0

// @f4 0x140203c80
namespace f4m_140203c80 {
struct TESForm;
struct BGSKeyword;
struct BGSLocation;
struct BGSLocationRefType;
struct TESObjectREFR;
struct ActorValue;
struct ExtraDataList;

namespace Workshop
{
    struct ExtraData;
}

namespace PowerUtils
{
    void ConnectToRadiator(TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, Workshop::ExtraData& arExtra);
}

struct ActorValue
{
    uint8_t pad0[0x348];
    uint64_t m348;
};

struct TESObjectREFR
{
    uint8_t pad0[0x58];
    void* m58;
    uint8_t pad60[0xa0];
    ExtraDataList* m100;
};

struct ExtraDataList
{
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abIncludeDisabled) const;
};

extern "C" ActorValue* FUN_14006b1f0(void);
extern "C" bool FUN_1401f2e00(const TESObjectREFR& arRef);
extern "C" bool FUN_1401f2f60(TESObjectREFR& arRef);
extern "C" void FUN_1401f6e20(Workshop::ExtraData& arExtra, TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, BGSLocationRefType* apRefType);
extern "C" bool FUN_1401fc140(const TESObjectREFR& arRef);
extern "C" void FUN_140380450(BGSLocation* apLocation, TESObjectREFR* apRef, BGSLocationRefType* apRefType);
extern "C" BGSLocation* FUN_14040eff0(const TESObjectREFR& arRef);
extern "C" BGSLocationRefType* FUN_140480c40(const TESObjectREFR& arRef);
extern "C" void FUN_140481020(TESObjectREFR& arRef, TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword);
extern "C" TESObjectREFR* FUN_14008dc80(const ExtraDataList* apList, BGSKeyword* apKeyword, bool abIncludeDisabled);

extern BGSKeyword* DAT_1458dff40;

// src: PC_PDB_2019 0x140203c80
void PowerUtils::ConnectToRadiator(TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, Workshop::ExtraData& arExtra)
{
    ActorValue* value = FUN_14006b1f0();
    float power = ((float(__cdecl**)(void*, uint64_t))arPowerRadiator.m58)[3](&arPowerRadiator.m58, value->m348);
    if (power > 0.0f && FUN_1401fc140(arReceiver) && !FUN_1401f2f60(arReceiver))
    {
        if (!FUN_1401f2e00(arReceiver))
        {
            TESObjectREFR* linked = FUN_14008dc80(arPowerRadiator.m100, DAT_1458dff40, true);
            if (linked != 0)
            {
                FUN_140481020(arReceiver, linked, DAT_1458dff40);
                BGSLocationRefType* refType = FUN_140480c40(arReceiver);
                if (refType != 0)
                {
                    BGSLocation* location = FUN_14040eff0(*linked);
                    FUN_140380450(location, &arReceiver, refType);
                }
            }
            else
            {
                FUN_140481020(arReceiver, 0, DAT_1458dff40);
            }
        }
        FUN_1401f6e20(arExtra, arPowerRadiator, arReceiver, 0);
    }
}
}   // namespace f4m_140203c80

// @f4 0x140203db0
namespace f4m_140203db0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_140203c80(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_140203db0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140203c80(apThis->u0, auiArg1, apThis->u8);
	return 1;
}
}   // namespace f4m_140203db0

// @f4 0x140203df0
namespace f4m_140203df0 {
struct TESForm
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
};

struct FormCount
{
    uint32_t formId;
    uint32_t count;
};

struct FormCounts
{
    const void* vtable;
    FormCount* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

};

struct FormCollection;

struct MissingFormVisitor
{
    FormCounts* tracked;
    FormCollection* destination;

    uint32_t FUN_140203df0(TESForm* form);
};

void FUN_1400674e0(FormCollection* collection, TESForm** key, TESForm** value);

uint32_t MissingFormVisitor::FUN_140203df0(TESForm* form)
{
    if (form)
    {
        FormCounts* counts = tracked;
        const uint32_t formId = form->formId;
        const uint32_t count = counts->size;
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t found = notFound;
        for (uint32_t index = 0; index < count && found == notFound; ++index)
        {
            const FormCount& entry = counts->entries[index];
            if (entry.formId == formId && entry.count == 0)
            {
                found = index;
            }
        }
        if (found == notFound)
        {
            FUN_1400674e0(destination, &form, &form);
        }
    }
    return 1;
}
}   // namespace f4m_140203df0

// @f4 0x140203e90
namespace f4m_140203e90 {
uint64_t FUN_1401f7440(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t FUN_140203e90(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1401f7440(value2, value1, arg2, 0, 1);
    return 1;
}
}   // namespace f4m_140203e90

// @f4 0x140203ec0
namespace f4m_140203ec0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj40
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

void* FUN_141ac8040(void*);
void* FUN_141ac8680(void*, void*);
void* FUN_141ac9a70(Object*, void*);
void* FUN_141aca5d0(void*, void*, void*, float, int, __int64);

void FUN_140203ec0(Object* apArg1, void* apArg2)
{
    StackObj40 tmp;
    if (apArg1 != 0)
    {
        tmp.m0 = 0xffffffff;
        tmp.m4 = 0x0; (&tmp.m4_hi)[0] = 0x0;
        FUN_141aca5d0((FUN_141ac9a70(apArg1, apArg2)), &tmp, &apArg1->m20, 0.0f, 0x10, 0);
        FUN_141ac8680(&tmp, apArg2);
        FUN_141ac8040(&tmp);
    }
}
}   // namespace f4m_140203ec0

// @f4 0x140203f90
namespace f4m_140203f90 {
class TESForm {
public:
    uint8_t GetFormType() const { return formType; }

    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

class BGSKeyword : public TESForm {};

class TESObjectREFR {
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
};

class ExtraDataList;

extern TESForm* DAT_1458df6b0;

TESObjectREFR* FUN_14008e480(ExtraDataList* extraList, BGSKeyword* keyword, uint32_t index);

inline BGSKeyword* AsKeyword(TESForm* form) {
    return (form && form->GetFormType() == 4) ? static_cast<BGSKeyword*>(form) : 0;
}

class LinkedRefHolder {
public:
    void FUN_140203f90();

    uint8_t unk00[0x100];
    ExtraDataList* extraList;
};

void LinkedRefHolder::FUN_140203f90() {
    BGSKeyword* keyword = AsKeyword(DAT_1458df6b0);
    if (keyword) {
        TESObjectREFR* linked = FUN_14008e480(extraList, keyword, 0);
        if (linked)
            linked->V176();
    }
}
}   // namespace f4m_140203f90

// @f4 0x140203fe0
namespace f4m_140203fe0 {
class BGSKeyword;

class TESForm
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[6];
    uint8_t formType;               // 0x1a
    char pad1b[0xc0 - 0x1b];
};

class BGSKeyword : public TESForm {};

extern TESForm* DAT_1458df6b0;

class TESObjectREFR;

class ExtraDataList
{
public:
    TESObjectREFR* GetLinkedRefChild(BGSKeyword* apKeyword, TESObjectREFR* apParent);
};

class TESObjectREFR : public TESForm
{
public:
    NiPoint3& GetObjectCenter(NiPoint3& aOut) const;
    void SetAngleOnReference(const NiPoint3& akAngle);
    void SetLocationOnReference(const NiPoint3& akLocation);
    void Enable(bool abResetInventory);
    bool IsDisabled() const { return (flags >> 11) & 1; }

    NiPoint3 angle;                 // 0xc0
    char padCC[0x100 - 0xcc];
    ExtraDataList* spExtraList;     // 0x100
};

namespace SoundUtils
{
    void EnableAcousticSpaceForRef(TESObjectREFR& arRef);
}

// src: PC_PDB_2019 0x140203fe0
void SoundUtils::EnableAcousticSpaceForRef(TESObjectREFR& arRef)
{
    BGSKeyword* keyword = DAT_1458df6b0 && DAT_1458df6b0->formType == 4 ? (BGSKeyword*)DAT_1458df6b0 : 0;
    if (keyword)
    {
        TESObjectREFR* linked = arRef.spExtraList->GetLinkedRefChild(keyword, 0);
        if (linked && linked->IsDisabled())
        {
            NiPoint3 center;
            arRef.GetObjectCenter(center);
            linked->SetLocationOnReference(center);
            linked->SetAngleOnReference(arRef.angle);
            linked->Enable(true);
        }
    }
}
}   // namespace f4m_140203fe0
