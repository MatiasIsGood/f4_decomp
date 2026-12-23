// src/f4staging/f4blk_140f30000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f38550
namespace f4m_140f38550 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140f38550
{
    explicit BSAutoWriteLock_140f38550(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140f38550() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Vec3_140f38550
{
    float x, y, z;
};

extern const float DAT_142c4b198;

class Object_140f38550
{
public:
    void FUN_140f38550(const Vec3_140f38550* value, float amount);
    void FUN_140f38240(const Vec3_140f38550* value) throw();

    char pad00[0x44];
    float amount;               // 0x44
    char pad48[0x50 - 0x48];
    BSReadWriteLock lock;       // 0x50
    char pad58[0x68 - 0x58];
    Vec3_140f38550 stored;      // 0x68
};

void Object_140f38550::FUN_140f38550(const Vec3_140f38550* value, float newAmount)
{
    BSAutoWriteLock_140f38550 guard(&lock);
    if (newAmount < DAT_142c4b198)
    {
        FUN_140f38240(value);
    }
    else
    {
        stored.x = value->x;
        stored.y = value->y;
        stored.z = value->z;
        amount = newAmount;
    }
}
}   // namespace f4m_140f38550
