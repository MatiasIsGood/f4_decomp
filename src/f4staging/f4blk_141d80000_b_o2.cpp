// src/f4staging/f4blk_141d80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141d8b5b0
namespace f4m_141d8b5b0 {
// Field subset of bhkCollisionFilter used here. // src: PDB 1.10.155
struct CollisionFilter
{
	unsigned char reserved[0x20];
	unsigned int uiPartFlagA[32]; // src: PDB 1.10.155
};

// bhkCollisionFilter::SetPartCollision // src: PDB 1.10.155
void FUN_141d8b5b0(CollisionFilter* filter, int partA, int partB, bool abSet)
{
	if ( abSet )
	{
		filter->uiPartFlagA[partA] |= 1u << partB;
		filter->uiPartFlagA[partB] |= 1u << partA;
	}
	else
	{
		filter->uiPartFlagA[partA] &= ~(1u << partB);
		filter->uiPartFlagA[partB] &= ~(1u << partA);
	}
}
}   // namespace f4m_141d8b5b0

// @f4 0x141d8b620
namespace f4m_141d8b620 {
struct Matrix {
    char pad[0x1a0]; unsigned __int64 rows[64];
    void FUN_141d8b620(int a, int b, bool set);
};
void Matrix::FUN_141d8b620(int a, int b, bool set) {
    if (set) {
        rows[a] |= 1ULL << b;
        rows[b] |= 1ULL << a;
    } else {
        rows[a] &= ~(1ULL << b);
        rows[b] &= ~(1ULL << a);
    }
}
}   // namespace f4m_141d8b620

// @f4 0x141d8b6a0
namespace f4m_141d8b6a0 {
struct Object
{
    uint8_t unknown000[0x1a0];
    uint64_t bits[0x2f];
};

void FUN_141d8b6a0(Object* object, int index, uint64_t value)
{
    uint64_t mask = 1;
    uint64_t slot = mask << index;
    object->bits[index] = value;
    uint64_t* bits = &object->bits[0];
    uint64_t count = 0x2f;
    do
    {
        if ((value & mask) != 0)
            *bits |= slot;
        else
            *bits &= ~slot;
        mask += mask;
        ++bits;
        --count;
    } while (count != 0);
}
}   // namespace f4m_141d8b6a0

// @f4 0x141d8b840
namespace f4m_141d8b840 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141d8b840()
{
    return true;
}
}   // namespace f4m_141d8b840

// @f4 0x141d8b850
namespace f4m_141d8b850 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141d8b850()
{
    return true;
}
}   // namespace f4m_141d8b850

// @f4 0x141d8b860
namespace f4m_141d8b860 {
namespace hknpCollisionQueryType {
enum Enum : int;
}

struct hknpQueryFilterData {
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput : hknpQueryFilterData {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;

    hkUint8 m_type;
};

class CFilter {
public:
    CFilter(hkUint32 bits) : m_filterInfo(bits) {}

    bool isInvalid() const { return m_filterInfo == 0xffffffffu; }
    bool collisionDisabled() const { return ((m_filterInfo >> 14) & 1) != 0; }
    hkUint32 systemGroupBits() const { return m_filterInfo & 0xffff0000u; }
    hkUint32 layer() const { return m_filterInfo & 0x7f; }

private:
    hkUint32 m_filterInfo;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;

private:
    bool IsCollisionEnabled(CFilter a, CFilter b) const;
    hkUint64 m_layerMask;
    CFilter m_filter;
    bool m_includeDisabled;
};

inline bool hknpBSCustomCollisionFilter::IsCollisionEnabled(CFilter a, CFilter b) const {
    const CFilter target = a.isInvalid() ? b : a;
    if (!m_includeDisabled && target.collisionDisabled())
        return false;
    const hkUint32 group = target.systemGroupBits();
    if (!group)
        return true;
    return (m_filter.systemGroupBits() ^ group)
               ? (m_layerMask & (hkUint64(1) << target.layer())) != 0
               : false;
}

// src: PC_PDB_2019 0x141d8b860
bool hknpBSCustomCollisionFilter::isCollisionEnabled(
    hknpCollisionQueryType::Enum, const hknpQueryFilterData& query, const hknpBody& body) const {
    return IsCollisionEnabled(query.m_collisionFilterInfo, body.m_collisionFilterInfo);
}
}   // namespace f4m_141d8b860

// @f4 0x141d8b8d0
namespace f4m_141d8b8d0 {
struct hknpBody;
class hknpShape;

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
}

struct hknpQueryFilterData
{
    unsigned short m_materialId;
    unsigned short m_pad2;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

class CFilter
{
public:
    __forceinline CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

static __forceinline CFilter SelectFilter(CFilter aFilterA, CFilter aFilterB)
{
    return (aFilterA.uiFilter == 0xffffffff) ? aFilterB : aFilterA;
}


class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
        const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const = 0;

    char m_pad8[0x18 - 0x8];
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
        const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const;

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 0x141d8b8d0
bool hknpBSCustomCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
    const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const
{
    CFilter filter = SelectFilter(arShapeInputA.m_filterData.m_collisionFilterInfo,
        arShapeInputB.m_filterData.m_collisionFilterInfo);
    if (IgnoreNoCollisionFlag || !filter.GetNoCollision())
    {
        unsigned int uiGroup = filter.GetGroup();
        if (!uiGroup)
            return true;
        if ((CustomFilter.GetGroup() ^ uiGroup) != 0)
            return (CollideAgainstLayers & (1ui64 << filter.GetLayer())) ? true : false;
    }
    return false;
}
}   // namespace f4m_141d8b8d0

// @f4 0x141d8b950
namespace f4m_141d8b950 {
namespace hknpCollisionQueryType {
enum Enum : int;
}

struct hknpQueryFilterData {
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput : hknpQueryFilterData {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;

    hkUint8 m_type;
};

class CFilter {
public:
    CFilter(hkUint32 bits) : m_filterInfo(bits) {}

