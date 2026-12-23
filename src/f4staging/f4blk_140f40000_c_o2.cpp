// src/f4staging/f4blk_140f40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140f4c040
namespace f4m_140f4c040 {
extern int DAT_145ad4308;
extern unsigned char DAT_145ad4300[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5990();

void* FUN_140f4c040()
{
    if ((DAT_145ad4308 & 1) == 0)
    {
        DAT_145ad4308 = DAT_145ad4308 | 1;
        FUN_141b41d40(DAT_145ad4300, "Run");
        FUN_142936bcc(FUN_142be5990);
    }
    return DAT_145ad4300;
}
}   // namespace f4m_140f4c040

// @f4 0x140f4c0a0
namespace f4m_140f4c0a0 {
extern int DAT_145ad4318;
extern unsigned char DAT_145ad4310[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be59a0();

void* FUN_140f4c0a0()
{
    if ((DAT_145ad4318 & 1) == 0)
    {
        DAT_145ad4318 = DAT_145ad4318 | 1;
        FUN_141b41d40(DAT_145ad4310, "SecondaryAttack");
        FUN_142936bcc(FUN_142be59a0);
    }
    return DAT_145ad4310;
}
}   // namespace f4m_140f4c0a0

// @f4 0x140f4c100
namespace f4m_140f4c100 {
extern int DAT_145ad4328;
extern unsigned char DAT_145ad4320[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be59b0();

void* FUN_140f4c100()
{
    if ((DAT_145ad4328 & 1) == 0)
    {
        DAT_145ad4328 = DAT_145ad4328 | 1;
        FUN_141b41d40(DAT_145ad4320, "Sneak");
        FUN_142936bcc(FUN_142be59b0);
    }
    return DAT_145ad4320;
}
}   // namespace f4m_140f4c100

// @f4 0x140f4c160
namespace f4m_140f4c160 {
extern int DAT_145ad4338;
extern unsigned char DAT_145ad4330[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be59c0();

void* FUN_140f4c160()
{
    if ((DAT_145ad4338 & 1) == 0)
    {
        DAT_145ad4338 = DAT_145ad4338 | 1;
        FUN_141b41d40(DAT_145ad4330, "Sprint");
        FUN_142936bcc(FUN_142be59c0);
    }
    return DAT_145ad4330;
}
}   // namespace f4m_140f4c160

// @f4 0x140f4c1c0
namespace f4m_140f4c1c0 {
extern int DAT_145ad4348;
extern unsigned char DAT_145ad4340[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be59d0();

void* FUN_140f4c1c0()
{
    if ((DAT_145ad4348 & 1) == 0)
    {
        DAT_145ad4348 = DAT_145ad4348 | 1;
        FUN_141b41d40(DAT_145ad4340, "ToggleAlwaysRun");
        FUN_142936bcc(FUN_142be59d0);
    }
    return DAT_145ad4340;
}
}   // namespace f4m_140f4c1c0

// @f4 0x140f4c230
namespace f4m_140f4c230 {
extern "C" int FUN_141b22460(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140f4c230 {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void FUN_140f4c230(Cls_140f4c230* self)
{
    void* p = self->ptr28;
    if (p == nullptr) {
        return;
    }
    self->ptr28 = nullptr;
    if (FUN_141b22460(p) != 0) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
}
}   // namespace f4m_140f4c230

// @f4 0x140f4c290
namespace f4m_140f4c290 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140f4c290(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140f4c290

// @f4 0x140f4c440
namespace f4m_140f4c440 {
void FUN_140f4c440(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140f4c440

// @f4 0x140f4c4a0
namespace f4m_140f4c4a0 {
void FUN_140f4c4a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140f4c4a0

// @f4 0x140f4c500
namespace f4m_140f4c500 {
void FUN_140f4c500(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140f4c500

// @f4 0x140f4c590
namespace f4m_140f4c590 {
// Reasoned: sets the flag at 0x20; turning it off clears the value at 0x72.
struct FUN_140f4c590_Object
{
    void FUN_140f4c590(bool on);

    uint8_t  unk00[0x20];
    bool     enabled; // 0x20
    uint8_t  unk21[0x51];
    uint8_t  value;   // 0x72
    uint8_t  value2;  // 0x73
};

void FUN_140f4c590_Object::FUN_140f4c590(bool on)
{
    enabled = on;
    if (!on)
    {
        value = 0;
        value2 = 0;
    }
}
}   // namespace f4m_140f4c590

// @f4 0x140f4c5a0
namespace f4m_140f4c5a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char unk20;
};
void FUN_140f4c5a0(UnknownRecord* record, unsigned char value)
{
    record->unk20 = value;
}
}   // namespace f4m_140f4c5a0

// @f4 0x140f4c5b0
namespace f4m_140f4c5b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    unsigned char unk18;
};
void FUN_140f4c5b0(UnknownRecord* record, unsigned char value)
{
    record->unk18 = value;
}
}   // namespace f4m_140f4c5b0

// @f4 0x140f4c5c0
namespace f4m_140f4c5c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    unsigned char unk08;
};
void FUN_140f4c5c0(UnknownRecord* record, unsigned char value)
{
    record->unk08 = value;
}
}   // namespace f4m_140f4c5c0

// @f4 0x140f4c5d0
namespace f4m_140f4c5d0 {
// src: reasoned - copy int from arg2 into 0xa5c
void FUN_140f4c5d0(void* self, void* other)
{
    *(int*)((char*)self + 0xa5c) = *(int*)other;
}
}   // namespace f4m_140f4c5d0

// @f4 0x140f4c5e0
namespace f4m_140f4c5e0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char unk20;
    unsigned char unk21;
};
void FUN_140f4c5e0(UnknownRecord* record, unsigned char value)
{
    record->unk21 = value;
}
}   // namespace f4m_140f4c5e0

// @f4 0x140f4c5f0
namespace f4m_140f4c5f0 {
// ActivateHandler::ShouldHandleEvent: whether an input event is the "Activate" user event or, while the handler's flag
// at +0x18 is set, the user event FUN_140aa4740 names.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Activate");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Activate", "Jump", ...)
};

extern uint32_t      DAT_145a65838;  // guard bits of the static below
extern BSFixedString DAT_145a65830;  // the static "Activate"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142bcaa20();                  // releases the static at exit

const BSFixedString& FUN_140aa4740();  // another user event name (a static, like the one below)

// Handles the activate control.  src: RTTI
class ActivateHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);

