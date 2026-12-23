// src/f4staging/f4blk_140770000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1407700b0
namespace f4m_1407700b0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FUN_140773450(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool FUN_1407700b0(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FUN_140773450(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && FUN_1407700b0(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407700b0

// @f4 0x1407701c0
namespace f4m_1407701c0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FUN_140773540(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool FUN_1407701c0(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FUN_140773540(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && FUN_1407701c0(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407701c0

// @f4 0x1407702d0
namespace f4m_1407702d0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FUN_140773690(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool FUN_1407702d0(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FUN_140773690(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && FUN_1407702d0(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407702d0

// @f4 0x1407703e0
namespace f4m_1407703e0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FUN_140773730(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool FUN_1407703e0(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FUN_140773730(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && FUN_1407703e0(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407703e0

// @f4 0x1407704f0
namespace f4m_1407704f0 {
bool FUN_142489a90();
bool FUN_140770770(void* tree, const NiPoint3* lower, const NiPoint3* upper, void* results);

// A position on the ground with a spatial index of nearby objects.
struct GroundQuery {
    float x;
    float y;
    uint64_t unknown08;
    void* tree;

    bool FUN_1407704f0(float radius, void* results);
};

// Collects everything within radius of the position on the ground, at any height.
bool GroundQuery::FUN_1407704f0(float radius, void* results)
{
    NiPoint3 lower;
    lower.x = x - radius;
    lower.y = y - radius;
    lower.z = -FLT_MAX;
    NiPoint3 upper;
    upper.x = x + radius;
    upper.y = y + radius;
    upper.z = FLT_MAX;
    if (FUN_142489a90() && FUN_140770770(tree, &lower, &upper, results)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1407704f0

// @f4 0x140770590
namespace f4m_140770590 {
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;

struct Obj {
    float x;
    float y;
    uint8_t pad8[0x8];
    void* ptr;
};

struct Box {
    float x;
    float y;
    float z;
    float w;
};

bool FUN_142489a90(Obj* a1);
bool FUN_1407709c0(void* a1, Box* a2, Box* a3, void* a4);

bool FUN_140770590(Obj* a1, float a2, void* a3)
{
    Box lo;
    Box hi;
    lo.x = a1->x - a2;
    lo.z = DAT_142c4b1f4;
    lo.y = a1->y - a2;
    hi.z = DAT_142c48d68;
    hi.x = a1->x + a2;
    hi.y = a1->y + a2;

    if (FUN_142489a90(a1)) {
        if (FUN_1407709c0(a1->ptr, &lo, &hi, a3)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140770590

// @f4 0x140770630
namespace f4m_140770630 {
class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray;
class BSTArrayHeapAllocator;

template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSPathingLocation {
public:
    bool ResolveNavMeshInfo();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// `anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> (placeholder name).
struct FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator;

// `anonymous namespace'::ForEachConnectedNavmeshWithinRadiusRecursive<FetchConnectedNavmeshinfoFunctor<...> >
bool FUN_140770c10(const BSNavmeshInfo* apNavMesh, const NiPoint3& arSearchAABBMin, const NiPoint3& arSearchAABBMax,
                   FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator& arFunctor);

// src: PC_PDB_2019 0x140770630
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadius<FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> >
bool FUN_140770630(BSPathingLocation& aLocation, float afRadius,
                   FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator& arFunctor) {
    NiPoint3 searchAABBMin(aLocation.Location.x - afRadius, aLocation.Location.y - afRadius, -FLT_MAX);
    NiPoint3 searchAABBMax(aLocation.Location.x + afRadius, aLocation.Location.y + afRadius, FLT_MAX);
    if (aLocation.ResolveNavMeshInfo() &&
        FUN_140770c10(aLocation.pNavMesh, searchAABBMin, searchAABBMax, arFunctor)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140770630

// @f4 0x1407706d0
namespace f4m_1407706d0 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;
unsigned char FUN_140770e60(void*, void*, void*, void*);
unsigned char FUN_142489a90(float, float, float, float);

bool FUN_1407706d0(Object* apArg1, float apArg2, void* apArg3)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    float value = apArg1->m0;
    float value2 = apArg1->m4;
    tmp.m0 = apArg1->m0 - apArg2;
    tmp.m8 = DAT_142c4b1f4;
    tmp2.m8 = DAT_142c48d68;
    tmp.m4 = value2 - apArg2;
    tmp2.m0 = value + apArg2;
    tmp2.m4 = value2 + apArg2;
    if ((FUN_142489a90(DAT_142c48d68, apArg2, value2 - apArg2, value2 + apArg2)) != 0 && (FUN_140770e60(apArg1->m10, &tmp, &tmp2, apArg3)) != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1407706d0
