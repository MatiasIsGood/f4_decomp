// src/f4staging/f4blk_1403b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1403b7a70
namespace f4m_1403b7a70 {
struct BSAutoLock_1403b7a70
{
    explicit BSAutoLock_1403b7a70(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock_1403b7a70() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Item_1403b7a70;
struct Container_1403b7a70;

struct Closure_1403b7a70
{
    Container_1403b7a70* self;
    void* arg;
};

int FUN_1403ca6b0(Closure_1403b7a70* closure, Item_1403b7a70* item) throw();

struct Container_1403b7a70
{
    void FUN_1403b7a70(void* arg) throw();

    char pad00[0x70];
    Item_1403b7a70** items;     // 0x70
    char pad78[0x80 - 0x78];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

void Container_1403b7a70::FUN_1403b7a70(void* arg) throw()
{
    Closure_1403b7a70 closure;
    closure.self = this;
    closure.arg = arg;
    BSAutoLock_1403b7a70 guard(&lock);
    int result = 1;
    for (int i = count - 1; i >= 0; --i)
    {
        if (result != 1)
            break;
        Item_1403b7a70* item = items[i];
        result = FUN_1403ca6b0(&closure, item);
    }
}
}   // namespace f4m_1403b7a70

// @f4 0x1403b7b20
namespace f4m_1403b7b20 {
// src: reasoned — constant 0x80000000 (sign bit of a 32-bit mask)
unsigned int FUN_1403b7b20()
{
    return 0x80000000u;
}
}   // namespace f4m_1403b7b20
