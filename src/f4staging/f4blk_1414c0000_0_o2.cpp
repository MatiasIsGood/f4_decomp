// src/f4staging/f4blk_1414c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1414c0640
namespace f4m_1414c0640 {
struct Lock_1414c0640
{
	char data[8];
};

void FUN_1414b2700(Lock_1414c0640* lock) throw();
void FUN_1414b2500(Lock_1414c0640* lock) throw();
void FUN_1414b2640(Lock_1414c0640* lock) throw();
void FUN_1414b28c0(Lock_1414c0640* lock) throw();

struct Entry_1414c0640
{
	char pad0[0x16];
	uint8_t flags;      // 0x16
	char pad17[0x38 - 0x17];
};

struct Handle_1414c0640 { uint32_t id; };

struct Guard_1414c0640
{
	explicit Guard_1414c0640(Lock_1414c0640* l) throw() : lock(l) { FUN_1414b28c0(l); }
	~Guard_1414c0640() throw() { FUN_1414b28c0(lock); }
	Lock_1414c0640* lock;
};

struct World_1414c0640
{
	char pad0[0x128];
	Entry_1414c0640* entries;   // 0x128
	char pad130[0x568 - 0x130];
	char queue[0x690 - 0x568];  // 0x568
	Lock_1414c0640 lock;        // 0x690

	void FUN_1414c0640(Handle_1414c0640 h);
};

void FUN_1414d3a30(void* queue, World_1414c0640* world, uint32_t id) throw();

void World_1414c0640::FUN_1414c0640(Handle_1414c0640 h)
{
	Lock_1414c0640* l = &lock;
	FUN_1414b2700(l);
	FUN_1414b2500(l);
	FUN_1414b2640(l);
	FUN_1414b2700(l);
	FUN_1414b2500(l);
	FUN_1414b2640(l);
	Entry_1414c0640* entry = &entries[h.id];
	Guard_1414c0640 guard(l);
	if (!(entry->flags & 4)) {
		entry->flags |= 4;
		FUN_1414d3a30(queue, this, h.id);
	}
}
}   // namespace f4m_1414c0640

// @f4 0x1414c06f0
namespace f4m_1414c06f0 {
struct World;
struct WorldAccess;
struct EntityListeners;

struct EntityIndex
{
    uint32_t value;
    EntityIndex() {}
};

struct EntitySlot
{
    std::aligned_storage<0x16, 1>::type entityState;
    uint8_t flags;
    std::aligned_storage<0x21, 1>::type broadphaseState;
};

void FUN_1414b2700(WorldAccess* access);
void FUN_1414b2500(WorldAccess* access);
void FUN_1414b2640(WorldAccess* access);
void FUN_1414b28c0(WorldAccess* access);
void FUN_1414c41f0(World* world, EntitySlot* slot, uint32_t reason);
void FUN_1414d3a30(EntityListeners** listeners, World* world, EntityIndex index);

inline void EnterWorldWrite(WorldAccess* access)
{
    FUN_1414b2700(access);
    FUN_1414b2500(access);
    FUN_1414b2640(access);
}

struct World
{
    std::aligned_storage<0x128, 8>::type worldState;
    EntitySlot* entities;
    std::aligned_storage<0x430, 8>::type simulationState;
    EntityListeners* listeners;
    std::aligned_storage<0x128, 8>::type listenerState;
    WorldAccess& Access()
    {
        return *reinterpret_cast<WorldAccess*>(reinterpret_cast<uint8_t*>(this) + 0x690);
    }

    EntitySlot* GetSlot(EntityIndex index)
    {
        WorldAccess* access = &Access();
        EnterWorldWrite(access);
        EntitySlot* slot = &entities[index.value];
        FUN_1414b28c0(access);
        return slot;
    }

    void FUN_1414c06f0(EntityIndex index, uint32_t reason);
};

void World::FUN_1414c06f0(EntityIndex index, uint32_t reason)
{
    WorldAccess* access = &Access();
    EnterWorldWrite(access);
    EntitySlot* slot = GetSlot(index);

    const uint8_t flags = slot->flags;
    if (flags & 4)
    {
        slot->flags = flags & ~4;
        FUN_1414c41f0(this, slot, reason);
        FUN_1414d3a30(&listeners, this, index);
    }
    FUN_1414b28c0(access);
}
}   // namespace f4m_1414c06f0

// @f4 0x1414c0dd0
namespace f4m_1414c0dd0 {
struct CheckLock {
    uint32_t state;
    void FUN_1414b2700();
    void FUN_1414b28c0();
};

struct CheckLockScope {
    CheckLock* lock;
    CheckLockScope(CheckLock* l) : lock(l) { lock->FUN_1414b2700(); }
    ~CheckLockScope() { lock->FUN_1414b28c0(); }
};

struct Record {
    uint16_t key;           // 0x00
    uint16_t first;         // 0x02
    uint16_t second;        // 0x04
    uint16_t value[4];      // 0x06
    uint16_t last;          // 0x0e
};

struct Material {
    uint8_t unk00[0x59];
    uint8_t disabled;       // 0x59
};

struct MaterialTable {
    uint8_t unk00[0x18];
    Material** items;       // 0x18
};

struct Entry {
    uint8_t unk00[0x40];
    uint32_t flags;         // 0x40
    uint8_t unk44[0x34];
    int32_t material;       // 0x78
    uint8_t unk7c[0x14];
};

struct IndexList {
    int32_t* data;
    int32_t count;
};

struct Owner {
    uint8_t unk00[0x20];
    Entry* entries;             // 0x20
    uint8_t unk28[0x10];
    Record* records;            // 0x38
    uint8_t unk40[0x460];
    MaterialTable* materials;   // 0x4a0
    uint8_t unk4a8[0x1e8];
    CheckLock lock;             // 0x690

    void FUN_1414c0dd0(IndexList* list);
};

void Owner::FUN_1414c0dd0(IndexList* list)
{
    CheckLockScope scope(&lock);
    for (int32_t i = 0; i < list->count; ++i) {
        int32_t id = list->data[i];
        Entry* entry = &entries[id];
        uint32_t flags = entry->flags;
        if ((flags & 2) && !(flags & 8) && materials->items[entry->material]->disabled == 0) {
            entry->flags = flags | 0x400;
            Record* record = &records[id];
            record->first = 0xffff;
            record->second = 0xffff;
            record->key = 0xffff;
            record->value[0] = 0;
            record->value[1] = 0;
            record->value[2] = 0;
            record->value[3] = 0;
            record->last = 0;
        }
    }
}
}   // namespace f4m_1414c0dd0
