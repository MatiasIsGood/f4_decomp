// src/f4staging/f4blk_1404c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404c5090
namespace f4m_1404c5090 {
extern "C" char DAT_1436f3145[16][8];
extern "C" int (__cdecl* DAT_142c18010)(const char*, const char*, size_t);

int FUN_1404c5090(void* unused, const char* name)
{
    size_t length = strlen(name);
    for (int index = 0; index < 16; ++index) {
        if (DAT_142c18010(DAT_1436f3145[index], name, length) == 0)
            return index;
    }
    return 16;
}
}   // namespace f4m_1404c5090

// @f4 0x1404c5cc0
namespace f4m_1404c5cc0 {
// src: PC_PDB_2019 0x1404c5cc0
namespace TESScript
{
    bool IsAnInteger(char* apStr)
    {
        bool valid = false;
        if (apStr)
        {
            const char first = *apStr++;
            if ((first >= '0' && first <= '9') || first == '-')
            {
                char ch = *apStr;
                if (ch || first != '-')
                {
                    ++apStr;
                    valid = true;
                    while (valid && ch)
                    {
                        if (ch < '0' || ch > '9')
                            valid = false;
                        ch = *apStr++;
                    }
                }
            }
        }
        return valid;
    }
}
}   // namespace f4m_1404c5cc0

// @f4 0x1404c5d20
namespace f4m_1404c5d20 {
namespace TESScript
{
// src: PC_PDB_2019 0x1404c5d20
bool IsAFloat(char* text)
{
    bool valid = false;
    if (text && ((*text >= '0' && *text <= '9') || *text == '-' || *text == '.') &&
        (text[1] || (*text != '-' && *text != '.'))) {
        valid = true;
        bool previousWasPoint = *text == '.';
        char current = text[1];
        text += 2;
        while (current && valid) {
            if ((current >= '0' && current <= '9') || (current == '.' && !previousWasPoint)) {
                previousWasPoint = current == '.';
                current = *text++;
            } else {
                valid = false;
            }
        }
    }
    return valid;
}
}
}   // namespace f4m_1404c5d20

// @f4 0x1404c5da0
namespace f4m_1404c5da0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1404c5da0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404c5da0

// @f4 0x1404c5db0
namespace f4m_1404c5db0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c5db0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c5db0

// @f4 0x1404c5e30
namespace f4m_1404c5e30 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c5e30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c5e30

// @f4 0x1404c5ec0
namespace f4m_1404c5ec0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1404c5ec0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c5ec0

// @f4 0x1404c5f10
namespace f4m_1404c5f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404c5f10(ManagedObject* const& object)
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
}   // namespace f4m_1404c5f10

// @f4 0x1404c5f90
namespace f4m_1404c5f90 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404c5f90(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404c5f90

// @f4 0x1404c5fb0
namespace f4m_1404c5fb0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404c5fb0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404c5fb0
