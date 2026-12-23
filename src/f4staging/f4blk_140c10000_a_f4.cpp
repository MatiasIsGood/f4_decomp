// src/f4staging/f4blk_140c10000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c1ab10
namespace f4m_140c1ab10 {
void FUN_141b10930(void* lock); // LockForRead
void FUN_141b10bf0(void* lock); // UnlockRead
int  FUN_1400806e0(void* list);

// Holds a read lock for its lifetime.
struct ReadLocker_140c1ab10
{
    ReadLocker_140c1ab10(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLocker_140c1ab10()
    {
        if (lock)
        {
            FUN_141b10bf0(lock);
        }
    }

    void* lock;
};

struct Object_140c1ab10
{
    int FUN_140c1ab10();

    void*   unk00;
    uint8_t list[0x18]; // 0x08
    uint8_t lock[8];    // 0x20
};

int Object_140c1ab10::FUN_140c1ab10()
{
    ReadLocker_140c1ab10 locker(lock);
    return FUN_1400806e0(list);
}
}   // namespace f4m_140c1ab10
