// src/f4staging/f4blk_1424f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424fb0e0
namespace f4m_1424fb0e0 {
extern long DAT_145c08e70;

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();

    long m_uiRefCount;
};

struct BSNavmeshCoverEdge
{
    uint8_t data[8];
};

class CoverEdgeStorage
{
public:
    CoverEdgeStorage()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSNavmeshObstacleCoverData : public NiRefObject
{
public:
    BSNavmeshObstacleCoverData();
    virtual ~BSNavmeshObstacleCoverData();

    CoverEdgeStorage CoverEdgeArray;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1424fb0e0
BSNavmeshObstacleCoverData::BSNavmeshObstacleCoverData() : uiFlags(0)
{
}
}   // namespace f4m_1424fb0e0

// @f4 0x1424fb1b0
namespace f4m_1424fb1b0 {
// Records an entry of the given kind: marks the kind's bit in the mask (+0x28) and appends the 8-byte value to the
// entry array (+0x10). Real names unknown.

class EntryArray1424fb1b0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(void* const& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
        if (index != (uint32_t)-1)
            ::new ((void*)&((void**)data)[index]) (void*)(value);
    }
};

struct Recorder1424fb1b0
{
    void Record(uint32_t kind, void* const& value);

    char unk00[0x10];
    EntryArray1424fb1b0 entries;   // 10
    uint32_t kindMask;             // 28
};

void Recorder1424fb1b0::Record(uint32_t kind, void* const& value)
{
    kindMask |= 1 << kind;
    entries.push_back(value);
}
}   // namespace f4m_1424fb1b0

// @f4 0x1424fb230
namespace f4m_1424fb230 {
struct Object_1424fb230
{
    uint64_t* FUN_1424fb230(uint32_t index) const;

