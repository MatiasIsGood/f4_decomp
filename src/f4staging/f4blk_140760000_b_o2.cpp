// src/f4staging/f4blk_140760000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14076b7b0
namespace f4m_14076b7b0 {
void* FUN_140496060(void* obj, void* a, float f, uint64_t e);
void* FUN_1403bac30(void* obj, void* a, float f, uint64_t e);

class Obj2 {
public:
    uint8_t pad0[0x1a];
    uint8_t type;
};

class Handler {
public:
    void* Dispatch(Obj2* obj, void* a, float f, uint64_t e);
};

void* Handler::Dispatch(Obj2* obj, void* a, float f, uint64_t e)
{
    if (obj) {
        if (obj->type == 0x4a) {
            return FUN_140496060(obj, a, f, e);
        }
        return FUN_1403bac30(obj, a, f, e);
    }
    return 0;
}
}   // namespace f4m_14076b7b0

// @f4 0x14076b890
namespace f4m_14076b890 {
struct Localm48;
class Type1_0;

struct Member8_Localm48
{
	char data[0x8];
};

struct Localm48
{
	Type1_0* p0;
	Member8_Localm48 k8;
	char pad10[0x30];
};

class Type1_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void FUN_14076c2b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_142488fd0(void*, unsigned __int64, void*);
unsigned char FUN_142490190(unsigned __int64, void*, unsigned __int64);
void FUN_1424891c0(void*);

unsigned char FUN_14076b890(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm48 kLocalm48;
	kLocalm48.p0 = 0;
	FUN_14076c2b0(auiArg0, auiArg1, auiArg2, auiArg3, &kLocalm48);
	FUN_142488fd0(&kLocalm48.k8, auiArg1, &kLocalm48);
	Type1_0* v0 = (Type1_0*)kLocalm48.p0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	unsigned char r3 = FUN_142490190(auiArg0, &kLocalm48.k8, auiArg4);
	unsigned int v1 = (unsigned char)r3;
	FUN_1424891c0(&kLocalm48.k8);
	return (unsigned char)v1;
}
}   // namespace f4m_14076b890

