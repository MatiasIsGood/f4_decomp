// src/f4staging/f4blk_1402b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1402b92d0
namespace f4m_1402b92d0 {
// src: PC_PDB_2019 0x1402b92d0

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSFixedString;
class NiExtraData;

class BSDismembermentExtraData;

class NiExtraDataContainer;

class MemoryManager {
    friend class NiExtraDataContainer;
public:
    void* Allocate(unsigned long long size, unsigned int align, bool zero);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

class BSDismembermentExtraData {
public:
    BSDismembermentExtraData();
};

template <class T>
class NiPointer {};

template <class T, class Alloc>
class BSTArray {
public:
    template <class U>
    unsigned int Add(U item);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline void* operator new(unsigned long long, void* ptr) { return ptr; }
inline void operator delete(void*, void*) {}

class NiExtraDataContainer {
public:
    NiExtraData** data;
    char unk08[0x10];
    BSReadWriteLock lock;

    NiExtraData* GetOrCreate(const BSFixedString& name);
protected:
    int FindIndex(const BSFixedString& name) const;
private:
    void CheckLargeSize() const;
};

NiExtraData* NiExtraDataContainer::GetOrCreate(const BSFixedString& name) {
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> guard(lock);
    int idx = FindIndex(name);
    if (idx >= 0) {
        return data[static_cast<unsigned int>(idx)];
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(0x198, 0, false);
    BSDismembermentExtraData* created = mem ? new (mem) BSDismembermentExtraData() : 0;
    if (created) {
        reinterpret_cast<BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>*>(this)->Add(
            reinterpret_cast<NiExtraData*>(created));
        CheckLargeSize();
    }
    return reinterpret_cast<NiExtraData*>(created);
}
}   // namespace f4m_1402b92d0

// @f4 0x1402b9420
namespace f4m_1402b9420 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

class BSReadWriteLock
{
public:
	void UnlockWrite();

	volatile long writerThread;
	volatile long lockCount;
};

void FUN_141b109b0(BSReadWriteLock* a_lock);

// Holds a lock for writing while it lives.
struct WriteLockGuard
{
	BSReadWriteLock* lock;

	WriteLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
	~WriteLockGuard()
	{
		if (lock)
			lock->UnlockWrite();
	}
};

// A 0x38-byte entry of the registry.
struct RegistryEntry
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
};

RegistryEntry* FUN_14283a3c0(void* a_memory, void* a_arg);

// A sorted BSTArray of entries guarded by a read-write lock.
struct EntryRegistry
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
	uint32_t unk14;
	BSReadWriteLock lock;             // 18

	RegistryEntry* FUN_1402b9420(void* a_key);
};

int FUN_141b969f0(EntryRegistry* a_registry, void* a_key);
void FUN_1401cd450(EntryRegistry* a_registry, RegistryEntry* a_entry);
void FUN_141b96e80(EntryRegistry* a_registry);

// Under the write lock: returns the entry found for the key or, when there is none, a new one from the game's memory
// manager, added to the array, which is then put back in order.
RegistryEntry* EntryRegistry::FUN_1402b9420(void* a_key)
{
	WriteLockGuard guard(&lock);
	int index = FUN_141b969f0(this, a_key);
	if (index >= 0)
		return static_cast<RegistryEntry**>(allocator.data)[static_cast<uint32_t>(index)];
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(RegistryEntry), 0, false);
	RegistryEntry* entry = memory ? FUN_14283a3c0(memory, 0) : 0;
	if (entry)
	{
		FUN_1401cd450(this, entry);
		FUN_141b96e80(this);
	}
	return entry;
}
}   // namespace f4m_1402b9420