    uint64_t unk08;     // 08
    uint64_t unk10;     // 10
    bool     altEvent;  // 18 (reasoned)
};

bool ActivateHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a65838 & 1)) {
        DAT_145a65838 |= 1;
        DAT_145a65830.BSFixedString::BSFixedString("Activate");
        FUN_142936bcc(FUN_142bcaa20);
    }
    return a_event->QUserEvent() == DAT_145a65830 || (altEvent && a_event->QUserEvent() == FUN_140aa4740());
}
}   // namespace f4m_140f4c5f0

// @f4 0x140f4c680
namespace f4m_140f4c680 {
// AttackBlockHandler::ShouldHandleEvent: while the fighting controls are enabled (FUN_141b20ce0 with 0x40 on
// DAT_1458d0780), whether an input event is the "SecondaryAttack" user event or the one FUN_140f4bf90 names.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("SecondaryAttack");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("SecondaryAttack", "Jump", ...)
};

extern uint32_t      DAT_145ad4318;  // guard bits of the static below
extern BSFixedString DAT_145ad4310;  // the static "SecondaryAttack"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142be59a0();                  // releases the static at exit

struct InputEnableManager_140f4c680 {
    bool FUN_141b20ce0(uint32_t a_controls);  // whether these controls are enabled (reasoned)
};

extern InputEnableManager_140f4c680* DAT_1458d0780;
const BSFixedString& FUN_140f4bf90();  // another user event name (a static, like the one below)

