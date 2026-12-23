// src/f4staging/f4blk_1423d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1423d24a0
namespace f4m_1423d24a0 {
struct Value_1423d24a0;
void FUN_1420c6b30(Value_1423d24a0* v) throw();
void FUN_1420c6890(Value_1423d24a0* v) throw();

struct Value_1423d24a0
{
    uint32_t flags;         // 0x00
    void* object;           // 0x08
    double number;          // 0x10
    void* pad;              // 0x18

    static bool IsHeap(uint32_t f) { return ((f >> 9) & 1) != 0; }
    void Init() { flags = 4; object = 0; }
    void Destroy()
    {
        uint32_t f = flags;
        int type = f & 0x1f;
        if ((int8_t)9 < type)
        {
            if (IsHeap(f)) FUN_1420c6b30(this); else FUN_1420c6890(this);
        }
    }
};

struct Dummy_1423d24a0
{
    void* p;
};

struct Holder_1423d24a0
{
    char pad0[0x80];
    void* holder;           // 0x80
};

struct Owner_1423d24a0
{
    char pad0[0x28];
    Holder_1423d24a0* movie;    // 0x28
};

void FUN_1420dc340(void* holder, Dummy_1423d24a0* result, void* out, const char* name, uint32_t count, Value_1423d24a0* args) throw();

void FUN_1423d24a0(Owner_1423d24a0* self, void* out, double scale, double angle)
{
    Value_1423d24a0 args[2];
    args[0].Init();
    double x = cos(angle) * scale;
    args[0].number = x;
    args[1].Init();
    args[1].number = sin(angle) * scale;
    Dummy_1423d24a0 result;
    FUN_1420dc340(self->movie->holder, &result, out, "flash.geom.Point", 2, args);
    Value_1423d24a0* p = args + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace f4m_1423d24a0

// @f4 0x1423d25a0
namespace f4m_1423d25a0 {
struct Self;
struct Result;
void FUN_1423d25c0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d25a0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d25c0(self, out);
    return out;
}
}   // namespace f4m_1423d25a0
