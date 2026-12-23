// src/f4staging/f4blk_140ec0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140ecf710
namespace f4m_140ecf710 {
struct Flagged_140ecf710 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target_140ecf710 {
    uint8_t unk00[0x30];
    void* link;                // +0x30
};

struct Entry_140ecf710 {
    Flagged_140ecf710* owner;  // +0x00
    uint8_t unk08[0x18];
    Target_140ecf710* target;  // +0x20
};

struct EntryArray_140ecf710 {
    Entry_140ecf710* begin()
    {
        Entry_140ecf710* first = 0;
        if (size) {
            first = data;
        }
        return first;
    }
    Entry_140ecf710* end()
    {
        Entry_140ecf710* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return last;
    }

    Entry_140ecf710* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_140ecf710* FUN_140e7ad00();
    uint32_t FUN_140ecf710(uint8_t aeFormType);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Clears the link of every equipped item of that form type, under the process lock; always continues.
uint32_t AIProcess::FUN_140ecf710(uint8_t aeFormType)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_140ecf710* entries = FUN_140e7ad00();
    if (entries) {
        for (Entry_140ecf710* it = entries->begin(), *last = entries->end(); it != last; ++it) {
            if (it->owner->kind == aeFormType) {
                it->target->link = 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ecf710

// @f4 0x140ecfb60
namespace f4m_140ecfb60 {
struct Flagged_140ecfb60 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target_140ecfb60 {
    uint8_t unk00[0x30];
    void* link;                // +0x30
};

struct Entry_140ecfb60 {
    Flagged_140ecfb60* owner;  // +0x00
    uint8_t unk08[0x18];
    Target_140ecfb60* target;  // +0x20
};

struct EntryArray_140ecfb60 {
    Entry_140ecfb60* begin()
    {
        Entry_140ecfb60* first = 0;
        if (size) {
            first = data;
        }
        return first;
    }
    Entry_140ecfb60* end()
    {
        Entry_140ecfb60* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return last;
    }

    Entry_140ecfb60* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_140ecfb60* FUN_140e7ad00();
    uint32_t FUN_140ecfb60(uint8_t aeFormType);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Clears the link of every equipped item of that form type, under the process lock; always continues.
uint32_t AIProcess::FUN_140ecfb60(uint8_t aeFormType)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_140ecfb60* entries = FUN_140e7ad00();
    if (entries) {
        for (Entry_140ecfb60* it = entries->begin(), *last = entries->end(); it != last; ++it) {
            if (it->owner->kind == aeFormType) {
                it->target->link = 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ecfb60
