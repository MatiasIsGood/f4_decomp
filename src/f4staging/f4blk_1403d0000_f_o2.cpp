// src/f4staging/f4blk_1403d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1403df000
namespace f4m_1403df000 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* FUN_1403df000(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_1403df000

// @f4 0x1403df030
namespace f4m_1403df030 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* FUN_1403df030(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_1403df030

// @f4 0x1403df060
namespace f4m_1403df060 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1403df060

// @f4 0x1403df0a0
namespace f4m_1403df0a0 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundaryC00(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0xc00) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1403df0a0

// @f4 0x1403df0e0
namespace f4m_1403df0e0 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200_1403df0e0(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1403df0e0

// @f4 0x1403df120
namespace f4m_1403df120 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_1403df120() const;
};

Position PagedBuffer::FUN_1403df120() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1403df120

// @f4 0x1403df160
namespace f4m_1403df160 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_1403df160() const;
};

Position PagedBuffer::FUN_1403df160() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1403df160

// @f4 0x1403df1a0
namespace f4m_1403df1a0 {
struct Result_1403df1a0
{
    char* ptr;
    uint64_t extra;
};

struct Source_1403df1a0
{
    char pad00[0x18];
    char* base;                 // 0x18
    char pad20[0x28 - 0x20];
    char* fallback;             // 0x28

    Result_1403df1a0* FUN_1403df1a0(Result_1403df1a0* out);
};

Result_1403df1a0* Source_1403df1a0::FUN_1403df1a0(Result_1403df1a0* out)
{
    char* result = fallback;
    if (base)
    {
        char** slot = (char**)(base + 0x100);
        if (result >= (char*)slot)
        {
            if (*slot)
                result = *slot;
        }
    }
    out->ptr = result;
    out->extra = 0;
    return out;
}
}   // namespace f4m_1403df1a0

// @f4 0x1403df1e0
namespace f4m_1403df1e0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_1403df1e0() const;
};

Position PagedBuffer::FUN_1403df1e0() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1403df1e0

// @f4 0x1403df220
namespace f4m_1403df220 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200_1403df220(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1403df220

// @f4 0x1403df260
namespace f4m_1403df260 {
struct Self1403df260 {
    unsigned int value;
};

// src: reasoned — low two bits of the field at offset 0
unsigned int FUN_1403df260(Self1403df260* self)
{
    return self->value & 3;
}
}   // namespace f4m_1403df260

// @f4 0x1403df270
namespace f4m_1403df270 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403df270 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1403df270(Owner_1403df270* p) { return p->value; }
}   // namespace f4m_1403df270

// @f4 0x1403df280
namespace f4m_1403df280 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt0ByFFFFFFFFFFFFFFFC(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffc;
}
}   // namespace f4m_1403df280

// @f4 0x1403df290
namespace f4m_1403df290 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403df290 {
    uint8_t unknown0[76];
    int value;
};

// Reads the value through argument 1.
int FUN_1403df290(Owner_1403df290* p) { return p->value; }
}   // namespace f4m_1403df290