    uint8_t unk00[0x10];
    uint64_t* items; // 0x10
};

// The address of the item at the index.
uint64_t* Object_1424fb230::FUN_1424fb230(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424fb230

// @f4 0x1424fb380
namespace f4m_1424fb380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1424fb380(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1424fb380

// @f4 0x1424fb3c0
namespace f4m_1424fb3c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_14302fc80[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

void* FUN_1424fb3c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302fc80;
    if ((&apArg1->m10)[0] != 0)
    {
        FUN_141b111f0(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    FUN_141b10fc0(&apArg1->m20);
    FUN_141b11250(&apArg1->m10);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_1424fb3c0

// @f4 0x1424fb460
namespace f4m_1424fb460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_1424faea0(void*, int);

void* FUN_1424fb460(void* apArg1, int apArg2)
{
    FUN_1424faea0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1424fb460

// @f4 0x1424fb4c0
namespace f4m_1424fb4c0 {
void FUN_142488da0(void* object);

// Runs FUN_142488da0 on the object, then clears its pointer at +0x30 and its flags byte at +0x2B; returns the object.
char* FUN_1424fb4c0(char* object)
{
    FUN_142488da0(object);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = 0;
    return object;
}
}   // namespace f4m_1424fb4c0

// @f4 0x1424fb4f0
namespace f4m_1424fb4f0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void FUN_1424fb4f0();
};

void FUN_1424891c0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1424fb4f0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1424891c0(this);
}
}   // namespace f4m_1424fb4f0

// @f4 0x1424fb530
namespace f4m_1424fb530 {
struct Counted_1424fb530 {
    void* vtable;
    volatile long refCount;
};

void FUN_142488de0(void* object, const void* source);

// Copies the common part (FUN_142488de0) and the reference-counted pointer at +0x30, adding a reference; returns the
// object.
char* FUN_1424fb530(char* object, const char* source)
{
    FUN_142488de0(object, source);
    *reinterpret_cast<Counted_1424fb530**>(object + 0x30) = *reinterpret_cast<Counted_1424fb530* const*>(source + 0x30);
    if (*reinterpret_cast<Counted_1424fb530* const*>(source + 0x30)) {
        _InterlockedIncrement(&(*reinterpret_cast<Counted_1424fb530* const*>(source + 0x30))->refCount);
    }
    return object;
}
}   // namespace f4m_1424fb530

// @f4 0x1424fb570
namespace f4m_1424fb570 {
extern "C" void FUN_142488de0(void* self);
extern "C" bool FUN_142489a90(void* self);

extern "C" void* FUN_1424fb570(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_142488de0(p);
    *reinterpret_cast<uint64_t*>(p + 0x30) = 0;
    uint8_t value = 2;
    bool result = FUN_142489a90(p);
    if (result) {
        value = 3;
    }
    p[0x2b] = value;
    return self;
}
}   // namespace f4m_1424fb570

// @f4 0x1424fb5c0
namespace f4m_1424fb5c0 {
extern "C" void FUN_142488da0(void* self);
extern "C" void FUN_142489280(void* self, void* src);

struct Cls_1424fb5c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[0x1f];
    uint8_t unk2b;
    uint8_t unk2c[0x4];
    void* unk30;
};

extern "C" Cls_1424fb5c0* FUN_1424fb5c0(Cls_1424fb5c0* self, void* src)
{
    FUN_142488da0(self);
    self->unk30 = nullptr;
    if (src != nullptr) {
        self->unk2b = 1;
        FUN_142489280(self, src);
        self->unk00 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 4);
        self->unk04 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
        self->unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0xc);
    }
    return self;
}
}   // namespace f4m_1424fb5c0

// @f4 0x1424fb620
namespace f4m_1424fb620 {
extern "C" {
void FUN_142488de0(void* object, const void* location, const void* door);
void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0efd0(void* pool, uint64_t size, uint32_t flags, bool clear);
bool FUN_142489a90(void* object);
void* FUN_142534da0(void* block, const void* door);
}

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

class BSPathingDoor;

template<class T, class R>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSPathingLocation
{
public:
    uint8_t pad00[40];
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

class MovementMessage;

class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;
    uint8_t pad30[8];
    BSTSmartPointer<MovementMessage, int> spActionAtNode;

    BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor);
};

// src: PC_PDB_2019 0x1424fb620
BSVirtualPathingNode::BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor)
{
    FUN_142488de0(this, &arLocation, &aspDoor);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* block = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (block)
        block = FUN_142534da0(block, &aspDoor);
    *(void**)((uint8_t*)this + 0x30) = block;
    if (block)
        _InterlockedIncrement((long*)((uint8_t*)block + 8));
    bool resolved = FUN_142489a90(this);
    uint8_t flags = 6;
    if (resolved)
        flags = 7;
    Location.uiClientData = flags;
}
}   // namespace f4m_1424fb620

// @f4 0x1424fb6c0
namespace f4m_1424fb6c0 {
struct MemoryManager;
struct Door;
struct DoorHandle;

struct DoorMessage
{
    const void* dispatchTable;
    volatile long references;
    void* door;
    const char* command;
};

struct Position
{
    float x;
    float y;
    float z;

