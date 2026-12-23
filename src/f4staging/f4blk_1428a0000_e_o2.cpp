// src/f4staging/f4blk_1428a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428ae5f0
namespace f4m_1428ae5f0 {
extern "C" const __m128 DAT_146733700;

namespace Umbra {

class PortalInfo;

class Query {
public:
    enum ErrorCode { ERROR_OK = 0, ERROR_OUT_OF_MEMORY = 2, ERROR_NO_TOME = 6 };
};

class QueryExt : public Query {
public:
    ErrorCode getPortalInfo(PortalInfo& info, int portal);
};

template<class Impl, class Storage>
Impl* implementation(Storage* storage)
{
    if (!storage)
        return 0;
    const uintptr_t mask = __alignof(Impl) - 1;
    return reinterpret_cast<Impl*>((reinterpret_cast<uintptr_t>(storage) + mask) & ~mask);
}

class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    template<class T>
    const T* getPtr() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<uintptr_t>(base) + offset);
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class StackAlloc {
public:
    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

class TagManager {
public:
    int acquire() { return nextTag++; }

    int firstTag;
    int nextTag;
};

class Vector3 {
public:
    Vector3() {}
    Vector3(const Vector3& p) : x(p.x), y(p.y), z(p.z) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    float& operator[](int axis) { return (&x)[axis]; }
    const float& operator[](int axis) const { return (&x)[axis]; }
    Vector3 operator+(const Vector3& other) const
    {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }
    Vector3 operator*(float scale) const
    {
        return Vector3(x * scale, y * scale, z * scale);
    }
    float x, y, z;
};

class AABB {
public:
    Vector3 getCenter() const { return (mn + mx) * 0.5f; }
    void set(Vector3 lower, Vector3 upper)
    {
        mn.x = lower.x;
        mn.y = lower.y;
        mn.z = lower.z;
        mx.x = upper.x;
        mx.y = upper.y;
        mx.z = upper.z;
    }
    float interpolate(int axis, float t) const
    {
        return (1.0f - t) * mn[axis] + t * mx[axis];
    }

    Vector3 mn;
    Vector3 mx;
};

struct __declspec(align(16)) Vector4 {
    Vector4() : x(0), y(0), z(0), w(0) {}
    float x, y, z, w;
};

class Portal {
public:
    enum { UserPortal = 1 };
    int getTarget() const { return link & 0x3ffffff; }
    unsigned int getFlags() const { return link >> 27; }
    int getAxis() const { return (getFace() & 6) >> 1; }
    int getFace() const { return int(link >> 29); }
    int getGateCount() const { return first & 0xfff; }
    int getGateOffset() const { return first >> 12; }
    int getVertexCount() const { return second & 0xfff; }
    unsigned int getVertexOffset() const { return second >> 12; }

    __forceinline void getBounds(AABB& box, const AABB& parent, float expansion) const
    {
        int axis = getAxis();
        __m128 depth = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(plane & 0xffff)), DAT_146733700);
        __m128i packed = _mm_set_epi32(second & 0xffff, second >> 16, first & 0xffff, first >> 16);
        __m128 rect = _mm_mul_ps(_mm_cvtepi32_ps(packed), DAT_146733700);
        Vector4 coordinates;
        _mm_store_ps(&coordinates.x, rect);
        float t;
        _mm_store_ss(&t, depth);
        box.mn[axis] = box.mx[axis] = parent.interpolate(axis, t);
        axis = (axis + 1) % 3;
        box.mn[axis] = parent.interpolate(axis, coordinates.x) - expansion;
        box.mx[axis] = parent.interpolate(axis, coordinates.y) + expansion;
        axis = (axis + 1) % 3;
        box.mn[axis] = parent.interpolate(axis, coordinates.z) - expansion;
        box.mx[axis] = parent.interpolate(axis, coordinates.w) + expansion;
    }

    unsigned int link;
    unsigned int plane;
    unsigned int first;
    unsigned int second;
};

struct Range {
    int start;
    int count;
};

struct ClusterData {
    Range getPortals() const { Range r = { portalStart, portalCount }; return r; }
    int portalStart;
    int portalCount;
    unsigned int unk08, unk0c, unk10;
};

}

class Block1428a4310 {
public:
    unsigned int GetEnd() const;

