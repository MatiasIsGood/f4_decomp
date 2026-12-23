// src/f4staging/f4blk_141b70000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x141b7ee80
namespace f4m_141b7ee80 {
// Holds the spin lock for its scope.
struct BSAutoLock_141b7ee80
{
    explicit BSAutoLock_141b7ee80(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock_141b7ee80() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Location_141b7ee80
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int DoCreateStream(const char* path, void* a, void* b, bool flag, uint64_t c);

    int CreateStream(const char* path, void* a, void* b, bool flag, uint64_t c)
    {
        if (path)
            return DoCreateStream(path, a, b, flag, c);
        return 2;
    }
};

// TCreateStreamFunctor<...>
struct Functor_141b7ee80
{
    int operator()(Location_141b7ee80* location, const char* path)
    {
        return location->CreateStream(path, a, b, flag, c);
    }

    void* a;            // 0x00
    void* b;            // 0x08
    uint64_t c;         // 0x10
    bool flag;          // 0x18
};

struct Node_141b7ee80
{
    Node_141b7ee80* next;           // 0x00
    Location_141b7ee80* location;   // 0x08
};

struct GlobalLocations_141b7ee80
{
    uint8_t pad00[0x14];
    BSSpinLock lock;            // 0x14
    Node_141b7ee80* head;       // 0x20

    int FUN_141b7ee80(const char* apPath, Functor_141b7ee80& arFunctor);
};

// src: PC_PDB_2019 0x141b7ee80 (GlobalLocations::Traverse<TCreateStreamFunctor<...>>)
int GlobalLocations_141b7ee80::FUN_141b7ee80(const char* apPath, Functor_141b7ee80& arFunctor)
{
    BSAutoLock_141b7ee80 guard(&lock);
    int result = 1;
    for (Node_141b7ee80* node = head; node && result; node = node->next)
        result = arFunctor(node->location, apPath);
    return result;
}
}   // namespace f4m_141b7ee80
