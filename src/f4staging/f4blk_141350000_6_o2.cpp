// src/f4staging/f4blk_141350000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1413565c0
namespace f4m_1413565c0 {
void FUN_1413565c0(void* soundId, bool completed);

namespace GameScript {
class SoundCallbackMgr
{
    friend void f4m_1413565c0::FUN_1413565c0(void* soundId, bool completed);
private:
    void HandleSoundCompletion(unsigned int soundId, bool completed);
};
}
extern GameScript::SoundCallbackMgr* DAT_145add0c8;     // the sound callback manager

// Completion callback given to BSSoundHandle: the user data is the id of the sound.
void FUN_1413565c0(void* soundId, bool completed)
{
    DAT_145add0c8->HandleSoundCompletion(static_cast<unsigned int>(reinterpret_cast<uintptr_t>(soundId)), completed);
}
}   // namespace f4m_1413565c0

// @f4 0x1413565e0
namespace f4m_1413565e0 {
struct Object_1413565e0;
struct Object2_1413565e0;
struct Object3_1413565e0;
struct Object4_1413565e0;
struct Object5_1413565e0;
struct Object6_1413565e0;
struct Object7_1413565e0;

struct Object_1413565e0
{
    uint8_t pad0[0x8];
    Object5_1413565e0* m8; 
    uint8_t pad10[0x8];
    unsigned int m18; 
};

struct Object2_1413565e0
{
    int m0; 
    uint8_t pad4[0x4];
    Object3_1413565e0* m8; 
};

struct Object3_1413565e0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188(int, void*);
};

struct Object4_1413565e0
{
    uint8_t pad0[0x10];
    int m10; 
};

struct Object5_1413565e0
{
    uint8_t pad0[0x8];
    unsigned char m8; 
};

struct Object6_1413565e0
{
    Object7_1413565e0* m0; 
};

struct Object7_1413565e0
{
    virtual void unk0(int);
    int m8; 
};


void FUN_141b111f0(Object4_1413565e0*);

void FUN_1413565e0(Object_1413565e0* apArg1, void* apArg2)
{
    for (unsigned int index = 0; index < apArg1->m18; ++index)
    {
        Object2_1413565e0* sub = (Object2_1413565e0*)((uint8_t*)apArg1->m8 + (((unsigned __int64)index) << 4));
        sub->m8->unk188(sub->m0, apArg2);
    }
    Object6_1413565e0* value12 = (Object6_1413565e0*)apArg1->m8;
    Object4_1413565e0* value13 = (Object4_1413565e0*)&apArg1->m8;
    unsigned __int64 value14 = (unsigned __int64)apArg1;
    if (apArg1->m8 != 0)
    {
        Object4_1413565e0* sub2 = (Object4_1413565e0*)&apArg1->m8;
        Object6_1413565e0* value10 = (Object6_1413565e0*)apArg1->m8;
        unsigned __int64 value11 = (unsigned __int64)apArg1;
        if (sub2->m10 != 0)
        {
            void* value5 = &apArg1->m8->m8;
            int value6 = sub2->m10;
            Object6_1413565e0* cur2 = (Object6_1413565e0*)value5;
            unsigned __int64 cur3 = (unsigned int)value6;
            do
            {
                if (cur2->m0 != 0)
                {
                    Object7_1413565e0* value9 = cur2->m0;
                    if (_InterlockedDecrement((long*)&cur2->m0->m8) == 0)
                    {
                        value9->unk0(1);
                    }
                }
                cur2 = (Object6_1413565e0*)((uint8_t*)cur2 + 0x10);
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value10 = cur2;
            value11 = cur3;
        }
        FUN_141b111f0(sub2);
        sub2->m10 = 0;
        value12 = value10;
        value13 = sub2;
        value14 = value11;
    }
}
}   // namespace f4m_1413565e0

