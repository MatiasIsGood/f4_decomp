// src/f4staging/f4blk_142480000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiPoint3.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x14248a7f0
namespace f4m_14248a7f0 {
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global_1458ceb18
{
	void* m_00;  // 00
	void* m_08;  // 08
};

extern Global_1458ceb18* DAT_1458ceb18;

void FUN_14248a810(void* a_object, void** a_entry);

// Calls FUN_14248a810 with the member at +8 of the object the global points to.
void FUN_14248a7f0(void* a_object)
{
	FUN_14248a810(a_object, &DAT_1458ceb18->m_08);
}
}   // namespace f4m_14248a7f0

// @f4 0x14248a890
namespace f4m_14248a890 {
// BSPathingCell, virtual QValid at slot 8.  src: PDB 1.10.155
class BSPathingCell {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual bool QValid() = 0;
};

// src: PDB 1.10.155 BSPathingLocation
struct BSPathingLocation {
    float Location[3];
    void* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* pCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PDB 1.10.155 BSPathingLocation::QValid
bool FUN_14248a890(BSPathingLocation* pLocation)
{
    bool result = true;
    if ((pLocation->uiFlags & 2u) <= 0u) {
        BSPathingCell* pCell = pLocation->pCell;
        if (pCell == nullptr || !pCell->QValid())
            return false;
    }
    return result;
}
}   // namespace f4m_14248a890

// @f4 0x14248aa70
namespace f4m_14248aa70 {
// An object with a 16-bit value at +0x28.
struct ShortValue_14248aa70
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	void* unk20;             // 20
	unsigned short m_value;  // 28

	void FUN_14248aa70();
};

// Sets the 16-bit value to all ones.
void ShortValue_14248aa70::FUN_14248aa70()
{
	m_value = 0xFFFF;
}
}   // namespace f4m_14248aa70

// @f4 0x14248aa80
namespace f4m_14248aa80 {
int FormatTextBuffer(char* dest, size_t capacity, const char* format, ...);
struct NavMeshInfoID { unsigned id; };
struct NavMeshInfoList : BSTArrayHeapAllocator, BSTArrayBase {
    NavMeshInfoID* operator[](unsigned index) const {
        return static_cast<NavMeshInfoID**>(data)[index];
    }
};
struct PathingLocation {
    float x, y, z;
    NavMeshInfoID* mesh;
    NavMeshInfoList* meshes;
    void* cell;
    unsigned short triangle;
};

// src: STRING "<Unknown Pathing Location>"
void FormatPathingLocation(const PathingLocation& location, char* output, int size)
{
    if (location.mesh) {
        char meshID[260];
        FormatTextBuffer(meshID, sizeof(meshID), "%08x", location.mesh->id);
        if (location.triangle != 0xffff)
            FormatTextBuffer(output, size, "%s, Tri %u, %.2f %.2f %.2f", meshID,
                             location.triangle, location.x, location.y, location.z);
        else
            FormatTextBuffer(output, size, "%s, %.2f %.2f %.2f", meshID,
                             location.x, location.y, location.z);
    } else if (location.meshes) {
        char list[260];
        FormatTextBuffer(list, sizeof(list), "[");
        unsigned count = location.meshes->size < 20 ? location.meshes->size : 20;
        for (unsigned i = 0; i < count; ++i) {
            char meshID[260];
            FormatTextBuffer(meshID, sizeof(meshID), "%08x", (*location.meshes)[i]->id);
            strcat_s(list, sizeof(list), meshID);
            if (i < location.meshes->size - 1)
                strcat_s(list, sizeof(list), ", ");
        }
        strcat_s(list, sizeof(list), "]");
        FormatTextBuffer(output, size, "%.2f %.2f %.2f %s",
                         location.x, location.y, location.z, list);
    } else if (location.cell) {
        char cellName[260];
        cellName[0] = '\0';
        FormatTextBuffer(output, size, "<Cell %s has no navmesh>", cellName);
    } else {
        FormatTextBuffer(output, size, "<Unknown Pathing Location>");
    }
}
}   // namespace f4m_14248aa80

