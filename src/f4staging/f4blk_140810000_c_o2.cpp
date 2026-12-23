// src/f4staging/f4blk_140810000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14081c080
namespace f4m_14081c080 {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader_14081c080 : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 FUN_14081c080();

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
QueuePosition2A00 ChunkedQueue2A00Reader_14081c080::FUN_14081c080()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace f4m_14081c080

// @f4 0x14081c330
namespace f4m_14081c330 {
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
bool FUN_14081c330(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081c330

// @f4 0x14081c380
namespace f4m_14081c380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14081c380(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14081c380

// @f4 0x14081c3d0
namespace f4m_14081c3d0 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};
extern void* DAT_142d05d28[];
void FUN_14171ea20(Object* apThis);

Object* FUN_14081c3d0(Object* apThis)
{
	FUN_14171ea20(apThis);
	apThis->pVtable = DAT_142d05d28;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14081c3d0

// @f4 0x14081c420
namespace f4m_14081c420 {
struct Resource;

struct TypedObject
{
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x9d];
    Resource* resource;
};

struct SceneNode
{
    uint8_t unk00[0x380];
    TypedObject* object;
};

struct Holder
{
    uint8_t unk00[0x30];
    SceneNode* node;
};

struct Parent
{
    uint8_t unk00[0x80];
    Holder* holder;
};

struct Source
{
    Parent* parent;
    Holder* holder;
};

struct Description
{
    uint16_t unk00;
    uint16_t value;
};

struct ResourceBinding
{
    uint8_t unk00[8];
    uint32_t value;
    uint8_t unk0c[4];
    void* handle;

    bool FUN_14081c420(Source* source);
};

Description* FUN_140d961b0(TypedObject* object, void** scratch);
void* FUN_1403b49a0(Resource* resource);

// Looks up the typed object reachable from the source and loads its description value and resource handle.
bool ResourceBinding::FUN_14081c420(Source* source)
{
    bool result = false;
    Holder* holder = source->holder ? source->holder : source->parent->holder;
    if (holder)
    {
        SceneNode* node = holder->node;
        if (node)
        {
            TypedObject* object = node->object;
            if (object)
            {
                TypedObject* typed = object->type == 0x41 ? object : 0;
                if (typed)
                {
                    void* scratch;
                    Resource* resource = typed->resource;
                    value = FUN_140d961b0(typed, &scratch)->value;
                    if (resource)
                    {
                        handle = FUN_1403b49a0(resource);
                        if (handle)
                        {
                            result = true;
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14081c420

// @f4 0x14081c4f0
namespace f4m_14081c4f0 {
// The limb IK modifier utility's virtual table.
extern const void* const DAT_142d05d38[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct BSLimbIKModifierUtility
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern BSLimbIKModifierUtility* DAT_145a58620;

void FUN_14171ea60(UtilityBase* base);

BSLimbIKModifierUtility* FUN_14081c4f0(BSLimbIKModifierUtility* object)
{
    FUN_14171ea60(&object->base);
    UtilityPart* part = &object->part;
    DAT_145a58620 = part ? (BSLimbIKModifierUtility*)(part - 1) : 0;
    object->base.vtable = DAT_142d05d38;
    return object;
}
}   // namespace f4m_14081c4f0

// @f4 0x14081c570
namespace f4m_14081c570 {
extern float DAT_14374c198;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_14081c570()
{
    return DAT_14374c198;
}
}   // namespace f4m_14081c570

// @f4 0x14081c580
namespace f4m_14081c580 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for the cast-info base; its constructor is FUN_14171ea20.
class CastInfoBase_FUN_14171ea20
{
public:
    CastInfoBase_FUN_14171ea20() throw();
    virtual ~CastInfoBase_FUN_14171ea20();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);
};

// src: RTTI (vtable ??_7BSLimbIKModifierUtilityCastInfo@@6B@)
class BSLimbIKModifierUtilityCastInfo : public CastInfoBase_FUN_14171ea20
{
public:
    BSLimbIKModifierUtilityCastInfo() throw() : count(0), data(0) {}
    virtual ~BSLimbIKModifierUtilityCastInfo();

    uint32_t count;             // 0x08
    void* data;                 // 0x10
};

struct Status_14081c580
{
    explicit Status_14081c580(uint8_t code) : value(code) {}

    uint8_t value;
};

void FUN_14081c420(BSLimbIKModifierUtilityCastInfo* info, void* source);

// src: RTTI (BSLimbIKModifierUtility, virtual slot 2)
class BSLimbIKModifierUtility
{
public:
    Status_14081c580 FUN_14081c580(BSLimbIKModifierUtilityCastInfo** info, void* source);
};

// Creates the cast info for the source and returns status 0.
Status_14081c580 BSLimbIKModifierUtility::FUN_14081c580(BSLimbIKModifierUtilityCastInfo** info, void* source)
{
    BSLimbIKModifierUtilityCastInfo* created = new BSLimbIKModifierUtilityCastInfo;
    FUN_14081c420(created, source);
    *info = created;
    return Status_14081c580(0);
}
}   // namespace f4m_14081c580

// @f4 0x14081c8a0
namespace f4m_14081c8a0 {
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
bool FUN_14081c8a0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081c8a0

// @f4 0x14081c920
namespace f4m_14081c920 {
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
bool FUN_14081c920(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081c920

// @f4 0x14081c9f0
namespace f4m_14081c9f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14081c9f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14081c9f0

// @f4 0x14081ca40
namespace f4m_14081ca40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14081ca40(ManagedObject* const& object)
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
}   // namespace f4m_14081ca40

// @f4 0x14081cac0
namespace f4m_14081cac0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14081cac0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14081cac0

// @f4 0x14081cae0
namespace f4m_14081cae0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14081cae0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14081cae0

// @f4 0x14081cbc0
namespace f4m_14081cbc0 {
struct MemoryManager;
class BSLimbIKModifierUtility;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern BSLimbIKModifierUtility* DAT_145a58620; // the shared utility instance

void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, int32_t alignment) throw();
void FUN_14171ea80(BSLimbIKModifierUtility* utility) throw();

class BSLimbIKModifierUtility
{
public:
    virtual ~BSLimbIKModifierUtility() throw()
    {
        DAT_145a58620 = 0;
        FUN_14171ea80(this);
    }

    BSLimbIKModifierUtility* FUN_14081cbc0(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Scalar deleting destructor: tears the utility down and frees it when bit 0 of the flags is set.
BSLimbIKModifierUtility* BSLimbIKModifierUtility::FUN_14081cbc0(uint32_t flags)
{
    this->BSLimbIKModifierUtility::~BSLimbIKModifierUtility();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_14081cbc0

// @f4 0x14081cc30
namespace f4m_14081cc30 {
// The v stamped on this object.  src: RTTI (??_7BSLimbIKModifierUtilityCastInfo@@6B@)
extern "C" char DAT_142d05d28;
// The shared scrap heap and its one-time initialisation state.  src: reasoned name
// (the lazy singleton and heap helpers used across this family).
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void FUN_14171ea40(void* self);
extern "C" void FUN_141b0f450(void* heap, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* heap, void* self, uint32_t zero);

// BSLimbIKModifierUtilityCastInfo.  src: RTTI
struct BSLimbIKModifierUtilityCastInfo {
    void* vtable;
};

// Virtual slot 0 / construction: stamp the vtable, run the base set-up, and
// register with the scrap heap when the flags ask for it.  src: RTTI (slot 0)
void* FUN_14081cc30(BSLimbIKModifierUtilityCastInfo* self, uint32_t flags)
{
    self->vtable = &DAT_142d05d28;
    FUN_14171ea40(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14081cc30

// @f4 0x14081cd10
namespace f4m_14081cd10 {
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
bool FUN_14081cd10(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081cd10

// @f4 0x14081cd60
namespace f4m_14081cd60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14081cd60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14081cd60

// @f4 0x14081cdb0
namespace f4m_14081cdb0 {
// src: reasoned name. A counted object handed back through an out parameter (count at +8, deleted at zero).
class HandedBackObject {
public:
    virtual ~HandedBackObject();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. The object asked (virtual slot 4 fills a counted pointer).
class AskedForObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Get(HandedBackObject** result);  // 04 (reasoned name)
};

// src: reasoned name. Whether virtual slot 4 hands an object back; the object itself is released at once.
bool FUN_14081cdb0(AskedForObject* object)
{
    HandedBackObject* result = 0;
    bool found = object->Get(&result);
    HandedBackObject* held = result;
    if (held) {
        held->DecRef();
    }
    return found;
}
}   // namespace f4m_14081cdb0
