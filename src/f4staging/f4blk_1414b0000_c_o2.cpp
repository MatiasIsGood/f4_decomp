// src/f4staging/f4blk_1414b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1414bc8c0
namespace f4m_1414bc8c0 {
extern "C" void FUN_1414b2700(void* self);
extern "C" void FUN_1414b28c0(void* self);

extern "C" void FUN_1414bc8c0(void* self, const void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1414b2700(p + 0x690);
    __m128 value = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(p + 0x5B0), value);
    FUN_1414b28c0(p + 0x690);
}
}   // namespace f4m_1414bc8c0

// @f4 0x1414bc910
namespace f4m_1414bc910 {
// FUN_1414bc910: under the object's lock, forwards the argument to its graph.

struct ObjectLock
{
    void FUN_1414b2700() throw();
    void FUN_1414b28c0() throw();
};

struct ObjectLockGuard
{
    explicit ObjectLockGuard(ObjectLock& a_lock) throw() : lock(a_lock) { lock.FUN_1414b2700(); }
    ~ObjectLockGuard() throw() { lock.FUN_1414b28c0(); }

    ObjectLock& lock;
};

struct ForwardGraph
{
    void FUN_1416a4ee0(void* a_argument) throw();
};

struct LockedForwarder
{
    void FUN_1414bc910(void* a_argument);

    unsigned char pad000[0x150];
    ForwardGraph* graph;
    unsigned char pad158[0x538];
    ObjectLock lock;
};

void LockedForwarder::FUN_1414bc910(void* a_argument)
{
    ObjectLockGuard guard(lock);
    graph->FUN_1416a4ee0(a_argument);
}
}   // namespace f4m_1414bc910