// Handles the attack and block controls.  src: RTTI
class AttackBlockHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool AttackBlockHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (DAT_1458d0780->FUN_141b20ce0(0x40)) {
        if (!(DAT_145ad4318 & 1)) {
            DAT_145ad4318 |= 1;
            DAT_145ad4310.BSFixedString::BSFixedString("SecondaryAttack");
            FUN_142936bcc(FUN_142be59a0);
        }
        if (a_event->QUserEvent() == DAT_145ad4310 || a_event->QUserEvent() == FUN_140f4bf90()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f4c680

// @f4 0x140f4c720
namespace f4m_140f4c720 {
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_142936bcc(void* self);

extern "C" uint32_t DAT_145ad42b8;
extern "C" uint64_t DAT_145ad42b0;
extern "C" uint8_t DAT_142be58c0;
extern "C" const char DAT_142d49090[];

struct FUN_140f4c720_Obj {
    virtual void unk00();
    virtual void unk08();
    virtual uint64_t* unk10();
};

extern "C" bool FUN_140f4c720(void* param_rcx, FUN_140f4c720_Obj* self)
{
    if ((DAT_145ad42b8 & 1) == 0) {
        DAT_145ad42b8 |= 1;
        FUN_141b41d40(&DAT_145ad42b0, DAT_142d49090);
        FUN_142936bcc(&DAT_142be58c0);
    }
    uint64_t* result = self->unk10();
    return *result == DAT_145ad42b0;
}
}   // namespace f4m_140f4c720

// @f4 0x140f4c780
namespace f4m_140f4c780 {
// GrabRotationHandler::ShouldHandleEvent: while the player is holding something (the handle at +0xCE8 of the player,
// DAT_145aa4388, is set), whether an input event is "SecondaryAttack" or one of the two events FUN_140f4bf90 and
// FUN_140f4c160 name.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("SecondaryAttack");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("SecondaryAttack", "Jump", ...)
};

extern uint32_t      DAT_145ad4318;  // guard bits of the static below
extern BSFixedString DAT_145ad4310;  // the static "SecondaryAttack"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142be59a0();                  // releases the static at exit

// The player; only the handle of the object being grabbed is used here.  src: RTTI (PlayerCharacter)
struct PlayerCharacter_140f4c780 {
    uint64_t unk000;  // 000
    uint64_t unk008;  // 008
    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
    uint64_t unk058;  // 058
    uint64_t unk060;  // 060
    uint64_t unk068;  // 068
    uint64_t unk070;  // 070
    uint64_t unk078;  // 078
    uint64_t unk080;  // 080
    uint64_t unk088;  // 088
    uint64_t unk090;  // 090
    uint64_t unk098;  // 098
    uint64_t unk0A0;  // 0A0
    uint64_t unk0A8;  // 0A8
    uint64_t unk0B0;  // 0B0
    uint64_t unk0B8;  // 0B8
    uint64_t unk0C0;  // 0C0
    uint64_t unk0C8;  // 0C8
    uint64_t unk0D0;  // 0D0
    uint64_t unk0D8;  // 0D8
    uint64_t unk0E0;  // 0E0
    uint64_t unk0E8;  // 0E8
    uint64_t unk0F0;  // 0F0
    uint64_t unk0F8;  // 0F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint32_t grabbedHandle;  // CE8 (reasoned)
};

extern PlayerCharacter_140f4c780* DAT_145aa4388;  // the player
const BSFixedString& FUN_140f4bf90();  // the "PrimaryAttack" user event name
const BSFixedString& FUN_140f4c160();  // another user event name

// Handles turning a grabbed object.  src: RTTI
class GrabRotationHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool GrabRotationHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (DAT_145aa4388->grabbedHandle) {
        if (!(DAT_145ad4318 & 1)) {
            DAT_145ad4318 |= 1;
            DAT_145ad4310.BSFixedString::BSFixedString("SecondaryAttack");
            FUN_142936bcc(FUN_142be59a0);
        }
        if (a_event->QUserEvent() == DAT_145ad4310 || a_event->QUserEvent() == FUN_140f4bf90() ||
            a_event->QUserEvent() == FUN_140f4c160()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f4c780

// @f4 0x140f4c840
namespace f4m_140f4c840 {
// JumpHandler::ShouldHandleEvent: whether an input event is the "Jump" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("Jump");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Jump", "Jump", ...)
};

extern uint32_t      DAT_145a65848;  // guard bits of the static below
extern BSFixedString DAT_145a65840;  // the static "Jump"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142bcaa30();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class JumpHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool JumpHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a65848 & 1)) {
        DAT_145a65848 |= 1;
        DAT_145a65840.BSFixedString::BSFixedString("Jump");
        FUN_142936bcc(FUN_142bcaa30);
    }
    return a_event->QUserEvent() == DAT_145a65840;
}
}   // namespace f4m_140f4c840

// @f4 0x140f4c8a0
namespace f4m_140f4c8a0 {
// LookHandler::ShouldHandleEvent: whether an input event is the "Look" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Look");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Look", "Jump", ...)
};

extern uint32_t      DAT_145a591e8;  // guard bits of the static below
extern BSFixedString DAT_145a591e0;  // the static "Look"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142bc3aa0();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class LookHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool LookHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a591e8 & 1)) {
        DAT_145a591e8 |= 1;
        DAT_145a591e0.BSFixedString::BSFixedString("Look");
        FUN_142936bcc(FUN_142bc3aa0);
    }
    return a_event->QUserEvent() == DAT_145a591e0;
}
}   // namespace f4m_140f4c8a0

