// src/f4staging/f4blk_1400a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1400ad110
namespace f4m_1400ad110 {
bool FUN_1400ad110(const void *const *left, const void *const *right) {
  return *left != *right;
}
}   // namespace f4m_1400ad110

// @f4 0x1400ad120
namespace f4m_1400ad120 {
class NiObject {
public:
    bool FUN_1400ad120(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad120(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad120

// @f4 0x1400ad130
namespace f4m_1400ad130 {
class NiObject {
public:
    bool FUN_1400ad130(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad130(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad130

// @f4 0x1400ad140
namespace f4m_1400ad140 {
class NiObject {
public:
    bool FUN_1400ad140(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad140(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad140

// @f4 0x1400ad150
namespace f4m_1400ad150 {
class NiObject {
public:
    bool FUN_1400ad150(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad150(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad150

// @f4 0x1400ad160
namespace f4m_1400ad160 {
class NiObject {
public:
    bool FUN_1400ad160(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad160(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad160

// @f4 0x1400ad170
namespace f4m_1400ad170 {
class NiObject {
public:
    bool FUN_1400ad170(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad170(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad170

// @f4 0x1400ad180
namespace f4m_1400ad180 {
class NiObject {
public:
    bool FUN_1400ad180(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad180(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad180

// @f4 0x1400ad190
namespace f4m_1400ad190 {
class NiObject {
public:
    bool FUN_1400ad190(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad190(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad190

// @f4 0x1400ad1a0
namespace f4m_1400ad1a0 {
class NiObject {
public:
    bool FUN_1400ad1a0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad1a0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad1a0

// @f4 0x1400ad1b0
namespace f4m_1400ad1b0 {
struct PointerAtStart {
  void *pointer;
};

bool FUN_1400ad1b0(PointerAtStart *object, void *value) {
  return object->pointer != value;
}
}   // namespace f4m_1400ad1b0

// @f4 0x1400ad1c0
namespace f4m_1400ad1c0 {
// FUN_1400ad1c0: reports whether the two referenced values differ.
bool FUN_1400ad1c0(int *a, int *b) {
  return *a != *b;
}
}   // namespace f4m_1400ad1c0

// @f4 0x1400ad1d0
namespace f4m_1400ad1d0 {
unsigned int FUN_1400ad1d0(const unsigned int* value)
{
    return *value != 0;
}
}   // namespace f4m_1400ad1d0

// @f4 0x1400ad1e0
namespace f4m_1400ad1e0 {
bool FUN_1400ad1e0(const unsigned int* left, const unsigned int* right)
{
    return *right != *left;
}
}   // namespace f4m_1400ad1e0

// @f4 0x1400ad1f0
namespace f4m_1400ad1f0 {
class NiObject {
public:
    bool FUN_1400ad1f0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1400ad1f0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad1f0

// @f4 0x1400ad230
namespace f4m_1400ad230 {
struct Object_1400ad230
{
    uint32_t* FUN_1400ad230(uint32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object_1400ad230::FUN_1400ad230(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1400ad230

// @f4 0x1400ad240
namespace f4m_1400ad240 {
// FUN_1400ad240: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad240 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad240(uint32_t a_index);
};

uint64_t* Object_1400ad240::FUN_1400ad240(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad240

// @f4 0x1400ad250
namespace f4m_1400ad250 {
// FUN_1400ad250: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad250 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad250(uint32_t a_index);
};

uint64_t* Object_1400ad250::FUN_1400ad250(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad250

// @f4 0x1400ad260
namespace f4m_1400ad260 {
// FUN_1400ad260: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad260 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad260(uint32_t a_index);
};

uint64_t* Object_1400ad260::FUN_1400ad260(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad260

// @f4 0x1400ad270
namespace f4m_1400ad270 {
// FUN_1400ad270: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad270 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad270(uint32_t a_index);
};

uint64_t* Object_1400ad270::FUN_1400ad270(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad270

// @f4 0x1400ad280
namespace f4m_1400ad280 {
// FUN_1400ad280: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad280 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad280(uint32_t a_index);
};

uint64_t* Object_1400ad280::FUN_1400ad280(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad280

// @f4 0x1400ad290
namespace f4m_1400ad290 {
// FUN_1400ad290: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad290 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad290(uint32_t a_index);
};

uint64_t* Object_1400ad290::FUN_1400ad290(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad290

// @f4 0x1400ad2a0
namespace f4m_1400ad2a0 {
// FUN_1400ad2a0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad2a0 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad2a0(uint32_t a_index);
};

uint64_t* Object_1400ad2a0::FUN_1400ad2a0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad2a0

// @f4 0x1400ad2b0
namespace f4m_1400ad2b0 {
// Array of 8-byte entries kept inline while the top bit of the header is set, else on the heap.
struct SmallEntryArray
{
    uint32_t header;
    uint32_t pad04;
    union
    {
        uint64_t inlineEntries[1];  // 0x08
        uint64_t* heapEntries;      // 0x08
    };

    uint64_t* FUN_1400ad2b0(uint32_t index);
};

// Returns the address of the entry at index, wherever the entries are stored.
uint64_t* SmallEntryArray::FUN_1400ad2b0(uint32_t index)
{
    uint64_t* entries = (header & 0x80000000) ? inlineEntries : heapEntries;
    return &entries[index];
}
}   // namespace f4m_1400ad2b0

// @f4 0x1400ad2d0
namespace f4m_1400ad2d0 {
struct Entry
{
    uint8_t unknown000[0x18];
};

Entry* FUN_1400ad2d0(Entry* const& object, uint32_t index)
{
    return object + index;
}
}   // namespace f4m_1400ad2d0

// @f4 0x1400ad2e0
namespace f4m_1400ad2e0 {
struct Item_1400ad2e0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1400ad2e0
{
    Item_1400ad2e0* FUN_1400ad2e0(uint32_t index) const;

    Item_1400ad2e0* items; // 0x00
};

// The address of the item at the index.
Item_1400ad2e0* Object_1400ad2e0::FUN_1400ad2e0(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1400ad2e0

// @f4 0x1400ad2f0
namespace f4m_1400ad2f0 {
struct Item_1400ad2f0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1400ad2f0
{
    Item_1400ad2f0* FUN_1400ad2f0(uint32_t index) const;

    Item_1400ad2f0* items; // 0x00
};

// The address of the item at the index.
Item_1400ad2f0* Object_1400ad2f0::FUN_1400ad2f0(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1400ad2f0

// @f4 0x1400ad300
namespace f4m_1400ad300 {
// FUN_1400ad300: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad300 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad300(uint32_t a_index);
};

uint64_t* Object_1400ad300::FUN_1400ad300(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad300

// @f4 0x1400ad310
namespace f4m_1400ad310 {
// FUN_1400ad310: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad310 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad310(uint32_t a_index);
};

uint64_t* Object_1400ad310::FUN_1400ad310(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad310

// @f4 0x1400ad320
namespace f4m_1400ad320 {
struct Entry {
  uint64_t first;
  uint64_t second;
  uint64_t third;
};

const Entry *FUN_1400ad320(const Entry *const *entries, uint32_t index) {
  return *entries + index;
}
}   // namespace f4m_1400ad320

// @f4 0x1400ad330
namespace f4m_1400ad330 {
struct SmallArray16 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

void* FUN_1400ad330(SmallArray16* self, uint32_t index)
{
    void* base = (self->flags & 0x80000000u) ? (void*)((char*)self + 8) : self->data;
    return (char*)base + (uint64_t)index * 16;
}
}   // namespace f4m_1400ad330

// @f4 0x1400ad360
namespace f4m_1400ad360 {
struct SmallArray16b {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

void* FUN_1400ad360(SmallArray16b* self, uint32_t index)
{
    void* base = (self->flags & 0x80000000u) ? (void*)((char*)self + 8) : self->data;
    return (char*)base + (uint64_t)index * 16;
}
}   // namespace f4m_1400ad360

// @f4 0x1400ad390
namespace f4m_1400ad390 {
struct SmallArray8b {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

void* FUN_1400ad390(SmallArray8b* self, uint32_t index)
{
    void* base = (self->flags & 0x80000000u) ? (void*)((char*)self + 8) : self->data;
    return (char*)base + (uint64_t)index * 8;
}
}   // namespace f4m_1400ad390

// @f4 0x1400ad3b0
namespace f4m_1400ad3b0 {
// FUN_1400ad3b0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad3b0 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400ad3b0(uint32_t a_index);
};

uint64_t* Object_1400ad3b0::FUN_1400ad3b0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad3b0

// @f4 0x1400ad3c0
namespace f4m_1400ad3c0 {
// src: PDB 1.10.155
struct AITimeStamp {
    uint32_t value;
};

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>: the buffer pointer is the first member.  src: PDB 1.10.155
struct AITimeStampArray {
    AITimeStamp* pBuffer; // +0
};

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>::operator[]  src: PDB 1.10.155
AITimeStamp* FUN_1400ad3c0(AITimeStampArray* this_, unsigned int aiIndex)
{
    return &this_->pBuffer[aiIndex];
}
}   // namespace f4m_1400ad3c0

// @f4 0x1400ad3d0
namespace f4m_1400ad3d0 {
struct Item_1400ad3d0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1400ad3d0
{
    Item_1400ad3d0* FUN_1400ad3d0(uint32_t index) const;

    Item_1400ad3d0* items; // 0x00
};

// The address of the item at the index.
Item_1400ad3d0* Object_1400ad3d0::FUN_1400ad3d0(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1400ad3d0

// @f4 0x1400ad3e0
namespace f4m_1400ad3e0 {
extern "C" void FUN_141b45660();

struct HolderPtr {
    void* ptr;
};

void* FUN_1400ad3e0(HolderPtr* self)
{
    return !self->ptr ? nullptr : (void*)&FUN_141b45660;
}
}   // namespace f4m_1400ad3e0

// @f4 0x1400ad400
namespace f4m_1400ad400 {
extern "C" void FUN_141b45660();

struct HolderPtr2 {
    void* ptr;
};

void* FUN_1400ad400(HolderPtr2* self)
{
    return !self->ptr ? nullptr : (void*)&FUN_141b45660;
}
}   // namespace f4m_1400ad400

// @f4 0x1400ad420
namespace f4m_1400ad420 {
extern "C" void FUN_141b45660();

struct HolderPtr3 {
    void* ptr;
};

void* FUN_1400ad420(HolderPtr3* self)
{
    return !self->ptr ? nullptr : (void*)&FUN_141b45660;
}
}   // namespace f4m_1400ad420

// @f4 0x1400ad440
namespace f4m_1400ad440 {
// FUN_1400ad440: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1400ad440(int* self)
{
    return *self;
}
}   // namespace f4m_1400ad440

// @f4 0x1400ad450
namespace f4m_1400ad450 {
struct FirstWordHolder
{
    void* first;    // 0x00
};

// Returns the pointer held in the object's first field.
void* FUN_1400ad450(FirstWordHolder* object)
{
    return object->first;
}
}   // namespace f4m_1400ad450

// @f4 0x1400ad460
namespace f4m_1400ad460 {
struct FirstWordHolderB
{
    void* first;    // 0x00
};

// Returns the pointer held in the object's first field.
void* FUN_1400ad460(FirstWordHolderB* object)
{
    return object->first;
}
}   // namespace f4m_1400ad460

// @f4 0x1400ad470
namespace f4m_1400ad470 {
void* FUN_1400ad470(void** slot)
{
    return *slot;
}
}   // namespace f4m_1400ad470

// @f4 0x1400ad480
namespace f4m_1400ad480 {
// An object whose first member is a pointer.
struct FirstPointerHolderB
{
    void* pointer;                   // 0x00
};

// Returns the pointer stored at the start of the object.
void* FUN_1400ad480(const FirstPointerHolderB* holder)
{
    return holder->pointer;
}
}   // namespace f4m_1400ad480

// @f4 0x1400ad490
namespace f4m_1400ad490 {
void* FUN_1400ad490(void** slot)
{
    return *slot;
}
}   // namespace f4m_1400ad490

// @f4 0x1400ad4a0
namespace f4m_1400ad4a0 {
// An object whose first member is a pointer.
struct FirstPointerHolder
{
    void* pointer;                   // 0x00
};

// Returns the pointer stored at the start of the object.
void* FUN_1400ad4a0(const FirstPointerHolder* holder)
{
    return holder->pointer;
}
}   // namespace f4m_1400ad4a0

// @f4 0x1400ad4b0
namespace f4m_1400ad4b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad4b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad4b0(Owner_1400ad4b0* p) { return p->value; }
}   // namespace f4m_1400ad4b0

// @f4 0x1400ad4c0
namespace f4m_1400ad4c0 {
// An object whose first member is a pointer.
struct FirstPointerHolderC
{
    void* pointer;                   // 0x00
};

// Returns the pointer stored at the start of the object.
void* FUN_1400ad4c0(const FirstPointerHolderC* holder)
{
    return holder->pointer;
}
}   // namespace f4m_1400ad4c0

// @f4 0x1400ad4d0
namespace f4m_1400ad4d0 {
bool FUN_1400ad4d0(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace f4m_1400ad4d0

// @f4 0x1400ad4e0
namespace f4m_1400ad4e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad4e0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1400ad4e0(Owner_1400ad4e0* p) { return p->value; }
}   // namespace f4m_1400ad4e0

// @f4 0x1400ad4f0
namespace f4m_1400ad4f0 {
// Hands back the pointer held at offset 8 of the object in rcx.
struct SecondPointerHolder
{
    void *unk00;
    void *unk08;
};

void *FUN_1400ad4f0(SecondPointerHolder *self)
{
    return self->unk08;
}
}   // namespace f4m_1400ad4f0

// @f4 0x1400ad500
namespace f4m_1400ad500 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad500 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad500(Owner_1400ad500* p) { return p->value; }
}   // namespace f4m_1400ad500

// @f4 0x1400ad510
namespace f4m_1400ad510 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad510 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad510(Owner_1400ad510* p) { return p->value; }
}   // namespace f4m_1400ad510

// @f4 0x1400ad520
namespace f4m_1400ad520 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad520 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad520(Owner_1400ad520* p) { return p->value; }
}   // namespace f4m_1400ad520

// @f4 0x1400ad530
namespace f4m_1400ad530 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad530 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad530(Owner_1400ad530* p) { return p->value; }
}   // namespace f4m_1400ad530

// @f4 0x1400ad540
namespace f4m_1400ad540 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad540 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad540(Owner_1400ad540* p) { return p->value; }
}   // namespace f4m_1400ad540

// @f4 0x1400ad550
namespace f4m_1400ad550 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad550 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad550(Owner_1400ad550* p) { return p->value; }
}   // namespace f4m_1400ad550

// @f4 0x1400ad560
namespace f4m_1400ad560 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad560 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad560(Owner_1400ad560* p) { return p->value; }
}   // namespace f4m_1400ad560

// @f4 0x1400ad570
namespace f4m_1400ad570 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad570 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad570(Owner_1400ad570* p) { return p->value; }
}   // namespace f4m_1400ad570

// @f4 0x1400ad580
namespace f4m_1400ad580 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad580 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad580(Owner_1400ad580* p) { return p->value; }
}   // namespace f4m_1400ad580

// @f4 0x1400ad590
namespace f4m_1400ad590 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad590 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad590(Owner_1400ad590* p) { return p->value; }
}   // namespace f4m_1400ad590

// @f4 0x1400ad5a0
namespace f4m_1400ad5a0 {
// Returns the pointer stored at the start of the object.
void* FUN_1400ad5a0(void** object)
{
    return *object;
}
}   // namespace f4m_1400ad5a0

// @f4 0x1400ad5b0
namespace f4m_1400ad5b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad5b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad5b0(Owner_1400ad5b0* p) { return p->value; }
}   // namespace f4m_1400ad5b0

// @f4 0x1400ad5c0
namespace f4m_1400ad5c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad5c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad5c0(Owner_1400ad5c0* p) { return p->value; }
}   // namespace f4m_1400ad5c0

// @f4 0x1400ad5d0
namespace f4m_1400ad5d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400ad5d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400ad5d0(Owner_1400ad5d0* p) { return p->value; }
}   // namespace f4m_1400ad5d0

// @f4 0x1400ad5e0
namespace f4m_1400ad5e0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1400ad5e0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1400ad5e0

// @f4 0x1400ad5f0
namespace f4m_1400ad5f0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1400ad5f0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1400ad5f0

// @f4 0x1400ad600
namespace f4m_1400ad600 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1400ad600(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1400ad600

// @f4 0x1400ad610
namespace f4m_1400ad610 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1400ad610(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1400ad610

// @f4 0x1400ad620
namespace f4m_1400ad620 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1400ad620(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_1400ad620

// @f4 0x1400ad630
namespace f4m_1400ad630 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1400ad630(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1400ad630

// @f4 0x1400ad640
namespace f4m_1400ad640 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1400ad640(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_1400ad640

// @f4 0x1400ad650
namespace f4m_1400ad650 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1400ad650(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_1400ad650

// @f4 0x1400ad660
namespace f4m_1400ad660 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1400ad660(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_1400ad660

// @f4 0x1400ad670
namespace f4m_1400ad670 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1400ad670(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1400ad670

// @f4 0x1400ad680
namespace f4m_1400ad680 {
struct BlockIt {
    uint8_t* cur;
    uint8_t* end;
};

BlockIt* FUN_1400ad680(BlockIt* self)
{
    uint8_t* end = self->end;
    uint8_t* next_slot = end + 0x100;
    self->cur += 8;
    if (self->cur < next_slot)
        return self;
    uint8_t* next = *(uint8_t**)next_slot;
    self->end = next;
    if (!next)
        return self;
    self->cur = next;
    return self;
}
}   // namespace f4m_1400ad680

// @f4 0x1400ad6b0
namespace f4m_1400ad6b0 {
bool FUN_1400ad6b0(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1400ad6b0

// @f4 0x1400ad6c0
namespace f4m_1400ad6c0 {
bool FUN_1400ad6c0(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1400ad6c0

// @f4 0x1400ad6d0
namespace f4m_1400ad6d0 {
bool FUN_1400ad6d0(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1400ad6d0

// @f4 0x1400ad6e0
namespace f4m_1400ad6e0 {
struct Key16 {
    void* ptr;
    uint32_t value;
};

struct KeyCmp {
    bool FUN_1400ad6e0(const Key16* a, const Key16* b);
};

bool KeyCmp::FUN_1400ad6e0(const Key16* a, const Key16* b)
{
    return a->ptr == b->ptr && a->value == b->value;
}
}   // namespace f4m_1400ad6e0

// @f4 0x1400ad700
namespace f4m_1400ad700 {
class BGSGodRays : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSGodRays; looks up a form and checks the requested type.
BGSGodRays* LookupGodRays(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSGodRays*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1400ad700

// @f4 0x1400ad730
namespace f4m_1400ad730 {
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and TESObjectREFR; looks up a form and checks the requested type.
TESObjectREFR* LookupObjectReference(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESObjectREFR*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1400ad730

// @f4 0x1400ad760
namespace f4m_1400ad760 {
class TESWorldSpace : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and TESWorldSpace; looks up a form and checks the requested type.
TESWorldSpace* LookupWorldSpace(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESWorldSpace*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1400ad760

// @f4 0x1400ad810
namespace f4m_1400ad810 {
class BGSKeyword;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    const unsigned int* Addr() const { return &handle.value; }
    Handle handle;
};

class BGSRefAlias {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetLinkedRef(BGSKeyword* kw) const;
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : ptr(0) {}
    ~SmartPtr_14000ac90() {
        if (ptr) {
            BSHandleRefObject* ref = &ptr->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    TESObjectREFR* ptr;
};

extern bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& out);

struct Functor {
    uint64_t pad00;
    TESObjectREFR* outRef;
    BGSKeyword* keyword;
};

static __forceinline uint32_t ResolveAndStore(const unsigned int* h, Functor* self) {
    SmartPtr_14000ac90 sp;
    ResolveHandle_14000ac90(h, sp);
    self->outRef = sp.ptr;
    return (sp.ptr == 0) ? 1 : 0;
}

extern "C" uint32_t FUN_1400ad810(Functor* self, const BGSRefAlias* alias) {
    return ResolveAndStore(alias->GetLinkedRef(self->keyword).Addr(), self);
}
}   // namespace f4m_1400ad810

// @f4 0x1400ad8a0
namespace f4m_1400ad8a0 {
class Functor_1400ad8a0
{
public:
    virtual void v0();
    virtual int FUN_1400ad8a0(void* parent, void* child) throw();

    void* target;       // 0x08
    void* current;      // 0x10
    void* found;        // 0x18
};

int Functor_1400ad8a0::FUN_1400ad8a0(void* parent, void* child) throw()
{
    int result = 1;
    if (parent == target) {
        void* held = current;
        if (held == child)
            current = 0;
        else if (!held) {
            found = child;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1400ad8a0

// @f4 0x1400ad8d0
namespace f4m_1400ad8d0 {
extern "C" void* FUN_14057e080(void* input);

// src: reasoned name
uint32_t StoreResolvedPointerAndCheckNull(void** slots, void* input)
{
    void* resolved = FUN_14057e080(input);
    slots[1] = resolved;
    return resolved == 0;
}
}   // namespace f4m_1400ad8d0

// @f4 0x1400ad8f8
namespace f4m_1400ad8f8 {
struct NonActorMagicCasterPrimaryBase_1400ad8f8 {
    virtual ~NonActorMagicCasterPrimaryBase_1400ad8f8();
    char pad[0x10];
};

struct NonActorMagicCasterSecondaryBase_1400ad8f8 {
    virtual ~NonActorMagicCasterSecondaryBase_1400ad8f8();
};

class NonActorMagicCaster : public NonActorMagicCasterPrimaryBase_1400ad8f8, public NonActorMagicCasterSecondaryBase_1400ad8f8 {
public:
    // src: RTTI 0x1400ad8f8
    virtual ~NonActorMagicCaster();
};


template <class T>
void InstantiateVtable_1400ad8f8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1400ad8f8<NonActorMagicCaster>();
}   // namespace f4m_1400ad8f8

// @f4 0x1400ad910
namespace f4m_1400ad910 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1400b48f0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1400ad910 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1400ad910* FUN_1400ad910(int flags);
};

Cls1400ad910* Cls1400ad910::FUN_1400ad910(int flags)
{
    FUN_1400b48f0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1400ad910

// @f4 0x1400ad970
namespace f4m_1400ad970 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400aa700(void* object);

void* FUN_1400ad970(void* object, unsigned int flags)
{
    FUN_1400aa700(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ad970

// @f4 0x1400ad9d0
namespace f4m_1400ad9d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400aa7a0(void* object);

void* FUN_1400ad9d0(void* object, unsigned int flags)
{
    FUN_1400aa7a0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ad9d0

// @f4 0x1400ada30
namespace f4m_1400ada30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400aa840(void* object);

void* FUN_1400ada30(void* object, unsigned int flags)
{
    FUN_1400aa840(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ada30

// @f4 0x1400ada90
namespace f4m_1400ada90 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1400b4b70(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1400ada90 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1400ada90* FUN_1400ada90(int flags);
};

Cls1400ada90* Cls1400ada90::FUN_1400ada90(int flags)
{
    FUN_1400b4b70(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1400ada90

// @f4 0x1400adaf0
namespace f4m_1400adaf0 {
struct MemoryManager;
struct ListNode;

typedef void (*ReleaseNode)(ListNode* node, void* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1400b4c40(ListNode* head, ReleaseNode release, void* context);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ListNode* FUN_1400adaf0(ListNode* head, uint32_t flags)
{
    FUN_1400b4c40(head, 0, 0);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, head, false);
    }
    return head;
}
}   // namespace f4m_1400adaf0

// @f4 0x1400adb50
namespace f4m_1400adb50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400adb50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400adb50

// @f4 0x1400adba0
namespace f4m_1400adba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1400ab530(void*, int);

void* FUN_1400adba0(void* apArg1, int apArg2)
{
    FUN_1400ab530((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1400adba0

// @f4 0x1400adc00
namespace f4m_1400adc00 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, (a set: no value)>: one slot of the hash table.
struct UintSetEntry {
    uint32_t key;
    UintSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintSetEntry* FUN_1400adc00(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintSetEntry* UintSetEntry::FUN_1400adc00(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1400adc00

// @f4 0x1400adc50
namespace f4m_1400adc50 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESObjectREFR*, (a set: no value)>: one slot of the hash table.
struct TESObjectREFRSetEntry {
    void* key;
    TESObjectREFRSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRSetEntry* FUN_1400adc50(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRSetEntry* TESObjectREFRSetEntry::FUN_1400adc50(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1400adc50

// @f4 0x1400adca0
namespace f4m_1400adca0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSCurrent::Action*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry* FUN_1400adca0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry::FUN_1400adca0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1400adca0

// @f4 0x1400adcf0
namespace f4m_1400adcf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400ab6e0(void* object);

void* FUN_1400adcf0(void* object, unsigned int flags)
{
    FUN_1400ab6e0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400adcf0

// @f4 0x1400add50
namespace f4m_1400add50 {
// The game's heap and the state of its one-time construction.
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// An object that clears its handle before its base part is destroyed.
struct HandleOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;

    HandleOwner* FUN_1400add50(uint32_t flags);
};

void FUN_141b41e60(HandleOwner* object);

// Destroys the object and, when bit 0 of the flags is set, returns its memory to the heap.
HandleOwner* HandleOwner::FUN_1400add50(uint32_t flags)
{
    unk18 = 0;
    FUN_141b41e60(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400add50

// @f4 0x1400addb0
namespace f4m_1400addb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1400addb0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1400addb0

// @f4 0x1400ade20
namespace f4m_1400ade20 {
struct MemoryManager;
struct FixedString {
    const char* text;
};
struct StringPair {
    FixedString first;
    FixedString second;
};

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void FUN_141b41e60(FixedString*);
    void FUN_141b0f450(MemoryManager*, int32_t*);
    void FUN_141b0f2e0(MemoryManager*, void*, bool);
}

StringPair* FUN_1400ade20(StringPair* pair, unsigned flags)
{
    FUN_141b41e60(&pair->second);
    FUN_141b41e60(&pair->first);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, pair, false);
    }
    return pair;
}
}   // namespace f4m_1400ade20

// @f4 0x1400ade90
namespace f4m_1400ade90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141ca9a00(void* object);

void* FUN_1400ade90(void* object, unsigned int flags)
{
    FUN_141ca9a00(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ade90

// @f4 0x1400adef0
namespace f4m_1400adef0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400abb50(void* object);

void* FUN_1400adef0(void* object, unsigned int flags)
{
    FUN_1400abb50(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400adef0

// @f4 0x1400adf50
namespace f4m_1400adf50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t* state);
void FUN_141b0f2e0(MemoryManager*, void* memory, bool aligned);

struct RefCountedObject {
    virtual void Destroy(uint32_t flags);
    volatile long referenceCount;
};

struct ObjectHandle {
    const void* dispatch;
    RefCountedObject* object;

    ObjectHandle* FUN_1400adf50(uint32_t flags);
};

ObjectHandle* ObjectHandle::FUN_1400adf50(uint32_t flags)
{
    RefCountedObject* retained = object;
    if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        retained->Destroy(1);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400adf50

// @f4 0x1400adfc0
namespace f4m_1400adfc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1401bdc10(void* object);

void* FUN_1400adfc0(void* object, unsigned int flags)
{
    FUN_1401bdc10(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400adfc0