// @f4 0x1413566c0
namespace f4m_1413566c0 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_141357280(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_1413566c0(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_141357280(entry, 0);
                    } else {
                        FUN_141357280(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1413566c0

// @f4 0x1413567c0
namespace f4m_1413567c0 {
int FUN_1413571c0(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int FUN_1413567c0(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_1413571c0(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1413567c0

// @f4 0x141356860
namespace f4m_141356860 {
struct Entry141356860 {
    uint32_t key;
    uint32_t unk04;
    uint8_t value[0x8];
    Entry141356860* next;
};

struct Table141356860 {
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[0x8];
    Entry141356860* sentinel;
};

struct Result141356860;

void FUN_141357090(Result141356860* result, void* value);

// Finds the key in the hash table and, when present, copies its value into result.
bool FUN_141356860(Table141356860* table, Entry141356860* entries, uint32_t hash, const uint32_t* key,
                   Result141356860* result)
{
    Entry141356860* found = nullptr;
    if (entries) {
        Entry141356860* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool present = found != nullptr;
    if (present)
        FUN_141357090(result, found->value);
    return present;
}
}   // namespace f4m_141356860

// @f4 0x1413568d0
namespace f4m_1413568d0 {
extern "C" void FUN_14134f750(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14134e0a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14134e0a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref_14134e0a0 {
    volatile long refCount;
};

extern "C" uint32_t FUN_1413568d0(Cls_14134e0a0* self, void (*fn)(void*, void**), uint8_t flag)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = flag;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry_14134e0a0* entry = reinterpret_cast<Entry_14134e0a0*>(rdi);
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref_14134e0a0*>(rbx)->refCount) == 0) {
                            FUN_14134f750(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_1413568d0

// @f4 0x1413569e0
namespace f4m_1413569e0 {
struct RefObj_1413569e0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_14134f750(uint64_t* m);
}

struct SmartPtr_1413569e0 {
    RefObj_1413569e0* ptr;

    __forceinline SmartPtr_1413569e0& operator=(const SmartPtr_1413569e0& other) {
        RefObj_1413569e0* old = ptr;
        RefObj_1413569e0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_14134f750(&old->member08);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1413569e0(const SmartPtr_1413569e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1413569e0 {
    uint32_t key;
    SmartPtr_1413569e0 value;
    ScatterEntry_1413569e0* next;

    ScatterEntry_1413569e0(const uint32_t& newKey, const SmartPtr_1413569e0& newValue, ScatterEntry_1413569e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1413569e0;
extern ScatterEntry_1413569e0* FUN_141357730(ScatterTable_1413569e0* table, ScatterEntry_1413569e0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1413569e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1413569e0* sentinel;

    bool SetAt(ScatterEntry_1413569e0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1413569e0* value);
};

// src: PC_PDB_2019 0x1413569e0
bool ScatterTable_1413569e0::SetAt(ScatterEntry_1413569e0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1413569e0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1413569e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1413569e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1413569e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1413569e0* freeEntry = FUN_141357730(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1413569e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1413569e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1413569e0), entry, sizeof(ScatterEntry_1413569e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1413569e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1413569e0

// @f4 0x141356bc0
namespace f4m_141356bc0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1413569e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1413578e0(Object* object);

// Retries an operation until it succeeds.
void FUN_141356bc0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1413569e0(object, object->field_20, value, id, arg, extra))
        FUN_1413578e0(object);
}
}   // namespace f4m_141356bc0

// @f4 0x141356e30
namespace f4m_141356e30 {
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_array);

// A BSTArray: its heap block and its count, each built by its own constructor.
struct Array_141356e30
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array_141356e30* Init()
	{
		FUN_141b10fd0(&m_allocator);
		FUN_141b10d00(&m_base);
		return this;
	}
};

// A 32-bit value followed by a BSTArray.
struct CountedArray_141356e30
{
	int32_t         m_value;  // 00
	Array_141356e30 m_array;  // 08

	CountedArray_141356e30* FUN_141356e30();
};

// Constructor: the value cleared, then the empty array.
CountedArray_141356e30* CountedArray_141356e30::FUN_141356e30()
{
	m_value = 0;
	m_array.Init();
	return this;
}
}   // namespace f4m_141356e30

// @f4 0x141356ee0
namespace f4m_141356ee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f750(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141356ee0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14134f750((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_141356ee0

// @f4 0x141356f40
namespace f4m_141356f40 {
// FUN_141356f40: clears the cached pointer and drops the shared block's reference; the last
// reference tears down the payload and returns the block to the small-block pool.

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

struct SharedPayload
{
    void FUN_14134f750();
};

struct SharedBlock
{
    long refCount;
    unsigned char pad04[0x4];
    SharedPayload payload;
};

struct SharedHandle
{
    void FUN_141356f40();

    void* unk00;
    SharedBlock* block;
    void* cached;
};

void SharedHandle::FUN_141356f40()
{
    SharedBlock* shared = block;
    cached = 0;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->payload.FUN_14134f750();
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, shared, 0);
    }
}
}   // namespace f4m_141356f40

// @f4 0x141356ff0
namespace f4m_141356ff0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f750(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141356ff0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14134f750((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_141356ff0
