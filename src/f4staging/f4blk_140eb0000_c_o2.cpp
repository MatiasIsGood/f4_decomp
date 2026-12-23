// src/f4staging/f4blk_140eb0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140ebc080
namespace f4m_140ebc080 {
// A form reference: the form pointer and whether the reference is transient.
struct FormRef {
    void* form;
    bool transient;
};

// The player character.  Only the field used by this function is modelled.
struct PlayerCharacter {
    char padding[0x190];
};

// Two flags carried in the lookup request.
struct QueryFlags {
    bool includeInactive;
    bool includeDisabled;
};

extern "C" {
void* FUN_14204b6d0();
void FUN_140e47450(void* target, bool value);
void* FUN_14204c810();
void* FUN_14204ab90(void* form);
void* FUN_1401636d0(void* storage, void* source);
void FUN_140164320(void* target, const void* message);
}

extern void* DAT_1458d42c0;
extern void* DAT_1458cec18;
extern char DAT_1458d42d0;

// PlayerCharacter, virtual function slot 1.  src: RTTI
int FUN_140ebc080(PlayerCharacter* self, FormRef* ref)
{
    void* found = FUN_14204b6d0();
    if (ref->form == *(void**)found) {
        FUN_140e47450(*(void**)((char*)self - 0x190), !ref->transient);
        return 0;
    }

    void* candidate = FUN_14204c810();
    if (ref->form != *(void**)candidate) {
        if (ref->form != *(void**)FUN_14204ab90(*(void**)candidate))
            return 0;
    }
    if (ref->transient)
        return 0;

    void* service = DAT_1458d42c0;
    QueryFlags flags = { true, true };
    if (!service) {
        service = FUN_1401636d0(&DAT_1458d42d0, (char*)DAT_1458cec18 + 0x10);
        DAT_1458d42c0 = service;
    }
    FUN_140164320((char*)service + 0x10, &flags);
    return 0;
}
}   // namespace f4m_140ebc080

// @f4 0x140ebc130
namespace f4m_140ebc130 {
extern "C" void FUN_140df7510(void* self, uint32_t value);
extern "C" uint32_t DAT_1437959c4;

struct Param_140ebc130 {
    uint64_t unk00;
    uint8_t unk08;
};

extern "C" int32_t FUN_140ebc130(void* self, Param_140ebc130* param)
{
    if (param->unk08 != 0) {
        DAT_1437959c4 = 0;
        FUN_140df7510(reinterpret_cast<uint8_t*>(self) - 0x498, 0);
    } else {
        DAT_1437959c4 = 0xFFFFFFFF;
    }
    return 0;
}
}   // namespace f4m_140ebc130

// @f4 0x140ebc550
namespace f4m_140ebc550 {
uint64_t FUN_140db7dd0(uint64_t);

uint32_t FUN_140ebc550(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    if ((static_cast<uint8_t>((value1 >> 8)) & 1) == 0) {
        return 0;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    if ((static_cast<uint8_t>((value2 >> 8)) & 1) != 0) {
        return 0;
    }
    FUN_140db7dd0((arg1 + 0xfffffffffffffb58ULL));
    return 0;
}
}   // namespace f4m_140ebc550

// @f4 0x140ebc580
namespace f4m_140ebc580 {
extern "C" void* DAT_145aa4388;
extern "C" void FUN_140560d00(uint32_t id, void* param, float* out);
extern "C" void FUN_140ec4a10();

extern "C" int32_t FUN_140ebc580(uint8_t* self)
{
    float value = 0.0f;
    FUN_140560d00(0x6E, DAT_145aa4388, &value);
    *reinterpret_cast<int32_t*>(self + 0x898) = static_cast<int32_t>(value);
    FUN_140ec4a10();
    return 0;
}
}   // namespace f4m_140ebc580

// @f4 0x140ebc5d0
namespace f4m_140ebc5d0 {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class PlayerResultRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: the value FUN_1402f7b50 builds (a reference held at +8)
struct PlayerTargetValue {
    void* unk00;                        // 00
    PlayerResultRefCounted* owner;      // 08 (holds a reference)

    ~PlayerTargetValue() throw()
    {
        PlayerResultRefCounted* released = owner;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: reasoned layout from this function: the event (a 16-bit kind first, the object at +8)
struct PlayerTargetEvent {
    uint16_t kind;      // 00
    uint8_t unk02[6];
    void* object;       // 08
};

// src: RTTI (PlayerCharacter's event-sink base at +0x40); fields from this function
struct PlayerCharacterTargetView {
    uint8_t unk000[0xd60];
    void* target;   // D60 (the object waited for)
};

class PlayerTargetManager;
class PlayerCharacterActorView;
extern PlayerTargetManager* DAT_1459d75c8;  // the manager told about the target
void FUN_1402f7b50(PlayerTargetValue* value, void* object, uint32_t flags) throw();  // builds the value for the object
void FUN_140e1bcd0(PlayerTargetManager* manager, PlayerCharacterActorView* player, PlayerTargetValue* value, void* a,
                   uint32_t b, void* c, bool d, bool e, bool f, bool g, bool h) throw();  // hands it to the manager
int32_t FUN_140dbd6f0(PlayerCharacterTargetView* sink, PlayerTargetEvent* event, void* source);  // the base class's handler

// src: RTTI (slot 1 of PlayerCharacter's vtable for its event-sink base at +0x40); the function's name is not known.
// When a kind-2 event names the object at +0xD60, hands that object to DAT_1459d75c8 and clears +0xD60; then
// passes the event to the base handler.
int32_t FUN_140ebc5d0(PlayerCharacterTargetView* sink, PlayerTargetEvent* event, void* source)
{
    if (sink->target && event->kind == 2 && event->object == sink->target) {
        {
            PlayerTargetValue value;
            FUN_1402f7b50(&value, sink->target, 0);
            FUN_140e1bcd0(DAT_1459d75c8, reinterpret_cast<PlayerCharacterActorView*>(reinterpret_cast<char*>(sink) - 0x40),
                          &value, 0, 1, 0, false, false, true, false, false);
        }
        sink->target = 0;
    }
    return FUN_140dbd6f0(sink, event, source);
}
}   // namespace f4m_140ebc5d0

// @f4 0x140ebc6a0
namespace f4m_140ebc6a0 {
// Three floats copied as a block.
struct FUN_140ebc6a0_Point
{
    uint32_t x, y, z; // float bits
};

// A result: a kind word with the value sharing its storage.
union FUN_140ebc6a0_Result
{
    uint32_t            kind;
    FUN_140ebc6a0_Point point;
};

// Reasoned: the record that holds this part at 0x68; its point is at 0x00.
struct FUN_140ebc6a0_Outer
{
    FUN_140ebc6a0_Point point; // 0x00
};

struct FUN_140ebc6a0_Inner
{
    void FUN_140ebc6a0(FUN_140ebc6a0_Result* result) const;
};

// Copies the record's point into the result, then marks it kind 0.
void FUN_140ebc6a0_Inner::FUN_140ebc6a0(FUN_140ebc6a0_Result* result) const
{
    const FUN_140ebc6a0_Outer* outer = reinterpret_cast<const FUN_140ebc6a0_Outer*>(reinterpret_cast<const char*>(this) - 0x68);
    result->point.x = outer->point.x;
    result->point.y = outer->point.y;
    uint32_t z = outer->point.z;
    result->kind = 0;
    result->point.z = z;
}
}   // namespace f4m_140ebc6a0
