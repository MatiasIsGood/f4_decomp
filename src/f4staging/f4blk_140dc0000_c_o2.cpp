// src/f4staging/f4blk_140dc0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dccb90
namespace f4m_140dccb90 {
extern "C" void FUN_140f1ca40(void* self, void** out);
extern "C" void FUN_1404967c0(void* self, void* ptr);
extern "C" void* DAT_145aa4388;

struct Cls_140dccb90 {
    void* unk00;
};

struct Ref_140dccb90 {
    void* vtable;
    volatile long refCount;
};

extern "C" int FUN_140dccb90(Cls_140dccb90* self, Ref_140dccb90** handle)
{
    void* local = nullptr;
    void* obj = *reinterpret_cast<void**>(handle);
    if (obj != nullptr) {
        FUN_140f1ca40(obj, &local);
        void* p = local;
        if (p != nullptr) {
            if (p != DAT_145aa4388) {
                void* v = *reinterpret_cast<void**>(self->unk00);
                FUN_1404967c0(v, p);
                p = local;
            }
            if (p != nullptr) {
                Ref_140dccb90* r = reinterpret_cast<Ref_140dccb90*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long prev = _InterlockedExchangeAdd(&r->refCount, -1);
                if ((prev - 1) & 0x3FF) {
                } else {
                    void** vt = *reinterpret_cast<void***>(r);
                    reinterpret_cast<void(*)(void*)>(vt[1])(r);
                }
            }
        }
    }
    Ref_140dccb90* h = *handle;
    if (h != nullptr) {
        if (_InterlockedDecrement(&h->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(h);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(h, 1);
        }
    }
    return 1;
}
}   // namespace f4m_140dccb90

// @f4 0x140dccc50
namespace f4m_140dccc50 {
extern "C" void FUN_140f1ca40(void* self, void** out);
extern "C" void FUN_1404965f0(void* self, void* ptr);
extern "C" void* DAT_145aa4388;

struct Cls_140dccb90 {
    void* unk00;
};

struct Ref_140dccb90 {
    void* vtable;
    volatile long refCount;
};

extern "C" int FUN_140dccc50(Cls_140dccb90* self, Ref_140dccb90** handle)
{
    void* local = nullptr;
    void* obj = *reinterpret_cast<void**>(handle);
    if (obj != nullptr) {
        FUN_140f1ca40(obj, &local);
        void* p = local;
        if (p != nullptr) {
            if (p != DAT_145aa4388) {
                void* v = *reinterpret_cast<void**>(self->unk00);
                FUN_1404965f0(v, p);
                p = local;
            }
            if (p != nullptr) {
                Ref_140dccb90* r = reinterpret_cast<Ref_140dccb90*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long prev = _InterlockedExchangeAdd(&r->refCount, -1);
                if ((prev - 1) & 0x3FF) {
                } else {
                    void** vt = *reinterpret_cast<void***>(r);
                    reinterpret_cast<void(*)(void*)>(vt[1])(r);
                }
            }
        }
    }
    Ref_140dccb90* h = *handle;
    if (h != nullptr) {
        if (_InterlockedDecrement(&h->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(h);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(h, 1);
        }
    }
    return 1;
}
}   // namespace f4m_140dccc50

// @f4 0x140dccd10
namespace f4m_140dccd10 {
// The global state the scale is checked against.  src: reasoned name
struct DccState
{
    char pad0[0x40];
    int m_iField40;        // +0x40
    char pad44[0x90 - 0x44];
    void* m_pField90;      // +0x90
};

// The object the update is applied to.  src: reasoned name
struct DccTarget
{
    void* m_pField0;  // +0x00
};

// The global state pointer.  src: reasoned name
extern "C" DccState* DAT_1458e2a30;

// The default scale.  src: data in the executable
extern "C" float DAT_145b5b6d0;

// Returns the state's scale factor for the object.  src: reasoned name
extern "C" float FUN_140fe3da0(DccState* aState, void* aObject);

// Applies the scale to the destination.  src: reasoned name
extern "C" void FUN_140fc7320(void* aDestination, float aScale, void* aObject);

// Applies the object's scale to the destination and reports success.
// src: reasoned name
int FUN_140dccd10(DccTarget* self, void* aDestination)
{
    DccState* state = DAT_1458e2a30;
    float scale = DAT_145b5b6d0;

    if (state->m_iField40 == 1 && self->m_pField0 == state->m_pField90)
        scale *= FUN_140fe3da0(state, self->m_pField0);

    FUN_140fc7320(aDestination, scale, self->m_pField0);
    return 1;
}
}   // namespace f4m_140dccd10

// @f4 0x140dccda0
namespace f4m_140dccda0 {
void FUN_140e70d50(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dccda0(char* arg0, uint32_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x300));
    char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
    FUN_140e70d50(value3, value4, arg1);
    return 1;
}
}   // namespace f4m_140dccda0

// @f4 0x140dccf70
namespace f4m_140dccf70 {
extern float DAT_1437925d0;
extern float DAT_145ac6708;
extern float DAT_145ac6790;
float FUN_142936d50(float, float);

unsigned int CalculateIntegerDirection(float afDirection) // src: PDB 1.10.155
{
    float fTwoPi = DAT_1437925d0;
    float fAngle = DAT_145ac6790 + afDirection;

    if (fTwoPi >= 0.0f) {
        if (fAngle > fTwoPi) {
            fAngle = FUN_142936d50(fAngle, fTwoPi);
        }
        else if (!(fAngle >= 0.0f)) {
            fAngle = FUN_142936d50(fAngle, fTwoPi) + fTwoPi;
        }
    }

    return (unsigned int)(int)(fAngle / DAT_145ac6708);
}
}   // namespace f4m_140dccf70
