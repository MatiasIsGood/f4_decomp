// src/f4staging/f4blk_1412a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1412a8010
namespace f4m_1412a8010 {
struct Holder_1412a8010 {
    uint8_t unk00[0x18];
    uint64_t* data;
    uint32_t capacity;
    uint32_t unk24;
    BSTArrayBase base;
};

void FUN_1412a8010(Holder_1412a8010* obj, uint64_t val) {
    uint32_t size = obj->base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (obj->data[i] == val) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        uint32_t count = 1;
        uint32_t rem = size - (uint32_t)idx - 1;
        if (rem < count) {
            count = rem;
        }
        obj->base.MoveItems(obj->data, (uint32_t)idx, size - count, count, sizeof(uint64_t));
        obj->base.size--;
    }
}
}   // namespace f4m_1412a8010

// @f4 0x1412a8630
namespace f4m_1412a8630 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
    Object3* m38; // +0x38
    Object4* m40; // +0x40
    Object5* m48; // +0x48
    Object6* m50; // +0x50
    Object7* m58; // +0x58
    Object8* m60; // +0x60
    Object9* m68; // +0x68
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

struct Object8
{
    virtual void* vf0(int);
};

struct Object9
{
    virtual void* vf0(int);
};

void* FUN_1412a8010(Object*, void*);

void FUN_1412a8630(Object* apArg1)
{
    FUN_1412a8010(apArg1, apArg1->m30);
    FUN_1412a8010(apArg1, apArg1->m38);
    FUN_1412a8010(apArg1, apArg1->m40);
    FUN_1412a8010(apArg1, apArg1->m48);
    FUN_1412a8010(apArg1, apArg1->m50);
    FUN_1412a8010(apArg1, apArg1->m58);
    FUN_1412a8010(apArg1, apArg1->m60);
    FUN_1412a8010(apArg1, apArg1->m68);
    if (apArg1->m30 != 0)
    {
        apArg1->m30->vf0(1);
    }
    (&apArg1->m30)[0] = 0;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf0(0 + 1);
    }
    (&apArg1->m38)[0] = 0;
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf0(1);
    }
    (&apArg1->m40)[0] = 0;
    if (apArg1->m48 != 0)
    {
        apArg1->m48->vf0(1);
    }
    (&apArg1->m48)[0] = 0;
    if (apArg1->m50 != 0)
    {
        apArg1->m50->vf0(1);
    }
    (&apArg1->m50)[0] = 0;
    if (apArg1->m58 != 0)
    {
        apArg1->m58->vf0(1);
    }
    (&apArg1->m58)[0] = 0;
    if (apArg1->m60 != 0)
    {
        apArg1->m60->vf0(1);
    }
    (&apArg1->m60)[0] = 0;
    if (apArg1->m68 != 0)
    {
        apArg1->m68->vf0(1);
    }
    apArg1->m68 = 0;
}
}   // namespace f4m_1412a8630

