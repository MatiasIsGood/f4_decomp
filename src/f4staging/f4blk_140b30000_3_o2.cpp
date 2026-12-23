// src/f4staging/f4blk_140b30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x140b33060
namespace f4m_140b33060 {
void FUN_141b41d70();
void FUN_141b41ed0();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b33060(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x8));
    if (value1 != 0) {
        if (arg0 != arg1) {
            FUN_141b41ed0();
        }
        return;
    }
    FUN_141b41d70();
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = 1;
}
}   // namespace f4m_140b33060

// @f4 0x140b33130
namespace f4m_140b33130 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_140b33130(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_140b33130

// @f4 0x140b331e0
namespace f4m_140b331e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b331e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b331e0

// @f4 0x140b33230
namespace f4m_140b33230 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b33230 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b33230 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b33230* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b33230* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b33230(void* context, Entry140b33230** item)
{
    EntryManager140b33230* manager = DAT_1458cd0a0;
    Entry140b33230* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b33230

// @f4 0x140b33420
namespace f4m_140b33420 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

char* FUN_140a504a0();
void FUN_140ae2030(char*);
void FUN_1404e7ca0(char*);
void FUN_140b325a0(char*);
extern char DAT_142d1d0d8[];
extern char DAT_142d1d188[];
extern uint8_t DAT_145a6722d;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b33420(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d1d0d8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d1d188;
    uint8_t value1 = DAT_145a6722d;
    if (value1 == 0) {
        char* result2 = FUN_140a504a0();
        FUN_140ae2030(result2);
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value5 != 0) {
        FUN_1404e7ca0(value5);
        int value7 = DAT_1438cce00;
        if (value7 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
    }
    FUN_140b325a0(arg0);
}
}   // namespace f4m_140b33420

// @f4 0x140b335f0
namespace f4m_140b335f0 {
void FUN_142110390(void*, const char*, int);

void FUN_140b335f0(void* apArg1)
{
    FUN_142110390(apArg1, "HideMenu", 0);
    FUN_142110390(apArg1, "ExecuteCommand", 1);
    FUN_142110390(apArg1, "PlaySound", 3);
}
}   // namespace f4m_140b335f0

// @f4 0x140b33710
namespace f4m_140b33710 {
extern uint8_t DAT_145a6722c;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b33710(char* arg0)
{
    uint8_t value1 = DAT_145a6722c;
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xE8));
        if (value2 == 0) {
            *reinterpret_cast<uint8_t*>((arg0 + 0xE8)) = 1;
        }
    }
}
}   // namespace f4m_140b33710

// @f4 0x140b33740
namespace f4m_140b33740 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Scope140b33740
{
    explicit Scope140b33740(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    void Leave() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class UIMessageQueue;

extern "C" BSFixedString* FUN_14204b370();
extern "C" void FUN_14204cb90(UIMessageQueue* queue, const BSFixedString& message, int type);
extern "C" void FUN_141b41d40(void* str, const char* text);
extern "C" int atexit(void (*func)());

class UIMessageQueue
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class Base48
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class FullObject
{
public:
    uint8_t pad0[0x48];
    Base48 base; // +0x48
};

extern UIMessageQueue* DAT_1458d0ac8;
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern BSFixedString DAT_145a67268;
extern FullObject* DAT_145aa4388;
extern char DAT_142c4bb83[];
void DAT_142b57d10();

void FUN_140b33740()
{
    Scope140b33740 scope(0x42);

    UIMessageQueue* queue = DAT_1458d0ac8;
    FUN_14204cb90(queue, *FUN_14204b370(), 3);

    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }

    if (DAT_145a67268.pData != DAT_1458d4170.pData)
        DAT_145aa4388->base.Push(DAT_145a67268);

    scope.Leave();
}
}   // namespace f4m_140b33740

// @f4 0x140b33a90
namespace f4m_140b33a90 {
uint64_t FUN_140b33810(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, uint64_t, uint8_t, uint8_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_140b33a90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140b33810(arg1, arg2, reinterpret_cast<uintptr_t>(DAT_142c4bb83), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), 0, static_cast<uint64_t>(0), static_cast<uint64_t>(0), 0, 0);
    return callResult1;
}
}   // namespace f4m_140b33a90