// @f4 0x1403df2a0
namespace f4m_1403df2a0 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1403df2a0(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1403df2a0

// @f4 0x1403df2e0
namespace f4m_1403df2e0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?queryPoint@hknpShapeQueryInterface@@SAXPEAUhknpCollisionQueryContext@@AEBUhknpPointQuery@@AEBVhknpShape@@AEBVhkTransformf@@PEAVhknpCollisionQueryCollector@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/TESForms/World/TESObjectCELL.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBlockStream;
template<class T0> class hkRelArray;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkRefCountedProperties;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeQueryInterface;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverInfo;
class hknpTriangleShape;
class hknpShapeQueryInterface
{
public:
	static void queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector);
};
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<class T0> class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
struct hknpShapeType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
	virtual hknpShapeSignals * getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;
	virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;
	virtual hknpShapeKeyMask * createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;
	virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
	virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;
	virtual void checkConsistency() const;
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpPointQuery : public hknpCollisionQuery
{
	hkVector4f m_point;
	hkPadSpu<float> m_maxDistance;
};
struct hknpMaterialIdBaseDiscriminant
{
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
extern const hkVector4f DAT_142c5b760;
struct hknpShapeQueryInfo
{
    __m128i m_a;
    unsigned __int64 m_b;
    int m_c;
    int m_d;
    const hkTransformf* m_shapeToWorld;
    unsigned __int64 m_e;
    float m_f;
    int m_g;
    int m_h;
    int m_pad;
    hkVector4f m_i;
    hkVector4f m_j;
    hknpShapeQueryInfo()
    {
        m_a = _mm_setzero_si128();
        m_d = 0;
        m_b = 0;
        m_i = DAT_142c5b760;
        m_j.setZero();
        m_f = 0.0f;
        m_e = 0;
        m_g = 0;
        m_h = 0;
    }
};
struct hkTimerEntry
{
    const char* m_label;
    unsigned int m_ticks;
};
struct hkMonitorStreamHolder
{
    unsigned __int64 m_start;
    hkTimerEntry* m_cursor;
    unsigned __int64 m_pad;
    hkTimerEntry* m_end;
};
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
    if (stream->m_cursor < stream->m_end)
    {
        hkTimerEntry* entry = stream->m_cursor;
        entry->m_label = label;
        entry->m_ticks = (unsigned int)__rdtsc();
        stream->m_cursor = entry + 1;
    }
}
void hknpShapeQueryInterface::queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector)
{
    hkMonitorStreamHolder* stream = (hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
    hkTimerRecord(stream, "TtQueryPoint");
    hknpQueryFilterData targetShapeFilterData;
    targetShapeFilterData.m_materialId = hknpMaterialId::invalid();
    targetShapeFilterData.m_collisionFilterInfo = 0;
    targetShapeFilterData.m_userData = 0;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo.m_c = -1;
    targetShapeInfo.m_shapeToWorld = &targetShapeTransform;
    targetShape.queryPointImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    hkTimerRecord(stream, DAT_142c630d0);
}
}   // namespace f4m_1403df2e0

// @f4 0x1403df4a0
namespace f4m_1403df4a0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403df4a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403df4a0

// @f4 0x1403df4f0
namespace f4m_1403df4f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1403df4f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403df4f0

// @f4 0x1403df540
namespace f4m_1403df540 {
struct Cls_1403df540 {
    uint8_t unk00[0x70];
    void** items;
    uint8_t unk78[0x8];
    uint32_t count;
};

extern "C" uint8_t FUN_1403df540(Cls_1403df540* self)
{
    uint32_t n = self->count;
    uint8_t result = 0;
    uint32_t i = 0;
    uint32_t one = 1;
    do {
        if (i >= n) {
            break;
        }
        void* item = self->items[i];
        if (item != nullptr) {
            uint32_t flags = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(item) + 0x10);
            uint8_t bit = static_cast<uint8_t>(flags >> 5);
            if ((static_cast<uint8_t>(one) & bit) == 0) {
                result = static_cast<uint8_t>(one);
            }
        }
        ++i;
    } while (result == 0);
    return result;
}
}   // namespace f4m_1403df540

// @f4 0x1403df5a0
namespace f4m_1403df5a0 {
class TESObjectREFR;

struct HandleRefObject_1403df5a0
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObject
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

class TESObjectREFR
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[0x20 - 0x14];
    HandleRefObject_1403df5a0 handleRef;   // 0x20
    char pad30[0xe0 - 0x30];
    TESObject* pBaseObject;         // 0xe0

    bool IsDeleted() const { return (flags >> 5) & 1; }
    void IncRef() { _InterlockedIncrement(&handleRef.refCount); }
    void DecRef() { handleRef.DecRef(); }
};

void FUN_1403c4720(void* cell) throw();
void FUN_1403c47c0(void* cell) throw();

class TESObjectCELL
{
public:
    char pad00[0x70];
    TESObjectREFR** items;              // 0x70
    char pad78[0x80 - 0x78];
    int count;                          // 0x80

    void CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts);
};

// src: PC_PDB_2019 0x1403df5a0
void TESObjectCELL::CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts)
{
    FUN_1403c4720(this);
    aiOutAll = 0;
    memset(apOutCounts, 0, 0x27c);
    for (int i = count - 1; i >= 0; --i)
    {
        TESObjectREFR* ref = items[i];
        if (ref)
        {
            ref->IncRef();
            if (!ref->IsDeleted() || abCountDeleted)
            {
                ++aiOutAll;
                ++apOutCounts[ref->pBaseObject->formType];
            }
            ref->DecRef();
        }
    }
    FUN_1403c47c0(this);
}
}   // namespace f4m_1403df5a0