    void CopyFrom(const Position& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct DoorRequest
{
    Position position;
    Door* target;
    void* targetNode;
    void* targetReference;
    uint16_t targetIndex;
    uint8_t flags;
    uint8_t mode;
    DoorMessage* message;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
DoorMessage* FUN_142534da0(void* storage, const DoorHandle* handle);
DoorRequest* FUN_142488da0(DoorRequest* request);
void FUN_142489280(DoorRequest* request, Door* target);

inline void* AllocateDoorMessage()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, sizeof(DoorMessage), 0, false);
}

DoorRequest* FUN_1424fb6c0(DoorRequest* request, Door* target,
                           const Position* position, const DoorHandle* handle)
{
    FUN_142488da0(request);
    void* storage = AllocateDoorMessage();
    DoorMessage* message = storage ? FUN_142534da0(storage, handle) : 0;
    request->message = message;
    if (message)
        _InterlockedIncrement(&message->references);

    uint8_t mode = 6;
    if (target)
    {
        mode = 7;
        FUN_142489280(request, target);
    }
    request->position.CopyFrom(*position);
    request->mode = mode;
    return request;
}
}   // namespace f4m_1424fb6c0

// @f4 0x1424fb780
namespace f4m_1424fb780 {
// A position in the world.  src: reasoned name
struct Vec3 {
    int32_t x;  // +0x00
    int32_t y;  // +0x04
    int32_t z;  // +0x08
};

// An entry that keeps a position, a state code and an optional link.  src: reasoned name
struct Entry {
    Vec3 position;          // +0x00
    char pad0c[0x2b - 0x0c];
    volatile uint8_t state; // +0x2b
    char pad2c[0x30 - 0x2c];
    void* link;             // +0x30
};

extern "C" void FUN_142488da0(Entry* self);
extern "C" void FUN_142489280(Entry* self, void* target);

// Builds an entry from a position and an optional link.  src: reasoned name
Entry* FUN_1424fb780(Entry* self, const Vec3* position, void* target)
{
    FUN_142488da0(self);

    self->link = NULL;

    uint8_t state = 2;
    if (target != NULL) {
        state = 3;
        FUN_142489280(self, target);
    }

    self->position.x = position->x;
    self->position.y = position->y;
    self->position.z = position->z;
    self->state = state;

    return self;
}
}   // namespace f4m_1424fb780

// @f4 0x1424fb800
namespace f4m_1424fb800 {
void FUN_142488de0(void* object, const void* source);

// Copies the common part from the source with FUN_142488de0, clears the pointer at +0x30 and stores the flags byte at
// +0x2B; returns the object.
char* FUN_1424fb800(char* object, const void* source, char flags)
{
    FUN_142488de0(object, source);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = flags;
    return object;
}
}   // namespace f4m_1424fb800

// @f4 0x1424fb840
namespace f4m_1424fb840 {
void FUN_14248b130(void* object, void* target);
void FUN_140f2fae0(void* target, void* member);

// Runs FUN_14248b130 for the object and the target, then FUN_140f2fae0 on the target with the object's member at +0x30.
void FUN_1424fb840(char* object, void* target)
{
    FUN_14248b130(object, target);
    FUN_140f2fae0(target, object + 0x30);
}
}   // namespace f4m_1424fb840

// @f4 0x1424fb880
namespace f4m_1424fb880 {
// Runs the setup step shared by both paths.  src: reasoned name
extern "C" void FUN_14248b260(void* self, void* object);

// The table of the object being configured.  src: reasoned name
struct ObjectVTable {
    void* unknown[4];
    void (*SetValue)(void* object, int32_t value);  // 0x20
};

// The object being configured.  src: reasoned name
struct ConfigObject {
    ObjectVTable* vtable;  // 0x00
};

// The optional helper object.  src: reasoned name
struct HelperVTable {
    void* unknown[2];
    int32_t (*GetValue)(void* helper);          // 0x10
    void (*Apply)(void* helper, void* object);  // 0x18
};

// The helper object.  src: reasoned name
struct Helper {
    HelperVTable* vtable;  // 0x00
};

// The owner of the optional helper.  src: reasoned name
struct Owner {
    uint8_t pad00[0x30];
    Helper* helper;  // 0x30
};

// Configures the object from the helper when one is present.
// src: reasoned name
void Owner_Configure(Owner* self, ConfigObject* object)
{
    FUN_14248b260(self, object);

    if (self->helper != NULL) {
        int32_t value = self->helper->vtable->GetValue(self->helper);
        object->vtable->SetValue(object, value);
        self->helper->vtable->Apply(self->helper, object);
    } else {
        object->vtable->SetValue(object, 0);
    }
}
}   // namespace f4m_1424fb880

// @f4 0x1424fb8f0
namespace f4m_1424fb8f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    Object3* spActionAtNode;
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* spActionAtNode;
};

