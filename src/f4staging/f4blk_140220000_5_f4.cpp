// src/f4staging/f4blk_140220000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140225a00
namespace f4m_140225a00 {
struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void FUN_141b10930(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void FUN_141b10bf0(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

struct Entries
{
    uint8_t unknown000[0x58];
    uint8_t list;
    uint8_t unknown059[0x1f];
    BSReadWriteLock lock;
};

struct Owner
{
    uint8_t unknown000[0xf8];
    Entries* entries;
};

struct Request
{
    void* source;
    void* item;
};

void FUN_140222d20(void* list, void* item);
void* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140224820(void* manager, Request* request);

void FUN_140225a00(Owner* owner, void* item, bool deferred)
{
    Entries* entries = owner->entries;
    if (entries)
    {
        BSAutoReadLock guard(&entries->lock);
        FUN_140222d20(&entries->list, item);
    }
    else if (!deferred)
    {
        void* manager = FUN_1404011f0();
        if (manager)
        {
            Request request = { FUN_1401a5f80(), item };
            FUN_140224820(manager, &request);
        }
    }
}
}   // namespace f4m_140225a00

// @f4 0x140225a90
namespace f4m_140225a90 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14023cb70(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140225a90(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14023cb70(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225a90

// @f4 0x140225d00
namespace f4m_140225d00 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021d520(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140225d00(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021d520(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225d00

// @f4 0x140225dd0
namespace f4m_140225dd0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021d9a0(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140225dd0(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021d9a0(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225dd0

// @f4 0x140225ea0
namespace f4m_140225ea0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021d6e0(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140225ea0(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021d6e0(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225ea0

// @f4 0x140225f70
namespace f4m_140225f70 {
struct Object_140225f70
{
    uint64_t key;                            
    uint64_t value;                          
};

struct SmallArray_140225f70
{
    uint32_t capacityAndStorage;             
    uint32_t unk04;                          
    union
    {
        void* heapEntries;                   
        uint64_t inlineStorage[2];           
    };                                       
    uint32_t count;                          

    Object_140225f70* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Object_140225f70*)inlineStorage;
        return (Object_140225f70*)heapEntries;
    }

    Object_140225f70* end()
    {
        if (!count)
            return 0;
        Object_140225f70* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Object_140225f70*)inlineStorage;
        else
            entries = (Object_140225f70*)heapEntries;
        return entries + count;
    }
};

struct FoundObject_140225f70
{
    uint8_t unk00[0x18];                     
    SmallArray_140225f70 entries;            
};

struct Owner_140225f70
{
    uint64_t unk00;                          
    uint8_t unk08[0x18];                     
    uint8_t lock[8];                         
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
FoundObject_140225f70* FUN_140080680(void* source, uint8_t id);
int FUN_140210c50(void* context, uint64_t* value);

struct Guard_140225f70
{
    void* lock;                              
    explicit Guard_140225f70(void* l) : lock(l) { FUN_141b10930(lock); }
    ~Guard_140225f70() { if (lock) FUN_141b10bf0(lock); }
};

void FUN_140225f70(Owner_140225f70* owner, void* context, uint64_t key)
{
    FoundObject_140225f70* found;
    {
        Guard_140225f70 guard(&owner->lock);
        found = FUN_140080680(owner->unk08, 0x51);
    }

    if (!found)
        return;

    Object_140225f70* it = found->entries.begin();
    Object_140225f70* last = found->entries.end();
    for (; it != last; ++it)
    {
        if (it->key == key && FUN_140210c50(context, &it->value) != 1)
            break;
    }
}
}   // namespace f4m_140225f70
