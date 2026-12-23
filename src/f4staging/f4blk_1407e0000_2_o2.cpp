// src/f4staging/f4blk_1407e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1407e2c50
namespace f4m_1407e2c50 {
class DispatchInterface1407e2c50_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_146723080[];

uint8_t FUN_1407e2c50(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407e2c50_1f*>(value1)->Invoke();
        if (!(callResult1 != reinterpret_cast<uintptr_t>(DAT_146723080))) {
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
            *reinterpret_cast<uint32_t*>(value1 + 0x84) = value4;
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1407e2c50

// @f4 0x1407e2cb0
namespace f4m_1407e2cb0 {
struct Position { float x, y; uint32_t height; };
struct SceneObject;
struct RuntimeType;

struct ObjectExtension
{
    virtual void Destroy();
    virtual void Update();
    virtual const RuntimeType* GetType();
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uint32_t extensionFlags;
    uint32_t height;
};

struct SceneObject
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    Position position;
    uint32_t positionFlags;
    uintptr_t unknownb0;
    uintptr_t unknownb8;
    uintptr_t unknownc0;
    uintptr_t unknownc8;
    uintptr_t unknownd0;
    uintptr_t unknownd8;
    uintptr_t unknowne0;
    uintptr_t unknowne8;
    uintptr_t unknownf0;
    uintptr_t unknownf8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    ObjectExtension* extension;
};

struct HeightState
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uint32_t height;
};

struct Binding
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uint32_t bindingFlags;
    uint32_t height;
    SceneObject* owner;
    uintptr_t unknown28;
    uintptr_t unknown30;
    HeightState* secondaryState;
    uintptr_t unknown40;
    HeightState* primaryState;
};

struct BindingRegistry
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    Binding** entries;
    uintptr_t unknown20;
    uint32_t count;

    Binding* Find(SceneObject* object)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            if (entries[index]->owner == object)
                return entries[index];
        }
        return 0;
    }
};

extern const RuntimeType DAT_146723080;
extern BindingRegistry* DAT_1458d0ab0;
void FUN_1407dc2e0(HeightState* state, const Position* position);

uint32_t FUN_1407e2cb0(SceneObject* object)
{
    if (object)
    {
        ObjectExtension* extension = object->extension;
        const Position& position = object->position;
        if (extension && extension->GetType() == &DAT_146723080)
        {
            extension->height = position.height;
            Binding* binding = DAT_1458d0ab0->Find(object);
            if (binding)
            {
                HeightState* primary = binding->primaryState;
                binding->height = position.height;
                if (primary)
                    FUN_1407dc2e0(primary, &position);
                HeightState* secondary = binding->secondaryState;
                if (secondary)
                    secondary->height = position.height;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1407e2cb0

// @f4 0x1407e2d90
namespace f4m_1407e2d90 {
struct ReflectionFace
{
    unsigned int face;
    float priority;   // 0x04
};

// src: reasoned name (the qsort callback for the six entries TESWaterReflections::Update sorts)
int CompareReflectionFaces(const void* left, const void* right)
{
    const float leftPriority = static_cast<const ReflectionFace*>(left)->priority;
    const float rightPriority = static_cast<const ReflectionFace*>(right)->priority;
    if (!(leftPriority >= rightPriority))
        return -1;
    return leftPriority > rightPriority;
}
}   // namespace f4m_1407e2d90

// @f4 0x1407e2dd0
namespace f4m_1407e2dd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407e2dd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e2dd0

// @f4 0x1407e2e50
namespace f4m_1407e2e50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407e2e50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e2e50

// @f4 0x1407e2ee0
namespace f4m_1407e2ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407e2ee0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407e2ee0

// @f4 0x1407e2f30
namespace f4m_1407e2f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407e2f30(ManagedObject* const& object)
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
}   // namespace f4m_1407e2f30

// @f4 0x1407e2fb0
namespace f4m_1407e2fb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407e2fb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407e2fb0

// @f4 0x1407e2fd0
namespace f4m_1407e2fd0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407e2fd0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407e2fd0