struct Object3
{
    uint8_t pad0[0x8];
    int refCount;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_142488de0(Object2*, Object*);
__forceinline void Help_1(Object2*& result2, Object3*& action)
{
    (&result2->spActionAtNode)[0] = action;
    if (0 != action)
    {
        _InterlockedIncrement((long*)&action->refCount);
    }
}

Object2* FUN_1424fb8f0(Object* apArg1)
{
    Object2* ret_p2;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result2 = (Object2*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (result2 != 0)
    {
        FUN_142488de0(result2, apArg1);
        Help_1(result2, ((&apArg1->spActionAtNode)[0]));
        { ret_p2 = result2; goto exit_p2;
        }
        return result2;
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1424fb8f0

// @f4 0x1424fb990
namespace f4m_1424fb990 {
void FUN_1424891f0(void* object);
bool FUN_142489a90(void* object);

// Runs FUN_1424891f0, then rebuilds the flags byte at +0x2B: bit 1 always, bit 0 when FUN_142489a90 answers true.
void FUN_1424fb990(char* object)
{
    char flags = object[0x2B];
    FUN_1424891f0(object);
    flags |= 2;
    if (FUN_142489a90(object)) {
        flags |= 1;
    }
    object[0x2B] = flags;
}
}   // namespace f4m_1424fb990

// @f4 0x1424fb9d0
namespace f4m_1424fb9d0 {
bool FUN_142489a90(void* object);

// Sets bit 0 of the byte at +0x2B once FUN_142489a90 answers true for the object; skips the test when it is set.
void FUN_1424fb9d0(char* object)
{
    if (!(object[0x2B] & 1) && FUN_142489a90(object)) {
        object[0x2B] |= 1;
    }
}
}   // namespace f4m_1424fb9d0

// @f4 0x1424fba00
namespace f4m_1424fba00 {
struct Source_1424fba00 {
    virtual void Unused0();
    virtual void Unused1();
    virtual uint32_t GetId();
};

uint32_t FUN_142534e90();

// Answers whether the source held at +0x30 reports the same id as FUN_142534e90.
bool FUN_1424fba00(char* object)
{
    Source_1424fba00* source = *reinterpret_cast<Source_1424fba00**>(object + 0x30);
    if (source) {
        uint32_t id = source->GetId();
        if (id == FUN_142534e90()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424fba00

// @f4 0x1424fba40
namespace f4m_1424fba40 {
struct Counted_1424fba40 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Hands out the reference-counted object held at +0x30: assigns it to *out (a reference taken, the old one released)
// and answers true; answers false when there is none.
bool FUN_1424fba40(char* object, Counted_1424fba40** out)
{
    Counted_1424fba40* held = *reinterpret_cast<Counted_1424fba40**>(object + 0x30);
    if (held) {
        Counted_1424fba40* old = *out;
        if (held != old) {
            _InterlockedIncrement(&held->refCount);
            *out = held;
            if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                old->DeletingDestructor(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424fba40

// @f4 0x1424fba90
namespace f4m_1424fba90 {
extern "C" void FUN_1424fd450(void* self);

// The navmesh search's own virtual table.  src: RTTI (class key)
extern "C" uint8_t DAT_14302fcd8[];

// The navmesh search object: vtable first, then the zero-initialized tail members.  src: reasoned name
struct NavmeshInfoSearch {
    void* vtable;        // 0x00
    char pad08[0x208];
    void* field210;      // 0x210
    char pad218[0x10];
    void* field228;      // 0x228
    void* field230;      // 0x230
    char pad238[4];
    uint16_t field23c;   // 0x23c
    uint8_t field23e;    // 0x23e
};

// Initializes the base class, installs the vtable and clears the tail members.  src: reasoned name
NavmeshInfoSearch* NavmeshInfoSearch_Init(NavmeshInfoSearch* self)
{
    FUN_1424fd450(self);
    self->vtable = DAT_14302fcd8;
    self->field210 = NULL;
    self->field228 = NULL;
    self->field230 = NULL;
    self->field23c = 0;
    self->field23e = 0;
    return self;
}
}   // namespace f4m_1424fba90

// @f4 0x1424fbae0
namespace f4m_1424fbae0 {
struct DispatchObject1424fbae0 { const void* dispatch; };
extern const char DAT_14302fcd8[];
void FUN_1424fd7d0(DispatchObject1424fbae0* self);

void FUN_1424fbae0(DispatchObject1424fbae0* self)
{
    self->dispatch = DAT_14302fcd8;
    FUN_1424fd7d0(self);
}
}   // namespace f4m_1424fbae0
