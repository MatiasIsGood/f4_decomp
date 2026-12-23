// src/f4staging/f4blk_142180000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421880a0
namespace f4m_1421880a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    struct HashFunctor {};

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value;
    void* pad18;

    void FUN_1420c6890() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

}
}

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    void Free();

    __int64 NextInChain;        // 0x00
    unsigned __int64 HashValue; // 0x08
    C Value;                    // 0x10
};

// src: PC_PDB_2019 0x1421880a0
template <>
void HashsetCachedEntry<GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::Free()
{
    Value.GFx::AS3::Value::~Value();
    NextInChain = -2;
}

}
}   // namespace f4m_1421880a0

// @f4 0x142188100
namespace f4m_142188100 {
void FUN_1420c6b30(uint32_t* flags, uint32_t value);
void FUN_1420c6890(uint32_t* flags, uint32_t value);

struct TaskState_142188100
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint32_t flags;   
};

void FUN_142188100(TaskState_142188100* state)
{
    uint32_t flags = state->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint32_t value = flags >> 9;
        if ((value & 1) != 0)
            FUN_1420c6b30(&state->flags, value);
        else
            FUN_1420c6890(&state->flags, value);
    }
    state->unk00 = 0xfffffffffffffffeULL;
}
}   // namespace f4m_142188100

// @f4 0x142188160
namespace f4m_142188160 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657dab8;
extern void (*DAT_14657dab0)(uint64_t, void*, Object*, void*);

void FUN_142188160(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657dab0(DAT_14657dab8 + object->unknown010, value, object, value);
}
}   // namespace f4m_142188160

// @f4 0x142188230
namespace f4m_142188230 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657daf8;
extern void (*DAT_14657daf0)(uint64_t, void*, Object*, void*);

void FUN_142188230(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657daf0(DAT_14657daf8 + object->unknown010, value, object, value);
}
}   // namespace f4m_142188230

// @f4 0x142188560
namespace f4m_142188560 {
// src: PC_PDB_2019 0x142188560
extern int DAT_14657d538;
extern void (*DAT_14657d530)(void*, double*);
double FUN_1421ae900(void*, void*, void*, void*);

struct Obj
{
    char m_pad[0x10];
    char* m_table;
};

struct Result
{
    int m_flags;
    char m_pad[0xc];
    double m_value;
    double m_bits;
};

struct Frame
{
    void* m_vm;
    void* m_result;
    double m_value;
};

void FUN_142188560(void* info, void* vm, void* obj, void* result, void* args)
{
    Frame f;
    f.m_vm = vm;
    f.m_result = result;
    char* table = ((Obj*)obj)->m_table;
    f.m_value = FUN_1421ae900(info, vm, obj, result);
    DAT_14657d530(table + DAT_14657d538, &f.m_value);
    if (*(bool*)((char*)f.m_vm + 0xa8))
        return;
    Result* r = (Result*)f.m_result;
    r->m_value = f.m_value;
    int flags = r->m_flags;
    flags = (flags & 0xffffffe4) | 4;
    r->m_flags = flags;
    r->m_bits = *(double*)&f.m_result;
}
}   // namespace f4m_142188560
