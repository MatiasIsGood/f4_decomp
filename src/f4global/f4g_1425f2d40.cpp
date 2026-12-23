#include "f4_common.h"

#define lock FUN_1425f7d50
#define _Resetp _FUN_1425ef5a0
#include <memory>
#undef lock
#undef _Resetp

struct SecurityModule
{
};

// bnet::_impl::Mutex (0x28 bytes); lock and unlock are out of line.
struct BnetMutex
{
    unsigned char data[0x28];
};

// Deleter for the security module (empty, passed by value).
struct BnetDeleter
{
    void operator()(SecurityModule* module) const;
};

// The allocator the bnet layer hands to its shared pointers (empty, passed by value).
template<class T>
struct BnetAllocator
{
    typedef T value_type;

    template<class Other>
    struct rebind
    {
        typedef BnetAllocator<Other> other;
    };

    template<class Other>
    operator BnetAllocator<Other>() const
    {
        return BnetAllocator<Other>();
    }

    T* allocate(size_t count);
    void deallocate(T* pointer, size_t count);
    void destroy(T* pointer);
};

extern template void std::shared_ptr<SecurityModule>::_FUN_1425ef5a0<SecurityModule, BnetDeleter, BnetAllocator<SecurityModule> >(SecurityModule*, BnetDeleter, BnetAllocator<SecurityModule>);

void FUN_1425ddfd0(BnetMutex* mutex);
void FUN_1425ddfe0(BnetMutex* mutex);

struct BnetNetwork
{
    unsigned char unknown_0000[0x1a820];
    std::weak_ptr<SecurityModule> security;     // 0x1a820
    unsigned char unknown_1a830[0xf0];
    BnetMutex mutex;                         // 0x1a920

    std::shared_ptr<SecurityModule> FUN_1425f4cd0();
};

// Scoped lock on a bnet mutex; a null mutex is not locked.
struct BnetMutexLock
{
    explicit BnetMutexLock(BnetMutex* lockMutex)
    {
        mutex = lockMutex;
        if (mutex)
            FUN_1425ddfd0(mutex);
    }

    ~BnetMutexLock()
    {
        if (mutex)
            FUN_1425ddfe0(mutex);
    }

    BnetMutex* mutex;
};

struct BnetSecurityLoader
{
    BnetNetwork* network;

    std::shared_ptr<SecurityModule> FUN_1425f2d40();
};

// src: reasoned
std::shared_ptr<SecurityModule> BnetSecurityLoader::FUN_1425f2d40()
{
    std::shared_ptr<SecurityModule> security = network->security.FUN_1425f7d50();
    if (!security)
    {
        BnetMutexLock lock(&network->mutex);

        if (!network->security.expired())
            return network->security.FUN_1425f7d50();

        security = network->FUN_1425f4cd0();
        if (!security)
            return std::shared_ptr<SecurityModule>(nullptr, BnetDeleter(), BnetAllocator<SecurityModule>());

        network->security = security;
        return security;
    }

    return security;
}