    unsigned int unk00, unk04, unk08, unk0c, unk10;
    Umbra::AABB bounds;
    unsigned int unk2c, unk30, unk34, unk38, unk3c, unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c, unk60, unk64, unk68, unk6c;
    Umbra::Offset vertices;
    unsigned int vertexCount;
    Umbra::Offset gateIndices;
    int clusterCount;
    Umbra::Offset clusterOffset;
    Umbra::Offset portalOffset;
    unsigned int unk88, unk8c, unk90, unk94, unk98, unk9c, unka0, unka4, unka8, unkac;
    int portalCountIndex;
    int hasPortalCounts;
    Umbra::Offset portalCountOffset;
};

// @f4-second-body 0x1428a4310
unsigned int Block1428a4310::GetEnd() const
{
    if (hasPortalCounts != 0)
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<uintptr_t>(this) + portalCountOffset)[portalCountIndex];
    const Umbra::ClusterData* clusters = reinterpret_cast<const Umbra::ClusterData*>(reinterpret_cast<uintptr_t>(this) + clusterOffset);
    Umbra::ClusterData last = clusters[clusterCount - 1];
    Umbra::Range r = last.getPortals();
    return r.start + r.count;
}

namespace Umbra {

class ImpTome : public Block1428a4310 {
public:
    template<class T>
    const T* data(unsigned int offset) const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<uintptr_t>(this) + offset);
    }

    int getPortalCount() const { return GetEnd(); }
    const Portal* getPortals() const { return data<Portal>(portalOffset); }
    const int* getGateIndices() const { return data<int>(gateIndices); }
    const Vector3* getVertices() const { uintptr_t ofs = vertices.offset; return reinterpret_cast<const Vector3*>(ofs + reinterpret_cast<uintptr_t>(this)); }

};

class ExternalTome {
public:
    unsigned int unk00, unk04, unk08, unk0c;
    Offset gateMap;
    Offset clusterOffset;
    Offset portalOffset;
};

class MappedTome {
public:
    MappedTome() : index(-1), external(0), tome(0), collectionBase(0) {}

    int toLocalPortal(int portal) const
    {
        if (external)
            portal -= portalStart;
        return portal;
    }

    int toGlobalGate(int gate) const
    {
        if (!external)
            return gate;
        uintptr_t base = reinterpret_cast<uintptr_t>(collectionBase);
        const int* map = reinterpret_cast<const int*>(base + external->gateMap);
        return map[gate];
    }

    static DataArray getExternalPortals(const void* collectionBase, const ExternalTome* external,
                                        const ImpTome* tome, const int& portalCount)
    {
        if (!external)
            return DataArray();
        DataArray portals(collectionBase, external->portalOffset, sizeof(Portal), 0);
        portals.count = portalCount - tome->getPortalCount();
        return portals;
    }

    int index;
    const ExternalTome* external;
    const ImpTome* tome;
    const void* collectionBase;
    int clusterStart;
    int portalStart;
    int portalCount;
};

struct ImpTomeCollection {
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c;
    bool hasExternalData;
};

struct QueryState {
    int findTomeByClusterPortal(int portal);
    void mapTome(MappedTome& mapped, int index);

    const ImpTome* root;
    const ImpTomeCollection* collection;
    const void *unk10, *unk18, *unk20, *unk28, *unk30, *unk38, *unk40, *unk48, *unk50, *unk58, *unk60, *unk68, *unk70, *unk78, *unk80, *unk88, *unk90, *unk98, *unka0, *unka8;
    MappedTome mapped;
};

class QueryContext {
public:
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();

    QueryState* state;
    StackAlloc allocator;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    int unk4c;
    TagManager tags;
    void* tagStorage;
    void* debugRenderer;
    void* debugData;
};

static_assert(sizeof(QueryContext) == 0x70, "query context size");

class ImpPortalInfo {
public:
    enum { MaxGates = 16 };
    const ImpTome* tome;
    int target;
    int gateCount;
    AABB bounds;
    Vector3 center;
    AABB gateBounds;
    int vertexCount;
    int vertexOffset;
    int gates[MaxGates];
    bool user;
};

