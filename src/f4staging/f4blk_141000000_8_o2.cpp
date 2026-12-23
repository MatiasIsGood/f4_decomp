// src/f4staging/f4blk_141000000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141008050
namespace f4m_141008050 {
struct Node_141008050
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141008050* a_node, Node_141008050* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141008050
{
    Node_141008050* node;
};

uint32_t FUN_141008050(NodeRef_141008050* a_this, Node_141008050* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141008050

// @f4 0x1410080c0
namespace f4m_1410080c0 {
struct Node_1410080c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410080c0* a_node, Node_1410080c0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410080c0
{
    Node_1410080c0* node;
};

uint32_t FUN_1410080c0(NodeRef_1410080c0* a_this, Node_1410080c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410080c0

// @f4 0x141008130
namespace f4m_141008130 {
struct Node_141008130 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_141008130)(Node_141008130*, Node_141008130*);
extern PredFn_141008130** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_141008130(Node_141008130** a, Node_141008130* b) {
    if ((b->flags & 0x80) != 0) {
        Node_141008130* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141008130

// @f4 0x1410081d0
namespace f4m_1410081d0 {
struct SaveStream {
    const void* dispatch;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;

    void FUN_140d0a110(uint32_t required);

    void WriteByte(uint8_t value)
    {
        const uint32_t required = used + 1;
        if (required > capacity)
            FUN_140d0a110(required);
        data[used] = value;
        used = required;
    }
};

struct RecordHeader {
    uint32_t id;
    uint8_t type;
    uint8_t flags;
    uint16_t version;
};

void FUN_140d09eb0(SaveStream*, const void*, uint32_t, uint32_t, uint32_t);
void FUN_1408ab0b0(const uint16_t*, SaveStream*);

void FUN_1410081d0(const RecordHeader* record, SaveStream* stream)
{
    FUN_140d09eb0(stream, &record->id, sizeof(record->id), sizeof(record->id), 0);
    stream->WriteByte(record->type);
    stream->WriteByte(record->flags);
    return FUN_1408ab0b0(&record->version, stream);
}
}   // namespace f4m_1410081d0

// @f4 0x141008280
namespace f4m_141008280 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_1408ab000(uint64_t, uint64_t);

uint64_t FUN_141008280(uint64_t arg1, uint64_t arg2)
{
    FUN_140d06e20(arg2, arg1, 4, 4);
    FUN_140d06e20(arg2, arg1 + 0x4, 1, 1);
    FUN_140d06e20(arg2, arg1 + 0x5, 1, 1);
    return FUN_1408ab000(arg1 + 0x6, arg2);
}
}   // namespace f4m_141008280

// @f4 0x1410082f0
namespace f4m_1410082f0 {
// src: PC_PDB_2019 0x1410082f0

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshIndex() const;
};

bool FUN_1424aedf0(BSNavmesh* apNavmesh, uint16_t ausTriangle, int32_t aiEdge, NiPoint3* apFirst, NiPoint3* apSecond);
uint16_t FUN_1424aea90(const BSNavmesh* apNavmesh, uint16_t ausTriangle, int32_t aiEdge);

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int32_t iEdgeIndex;
};

class CombatNavmeshCoverEdge
{
public:
    CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& arEdge);

    NiPoint3 VertexArray[2];
    BSFastNavmeshEdgeHandle hEdge;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndex;
};

CombatNavmeshCoverEdge::CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& arEdge) : hEdge(arEdge)
{
    FUN_1424aedf0(hEdge.pNavmesh, hEdge.usTriangle, hEdge.iEdgeIndex, &VertexArray[1], &VertexArray[0]);
    uint16_t coverIndex = FUN_1424aea90(hEdge.pNavmesh, hEdge.usTriangle, hEdge.iEdgeIndex);
    usCoverEdgeIndex = coverIndex;
    uiCoverKey = (hEdge.pNavmesh->GetNavmeshIndex() << 16) | coverIndex;
}
}   // namespace f4m_1410082f0

// @f4 0x141008370
namespace f4m_141008370 {
struct BSNavmesh;  // src: PDB 1.10.155

extern "C" void FUN_1424aebf0(BSNavmesh*, unsigned short, unsigned short*, int*);

// src: PDB 1.10.155
struct BSNavmeshTriHandle {
    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
    unsigned char pad[6];       // 0x0a
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;             // 0x10

