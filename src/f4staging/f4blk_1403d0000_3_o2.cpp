// src/f4staging/f4blk_1403d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1403d30b0
namespace f4m_1403d30b0 {
// The per-thread scrap heap.  src: RTTI (class key from GetThreadScrapHeap's mangled name)
class ScrapHeap
{
public:
	void* FUN_141b13f70(size_t a_size, uint32_t a_alignment);  // allocates a block
};

// The engine's memory manager.  src: modding community (GetThreadScrapHeap is bound in the shared symbol map)
class MemoryManager
{
public:
	ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1403d30b0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// The end-of-chain marker of a hash map's entries (filled with 0xDEADBEEF).
extern int DAT_1436e9e10;

// One entry of the hash map: key, value, next entry in its chain.
struct ScrapHashMapEntry_1403d30b0
{
	void* m_key;                               // 00
	void* m_value;                             // 08
	ScrapHashMapEntry_1403d30b0* m_next;       // 10
};

// A hash map whose entries live on the thread's scrap heap.
struct ScrapHashMap_1403d30b0
{
	uint32_t m_unk00;                          // 00
	uint32_t m_capacity;                       // 04
	uint32_t m_free;                           // 08
	uint32_t m_good;                           // 0C
	const void* m_sentinel;                    // 10
	ScrapHeap* m_allocator;                    // 18
	ScrapHashMapEntry_1403d30b0* m_entries;    // 20

	ScrapHashMap_1403d30b0* FUN_1403d30b0(uint32_t a_count);
};

// Sets the map up for a_count entries: the capacity is a_count rounded up to a power of two, the entries come from
// the thread's scrap heap with every chain link cleared; returns the map.
ScrapHashMap_1403d30b0* ScrapHashMap_1403d30b0::FUN_1403d30b0(uint32_t a_count)
{
	uint32_t capacity;
	if (a_count)
	{
		capacity = 1;
		int shifts = 31;
		while (capacity < a_count)
		{
			if (shifts-- == 0)
				break;
			capacity += capacity;
		}
	}
	else
		capacity = 0;
	m_capacity = capacity;
	m_free = capacity;
	m_good = capacity;
	m_sentinel = &DAT_1436e9e10;
	m_allocator = GetMemoryManager_1403d30b0().GetThreadScrapHeap();
	ScrapHashMapEntry_1403d30b0* entries = a_count ? static_cast<ScrapHashMapEntry_1403d30b0*>(m_allocator->FUN_141b13f70(m_capacity * sizeof(ScrapHashMapEntry_1403d30b0), 16)) : 0;
	m_entries = entries;
	if (a_count && entries)
	{
		for (uint32_t count = m_capacity; count; --count, ++entries)
			entries->m_next = 0;
	}
	return this;
}
}   // namespace f4m_1403d30b0

// @f4 0x1403d31a0
namespace f4m_1403d31a0 {
extern const char DAT_1436e9e14[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1403d31a0(Entry* entry)
{
    entry->field_10 = DAT_1436e9e14;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1403d31a0

// @f4 0x1403d34c0
namespace f4m_1403d34c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1403d34c0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1403d34c0

// @f4 0x1403d3500
namespace f4m_1403d3500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1403d3500(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1403d3500

// @f4 0x1403d3540
namespace f4m_1403d3540 {
void FUN_1403d30b0(void*);

void* FUN_1403d3540(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1403d30b0(ptr);
    return apArg1;
}
}   // namespace f4m_1403d3540

// @f4 0x1403d3560
namespace f4m_1403d3560 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436e9e14;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_1403d3560(InitObject* self)
{
    self->vtable = &DAT_1436e9e14;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1403d3560

// @f4 0x1403d35c0
namespace f4m_1403d35c0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1403d35c0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1403d35c0

// @f4 0x1403d36c0
namespace f4m_1403d36c0 {
class TESForm;
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(63, this);
}
}   // namespace f4m_1403d36c0

// @f4 0x1403d3970
namespace f4m_1403d3970 {
// src: PC_PDB_2019 0x1403d3970
struct BSTObjectArenaScrapAllocBase {
    void* m_heap;
    BSTObjectArenaScrapAllocBase();
};
namespace {
    struct Arena : BSTObjectArenaScrapAllocBase {
        void* m_head;
        void** m_tail;
        void* m_a;
        void* m_b;
        void* m_c;
        void* m_d;
        unsigned int m_count;
        Arena();
    };
    Arena::Arena() : m_head(0) {
        m_tail = &m_head; m_a = 0; m_b = 0; m_c = 0; m_d = 0; m_count = 0;
    }

    struct CollectedObjectData {
        Arena m_a0, m_a1, m_a2;
        CollectedObjectData();
    };
    CollectedObjectData::CollectedObjectData() {}
}
}   // namespace f4m_1403d3970

// @f4 0x1403d3a90
namespace f4m_1403d3a90 {
extern void* DAT_142c87358[];
void FUN_140434f60(void* apThis);

void** FUN_1403d3a90(void** apThis)
{
	*apThis = DAT_142c87358;
	FUN_140434f60(apThis);
	return apThis;
}
}   // namespace f4m_1403d3a90

// @f4 0x1403d3ea0
namespace f4m_1403d3ea0 {
uint64_t FUN_1403d6de0(uint64_t, uint64_t);

uint64_t FUN_1403d3ea0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_1403d6de0(arg1, value3);
    return arg1;
}
}   // namespace f4m_1403d3ea0

// @f4 0x1403d3fa0
namespace f4m_1403d3fa0 {
struct Actor;  // Actor
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1403d3fa0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void ActorPtrArrayScrap::FUN_1403d3fa0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1403d3fa0

// @f4 0x1403d3fe0
namespace f4m_1403d3fe0 {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::BSScrapArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1403d3fe0