// src: inferred from Umbra::QueryExt::getMemoryRequirement (0x1428ae240), Umbra::PortalInfo::getAABB (0x1428ad130), and Umbra::QueryState::findTomeByClusterPortal
Query::ErrorCode QueryExt::getPortalInfo(PortalInfo& info, int portal)
{
    QueryContext context(implementation<QueryState>(this), 0);
    if (!context.state->root)
        return ERROR_NO_TOME;

    ImpPortalInfo* output = implementation<ImpPortalInfo>(&info);
    MappedTome mapped;
    if (context.state->collection && context.state->collection->hasExternalData) {
        int tomeIndex = context.state->findTomeByClusterPortal(portal);
        context.state->mapTome(mapped, tomeIndex);
        portal = mapped.toLocalPortal(portal);
    } else {
        mapped = context.state->mapped;
    }

    QueryState& state = *context.state;
    const ImpTome* tome = mapped.tome;
    int count = tome->getPortalCount();
    Portal link;
    if (portal < count) {
        const Portal* const entries = tome->getPortals();
        link = entries[portal];
    } else {
        const DataArray& external = MappedTome::getExternalPortals(
            mapped.collectionBase, mapped.external, tome, mapped.portalCount);
        const Portal* entries = external.getPtr<Portal>();
        link = entries[portal - count];
    }

    output->target = link.getTarget();
    output->tome = state.mapped.tome;
    const unsigned int userFlags = link.getFlags();
    output->gateCount = 0;
    if (userFlags & Portal::UserPortal) {
        output->user = true;
        for (int i = 0; i < link.getGateCount(); ++i) {
            if (i < ImpPortalInfo::MaxGates) {
                int start = link.getGateOffset();
                int* gate = output->gates + output->gateCount;
                const int* values = mapped.tome->getGateIndices();
                *gate = values[start + i];
                output->gates[output->gateCount] = mapped.toGlobalGate(output->gates[output->gateCount]);
                ++output->gateCount;
            } else {
                context.error = ERROR_OUT_OF_MEMORY;
            }
        }

        output->vertexCount = link.getVertexCount() - 3;
        int first = link.getVertexOffset();
        output->vertexOffset = first + 3;
        const Vector3* vertices = output->tome->getVertices();
        const Vector3& c = vertices[static_cast<unsigned int>(first)];
        output->center.x = c.x; output->center.y = c.y; output->center.z = c.z;
        Vector3 lower = vertices[(((first + 1) >= 0) ? (first + 1) : (first + 1))];
        Vector3 upper;
        upper = vertices[(((first + 2) >= 0) ? (first + 2) : (first + 2))];
        output->gateBounds.set(lower, upper);
    } else {
        output->user = false;
        output->vertexCount = 0;
        link.getBounds(output->bounds, tome->bounds, 0.0f);
        output->center = output->bounds.getCenter();
    }
    return context.error;
}
}
}   // namespace f4m_1428ae5f0

// @f4 0x1428aeb00
namespace f4m_1428aeb00 {
namespace Umbra {

// GateStateVector: one bit per gate, open or closed.
class GateStateVector {
public:
    void* getPtr() const;  // src: modding community (Buffout 4 PDB)

private:
    void* bits;
};

// The gate state bits.
void* GateStateVector::getPtr() const
{
    return bits;
}

}  // namespace Umbra
}   // namespace f4m_1428aeb00

// @f4 0x1428aeb10
namespace f4m_1428aeb10 {
// Reads the 8-byte value at the pointer rounded up to 8 bytes.
void* FUN_1428aeb10(char* pointer)
{
    void** slot = !pointer ? 0 : reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    return *slot;
}
}   // namespace f4m_1428aeb10

// @f4 0x1428aeb30
namespace f4m_1428aeb30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1428aeb30(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1428aeb30

// @f4 0x1428aeb40
namespace f4m_1428aeb40 {
void FUN_1428af2b0(char* a, char* b, char* c);

// Runs FUN_1428af2b0 on the 2-aligned second buffer and the 16-aligned first buffer (+0xf0).
int FUN_1428aeb40(char* first, char* second)
{
    char* a;
    if (!second) {
        a = 0;
    } else {
        a = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 1) & ~static_cast<uintptr_t>(1));
    }
    char* b = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    FUN_1428af2b0(a, b + 0xf0, b);
    return 0;
}
}   // namespace f4m_1428aeb40