// @f4 0x140f4c900
namespace f4m_140f4c900 {
// MeleeThrowHandler::ShouldHandleEvent: whether an input event is the "Melee" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("Melee");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Melee", "Jump", ...)
};

extern uint32_t      DAT_145ad42e8;  // guard bits of the static below
extern BSFixedString DAT_145ad42e0;  // the static "Melee"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142be5970();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class MeleeThrowHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool MeleeThrowHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145ad42e8 & 1)) {
        DAT_145ad42e8 |= 1;
        DAT_145ad42e0.BSFixedString::BSFixedString("Melee");
        FUN_142936bcc(FUN_142be5970);
    }
    return a_event->QUserEvent() == DAT_145ad42e0;
}
}   // namespace f4m_140f4c900

// @f4 0x140f4c960
namespace f4m_140f4c960 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

extern int DAT_145a591c8;
extern int DAT_145a591d8;
extern void* DAT_145a591c0;
extern void* DAT_145a591d0;
Object5* FUN_14083d630(void*);
Object3* FUN_14083d6b0(void*);
Object4* FUN_14083d710(void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bc3a80();
void FUN_142bc3a90();

bool FUN_140f4c960(void* apArg1, Object* apArg2)
{
    if ((DAT_145a591d8 & 1) == 0)
    {
        DAT_145a591d8 = DAT_145a591d8 | 1;
        FUN_141b41d40(&DAT_145a591d0, "Forward");
        FUN_142936bcc(FUN_142bc3a90);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a591d0)
    {
        if ((DAT_145a591c8 & 1) == 0)
        {
            DAT_145a591c8 = DAT_145a591c8 | 1;
            FUN_141b41d40(&DAT_145a591c0, "Back");
            FUN_142936bcc(FUN_142bc3a80);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a591c0)
        {
            Object3* result7 = (Object3*)FUN_14083d6b0(DAT_145a591c0);
            Object2* result8 = (Object2*)apArg2->vf2();
            Object5* value14 = (Object5*)result7;
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                Object4* result9 = (Object4*)FUN_14083d710(result7->m0);
                Object2* result10 = (Object2*)apArg2->vf2();
                Object5* value13 = (Object5*)result9;
                if ((void*)result10->m0 != (void*)result9->m0)
                {
                    Object5* result11 = (Object5*)FUN_14083d630(result9->m0);
                    Object2* result12 = (Object2*)apArg2->vf2();
                    if ((void*)result12->m0 != (void*)result11->m0)
                    {
                        return false;
                    }
                    value13 = result11;
                }
                value14 = value13;
            }
        }
    }
    return true;
}
}   // namespace f4m_140f4c960

// @f4 0x140f4ca70
namespace f4m_140f4ca70 {
// ReadyWeaponHandler::ShouldHandleEvent: whether an input event is the "ReadyWeapon" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("ReadyWeapon");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("ReadyWeapon", "Jump", ...)
};

extern uint32_t      DAT_145a65858;  // guard bits of the static below
extern BSFixedString DAT_145a65850;  // the static "ReadyWeapon"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142bcaa40();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class ReadyWeaponHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool ReadyWeaponHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a65858 & 1)) {
        DAT_145a65858 |= 1;
        DAT_145a65850.BSFixedString::BSFixedString("ReadyWeapon");
        FUN_142936bcc(FUN_142bcaa40);
    }
    return a_event->QUserEvent() == DAT_145a65850;
}
}   // namespace f4m_140f4ca70

// @f4 0x140f4cad0
namespace f4m_140f4cad0 {
// RunHandler::ShouldHandleEvent: whether an input event is the "Run" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Run");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Run", "Jump", ...)
};

extern uint32_t      DAT_145ad4308;  // guard bits of the static below
extern BSFixedString DAT_145ad4300;  // the static "Run"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142be5990();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class RunHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool RunHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145ad4308 & 1)) {
        DAT_145ad4308 |= 1;
        DAT_145ad4300.BSFixedString::BSFixedString("Run");
        FUN_142936bcc(FUN_142be5990);
    }
    return a_event->QUserEvent() == DAT_145ad4300;
}
}   // namespace f4m_140f4cad0

