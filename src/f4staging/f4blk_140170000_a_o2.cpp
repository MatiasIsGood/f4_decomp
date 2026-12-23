// src/f4staging/f4blk_140170000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14017a0a0
namespace f4m_14017a0a0 {
struct Element
{
    uint8_t unknown000[0x10];
};

void FUN_140179590(Element* element, uint8_t value);

struct ElementArray
{
    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_14017a0a0(const ElementArray* array, const uint8_t* value)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = last;
    if (count != 0)
    {
        first = array->data;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        FUN_140179590(element, *value);
    return 1;
}
}   // namespace f4m_14017a0a0

// @f4 0x14017a100
namespace f4m_14017a100 {
struct ObjectReference;
struct UpdateContext;

struct ReferenceEntry
{
    ObjectReference* reference;
    UpdateContext* context;
};

struct ReferenceStorage
{
    ReferenceEntry* entries;
    uint32_t capacity;
};

struct ReferenceArray
{
    ReferenceStorage storage;
    uint32_t count;

    ReferenceEntry* Begin() const
    {
        return count == 0 ? 0 : storage.entries;
    }

    ReferenceEntry* End() const
    {
        return count == 0 ? 0 : storage.entries + count;
    }
};

void FUN_140179590(ReferenceEntry* entry, bool enabled);

struct ReferenceGroups
{
    ReferenceArray groups[3];

