// src/f4staging/f4blk_1409b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1409b32d0
namespace f4m_1409b32d0 {
// An element of 0xA0 bytes, opaque here.
struct SmallArrayItemA0
{
    char bytes[0xA0];
};

// A BSTSmallArray of 0xA0-byte items with a 0x140-byte inline buffer (the capacity's high bit marks inline storage).
// src: reasoned name (BSTSmallArrayHeapAllocator<0x140> is in the RTTI)
struct BSTSmallArray320ItemA0
{
    SmallArrayItemA0* GetData() { return (capacity & 0x80000000) ? inlineItems : heapData; }
    void RemoveItems(uint32_t index, uint32_t count);

    uint32_t capacity;                         // 000
    union {
        SmallArrayItemA0* heapData;            // 008
        SmallArrayItemA0 inlineItems[2];       // 008
    };
    BSTArrayBase base;                         // 148
};

// src: reasoned name (BSTArray::RemoveItems shape); removes count items starting at index
void BSTSmallArray320ItemA0::RemoveItems(uint32_t index, uint32_t count)
{
    if (count == base.size) {
        if (GetData())
            base.size = 0;
    } else {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(SmallArrayItemA0));
        base.size -= count;
    }
}
}   // namespace f4m_1409b32d0

// @f4 0x1409b3350
namespace f4m_1409b3350 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSizeC(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x38);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0xc);
    entries->size -= count;
}
}   // namespace f4m_1409b3350

// @f4 0x1409b38e0
namespace f4m_1409b38e0 {
// Reference: saved FNV nicollisiontraversals.cpp InverseRotate; target additionally subtracts padded transform translation.
struct Vector {float x,y,z;Vector(){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector& operator=(const Vector& b){x=b.x;y=b.y;z=b.z;return *this;}};
struct Transform {void* field0;void* field8;float m00,m10,m20,field1c,m01,m11,m21,field2c,m02,m12,m22,field3c;Vector translation;Vector FUN_1409b38e0(const Vector&)const;};
Vector Transform::FUN_1409b38e0(const Vector& input)const{float x=input.x-translation.x;float y=input.y-translation.y;float z=input.z-translation.z;Vector result;result.x=y*m10+m00*x+m20*z;result.y=x*m01+y*m11+m21*z;result.z=m02*x+m12*y+z*m22;return result;}
}   // namespace f4m_1409b38e0

// @f4 0x1409b3980
namespace f4m_1409b3980 {
struct Vec3_1409b3980
{
    float x;
    float y;
    float z;

