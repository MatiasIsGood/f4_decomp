// src/f4staging/f4blk_141350000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141353000
namespace f4m_141353000 {
uintptr_t FUN_14134d320(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141353000(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14134d320(self, a, b, c, scratch);
}
}   // namespace f4m_141353000

// @f4 0x141353020
namespace f4m_141353020 {
uintptr_t FUN_14134d410(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141353020(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14134d410(self, a, b, c, scratch);
}
}   // namespace f4m_141353020

// @f4 0x141353040
namespace f4m_141353040 {
uintptr_t FUN_14134d500(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141353040(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14134d500(self, a, b, c, scratch);
}
}   // namespace f4m_141353040

// @f4 0x141353060
namespace f4m_141353060 {
struct UnkMap_141353060
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_14134d230(UnkMap_141353060* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141353060(UnkMap_141353060* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_14134d230(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141353060

// @f4 0x1413530b0
namespace f4m_1413530b0 {
struct UnkMap_1413530b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_14134d320(UnkMap_1413530b0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1413530b0(UnkMap_1413530b0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_14134d320(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1413530b0

// @f4 0x141353100
namespace f4m_141353100 {
struct UnkMap_141353100
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_14134d410(UnkMap_141353100* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141353100(UnkMap_141353100* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_14134d410(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141353100

// @f4 0x141353150
namespace f4m_141353150 {
struct UnkMap_141353150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_14134d500(UnkMap_141353150* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141353150(UnkMap_141353150* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_14134d500(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141353150

// @f4 0x1413531e0
namespace f4m_1413531e0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141352120(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1413531e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141352120(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1413531e0

// @f4 0x141353330
namespace f4m_141353330 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141352180(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141353330(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141352180(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141353330

// @f4 0x141353480
namespace f4m_141353480 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1413521e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141353480(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1413521e0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141353480

// @f4 0x1413535d0
namespace f4m_1413535d0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141352240(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1413535d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141352240(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1413535d0

// @f4 0x141353720
namespace f4m_141353720 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141353720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14134e500(HashMap_141353720* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141352810(HashMap_141353720* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141353720(HashMap_141353720* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14134e500(map, map->entries, hash, key, value, &existed))
    {
        FUN_141352810(map);
    }
}
}   // namespace f4m_141353720

// @f4 0x1413537b0
namespace f4m_1413537b0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1413537b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14134e6e0(HashMap_1413537b0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141352920(HashMap_1413537b0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1413537b0(HashMap_1413537b0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14134e6e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141352920(map);
    }
}
}   // namespace f4m_1413537b0

// @f4 0x141353840
namespace f4m_141353840 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141353840
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14134e870(HashMap_141353840* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141352a30(HashMap_141353840* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141353840(HashMap_141353840* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14134e870(map, map->entries, hash, key, value, &existed))
    {
        FUN_141352a30(map);
    }
}
}   // namespace f4m_141353840

// @f4 0x1413538d0
namespace f4m_1413538d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1413538d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14134ea00(HashMap_1413538d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141352b40(HashMap_1413538d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1413538d0(HashMap_1413538d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14134ea00(map, map->entries, hash, key, value, &existed))
    {
        FUN_141352b40(map);
    }
}
}   // namespace f4m_1413538d0

// @f4 0x141353a70
namespace f4m_141353a70 {
struct DispatchObject141353a70 { const void* dispatch; };
extern const char DAT_142d90fd8[];
void FUN_1426fcf70(DispatchObject141353a70* self);

void FUN_141353a70(DispatchObject141353a70* self)
{
    self->dispatch = DAT_142d90fd8;
    FUN_1426fcf70(self);
}
}   // namespace f4m_141353a70

// @f4 0x141353a90
namespace f4m_141353a90 {
// Does nothing (an empty override or callback).
void FUN_141353a90()
{
}
}   // namespace f4m_141353a90

// @f4 0x141353aa0
namespace f4m_141353aa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1426fcf70(void* object);

namespace GameScript
{
// src: RTTI (GameScript::SavePatcher, vtable slot 0 is its scalar deleting destructor)
	class SavePatcher
	{
	public:
		virtual ~SavePatcher() { FUN_1426fcf70(this); }

		void* FUN_141353aa0(unsigned int flags);
	};

	void* SavePatcher::FUN_141353aa0(unsigned int flags)
	{
		this->SavePatcher::~SavePatcher();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_141353aa0

// @f4 0x141353b60
namespace f4m_141353b60 {
void FUN_1412e8940(void* p);

extern void* DAT_145add090;
extern void* DAT_1458d3308;
extern char DAT_142d91108[];
extern char DAT_142d91120[];

struct IVirtualMachine
{
    virtual void Destroy(int) = 0;
    long refCount;
};

struct BSTSmartPointer
{
    IVirtualMachine* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        IVirtualMachine* old = ptr;
        IVirtualMachine* neu = rhs.ptr;
        if (neu != old)
        {
            if (neu)
            {
                _InterlockedIncrement(&neu->refCount);
            }
            ptr = neu;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    old->Destroy(1);
                }
            }
        }
        return *this;
    }
};

struct SleepEventHandler
{
    void* vt0;
    void* vt8;
    void* pad;
    BSTSmartPointer spVM;
    uint8_t eventManager[0x20];
};

void* FUN_141353b60(SleepEventHandler* self)
{
    void* p = (uint8_t*)self + 0x10;
    DAT_145add090 = p ? (void*)((uint8_t*)p - 0x10) : 0;

    self->vt0 = (void*)DAT_142d91108;
    (&self->vt8)[0] = (void*)DAT_142d91120;
    self->spVM.ptr = 0;
    FUN_1412e8940((uint8_t*)self + 0x20);
    self->spVM = *(BSTSmartPointer*)((uint8_t*)DAT_1458d3308 + 0xb0);
    return self;
}
}   // namespace f4m_141353b60

// @f4 0x141353c00
namespace f4m_141353c00 {
extern "C" void FUN_1412e9f50(void* self, uint8_t flag);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void* DAT_142d91108;
extern "C" void* DAT_142d91120;
extern "C" void* DAT_142d3d2f0;
extern "C" void* DAT_142d3d2d8;
extern "C" uint64_t DAT_145add090;

struct RefCounted_141353c00 {
    void** vtable;
    long refCount;
};

extern "C" void FUN_141353c00(uint8_t* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142d91108;
    *reinterpret_cast<void**>(self + 8) = &DAT_142d91120;
    FUN_1412e9f50(self + 0x28, 1);
    FUN_141b10fc0(self + 0x38);
    FUN_141b11250(self + 0x28);
    RefCounted_141353c00* ref = *reinterpret_cast<RefCounted_141353c00**>(self + 0x18);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = ref->vtable;
            reinterpret_cast<void(__fastcall*)(RefCounted_141353c00*, int)>(vt[0])(ref, 1);
        }
    }
    *reinterpret_cast<void**>(self + 8) = &DAT_142d3d2f0;
    *reinterpret_cast<void**>(self) = &DAT_142d3d2d8;
    DAT_145add090 = 0;
}
}   // namespace f4m_141353c00

// @f4 0x141353c90
namespace f4m_141353c90 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void FUN_140437560(Object* object);
void FUN_140437660(uint8_t* field);

void FUN_141353c90(Object* object)
{
    FUN_140437560(object);
    FUN_140437660(object ? &object->unknown008 : nullptr);
}
}   // namespace f4m_141353c90

// @f4 0x141353cd0
namespace f4m_141353cd0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void FUN_140437590(Object* object);
void FUN_140437690(uint8_t* field);

void FUN_141353cd0(Object* object)
{
    FUN_140437590(object);
    FUN_140437690(object ? &object->unknown008 : nullptr);
}
}   // namespace f4m_141353cd0

// @f4 0x141353d10
namespace f4m_141353d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8980(void*);

void FUN_141353d10(Object* apArg1)
{
    FUN_1412e8980(&apArg1->m20);
}
}   // namespace f4m_141353d10

// @f4 0x141353d20
namespace f4m_141353d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8a20(void*);

void FUN_141353d20(Object* apArg1)
{
    FUN_1412e8a20(&apArg1->m20);
}
}   // namespace f4m_141353d20

// @f4 0x141353d30
namespace f4m_141353d30 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	Member20_Object k20;
};

extern char DAT_142ca18b8[];
void FUN_1412e8b10(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void FUN_141353d30(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1412e8b10(&apThis->k20, auiArg1, auiArg2, auiArg3, DAT_142ca18b8, apThis->u18);
}
}   // namespace f4m_141353d30

// @f4 0x141353d60
namespace f4m_141353d60 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8d80(void*);

void FUN_141353d60(Object* apArg1)
{
    FUN_1412e8d80(&apArg1->m20);
}
}   // namespace f4m_141353d60

// @f4 0x141353d70
namespace f4m_141353d70 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8e60(void*);

void FUN_141353d70(Object* apArg1)
{
    FUN_1412e8e60(&apArg1->m20);
}
}   // namespace f4m_141353d70

// @f4 0x141353f60
namespace f4m_141353f60 {
extern "C" const char DAT_142d8e0e0[];
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142ca18b8[];
extern "C" const void* const DAT_142d91178[];

struct BSFixedString
{
    void* data;                 
    ~BSFixedString();
};

struct Lambda_141353f60
{
    void** contextSlot;         
};

struct CachedError_141353f60
{
    const void* vtable;         
    Lambda_141353f60 lambda;    
    uint64_t strSlot;           
    uint64_t unk18;             
};

struct Local_141353f60
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    const char* message;        
    uint32_t unk48;             
};

struct TargetPart_141353f60
{
    uint64_t unk00;             
};

struct Target_141353f60
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    TargetPart_141353f60 part;  
};

extern "C" void FUN_140a18c60(Local_141353f60* local, const char* source, void* context, uint64_t arg4);
extern "C" void FUN_14270a120(CachedError_141353f60* cached);
extern "C" void FUN_141b41ca0(BSFixedString* str);
extern "C" void FUN_14270a8f0(void* arg5, CachedError_141353f60* cached, uint32_t flags);
extern "C" void FUN_14270a140(CachedError_141353f60* cached);
extern "C" void FUN_1412e9030(TargetPart_141353f60* part, const char* message, const char* name, uint64_t arg3, uint64_t arg4, void* arg5);

void FUN_141353f60(Target_141353f60* object, void* context, uint64_t arg3, uint64_t arg4, void* arg5)
{
    Local_141353f60 local;
    local.message = 0;
    local.unk48 = 0;
    FUN_140a18c60(&local, DAT_142d8e0e0, context, arg4);

    CachedError_141353f60 cached;
    void* contextCopy = context;
    FUN_14270a120(&cached);
    cached.vtable = DAT_142d91178;
    cached.lambda.contextSlot = &contextCopy;

    BSFixedString* str = reinterpret_cast<BSFixedString*>(&cached.strSlot);
    FUN_141b41ca0(str);

    FUN_14270a8f0(arg5, &cached, 0);
    str->~BSFixedString();
    FUN_14270a140(&cached);

    const char* message = local.message != 0 ? local.message : DAT_142c4bb83;
    FUN_1412e9030(&object->part, message, DAT_142ca18b8, arg3, arg4, arg5);
}
}   // namespace f4m_141353f60
