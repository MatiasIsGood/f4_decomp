// src/f4staging/f4blk_1409f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1409f7030
namespace f4m_1409f7030 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1409f7030
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1409f11f0(HashMap_1409f7030* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1409f6000(HashMap_1409f7030* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1409f7030(HashMap_1409f7030* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1409f11f0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1409f6000(map);
    }
}
}   // namespace f4m_1409f7030

// @f4 0x1409f70c0
namespace f4m_1409f70c0 {
struct HashMap_1409f70c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1409f1360(HashMap_1409f70c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1409f6110(HashMap_1409f70c0* map);

void FUN_1409f70c0(HashMap_1409f70c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1409f1360(map, map->entries, keyHash, key, value, &result))
        FUN_1409f6110(map);
}
}   // namespace f4m_1409f70c0

// @f4 0x1409f7150
namespace f4m_1409f7150 {
struct HashMap_1409f7150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1409f1490(HashMap_1409f7150* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1409f6220(HashMap_1409f7150* map);

void FUN_1409f7150(HashMap_1409f7150* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1409f1490(map, map->entries, keyHash, key, value, &result))
        FUN_1409f6220(map);
}
}   // namespace f4m_1409f7150

// @f4 0x1409f71e0
namespace f4m_1409f71e0 {
struct HashMap_1409f71e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1409f15c0(HashMap_1409f71e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1409f6330(HashMap_1409f71e0* map);

void FUN_1409f71e0(HashMap_1409f71e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1409f15c0(map, map->entries, keyHash, key, value, &result))
        FUN_1409f6330(map);
}
}   // namespace f4m_1409f71e0

// @f4 0x1409f7280
namespace f4m_1409f7280 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSMod_Attachment_ModUcharArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1409f7280

