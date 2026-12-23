// src/f4staging/f4blk_1424f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424fa040
namespace f4m_1424fa040 {
extern uint32_t DAT_1438a5628;
extern uint32_t DAT_1438a562c;
extern uint32_t DAT_1438a5630;
extern uint32_t DAT_1438a5638;
extern uint32_t DAT_1438a563c;
extern uint32_t DAT_1438a5640;

struct PackedRange {
    uint32_t unk00;
    uint32_t packed;
};

void FUN_1424fa040(PackedRange* self, float minValue, float maxValue)
{
    int64_t highRaw = (int64_t)maxValue;
    uint32_t mask = (1u << DAT_1438a5630) - 1;
    int64_t lowRaw = (int64_t)minValue;
    uint32_t highPacked = (uint32_t)(highRaw + mask) >> DAT_1438a5640;
    uint32_t lowPacked = (uint32_t)(lowRaw + mask) >> DAT_1438a5630;
    uint32_t merged = (self->packed & ~DAT_1438a5628) | (lowPacked << DAT_1438a562c);
    self->packed = merged;
    self->packed = (merged & ~DAT_1438a5638) | (highPacked << DAT_1438a563c);
}
}   // namespace f4m_1424fa040

// @f4 0x1424fa0c0
namespace f4m_1424fa0c0 {
// Layout of the packed fields in BSNavmeshCoverEdge::uiData: a mask and a shift per field.
struct BSNavmeshCoverEdgeField {
    unsigned int uiMask;
    unsigned int uiShift;
};

extern BSNavmeshCoverEdgeField DAT_1438a5648[];  // cover edge data fields

// src: PC_PDB_2019 (class and member names, layout)
class BSNavmeshCoverEdge {
public:
    enum Field { FIELD_EXTEND_LEFT = 0, FIELD_EXTEND_RIGHT = 2 };

    void SetExtendEdge(bool abExtendLeft, bool abExtendRight);

    void SetField(Field aeField, unsigned int auiValue)
    {
        const BSNavmeshCoverEdgeField& field = DAT_1438a5648[aeField];
        uiData = (uiData & ~field.uiMask) | (auiValue << field.uiShift);
    }

    unsigned short usVertexArray[2];  // 00
    unsigned int uiData;              // 04
};

// src: PC_PDB_2019 0x1424fa0c0
void BSNavmeshCoverEdge::SetExtendEdge(bool abExtendLeft, bool abExtendRight)
{
    SetField(FIELD_EXTEND_LEFT, abExtendLeft);
    SetField(FIELD_EXTEND_RIGHT, abExtendRight);
}
}   // namespace f4m_1424fa0c0

// @f4 0x1424fa110
namespace f4m_1424fa110 {
// The bit-field description: which bits the caller owns and where the value goes.
struct DataMask {
    uint32_t clearMask;
    uint32_t position;
};

// A record whose data word is updated inside a bit field.
struct MaskedData {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t value;
};

// Clear the caller's bits of the data word and store the shifted value there.
void FUN_1424fa110(MaskedData* self, uint32_t data, const DataMask* mask)
{
    self->value = (self->value & ~mask->clearMask) | (data << mask->position);
}
}   // namespace f4m_1424fa110

// @f4 0x1424fa130
namespace f4m_1424fa130 {
// src: PC_PDB_2019 0x1424fa130 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and layout names of the stand-in types)

// src: PDB 1.10.155 (the member at its offset, the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted();
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (static members, the size, 0x1)
class BSNavmeshCoverEdgeBase
{
public:
    struct BitMask
    {
        BitMask(unsigned int, unsigned int, unsigned int);

        unsigned int uiMask;
        unsigned int uiPosition;
        unsigned int uiGranularity;
        unsigned int uiShift;
    };

