// src/f4staging/f4blk_142710000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1427120a0
namespace f4m_1427120a0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    void* p;
};

BSFixedString_FUN_141b41e60* FUN_141b41ca0(BSFixedString_FUN_141b41e60* s) throw();

class Name_1427120a0 : public BSFixedString_FUN_141b41e60
{
public:
    Name_1427120a0() throw() { FUN_141b41ca0(this); }
};

struct Info_1427120a0 { void* b; };

struct Lookup_1427120a0
{
    bool FUN_14270e9e0(void* key, const BSFixedString_FUN_141b41e60& name) throw();
};

struct Source_1427120a0
{
    void FUN_142719d10(Info_1427120a0* out, const BSFixedString_FUN_141b41e60& name, bool flag) throw();
};

struct Holder_1427120a0 { Source_1427120a0* source; };

void FUN_142710580(Info_1427120a0* info, BSFixedString_FUN_141b41e60* out) throw();

class Functor_1427120a0
{
public:
    bool FUN_1427120a0(const BSFixedString_FUN_141b41e60& name);

    bool* result;               // 0x00
    void* key;                  // 0x08
    Holder_1427120a0** holder;  // 0x10
    Lookup_1427120a0* lookup;   // 0x18
};

bool Functor_1427120a0::FUN_1427120a0(const BSFixedString_FUN_141b41e60& name)
{
    Info_1427120a0 info;
    (*holder)->source->FUN_142719d10(&info, name, true);
    Lookup_1427120a0* l = lookup;
    void* k = key;
    bool ok;
    {
        bool found = l->FUN_14270e9e0(k, name);
        Name_1427120a0 tmp;
        FUN_142710580(&info, &tmp);
        if (found && l->FUN_14270e9e0(k, tmp))
            ok = true;
        else
            ok = false;
    }
    *result = ok;
    return *result != 0;
}
}   // namespace f4m_1427120a0

// @f4 0x142712170
namespace f4m_142712170 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString() throw() { FUN_141b41ca0(this); }
    ~BSFixedString() throw();

    void* data;
};

struct Writer;
void FUN_14270e710(Writer* writer, const BSFixedString* text) throw();

// The type of a script variable.
struct VariableType {
    uint64_t storage[3];
};

void FUN_142710580(VariableType* type, BSFixedString* name) throw();

// One variable of a script type.
struct VariableInfo {
    uint64_t unk00;
    uint64_t unk08;
    VariableType type;
};

struct ScriptType {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VariableInfo* variables;
    uint64_t unk28;
    uint32_t variableCount;
};

// Writes each variable's name followed by the name of its type.
struct WriteVariableFunctor {
    uint32_t FUN_142712170(const BSFixedString& name, uint32_t index) throw();

    ScriptType* type;
    Writer** writer;
};

uint32_t WriteVariableFunctor::FUN_142712170(const BSFixedString& name, uint32_t index) throw()
{
    if (index < type->variableCount) {
        VariableInfo* variables = type->variables;
        Writer* output = *writer;
        FUN_14270e710(output, &name);
        BSFixedString typeName;
        FUN_142710580(&variables[index].type, &typeName);
        FUN_14270e710(output, &typeName);
    }
    return 1;
}
}   // namespace f4m_142712170

// @f4 0x1427121f0
namespace f4m_1427121f0 {
// src: PC_PDB_2019 0x1427121f0
// BSTArray<unsigned int,BSScrapArrayAllocator>::AppendTo<unsigned int,BSTObjectArenaScrapAlloc,32>
// (BSScript/BSScriptUtilities.cpp)

class ScrapHeap;

struct BSTObjectArenaScrapAlloc {
    ScrapHeap* pScrapHeap;
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T aData[PageSize];
        Page* pNext;
        Page() : pNext(0) {}
    };

    Page* NewPage()
    {
        Page* reuse = pAvail;
        void* mem = reuse;
        if (reuse) {
            pAvail = reuse->pNext;
        } else {
            mem = this->Allocate(sizeof(Page));
        }
        Page* page = mem ? new (mem) Page : 0;
        if (page) {
            *ppTail = page;
            ppTail = &page->pNext;
        }
        return page;
    }

    T* AddItem();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <class T, class Alloc, unsigned int PageSize>
T* BSTObjectArena<T, Alloc, PageSize>::AddItem()
{
    if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr) + sizeof(T) * PageSize) {
        Page* page = NewPage();
        pCurr = page;
        pCurrAddPos = reinterpret_cast<char*>(page);
        if (!pCurrHeadPos) {
            pCurrHeadPos = reinterpret_cast<char*>(page);
        }
    }
    T* slot = reinterpret_cast<T*>(pCurrAddPos);
    ++Size;
    pCurrAddPos += sizeof(T);
    return slot;
}