// @f4 0x1402b98e0
namespace f4m_1402b98e0 {
class bhkNPCollisionObject : public NiRefObject
{
};
typedef NiPointer<bhkNPCollisionObject> CollisionPtr;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet
{
    struct Entry
    {
        Key key;
        Entry() {}
        Entry(const Entry& other) : key(other.key) {}
    };
};
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<CollisionPtr, CollisionPtr, BSTScrapSet<CollisionPtr>::Entry, BSTObjectArenaScrapAlloc,
                       128, false>
    CollisionScrapTree;

template <>
class BSTBTreePolicy<CollisionPtr, CollisionPtr, BSTScrapSet<CollisionPtr>::Entry, BSTObjectArenaScrapAlloc,
                     128, false>
{
    typedef CollisionPtr Key;
    typedef BSTScrapSet<Key>::Entry Entry;
    enum
    {
        Half = 3,
        Capacity = 2 * Half
    };
    struct Node
    {
        Entry keys[Capacity];
        Node* children[Capacity + 1];
        unsigned size;
    };
    static void ShiftRight(Node*, unsigned, unsigned);
    static void MoveToNode(Node*, unsigned, Node*, unsigned, unsigned);
    struct EntryAccum
    {
        Entry entry;
        Node* right;
        void AdoptNodeEntry(Node*, unsigned);
    };
    struct NoOpFunctor
    {
    };
    template <class Functor> struct PreviousValueInvokedDetect
    {
        Functor* visitor;
        unsigned countAdded;
    };
    Node* NewNode();
    template <class Visitor>
    bool InsertEntry(Node*, unsigned&, EntryAccum&, const Key&, const Key&, Visitor&, bool);
};

// src: PC_PDB_2019 0x1402b98e0
template <>
bool CollisionScrapTree::InsertEntry(Node* apNode, unsigned& aruiHeightModified, EntryAccum& arAccum,
                                     const Key& arKey, const Key& arValue,
                                     PreviousValueInvokedDetect<NoOpFunctor>& arPreviousValue,
                                     bool abRequireUnique)
{
    bool success;
    const unsigned size = apNode->size;
    unsigned lo = 0, hi = size;
    while (lo < hi)
    {
        const unsigned mid = (lo + hi) >> 1;
        if (arKey <= apNode->keys[mid].key)
            hi = mid;
        else
            lo = mid + 1;
    }
    if (hi < size && apNode->keys[hi].key == arKey)
    {
        success = false;
        arPreviousValue.countAdded = 0;
        if (!abRequireUnique)
            success = true;
    }
    else
    {
        Node* child = apNode->children[hi];
        EntryAccum accum;
        accum.right = 0;
        if (child)
        {
            success = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue,
                                  abRequireUnique);
        }
        else
        {
            accum.entry.key = arKey;
            aruiHeightModified = 1;
        }
        if (aruiHeightModified)
        {
            if (size < Capacity)
            {
                ShiftRight(apNode, hi, size);
                new (apNode->keys + hi) Entry(accum.entry);
                apNode->children[hi + 1] = accum.right;
                apNode->size = size + 1;
                aruiHeightModified = 0;
            }
            else
            {
                Node* right = NewNode();
                if (hi < Half)
                {
                    arAccum.AdoptNodeEntry(apNode, Half - 1);
                    const unsigned moveCount = Half - 1 - hi;
                    if (moveCount)
                    {
                        Entry* firstKey = apNode->keys + hi;
                        size_t bytes = moveCount * sizeof(Entry);
                        memmove_s(firstKey + 1, bytes, firstKey, bytes);
                        bytes = moveCount * sizeof(Node*);
                        memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
                    }
                    new (apNode->keys + hi) Entry(accum.entry);
                    apNode->children[hi + 1] = accum.right;
                    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half, Half * sizeof(Entry));
                    memcpy_s(right->children + 1, Half * sizeof(Node*), apNode->children + Half + 1,
                             Half * sizeof(Node*));
                }
                else
                {
                    unsigned dest = 0;
                    const unsigned shift = hi - Half;
                    if (shift)
                    {
                        arAccum.AdoptNodeEntry(apNode, Half);
                        const unsigned prefix = shift - 1;
                        MoveToNode(right, 0, apNode, Half + 1, prefix);
                        new (right->keys + prefix) Entry(accum.entry);
                        right->children[prefix + 1] = accum.right;
                        dest = shift;
                    }
                    else
                    {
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
}   // namespace f4m_1402b98e0

// @f4 0x1402b9c50
namespace f4m_1402b9c50 {
class BSFixedString {
public:
  const void *entry;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
  bool operator<=(const BSFixedString &rhs) const {
    const char *key = QString();
    return key <= rhs.QString();
  }
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSTObjectArenaScrapAlloc;
struct BSDismember {
  struct BoneMapEntry {
    BSFixedString key;
    BoneMapEntry() : key(0) {}
    BoneMapEntry(const BoneMapEntry &rhs) : key(rhs.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, unsigned, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BoneMapTree;

template <>
class BSTBTreePolicy<BSFixedString, unsigned, BSDismember::BoneMapEntry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSFixedString Key;
  typedef BSDismember::BoneMapEntry Entry;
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
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &,
                   const unsigned &, Visitor &, bool);
};

// src: PC_PDB_2019 0x1402b9c50
template <>
bool BoneMapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum,
    const Key &arKey, const unsigned &arValue,
    PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  bool ok;
  {
    Node *child = apNode->children[hi];
    EntryAccum accum;
    accum.right = 0;
    if (child) {
      ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue,
                       arPreviousValue, abRequireUnique);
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
          const unsigned moveCount = Half - 1 - hi;
          arAccum.AdoptNodeEntry(apNode, Half - 1);
          if (moveCount) {
            const size_t bytes = moveCount * sizeof(Entry);
            memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);

            memmove_s(apNode->children + 2 + hi, bytes,
                      apNode->children + 1 + hi, bytes);
          }
          new (apNode->keys + hi) Entry(accum.entry);
          apNode->children[hi + 1] = accum.right;
          memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
                   Half * sizeof(Entry));
          memcpy_s(right->children + 1, Half * sizeof(Node *),
                   apNode->children + Half + 1, Half * sizeof(Node *));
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
      ok = true;
    }
  }
  return ok;
}
}   // namespace f4m_1402b9c50

// @f4 0x1402b9fc0
namespace f4m_1402b9fc0 {
// src: PC_PDB_2019 0x1402b9fc0

// The engine's reference-counted base: vtable first, the count at +8, and
// DeleteThis on vtable slot 1 (the destructor holds slot 0).
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) {}
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    unsigned int DecRefCount() { return (unsigned int)_InterlockedDecrement((long*)&m_uiRefCount); }
private:
    unsigned int m_uiRefCount;
};

class bhkNPCollisionObject : public NiRefObject
{
};

// A pointer that keeps the object alive (the shape the PDB calls NiPointer).
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arRHS)
    {
        m_pObject = arRHS.m_pObject;
        T* pObject = arRHS.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
        return *this;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRefCount() == 0)
            pObject->DeleteThis();
    }
    T* m_pObject;
};