    static const BitMask HEIGHT_MASK;
    static const BitMask CONTINUOUS_MASK[2];
    static const BitMask CONNECTED_MASK[2];
    static const BitMask CONNECTED_START_MASK;
    static const BitMask LOS_MASK[2];
    static const BitMask EXTEND_EDGE_MASK[2];
    static const unsigned char HEIGHT_MIN;
    static const unsigned char HEIGHT_MAX;
    static const unsigned int HEIGHT_GRANULARITY;
    static const float HEIGHT_GRANULARITY_INVERSE;
    static const float MIN_WIDTH;
    static const unsigned int CONNECTED_LEDGE_COVER_HEIGHT;
    static const unsigned char CONNECTED_HEIGHT_MAX;
    static const unsigned char LEDGE_COVER_HEIGHT;
    static const float VERTEX_POSITION_MULT;
};

// .data globals with no name in the shared map, read through their addresses: BSNavmeshCoverEdgeBase::CONNECTED_MASK
// and BSNavmeshCoverEdgeBase::CONNECTED_START_MASK (src: PDB 1.10.155)
extern const BSNavmeshCoverEdgeBase::BitMask DAT_1438a55f8[2];
extern const BSNavmeshCoverEdgeBase::BitMask DAT_1438a5618;

// src: PDB 1.10.155 (base, the constructors with their parameter names, members at their offsets, the size, 0x8,
// the data accessors with their parameter names)
class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase
{
public:
    BSNavmeshCoverEdge(unsigned short ausLeftVertex, unsigned short ausRightVertex);
    BSNavmeshCoverEdge();

    bool QConnected(unsigned int auiDirection) const { return QDataShifted(DAT_1438a55f8[auiDirection]) != 0; }
    unsigned int QConnectedStart() const { return QData(DAT_1438a5618); }

protected:
    unsigned int QData(const BitMask& arBitMask) const { return uiData & arBitMask.uiMask; }
    unsigned int QDataShifted(const BitMask& arBitMask) const { return (uiData & arBitMask.uiMask) >> arBitMask.uiShift; }

public:
    unsigned short usVertexArray[2];
    unsigned int uiData;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, parameter names, the size, 0x208;
// the members are one gap named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned short QCoverEdgeCount() const;
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausCoverEdgeIndex) const;

    unsigned char unknown010[0x1f8];
};

namespace BSNavmeshCoverUtilities
{

// src: PC_PDB_2019 0x1424fa130
unsigned short FindConnectedCoverEdge(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned int auiDirection)
{
    unsigned short usRetIndex = 0xffff;
    const BSNavmeshCoverEdge& rCoverEdge = apNavmesh->QCoverEdge(ausCoverEdgeIndex);  // Q14: the cover edge reference, kept for the bytes (the PDB lists no such local; QCoverEdge written out at each use the target DIFFERS)
    if (rCoverEdge.QConnected(auiDirection))
    {
        if (auiDirection == 0)
        {
            if (rCoverEdge.QConnectedStart() != 0)
            {
                unsigned short usCoverEdgeCount = apNavmesh->QCoverEdgeCount();  // Q14: the edge count read once, kept for the bytes (the PDB lists no such local; QCoverEdgeCount written out in the two places the target DIFFERS)
                usRetIndex = usCoverEdgeCount - 1;
                for (unsigned short usIndex = ausCoverEdgeIndex + 1; usIndex < usCoverEdgeCount; ++usIndex)
                {
                    if (apNavmesh->QCoverEdge(usIndex).QConnectedStart() != 0)
                    {
                        usRetIndex = usIndex - 1;
                        break;
                    }
                }
            }
            else
            {
                usRetIndex = ausCoverEdgeIndex - 1;
            }
        }
        else
        {
            unsigned short usIndex = ausCoverEdgeIndex + 1;
            if (usIndex < apNavmesh->QCoverEdgeCount() && apNavmesh->QCoverEdge(usIndex).QConnectedStart() == 0)
            {
                usRetIndex = usIndex;
            }
            else
            {
                usIndex = ausCoverEdgeIndex - 1;
                while (apNavmesh->QCoverEdge(usIndex).QConnectedStart() == 0)
                {
                    --usIndex;
                }
                usRetIndex = usIndex;
            }
        }
    }
    return usRetIndex;
}

}
}   // namespace f4m_1424fa130