template <class T>
struct BSTArrayConstIterator {
    const T* pCurr;
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurr != rhs.pCurr; }
    void operator++() { ++pCurr; }
    const T& operator*() const { return *pCurr; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class T2, class Alloc2, unsigned int N>
    bool AppendTo(BSTObjectArena<T2, Alloc2, N>& arDestObjectArena) const;
    const T* begin() const { if (!size) return 0; return static_cast<const T*>(this->data); }
    const T* end() const { if (!size) return 0; return static_cast<const T*>(this->data) + size; }

};

template <class T, class Allocator>
template <class T2, class Alloc2, unsigned int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<T2, Alloc2, N>& arDestObjectArena) const
{
    BSTArrayConstIterator<T> it = { begin() };
    const T* last = end();
    for (; it.pCurr != last; ++it) {
        T2* slot = arDestObjectArena.AddItem();
        if (slot) {
            *slot = *it;
        }
    }
    return true;
}

template bool BSTArray<unsigned int, BSScrapArrayAllocator>::AppendTo<unsigned int, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace f4m_1427121f0

// @f4 0x142712310
namespace f4m_142712310 {
int FUN_1427120a0(void* visitor, void** item);

struct ItemList_142712310
{
    void* unknown00;            // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int FUN_142712310(ItemList_142712310* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_1427120a0(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142712310

// @f4 0x142712380
namespace f4m_142712380 {
struct VisitedItem12380;

// The visitor call for one element; it returns 1 to go on.
int FUN_142711ef0(void* a_visitor, VisitedItem12380** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray12380
{
	void*               unk00;       // 00
	VisitedItem12380**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem12380** begin() { return empty() ? 0 : m_data; }
	VisitedItem12380** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_142712380(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray12380::FUN_142712380(void* a_visitor)
{
	int result = 1;
	for (VisitedItem12380*& item : *this) {
		result = FUN_142711ef0(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_142712380

// @f4 0x142712410
namespace f4m_142712410 {
int FUN_142711780(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_142712410(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_142711780(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_142712410

// @f4 0x1427124b0
namespace f4m_1427124b0 {
extern "C" uint32_t FUN_142711e10(void* visitor, const uint64_t* key, uint32_t val);
struct _1427124b0_Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    _1427124b0_Entry* next;
};

struct _1427124b0_Iter {
    _1427124b0_Entry* cur;
    _1427124b0_Entry* end;

    _1427124b0_Iter(_1427124b0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427124b0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427124b0_Entry* entries;

    _1427124b0_Iter Begin() const {
        return _1427124b0_Iter(entries, cap);
    }

    _1427124b0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1427124b0
void _1427124b0_TraverseEntries(_1427124b0_Table* table, void* visitor) {
    _1427124b0_Iter it = table->Begin();
    _1427124b0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_142711e10(visitor, &it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1427124b0

// @f4 0x142712550
namespace f4m_142712550 {
int FUN_1427114f0(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_142712550(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1427114f0(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_142712550

// @f4 0x1427125f0
namespace f4m_1427125f0 {
extern "C" uint32_t FUN_142711fc0(void* visitor, const uint64_t* key, uint32_t val);
struct _1427125f0_Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    _1427125f0_Entry* next;
};

struct _1427125f0_Iter {
    _1427125f0_Entry* cur;
    _1427125f0_Entry* end;

    _1427125f0_Iter(_1427125f0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427125f0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427125f0_Entry* entries;

    _1427125f0_Iter Begin() const {
        return _1427125f0_Iter(entries, cap);
    }

    _1427125f0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1427125f0
void _1427125f0_TraverseEntries(_1427125f0_Table* table, void* visitor) {
    _1427125f0_Iter it = table->Begin();
    _1427125f0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_142711fc0(visitor, &it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1427125f0

// @f4 0x142712690
namespace f4m_142712690 {
// FUN_142712690
// src: PC_PDB_2019 0x142712690


namespace BSScript {
    class TypeInfo {
    public:
        uint64_t raw;
    };

    bool TypeAsString(const TypeInfo& typeInfo, BSFixedString& outStr);

    namespace Internal {
        class WritableStringTable {
        public:
            void AddToStringTable(const BSFixedString& str);
        };
    }
}

extern "C" {
    void FUN_141b41ca0(BSFixedString* self);
    void FUN_141b41e60(BSFixedString* self);
}

struct PropertyEntry {
    uint64_t pad00[2];
    BSScript::TypeInfo type;
    uint64_t pad18[2];
};

struct ObjectTypeInfo {
    uint64_t pad00[4];
    PropertyEntry* properties;
    uint64_t pad28;
    uint32_t propertyCount;
};

struct StringTableHolder {
    BSScript::Internal::WritableStringTable* table;
};

struct PropertyStringVisitor {
    ObjectTypeInfo* objTypeInfo;
    StringTableHolder* strTblHolder;
};

struct PropertyNameEntry {
    BSFixedString key;
    uint32_t value;
    uint32_t pad0C;
    PropertyNameEntry* next;
};

struct PropertyNameTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    PropertyNameEntry* entries;

    void FUN_142712690(PropertyStringVisitor* vis) const;
};

void PropertyNameTable::FUN_142712690(PropertyStringVisitor* vis) const
{
    PropertyNameEntry* cur = NULL;
    PropertyNameEntry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    PropertyNameEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        ObjectTypeInfo* ti = vis->objTypeInfo;
        uint32_t idx = cur->value;
        if (idx < ti->propertyCount) {
            PropertyEntry* props = ti->properties;
            BSScript::Internal::WritableStringTable* wt = vis->strTblHolder->table;
            wt->AddToStringTable(cur->key);
            BSFixedString typeName;
            FUN_141b41ca0(&typeName);
            BSScript::TypeAsString(props[idx].type, typeName);
            wt->AddToStringTable(typeName);
            FUN_141b41e60(&typeName);
        }
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_142712690

// @f4 0x1427128e0
namespace f4m_1427128e0 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x40];
    char member[1];  // 40
};
void* FUN_142712690(void* member, Pair_1428484b0* pair);

// Calls FUN_142712690 on the member at +0x40 with the object and argument as a pair.
void* FUN_1427128e0(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return FUN_142712690(object->member, &pair);
}
}   // namespace f4m_1427128e0

// @f4 0x142712910
namespace f4m_142712910 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x40];
    char member[1];  // 40
};
void* FUN_142712690(void* member, Pair_1428484b0* pair);

// Calls FUN_142712690 on the member at +0x40 with the object and argument as a pair.
void* FUN_142712910(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return FUN_142712690(object->member, &pair);
}
}   // namespace f4m_142712910

// @f4 0x142712940
namespace f4m_142712940 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_1427159f0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_142712940(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_1427159f0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_142712940

// @f4 0x1427129b0
namespace f4m_1427129b0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427129b0
{
    virtual ~SharedObject_1427129b0();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427129b0
{
    BSFixedString key;              // 0x00
    SharedObject_1427129b0* value;  // 0x08
    MapEntry_1427129b0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1427129b0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1427129b0* buckets;    // 0x20
};

typedef void (*EntryCallback_1427129b0)(MapEntry_1427129b0* entry, SharedObject_1427129b0** value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_1427129b0(HashMap_1427129b0* map, EntryCallback_1427129b0 callback, bool freeBuckets)
{
    MapEntry_1427129b0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    SharedObject_1427129b0* object = entry->value;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1427129b0

// @f4 0x142712b70
namespace f4m_142712b70 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b14580(void* data, void* ptr);

struct Cls_142712b70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem_142712b70 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_142712b70 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_142712b70(Cls_142712b70* self, void (*fn)(void*, void*), uint8_t flag)
{
    Elem_142712b70* elem = static_cast<Elem_142712b70*>(self->unk20);
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk10 != nullptr) {
                    fn(elem, &elem->unk08);
                    void* rc = elem->unk08;
                    elem->unk10 = nullptr;
                    if (rc != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_142712b70*>(rc)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(rc);
                            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
                        }
                    }
                    FUN_141b41e60(elem);
                }
                elem = reinterpret_cast<Elem_142712b70*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_142712b70

// @f4 0x142712c40
namespace f4m_142712c40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bc28;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712c40(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bc28;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712c40

// @f4 0x142712cc0
namespace f4m_142712cc0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bdc8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712cc0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bdc8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712cc0

// @f4 0x142712d40
namespace f4m_142712d40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307be10;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712d40(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307be10;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712d40

// @f4 0x142712dc0
namespace f4m_142712dc0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bdf8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712dc0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bdf8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712dc0

// @f4 0x142712e40
namespace f4m_142712e40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bde0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712e40(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bde0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712e40

// @f4 0x142712ec0
namespace f4m_142712ec0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bd98;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712ec0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bd98;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712ec0

// @f4 0x142712f40
namespace f4m_142712f40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bc10;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712f40(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bc10;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712f40

// @f4 0x142712fc0
namespace f4m_142712fc0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bdb0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142712fc0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bdb0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142712fc0
