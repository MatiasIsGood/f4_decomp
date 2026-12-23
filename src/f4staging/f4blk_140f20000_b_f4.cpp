// src/f4staging/f4blk_140f20000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f2b8f0
namespace f4m_140f2b8f0 {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f2b8f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BSNavmeshInfo;

// A 3-float point.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A point on a navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    NiPoint3 Position;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A request to warp to a location.  src: PC_PDB_2019 OptWarpToMessage
struct OptWarpToMessage {
    OptWarpToMessage(const BSPathingLocation& arLocation, const NiPoint3& arAngle, uint32_t auiMessageCount)
        : Location(arLocation), Angle(arAngle), uiMessageCount(auiMessageCount)
    {
    }

    BSPathingLocation Location;
    NiPoint3 Angle;
    uint32_t uiMessageCount;
};

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f2b8f0
class Unknown140f2b8f0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add<const BSPathingLocation&, const NiPoint3&, unsigned int>: appends a message and returns its index.
    // src: PC_PDB_2019 0x140f2b8f0
    uint32_t FUN_140f2b8f0(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2);
};

uint32_t Unknown140f2b8f0::FUN_140f2b8f0(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2)
{
    Unknown140f2b8f0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(OptWarpToMessage));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<OptWarpToMessage*>(data) + index) OptWarpToMessage(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace f4m_140f2b8f0

// @f4 0x140f2baa0
namespace f4m_140f2baa0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3() {}
};
class BSPathingLocation;
extern void FUN_142488de0(BSPathingLocation*, const BSPathingLocation*);
class BSPathingLocation {
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation& rhs) { FUN_142488de0(this, &rhs); }
};
struct OptWarpToMessage {
    BSPathingLocation Location;
    NiPoint3 Angle;
    unsigned uiMessageCount;
    OptWarpToMessage(const BSPathingLocation& location, const NiPoint3& angle, unsigned count)
        : Location(location), Angle(angle), uiMessageCount(count) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned, unsigned, P0, P1, P2);
};
template<> template<>
// src: PC_PDB_2019 0x140f2baa0
void BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::ConstructItems<
    const BSPathingLocation&, const NiPoint3&, unsigned>(
    unsigned aiStartIndex, unsigned aiCount, const BSPathingLocation& aP0,
    const NiPoint3& aP1, unsigned aP2)
{
    OptWarpToMessage* next = static_cast<OptWarpToMessage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) OptWarpToMessage(aP0, aP1, aP2);
}
}   // namespace f4m_140f2baa0
