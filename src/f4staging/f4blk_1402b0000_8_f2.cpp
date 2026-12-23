// src/f4staging/f4blk_1402b0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402b85f0
namespace f4m_1402b85f0 {
// addr: 0x1402b85f0
// src: reasoned, PC_PDB_2019 0x1402b85f0 (BSTArray of BSSubIndexTriShape pointers, ForEach with a BSDismember lambda)

class BSFixedString_1402b85f0
{
public:
    const char* data;
};

class BSGeometrySegmentData_1402b85f0;

// BSGeometrySegmentData_1402b85f0::FindClosestValidCutOffset
extern "C" float FUN_141b9dc40(const BSGeometrySegmentData_1402b85f0* self, unsigned int auiBone, const BSFixedString_1402b85f0* arName, float afOffset);

class BSSubIndexTriShape_1402b85f0
{
public:
    virtual void Vf00(); virtual void Vf01(); virtual void Vf02(); virtual void Vf03();
    virtual void Vf04(); virtual void Vf05(); virtual void Vf06(); virtual void Vf07();
    virtual void Vf08(); virtual void Vf09(); virtual void Vf10(); virtual void Vf11();
    virtual void Vf12(); virtual void Vf13(); virtual void Vf14(); virtual void Vf15();
    virtual void Vf16(); virtual void Vf17(); virtual void Vf18(); virtual void Vf19();
    virtual void Vf20(); virtual void Vf21(); virtual void Vf22(); virtual void Vf23();
    virtual void Vf24(); virtual void Vf25(); virtual void Vf26(); virtual void Vf27();
    virtual void Vf28(); virtual void Vf29(); virtual void Vf30(); virtual void Vf31();
    virtual void Vf32(); virtual void Vf33(); virtual void Vf34(); virtual void Vf35();
    virtual void Vf36(); virtual void Vf37(); virtual void Vf38(); virtual void Vf39();
    virtual void Vf40(); virtual void Vf41(); virtual void Vf42(); virtual void Vf43();
    virtual void Vf44(); virtual void Vf45(); virtual void Vf46(); virtual void Vf47();
    virtual void Vf48(); virtual void Vf49(); virtual void Vf50(); virtual void Vf51();
    virtual void Vf52(); virtual void Vf53(); virtual void Vf54(); virtual void Vf55();
    virtual void Vf56(); virtual void Vf57(); virtual void Vf58();
    virtual BSGeometrySegmentData_1402b85f0* GetSegmentData();   // 0x1d8
};

struct CutData_1402b85f0
{
    uint8_t pad[0x80];
    float fOffset;          // 0x80
    uint8_t pad2[0x10];
    unsigned int uiBone;    // 0x94
};

struct Owner_1402b85f0
{
    uint8_t pad[0x10];
    BSFixedString_1402b85f0 name;
};

struct Functor_1402b85f0
{
    CutData_1402b85f0* pCut;            // 0x00
    Owner_1402b85f0** ppNameOwner;              // 0x08
    float* pfBest;                      // 0x10
    float* pfTolerance;                 // 0x18
    bool* pbFound;                      // 0x20
};

struct Array_1402b85f0
{
    BSSubIndexTriShape_1402b85f0** data;
    uint64_t capacity;
    unsigned int size;
};


int FUN_1402b85f0(Array_1402b85f0* self, const Functor_1402b85f0* functor)
{
    BSSubIndexTriShape_1402b85f0** it = self->size == 0 ? 0 : self->data;
    BSSubIndexTriShape_1402b85f0** end = self->size == 0 ? 0 : self->data + self->size;
    for (; it != end; ++it) {
        BSGeometrySegmentData_1402b85f0* seg = (*it)->GetSegmentData();
        Owner_1402b85f0* o = *functor->ppNameOwner;
        float f = FUN_141b9dc40(seg, functor->pCut->uiBone, &o->name, functor->pCut->fOffset);
        if (f != 3.402823466e+38F) {
            float d = f - *functor->pfBest;
            if (!((d < 0.0f ? -d : d) >= *functor->pfTolerance)) {
                *functor->pfBest = f;
                *functor->pbFound = true;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402b85f0
