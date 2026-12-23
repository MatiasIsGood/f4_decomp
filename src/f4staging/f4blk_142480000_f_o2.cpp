// src/f4staging/f4blk_142480000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14248f360
namespace f4m_14248f360 {
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    NiPoint3 GetNormal(unsigned short triangle) const;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        T* p = pointer;
        if (p && _InterlockedDecrement((long*)((uint8_t*)p + 8)) == 0)
        {
            void** vtable = *(void***)p;
            ((void (__cdecl*)(T*, int))vtable[0])(p, 1);
        }
    }

    T* pointer;
};

class BSPathingLocation
{
public:
    bool ResolveNavMeshInfo();
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& spmesh,
        unsigned short& itriangle) const;
};

class BSPathing
{
public:
    bool GetNavmeshNormalForLocation(BSPathingLocation& aLocation, NiPoint3& aRetNormal);
};

extern "C" bool FUN_142489a90(BSPathingLocation* location);
extern "C" bool FUN_1424898f0(BSPathingLocation* location,
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>* spmesh, unsigned short* itriangle);
extern "C" NiPoint3* FUN_1424b1d30(BSNavmesh* mesh, NiPoint3* result, unsigned short itriangle);

// src: PC_PDB_2019 0x14248f360
bool BSPathing::GetNavmeshNormalForLocation(BSPathingLocation& aLocation, NiPoint3& aRetNormal)
{
    bool result = false;
    if (FUN_142489a90(&aLocation))
    {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
        unsigned short itriangle = 0;
        if (FUN_1424898f0(&aLocation, &spmesh, &itriangle))
        {
            NiPoint3 normal;
            NiPoint3* ret = FUN_1424b1d30(spmesh.pointer, &normal, itriangle);
            result = true;
            *(uint32_t*)&aRetNormal.x = *(uint32_t*)&ret->x;
            *(uint32_t*)&aRetNormal.y = *(uint32_t*)&ret->y;
            *(uint32_t*)&aRetNormal.z = *(uint32_t*)&ret->z;
        }
    }
    return result;
}
}   // namespace f4m_14248f360

// @f4 0x14248f400
namespace f4m_14248f400 {
struct Vec3_14248f400 { float x, y, z; };

uint8_t FUN_14248f400(void* unused, const Vec3_14248f400* a, const Vec3_14248f400* b, const Vec3_14248f400* c, const Vec3_14248f400* d)
{
    if (!(b->x > c->x)) return false;
    if (a->x >= d->x) return false;
    if (!(b->y > c->y)) return false;
    if (a->y >= d->y) return false;
    if (!(b->z > c->z)) return false;
    return d->z > a->z;
}
}   // namespace f4m_14248f400

// @f4 0x14248f900
namespace f4m_14248f900 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


unsigned char FUN_14248f990(void*, void*, void*, void*, void*, void*, void*, void*, void*);

int FUN_14248f900(void* apArg1, Object* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, void* apArg8, void* apArg9)
{
    Object2* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m8);
        value2 = (Object2*)value;
    }
    unsigned char result = FUN_14248f990(apArg1, value2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8, apArg9);
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_14248f900