// @f4 0x1424fa250
namespace f4m_1424fa250 {
class BSNavmeshCoverEdge
{
public:
    unsigned short Vertices[2];
    unsigned int uiData;
};

class BSNavmesh
{
public:
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const;
    unsigned short QCoverEdgeCount() const;
};

extern unsigned int DAT_1438a5608;
extern unsigned int DAT_1438a5614;
extern unsigned int DAT_1438a5618;

namespace BSNavmeshCoverUtilities
{
// src: PC_PDB_2019 0x1424fa250
bool FindConnectedEdges(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short& arusConnectedStartIndex, unsigned short& arusConnectedEndIndex)
{
    arusConnectedStartIndex = ausCoverEdgeIndex;
    arusConnectedEndIndex = ausCoverEdgeIndex;
    while (!(apNavmesh->QCoverEdge(arusConnectedStartIndex).uiData & DAT_1438a5618))
    {
        --arusConnectedStartIndex;
    }
    if ((apNavmesh->QCoverEdge(ausCoverEdgeIndex).uiData & DAT_1438a5608) >> DAT_1438a5614)
    {
        arusConnectedEndIndex = apNavmesh->QCoverEdgeCount() - 1;
        for (unsigned short i = ausCoverEdgeIndex + 1; i < apNavmesh->QCoverEdgeCount(); ++i)
        {
            if (apNavmesh->QCoverEdge(i).uiData & DAT_1438a5618)
            {
                arusConnectedEndIndex = i - 1;
                break;
            }
        }
    }
    return arusConnectedStartIndex != arusConnectedEndIndex;
}
}
}   // namespace f4m_1424fa250

// @f4 0x1424fa360
namespace f4m_1424fa360 {
// src: PC_PDB_2019 0x1424fa360

class BSNavmeshCoverEdge;

class BSNavmesh
{
public:
    BSNavmeshCoverEdge const& QCoverEdge(unsigned short) const;
};

class BSNavmeshCoverEdge
{
public:
    unsigned short Connections[2];
    union
    {
        unsigned int Flags;
        unsigned char Height;
    };
};

struct ConnectionMask
{
    unsigned int mask;
    unsigned char pad[8];
    unsigned int shift;
};

extern "C" unsigned int DAT_1438a55c8;
extern "C" ConnectionMask DAT_1438a55f8[];

inline unsigned char MaskLow(unsigned int auiHeight)
{
    return (unsigned char)(auiHeight & DAT_1438a55c8);
}

class BSNavmeshCoverUtilities
{
public:
    static unsigned char GetConnectionHeight(BSNavmesh const* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short ausConnectedCoverEdgeIndex, unsigned int auiDirection);
};

unsigned char BSNavmeshCoverUtilities::GetConnectionHeight(BSNavmesh const* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short ausConnectedCoverEdgeIndex, unsigned int auiDirection)
{
    BSNavmeshCoverEdge const& edge = apNavmesh->QCoverEdge(ausCoverEdgeIndex);
    BSNavmeshCoverEdge const& connected = apNavmesh->QCoverEdge(ausConnectedCoverEdgeIndex);

    // Compare the connection indices; the masked height is only needed on equality.
    if (edge.Connections[auiDirection] == connected.Connections[auiDirection == 0])
    {
        unsigned char altHeight = MaskLow(connected.Height);
        unsigned char dirHeight = MaskLow(edge.Height);
        return dirHeight < altHeight ? dirHeight : altHeight;
    }

    ConnectionMask const* table = DAT_1438a55f8;
    unsigned int flags = edge.Flags;
    unsigned int mask = table[auiDirection].mask;
    unsigned int shift = table[auiDirection].shift;
    return (unsigned char)((flags & mask) >> shift);
}
}   // namespace f4m_1424fa360

