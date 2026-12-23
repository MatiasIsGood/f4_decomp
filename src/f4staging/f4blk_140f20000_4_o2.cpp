// src/f4staging/f4blk_140f20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>

// @f4 0x140f24070
namespace f4m_140f24070 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_140f24070(Arg* first, Arg* second);
};

void FUN_140f242c0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_140f24070(Arg* first, Arg* second)
{
    FUN_140f242c0(&member, first, &second);
    return true;
}
}   // namespace f4m_140f24070

// @f4 0x140f24090
namespace f4m_140f24090 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_140f24170(void* table, void* entries, uint32_t hash, void* entry);

void FUN_140f24090(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_140f24170(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_140f24090

// @f4 0x140f24170
namespace f4m_140f24170 {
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

extern ScatterEntry* FUN_140f23e70(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140f24170(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140f23e70(table, entries);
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
}   // namespace f4m_140f24170

// @f4 0x140f242c0
namespace f4m_140f242c0 {
void FUN_141b107a0(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool FUN_140f23140(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void FUN_140f24090(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_140f242c0(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	FUN_141b107a0(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!FUN_140f23140(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		FUN_140f24090(a_map);
	}
}
}   // namespace f4m_140f242c0

// @f4 0x140f24450
namespace f4m_140f24450 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f24450(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f24450

// @f4 0x140f244a0
namespace f4m_140f244a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f244a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f244a0

// @f4 0x140f244f0
namespace f4m_140f244f0 {
extern const void* const DAT_142d47298[];
extern const void* const DAT_142d472b0[];

// src: RTTI
struct CharacterCollisionHandler
{
    const void* const* vtable;  
    uint8_t unk08;              
    uint8_t unk09;              
    uint8_t unk0a;              
};

extern CharacterCollisionHandler* DAT_145ad2f70;
extern CharacterCollisionHandler* DAT_145aa4720;

CharacterCollisionHandler* FUN_140f244f0(CharacterCollisionHandler* object)
{
    uint8_t* first = &object->unk08;
    DAT_145ad2f70 = first ? (CharacterCollisionHandler*)(first - 8) : 0;
    object->vtable = DAT_142d47298;

    uint8_t* second = &object->unk09;
    DAT_145aa4720 = second ? (CharacterCollisionHandler*)(second - 9) : 0;
    object->unk0a = 1;
    object->vtable = DAT_142d472b0;
    return object;
}
}   // namespace f4m_140f244f0

// @f4 0x140f24560
namespace f4m_140f24560 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145aa4720;
extern unsigned __int64 DAT_145ad2f70;
extern void* DAT_142d47298[];

void FUN_140f24560(Object* apThis)
{
	DAT_145aa4720 = 0;
	apThis->pVtable = DAT_142d47298;
	DAT_145ad2f70 = 0;
}
}   // namespace f4m_140f24560

// @f4 0x140f24730
namespace f4m_140f24730 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f24730(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f24730

// @f4 0x140f247b0
namespace f4m_140f247b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f247b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f247b0

// @f4 0x140f24840
namespace f4m_140f24840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f24840(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f24840

// @f4 0x140f24860
namespace f4m_140f24860 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f24860(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f24860

// @f4 0x140f248b0
namespace f4m_140f248b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f248b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f248b0

// @f4 0x140f24900
namespace f4m_140f24900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f24900(ManagedObject* const& object)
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
}   // namespace f4m_140f24900

// @f4 0x140f24b00
namespace f4m_140f24b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d47298[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145aa4720;
extern void* DAT_145ad2f70;
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140f24b00(Object* apArg1, unsigned char apArg2)
{
    DAT_145aa4720 = 0;
    apArg1->m0 = DAT_142d47298;
    DAT_145ad2f70 = 0;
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
}   // namespace f4m_140f24b00

// @f4 0x140f24b60
namespace f4m_140f24b60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d47298[];
extern char* DAT_145ad2f70;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140f24b60(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d47298;
    DAT_145ad2f70 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140f24b60

// @f4 0x140f24c70
namespace f4m_140f24c70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f24c70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f24c70

// @f4 0x140f24cc0
namespace f4m_140f24cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f24cc0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f24cc0

// @f4 0x140f24d10
namespace f4m_140f24d10 {
class IMovementAvoidanceManager;
class MovementAvoidanceManager;

extern IMovementAvoidanceManager* DAT_145ad2fc0;    // IMovementAvoidanceManager* pInstanceS
extern MovementAvoidanceManager* DAT_145a6bd98;     // MovementAvoidanceManager* pinstanceS

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() throw();
};

struct AvoidanceLock_140f24d10 : BSSpinLock
{
    AvoidanceLock_140f24d10() throw() { owningThread = 0; lockCount = 0; }
};

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class IMovementAvoidanceManager : public BSTSingletonSDM<IMovementAvoidanceManager>
{
public:
    IMovementAvoidanceManager() throw() {}
    virtual ~IMovementAvoidanceManager();
};

class MovementAvoidanceManager : public IMovementAvoidanceManager, public BSTSingletonSDM<MovementAvoidanceManager>
{
public:
    MovementAvoidanceManager();
    virtual ~MovementAvoidanceManager();

    struct AvoidanceData { char pad[0x10]; };
    struct Actors : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
    {
        Actors() throw() {}
    };

    AvoidanceLock_140f24d10 Lock;   // 0x0c
    Actors HighActors;      // 0x18
};

template <>
inline BSTSingletonSDM<IMovementAvoidanceManager>::BSTSingletonSDM() throw()
{
    DAT_145ad2fc0 = static_cast<IMovementAvoidanceManager*>(this);
}

template <>
inline BSTSingletonSDM<MovementAvoidanceManager>::BSTSingletonSDM() throw()
{
    DAT_145a6bd98 = static_cast<MovementAvoidanceManager*>(this);
}

// src: PC_PDB_2019 0x140f24d10
MovementAvoidanceManager::MovementAvoidanceManager()
{
}
}   // namespace f4m_140f24d10

// @f4 0x140f24da0
namespace f4m_140f24da0 {
extern void* DAT_145a6bd98;
extern void* DAT_145ad2fc0;

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Array_140f24da0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_140f24da0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager() throw()
    {
        DAT_145ad2fc0 = 0;
    }
};

class MovementAvoidanceBase_140f24da0 : public IMovementAvoidanceManager
{
public:
    virtual ~MovementAvoidanceBase_140f24da0() throw()
    {
        DAT_145a6bd98 = 0;
    }
};

class MovementAvoidanceManager : public MovementAvoidanceBase_140f24da0
{
public:
    virtual ~MovementAvoidanceManager() throw();

    char pad08[0x10];
    Array_140f24da0 items;      // 0x18
};

MovementAvoidanceManager::~MovementAvoidanceManager() throw()
{
}
}   // namespace f4m_140f24da0

// @f4 0x140f24e20
namespace f4m_140f24e20 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_1458cee98[];
extern unsigned char DAT_145aa4390[];
void FUN_1400244d0(__int64, int);
void FUN_140f26060(__int64, __int64);
unsigned char FUN_140f26960(__int64, __int64);
void FUN_141b10d00(__int64);
void FUN_141b10d50(__int64, __int64, int, int);
void FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);

void FUN_140f24e20(__int64 a0)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    unsigned int v1024;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1042;
    __int64 v1043;
    unsigned int v1044;
    __int64 v_lh2;
    unsigned char v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned int v1049;
    int v_lh0;
    __int64 v1050;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    int v_lh1;
    __int64 v1079;
    __int64 v1080;
    unsigned int v1081;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1110;
    unsigned int v1111;
    __int64 v1112;
    __int64 v1126;
    __int64 t19;
    int v_w_rax;
    __int64 t23;
    int t25;
    v1005 = (__int64)((__int64)(*(__int64*)DAT_1458cee98));
    v1006 = (unsigned int)((unsigned int)0);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (unsigned int)(*(int*)((char*)(v1005) + 32));
    v1009 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1006);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1006));
    FUN_141b10d00((__int64)(v1009));
    v1023 = (__int64)((__int64)DAT_142c49db8);
    v1024 = (unsigned int)(v1008 + (unsigned int)1);
    v1025 = (unsigned int)((unsigned int)(v1006) + (unsigned int)44);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1026 = (__int64)((__int64)&lframe + (__int64)16);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1026);
    FUN_141b10d50((__int64)(v1028), (__int64)(v1027), (int)((int)(v1024)), (int)((int)(v1025)));
    v1042 = (__int64)((__int64)(*(__int64*)DAT_1458cee98));
    v1043 = (__int64)((__int64)&lframe + (__int64)16);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v1044 = (unsigned int)((unsigned int)(v1006));
    v_lh2 = (__int64)(v1043);
    v1045 = (unsigned char)((unsigned char)1);
    if ((unsigned int)*(int*)((char*)(v1042) + 80) > v1044) {
        L140f24ea0:;
        if (v1045 != (unsigned char)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1042) + 64));
            v1047 = (unsigned int)(v1044);
            v1048 = (__int64)((__int64)&v_lh0);
            v1049 = (unsigned int)(*(int*)((char*)(v1046) + (v1047)*4));
            v_lh0 = (int)(v1049);
            v1050 = (__int64)((__int64)&v_lh2);
            v1045 = (unsigned char)FUN_140f26960((__int64)(v1050), (__int64)(v1048));
            v1044 = (unsigned int)(v1044 + (unsigned int)1);
            if (v1044 < (unsigned int)*(int*)((char*)(v1042) + 80)) goto L140f24ea0;
        }
    }
    v1063 = (unsigned int)((int)(*(int*)DAT_145aa4390));
    v1064 = (__int64)((__int64)&v_lh1);
    v1065 = (__int64)((__int64)&v_lh2);
    v_lh1 = (int)(v1063);
    FUN_140f26960((__int64)(v1065), (__int64)(v1064));
    v1079 = (__int64)(v1007 + (__int64)12);
    v1080 = (__int64)(v1079);
    v1081 = (unsigned int)((unsigned int)0);
    FUN_1400244d0((__int64)(v1080), (int)((int)(v1081)));
    v1095 = (__int64)(v1007 + (__int64)24);
    v1096 = (__int64)((__int64)&lframe + (__int64)16);
    FUN_140f26060((__int64)(v1096), (__int64)(v1095));
    if (v1079 != (__int64)0) {
        v1110 = (unsigned int)(*(int*)((char*)(v1079) + 4));
        v1111 = (unsigned int)(v1110 + (unsigned int)(-1));
        if (v1111 == (unsigned int)0) {
            *(int*)((char*)(v1079)) = (int)((unsigned int)(v1006));
            _mm_mfence();
            t19 = (__int64)((__int64)&*(int*)((char*)(v1079) + 4));
            v_w_rax = (int)_InterlockedCompareExchange((long*)(t19), (long)((int)(v1006)), (long)((int)(v1110)));
            goto L140f24f21;
        }
        t23 = (__int64)((__int64)&*(int*)((char*)(v1079) + 4));
        t25 = (int)_InterlockedDecrement((long*)(t23));
    }
    L140f24f21:;
    if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1006) {
        v1112 = (__int64)((__int64)&lframe + (__int64)16);
        FUN_141b114b0((__int64)(v1112));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1006));
    }
    v1126 = (__int64)((__int64)&lframe + (__int64)40);
    FUN_141b10fc0((__int64)(v1126));
    return;
}
}   // namespace f4m_140f24e20
