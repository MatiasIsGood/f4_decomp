#include "f4_common.h"

inline void* operator new(size_t, void* p) throw() { return p; }

struct Rest_1424fe540
{
    Rest_1424fe540() throw() : a(0), b(0), c(0), d(0), e(0) {}
    uint64_t a, b, c, d, e;
};

struct Node_1424fe540
{
    explicit Node_1424fe540(const uint64_t& v) throw() : next(0), value(v) {}
    void* next;
    uint64_t value;
    Rest_1424fe540 rest;
};

struct Pool_1424fe540;
Node_1424fe540* FUN_1424fea80(Pool_1424fe540* pool);

struct Builder_1424fe540
{
    Pool_1424fe540* pool;       // 0x00
    const uint64_t* source;     // 0x08

    Node_1424fe540* FUN_1424fe540();
};

Node_1424fe540* Builder_1424fe540::FUN_1424fe540()
{
    const uint64_t* src = source;
    Node_1424fe540* node = FUN_1424fea80(pool);
    return node ? new (node) Node_1424fe540(*src) : 0;
}