// @f4 0x1424fa400
namespace f4m_1424fa400 {
extern const unsigned DAT_1438a55c8;
struct CoverHeightField {
    unsigned mask, firstBit, resultBit, shift;
    unsigned Decode(unsigned flags) const { return (flags & mask) >> shift; }
};
extern const CoverHeightField DAT_1438a55f8[];
class BSNavmeshCoverEdge {
public:
    unsigned short vertex[2];
    unsigned flags;
    unsigned char Height() const { return static_cast<unsigned char>(flags & DAT_1438a55c8); }
    unsigned char HeightAt(unsigned dir) const {
        return static_cast<unsigned char>(DAT_1438a55f8[dir].Decode(flags));
    }
};
class BSNavmesh { public: const BSNavmeshCoverEdge& QCoverEdge(unsigned short) const; };
namespace BSNavmeshCoverUtilities {
unsigned short FindConnectedCoverEdge(const BSNavmesh*, unsigned short, unsigned);
inline unsigned char LowerHeight(unsigned char a, unsigned char b) { return a < b ? a : b; }
inline unsigned char UpperHeight(unsigned char a, unsigned char b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1424fa400
void GetConnectedCoverHeight(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeStartIndex,
    unsigned short ausCoverEdgeEndIndex, unsigned auiDirection, unsigned char& arucMinHeight, unsigned char& arucMaxHeight) {
    unsigned short current = ausCoverEdgeStartIndex;
    arucMinHeight = apNavmesh->QCoverEdge(current).Height();
    arucMaxHeight = arucMinHeight;
    while (current != ausCoverEdgeEndIndex) {
        unsigned short next = FindConnectedCoverEdge(apNavmesh, current, auiDirection);
        const BSNavmeshCoverEdge& edge = apNavmesh->QCoverEdge(current);
        const BSNavmeshCoverEdge& neighbor = apNavmesh->QCoverEdge(next);
        unsigned char height;
        if (edge.vertex[auiDirection] == neighbor.vertex[!auiDirection]) {
            height = LowerHeight(edge.Height(), neighbor.Height());
        } else {
            height = edge.HeightAt(auiDirection);
        }
        arucMinHeight = LowerHeight(arucMinHeight, height);
        arucMaxHeight = UpperHeight(arucMaxHeight, height);
        current = next;
    }
}
}
}   // namespace f4m_1424fa400

// @f4 0x1424fa540
namespace f4m_1424fa540 {
struct NavigationMesh;

struct NavigationEntry
{
    uint32_t index;
    uint32_t flags;
};

extern uint32_t DAT_1438a55d8;
extern uint32_t DAT_1438a55e8;
const NavigationEntry* FUN_1424aec50(const NavigationMesh* mesh, uint16_t index);

void FUN_1424fa540(const NavigationMesh* mesh, uint16_t index, uint16_t* first, uint16_t* last)
{
    *first = index;
    *last = index;

    while (FUN_1424aec50(mesh, *first)->flags & DAT_1438a55d8)
        --*first;
    while (FUN_1424aec50(mesh, *last)->flags & DAT_1438a55e8)
        ++*last;
}
}   // namespace f4m_1424fa540

// @f4 0x1424fa5f0
namespace f4m_1424fa5f0 {
struct Item_1424fa5f0 {
	uint32_t pad;
	uint32_t flags;     // 0x04
};

struct List_1424fa5f0 {
	Item_1424fa5f0* FUN_1424aec50(uint16_t index);
	uint16_t FUN_1424fa5f0(uint16_t index, int direction);
};

extern uint32_t DAT_1438a55e8;
extern uint32_t DAT_1438a55d8;

uint16_t List_1424fa5f0::FUN_1424fa5f0(uint16_t index, int direction)
{
	switch (direction) {
	case 0:
		if (FUN_1424aec50(index)->flags & DAT_1438a55d8) {
			do {
				index += 0xffff;
			} while (FUN_1424aec50(index)->flags & DAT_1438a55d8);
		}
		break;
	case 1:
		if (FUN_1424aec50(index)->flags & DAT_1438a55e8) {
			do {
				++index;
			} while (FUN_1424aec50(index)->flags & DAT_1438a55e8);
		}
		break;
	}
	return index;
}
}   // namespace f4m_1424fa5f0

// @f4 0x1424fa6b0
namespace f4m_1424fa6b0 {
extern uint32_t DAT_1438a55e8;
extern uint32_t DAT_1438a5608;
extern uint32_t DAT_1438a5614;
extern uint32_t DAT_1438a55d8;
extern uint32_t DAT_1438a55f8;
extern uint32_t DAT_1438a5604;

struct Node_1424fa6b0
{
    uint32_t pad00;
    uint32_t flags;                   // 0x04
};

class Owner_1424fa6b0
{
public:
    uint16_t FUN_1424fa6b0(uint16_t index, int direction);
    Node_1424fa6b0* FUN_1424aec50(uint16_t index);
};

uint16_t Owner_1424fa6b0::FUN_1424fa6b0(uint16_t index, int direction)
{
    switch (direction)
    {
    case 0:
    {
        if (FUN_1424aec50(index)->flags & DAT_1438a55d8)
        {
            do
            {
                if (!((FUN_1424aec50(index)->flags & DAT_1438a55f8) >> DAT_1438a5604))
                    break;
                index += 0xffff;
            } while (FUN_1424aec50(index)->flags & DAT_1438a55d8);
        }
        break;
    }
    case 1:
    {
        if (FUN_1424aec50(index)->flags & DAT_1438a55e8)
        {
            do
            {
                if (!((FUN_1424aec50(index)->flags & DAT_1438a5608) >> DAT_1438a5614))
                    break;
                ++index;
            } while (FUN_1424aec50(index)->flags & DAT_1438a55e8);
        }
        break;
    }
    }
    return index;
}
}   // namespace f4m_1424fa6b0

// @f4 0x1424fa7b0
namespace f4m_1424fa7b0 {
struct NavPoint { float x, y, z; };
struct EdgeRecord {
    uint16_t start;
    uint16_t end;
    uint32_t flags;
};
struct EdgeMesh;
const EdgeRecord& FUN_1424aec50(const EdgeMesh*, uint16_t);
bool FUN_1424c7fb0(const NavPoint&, const NavPoint&, const NavPoint&, const NavPoint&, float&, float&);
extern uint32_t DAT_1438a55d8, DAT_1438a55e8;
extern const float DAT_142c92198;  // Reciprocal of the largest 16-bit fraction.
extern NavPoint DAT_145c08da0;

struct EdgeMesh {
    char base[0x10];
    NavPoint* vertices;
    uint64_t allocatorState;
    uint32_t vertexCount;