// @f4 0x1412a8770
namespace f4m_1412a8770 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1412a8770(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412a8770

// @f4 0x1412a87a0
namespace f4m_1412a87a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1412a87a0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412a87a0

// @f4 0x1412a87e0
namespace f4m_1412a87e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1412a87e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1412a87e0

// @f4 0x1412a8810
namespace f4m_1412a8810 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1412a8810(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1412a8810

// @f4 0x1412a88e0
namespace f4m_1412a88e0 {
// src: PC_PDB_2019 0x1412a88e0

struct PipboyBlockState {
    char pad00[0x20];
    uint8_t value;
    uint8_t hasValue;
    char pad22[2];
    BSSpinLock lock;
};

struct OptionalBool {
    uint8_t value;
    uint8_t hasValue;
};

struct BlockPipboyEventLambda {
    PipboyBlockState* state;
    bool FUN_1412a88e0() const;
};

bool BlockPipboyEventLambda::FUN_1412a88e0() const
{
    PipboyBlockState* st = state;
    OptionalBool blockPipboyEvent;
    OptionalBool* pEvent = &blockPipboyEvent;
    {
        BSAutoLock<BSSpinLock> lock(st->lock);
        pEvent->hasValue = 0;
        if (st->hasValue) {
            pEvent->value = st->value;
            pEvent->hasValue = 1;
        }
    }
    if (blockPipboyEvent.hasValue && blockPipboyEvent.value)
        return true;
    return false;
}
}   // namespace f4m_1412a88e0

// @f4 0x1412a8970
namespace f4m_1412a8970 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412a8970(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8970

// @f4 0x1412a89f0
namespace f4m_1412a89f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412a89f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a89f0

// @f4 0x1412a8a70
namespace f4m_1412a8a70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412a8a70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8a70

// @f4 0x1412a8af0
namespace f4m_1412a8af0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412a8af0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8af0

// @f4 0x1412a8b70
namespace f4m_1412a8b70 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412a8b70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8b70

// @f4 0x1412a8c00
namespace f4m_1412a8c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412a8c00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412a8c00

// @f4 0x1412a8c50
namespace f4m_1412a8c50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412a8c50(ManagedObject* const& object)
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
}   // namespace f4m_1412a8c50

// @f4 0x1412a8cd0
namespace f4m_1412a8cd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412a8cd0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412a8cd0

// @f4 0x1412a8cf0
namespace f4m_1412a8cf0 {
// Hands the object to the global manager and reports success.
// src: reasoned name unknown; kept as the placeholder.

extern void* DAT_1438ccfd8;   // the manager

void FUN_140004050(void* manager, void* object);

bool FUN_1412a8cf0(void* object)
{
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1412a8cf0

// @f4 0x1412a8d20
namespace f4m_1412a8d20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412a8d20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412a8d20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412a8d20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412a8d20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412a8d20(void* context, Entry1412a8d20** item)
{
    EntryManager1412a8d20* manager = DAT_1458cd0a0;
    Entry1412a8d20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a8d20

// @f4 0x1412a8d70
namespace f4m_1412a8d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412a8d70(ManagedObject* const& object)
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
}   // namespace f4m_1412a8d70

// @f4 0x1412a8dd0
namespace f4m_1412a8dd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1412a8dd0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412a8dd0

// @f4 0x1412a8df0
namespace f4m_1412a8df0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_1412a8df0(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412a8df0

// @f4 0x1412a8e20
namespace f4m_1412a8e20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1412a8e20(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412a8e20

// @f4 0x1412a8e40
namespace f4m_1412a8e40 {
// Global object pointer and the forwarding call target (src: executable data/callee at the referenced addresses).
extern "C" {
    extern void* DAT_1458cf070;
    void FUN_140109b50(void* object, void* value);
}

// 26 bytes: forwards the supplied value to the global object's handler, then reports success.
bool FUN_1412a8e40(void* value)
{
    FUN_140109b50(DAT_1458cf070, value);
    return true;
}
}   // namespace f4m_1412a8e40

// @f4 0x1412a8eb0
namespace f4m_1412a8eb0 {
struct EntryFilter1412a8eb0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1412a8eb0(const EntryFilter1412a8eb0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412a8eb0

// @f4 0x1412a8ef0
namespace f4m_1412a8ef0 {
void FUN_1400115b0(void* apArg1);

int FUN_1412a8ef0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1412a8ef0

// @f4 0x1412a8f30
namespace f4m_1412a8f30 {
struct Form_1412a8f30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1412a8f30
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1412a8f30** form);

struct Functor_1412a8f30
{
    const uint8_t* formType;
    Collector_1412a8f30** collector;

    uint32_t operator()(Form_1412a8f30** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1412a8f30(Functor_1412a8f30* self, Form_1412a8f30** form)
{
    return (*self)(form);
}
}   // namespace f4m_1412a8f30

// @f4 0x1412a8fd0
namespace f4m_1412a8fd0 {
// FUN_1412a8fd0: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a8fd0 {
public:
    virtual ~Inner_1412a8fd0();
};

struct Object_1412a8fd0 {
    Inner_1412a8fd0* object;  // 00

    void FUN_1412a8fd0();
};

void Object_1412a8fd0::FUN_1412a8fd0()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a8fd0