// The scrap arena allocator the policy is built on.
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    void* m_pArena;
};

// src: RTTI (class key); the set the collision objects are kept in.
template <class T>
struct BSTScrapSet
{
    struct Entry
    {
        T m_Value;
    };
};

template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
class BSTBTreePolicy : public T_Allocator
{
public:
    struct Node
    {
        T_Entry Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    // The entry handed up to a parent after an insert, plus the node that was
    // split off to the right of it.
    struct EntryAccum
    {
        EntryAccum() : m_pNode(NULL) {}
        T_Entry m_Entry;
        Node* m_pNode;
    };

    struct NoOpFunctor
    {
    };

    // Wraps the caller's previous-value functor and counts the entries the
    // insert really added (cleared when a duplicate was found).
    template <class T_Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(T_Functor& arFunctor) : pFunctor(&arFunctor), uiNewEntries(1) {}
        T_Functor* pFunctor;
        unsigned int uiNewEntries;
    };

private:
    template <class T_Functor>
    bool InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

    // The walk itself, which reports through aruiheightModified whether the tree
    // grew and hands any split-off entry up through arAccum.
    template <class T_Functor>
    bool InsertEntry(Node* apNode, unsigned int& aruiheightModified, EntryAccum& arAccum, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

public:
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};


// The insert that grows the tree: a fresh root above the old one, holding one
// entry, the old root on its left and the node split off on its right.
template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
template <class T_Functor>
bool BSTBTreePolicy<T_Key, T_Value, T_Entry, T_Allocator, N, B>::InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique)
{
    EntryAccum accum;
    unsigned int uiheightModified = 0;
    PreviousValueInvokedDetect<T_Functor> pvhid(arFunctor);

    Node* pOldRoot = arpNode;
    bool bInserted = this->template InsertEntry<PreviousValueInvokedDetect<T_Functor> >(pOldRoot, uiheightModified, accum, arKey, arValue, pvhid, abRequireUnique);
    if (uiheightModified)
    {
        Node* pNewRoot = pAvailNodes;
        if (pNewRoot)
        {
            pAvailNodes = pNewRoot->pNodes[0];
        }
        else
        {
            pNewRoot = (Node*)Allocate(128);
            uiAllocatedSize += 6;
        }
        pNewRoot->uiUsedEntries = 1;
        pNewRoot->pNodes[0] = pOldRoot;
        pNewRoot->Entries[0] = accum.m_Entry;
        pNewRoot->pNodes[1] = accum.m_pNode;
        arpNode = pNewRoot;
    }
    uiActiveEntry += pvhid.uiNewEntries;
    return bInserted;
}

template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::InsertEntry<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::NoOpFunctor>(Node*& arpNode, const NiPointer<bhkNPCollisionObject>& arKey, const NiPointer<bhkNPCollisionObject>& arValue, NoOpFunctor& arFunctor, bool abRequireUnique);
}   // namespace f4m_1402b9fc0