// @f4 0x140f4cb30
namespace f4m_140f4cb30 {
extern const char DAT_142cb5548[];        // "Sneak"
extern unsigned __int64 DAT_145ad4320;    // the SneakStr handle
extern unsigned DAT_145ad4328;            // its one-time-initialization guard
extern unsigned __int64 DAT_1458ceb28;    // PlayerCamera singleton storage

void FUN_141b41d40(__int64, __int64);     // BSFixedString::BSFixedString(const char*)  // src: PDB 1.10.155
void FUN_142936bcc(__int64);              // register an atexit callback
void FUN_142be59b0();                     // dynamic atexit destructor for SneakStr  // src: PDB 1.10.155
bool FUN_14124e7f0(unsigned __int64, int);// PlayerCamera::QCameraEquals  // src: PDB 1.10.155

// An eight-byte string handle holding one const char*. // src: CommonLibF4
struct BSFixedString
{
	const char* pData;
};

// The first three virtual slots of the input-event interface. // src: PDB 1.10.155
struct InputEvent
{
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual BSFixedString* QUserEvent() = 0;  // +0x10
};

// SneakHandler::ShouldHandleEvent  // src: PDB 1.10.155
bool FUN_140f4cb30(void* self, InputEvent* apEvent)
{
	if ((DAT_145ad4328 & 1) == 0)
	{
		DAT_145ad4328 |= 1;
		FUN_141b41d40((__int64)&DAT_145ad4320, (__int64)DAT_142cb5548);
		FUN_142936bcc((__int64)&FUN_142be59b0);
	}
	return apEvent->QUserEvent()->pData == (const char*)DAT_145ad4320
		&& !FUN_14124e7f0(DAT_1458ceb28, 12);
}
}   // namespace f4m_140f4cb30

// @f4 0x140f4cc60
namespace f4m_140f4cc60 {
struct BSStringPool;

struct BSFixedString
{
  BSStringPool *pData;
};

struct InputEvent
{
  void *__vftable;
};

struct TogglePOVHandler
{
  bool ShouldHandleEvent(InputEvent *apEvent);  // src: PDB 1.10.155
};

extern const char DAT_142d07bd0[];
extern unsigned __int64 DAT_145a59220;
extern unsigned int DAT_145a59228;

extern void FUN_141b41d40(void *aString, const void *aSource);
extern void FUN_142936bcc(void (*aFunc)());
extern void FUN_142bc3ae0();

bool TogglePOVHandler::ShouldHandleEvent(InputEvent *apEvent)
{
  unsigned guard = DAT_145a59228;
  if ((guard & 1) == 0)
  {
    DAT_145a59228 = guard | 1;
    FUN_141b41d40((void *)&DAT_145a59220, (const void *)DAT_142d07bd0);
    FUN_142936bcc(FUN_142bc3ae0);
  }
  void **vtable = *(void ***)apEvent;
  const BSFixedString *pUserEvent = ((const BSFixedString *(*)(InputEvent *))(vtable[2]))(apEvent);
  return pUserEvent->pData == *(BSStringPool **)&DAT_145a59220;
}
}   // namespace f4m_140f4cc60

// @f4 0x140f4ccc0
namespace f4m_140f4ccc0 {
// ToggleRunHandler::ShouldHandleEvent: whether an input event is the "ToggleAlwaysRun" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("ToggleAlwaysRun");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("ToggleAlwaysRun", "Jump", ...)
};

extern uint32_t      DAT_145ad4348;  // guard bits of the static below
extern BSFixedString DAT_145ad4340;  // the static "ToggleAlwaysRun"
int  FUN_142936bcc(void (*a_func)());  // atexit
void FUN_142be59d0();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class ToggleRunHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool ToggleRunHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145ad4348 & 1)) {
        DAT_145ad4348 |= 1;
        DAT_145ad4340.BSFixedString::BSFixedString("ToggleAlwaysRun");
        FUN_142936bcc(FUN_142be59d0);
    }
    return a_event->QUserEvent() == DAT_145ad4340;
}
}   // namespace f4m_140f4ccc0

// @f4 0x140f4cd20
namespace f4m_140f4cd20 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140f4c440(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140f4cd20(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140f4c440(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140f4cd20