    void FUN_14017a100(const bool& enabled);
};

void ReferenceGroups::FUN_14017a100(const bool& enabled)
{
    for (size_t index = 0; index < 3; ++index)
    {
        ReferenceArray* group = &groups[index];
        ReferenceEntry* entry = group->Begin();
        ReferenceEntry* end = group->End();
        for (; entry != end; ++entry)
            FUN_140179590(entry, enabled);
    }
}
}   // namespace f4m_14017a100

// @f4 0x14017a190
namespace f4m_14017a190 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A plugin file.  src: RTTI
class TESFile {
public:
    // TESFile::GetThreadSafeFile  // src: modding community (Buffout 4 PDB)
    TESFile* FUN_1401322b0(uint32_t bufferSize);
};

// The forms that were constructed.  src: modding community (Buffout 4 PDB, name)
class BGSConstructedForms;

// The forms to construct in one file.  src: modding community (Buffout 4 PDB, name)
class BGSConstructFormsInFileMap {
public:
    // BGSConstructFormsInFileMap::ConstructForms  // src: modding community (Buffout 4 PDB)
    void FUN_140177e50(TESFile* file, BGSConstructedForms* forms);
};

// A hash table: files to the forms to construct in them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FileMapTable {
public:
    struct Entry {
        TESFile* key;
        BGSConstructFormsInFileMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::ConstructFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14017a190(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Constructs the forms of each file.  src: modding community (Buffout 4 PDB, name)
struct ConstructFormsFunctor {
    BSContainer::ForEachResult operator()(TESFile*& file, BGSConstructFormsInFileMap*& map)
    {
        BGSConstructFormsInFileMap* fileMap = map;
        fileMap->FUN_140177e50(file->FUN_1401322b0(0x4000), forms);
        return BSContainer::kContinue;
    }

    BGSConstructedForms* forms;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FileMapTable::FUN_14017a190<ConstructFormsFunctor>(ConstructFormsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14017a190

// @f4 0x14017a240
namespace f4m_14017a240 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
struct GetFlagFunctor;
}

// The cells to construct in one sub-block.  src: modding community (Buffout 4 PDB, name)
class BGSConstructCellsMap;

// A hash table: ids to cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CellsTable {
public:
    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    void FUN_14017a2f0(GetFlagFunctor& functor);

    uint8_t data[0x30];
};

// The sub-blocks of the cells to construct.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its
// table at +8)
class BGSConstructCellSubBlocksMap {
public:
    uint64_t pad00;
    CellsTable cells;
};

// A hash table: cell ids to their sub-block maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SubBlockTable {
public:
    struct Entry {
        uint32_t key;
        BGSConstructCellSubBlocksMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14017a240(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Looks for a flag in the cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t& id, BGSConstructCellSubBlocksMap*& subBlocks)
    {
        subBlocks->cells.FUN_14017a2f0(*this);
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t flag;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void SubBlockTable::FUN_14017a240<GetFlagFunctor>(GetFlagFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14017a240

// @f4 0x14017a2f0
namespace f4m_14017a2f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The forms to construct in one cell.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at
// +0x30)
class BGSConstructFormsMap {
public:
    uint8_t pad00[0x30];
    uint32_t flags;
};

// A hash table: ids to form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at
// +4, entries at +0x20; an empty entry has no next)
class FormsTable {
public:
    struct Entry {
        uint32_t key;
        BGSConstructFormsMap* value;
        Entry* next;
    };

    // Calls the functor on each used entry until it says to stop.  src: modding community (Buffout 4 PDB, name:
    // BSTScatterTableBase<...>::ForEachImpl)
    template <class F>
    void ForEachImpl(F& functor)
{
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            last = entries + capacity;
            entry = entries;
            bool found = false;
            while (!found && entry < last) {
                if (entry->next) {
                    found = true;
                } else {
                    ++entry;
                }
            }
        }
        Entry* stop = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (entry != stop && result == BSContainer::kContinue) {
            result = functor(entry->key, entry->value);
            do {
                ++entry;
            } while (entry < last && !entry->next);
        }
    }

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// The cells to construct in one sub-block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its
// table at +8)
class BGSConstructCellsMap {
public:
    uint64_t pad00;
    FormsTable forms;
};

// A hash table: cell ids to cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CellsTable {
public:
    struct Entry {
        uint32_t key;
        BGSConstructCellsMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14017a2f0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Looks for a flag in the form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t id, BGSConstructCellsMap* cells)
    {
        cells->forms.ForEachImpl(*this);
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSContainer::ForEachResult operator()(uint32_t id, BGSConstructFormsMap* forms)
    {
        found = (flag & forms->flags) != 0;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t flag;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void CellsTable::FUN_14017a2f0<GetFlagFunctor>(GetFlagFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14017a2f0

// @f4 0x14017a420
namespace f4m_14017a420 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The forms one file builds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x30)
class BGSConstructFormsMap {
public:
    uint8_t pad00[0x30];
    uint32_t flags;
};

// A hash table: file indexes to construct-form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ConstructFormsTable {
public:
    struct Entry {
        uint32_t key;
        BGSConstructFormsMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14017a420(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Finds out whether a map has one of some flags.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t& fileIndex, BGSConstructFormsMap*& map)
    {
        found = (map->flags & mask) != 0;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t mask;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void ConstructFormsTable::FUN_14017a420<GetFlagFunctor>(GetFlagFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14017a420

// @f4 0x14017a4b0
namespace f4m_14017a4b0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14017a4b0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14017a4b0

// @f4 0x14017a520
namespace f4m_14017a520 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14017a520(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14017a520

// @f4 0x14017a590
namespace f4m_14017a590 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14017a590(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14017a590

// @f4 0x14017a600
namespace f4m_14017a600 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_14017a600(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_14017a600(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14017a600

// @f4 0x14017a670
namespace f4m_14017a670 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14017a670(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14017a670

// @f4 0x14017a740
namespace f4m_14017a740 {
struct Item_14017a740 {
    uint64_t first;     
    uint64_t second;    
};

struct ItemArray_14017a740 {
    Item_14017a740* items;   
    uint64_t unk08;          
    uint32_t size;           
};

bool FUN_14017a740(ItemArray_14017a740* array, uint32_t* value, bool (*predicate)(Item_14017a740* item, uint32_t value))
{
    uint32_t size = array->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        Item_14017a740* item = &array->items[i];
        if (predicate(item, *value))
            index = i;
        ++i;
    }
    return index != UINT32_MAX;
}
}   // namespace f4m_14017a740

// @f4 0x14017a7c0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017a7c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14017a7c0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017a7c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017a880
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017a880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14017a880(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017a880
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017a940
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017a940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14017a940(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017a940
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017aa00
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017aa00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14017aa00(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017aa00
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017aac0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017aac0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14017aac0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 32) {
            void*& next = *reinterpret_cast<void**>(entry + 24);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017aac0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017ab80
namespace f4m_14017ab80 {
// FUN_14017ab80: clears a hash map. Every occupied entry is passed to a_visitor and unlinked.
// When a_release is set the entry block goes back to the pool. The free and good counts are
// reset to the remaining capacity.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct NameKey
{
    void* data;
};

struct NameEntry
{
    void* value;
    NameKey key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, NameKey* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void FUN_14017ab80(NameMap* a_map, EntryVisitor a_visitor, bool a_release)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_visitor(entry, &entry->key);
                entry->next = 0;
            }
            ++entry;
        }
        if (a_release) {
            NameEntry* block = a_map->entries;
            if (DAT_1438cce00.state != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace f4m_14017ab80

// @f4 0x14017ac40
namespace f4m_14017ac40 {
// FUN_14017ac40: clears a hash map whose values own a nested hash map.

struct HashMapBase
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

struct NestedValue
{
    uint64_t unk00;     // 00
    HashMapBase map;    // 08
};

struct MapEntry
{
    uint64_t key;       // 00
    NestedValue* value; // 08
    MapEntry* next;     // 10
};

struct ClearScratch
{
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* p, bool aligned);
void FUN_14017ad50(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void FUN_14017c900(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
}

void FUN_14017ac40(HashMapBase* map, ClearScratch* scratch, bool freeEntries)
{
    MapEntry* e = (MapEntry*)map->entries;
    if (e)
    {
        uint32_t n = map->capacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                NestedValue* v = e->value;
                if (v)
                {
                    ClearScratch inner;
                    FUN_14017ad50(&v->map, &inner, true);
                    FUN_14017c900(&v->map);
                    FreeBlock(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (freeEntries)
        {
            FreeBlock(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeIndex = map->capacity;
}
}   // namespace f4m_14017ac40

// @f4 0x14017ad50
namespace f4m_14017ad50 {
// FUN_14017ad50: clears a hash map whose values own a nested hash map.

struct HashMapBase
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

struct NestedValue
{
    uint64_t unk00;     // 00
    HashMapBase map;    // 08
};

struct MapEntry
{
    uint64_t key;       // 00
    NestedValue* value; // 08
    MapEntry* next;     // 10
};

struct ClearScratch
{
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* p, bool aligned);
void FUN_14017ae60(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void FUN_14017c9c0(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
}

void FUN_14017ad50(HashMapBase* map, ClearScratch* scratch, bool freeEntries)
{
    MapEntry* e = (MapEntry*)map->entries;
    if (e)
    {
        uint32_t n = map->capacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                NestedValue* v = e->value;
                if (v)
                {
                    ClearScratch inner;
                    FUN_14017ae60(&v->map, &inner, true);
                    FUN_14017c9c0(&v->map);
                    FreeBlock(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (freeEntries)
        {
            FreeBlock(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeIndex = map->capacity;
}
}   // namespace f4m_14017ad50

// @f4 0x14017ae60
namespace f4m_14017ae60 {
// FUN_14017ae60: clears a hash map whose values own a nested hash map.

struct HashMapBase
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

struct NestedValue
{
    uint64_t unk00;     // 00
    HashMapBase map;    // 08
};

struct MapEntry
{
    uint64_t key;       // 00
    NestedValue* value; // 08
    MapEntry* next;     // 10
};

struct ClearScratch
{
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* p, bool aligned);
void FUN_14017af70(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void FUN_14017ca80(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
}

void FUN_14017ae60(HashMapBase* map, ClearScratch* scratch, bool freeEntries)
{
    MapEntry* e = (MapEntry*)map->entries;
    if (e)
    {
        uint32_t n = map->capacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                NestedValue* v = e->value;
                if (v)
                {
                    ClearScratch inner;
                    FUN_14017af70(&v->map, &inner, true);
                    FUN_14017ca80(&v->map);
                    FreeBlock(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (freeEntries)
        {
            FreeBlock(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeIndex = map->capacity;
}
}   // namespace f4m_14017ae60

// @f4 0x14017af70
namespace f4m_14017af70 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void FUN_1401764d0(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void FUN_14017af70(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        FUN_1401764d0(data);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14017af70