    BSFastNavmeshEdgeHandle(BSNavmesh* p, int index, unsigned short tri)
        : iEdgeIndex(index) {
        pNavMesh = p;
        usTriangle = tri;
    }
};

// src: PDB 1.10.155
struct BSNavmesh {
    virtual ~BSNavmesh() {}
    virtual int QNavmeshID() = 0;
};

// src: PDB 1.10.155
struct CombatNavmeshCoverEdge {
    NiPoint3 VertexArray[2];           // 0x00
    BSFastNavmeshEdgeHandle hEdge;     // 0x18
    unsigned int uiCoverKey;           // 0x30
    unsigned short usCoverEdgeIndex;   // 0x34

    CombatNavmeshCoverEdge(BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex,
                           const NiPoint3* arLeftVertex, const NiPoint3* arRightVertex);
};

CombatNavmeshCoverEdge::CombatNavmeshCoverEdge(BSNavmesh* apNavmesh,
                                               unsigned short ausCoverEdgeIndex,
                                               const NiPoint3* arLeftVertex,
                                               const NiPoint3* arRightVertex)
    : hEdge(apNavmesh, -1, 0xffff) {
    usCoverEdgeIndex = (unsigned short)ausCoverEdgeIndex;
    VertexArray[0] = *arLeftVertex;
    VertexArray[1] = *arRightVertex;
    FUN_1424aebf0(apNavmesh, (unsigned short)ausCoverEdgeIndex, &hEdge.usTriangle, &hEdge.iEdgeIndex);
    int coverEdgeIndex = usCoverEdgeIndex;
    uiCoverKey = coverEdgeIndex | (hEdge.pNavMesh->QNavmeshID() << 16);
}
}   // namespace f4m_141008370

// @f4 0x141008410
namespace f4m_141008410 {
// src: PC_PDB_2019 0x141008410

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float GetZAngleFromVector() const;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    NiPoint3 Cross(const NiPoint3& rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y,
                        z * rhs.x - x * rhs.z,
                        x * rhs.y - y * rhs.x);
    }
};

struct BSFastNavmeshEdgeHandle {
    void* pTri;
    unsigned short usTriIndex;
    int iEdgeIndex;
};

class CombatNavmeshCoverEdge {
public:
    NiPoint3 VertexArray[2];
    BSFastNavmeshEdgeHandle hEdge;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndex;

    bool CheckThreatDirection(const NiPoint3& arThreatLocation) const;
};

extern const NiPoint3 DAT_1438487c0;
extern "C" const float DAT_142c4b1a0, DAT_143720348, DAT_145ad7400;
extern "C" float FUN_1406c7d90(float afAngleFrom, float afAngleTo);

// src: PC_PDB_2019 0x141008410
bool CombatNavmeshCoverEdge::CheckThreatDirection(const NiPoint3& arThreatLocation) const
{
    const NiPoint3 edgeVector = VertexArray[1] - VertexArray[0];
    const NiPoint3 edgeNormal = edgeVector.Cross(-DAT_1438487c0);
    const NiPoint3 threatVec = arThreatLocation - (VertexArray[0] + VertexArray[1]) * DAT_142c4b1a0;

    const float fDelta = FUN_1406c7d90(threatVec.GetZAngleFromVector(),
                                       edgeNormal.GetZAngleFromVector());
    const float fAbsDelta = fDelta < 0.0f ? -fDelta : fDelta;
    return fAbsDelta <= DAT_145ad7400 * DAT_143720348;
}
}   // namespace f4m_141008410

// @f4 0x1410085b0
namespace f4m_1410085b0 {
// src: PC_PDB_2019 0x1410085b0

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float UnitizeGetLength();
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 Cross(const NiPoint3& rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y,
                        z * rhs.x - x * rhs.z,
                        x * rhs.y - y * rhs.x);
    }
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
};

struct BSFastNavmeshEdgeHandle {
    void* pTri;
    unsigned short usTriIndex;
    int iEdgeIndex;
};

class NavmeshTri {
public:
    virtual unsigned int GetNavMesh() const;
    virtual unsigned int GetNavMeshIndex() const;
};

struct BSNavmeshEdgeHandle {
    void* pNavmesh;
    unsigned short usTriIndex;
    unsigned char pad0a[6];
    int iEdgeIndex;
    unsigned char pad14[4];
};

extern "C" void FUN_1425553f0(BSNavmeshEdgeHandle* apThis, const BSFastNavmeshEdgeHandle& arEdge);

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
    unsigned char pad54[4];

    CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge,
                    unsigned short ausCoverEdgeStartIndex,
                    unsigned short ausCoverEdgeEndIndex,
                    const NiPoint3& arLeftVertex,
                    const NiPoint3& arRightVertex);
};

extern const NiPoint3 DAT_1438487c0;

