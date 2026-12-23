// src/f4staging/f4blk_142780000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14278eb00
namespace f4m_14278eb00 {
struct FixedString14278eb00 {
    const char* data;
};

// The function-local static empty BSFixedString and its guard bits.
extern FixedString14278eb00 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
// BSFixedString constructor from a C string, and assignment.
void FUN_141b41d40(FixedString14278eb00* string, const char* text);
FixedString14278eb00* FUN_141b41ed0(FixedString14278eb00* string, const FixedString14278eb00* source);
// At-exit destructor of the static string.
void DAT_142b57d10();
int FUN_142936bcc(void (*function)());

inline const FixedString14278eb00* EmptyString14278eb00()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(DAT_142b57d10);
    }
    return &DAT_1458d4170;
}

struct Entry14278eb00;
// Entry destructor; entries are allocated with an 8-byte header holding their heap.
void FUN_1427089f0(Entry14278eb00* entry);
void FUN_141b14580(void* heap, void* block);

inline void FreeEntry14278eb00(Entry14278eb00* entry)
{
    if (entry != NULL)
    {
        FUN_1427089f0(entry);
        void** header = reinterpret_cast<void**>(entry) - 1;
        FUN_141b14580(*header, header);
    }
}

struct Record14278eb00 {
    void* vftable;               // 00
    FixedString14278eb00 name;   // 08
    Entry14278eb00* first;       // 10
    Entry14278eb00* second;      // 18
    FixedString14278eb00 path;   // 20
    FixedString14278eb00 extra;  // 28
    uint32_t count;              // 30

    void FUN_14278eb00();
};

// Clear the record: empty names, no count, free both entries.
void Record14278eb00::FUN_14278eb00()
{
    FUN_141b41ed0(&name, FUN_141b41ed0(&path, EmptyString14278eb00()));
    FUN_141b41ed0(&extra, EmptyString14278eb00());
    count = 0;
    FreeEntry14278eb00(first);
    FreeEntry14278eb00(second);
    second = NULL;
    first = NULL;
}
}   // namespace f4m_14278eb00

// @f4 0x14278ed20
namespace f4m_14278ed20 {
extern void FUN_141b41e60(uint64_t);
extern void FUN_14272a320(uint64_t);
extern void FUN_14272a3c0(uint64_t);
extern void FUN_14272a460(uint64_t);
extern void FUN_14272a500(uint64_t);
extern void FUN_14272a5a0(uint64_t);
extern void FUN_14272a660(uint64_t);
extern void FUN_14278edf0(void);
extern void FUN_142791b40(uint64_t);
extern void FUN_142791e50(uint64_t);

void FUN_14278ed20(int64_t argument1)
{
  FUN_14278edf0();
  FUN_141b41e60((uint64_t)(argument1 + 0x238));
  FUN_14272a660((uint64_t)(argument1 + 0x210));
  FUN_14272a460((uint64_t)(argument1 + 0x1d8));
  FUN_14272a500((uint64_t)(argument1 + 0x1a8));
  FUN_14272a320((uint64_t)(argument1 + 0x178));
  FUN_14272a500((uint64_t)(argument1 + 0x148));
  FUN_14272a3c0((uint64_t)(argument1 + 0x118));
  FUN_14272a5a0((uint64_t)(argument1 + 0xe8));
  FUN_141b41e60((uint64_t)(argument1 + 0xd0));
  FUN_141b41e60((uint64_t)(argument1 + 200));
  FUN_141b41e60((uint64_t)(argument1 + 0xc0));
  FUN_142791b40((uint64_t)(argument1 + 0x98));
  FUN_142791e50((uint64_t)(argument1 + 0x28));
  FUN_141b41e60((uint64_t)(argument1 + 0x18));
  FUN_141b41e60((uint64_t)(argument1 + 0x10));
  FUN_141b41e60((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14278ed20