    bool isInvalid() const { return m_filterInfo == 0xffffffffu; }
    bool collisionDisabled() const { return ((m_filterInfo >> 14) & 1) != 0; }
    hkUint32 systemGroupBits() const { return m_filterInfo & 0xffff0000u; }
    hkUint32 layer() const { return m_filterInfo & 0x7f; }

private:
    hkUint32 m_filterInfo;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;

private:
    bool IsCollisionEnabled(CFilter a, CFilter b) const;
    hkUint64 m_layerMask;
    CFilter m_filter;
    bool m_includeDisabled;
};

// src: PC_PDB_2019 0x141d8b950
bool hknpBSCustomCollisionFilter::IsCollisionEnabled(CFilter a, CFilter b) const {
    const CFilter target = a.isInvalid() ? b : a;
    if (!m_includeDisabled && target.collisionDisabled())
        return false;
    const hkUint32 group = target.systemGroupBits();
    if (!group)
        return true;
    return (m_filter.systemGroupBits() ^ group)
               ? (m_layerMask & (hkUint64(1) << target.layer())) != 0
               : false;
}
}   // namespace f4m_141d8b950

// @f4 0x141d8b9c0
namespace f4m_141d8b9c0 {
struct Head_141d8b9c0 {
    char bytes[0x18];
};

struct Interface_141d8b9c0 {
    void* vtable;
};

struct Instance_141d8b9c0 : public Head_141d8b9c0, public Interface_141d8b9c0 {
};

extern Instance_141d8b9c0* DAT_1458e0ad8;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface_141d8b9c0* FUN_141d8b9c0(Interface_141d8b9c0* object)
{
    DAT_1458e0ad8 = static_cast<Instance_141d8b9c0*>(object);
    return object;
}
}   // namespace f4m_141d8b9c0

// @f4 0x141d8b9f0
namespace f4m_141d8b9f0 {
// The live instance pointer this registrar updates.  src: reasoned name
extern "C" void* DAT_1458e0ad8;

// Registers the instance behind the given subobject and returns it.
// src: reasoned name
void* FUN_141d8b9f0(void* object)
{
    DAT_1458e0ad8 = object != NULL ? (void*)((char*)object - 0x18) : NULL;
    return object;
}
}   // namespace f4m_141d8b9f0

// @f4 0x141d8ba20
namespace f4m_141d8ba20 {
// Returns its argument unchanged.
void* FUN_141d8ba20(void* object)
{
    return object;
}
}   // namespace f4m_141d8ba20

// @f4 0x141d8ba30
namespace f4m_141d8ba30 {
extern void* DAT_1458e0ad8;

void FUN_141d8ba30()
{
    DAT_1458e0ad8 = 0;
}
}   // namespace f4m_141d8ba30

// @f4 0x141d8ba40
namespace f4m_141d8ba40 {
extern void* DAT_1458e0ad8;

void FUN_141d8ba40()
{
    DAT_1458e0ad8 = 0;
}
}   // namespace f4m_141d8ba40

// @f4 0x141d8ba50
namespace f4m_141d8ba50 {
// Does nothing (an empty override or callback).
void FUN_141d8ba50()
{
}
}   // namespace f4m_141d8ba50

// @f4 0x141d8ba60
namespace f4m_141d8ba60 {
uint64_t FUN_141b41e60(uint64_t);

extern unsigned char DAT_142c4a7c0[];
extern uint64_t DAT_1458e0ad8;

uint64_t FUN_141d8ba60(uint64_t arg1)
{
    uint64_t loopValue9_1 = arg1 + 0x7b0;
    uint32_t loopValue9_2 = 0x1f;
    for (;;) {
        loopValue9_1 = (loopValue9_1 - 8);
        FUN_141b41e60(loopValue9_1);
        loopValue9_2 = (loopValue9_2 - 1);
        if (static_cast<int32_t>(loopValue9_2) >= 0) {
            continue;
        } else {
            loopValue9_1 = arg1 + 0x5b0;
            loopValue9_2 = 0x3f;
            uint64_t loopValue17_1 = loopValue9_1;
            uint32_t loopValue17_2 = loopValue9_2;
            for (;;) {
                loopValue17_1 = (loopValue17_1 - 8);
                FUN_141b41e60(loopValue17_1);
                loopValue17_2 = (loopValue17_2 - 1);
                if (static_cast<int32_t>(loopValue17_2) >= 0) {
                    continue;
                } else {
                    DAT_1458e0ad8 = 0;
                    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
                    return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
                }
            }
        }
    }
}
}   // namespace f4m_141d8ba60

// @f4 0x141d8bae0
namespace f4m_141d8bae0 {
void FUN_141d8ba60(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCollisionFilter; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCollisionFilter(void* object, uint32_t flags) {
    FUN_141d8ba60(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 1968 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d8bae0

// @f4 0x141d8bbc0
namespace f4m_141d8bbc0 {
// Does nothing (an empty override or callback).
void FUN_141d8bbc0()
{
}
}   // namespace f4m_141d8bbc0
