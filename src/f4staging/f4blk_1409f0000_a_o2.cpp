// src/f4staging/f4blk_1409f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1409fa000
namespace f4m_1409fa000 {
namespace Json {

// A JSON value: array element access and conversions.
class Value {
public:
    Value& FUN_14148b470(uint32_t index);
    bool FUN_141490160() const;
    float FUN_1414904a0() const;
    uint32_t FUN_14149fe80() const;
};

}  // namespace Json

// Places a custom map marker: two coordinates and an optional flag.  src: RTTI (class name)
struct SetCustomMapMarkerCommand {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float x;
    float y;
    bool unk30;

    void FUN_1409fa000(Json::Value& arguments);
};

// Reads the command's arguments from a JSON array.
void SetCustomMapMarkerCommand::FUN_1409fa000(Json::Value& arguments)
{
    x = arguments.FUN_14148b470(0).FUN_1414904a0();
    y = arguments.FUN_14148b470(1).FUN_1414904a0();
    if (arguments.FUN_14149fe80() >= 3) {
        unk30 = arguments.FUN_14148b470(2).FUN_141490160();
    }
}
}   // namespace f4m_1409fa000

// @f4 0x1409fa1a0
namespace f4m_1409fa1a0 {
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
bool FUN_1409fa1a0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fa1a0

// @f4 0x1409fa220
namespace f4m_1409fa220 {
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
bool FUN_1409fa220(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fa220

// @f4 0x1409fa2b0
namespace f4m_1409fa2b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409fa2b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fa2b0

// @f4 0x1409fa2d0
namespace f4m_1409fa2d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fa2d0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fa2d0

// @f4 0x1409fa320
namespace f4m_1409fa320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fa320(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fa320

// @f4 0x1409fa370
namespace f4m_1409fa370 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fa370(ManagedObject* const& object)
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
}   // namespace f4m_1409fa370

// @f4 0x1409fa420
namespace f4m_1409fa420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fa420(void* apArg1, int apArg2)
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
}   // namespace f4m_1409fa420

// @f4 0x1409fa4f0
namespace f4m_1409fa4f0 {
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
bool FUN_1409fa4f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fa4f0

// @f4 0x1409fa540
namespace f4m_1409fa540 {
// FUN_1409fa540: the real name of this routine is not known from the available symbols.
// The argument is a handle to an object whose 32-bit state word starts at offset 0x0c.

struct FlagsObject {
    uint8_t unknown[12];
    volatile uint32_t flags;
};

extern "C" {
extern void *DAT_1458cd0a0;
void FUN_14000e040(void *manager, FlagsObject *object);
}

bool FUN_1409fa540(void *self, FlagsObject **objectHandle)
{
    FlagsObject *object = *objectHandle;
    void *manager = DAT_1458cd0a0;
    uint32_t group = object->flags & 0x70000000u;
    if (group == 0x10000000u || group == 0x20000000u) {
        FUN_14000e040((uint8_t *)manager + 0x100, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1409fa540

// @f4 0x1409fa590
namespace f4m_1409fa590 {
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
class BSTArray_1409fa590 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1409fa590() throw() {}
};

class CommandBase_FUN_1409f9510
{
public:
    CommandBase_FUN_1409f9510();
    virtual void Dummy0();
    char pad[0x20];
};

class SetQuickkeyCommand : public CommandBase_FUN_1409f9510
{
public:
    SetQuickkeyCommand();
    virtual void Dummy0();
    void* target;                   // 0x28
    uint32_t slot;                  // 0x30
    BSTArray_1409fa590<void*> a;    // 0x38
};

SetQuickkeyCommand::SetQuickkeyCommand() : target(0), slot(0)
{
}
}   // namespace f4m_1409fa590

// @f4 0x1409fa5e0
namespace f4m_1409fa5e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409fa5e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Json {
// A JSON value.  src: symbol map (Json::Value)
class Value {
public:
    Value& operator[](unsigned int index);
    unsigned int asUInt() const;
    int asInt() const;
    unsigned int size() const;
};
}

// A BSTArray of 32-bit ids on the heap allocator.  src: PC_PDB_2019 BSTArray<unsigned int,BSTArrayHeapAllocator>
class Unknown1409fa5e0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown1409fa5e0Functor functor;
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

// A command sent from the Pip-Boy app.  src: PC_PDB_2019 PipboyCommand
class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Init(Json::Value& arParams) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// The Pip-Boy app's command that assigns an item to a quick key.  src: PC_PDB_2019 SetQuickkeyCommand
class SetQuickkeyCommand : public PipboyCommand {
public:
    virtual void Init(Json::Value& arParams);

    uint32_t uiItemHandleId;
    uint32_t uiInventoryVersion;
    uint32_t iQuickkeySlot;
    Unknown1409fa5e0Array StackIds;
};

// src: PC_PDB_2019 0x1409fa5e0
// Reads the item handle, its stack ids, the quick key slot and the inventory version from the parameters.
void SetQuickkeyCommand::Init(Json::Value& arParams)
{
    uiItemHandleId = arParams[0u].asUInt();
    for (uint32_t i = 0; i < arParams[1u].size(); ++i) {
        StackIds.Add(arParams[1u][i].asUInt());
    }
    iQuickkeySlot = arParams[2u].asInt();
    uiInventoryVersion = arParams[3u].asUInt();
}
}   // namespace f4m_1409fa5e0

// @f4 0x1409fa720
namespace f4m_1409fa720 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

struct Config_1409fa720
{
    char pad00[0x358];
    char key[8];                        // 0x358
};

struct Lookup_1409fa720;

extern Config_1409fa720* DAT_1458d0af0;
extern Lookup_1409fa720* DAT_1458d4980;

struct Subject_1409fa720
{
    char pad00[0x28];
};

struct Command_1409fa720
{
    char pad00[8];
    uint32_t id;                        // 0x08
    char pad0c[0x28 - 0x0c];
    char subject[4];                    // 0x28
    uint32_t type;                      // 0x2c
    char pad30[8];
    uint32_t* thresholds;               // 0x38
    char pad40[8];
    uint32_t thresholdCount;            // 0x48
};

uint32_t FUN_140c0c330(void* table) throw();
bool FUN_1401a3730(void* subject) throw();
void* FUN_1401a3650(Lookup_1409fa720* lookup, void* subject) throw();
uint32_t FUN_1401a7c40(void* item) throw();
void* FUN_1409f99a0(void* memory, uint32_t id, bool ok, uint32_t extra) throw();

void* FUN_1409fa720(Command_1409fa720* self)
{
    bool ok = self->type == FUN_140c0c330(DAT_1458d0af0->key);
    if (ok)
    {
        if (FUN_1401a3730(self->subject))
        {
            void* item = FUN_1401a3650(DAT_1458d4980, self->subject);
            for (uint32_t i = 0; i < self->thresholdCount && ok; ++i)
            {
                uint32_t* thresholds = self->thresholds;
                ok = FUN_1401a7c40(item) > thresholds[i];
            }
        }
        else
        {
            ok = false;
        }
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x10, 0, false);
    if (memory)
        return FUN_1409f99a0(memory, self->id, ok, 0);
    return memory;
}
}   // namespace f4m_1409fa720

// @f4 0x1409fa810
namespace f4m_1409fa810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a5fc90;
void* FUN_1401a34b0(void*, void*);
void* FUN_1401a3530(void*);
void* FUN_1409f99a0(void*, int, unsigned char, int);
void* FUN_141270000(void*, void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1409fa810(Object* apArg1)
{
    {
        __int64 tmp;
        FUN_1401a34b0(&tmp, &apArg1->m28);
        FUN_141270000(DAT_145a5fc90, &tmp, &apArg1->m38, apArg1->m30);
        FUN_1401a3530(&tmp);
    }
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result5 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x10, 0, 0);
    if (result5 != 0)
    {
        return FUN_1409f99a0(result5, apArg1->m8, 1, 0);
    }
    return result5;
}
}   // namespace f4m_1409fa810

// @f4 0x1409fa8c0
namespace f4m_1409fa8c0 {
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
bool FUN_1409fa8c0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fa8c0

// @f4 0x1409fa940
namespace f4m_1409fa940 {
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
bool FUN_1409fa940(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fa940

// @f4 0x1409fa9d0
namespace f4m_1409fa9d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409fa9d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fa9d0

// @f4 0x1409fa9f0
namespace f4m_1409fa9f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// src: reasoned name (hands the object to the global manager and reports success)
bool FUN_1409fa9f0(void* object)
{
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fa9f0

// @f4 0x1409faa40
namespace f4m_1409faa40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409faa40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409faa40

// @f4 0x1409faa90
namespace f4m_1409faa90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409faa90(ManagedObject* const& object)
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
}   // namespace f4m_1409faa90

// @f4 0x1409faaf0
namespace f4m_1409faaf0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

class PipboyCommand
{
public:
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;

    // Destructor body (restores the PipboyCommand vtable, releases its two handlers).
    void FUN_1409f9540();
};

// BSTArray of plain elements.
struct PlainArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct PipboyArrayCommand : PipboyCommand
{
    PlainArray items;

    void FUN_1409faaf0();
};

// Destructor body: frees the array storage, then runs the PipboyCommand destructor.
void PipboyArrayCommand::FUN_1409faaf0()
{
    items.Destroy();
    FUN_1409f9540();
}
}   // namespace f4m_1409faaf0

// @f4 0x1409fab40
namespace f4m_1409fab40 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1409f9540(Object*);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_1409fab40(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        FUN_141b111f0(&apArg1->m38, apArg2);
        apArg1->m48 = 0;
    }
    FUN_141b10fc0(&apArg1->m48);
    FUN_141b11250(&apArg1->m38);
    FUN_1409f9540(apArg1);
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
}   // namespace f4m_1409fab40

// @f4 0x1409fac70
namespace f4m_1409fac70 {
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
bool FUN_1409fac70(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fac70

// @f4 0x1409facc0
namespace f4m_1409facc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409facc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409facc0

// @f4 0x1409fad10
namespace f4m_1409fad10 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiValue;
};
extern void* DAT_142d12a08[];
void FUN_1409f9510(Object* apThis);

Object* FUN_1409fad10(Object* apThis)
{
	FUN_1409f9510(apThis);
	apThis->pVtable = DAT_142d12a08;
	apThis->uiValue = 0x7fffffff;
	return apThis;
}
}   // namespace f4m_1409fad10

// @f4 0x1409fad40
namespace f4m_1409fad40 {
uint64_t FUN_14149fe80(uint64_t);
uint64_t FUN_14148b470(uint64_t, uint32_t);
uint64_t FUN_1414981b0(uint64_t);
uint64_t FUN_141490880(uint64_t);

uint64_t FUN_1409fad40(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14149fe80(arg2);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    const uint64_t callResult2 = FUN_14148b470(arg2, 0);
    const uint64_t callResult3 = FUN_1414981b0(callResult2);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return callResult3;
    }
    const uint64_t callResult4 = FUN_14148b470(arg2, 0);
    const uint64_t callResult5 = FUN_141490880(callResult4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = static_cast<uint32_t>(callResult5);
    return callResult5;
}
}   // namespace f4m_1409fad40

// @f4 0x1409fada0
namespace f4m_1409fada0 {
extern uint8_t DAT_1438cc980[];
extern int32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* __restrict manager, int32_t* __restrict state);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint64_t alignment, bool aligned);

class PipboyCommandResult {
public:
    PipboyCommandResult(uint32_t commandId, bool succeeded, bool shouldReply);
};

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Unk08();
    uint32_t CommandId;
    uint32_t field0c;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

class SortInventoryCommand : public PipboyCommand {
public:
    virtual PipboyCommandResult const* DoValidate() const;
    int32_t CurrentFilterIndex;
};

extern "C" PipboyCommandResult* FUN_1409f99a0(PipboyCommandResult* __restrict result, uint32_t commandId, bool succeeded, bool shouldReply);

// src: PC_PDB_2019 0x1409fada0
PipboyCommandResult const* SortInventoryCommand::DoValidate() const
{
    if (2 != DAT_1438cce00)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    PipboyCommandResult* result = static_cast<PipboyCommandResult*>(FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false));
    if (result) {
        return 0 <= CurrentFilterIndex && static_cast<unsigned int>(CurrentFilterIndex) < 7 ? FUN_1409f99a0(result, CommandId, true, 0) : FUN_1409f99a0(result, CommandId, false, 0);
    }
    return nullptr;
}
}   // namespace f4m_1409fada0

// @f4 0x1409fae30
namespace f4m_1409fae30 {
struct MemoryManager;
struct InventoryCommand;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Takes memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Command that re-sorts an inventory menu.
struct SortInventoryCommand
{
    void* vtable;
    uint32_t menuMode;   // 0x08
    uint8_t pad0c[0x1c];
    uint32_t sortType;   // 0x28

    InventoryCommand* FUN_1409fae30();
};

void FUN_140b8f520(uint32_t sortType);
InventoryCommand* FUN_1409f99a0(void* memory, uint32_t menuMode, bool refresh, void* item);

// Applies the sort, then creates the follow-up refresh command.
InventoryCommand* SortInventoryCommand::FUN_1409fae30()
{
    FUN_140b8f520(sortType);
    void* memory = GameHeapAllocate(0x10);
    return memory ? FUN_1409f99a0(memory, menuMode, true, 0) : 0;
}
}   // namespace f4m_1409fae30

// @f4 0x1409faeb0
namespace f4m_1409faeb0 {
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
bool FUN_1409faeb0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409faeb0

// @f4 0x1409faf30
namespace f4m_1409faf30 {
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
bool FUN_1409faf30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409faf30

// @f4 0x1409fafc0
namespace f4m_1409fafc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409fafc0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fafc0

// @f4 0x1409fafe0
namespace f4m_1409fafe0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fafe0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fafe0
