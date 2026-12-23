// src/f4staging/f4blk_140ab0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

// @f4 0x140ab1080
namespace f4m_140ab1080 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_140a83880(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_140ab1080(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_140a83880(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140ab1080

// @f4 0x140ab1220
namespace f4m_140ab1220 {
struct FixedString_140ab1220 {
    uint64_t b000;
    uint64_t b008;
    uint32_t b010;
    uint8_t b014;
    uint8_t b015;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int FUN_140ab1220(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_140ab1220::FUN_140ab1220(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 22;
        if (needed > 22) {
            needed = 22;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_140ab1220

// @f4 0x140ab19d0
namespace f4m_140ab19d0 {
struct Object;
struct HUDRollover;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    uint8_t pad11[0x7];
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
    unsigned char m1b;
    unsigned char m1c;
};

struct HUDRollover
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0xef];
    unsigned char mf8;
    uint8_t padf9[0x7];
    unsigned char m100;
    uint8_t pad101[0x17f];
    unsigned char m280;
    uint8_t pad281[0xaf];
    unsigned char m330;
    uint8_t pad331[0xaf];
    unsigned char m3e0;
    uint8_t pad3e1[0x97];
    unsigned char m478;
};

extern unsigned char DAT_142d19374[];
void FUN_140a22cc0(void*, void*);
void FUN_140b05080(void*, void*);
void FUN_140b050d0(void*, bool);
void FUN_140b05110(void*, unsigned char);
void FUN_1412c13d0(void*, void*, int, bool);
void* FUN_141b41fe0(void*);
uint32_t FUN_141b42170(void*);
void* FUN_141b42740(void*, void*);
void FUN_141b427e0(void*);
void FUN_1420f0aa0(void*, const char*, int);
void* FUN_14210dbe0(void*, void*);
void FUN_14210dd70(void*);
void FUN_14210dfb0(void*, unsigned char);

void FUN_140ab19d0(HUDRollover* apThis, Object* arRolloverParams)
{
    FUN_140a22cc0(apThis, arRolloverParams);
    uint32_t result2 = FUN_141b42170(&arRolloverParams->m8);
    {
        __int64 tmp;
        unsigned char tmp2[464];
        if (result2 == 0)
        {
            FUN_140b05110(&apThis->m3e0, 0);
        }
        else
        {
            void* result4 = FUN_141b41fe0(&arRolloverParams->m8);
            FUN_140b05110(&apThis->m3e0, 1);
            void* result6 = FUN_141b42740(&tmp, result4);
            FUN_140b05080(&apThis->m3e0, result6);
            FUN_141b427e0(&tmp);
            FUN_140b050d0(&apThis->m3e0, (arRolloverParams->m18 == 0));
        }
        uint32_t result10 = FUN_141b42170(arRolloverParams);
        if (result10 == 0)
        {
            FUN_14210dbe0(tmp2, &apThis->mf8);
            FUN_14210dfb0(tmp2, 0);
        }
        else
        {
            void* result13 = FUN_141b41fe0(arRolloverParams);
            FUN_14210dbe0(tmp2, &apThis->mf8);
            FUN_14210dfb0(tmp2, 1);
            FUN_1412c13d0(&apThis->m100, result13, 0, true);
        }
        FUN_14210dd70(tmp2);
        uint32_t result18 = FUN_141b42170(&arRolloverParams->m10);
        if (result18 != 0)
        {
            void* result19 = FUN_141b41fe0(&arRolloverParams->m10);
            FUN_140b05110(&apThis->m478, 1);
            void* result21 = FUN_141b42740(&tmp, result19);
            FUN_140b05080(&apThis->m478, result21);
            FUN_141b427e0(&tmp);
            FUN_140b050d0(&apThis->m478, (arRolloverParams->m19 == 0));
        }
        else
        {
            if (arRolloverParams->m1a != 0)
            {
                FUN_140b05110(&apThis->m478, 1);
                void* result26 = FUN_141b42740(&tmp, DAT_142d19374);
                FUN_140b05080(&apThis->m478, result26);
                FUN_141b427e0(&tmp);
                FUN_140b050d0(&apThis->m478, (arRolloverParams->m18 == 0));
            }
            else
            {
                FUN_140b05110(&apThis->m478, 0);
            }
        }
        uint8_t value35 = arRolloverParams->m1b;
        FUN_14210dbe0(tmp2, &apThis->m280);
        FUN_14210dfb0(tmp2, value35);
        FUN_14210dd70(tmp2);
        uint8_t value39 = arRolloverParams->m1c;
        FUN_14210dbe0(tmp2, &apThis->m330);
        FUN_14210dfb0(tmp2, value39);
        FUN_14210dd70(tmp2);
    }
    FUN_1420f0aa0(&apThis->m8, "AdjustRolloverPositions", 0);
}
}   // namespace f4m_140ab19d0

// @f4 0x140ab1c30
namespace f4m_140ab1c30 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void FUN_14210dbe0(DisplayObjectView* view, void* member);  // builds the view
void FUN_14210dd70(DisplayObjectView* view);                // destroys it
void FUN_14210dfb0(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. A panel: its display at +0xf8 and two parts at +0x3e0 and +0x478.
struct HiddenPanel {
    char unk000[0xf8];
    char display[8];   // 0F8
    char unk100[0x2e0];
    char first[8];     // 3E0
    char unk3E8[0x90];
    char second[8];    // 478
};

void FUN_140b05110(void* part, bool shown);  // shows or hides a part
void FUN_140a22ce0(HiddenPanel* panel);      // finishes hiding the panel

// src: reasoned name. Hides the panel's display (through a temporary view) and both parts, then finishes hiding it.
void FUN_140ab1c30(HiddenPanel* panel)
{
    {
        DisplayObjectView view;
        FUN_14210dbe0(&view, panel->display);
        FUN_14210dfb0(&view, false);
        FUN_14210dd70(&view);
    }
    FUN_140b05110(panel->first, false);
    FUN_140b05110(panel->second, false);
    FUN_140a22ce0(panel);
}
}   // namespace f4m_140ab1c30

// @f4 0x140ab1ca0
namespace f4m_140ab1ca0 {
struct Object;
struct Local8;

struct Member3e0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x3e0];
	Member3e0_Object k3e0;
};

struct Local8
{
	char pad00[0x8];
};

void FUN_140b05110(void*, unsigned char);
unsigned __int64 FUN_141b42740(void*, unsigned __int64);
void FUN_140b05080(void*, unsigned __int64);
void FUN_141b427e0(void*);

void FUN_140ab1ca0(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	FUN_140b05110(&apThis->k3e0, 1);
	unsigned __int64 r1 = FUN_141b42740(&kLocal8, auiArg1);
	FUN_140b05080(&apThis->k3e0, r1);
	FUN_141b427e0(&kLocal8);
}
}   // namespace f4m_140ab1ca0

// @f4 0x140ab1d20
namespace f4m_140ab1d20 {
struct Object;
struct Local8;

struct Member478_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x478];
	Member478_Object k478;
};

struct Local8
{
	char pad00[0x8];
};

void FUN_140b05110(void*, unsigned char);
unsigned __int64 FUN_141b42740(void*, unsigned __int64);
void FUN_140b05080(void*, unsigned __int64);
void FUN_141b427e0(void*);

void FUN_140ab1d20(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	FUN_140b05110(&apThis->k478, 1);
	unsigned __int64 r1 = FUN_141b42740(&kLocal8, auiArg1);
	FUN_140b05080(&apThis->k478, r1);
	FUN_141b427e0(&kLocal8);
}
}   // namespace f4m_140ab1d20

// @f4 0x140ab1da0
namespace f4m_140ab1da0 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void FUN_14210dbe0(DisplayObjectView* view, void* member);  // builds the view
void FUN_14210dd70(DisplayObjectView* view);                // destroys it

void FUN_14210dfb0(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0x280.
struct DisplayOwner280 {
    char unk000[0x280];
    char member[8];  // 280
};

// src: reasoned name (one instance of a template). Shows or hides the display member through a temporary view.
void FUN_140ab1da0(DisplayOwner280* owner, bool visible)
{
    DisplayObjectView view;
    FUN_14210dbe0(&view, owner->member);
    FUN_14210dfb0(&view, visible);
    FUN_14210dd70(&view);
}
}   // namespace f4m_140ab1da0

// @f4 0x140ab1df0
namespace f4m_140ab1df0 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void FUN_14210dbe0(DisplayObjectView* view, void* member);  // builds the view
void FUN_14210dd70(DisplayObjectView* view);                // destroys it

void FUN_14210dfb0(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0x330.
struct DisplayOwner330 {
    char unk000[0x330];
    char member[8];  // 330
};

// src: reasoned name (one instance of a template). Shows or hides the display member through a temporary view.
void FUN_140ab1df0(DisplayOwner330* owner, bool visible)
{
    DisplayObjectView view;
    FUN_14210dbe0(&view, owner->member);
    FUN_14210dfb0(&view, visible);
    FUN_14210dd70(&view);
}
}   // namespace f4m_140ab1df0

// @f4 0x140ab1e80
namespace f4m_140ab1e80 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void FUN_14210dbe0(DisplayObjectView* view, void* member);  // builds the view
void FUN_14210dd70(DisplayObjectView* view);                // destroys it
void FUN_14210dfb0(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. A panel: its display at +0xf8 and the text it shows at +0x100.
struct TextPanel {
    char unk000[0xf8];
    char display[8];  // 0F8
    char text[8];     // 100
};

void FUN_1412c13d0(void* text, const void* source, void* extra, bool update);  // sets the text

// src: reasoned name. Shows the panel's display and, while the view is held, sets its text from the source.
void FUN_140ab1e80(TextPanel* panel, const void* source)
{
    DisplayObjectView view;
    FUN_14210dbe0(&view, panel->display);
    FUN_14210dfb0(&view, true);
    FUN_1412c13d0(panel->text, source, 0, true);
    FUN_14210dd70(&view);
}
}   // namespace f4m_140ab1e80

// @f4 0x140ab1ef0
namespace f4m_140ab1ef0 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void FUN_14210dbe0(DisplayObjectView* view, void* member);  // builds the view
void FUN_14210dd70(DisplayObjectView* view);                // destroys it

void FUN_14210dfb0(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0xf8.
struct DisplayOwnerF8 {
    char unk000[0xf8];
    char member[8];  // F8
};

// src: reasoned name. Hides the display member through a temporary view.
void FUN_140ab1ef0(DisplayOwnerF8* owner)
{
    DisplayObjectView view;
    FUN_14210dbe0(&view, owner->member);
    FUN_14210dfb0(&view, false);
    FUN_14210dd70(&view);
}
}   // namespace f4m_140ab1ef0

// @f4 0x140ab1f30
namespace f4m_140ab1f30 {
struct Object_140ab1f30
{
    const char* data;                 
    uint32_t lock;                    
};

struct EntryList_140ab1f30
{
    void* unk00;                      
};

extern "C" {
extern Object_140ab1f30 DAT_145a65830;
extern uint32_t DAT_145a65838;
extern Object_140ab1f30 DAT_145a65850;
extern uint32_t DAT_145a65858;
extern uint8_t DAT_142bcaa20;
extern uint8_t DAT_142bcaa40;
extern char DAT_142cb0560;
extern char DAT_142d18520;
}

void FUN_141b41d40(Object_140ab1f30* str, const char* text);
void FUN_142936bcc(void* pool);
void FUN_141b426a0(EntryList_140ab1f30* list);
void FUN_141b427e0(EntryList_140ab1f30* list);
void FUN_1412c0af0(Object_140ab1f30* name, EntryList_140ab1f30* first, EntryList_140ab1f30* second);
void FUN_140b05150(void* target, EntryList_140ab1f30* first, EntryList_140ab1f30* second, EntryList_140ab1f30* third);

void FUN_140ab1f30(uint64_t* owner)
{
    EntryList_140ab1f30 list1;
    EntryList_140ab1f30 list2;

    FUN_141b426a0(&list2);
    FUN_141b426a0(&list1);

    uint32_t flags = DAT_145a65838;
    if (!(flags & 1))
    {
        DAT_145a65838 = flags | 1;
        FUN_141b41d40(&DAT_145a65830, &DAT_142cb0560);
        FUN_142936bcc(&DAT_142bcaa20);
    }

    FUN_1412c0af0(&DAT_145a65830, &list2, &list1);
    FUN_140b05150(&owner[0x3e0 / 8], &list2, &list1, &list1);

    flags = DAT_145a65858;
    if (!(flags & 1))
    {
        DAT_145a65858 = flags | 1;
        FUN_141b41d40(&DAT_145a65850, &DAT_142d18520);
        FUN_142936bcc(&DAT_142bcaa40);
    }

    FUN_1412c0af0(&DAT_145a65850, &list2, &list1);
    FUN_140b05150(&owner[0x478 / 8], &list2, &list1, &list1);

    FUN_141b427e0(&list1);
    FUN_141b427e0(&list2);
}
}   // namespace f4m_140ab1f30