// @f4 0x14248acf0
namespace f4m_14248acf0 {
// src: PC_PDB_2019 0x14248acf0

class NiPoint2 {
public:
    float x;
    float y;
    NiPoint2() {}
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
};

struct BSNavmeshInfo {
    uint8_t pad00[0x40];
    void* pNavMesh;
};

struct FindTriangleForLocationFilter {
    uint8_t pad00[8];
};

class BSPathingLocation;

class BSPathing {
public:
    struct CheckLineOfSightFilter;

    uint8_t pad00[0x08];
    FindTriangleForLocationFilter kDefaultFilter;

    bool CheckLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation* apHitLoc, CheckLineOfSightFilter* apFilter);
};

extern BSPathing* DAT_1458ceb18;
extern uint32_t DAT_146593d60;
extern __declspec(align(16)) NiPoint2 DAT_1438a3290[8];
extern const __m128 DAT_14302de10;
extern const __m128 DAT_14302de20;
extern const __m128 DAT_14302de30;

class BSPathingLocation {
public:
    NiPoint3 Location;
    uint32_t pad0C;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;

    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool IsValidLocation(float afRadius);
};

bool BSPathingLocation::IsValidLocation(float afRadius) {
    bool bValid = true;
    if (ResolveNavMeshInfo(DAT_1458ceb18->kDefaultFilter) &&
        pNavMesh && pNavMesh->pNavMesh && usTriangle != 0xFFFF && afRadius > 0.0f) {
        if (!(DAT_146593d60 & 1)) {
            DAT_146593d60 |= 1;
            DAT_1438a3290[1].x = 0.70710677f;
            DAT_1438a3290[1].y = 0.70710677f;
            *reinterpret_cast<__m128*>(&DAT_1438a3290[2]) = DAT_14302de10;
            *reinterpret_cast<__m128*>(&DAT_1438a3290[4]) = DAT_14302de30;
            *reinterpret_cast<__m128*>(&DAT_1438a3290[6]) = DAT_14302de20;
        }
        for (uint32_t i = 0; i < 8 && bValid; ++i) {
            NiPoint3 testLocation;
            testLocation.x = Location.x + afRadius * DAT_1438a3290[i].x;
            testLocation.y = Location.y + afRadius * DAT_1438a3290[i].y;
            testLocation.z = Location.z;
            bValid = DAT_1458ceb18->CheckLineOfSight(*this, testLocation, 0, 0);
        }
    } else {
        bValid = false;
    }
    return bValid;
}
}   // namespace f4m_14248acf0

// @f4 0x14248ae60
namespace f4m_14248ae60 {
struct BSTSmartPointerIntrusiveRefCount {};
class BSNavmesh;
class BSNavmeshInfo;

class BSNavmesh {
public:
    virtual ~BSNavmesh() throw();
    long refs;
    bool ComputeTriangleZForLocation(unsigned short tri, const NiPoint3& loc, float& z) const throw();
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* p;
    BSTSmartPointer() throw() : p(0) {}
    ~BSTSmartPointer() throw() {}
    operator T*() const throw() { return p; }
    T* operator->() const throw() { return p; }
    BSTSmartPointer& operator=(T* v) throw() {
        T* old = p;
        p = v;
        if (old) {
            if (_InterlockedDecrement((long*)&old->refs) == 0) {
                void** vt = *(void***)old;
                ((void (__fastcall *)(T*, int))vt[0])(old, 1);
            }
        }
        return *this;
    }
};

typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> SmartPtr;
struct FindTriangleForLocationFilter { char pad[0x20]; };
class BSNavmeshInfo { public: char pad[0x40]; void* x; bool GetNavMesh(SmartPtr& out) const throw(); };
class BSPathingCell;
extern unsigned char* DAT_1458ceb18;
extern float DAT_142c48d68;
class BSPathingLocation {
public:
    NiPoint3 Location; int pad; const BSNavmeshInfo* pNavMesh; const void* pNavMeshes; void* spCell; unsigned short usTriangle;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter) throw();
    float GetNavMeshHeightOffset() throw();
};

