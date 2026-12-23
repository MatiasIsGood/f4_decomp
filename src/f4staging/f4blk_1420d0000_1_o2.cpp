// src/f4staging/f4blk_1420d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1420d1000
namespace f4m_1420d1000 {
struct Obj_1420d1000
{
    char pad[56];
    __int64 f;
    void FUN_1420d1000(__int64 v);
};

void Obj_1420d1000::FUN_1420d1000(__int64 v)
{
    f = v;
}
}   // namespace f4m_1420d1000

// @f4 0x1420d1010
namespace f4m_1420d1010 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void FUN_1420d1570(void*);

void FUN_1420d1010(Object* apArg1)
{
    FUN_1420d1570(&apArg1->m90);
}
}   // namespace f4m_1420d1010

// @f4 0x1420d1020
namespace f4m_1420d1020 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void FUN_1420d1570(void*);

void FUN_1420d1020(Object* apArg1)
{
    FUN_1420d1570(&apArg1->m90);
}
}   // namespace f4m_1420d1020

// @f4 0x1420d1030
namespace f4m_1420d1030 {
// Empty stub: returns immediately without touching any state.
void FUN_1420d1030() {
}
}   // namespace f4m_1420d1030

// @f4 0x1420d1040
namespace f4m_1420d1040 {
// Empty stub: returns immediately without touching any state.
void FUN_1420d1040() {
}
}   // namespace f4m_1420d1040

// @f4 0x1420d1050
namespace f4m_1420d1050 {
struct Object_1420d1050
{
    uint32_t id;
    float value;
};

void FUN_1420d1050(Object_1420d1050* dest, const Object_1420d1050* src)
{
    uint32_t id = src->id;
    __m128 value = _mm_load_ss(&src->value);
    *&dest->id = id;
    _mm_store_ss(&dest->value, value);
}
}   // namespace f4m_1420d1050

// @f4 0x1420d1060
namespace f4m_1420d1060 {
// Stores the value into both floats of the pair held by the object.
void FUN_1420d1060(float* values, float v)
{
    values[0] = values[1] = v;
}
}   // namespace f4m_1420d1060

// @f4 0x1420d1070
namespace f4m_1420d1070 {
struct Vec2_1420d1070
{
    float x;   
    float y;   
};

void FUN_1420d1070(Vec2_1420d1070* out, float x, float y)
{
    out->x = x;
    out->y = y;
}
}   // namespace f4m_1420d1070

// @f4 0x1420d1080
namespace f4m_1420d1080 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x90];
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    int ma0; // +0xa0
    int ma4; // +0xa4
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    int mb8; // +0xb8
    int mbc; // +0xbc
    int mc0; // +0xc0
    int mc4; // +0xc4
    int mc8; // +0xc8
    int mcc; // +0xcc
    uint8_t padd0[0x4];
    unsigned short md4; // +0xd4
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};


void FUN_1420d1080(Object* apArg1, Object2* apArg2)
{
    if (apArg2 != 0)
    {
        apArg1->md4 |= 0x1000;
        apArg1->m90 = apArg2->m0;
        apArg1->m94 = apArg2->m4;
        apArg1->m98 = apArg2->m8;
        apArg1->m9c = apArg2->mc;
        apArg1->ma0 = apArg2->m10;
        apArg1->ma4 = apArg2->m14;
        apArg1->ma8 = apArg2->m18;
        apArg1->mac = apArg2->m1c;
        apArg1->mb0 = apArg2->m20;
        apArg1->mb4 = apArg2->m24;
        apArg1->mb8 = apArg2->m28;
        apArg1->mbc = apArg2->m2c;
        apArg1->mc0 = apArg2->m30;
        apArg1->mc4 = apArg2->m34;
        apArg1->mc8 = apArg2->m38;
        apArg1->mcc = apArg2->m3c;
        return;
    }
    apArg1->md4 &= 0xefff;
}
}   // namespace f4m_1420d1080

// @f4 0x1420d14f0
namespace f4m_1420d14f0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d14f0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d14f0

