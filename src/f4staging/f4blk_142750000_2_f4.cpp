// src/f4staging/f4blk_142750000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x142752990
namespace f4m_142752990 {
namespace BSScript {
class Object {
  public:
    void IncRef();
    unsigned DecRef();
    ~Object();
    static void operator delete(void *object) { MemoryManager::Instance().Deallocate(object, false); }
};
} // namespace BSScript
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
  public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        T *object = ptr;
        if (object && !object->DecRef())
            delete object;
    }
    const BSTSmartPointer &operator=(const BSTSmartPointer &);
};
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
    struct Entry {
        Key key;
        Entry() {}
        Entry(const Entry &other) : key(other.key) {}
    };
};
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<ObjectPtr, ObjectPtr, BSTScrapSet<ObjectPtr>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    ObjectScrapTree;

template <>
class BSTBTreePolicy<ObjectPtr, ObjectPtr, BSTScrapSet<ObjectPtr>::Entry, BSTObjectArenaScrapAlloc, 128, false> {
    typedef ObjectPtr Key;
    typedef BSTScrapSet<Key>::Entry Entry;
    enum { Half = 3, Capacity = 2 * Half };
    struct Node {
        Entry keys[Capacity];
        Node *children[Capacity + 1];
        unsigned size;
    };
    static void ShiftRight(Node *, unsigned, unsigned);
    static void MoveToNode(Node *, unsigned, Node *, unsigned, unsigned);
    struct EntryAccum {
        Entry entry;
        Node *right;
        void AdoptNodeEntry(Node *, unsigned);
    };
    struct NoOpFunctor {};
    template <class Functor> struct PreviousValueInvokedDetect {
        Functor *visitor;
        unsigned countAdded;
    };
    Node *NewNode();
    template <class Visitor>
    bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &, Visitor &, bool);
};

// src: PC_PDB_2019 0x142752990
template <>
bool ObjectScrapTree::InsertEntry(Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum,
                                  const Key &arKey, const Key &arValue,
                                  PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
                                  bool abRequireUnique) {
    bool success;
    const unsigned size = apNode->size;
    unsigned lo = 0, hi = size;
    if (size) {
        BSScript::Object *needle = arKey.ptr;
        do {
            const unsigned mid = (lo + hi) >> 1;
            if (needle <= apNode->keys[mid].key.ptr)
                hi = mid;
            else
                lo = mid + 1;
        } while (lo < hi);
    }
    if (hi < size && apNode->keys[hi].key.ptr == arKey.ptr) {
        success = false;
        arPreviousValue.countAdded = 0;
        if (!abRequireUnique)
            success = true;
    } else {
        Node *child = apNode->children[hi];
        EntryAccum accum;
        accum.right = 0;
        if (child) {
            success =
                InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
        } else {
            accum.entry.key = arKey;
            aruiHeightModified = 1;
        }
        if (aruiHeightModified) {
            if (size < Capacity) {
                ShiftRight(apNode, hi, size);
                new (apNode->keys + hi) Entry(accum.entry);
                apNode->children[hi + 1] = accum.right;
                apNode->size = size + 1;
                aruiHeightModified = 0;
            } else {
                Node *right = NewNode();
                if (hi < Half) {
                    arAccum.AdoptNodeEntry(apNode, Half - 1);
                    const unsigned moveCount = Half - 1 - hi;
                    if (moveCount) {
                        size_t bytes = moveCount * sizeof(Entry);
                        memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
                        bytes = moveCount * sizeof(Node *);
                        memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
                    }
                    new (apNode->keys + hi) Entry(accum.entry);
                    apNode->children[hi + 1] = accum.right;
                    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half, Half * sizeof(Entry));
                    memcpy_s(right->children + 1, Half * sizeof(Node *), apNode->children + Half + 1,
                             Half * sizeof(Node *));
                } else {
                    unsigned dest = 0;
                    const unsigned shift = hi - Half;
                    if (shift) {
                        arAccum.AdoptNodeEntry(apNode, Half);
                        const unsigned prefix = shift - 1;
                        MoveToNode(right, 0, apNode, Half + 1, prefix);
                        new (right->keys + prefix) Entry(accum.entry);
                        right->children[prefix + 1] = accum.right;
                        dest = shift;
                    } else {
                        arAccum.entry.key = accum.entry.key;
                        arAccum.right = accum.right;
                    }
                    if (dest < Half)
                        MoveToNode(right, dest, apNode, Half + dest, Half - dest);
                }
                apNode->size = Half;
                right->size = Half;
                right->children[0] = arAccum.right;
                arAccum.right = right;
            }
            success = true;
        }
    }
    return success;
}
}   // namespace f4m_142752990

// @f4 0x142752d10
namespace f4m_142752d10 {
extern char DAT_1438cc980;   // the global MemoryManager
extern int DAT_1438cce00;    // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);

// A reference-counted object (count at +0x28).
struct Shared_142752d10
{
    char pad00[0x28];
    volatile long refCount;      // 0x28
};

void FUN_1426ed160(Shared_142752d10* object);           // IncRef
int FUN_1426ed210(Shared_142752d10* object);            // DecRef, returns the new count
void FUN_1426ebfa0(Shared_142752d10* object);           // destructor

// A strong pointer plus one extra word, filled in by the lookup.
struct Handle_142752d10
{
    Shared_142752d10* object;    // 0x00
    void* extra;                 // 0x08

    Handle_142752d10() : object(0), extra(0) {}
    ~Handle_142752d10()
    {
        Shared_142752d10* p = object;
        if (p && FUN_1426ed210(p) == 0)
        {
            FUN_1426ebfa0(p);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
        }
    }
};

struct Request_142752d10
{
    void* value;                 // 0x00
    int count;                   // 0x08
};

struct Node_142752d10
{
    Shared_142752d10* object;    // 0x00
    char pad08[0x28];
    void* key;                   // 0x30: also the free-list link
    void* extra;                 // 0x38
    char pad40[0x28];
    int state;                   // 0x68
    char pad6c[0x14];
};

struct Table_142752d10;
bool FUN_142752990(Table_142752d10* table, void* key, int* created, Handle_142752d10* handle, void* arg3, void* arg4, Request_142752d10* request, bool flag);
void* FUN_141b138a0(Table_142752d10* table, uint32_t size);

struct Table_142752d10
{
    void* pool;                  // 0x00
    int total;                   // 0x08
    int allocated;               // 0x0c
    char pad10[8];
    Node_142752d10* freeList;    // 0x18

    bool FUN_142752d10(Node_142752d10** inOut, void* arg3, void* arg4, void* value, bool flag);
};

// Looks the key in *inOut up; when the lookup creates an entry, a node is taken from the free list (or allocated),
// filled in and returned through inOut.
bool Table_142752d10::FUN_142752d10(Node_142752d10** inOut, void* arg3, void* arg4, void* value, bool flag)
{
    void* key = *inOut;
    Handle_142752d10 handle;
    int created = 0;
    Request_142752d10 request;
    request.value = value;
    request.count = 1;
    bool result = FUN_142752990(this, key, &created, &handle, arg3, arg4, &request, flag);
    if (created)
    {
        Node_142752d10* node = freeList;
        if (node)
            freeList = (Node_142752d10*)node->key;
        else
        {
            node = (Node_142752d10*)FUN_141b138a0(this, sizeof(Node_142752d10));
            allocated += 6;
        }
        node->state = 1;
        node->key = key;
        node->object = handle.object;
        if (handle.object)
            FUN_1426ed160(handle.object);
        node->extra = handle.extra;
        *inOut = node;
    }
    total += request.count;
    return result;
}
}   // namespace f4m_142752d10
