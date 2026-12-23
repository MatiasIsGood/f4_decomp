// src/f4staging/f4blk_142490000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142491100
namespace f4m_142491100 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    unsigned char m18; // +0x18
};

extern unsigned char DAT_14302e0a8[];
void FUN_142498480(void (*)(), float, float, void*, void*);
void FUN_14249b410();

int FUN_142491100(void* apThis, Object* arLocation, float afRadius, void* aucActorTraversalFlags)
{
    StackObj30 tmp;
    float value = arLocation->m0;
    float value2 = arLocation->m4;
    tmp.m0 = DAT_14302e0a8;
    tmp.m8 = value;
    float value3 = arLocation->m8;
    tmp.mc = value2;
    tmp.m18 = 1;
    tmp.m10 = value3;
    tmp.m14 = afRadius;
    FUN_142498480(FUN_14249b410, value2, afRadius, aucActorTraversalFlags, &tmp);
    return tmp.m18;
}
}   // namespace f4m_142491100

// @f4 0x142491170
namespace f4m_142491170 {
class BSNavmesh;
class BSNavmeshTriangle;

extern void* DAT_14302e0a8[];

struct CheckSphereVisitor
{
    void** vtable;
    NiPoint3 kCenter;
    float fRadius;
    bool bResult;
};

bool FUN_14249b4c0(BSNavmesh* apNavmesh, uint16_t ausTriangle, int aiEdge, const BSNavmeshTriangle& arTriangle, uint8_t aucFlags);
void FUN_142498480(bool (*apfnFilter)(BSNavmesh*, uint16_t, int, const BSNavmeshTriangle&, uint8_t), const NiPoint3& arLocation, float afRadius, uint8_t aucFlags, CheckSphereVisitor& arVisitor);

class BSPathing
{
public:
    bool CheckSphereNoWater(const NiPoint3& arLocation, float afRadius, uint8_t aucActorTraversalFlags) const;
};

// src: PC_PDB_2019 0x142491170
bool BSPathing::CheckSphereNoWater(const NiPoint3& arLocation, float afRadius, uint8_t aucActorTraversalFlags) const
{
    CheckSphereVisitor kVisitor;
    kVisitor.vtable = DAT_14302e0a8;
    kVisitor.kCenter.x = arLocation.x;
    kVisitor.kCenter.y = arLocation.y;
    kVisitor.kCenter.z = arLocation.z;
    kVisitor.fRadius = afRadius;
    kVisitor.bResult = true;
    FUN_142498480(FUN_14249b4c0, arLocation, afRadius, aucActorTraversalFlags, kVisitor);
    return kVisitor.bResult;
}
}   // namespace f4m_142491170

// @f4 0x1424919a0
namespace f4m_1424919a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302def0[];
}

void FUN_1424919a0(void* self)
{
    *(void**)self = DAT_14302def0;
}
}   // namespace f4m_1424919a0

// @f4 0x1424919c0
namespace f4m_1424919c0 {
void FUN_14249b410();
void FUN_142498480(void (*function)());

void FUN_1424919c0()
{
    FUN_142498480(FUN_14249b410);
}
}   // namespace f4m_1424919c0

// @f4 0x1424919e0
namespace f4m_1424919e0 {
class BSNavmesh;
class NiPoint3;
class BSNavmeshTriangle;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer;
class BSPathing
{
public:
    struct EdgeFoundVisitor;
    void ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, EdgeFoundVisitor& visitor) const;
};
extern bool FUN_14249b410(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);
extern void FUN_1424986e0(bool (*callback)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char), const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, BSPathing::EdgeFoundVisitor& visitor);

// src: PC_PDB_2019 0x1424919e0
void BSPathing::ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, EdgeFoundVisitor& visitor) const
{
    FUN_1424986e0(FUN_14249b410, mesh, location, radius, traversalFlags, visitor);
}
}   // namespace f4m_1424919e0
