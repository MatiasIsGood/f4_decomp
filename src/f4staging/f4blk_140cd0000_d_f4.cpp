// src/f4staging/f4blk_140cd0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140cdd070
namespace f4m_140cdd070 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& result, unsigned int key, unsigned int seed);
}

class TESFile;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
struct TESFileContainer {
    TESFileArray* files;
};
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
};

// Member names below are inferred from the lookup and removal operations.
class BGSFormChanges {
public:
    unsigned int changeFlags;
    void* buffer;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class Predicate>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, Predicate& arPredicate)
    {
        bool removed = false;
        if (apTable) {
            entry_type* entry = &apTable[auiHash & (uiSize - 1)];
            if (entry->pNext) {
                entry_type* previous = 0;
                do {
                    if (entry->key == aKey) {
                        removed = arPredicate(entry->value);
                        if (removed) {
                            entry_type* next = entry->pNext;
                            if (next == pTerminator) {
                                if (previous)
                                    previous->pNext = pTerminator;
                                entry->pNext = 0;
                            } else {
                                entry->pNext = 0;
                                memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                                next->pNext = 0;
                            }
                            ++uiFree;
                            break;
                        }
                        entry = pTerminator;
                    } else {
                        previous = entry;
                        entry = entry->pNext;
                    }
                } while (entry != pTerminator && !removed);
            }
        }
        return removed;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// Member names and element types of the helper structs below (not of BGSSaveLoadGame itself, whose names are the
// PDB's) are guesses; sizes and offsets are the real ones.
struct TESFileCollection {
    BSTArray<TESFile*> files;
    BSTArray<TESFile*> smallFiles;
};

struct BGSSaveLoadFormIDMap {
    BSTHashMap<unsigned, unsigned> formToIndex;
    BSTHashMap<unsigned, unsigned> indexToForm;
    unsigned uiUnknown60; // meaning unknown
};

class TESObjectREFR;
class Actor;
template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle { public: unsigned uiHandle; };

struct BGSCellNumericIDArrayMap {
    BSTHashMap<unsigned, BSTArray<unsigned>*> references;
};

struct BGSSaveLoadReferencesMap {
    BSTHashMap<unsigned, unsigned> moved;
    BGSCellNumericIDArrayMap references;
    BSTHashMap<unsigned, BGSCellNumericIDArrayMap*> referencesByCell;
    BSSpinLock lock;
};

class BGSConstructFormsInFileMap;
struct ConstructFormData;
struct BGSConstructedForms {
    BSTArray<ConstructFormData> forms[3]; // Three lists traversed by SetAllocSize.
};

struct BGSReconstructFormsInAllFilesMap {
    BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> byFile;
    BGSConstructedForms constructed;
    unsigned uiUnknown78; // meaning unknown
};

class BGSLoadGameSubBuffer;
struct BGSSaveLoadQueuedSubBufferMap {
    BSTHashMap<TESForm*, BGSLoadGameSubBuffer> queued[3]; // One table per queued sub-buffer type.
};

struct BGSSaveLoadHistory {
    BSTArray<char*> notes;
};

class BGSLoadFormData;

class BGSSaveLoadChangesMap {
public:
    BSTHashMap<unsigned, BGSFormChanges> changes;
    BSReadWriteLock lock;
};

class BGSSaveLoadGame {
public:
    TESFileCollection SavedFiles;
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;
    BSTHashMap<unsigned, BSPointerHandle<Actor> > QueuedInitPackageLocationsActorMap;
    BSTArray<BSPointerHandle<TESObjectREFR> > QueuedMoveToEditorLocationArray;
    BGSSaveLoadReferencesMap ReferencesMap;
    BSTHashMap<unsigned, unsigned> ChangedFormIDMap;
    BGSReconstructFormsInAllFilesMap ReconstructForms;
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;
    BGSSaveLoadFormIDMap FormIDMap;
    BGSSaveLoadHistory History;
    BSTArray<BGSLoadFormData*> FormDataArray;
    BGSSaveLoadChangesMap* pChangesMap;
    void RemoveChanges(TESForm* apForm);
};

// Predicate name inferred from its buffer check.
struct CanRemoveChanges {
    bool operator()(const BGSFormChanges& value) const { return value.buffer == 0; }
};

// src: PC_PDB_2019 0x140cdd070
void BGSSaveLoadGame::RemoveChanges(TESForm* apForm)
{
    BGSSaveLoadChangesMap& map = *pChangesMap;
    const unsigned int formID = apForm->iFormID;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(map.lock);

    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);
    CanRemoveChanges canRemove;
    map.changes.ConditionalRemoveAt(map.changes.pTable, hash, formID, canRemove);
}
}   // namespace f4m_140cdd070