float BSPathingLocation::GetNavMeshHeightOffset() {
    float fresult = DAT_142c48d68;
    SmartPtr spnavmesh; spnavmesh.p = 0;
    if (ResolveNavMeshInfo(*(FindTriangleForLocationFilter*)(DAT_1458ceb18 + 8)) && pNavMesh && pNavMesh->x && usTriangle != 0xffff) {
        if (spnavmesh) spnavmesh = (BSNavmesh*)0;
        if (pNavMesh) pNavMesh->GetNavMesh(spnavmesh);
        if (spnavmesh.p && spnavmesh.p->ComputeTriangleZForLocation(usTriangle, Location, fresult))
            fresult = Location.z - fresult;
    }
    __m128 resultVec = _mm_load_ss(&fresult);
    if (spnavmesh.p) {
        BSNavmesh* old = spnavmesh.p;
        if (_InterlockedDecrement((long*)&old->refs) == 0) {
            void** vt = *(void***)old;
            ((void (__fastcall *)(BSNavmesh*, int))vt[0])(old, 1);
        }
    }
    return _mm_cvtss_f32(resultVec);
}
}   // namespace f4m_14248ae60

// @f4 0x14248af80
namespace f4m_14248af80 {
class DispatchInterface14248af80_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t, float) = 0;
};

extern uint64_t DAT_145a060e0;

uint64_t FUN_14248af80(uint64_t arg1, uint64_t arg2, float arg3)
{
    const uint64_t value1 = DAT_145a060e0;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14248af80_2a*>(value1)->Invoke(arg1, arg1 + 0x20, arg2, arg2 + 0x20, arg3);
    return callResult1;
}
}   // namespace f4m_14248af80

// @f4 0x14248afc0
namespace f4m_14248afc0 {
// The filter a triangle search passes through.  src: RTTI
class FindTriangleForLocationFilter {
public:
    virtual bool Accept(const void* triangle);
};

// Accepts triangles within a height range.  src: RTTI
class FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter {
public:
    FindTriangleForLocationFilterCheckDeltaZ() : maxDeltaUp(3.402823466e+38F), maxDeltaDown(3.402823466e+38F) {}
    virtual bool Accept(const void* triangle);

    float maxDeltaUp;
    float maxDeltaDown;
};

class NavMesh;
class NavMeshInfo;

// A location on the navmesh: the mesh it is on and the triangle index.
struct NavMeshLocation {
    uint8_t unk00[0x10];
    NavMeshInfo* info;
    uint8_t unk18[0x10];
    uint16_t triangle;
};

bool FUN_142489ab0(NavMeshLocation* location, FindTriangleForLocationFilter* filter);
void FUN_14250ee00(NavMeshInfo* info, NavMesh** mesh);
bool FUN_1424b8b90(NavMesh* mesh, uint16_t triangle);

inline bool HasTriangle(const NavMeshLocation* location) {
    return location->info && location->triangle != 0xffff;
}

// True when the location's triangle is valid, looking it up first when search is set.
bool FUN_14248afc0(NavMeshLocation* location, bool search) {
    if (!HasTriangle(location)) {
        if (!search) {
            return false;
        }
        FindTriangleForLocationFilterCheckDeltaZ filter;
        if (!FUN_142489ab0(location, &filter) || !HasTriangle(location)) {
            return false;
        }
    }
    NavMesh* mesh;
    FUN_14250ee00(location->info, &mesh);
    if (mesh && FUN_1424b8b90(mesh, location->triangle)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14248afc0
