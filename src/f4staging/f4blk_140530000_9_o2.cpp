// src/f4staging/f4blk_140530000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140539000
namespace f4m_140539000 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140539000(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140539000

// @f4 0x140539040
namespace f4m_140539040 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140539040(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140539040

// @f4 0x1405390a0
namespace f4m_1405390a0 {
struct Target;
void FUN_140035720(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405390a0(Target** slot)
{
    FUN_140035720(*slot);
    return 1;
}
}   // namespace f4m_1405390a0

// @f4 0x140539110
namespace f4m_140539110 {
// FUN_140539110: a visitor's step for one item. An item of the kind in DAT_1459da170 goes to FUN_14054b260 with the
// visitor's owner; any other is handed, with the six values the visitor carries, to FUN_140544480, whose answer is
// or-ed into the visitor's found flag. A null item is passed over. Always returns 1. The visitor and the item are
// private stand-ins in own words.

class ItemKind;
class Owner;

struct Item
{
    uint8_t unknown000[0x8];
    ItemKind* kind;
};

extern ItemKind* DAT_1459da170;

void FUN_14054b260(Owner* owner);
bool FUN_140544480(void* first, void* second, Item* const& item, void* third, void* fourth, void* fifth, void* sixth);

struct ItemVisitor
{
    int FUN_140539110(Item* const& item);

    Owner* owner;
    bool* found;
    void* forwarded[6];   // handed on to FUN_140544480
};

int ItemVisitor::FUN_140539110(Item* const& item)
{
    if (item)
    {
        if (item->kind == DAT_1459da170)
        {
            FUN_14054b260(owner);
            return 1;
        }
        *found = FUN_140544480(forwarded[0], forwarded[1], item, forwarded[2], forwarded[3], forwarded[4], forwarded[5]) || *found;
    }
    return 1;
}
}   // namespace f4m_140539110

// @f4 0x140539240
namespace f4m_140539240 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21d0;

// Object with a flag pointer at +0x00 and several handle and pointer fields.
struct Owner {
    uint8_t* flag00;
    void* value08;
    void* value10;
    uint8_t** flagPointer18;
    uint8_t* flag20;
    void* value28;
    void** value30;
    void* value38;
};

void* FUN_141b41fe0(void* value);
bool FUN_141b46ab0(void* first, void* second, bool flag);
bool FUN_140532e60(void* first, void** second, int code, void* third, void* fourth);
void FUN_140538f00(void* value);
void FUN_141262e90(void* singleton, const char* message);
int FUN_1426f4780(void* first, void* second);

// Generic step: validates the argument pair, then records the outcome in the flag at +0x20.
int FUN_140539240(Owner* owner, void* argument)
{
    bool proceed = true;
    if (*owner->flag00 != 0) {
        void* first = FUN_141b41fe0(owner->value08);
        void* second = FUN_141b41fe0(argument);
        proceed = FUN_141b46ab0(second, first, false);
    }

    if (proceed) {
        FUN_140538f00(owner->value10);

        uint8_t* loggedFlag = *owner->flagPointer18;
        if (*loggedFlag == 0) {
            *loggedFlag = 1;
            FUN_141262e90(DAT_1458e0ae0, &DAT_142ca21d0);
        }

        void* head = *owner->value30;
        int matched;
        if (FUN_140532e60(owner->value28, owner->value30, FUN_1426f4780(head, argument), argument, owner->value38) || *owner->flag20 != 0) {
            matched = true;
        } else {
            matched = false;
        }
        *owner->flag20 = matched;
    }
    return 1;
}

}   // namespace f4m_140539240

// @f4 0x140539330
namespace f4m_140539330 {
struct TextLog;
struct PropertyDumper;

// Interned string handle.
struct FixedString
{
    const void* entry;
};

// Property group whose name heads the listing.
struct PropertyGroup
{
    void* vtable;
    FixedString name;
};

extern TextLog* DAT_1458e0ae0;

void FUN_140537d90(PropertyDumper* dumper);
int32_t FUN_141b42170(const FixedString* text);
const char* FUN_141b41fe0(const FixedString* text);
void FUN_141262e90(TextLog* log, const char* format, ...);

// Writes the group heading once, before the first property of the group is listed.
struct GroupHeading
{
    bool* written;
    PropertyDumper* dumper;
    PropertyGroup** group;

    void FUN_140539330();
};

void GroupHeading::FUN_140539330()
{
    if (!*written)
    {
        *written = true;
        FUN_140537d90(dumper);
        if (FUN_141b42170(&(*group)->name) == 0)
        {
            FUN_141262e90(DAT_1458e0ae0, "\tUngrouped Auto Properties:");
        }
        else
        {
            FUN_141262e90(DAT_1458e0ae0, "\t%s:", FUN_141b41fe0(&(*group)->name));
        }
    }
}
}   // namespace f4m_140539330

// @f4 0x140539770
namespace f4m_140539770 {
// FUN_140539770: a one-time step (a closure over a done flag, an object and a named entry): the first time, it marks
// itself done, hands the object to FUN_140538210 and writes a message to the log in DAT_1458e0ae0, the text in
// DAT_142ca22ac with the entry's name, or the text in DAT_142ca2290 when the name is empty. The closure, the entry, its
// name and the log are private stand-ins in own words; the message texts are placeholder globals.

struct EntryName
{
    uint32_t FUN_141b42170() const;      // the name's length
    const char* FUN_141b41fe0() const;   // the name's text

    uint8_t unknown000[0x8];
};

struct NamedEntry
{
    uint8_t unknown000[0x8];
    EntryName name;
};

struct MessageLog;
struct StepTarget;

extern MessageLog* DAT_1458e0ae0;   // the log
extern const char DAT_142ca2290[];  // the message for an unnamed entry
extern const char DAT_142ca22ac[];  // the message with the entry's name

void FUN_141262e90(MessageLog* log, const char* format, ...);
void FUN_140538210(StepTarget* target);

struct OneTimeStep
{
    void FUN_140539770();

    bool* done;
    StepTarget* target;
    NamedEntry** entry;
};

void OneTimeStep::FUN_140539770()
{
    if (!*done)
    {
        *done = true;
        FUN_140538210(target);
        if ((*entry)->name.FUN_141b42170() == 0)
            FUN_141262e90(DAT_1458e0ae0, DAT_142ca2290);
        else
            FUN_141262e90(DAT_1458e0ae0, DAT_142ca22ac, (*entry)->name.FUN_141b41fe0());
    }
}
}   // namespace f4m_140539770

// @f4 0x140539bb0
namespace f4m_140539bb0 {
struct ScriptLogHeader;
struct DebugLogger;

struct FixedString
{
    const void* entry;
};

struct PropertyGroup
{
    const void* vtable;
    FixedString name;
};

struct PropertyGroupLog
{
    bool* headerWritten;
    ScriptLogHeader* scriptHeader;
    const PropertyGroup* const* group;
};

extern DebugLogger* DAT_1458e0ae0;

void FUN_140538690(ScriptLogHeader* header);
void FUN_141262e90(DebugLogger* logger, const char* format, ...);
const char* FUN_141b41fe0(const FixedString* string);
uint32_t FUN_141b42170(const FixedString* string);

void FUN_140539bb0(PropertyGroupLog* log)
{
    if (!*log->headerWritten)
    {
        *log->headerWritten = true;
        FUN_140538690(log->scriptHeader);

        if (FUN_141b42170(&(*log->group)->name) == 0)
        {
            return FUN_141262e90(DAT_1458e0ae0, "\tUngrouped Auto Properties:");
        }
        return FUN_141262e90(DAT_1458e0ae0, "\t%s:", FUN_141b41fe0(&(*log->group)->name));
    }
}
}   // namespace f4m_140539bb0

// @f4 0x140539ff0
namespace f4m_140539ff0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

struct PropertyGroup
{
    void* owner;        // 0x00
    FixedString name;   // 0x08
};

struct ScriptLog;
struct ScriptInfo;

extern ScriptLog* DAT_1458e0ae0;

void FUN_141262e90(ScriptLog* log, const char* format, ...);
void FUN_140538ac0(ScriptInfo* info);
int FUN_141b42170(FixedString* string);
const char* FUN_141b41fe0(FixedString* string);

// Writes the group header the first time a property of the group is printed.
struct GroupHeaderPrinter
{
    bool* printed;            // 0x00
    ScriptInfo* info;         // 0x08
    PropertyGroup** group;    // 0x10

    void FUN_140539ff0();
};

void GroupHeaderPrinter::FUN_140539ff0()
{
    if (!*printed)
    {
        *printed = true;
        FUN_140538ac0(info);
        if (FUN_141b42170(&(*group)->name) == 0)
            FUN_141262e90(DAT_1458e0ae0, "\tUngrouped Auto Properties:");
        else
            FUN_141262e90(DAT_1458e0ae0, "\t%s:", FUN_141b41fe0(&(*group)->name));
    }
}
}   // namespace f4m_140539ff0