// @f4 0x1420d1570
namespace f4m_1420d1570 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1570(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1570

// @f4 0x1420d15f0
namespace f4m_1420d15f0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d15f0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d15f0

// @f4 0x1420d1670
namespace f4m_1420d1670 {
struct RefCounted_1420d0f30;

struct RefCounted_1420d1670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};
void FUN_1421aca00(RefCounted_1420d0f30*);

RefCounted_1420d1670** FUN_1420d1670(RefCounted_1420d1670** slot, RefCounted_1420d1670* incoming)
{
    if (incoming != *slot)
    {
        if (incoming != 0)
            ++incoming->refCount;

        RefCounted_1420d1670* previous = *slot;
        if (previous != 0)
        {
            if (((uintptr_t)previous & 1) != 0)
            {
                *slot = (RefCounted_1420d1670*)((uintptr_t)previous - 1);
            }
            else if (--previous->refCount == 0)
            {
                FUN_1421aca00((RefCounted_1420d0f30*)previous);
            }
        }
        *slot = incoming;
    }
    return slot;
}
}   // namespace f4m_1420d1670

// @f4 0x1420d16d0
namespace f4m_1420d16d0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d16d0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d16d0

// @f4 0x1420d1750
namespace f4m_1420d1750 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1750(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1750

// @f4 0x1420d17d0
namespace f4m_1420d17d0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d17d0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d17d0

// @f4 0x1420d1850
namespace f4m_1420d1850 {
// src: PC_PDB_2019 0x1420d1850
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
    void* vtbl;
    mutable int RefCount;
};

namespace GFx {

class DisplayObject : public RefCountNTSImpl
{
};

namespace AS3 {

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = p;
        }
        return *this;
    }
    T* pObject;
};

template SPtr<DisplayObject>& SPtr<DisplayObject>::SetPtr(DisplayObject*);

} } }
}   // namespace f4m_1420d1850

// @f4 0x1420d18b0
namespace f4m_1420d18b0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d18b0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d18b0

// @f4 0x1420d1930
namespace f4m_1420d1930 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1930(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1930

// @f4 0x1420d19b0
namespace f4m_1420d19b0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d19b0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d19b0

// @f4 0x1420d1a30
namespace f4m_1420d1a30 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1a30(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1a30

// @f4 0x1420d1ab0
namespace f4m_1420d1ab0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1ab0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1ab0

// @f4 0x1420d1b30
namespace f4m_1420d1b30 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1b30(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1b30

// @f4 0x1420d1bb0
namespace f4m_1420d1bb0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1bb0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1bb0

// @f4 0x1420d1c30
namespace f4m_1420d1c30 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1c30(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1c30

// @f4 0x1420d1cb0
namespace f4m_1420d1cb0 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1cb0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1cb0

// @f4 0x1420d1d30
namespace f4m_1420d1d30 {
void FUN_1420c6790(void);

uint64_t* FUN_1420d1d30(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1420d1d30

// @f4 0x1420d1eb0
namespace f4m_1420d1eb0 {
extern void FUN_1420d1930(uint64_t);

void FUN_1420d1eb0(uint32_t *argument1)
{
  FUN_1420d1930((uint64_t)(argument1 + 2));
  *argument1 = *argument1 & 0xfffffffc;
  return;
}
}   // namespace f4m_1420d1eb0

// @f4 0x1420d1ed0
namespace f4m_1420d1ed0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420d1ed0() {
}
}   // namespace f4m_1420d1ed0

// @f4 0x1420d1ee0
namespace f4m_1420d1ee0 {
struct HeapRegion_1420d1ee0;

struct HeapPageLookup_1420d1ee0 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1420d1ee0 {
    uint8_t unk00[0x08];
    uint16_t type;                     
};

struct Object_1420d1ee0 {
    uint8_t unk00[0x48];
    void* owner;                       
};

struct Target_1420d1ee0 {
    uint8_t unk00[0x98];
    float value;                       
};

void* FUN_1421e6400(Object_1420d1ee0* object);
void* FUN_142141880(void* owner, int size);

void FUN_1420d1ee0(Object_1420d1ee0* object, float value)
{
    void* block = FUN_1421e6400(object);
    if (block != 0)
    {
        uintptr_t address = (uintptr_t)block;
        HeapRegion_1420d1ee0* region = (HeapRegion_1420d1ee0*)(address & 0xfffffffffffff000ULL);
        int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
        int64_t index = offset / 56;
        HeapPageLookup_1420d1ee0* lookup = *(HeapPageLookup_1420d1ee0**)((uint8_t*)region + 0x20);
        HeapSlotOwner_1420d1ee0* owner = (HeapSlotOwner_1420d1ee0*)lookup->slots[(uint32_t)index];
        if (owner->type == 3)
        {
            Target_1420d1ee0* target = (Target_1420d1ee0*)FUN_142141880(object->owner, 0x10);
            target->value = value;
        }
    }
}
}   // namespace f4m_1420d1ee0