// @f4 0x140b33ad0
namespace f4m_140b33ad0 {
extern uint32_t DAT_14377dbdc;

void FUN_140b33810(const char*, int, int, uint32_t, int, int64_t, int64_t, bool, uint8_t);

void FUN_140b33ad0()
{
    FUN_140b33810("remoteaccess", 0, 0, 1, 0, 0, 0, true, 0);
    DAT_14377dbdc = 0x1300;
}
}   // namespace f4m_140b33ad0

// @f4 0x140b33b20
namespace f4m_140b33b20 {
extern const char DAT_142c4bb83[];

void FUN_140b33810(const char*, void*, const char*, uint32_t, int, int64_t, const char*, bool, bool);
void* FUN_141b41fe0();

void FUN_140b33b20()
{
    FUN_140b33810("pipboybootsequence", FUN_141b41fe0(), DAT_142c4bb83, 1, 0, 0, "PipboyOpeningSequenceMenu", true, true);
}
}   // namespace f4m_140b33b20

// @f4 0x140b33b70
namespace f4m_140b33b70 {
extern void* DAT_1458d0ac8;

void* FUN_14204b370();
void FUN_14204cb90(void*, void*, int);

void FUN_140b33b70()
{
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204b370(), 0);
}
}   // namespace f4m_140b33b70

// @f4 0x140b33ba0
namespace f4m_140b33ba0 {
extern "C" void FUN_1404e1670(void* self);
extern "C" void FUN_140153f00(void* self);
extern "C" void FUN_1404e2250(void* self, void* arg);
extern "C" void FUN_1404e29b0(void* self, void* a, uint32_t b, void* c);
extern "C" void FUN_1404e16f0(void* self);
extern "C" void* DAT_145a67220;
extern "C" void* DAT_145a67250;

struct Cls_140b33ba0 {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" void FUN_140b33ba0(Cls_140b33ba0* self, void* arg)
{
    uint8_t buf[0x78];
    FUN_1404e1670(buf);
    FUN_140153f00(buf);
    FUN_1404e2250(buf, arg);
    void* rax = DAT_145a67220;
    void* r9 = DAT_145a67250;
    void* rdx = self->unk_e0;
    *reinterpret_cast<void**>(buf + 0x58) = rax;
    FUN_1404e29b0(buf, rdx, 1, r9);
    FUN_1404e16f0(buf);
}
}   // namespace f4m_140b33ba0

// @f4 0x140b33c20
namespace f4m_140b33c20 {
extern "C" void* DAT_142d1d1d8;
extern "C" void* DAT_142d1d288;
extern "C" char DAT_1458d08b3;
extern "C" void* DAT_1458d0ac8;
extern "C" void* FUN_14204bd30();
extern "C" void FUN_14204cb90(void* a, void* b, int c);
extern "C" void FUN_140b33420(void* self);

struct PipboyOpeningSequenceMenu_140b33c20 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void FUN_140b33c20(PipboyOpeningSequenceMenu_140b33c20* self)
{
    self->vtable = &DAT_142d1d1d8;
    self->vtable10 = &DAT_142d1d288;
    if (DAT_1458d08b3 == 0) {
        void* rbx = DAT_1458d0ac8;
        void* rax = FUN_14204bd30();
        FUN_14204cb90(rbx, rax, 1);
    }
    FUN_140b33420(self);
}
}   // namespace f4m_140b33c20

// @f4 0x140b33d10
namespace f4m_140b33d10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b33d10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33d10

// @f4 0x140b33d90
namespace f4m_140b33d90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b33d90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33d90

// @f4 0x140b33e10
namespace f4m_140b33e10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b33e10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33e10

// @f4 0x140b33e90
namespace f4m_140b33e90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b33e90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33e90

// @f4 0x140b33f10
namespace f4m_140b33f10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b33f10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33f10

// @f4 0x140b33f80
namespace f4m_140b33f80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b33f80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b33f80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b33f80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b33f80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b33f80(void* context, Entry140b33f80** item)
{
    EntryManager140b33f80* manager = DAT_1458cd0a0;
    Entry140b33f80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b33f80

// @f4 0x140b33fd0
namespace f4m_140b33fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b33fd0(ManagedObject* const& object)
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
}   // namespace f4m_140b33fd0