// @f4 0x1409f7460
namespace f4m_1409f7460 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f7460 : public ChunkedQueue100 {
public:
    QueuePosition FUN_1409f7460();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f7460::FUN_1409f7460()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f7460

// @f4 0x1409f74d0
namespace f4m_1409f74d0 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_1409f74d0 : public ChunkedQueue200 {
public:
    QueuePosition200 FUN_1409f74d0();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader_1409f74d0::FUN_1409f74d0()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f74d0

// @f4 0x1409f7540
namespace f4m_1409f7540 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f7540 : public ChunkedQueue100 {
public:
    QueuePosition FUN_1409f7540();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f7540::FUN_1409f7540()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f7540

// @f4 0x1409f75b0
namespace f4m_1409f75b0 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f75b0 : public ChunkedQueue100 {
public:
    QueuePosition FUN_1409f75b0();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f75b0::FUN_1409f75b0()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f75b0

// @f4 0x1409f7840
namespace f4m_1409f7840 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409f7840(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f7840

// @f4 0x1409f7890
namespace f4m_1409f7890 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f7890 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f7890 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f7890* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409f7890* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409f7890(void* context, Entry1409f7890** item)
{
    EntryManager1409f7890* manager = DAT_1458cd0a0;
    Entry1409f7890* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f7890

// @f4 0x1409f78e0
namespace f4m_1409f78e0 {
extern char DAT_142d11ef8;

struct VtableObject {
    void* vtable;
};

void FUN_1409f9510(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1409f78e0(VtableObject* object)
{
    FUN_1409f9510(object);
    object->vtable = &DAT_142d11ef8;
    return object;
}
}   // namespace f4m_1409f78e0

// @f4 0x1409f7910
namespace f4m_1409f7910 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void Deallocate(void* p, bool aligned) throw();
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct ScopedBlock_1409f7910
{
    ScopedBlock_1409f7910() throw() : data(0), size(0) {}
    ~ScopedBlock_1409f7910() throw()
    {
        void* p = data;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }

    void* data;
    uint32_t size;
};

struct Created_1409f7910
{
    char data[0x28];
};

bool FUN_140e9c730(void* owner, int id, ScopedBlock_1409f7910* block) throw();
Created_1409f7910* FUN_1409f8d30(Created_1409f7910* self, uint32_t id, bool a, bool b, ScopedBlock_1409f7910* block) throw();
extern void* DAT_145aa4388;

struct CheckFastTravelCommand
{
    char pad00[8];
    uint32_t id;

    Created_1409f7910* FUN_1409f7910();
};

Created_1409f7910* CheckFastTravelCommand::FUN_1409f7910()
{
    Created_1409f7910* result = 0;
    ScopedBlock_1409f7910 block;
    bool flag = FUN_140e9c730(DAT_145aa4388, -1, &block);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = DAT_1438cc980.Allocate(sizeof(Created_1409f7910), 0, false);
    if (mem)
        result = FUN_1409f8d30((Created_1409f7910*)mem, id, true, flag, &block);
    return result;
}
}   // namespace f4m_1409f7910

// @f4 0x1409f7a00
namespace f4m_1409f7a00 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409f7a00(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f7a00

// @f4 0x1409f7a80
namespace f4m_1409f7a80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409f7a80(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f7a80

// @f4 0x1409f7b10
namespace f4m_1409f7b10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409f7b10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f7b10

// @f4 0x1409f7b30
namespace f4m_1409f7b30 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409f7b30(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f7b30

// @f4 0x1409f7b80
namespace f4m_1409f7b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f7b80(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409f7b80

// @f4 0x1409f7bd0
namespace f4m_1409f7bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f7bd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409f7bd0

// @f4 0x1409f7c40
namespace f4m_1409f7c40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409f7c40(void* apArg1, int apArg2)
{
    FUN_1409f9540(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409f7c40

// @f4 0x1409f7ca0
namespace f4m_1409f7ca0 {
// Does nothing (an empty override or callback).
void FUN_1409f7ca0()
{
}
}   // namespace f4m_1409f7ca0

// @f4 0x1409f7cb0
namespace f4m_1409f7cb0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned char uiValue;
};
extern void* DAT_142d11f20[];
void FUN_1409f9510(Object* apThis);

Object* FUN_1409f7cb0(Object* apThis)
{
	FUN_1409f9510(apThis);
	apThis->pVtable = DAT_142d11f20;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1409f7cb0

// @f4 0x1409f7ce0
namespace f4m_1409f7ce0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned __int64 DAT_145a59238;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1409e6090(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_1409f99a0(unsigned __int64, unsigned int, unsigned char, unsigned int);

void FUN_1409f7ce0(Object* apThis)
{
	unsigned __int64 v0 = DAT_145a59238;
	if (v0)
	{
	FUN_1409e6090(v0);
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r2)
	{
	FUN_1409f99a0(r2, apThis->u8, 1, 0);
	return;
	}
}
}   // namespace f4m_1409f7ce0

// @f4 0x1409f7d60
namespace f4m_1409f7d60 {
struct PipboyCommand;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1409f9540(PipboyCommand* command);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

PipboyCommand* FUN_1409f7d60(PipboyCommand* command, uint32_t deleteFlags)
{
    FUN_1409f9540(command);
    if (deleteFlags & 1)
        ReleaseMemory(command);
    return command;
}
}   // namespace f4m_1409f7d60

// @f4 0x1409f7e40
namespace f4m_1409f7e40 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409f7e40(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f7e40

// @f4 0x1409f7e90
namespace f4m_1409f7e90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f7e90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f7e90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f7e90* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409f7e90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409f7e90(void* context, Entry1409f7e90** item)
{
    EntryManager1409f7e90* manager = DAT_1458cd0a0;
    Entry1409f7e90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f7e90

// @f4 0x1409f7ee0
namespace f4m_1409f7ee0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1409f7ee0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1409f7ee0() throw() {}
};

class CommandBase_FUN_1409f9510
{
public:
    CommandBase_FUN_1409f9510();
    virtual void Dummy0();
    char pad[0x20];
};

class DropItemCommand : public CommandBase_FUN_1409f9510
{
public:
    DropItemCommand();
    virtual void Dummy0();
    void* target;                   // 0x28
    uint32_t slot;                  // 0x30
    BSTArray_1409f7ee0<void*> a;    // 0x38
};

DropItemCommand::DropItemCommand() : target(0), slot(0)
{
}
}   // namespace f4m_1409f7ee0

// @f4 0x1409f7f30
namespace f4m_1409f7f30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f7f30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Json {
// src: f4decomp_symbols.json (Json::Value)
class Value {
public:
    Value& operator[](uint32_t index);
    uint32_t asUInt() const;
    uint32_t size() const;
};
}

class PipboyCommandResult;

// A BSTArray of 32-bit values on the heap allocator.
class Unknown1409f7f30Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown1409f7f30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        uint32_t* slot = static_cast<uint32_t*>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// src: PC_PDB_2019 PipboyCommand
class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Init(Json::Value& arParams) = 0;

    uint32_t uiId;
    const PipboyCommandResult* pValidationResult;
    const PipboyCommandResult* pExecutionResult;
    bool IsReadOnly;
};

// src: PC_PDB_2019 DropItemCommand
class DropItemCommand : public PipboyCommand {
public:
    virtual void Init(Json::Value& arParams);

    uint32_t uiItemHandleId;
    uint32_t uiInventoryVersion;
    uint32_t uiCount;
    Unknown1409f7f30Array StackIds;
};

// src: PC_PDB_2019 0x1409f7f30
void DropItemCommand::Init(Json::Value& arParams)
{
    uiItemHandleId = arParams[0u].asUInt();
    uiCount = arParams[1u].asUInt();
    uiInventoryVersion = arParams[2u].asUInt();
    uint32_t i = 0;
    for (; i < arParams[3u].size(); ++i) {
        Json::Value& item = arParams[3u][i];
        StackIds.Add(item.asUInt());
    }
}
}   // namespace f4m_1409f7f30