// @f4 0x14076ba00
namespace f4m_14076ba00 {
void FUN_14076e5b0(void* unk1, float unk2, void* unk3, void* unk4);
void FUN_14076ed30(void* unk1, float unk2, void* unk3, void* unk4);
void FUN_14076f4b0(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void FUN_14076ba40(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void FUN_14076ba00(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void FUN_14076ba20(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 4 helper.
void Pathing::FUN_14076ba00(void* unk1, float unk2, void* unk3)
{
    FUN_14076ed30(unk1, unk2, unk3, NULL);
}
}   // namespace f4m_14076ba00

// @f4 0x14076ba20
namespace f4m_14076ba20 {
void FUN_14076e5b0(void* unk1, float unk2, void* unk3, void* unk4);
void FUN_14076ed30(void* unk1, float unk2, void* unk3, void* unk4);
void FUN_14076f4b0(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void FUN_14076ba40(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void FUN_14076ba00(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void FUN_14076ba20(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 10 helper.
void Pathing::FUN_14076ba20(void* unk1, float unk2, void* unk3)
{
    FUN_14076e5b0(unk1, unk2, unk3, NULL);
}
}   // namespace f4m_14076ba20

// @f4 0x14076ba40
namespace f4m_14076ba40 {
void FUN_14076e5b0(void* unk1, float unk2, void* unk3, void* unk4);
void FUN_14076ed30(void* unk1, float unk2, void* unk3, void* unk4);
void FUN_14076f4b0(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void FUN_14076ba40(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void FUN_14076ba00(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void FUN_14076ba20(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 3 helper.
void Pathing::FUN_14076ba40(void* unk1, float unk2, void* unk3)
{
    FUN_14076f4b0(unk1, unk2, unk3, NULL);
}
}   // namespace f4m_14076ba40

// @f4 0x14076ba60
namespace f4m_14076ba60 {
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;

struct PathingLocation
{
    float x;
    float y;
    float z;
    uint32_t unk0C;
    void* navMesh;
};

bool FUN_142489a90(PathingLocation* location);
void FUN_140770770(void* navMesh, const NiPoint3* min, const NiPoint3* max, const uint64_t* filter);

class Pathing
{
public:
    void FUN_14076ba60(PathingLocation* location, float radius, uint64_t filter);
};

void Pathing::FUN_14076ba60(PathingLocation* location, float radius, uint64_t filter)
{
    uint64_t search = filter;
    NiPoint3 max;
    NiPoint3 min;
    min.x = location->x - radius;
    min.y = location->y - radius;
    min.z = DAT_142c4b1f4;
    max.x = location->x + radius;
    max.y = location->y + radius;
    max.z = DAT_142c48d68;
    if (FUN_142489a90(location))
        FUN_140770770(location->navMesh, &min, &max, &search);
}
}   // namespace f4m_14076ba60

// @f4 0x14076baf0
namespace f4m_14076baf0 {
// FUN_14076baf0: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in DAT_142c4b1f4 and DAT_142c48d68) and, when
// FUN_142489a90 accepts the area, hands the box and a visitor made from the given context to FUN_1407709c0 with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Point3
{
    float x;
    float y;
    float z;
};

struct CellSet;

struct Area
{
    float x;
    float y;
    uint8_t unknown008[0x8];
    CellSet* cells;
};

struct Visitor
{
    void* context;
};

extern float DAT_142c4b1f4;   // the lowest height of the box
extern float DAT_142c48d68;   // the highest height of the box

bool FUN_142489a90(Area* area);
void FUN_1407709c0(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void FUN_14076baf0(void* owner, Area* area, float radius, void* context)
{
    Visitor visitor = { context };
    Point3 lower = { area->x - radius, area->y - radius, DAT_142c4b1f4 };
    Point3 upper = { area->x + radius, area->y + radius, DAT_142c48d68 };
    if (FUN_142489a90(area))
        FUN_1407709c0(area->cells, lower, upper, visitor);
}
}   // namespace f4m_14076baf0

// @f4 0x14076bb80
namespace f4m_14076bb80 {
// FUN_14076bb80: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in DAT_142c4b1f4 and DAT_142c48d68) and, when
// FUN_142489a90 accepts the area, hands the box and a visitor made from the given context to FUN_140770e60 with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Point3
{
    float x;
    float y;
    float z;
};

struct CellSet;

struct Area
{
    float x;
    float y;
    uint8_t unknown008[0x8];
    CellSet* cells;
};

struct Visitor
{
    void* context;
};

extern float DAT_142c4b1f4;   // the lowest height of the box
extern float DAT_142c48d68;   // the highest height of the box

bool FUN_142489a90(Area* area);
void FUN_140770e60(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void FUN_14076bb80(void* owner, Area* area, float radius, void* context)
{
    Visitor visitor = { context };
    Point3 lower = { area->x - radius, area->y - radius, DAT_142c4b1f4 };
    Point3 upper = { area->x + radius, area->y + radius, DAT_142c48d68 };
    if (FUN_142489a90(area))
        FUN_140770e60(area->cells, lower, upper, visitor);
}
}   // namespace f4m_14076bb80

// @f4 0x14076bc10
namespace f4m_14076bc10 {
// FUN_14076bc10: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in DAT_142c4b1f4 and DAT_142c48d68) and, when
// FUN_142489a90 accepts the area, hands the box and a visitor made from the given context to FUN_140770c10 with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Point3
{
    float x;
    float y;
    float z;
};

struct CellSet;

struct Area
{
    float x;
    float y;
    uint8_t unknown008[0x8];
    CellSet* cells;
};

struct Visitor
{
    void* context;
};

extern float DAT_142c4b1f4;   // the lowest height of the box
extern float DAT_142c48d68;   // the highest height of the box

bool FUN_142489a90(Area* area);
void FUN_140770c10(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void FUN_14076bc10(void* owner, Area* area, float radius, void* context)
{
    Visitor visitor = { context };
    Point3 lower = { area->x - radius, area->y - radius, DAT_142c4b1f4 };
    Point3 upper = { area->x + radius, area->y + radius, DAT_142c48d68 };
    if (FUN_142489a90(area))
        FUN_140770c10(area->cells, lower, upper, visitor);
}
}   // namespace f4m_14076bc10

// @f4 0x14076bca0
namespace f4m_14076bca0 {
typedef uint64_t vfunc_t(...);

class NiPoint3;
class PathingCell;
class TESObjectCELL;
class TESWorldSpace;
float FUN_14076bca0(uint8_t *self,uint8_t *a1);
class PathingCell {
public:
    TESWorldSpace * GetWorldSpace() const;
    TESObjectCELL * GetInteriorCell() const;
};
class TESWorldSpace {
public:
    bool GetWaterHeight(NiPoint3 const &, float &);
};

bool FUN_1403b4d90(uint8_t *, uint8_t *, float *, uint8_t *);

int FUN_1407761b0();

uint8_t * FUN_142489a50(uint8_t *);

float FUN_14076bca0(uint8_t *self,uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *this_00;
    float v2;
    int v3;
    int v4;
    uint8_t *v5;
    uint8_t *this_01;
    uint8_t *this_02;
    float home_18;

    home_18 = -3.402823466e+38f;
    v5 = FUN_142489a50(a1);
    this_00 = *(uint8_t **)v5;
    if (this_00 != (uint8_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(this_00 + 8));
        if (this_00 > 0) {
            v3 = (*(int (**)(uint8_t *))(*(int64_t *)this_00 + 8))(this_00);
            v4 = FUN_1407761b0();
            if (v3 == v4) {
                this_01 = ((uint8_t *)(((PathingCell *)(this_00))->GetWorldSpace()));
                if (this_01 != (uint8_t *)0x0) {
                    ((TESWorldSpace *)(this_01))->GetWaterHeight(*(NiPoint3 const *)((uint8_t *)a1), *(float *)(&home_18));
                }
                else {
                    this_02 = ((uint8_t *)(((PathingCell *)(this_00))->GetInteriorCell()));
                    if (this_02 != (uint8_t *)0x0) {
                        FUN_1403b4d90(this_02,(uint8_t *)a1,&home_18, (uint8_t *)0x0);
                    }
                }
            }
        }
    }
    v2 = home_18;
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 8;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)this_00))(this_00,1);
        }
    }
    return v2;
}
}   // namespace f4m_14076bca0

// @f4 0x14076bd70
namespace f4m_14076bd70 {
void FUN_1407700b0(void* arg0, void* arg1, void* arg2);

void FUN_14076bd70(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    FUN_1407700b0(arg1, &local, arg2);
}
}   // namespace f4m_14076bd70

// @f4 0x14076bda0
namespace f4m_14076bda0 {
void FUN_14076ffa0(void* arg0, void* arg1, void* arg2);

void FUN_14076bda0(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    FUN_14076ffa0(arg1, &local, arg2);
}
}   // namespace f4m_14076bda0

// @f4 0x14076bdd0
namespace f4m_14076bdd0 {
void FUN_1407701c0(void* arg0, void* arg1, void* arg2);

void FUN_14076bdd0(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    FUN_1407701c0(arg1, &local, arg2);
}
}   // namespace f4m_14076bdd0

// @f4 0x14076be00
namespace f4m_14076be00 {
void FUN_1407703e0(void* arg0, void* arg1, void* arg2);

void FUN_14076be00(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    FUN_1407703e0(arg1, &local, arg2);
}
}   // namespace f4m_14076be00

// @f4 0x14076be30
namespace f4m_14076be30 {
void FUN_1407702d0(void* arg0, void* arg1, void* arg2);

void FUN_14076be30(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    FUN_1407702d0(arg1, &local, arg2);
}
}   // namespace f4m_14076be30

// @f4 0x14076be60
namespace f4m_14076be60 {
extern "C" bool FUN_142489a90(void* object);
extern "C" bool FUN_14076bed0(void* owner, void* first, void* second);

// The state object whose first field at +0x10 is used.
// src: reasoned name
struct Tracked {
    char pad0[0x10];
    void* value;  // +0x10
};

// Combines the two tracked values when both are usable.
// src: reasoned name
bool CombineValues(void* owner, Tracked* first, Tracked* second)
{
    if (!FUN_142489a90(first) || !FUN_142489a90(second))
        return false;
    return FUN_14076bed0(owner, first->value, second->value);
}
}   // namespace f4m_14076be60

// @f4 0x14076bed0
namespace f4m_14076bed0 {
class ScrapHeap;  // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];

// Navmesh link counts  // src: PDB 1.10.155
struct BSNavmeshInfo
{
    char pad0[0x30];
    uint16_t adjacentDynamicMeshCount;  // AdjacentDynamicMeshesA.iSize  // src: PDB 1.10.155
    char pad32[8];
    uint16_t adjacentMeshCount;  // src: PDB 1.10.155
};

// BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct VisitedNavmeshArray
{
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

extern "C" {
// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void FUN_141b10d50(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10fc0(BSTArrayBase* apBase);
// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void FUN_141b114b0(VisitedNavmeshArray* apArray);
// anonymous namespace::CheckNavmeshesConnectedRecursive  // src: PDB 1.10.155
bool FUN_14076cee0(const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2, VisitedNavmeshArray* apVisited);
}

// Pathing::CheckNavmeshesConnected  // src: PDB 1.10.155
bool FUN_14076bed0(void* aThis, const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2)
{
    if (apNavmesh1 == apNavmesh2)
        return true;

    unsigned short n1 = apNavmesh1->adjacentMeshCount + apNavmesh1->adjacentDynamicMeshCount;
    unsigned short n2 = apNavmesh2->adjacentMeshCount + apNavmesh2->adjacentDynamicMeshCount;
    if (n1 == 0 || n2 == 0)
        return false;

    VisitedNavmeshArray visited;
    visited.allocator.pScrapHeap = nullptr;
    visited.allocator.pBuffer = nullptr;
    visited.allocator.uiAllocSize = 0;
    FUN_141b10d00(&visited.base);

    ScrapAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &visited.allocator;
    FUN_141b10d50(&visited.base, &functor, 0x20u, 8u);

    bool connected = FUN_14076cee0(apNavmesh1, apNavmesh2, &visited);

    if (visited.allocator.pBuffer != nullptr)
    {
        FUN_141b114b0(&visited);
        visited.base.size = 0;
    }
    FUN_141b10fc0(&visited.base);
    return connected;
}
}   // namespace f4m_14076bed0

// @f4 0x14076bfc0
namespace f4m_14076bfc0 {
extern float DAT_142c86928;

float FUN_14076bfc0()
{
    return DAT_142c86928;
}
}   // namespace f4m_14076bfc0