// @f4 0x1428aec60
namespace f4m_1428aec60 {
struct Record_1428aec60 { unsigned __int64 field00; int first; int second; };
unsigned __int64 FUN_1428aec60(Record_1428aec60* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace f4m_1428aec60

// @f4 0x1428aec80
namespace f4m_1428aec80 {
struct Record_1428aec80 { unsigned __int64 field00; int first; int second; };
unsigned __int64 FUN_1428aec80(Record_1428aec80* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace f4m_1428aec80

// @f4 0x1428aeca0
namespace f4m_1428aeca0 {
struct Record_1428aeca0 { unsigned __int64 field00; int first; int second; };
unsigned __int64 FUN_1428aeca0(Record_1428aeca0* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace f4m_1428aeca0

// @f4 0x1428aecc0
namespace f4m_1428aecc0 {
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t FUN_1428aecc0(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)(((uint8_t*)q) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}
}   // namespace f4m_1428aecc0

// @f4 0x1428aed00
namespace f4m_1428aed00 {
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t FUN_1428aed00(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)((((uint8_t*)q)) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}
}   // namespace f4m_1428aed00

// @f4 0x1428aed40
namespace f4m_1428aed40 {
extern "C" uintptr_t FUN_1428aed40(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}
}   // namespace f4m_1428aed40

// @f4 0x1428aed60
namespace f4m_1428aed60 {
struct Bits_1428aed60 {
    const uint32_t* words;
};

// True when bit index is set.
bool FUN_1428aed60(const Bits_1428aed60* bits, int32_t index)
{
    return (bits->words[index >> 5] & (1 << (index & 0x1F))) != 0;
}
}   // namespace f4m_1428aed60

// @f4 0x1428aed80
namespace f4m_1428aed80 {
struct UnkObject {
    void* unk00;
};

void* FUN_1428aed80(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428aed80

// @f4 0x1428aed90
namespace f4m_1428aed90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
};

void* FUN_1428aed90(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1428aed90

// @f4 0x1428aeda0
namespace f4m_1428aeda0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt0By3FFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[0]) & 0x3ffffff;
}
}   // namespace f4m_1428aeda0

// @f4 0x1428aedb0
namespace f4m_1428aedb0 {
// Reads the count held at +8 of the 8-byte-aligned header found at or after a_memory (null stays null).
struct AlignedHeader
{
	void* unk00;
	uint32_t count;
};

uint32_t FUN_1428aedb0(void* a_memory)
{
	AlignedHeader* header = !a_memory ? 0 : reinterpret_cast<AlignedHeader*>((reinterpret_cast<uintptr_t>(a_memory) + 7) & ~static_cast<uintptr_t>(7));
	return header->count;
}
}   // namespace f4m_1428aedb0

// @f4 0x1428aedd0
namespace f4m_1428aedd0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt0By3FFFFFF_1428aedd0(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[0]) & 0x3ffffff;
}
}   // namespace f4m_1428aedd0

// @f4 0x1428aede0
namespace f4m_1428aede0 {
struct Obj {
    char m_pad_0x0[0x580];
    int m_value;
};

int FUN_1428aede0(Obj* self) { return self->m_value; }
}   // namespace f4m_1428aede0

// @f4 0x1428aedf0
namespace f4m_1428aedf0 {
// Returns the pointer stored at offset 0x10 of the object.
uint64_t FUN_1428aedf0(uint64_t* self)
{
    return self[2];
}
}   // namespace f4m_1428aedf0

// @f4 0x1428aee00
namespace f4m_1428aee00 {
// Object whose first pointer-sized field is handed back.
struct Unk1428aee00Inner {
    void* unk00;
};

// Holder whose first field points at the inner object.
struct Unk1428aee00Holder {
    Unk1428aee00Inner* unk00;
};

// Returns the first pointer-sized field of the held object.
void* FUN_1428aee00(Unk1428aee00Holder* holder) {
    return holder->unk00->unk00;
}
}   // namespace f4m_1428aee00

// @f4 0x1428aee10
namespace f4m_1428aee10 {
void* FUN_1428aee10(void* self) {
    return self;
}
}   // namespace f4m_1428aee10

// @f4 0x1428aee20
namespace f4m_1428aee20 {
void* FUN_1428aee20(void* self) {
    return self;
}
}   // namespace f4m_1428aee20

// @f4 0x1428aee30
namespace f4m_1428aee30 {
struct Row {
    int32_t x;
    int32_t y;
    int32_t z;
};

struct Block {
    char pad00[0x70];
    uint32_t rowsOffset;
};

struct IndexBox {
    volatile int32_t value;
};

struct Node {
    Block* volatile block;
    char pad08[0x48];
    IndexBox box;
};

void FUN_1428aee30(Node* node, int extra, Row* first, Row* second, Row* third)
{
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    Block* block = q->block;
    IndexBox& boxRef = q->box;
    int firstIndex = boxRef.value;
    Row* rows = (Row*)((char*)block + block->rowsOffset);
    *first = rows[firstIndex];
    int secondIndex = q->box.value + 1 + extra;
    extra += 2;
    *second = rows[secondIndex];
    int thirdIndex = q->box.value + extra;
    *third = rows[thirdIndex];
}
}   // namespace f4m_1428aee30

// @f4 0x1428aeed0
namespace f4m_1428aeed0 {
// A 16-byte record copied into the caller's array.  src: reasoned name
struct CopyRecord {
    uint32_t first;   // +0x00
    uint32_t second;  // +0x04
    uint32_t third;   // +0x08
    uint32_t fourth;  // +0x0C
};

// The inline record block the copy reads from.  src: reasoned name
struct RecordBlock {
    char pad00[0x40];
    CopyRecord records[1];  // +0x40
    char pad14C[0xFC];
    int count;              // +0x14C
};

// Copies the inline record array out of the source block and reports the count.
// src: reasoned name
void FUN_1428aeed0(void* block, CopyRecord* out, int* countOut)
{
    uint8_t* base;
    if (block == NULL)
        base = NULL;
    else
        base = reinterpret_cast<uint8_t*>(
            (reinterpret_cast<uintptr_t>(block) + 3) & ~static_cast<uintptr_t>(3));

    RecordBlock* parsed = reinterpret_cast<RecordBlock*>(base);
    *countOut = parsed->count;

    for (int index = 0; index < *countOut; ++index)
        out[index] = parsed->records[index];
}
}   // namespace f4m_1428aeed0

// @f4 0x1428aef30
namespace f4m_1428aef30 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt8ByFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[2]) & 0xfff;
}
}   // namespace f4m_1428aef30