// src: PC_PDB_2019 0x1410085b0
CombatCoverEdge::CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge,
                                 unsigned short ausCoverEdgeStartIndex,
                                 unsigned short ausCoverEdgeEndIndex,
                                 const NiPoint3& arLeftVertex,
                                 const NiPoint3& arRightVertex)
{
    FUN_1425553f0(&hEdge, arEdge);

    uiCoverKey = (static_cast<NavmeshTri*>(arEdge.pTri)->GetNavMeshIndex() << 16)
        | ausCoverEdgeStartIndex;
    usCoverEdgeIndexArray[0] = ausCoverEdgeStartIndex;
    usCoverEdgeIndexArray[1] = ausCoverEdgeEndIndex;

    VertexArray[0] = arLeftVertex;
    VertexArray[1] = arRightVertex;

    EdgeVector = VertexArray[1] - VertexArray[0];

    fLength = EdgeVector.UnitizeGetLength();

    Normal = EdgeVector.Cross(DAT_1438487c0);
}
}   // namespace f4m_1410085b0

// @f4 0x1410086f0
namespace f4m_1410086f0 {
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
};

// An object holding an origin point (+0x18) and a direction (+0x3C).
struct OriginDirection {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 origin;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    NiPoint3 direction;

    float FUN_1410086f0(const NiPoint3& point) const;
};

// Projects the offset of the point from the origin onto the direction.
float OriginDirection::FUN_1410086f0(const NiPoint3& point) const
{
    return (point - origin).Dot(direction);
}
}   // namespace f4m_1410086f0

// @f4 0x141008730
namespace f4m_141008730 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float GetZAngleFromVector() const;
    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

float GetAngleDelta(float afAngle1, float afAngle2);

class BSNavmeshEdgeHandle {
public:
    uint64_t unk00[3];
};

class CombatCoverEdge {
public:
    float GetHeadingDelta(const NiPoint3& arCoverEdgeLocation, const NiPoint3& arLocation) const;

    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndexArray[2];
};

// src: PC_PDB_2019 0x141008730
float CombatCoverEdge::GetHeadingDelta(const NiPoint3& arCoverEdgeLocation, const NiPoint3& arLocation) const
{
    float unclampedAngle;
    float normalAngle;
    {
        NiPoint3 direction = arLocation - arCoverEdgeLocation;
        normalAngle = (-Normal).GetZAngleFromVector();
        unclampedAngle = direction.GetUnclampedZAngleFromVector();
    }
    return GetAngleDelta(unclampedAngle, normalAngle);
}
}   // namespace f4m_141008730

// @f4 0x1410087d0
namespace f4m_1410087d0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned char FUN_14250edb0(unsigned __int64);

unsigned char FUN_1410087d0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned char r0 = FUN_14250edb0(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1410087d0

// @f4 0x141008800
namespace f4m_141008800 {
// src: reasoned
struct TargetObject {
    volatile long refCount;

    // src: reasoned
    virtual ~TargetObject() throw() {}

    // src: reasoned
    long DecRef() throw() {
        return _InterlockedExchangeAdd(&refCount, -1) - 1;
    }
};

// src: reasoned
template <typename T>
struct SmartPtr {
    T* ptr;

    // src: reasoned
    SmartPtr() throw() : ptr(0) {}

    // src: reasoned
    ~SmartPtr() throw() {
        T* old = ptr;
        if (old && old->DecRef() == 0) {
            delete old;
        }
    }
};

// src: reasoned
extern bool FUN_14250edb0(void* handle, SmartPtr<TargetObject>* outTarget) throw();
// src: reasoned
extern bool FUN_1424aec70(TargetObject* target, uint16_t slotIndex) throw();

// src: reasoned
struct HandleOwner {
    void* weakHandle;
    uint64_t unk08[9];
    uint16_t slotIndex;

    // src: reasoned
    bool TryCheckSlot();
};

// HandleOwner::TryCheckSlot  // src: reasoned
bool HandleOwner::TryCheckSlot() {
    SmartPtr<TargetObject> target;
    bool result = false;
    if (weakHandle) {
        if (FUN_14250edb0(weakHandle, &target)) {
            result = FUN_1424aec70(target.ptr, slotIndex);
        }
    }
    return result;
}
}   // namespace f4m_141008800

// @f4 0x141008bb0
namespace f4m_141008bb0 {
// src: PC_PDB_2019 0x141008bb0 (CombatCoverEdge::CheckLocationBlocked, bool (const NiPoint3&) const): projects the location
// onto the cover edge and reports it blocked when the cover there reaches at least the location's height.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
	NiPoint3() {}
	NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

	NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
	float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

	float x;
	float y;
	float z;
};

// src: PC_PDB_2019 (CombatCoverEdge, reduced)
class CombatCoverEdge
{
public:
	unsigned char GetCoverHeight(float afOffset) const;
	bool CheckLocationBlocked(const NiPoint3& arLocation) const;

	char hEdge[0x18];             // 00 BSNavmeshEdgeHandle
	NiPoint3 VertexArray[2];      // 18
	NiPoint3 Normal;              // 30
	NiPoint3 EdgeVector;          // 3c
	float fLength;                // 48
	unsigned int uiCoverKey;      // 4c
};

bool CombatCoverEdge::CheckLocationBlocked(const NiPoint3& arLocation) const
{
	float fOffset = (arLocation - VertexArray[0]).Dot(EdgeVector);
	unsigned char ucHeight = GetCoverHeight(fOffset);
	if (ucHeight && VertexArray[0].z + EdgeVector.z * fOffset + ucHeight >= arLocation.z)
		return true;
	return false;
}
}   // namespace f4m_141008bb0

