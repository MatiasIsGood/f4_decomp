// src/f4staging/f4blk_142ab0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab5c20
namespace f4m_142ab5c20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

struct Registry_142ab5c20
{
    virtual void unk00();
    virtual void Register(void* entry) throw(); // slot 1
};

extern Registry_142ab5c20* DAT_145edb528;
extern uint8_t             DAT_1437b2e98;

void FUN_140024120() throw();
void FUN_142be8c70();
int  FUN_142936bcc(void (*function)()); // atexit

// Static initialiser: registers the entry in memory context 0x63.
int FUN_142ab5c20()
{
    uint32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1437b2e98);
    DAT_146a8c9c0 = previous;
    return FUN_142936bcc(FUN_142be8c70);
}
}   // namespace f4m_142ab5c20