    const NavPoint& Vertex(uint16_t index) const {
        return index < vertexCount ? vertices[index] : DAT_145c08da0;
    }
};

// src: reasoned from the linked edge flags and the normalized subdivision endpoints.
bool FindOverlappingEdgeRange(const EdgeMesh* mesh, uint16_t edge, const NavPoint& a,
                              const NavPoint& b, uint16_t& first, uint16_t& last) {
    uint16_t start = edge, end = edge;
    while (FUN_1424aec50(mesh, start).flags & DAT_1438a55d8)
        --start;
    while (FUN_1424aec50(mesh, end).flags & DAT_1438a55e8)
        ++end;

    const NavPoint& startPoint = mesh->Vertex(FUN_1424aec50(mesh, start).start);
    const NavPoint& endPoint = mesh->Vertex(FUN_1424aec50(mesh, end).end);
    float lower = 0.0f, upper = 1.0f;
    if (FUN_1424c7fb0(startPoint, endPoint, a, b, lower, upper)) {
        if (start == end) {
            first = last = edge;
            return true;
        }

        first = start;
        while (FUN_1424aec50(mesh, first).flags & DAT_1438a55e8) {
            if (FUN_1424aec50(mesh, first).end * DAT_142c92198 >= lower)
                break;
            ++first;
        }
        last = first;
        while (FUN_1424aec50(mesh, last).flags & DAT_1438a55e8) {
            if (FUN_1424aec50(mesh, last).end * DAT_142c92198 >= upper)
                break;
            ++last;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424fa7b0

// @f4 0x1424fa9e0
namespace f4m_1424fa9e0 {
void* FUN_1424faa00(void* object, uint16_t from, uint16_t to, void* first, void* second);

// Calls FUN_1424faa00 with the same 16-bit id as both its start and end ids.
void* FUN_1424fa9e0(void* object, uint16_t id, void* first, void* second)
{
    return FUN_1424faa00(object, id, id, first, second);
}
}   // namespace f4m_1424fa9e0

// @f4 0x1424faa00
namespace f4m_1424faa00 {
struct NavPoint {
    float x, y, z;
    NavPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    NavPoint(const NavPoint& p) : x(p.x), y(p.y), z(p.z) {}
    NavPoint operator+(const NavPoint& p) const { return NavPoint(x+p.x,y+p.y,z+p.z); }
    NavPoint operator-(const NavPoint& p) const { return NavPoint(x-p.x,y-p.y,z-p.z); }
    NavPoint operator*(float s) const { return NavPoint(x*s,y*s,z*s); }
};
extern const NavPoint DAT_145c08da0;
extern const unsigned DAT_1438a55d8, DAT_1438a55e8;
struct NavEdge {
    unsigned short start, end;
    unsigned flags;
};
struct EdgeMesh {
    void* meshHeader[2];
    NavPoint* vertices;
    unsigned capacity, allocatorState, vertexCount;
    const NavPoint& vertex(unsigned short index) const {
        return index < vertexCount ? vertices[index] : DAT_145c08da0;
    }
};
extern const NavEdge& FUN_1424aec50(const EdgeMesh*, unsigned short);

void FUN_1424faa00(const EdgeMesh* mesh, unsigned short first, unsigned short last,
                   NavPoint& start, NavPoint& end) {
    const NavEdge& firstEdge = FUN_1424aec50(mesh, first);
    const NavEdge& lastEdge = FUN_1424aec50(mesh, last);
    NavPoint origin = DAT_145c08da0;
    NavPoint span = DAT_145c08da0;
    if ((firstEdge.flags & DAT_1438a55d8) || (lastEdge.flags & DAT_1438a55e8)) {
        unsigned short low = first, high = first;
        while (FUN_1424aec50(mesh, low).flags & DAT_1438a55d8)
            --low;
        while (FUN_1424aec50(mesh, high).flags & DAT_1438a55e8)
            ++high;
        origin = mesh->vertex(FUN_1424aec50(mesh, low).start);
        span = mesh->vertex(FUN_1424aec50(mesh, high).end) - origin;
    }
    start = (firstEdge.flags & DAT_1438a55d8)
        ? origin + span * (firstEdge.start * (1.0f / 65535.0f))
        : mesh->vertex(firstEdge.start);
    end = (lastEdge.flags & DAT_1438a55e8)
        ? origin + span * (lastEdge.end * (1.0f / 65535.0f))
        : mesh->vertex(lastEdge.end);
}
}   // namespace f4m_1424faa00

// @f4 0x1424fad30
namespace f4m_1424fad30 {
struct BitField_1424fad30 {
    uint32_t mask;
    uint32_t unused4;
    uint32_t unused8;
    uint32_t shift;
};

extern const BitField_1424fad30 DAT_1438a55d8[];  // the bit-field table
extern const float DAT_142c92198;  // the scale of a stored 16-bit value
extern const float DAT_142c48d60;  // the default of every value but the first

// Returns value `index` of the record: its stored 16-bit value scaled by DAT_142c92198 when its bit is set, otherwise
// 0 for the first value and DAT_142c48d60 for the others.
float FUN_1424fad30(const uint16_t* record, uint32_t index)
{
    if (*reinterpret_cast<const uint32_t*>(record + 2) & DAT_1438a55d8[index].mask) {
        return static_cast<float>(record[index]) * DAT_142c92198;
    }
    if (index == 0) {
        return 0.0f;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1424fad30

// @f4 0x1424fad80
namespace f4m_1424fad80 {
struct Entry_1424fad80 {
    float x;
    float y;
    float z;
};

extern Entry_1424fad80 DAT_145c08da0;  // the entry returned for an index out of range

// Returns entry `index` of the 12-byte entry table at +0x10, or DAT_145c08da0 past the count at +0x20.
Entry_1424fad80* FUN_1424fad80(char* object, uint16_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0x20)) {
        return *reinterpret_cast<Entry_1424fad80**>(object + 0x10) + index;
    }
    return &DAT_145c08da0;
}
}   // namespace f4m_1424fad80

// @f4 0x1424fada0
namespace f4m_1424fada0 {
// The smaller of a 32-bit unsigned value and an 8-bit one.
unsigned int FUN_1424fada0(unsigned int a_value, unsigned char a_limit)
{
	return a_value < a_limit ? a_value : a_limit;
}
}   // namespace f4m_1424fada0

// @f4 0x1424fadb0
namespace f4m_1424fadb0 {
extern uint32_t DAT_1438a55f8[][4];

bool FUN_1424fadb0(const uint32_t* obj, uint32_t index)
{
    uint32_t value = obj[1];
    const uint32_t (*table)[4] = DAT_1438a55f8;
    value &= table[index][0];
    uint32_t shift = table[index][3];
    value >>= shift;
    return value != 0;
}
}   // namespace f4m_1424fadb0

// @f4 0x1424fadd0
namespace f4m_1424fadd0 {
struct BitField
{
    uint32_t mask;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t shift;

    uint32_t Extract(uint32_t value) const { return (value & mask) >> shift; }
};

extern const BitField DAT_1438a55f8[];

struct PackedFlags
{
    uint32_t unk00;
    uint32_t bits;

    uint32_t FUN_1424fadd0(uint32_t field) const;
};

// Extracts one packed bit field using its mask/shift table entry.
uint32_t PackedFlags::FUN_1424fadd0(uint32_t field) const
{
    return DAT_1438a55f8[field].Extract(bits);
}
}   // namespace f4m_1424fadd0

// @f4 0x1424fadf0
namespace f4m_1424fadf0 {
extern unsigned int DAT_1438a5618;  // a global bit mask

// Returns the 32-bit value at offset 4 of the object masked with the global mask DAT_1438a5618.
unsigned int FUN_1424fadf0(const unsigned int* object)
{
    return object[1] & DAT_1438a5618;
}
}   // namespace f4m_1424fadf0

// @f4 0x1424fae00
namespace f4m_1424fae00 {
// src: PC_PDB_2019 0x1424fae00
extern "C" {
    extern long DAT_145c08e70;
    void FUN_141b10fd0(void*);
    void FUN_141b10d00(void*);
}
class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void UnknownVirtual();
    volatile unsigned int m_uiRefCount;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<void*, BSTArrayHeapAllocator> NavArray;

struct FieldsBase {
    void* pColObj;
    void* spCoverData;
    char pad20[0x110 - 0x20];
    unsigned __int64 iLastUpdateTime;
    unsigned int SourceFormID;
    float SourceScale;
    bool bActive;
    bool bExterior;
    bool bExternallyControlled;
    char pad123[5];
    void zeroInit() {
        pColObj = 0; spCoverData = 0; iLastUpdateTime = 0;
        SourceFormID = 0xffffffff; SourceScale = 1.0f;
        bActive = true; bExterior = true; bExternallyControlled = false;
    }
};
struct NavBase {
    NavArray arr;
    void* sp3DNode;
};
class BSNavmeshObstacleData : public NiRefObject, public FieldsBase, public NavBase {
public:
    BSNavmeshObstacleData(); // src: PC_PDB_2019 0x1424fae00
    virtual ~BSNavmeshObstacleData();
    virtual void UnknownVirtual();
};
BSNavmeshObstacleData::BSNavmeshObstacleData() {
    NavArray* nav = &arr;
    zeroInit();
    FUN_141b10fd0(nav);
    FUN_141b10d00((char*)nav + 0x10);
    sp3DNode = 0;
    (void)nav;
}
}   // namespace f4m_1424fae00

// @f4 0x1424faea0
namespace f4m_1424faea0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object4* m10; // +0x10
    Object3* m18; // +0x18
    uint8_t pad20[0x108];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x4];
    Object2* m140; // +0x140
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_14302fc68[];
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void* FUN_1424faea0(Object* apArg1)
{
    apArg1->m0 = DAT_14302fc68;
    if (apArg1->m140 != 0)
    {
        Object2* value = apArg1->m140;
        long count0 = _InterlockedDecrement((long*)&apArg1->m140->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m128 != 0)
    {
        FUN_141b111f0(&apArg1->m128);
        apArg1->m138 = 0;
    }
    FUN_141b10fc0(&apArg1->m138);
    FUN_141b11250(&apArg1->m128);
    if (apArg1->m18 != 0)
    {
        Object3* value6 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object4* value8 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value8->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    return DAT_142c4cc38;
}
}   // namespace f4m_1424faea0