// @f4 0x141008c50
namespace f4m_141008c50 {
struct BSNavmeshEdgeHandle  // src: PDB 1.10.155
{
    void* pNavMeshInfo;
    unsigned short usTriangle;
    unsigned short padA;
    int padC;
    int iEdgeIndex;
};

struct NavMeshInfo  // src: PDB 1.10.155
{
    unsigned int NavMeshID;
};

struct CombatCoverEdge  // src: PDB 1.10.155
{
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

struct BGSSaveGameBuffer  // src: PDB 1.10.155
{
    __int64 unknown0;
    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

extern "C"
{
    void FUN_140d09eb0(BGSSaveGameBuffer* buffer, void* data, unsigned int byteCount, unsigned int itemSize, int mode);
    void FUN_140d0a110(BGSSaveGameBuffer* buffer, unsigned int newPosition);
    void FUN_140f3fe10(void* stream, BGSSaveGameBuffer* buffer);
    void FUN_140f3fe30(void* stream);
}

struct PathingStreamSaveGame  // src: PDB 1.10.155
{
    virtual void unknown0() = 0;
    virtual void unknown1() = 0;
    virtual void unknown2() = 0;
    virtual void unknown3() = 0;
    virtual void unknown4() = 0;
    virtual void DoWrite_6(int value) = 0;
    virtual void DoWrite_7(unsigned short value) = 0;
    virtual void unknown5() = 0;
    virtual void unknown6() = 0;
    virtual void unknown7() = 0;
    virtual void unknown8() = 0;
    virtual void DoWriteNumericID(unsigned int id) = 0;
};

// CombatCoverEdge::SaveGame  // src: PDB 1.10.155
void FUN_141008c50(CombatCoverEdge* edge, BGSSaveGameBuffer* buffer)
{
    unsigned char streamStorage[0x10];

    FUN_140f3fe10(streamStorage, buffer);

    unsigned int navMeshID = 0;
    NavMeshInfo* navMesh = (NavMeshInfo*)edge->hEdge.pNavMeshInfo;
    if (navMesh != nullptr)
        navMeshID = navMesh->NavMeshID;
    ((PathingStreamSaveGame*)streamStorage)->DoWriteNumericID(navMeshID);
    ((PathingStreamSaveGame*)streamStorage)->DoWrite_7(edge->hEdge.usTriangle);
    ((PathingStreamSaveGame*)streamStorage)->DoWrite_6(edge->hEdge.iEdgeIndex);

    {
        unsigned int coverKey = edge->uiCoverKey;
        unsigned int newPosition = buffer->iBufferPosition + 4;
        if (newPosition > buffer->iBufferSize)
            FUN_140d0a110(buffer, newPosition);
        *(unsigned int*)(buffer->pBuffer + buffer->iBufferPosition) = coverKey;
        buffer->iBufferPosition = newPosition;
        FUN_140d09eb0(buffer, edge->VertexArray, 0x18, 4, 0);
    }

    {
        float x = edge->Normal.x;
        float y = edge->Normal.y;
        float z = edge->Normal.z;
        unsigned int newPosition = buffer->iBufferPosition + 12;
        if (newPosition > buffer->iBufferSize)
            FUN_140d0a110(buffer, newPosition);
        float* destination = (float*)(buffer->pBuffer + buffer->iBufferPosition);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        buffer->iBufferPosition = newPosition;
    }

    {
        float x = edge->EdgeVector.x;
        float y = edge->EdgeVector.y;
        float z = edge->EdgeVector.z;
        unsigned int newPosition = buffer->iBufferPosition + 12;
        if (newPosition > buffer->iBufferSize)
            FUN_140d0a110(buffer, newPosition);
        float* destination = (float*)(buffer->pBuffer + buffer->iBufferPosition);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        buffer->iBufferPosition = newPosition;
    }

    {
        float length = edge->fLength;
        unsigned int newPosition = buffer->iBufferPosition + 4;
        if (newPosition > buffer->iBufferSize)
            FUN_140d0a110(buffer, newPosition);
        *(float*)(buffer->pBuffer + buffer->iBufferPosition) = length;
        buffer->iBufferPosition = newPosition;
        FUN_140d09eb0(buffer, edge->usCoverEdgeIndexArray, 4, 2, 0);
    }

    FUN_140f3fe30(streamStorage);
}
}   // namespace f4m_141008c50

// @f4 0x141008df0
namespace f4m_141008df0 {
class BGSLoadGameBuffer{public:void FUN_140d06e20(void*,unsigned,unsigned);};
struct Stream{struct VT{void* f00;void* f08;void* f10;void* f18;void* f20;void(*readIndex)(Stream*,unsigned*);void(*readHandle)(Stream*,unsigned long long*);void* f38;void* f40;void* f48;void* f50;void* f58;void(*readID)(Stream*,unsigned*);};VT* vt;BGSLoadGameBuffer* buffer;void FUN_140f3fa20(BGSLoadGameBuffer*);void FUN_140f3fa40();};
struct Map{virtual void Unknown0();virtual void Unknown1();virtual void* Lookup(unsigned);};extern Map* DAT_145a05f90;
struct Point{float x,y,z;};class CombatCoverEdge{public:void* mesh;unsigned long long handle;unsigned index;unsigned unk14;Point VertexArray[2],Normal,EdgeVector;float fLength;unsigned uiCoverKey;unsigned short usCoverEdgeIndexArray[2];void LoadGame(BGSLoadGameBuffer*);};
// src: PC_PDB_2019 0x141008df0
void CombatCoverEdge::LoadGame(BGSLoadGameBuffer* b){Stream stream;stream.FUN_140f3fa20(b);unsigned id=0;stream.vt->readID(&stream,&id);if(id)mesh=DAT_145a05f90->Lookup(id);else mesh=0;stream.vt->readHandle(&stream,&handle);stream.vt->readIndex(&stream,&index);b->FUN_140d06e20(&uiCoverKey,4,4);b->FUN_140d06e20(VertexArray,24,4);b->FUN_140d06e20(&Normal,12,4);b->FUN_140d06e20(&EdgeVector,12,4);b->FUN_140d06e20(&fLength,4,4);b->FUN_140d06e20(usCoverEdgeIndexArray,4,2);stream.FUN_140f3fa40();}
}   // namespace f4m_141008df0

// @f4 0x141008f40
namespace f4m_141008f40 {
extern "C" void FUN_1410081d0(void* self);
extern "C" void FUN_140d09eb0(void* self, void* ptr, uint32_t a, uint32_t b, uint32_t c);

struct Cls_141008f40 {
    uint8_t unk00[8];
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" void FUN_141008f40(Cls_141008f40* self, void* arg)
{
    FUN_1410081d0(self);
    FUN_140d09eb0(arg, &self->field08, 8, 4, 0);
    FUN_140d09eb0(arg, &self->field10, 8, 4, 0);
}
}   // namespace f4m_141008f40

// @f4 0x141008fb0
namespace f4m_141008fb0 {
struct SaveGameBuffer
{
	void FUN_140d06e20(void* a_data, uint32_t a_size, uint32_t a_elementSize);  // read/write raw data
};

struct PackedID
{
	void FUN_1408ab000(SaveGameBuffer* a_buffer);  // serialize

	uint16_t value;  // 00
};

struct Point2
{
	float x;  // 00
	float y;  // 04
};

// src: reasoned - serializes the record's fields in order.
struct SavedRecord
{
	void FUN_141008fb0(SaveGameBuffer* a_buffer);

	uint32_t id;      // 00
	uint8_t  typeA;   // 04
	uint8_t  typeB;   // 05
	PackedID packed;  // 06
	Point2   first;   // 08
	Point2   second;  // 10
};

void SavedRecord::FUN_141008fb0(SaveGameBuffer* a_buffer)
{
	a_buffer->FUN_140d06e20(&id, 4, 4);
	a_buffer->FUN_140d06e20(&typeA, 1, 1);
	a_buffer->FUN_140d06e20(&typeB, 1, 1);
	packed.FUN_1408ab000(a_buffer);
	a_buffer->FUN_140d06e20(&first, 8, 4);
	a_buffer->FUN_140d06e20(&second, 8, 4);
}
}   // namespace f4m_141008fb0
