// src/f4staging/f4blk_141810000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141812e00
namespace f4m_141812e00 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14182e2e0(void*, void*);

void* FUN_141812e00(Object* apArg1, void* apArg2)
{
    FUN_14182e2e0(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141812e00

// @f4 0x141812e30
namespace f4m_141812e30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141829740(void*, void*);

void* FUN_141812e30(Object* apArg1, void* apArg2)
{
    FUN_141829740(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141812e30

// @f4 0x141812e60
namespace f4m_141812e60 {
class hkgpConvexHullImpl
{
public:
    bool decimateVertices(int maxVertices, bool ensureContainment, bool optimizeGeometry);
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool decimateVertices(int maxVertices, hkBool ensureContainment, hkBool optimizeGeometry);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: PC_PDB_2019 0x141812e60
hkBool hkgpConvexHull::decimateVertices(int maxVertices, hkBool ensureContainment, hkBool optimizeGeometry)
{
    return m_impl->decimateVertices(maxVertices, ensureContainment, optimizeGeometry);
}
}   // namespace f4m_141812e60