    Vec3_1409b3980(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409b3980(const Vec3_1409b3980& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Mat3_1409b3980
{
    float m[3][4];

    Vec3_1409b3980 operator*(const Vec3_1409b3980& v) const
    {
        return Vec3_1409b3980(*(m + 0)[0] * v.x + m[0][1] * v.y + m[0][0x2] * v.z,
                             *(1 + m)[0] * v.x + m[1][1u] * v.y + m[1][2u] * v.z,
                             m[2][0] * v.x + m[2][1] * v.y + m[0x2][2] * v.z);
    }
};

struct Box_1409b3980
{
    uint8_t pad0[0x10]; // +0x0
    Mat3_1409b3980 Rotation; // +0x10

    Vec3_1409b3980 FUN_1409b3980(const Vec3_1409b3980& arVector) const;
};

Vec3_1409b3980 Box_1409b3980::FUN_1409b3980(const Vec3_1409b3980& arVector) const
{
    return Rotation * arVector;
}
}   // namespace f4m_1409b3980

// @f4 0x1409b3b40
namespace f4m_1409b3b40 {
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
bool FUN_1409b3b40(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b3b40

// @f4 0x1409b3b90
namespace f4m_1409b3b90 {
// FUN_1409b3b90: no real name for this routine is known from the available
// symbols. Its second argument is a handle to an object whose 32-bit state
// word begins at offset 0x0c.

static const size_t kManagerChildOffset = 0x100;

struct FlagsObject {
    uint32_t reserved0, reserved1, reserved2;
    volatile uint32_t flags;
};

extern "C" {
extern void* DAT_1458cd0a0;
void FUN_14000e040(void* manager, FlagsObject* object);
}

bool FUN_1409b3b90(void* self, FlagsObject** objectHandle)
{
    FlagsObject* object = *objectHandle;
    void* manager = DAT_1458cd0a0;
    uint32_t group = object->flags & 0x70000000u;
    if (group == 0x10000000u || group == 0x20000000u) {
        FUN_14000e040((uint8_t*)manager + kManagerChildOffset, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1409b3b90

// @f4 0x1409b3be0
namespace f4m_1409b3be0 {
// src: reasoned name. The fields this function touches.
struct Record_1409b3be0 {
    void* pointer;  // 0
    uint32_t index;  // 8
};

// src: reasoned name. Takes the pointer with no index (-1) and returns the record (a constructor, written out).
Record_1409b3be0* FUN_1409b3be0(Record_1409b3be0* record, void* pointer)
{
    record->pointer = pointer;
    record->index = 0xFFFFFFFF;
    return record;
}
}   // namespace f4m_1409b3be0

// @f4 0x1409b3c00
namespace f4m_1409b3c00 {
// src: reasoned name. The fields this function touches.
struct Record_1409b3c00 {
    const uint32_t* base;  // 0
    uint32_t offset;  // 8
};

// src: reasoned name. Keeps the base and the value relative to it; returns the record (a constructor, written out).
Record_1409b3c00* FUN_1409b3c00(Record_1409b3c00* record, const uint32_t* base, uint32_t value)
{
    record->base = base;
    record->offset = value - *base;
    return record;
}
}   // namespace f4m_1409b3c00

// @f4 0x1409b3c20
namespace f4m_1409b3c20 {
// src: reasoned name. A position: a pointer to a base and an offset from it (-1 when the base itself is meant).
struct BasedPosition {
    char* const* base;  // 00
    uint32_t offset;    // 08
};

// src: reasoned name. Resolves the position to an address.
char* FUN_1409b3c20(const BasedPosition* position)
{
    uint32_t offset = position->offset;
    if (offset == 0xFFFFFFFF) {
        return reinterpret_cast<char*>(const_cast<char**>(position->base));
    }
    return *position->base + offset;
}
}   // namespace f4m_1409b3c20

// @f4 0x1409b3c40
namespace f4m_1409b3c40 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's constructor, written out as a free function). Saves the current state object,
// installs the given one and returns the guard.
ThreadStateGuard* FUN_1409b3c40(ThreadStateGuard* guard, ThreadState* state)
{
    ThreadState* saved = DAT_146a8c8f0;
    DAT_146a8c8f0 = state;
    guard->saved = saved;
    return guard;
}
}   // namespace f4m_1409b3c40

// @f4 0x1409b3c70
namespace f4m_1409b3c70 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's destructor, written out as a free function). Puts the saved state object back.
void FUN_1409b3c70(ThreadStateGuard* guard)
{
    DAT_146a8c8f0 = guard->saved;
}
}   // namespace f4m_1409b3c70

// @f4 0x1409b3ca0
namespace f4m_1409b3ca0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_1409b3ca0(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_1409b3ca0(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1409b3ca0

// @f4 0x1409b3cb0
namespace f4m_1409b3cb0 {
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
bool FUN_1409b3cb0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b3cb0

// @f4 0x1409b3d30
namespace f4m_1409b3d30 {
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
bool FUN_1409b3d30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b3d30

// @f4 0x1409b3dc0
namespace f4m_1409b3dc0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1409b3dc0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409b3dc0

// @f4 0x1409b3de0
namespace f4m_1409b3de0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409b3de0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409b3de0

// @f4 0x1409b3e30
namespace f4m_1409b3e30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b3e30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409b3e30

// @f4 0x1409b3e80
namespace f4m_1409b3e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b3e80(ManagedObject* const& object)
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
}   // namespace f4m_1409b3e80

// @f4 0x1409b3f60
namespace f4m_1409b3f60 {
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
bool FUN_1409b3f60(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b3f60

// @f4 0x1409b3fb0
namespace f4m_1409b3fb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b3fb0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409b3fb0