// @f4 0x1428aef40
namespace f4m_1428aef40 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightDwordAt8ByC(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[2]) >> 0xc;
}
}   // namespace f4m_1428aef40

// @f4 0x1428aef50
namespace f4m_1428aef50 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAtCByFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[3]) & 0xfff;
}
}   // namespace f4m_1428aef50

// @f4 0x1428aef60
namespace f4m_1428aef60 {
struct Object_1428aef60 {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* FUN_1428aef60(Object_1428aef60* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace f4m_1428aef60

// @f4 0x1428aef80
namespace f4m_1428aef80 {
struct Object_1428aef80 {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* FUN_1428aef80(Object_1428aef80* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace f4m_1428aef80

// @f4 0x1428aefa0
namespace f4m_1428aefa0 {
int FUN_1428aefa0(void* self) { return 128; }
}   // namespace f4m_1428aefa0

// @f4 0x1428aefb0
namespace f4m_1428aefb0 {
int FUN_1428aefb0(void* self) { return 64; }
}   // namespace f4m_1428aefb0

// @f4 0x1428aefc0
namespace f4m_1428aefc0 {
int FUN_1428aefc0(void* self) { return 128; }
}   // namespace f4m_1428aefc0

// @f4 0x1428aefd0
namespace f4m_1428aefd0 {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class ImpCameraTransform
{
 public:
    const Matrix4x4& getWorldToCamera() const
    {
        return m_worldToCamera;
    }

 private:
    unsigned char m_header[0x154];
    Matrix4x4 m_worldToCamera;
};

class CameraTransform
{
 public:
    void getWorldToCamera(Matrix4x4& out) const;

 private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428aefd0 (Umbra::CameraTransform::getWorldToCamera)
void CameraTransform::getWorldToCamera(Matrix4x4& out) const
{
    const ImpCameraTransform* imp = !this ? 0 : (const ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    out = imp->getWorldToCamera();
}
}
}   // namespace f4m_1428aefd0
