// src/f4staging/f4blk_141240000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141248090
namespace f4m_141248090 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141248090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141248090

// @f4 0x141248110
namespace f4m_141248110 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141248110(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141248110

// @f4 0x1412481a0
namespace f4m_1412481a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412481a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412481a0

// @f4 0x1412481c0
namespace f4m_1412481c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412481c0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412481c0

// @f4 0x141248210
namespace f4m_141248210 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141248210 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141248210 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141248210* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141248210* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141248210(void* context, Entry141248210** item)
{
    EntryManager141248210* manager = DAT_1438ccfd0;
    Entry141248210* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141248210

// @f4 0x141248260
namespace f4m_141248260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141248260(ManagedObject* const& object)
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
}   // namespace f4m_141248260

// @f4 0x1412482c0
namespace f4m_1412482c0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d07a38;
extern "C" void* DAT_142c5fba8;

struct RefCounted_14083d2a0 {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState_14083d2a0 {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted_14083d2a0* unkE0;
};

extern "C" void FUN_1412482c0(ThirdPersonState_14083d2a0* self)
{
    self->vtable = &DAT_142d07a38;
    RefCounted_14083d2a0* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_14083d2a0*)>(ref->vtable[1])(ref);
        }
    }
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_1412482c0

// @f4 0x141248310
namespace f4m_141248310 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Reference-counted scene object (NiRefObject: count at 0x08, slot 1 deletes it).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long refCount;  // 0x08
};

// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { FUN_141b41e60(this); }
    static void FUN_141b41e60(BSFixedString* string) throw();
};

// Receives input events.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    bool inputEventHandlingEnabled;  // 0x08
};

// Base camera state.
class TESCameraState : public BSInputEventUser
{
public:
    uint8_t unk10[0xc8 - 0x10];
};

// Third-person camera state.
class ThirdPersonState : public TESCameraState
{
public:
    ~ThirdPersonState() throw()
    {
        NiRefObject* object = node;
        if (object && !_InterlockedDecrement(&object->refCount))
            object->DeleteThis();
    }

    BSFixedString name;     // 0xc8
    uint8_t unkd0[0x10];
    NiRefObject* node;      // 0xe0
};

// Camera state while riding a horse.
class HorseCameraState : public ThirdPersonState
{
public:
    HorseCameraState* FUN_141248310(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
HorseCameraState* HorseCameraState::FUN_141248310(uint32_t flags)
{
    this->HorseCameraState::~HorseCameraState();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141248310

// @f4 0x141248420
namespace f4m_141248420 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141248420(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141248420

// @f4 0x141248470
namespace f4m_141248470 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141248470(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141248470

// @f4 0x1412484c0
namespace f4m_1412484c0 {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FUN_1412484c0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FUN_1412484c0()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace f4m_1412484c0

// @f4 0x1412484e0
namespace f4m_1412484e0 {
extern void* DAT_145aa4388;
void FUN_140ea0cc0(void*, unsigned char);

void FUN_1412484e0()
{
    FUN_140ea0cc0(DAT_145aa4388, 1);
}
}   // namespace f4m_1412484e0

// @f4 0x141248650
namespace f4m_141248650 {
struct NiMatrix33_141248650
{
    float m[3][3];
};

struct Transform_141248650
{
    NiMatrix33_141248650 rotate;
    NiPoint3 translate;
};

struct Node_141248650
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Transform_141248650* transform;   
};

extern uint32_t DAT_143848c00;
extern uint32_t DAT_143848c04;
extern uint32_t DAT_143848c08;
extern uint32_t DAT_143848c0c;

void FUN_141ba94c0(NiMatrix33_141248650* out, const Transform_141248650* transform);

void FUN_141248650(Node_141248650* node, NiMatrix33_141248650* out)
{
    Transform_141248650* transform = node->transform;
    if (transform != 0)
    {
        FUN_141ba94c0(out, (const Transform_141248650*)((uint8_t*)transform + 0x70));
        return;
    }

    uint32_t* dst = (uint32_t*)out;
    dst[0] = DAT_143848c00;
    dst[1] = DAT_143848c04;
    dst[2] = DAT_143848c08;
    dst[3] = DAT_143848c0c;
}
}   // namespace f4m_141248650

// @f4 0x1412486a0
namespace f4m_1412486a0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412486a0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0xA0));
        *reinterpret_cast<uint32_t*>(arg1) = value5;
        uint32_t value6 = *reinterpret_cast<uint32_t*>((value1 + 0xA4));
        *reinterpret_cast<uint32_t*>((arg1 + 0x4)) = value6;
        uint32_t value7 = *reinterpret_cast<uint32_t*>((value1 + 0xA8));
        *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = value7;
        return;
    }
    float value2 = DAT_145c08da0;
    *reinterpret_cast<float*>(arg1) = value2;
    float value3 = DAT_145c08da4;
    *reinterpret_cast<float*>((arg1 + 0x4)) = value3;
    float value4 = DAT_145c08da8;
    *reinterpret_cast<float*>((arg1 + 0x8)) = value4;
}
}   // namespace f4m_1412486a0

// @f4 0x141248700
namespace f4m_141248700 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141248700(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141248700

// @f4 0x141248710
namespace f4m_141248710 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141248710(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141248710

// @f4 0x141248790
namespace f4m_141248790 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141248790(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141248790

// @f4 0x141248820
namespace f4m_141248820 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141248820(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141248820

// @f4 0x141248840
namespace f4m_141248840 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141248840(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141248840

// @f4 0x141248890
namespace f4m_141248890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141248890(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141248890

// @f4 0x1412488e0
namespace f4m_1412488e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412488e0(ManagedObject* const& object)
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
}   // namespace f4m_1412488e0

// @f4 0x1412489b0
namespace f4m_1412489b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412489b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412489b0

// @f4 0x141248a00
namespace f4m_141248a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141248a00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141248a00
