// src/f4staging/f4blk_1411e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1411e4270
namespace f4m_1411e4270 {
struct FindTriangleForLocationFilter
{
    char pad[0x20];
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationFilter
{
    FindTriangleForLocationWaterFilter(float afA, unsigned char acB, float afC, float afD);
};

struct BSPathingLocation
{
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter);
};

class PathingSub
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual float GetValue();   // 0x48
};

struct Pathing
{
    char pad00[0x38];
    PathingSub sub;             // 0x38
};

extern Pathing* DAT_1458cd038;  // Pathing::pinstanceS
extern const float DAT_142c4b1c4;

struct CombatPathingRequest
{
    char pad00[0xdc];
    unsigned char ucFlag;       // 0xdc
};

class CombatPathBuilder
{
public:
    bool ResolvePathingLocation(BSPathingLocation& arLocation, bool abResolveHeight) const;

    void* vptr;
    CombatPathingRequest* spRequest;    // 0x08
};

// src: PC_PDB_2019 0x1411e4270
bool CombatPathBuilder::ResolvePathingLocation(BSPathingLocation& arLocation, bool abResolveHeight) const
{
    Pathing* pPathing = DAT_1458cd038;
    unsigned char flag = spRequest->ucFlag;
    FindTriangleForLocationWaterFilter filter(pPathing->sub.GetValue(), flag, 0.0f, DAT_142c4b1c4);
    if (abResolveHeight)
        return arLocation.ResolveNavMeshLocation(filter);
    return arLocation.ResolveNavMeshInfo(filter);
}
}   // namespace f4m_1411e4270

// @f4 0x1411e4310
namespace f4m_1411e4310 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator> class BSTArray;
class MovementMessage;
class BSPathingCell;
class BSNavmeshInfo;

// Field names and offsets are from the PDB.
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// 0x48 bytes; only the location at +0 is used here (member name is a guess).
class BSPathingNode {
public:
    void SetActionAtNode(const BSTSmartPointer<MovementMessage>& arspAction);

    BSPathingLocation Location;
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
};

// 0x38 bytes; the location at +0 and the action read by GetActionAtNode at +0x30 (member names are guesses).
class BSVirtualPathingNode {
public:
    bool IsVirtualTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
};

// Keeps up to N bytes of elements inside the array; the top bit of the capacity is set while it does.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // real in-object element buffer of the small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    unsigned int Add(U aItem);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// 0x20 bytes; only the flags byte at +0x1C is read here.
class BSPathingActorAttributes {
public:
    uint64_t uiUnknown00;      // meaning unknown
    uint64_t uiUnknown08;      // meaning unknown
    uint64_t uiUnknown10;      // meaning unknown
    uint32_t uiUnknown18;      // meaning unknown
    uint8_t ucUnknownFlags1C;  // meaning unknown; bit 3 asks for height smoothing
};

// Field offsets are from the PDB; the members before ActorAttributes are not used here.
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // Start
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68;   // Start, Goal
    uint64_t uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;   // Goal
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;   // Restrictions, SearchParameters
    BSPathingActorAttributes ActorAttributes;
};

// Field names and offsets are from the PDB.
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);
    void SmoothHeights(const BSPathingRequest* apRequest);

    const BSPathingNode* GetFirstNode() const {
        if (CurrentPathingNodes.size == 0)
            return 0;
        return static_cast<const BSPathingNode*>(CurrentPathingNodes.data);
    }
    BSPathingNode* GetLastNode() {
        if (CurrentPathingNodes.size == 0)
            return 0;
        return &static_cast<BSPathingNode*>(CurrentPathingNodes.data)[CurrentPathingNodes.size - 1];
    }
    BSVirtualPathingNode* GetVirtualNode(unsigned int auiIndex) {
        return &static_cast<BSVirtualPathingNode*>(VirtualPathingNodes.GetData())[auiIndex];
    }

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

class BSPathing {
public:
    bool AdjustPathStartTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
    bool AdjustPathEndTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
    bool ComputePathTangents(BSPathingSolution& arPath, bool abAdjustedStart, bool abAdjustedEnd) const;
};

extern BSPathing* DAT_1458ceb18;   // BSPathing::pInstanceS

class CombatPathBuilder {
public:
    static void SetupPath(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
};

// src: PC_PDB_2019 0x1411e4310
void CombatPathBuilder::SetupPath(const BSPathingRequest& arRequest, BSPathingSolution& arPath)
{
    if (arPath.VirtualPathingNodes.size == 0) {
        arPath.VirtualPathingNodes.Add(arPath.GetFirstNode()->Location);
        arPath.VirtualPathingNodes.Add(arPath.GetLastNode()->Location);
        arPath.SetLoadedVirtualNodeIndices(0, 1);
    }

    BSVirtualPathingNode* pLastVirtualNode = arPath.iLastLoadedVirtualNodeIndex >= 0
        ? arPath.GetVirtualNode(arPath.iLastLoadedVirtualNodeIndex) : 0;
    if (pLastVirtualNode->IsVirtualTeleportDoorNode()) {
        BSVirtualPathingNode* pVirtualNode = arPath.iLastLoadedVirtualNodeIndex >= 0
            ? arPath.GetVirtualNode(arPath.iLastLoadedVirtualNodeIndex) : 0;
        arPath.GetLastNode()->SetActionAtNode(pVirtualNode->spActionAtNode);
    }

    if (arRequest.ActorAttributes.ucUnknownFlags1C & 8)
        arPath.SmoothHeights(&arRequest);

    bool bAdjustedStart = DAT_1458ceb18->AdjustPathStartTangent(arRequest, arPath);
    bool bAdjustedEnd = DAT_1458ceb18->AdjustPathEndTangent(arRequest, arPath);
    DAT_1458ceb18->ComputePathTangents(arPath, bAdjustedStart, bAdjustedEnd);
}
}   // namespace f4m_1411e4310

// @f4 0x1411e44a0
namespace f4m_1411e44a0 {
extern float DAT_145c08da0; // a global point (x, y, z)
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned (a 48-byte value built from a handle)
struct Value48_1411e44a0
{
    uint64_t q[6];
};

Value48_1411e44a0* FUN_142488de0(Value48_1411e44a0* out, void* handle);
void FUN_1407990d0(void* target, Value48_1411e44a0* value, const NiPoint3* point);

// src: reasoned
struct Owner_1411e44a0
{
    bool FUN_1411e44a0();

    uint8_t  unk00[0x90];
    void*    handle; // 0x90
    uint64_t unk98;
    uint32_t state;  // 0xA0
};

// In state 1, applies the global point through the handle at 0x90. Always succeeds.
bool Owner_1411e44a0::FUN_1411e44a0()
{
    if (state == 1)
    {
        NiPoint3 point;
        point.x = DAT_145c08da0;
        point.y = DAT_145c08da4;
        point.z = DAT_145c08da8;
        Value48_1411e44a0 value;
        FUN_1407990d0(&handle, FUN_142488de0(&value, handle), &point);
    }
    return true;
}
}   // namespace f4m_1411e44a0

// @f4 0x1411e4690
namespace f4m_1411e4690 {
struct FUN_1411e4690_Data
{
    uint8_t unk000[0x118];
    void*   object; // 0x118
};

// Reasoned: whether there is no data (0x50) or it holds no object.
struct FUN_1411e4690_Owner
{
    bool FUN_1411e4690() const;

    uint8_t             unk00[0x50];
    FUN_1411e4690_Data* data; // 0x50
};

bool FUN_1411e4690_Owner::FUN_1411e4690() const
{
    if (!data || !data->object)
        return true;
    return false;
}
}   // namespace f4m_1411e4690

// @f4 0x1411e4d50
namespace f4m_1411e4d50 {
class ScrapHeap;
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1411e4d50Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation) : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location) {}

    NiPoint3 Location;
};

// src: f4decomp_symbols.json (FindTriangleForLocationWaterFilter), PC_PDB_2019 (size)
struct FindTriangleForLocationFilter {
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter {
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationTraversableFilter {
    FindTriangleForLocationWaterFilter(float afWaterHeight, uint8_t aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);

    float fWaterHeight;
    bool bCanFloat;
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arLocation) const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    float fX;
    float fY;
    float fZ;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// A position in the start array.
struct Unknown1411e4d50Iterator {
    explicit Unknown1411e4d50Iterator(BSPathingStart* item) : item(item) {}
    BSPathingStart& operator*() const { return *item; }
    Unknown1411e4d50Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1411e4d50Iterator& other) const { return item != other.item; }

    BSPathingStart* item;
};

// A BSTArray<BSPathingStart, BSTArrayHeapAllocator>.
struct Unknown1411e4d50StartArray {
    Unknown1411e4d50Iterator begin()
    {
        BSPathingStart* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BSPathingStart*>(allocator.data);
        }
        return Unknown1411e4d50Iterator(first);
    }
    Unknown1411e4d50Iterator end()
    {
        BSPathingStart* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSPathingStart*>(allocator.data) + base.size;
        }
        return Unknown1411e4d50Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The pathing request of a combat path.  src: PC_PDB_2019 BSPathingRequest, CombatPathingRequest (layout)
class CombatPathingRequest {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    Unknown1411e4d50StartArray OptionalStartArray;
};

// Answers water heights for pathing.
class Unknown1411e4d50WaterInterface {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation);
};

class Unknown1411e4d50Manager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Unknown1411e4d50WaterInterface WaterInterface;
};

extern "C" Unknown1411e4d50Manager* DAT_1458cd038;

// src: PC_PDB_2019 0x1411e4d50 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown1411e4d50Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(pBuffer) + index) T(item);
        }
    }
};

// src: PC_PDB_2019 CombatPathBuilder (layout)
class CombatPathBuilder {
public:
    void* pVtable;
    CombatPathingRequest* spRequest;
    void* spSolution;
    BSPathingLocation StartLocation;

protected:
    bool CreateStartNodeArray(BSScrapArray<BSFastNavmeshTriLocation>& arStartNodeArray) const;
};

// Collects the navmesh triangles the path may start from.  src: PC_PDB_2019 0x1411e4d50
bool CombatPathBuilder::CreateStartNodeArray(BSScrapArray<BSFastNavmeshTriLocation>& arStartNodeArray) const
{
    BSFastNavmeshTriLocation startNode;
    if (StartLocation.GetFastNavMeshTriLocation(startNode)) {
        arStartNodeArray.Add(startNode);
    }
    for (auto& start : spRequest->OptionalStartArray) {
        uint8_t ucTraversalFlags = spRequest->ucTraversalFlags;
        FindTriangleForLocationWaterFilter filter(DAT_1458cd038->WaterInterface.GetWaterHeight(start.Location), ucTraversalFlags, 0.0f, 64.0f);
        if (start.Location.ResolveNavMeshInfo(filter) && start.Location.GetFastNavMeshTriLocation(startNode)) {
            arStartNodeArray.Add(startNode);
        }
    }
    return arStartNodeArray.size > 0;
}
}   // namespace f4m_1411e4d50

// @f4 0x1411e4f60
namespace f4m_1411e4f60 {
// The scratch-array allocator used for the temporary list.  src: RTTI
// (BSScrapArrayAllocator)
struct ScrapAllocator {
    void* data;         // +0x00
    uint64_t size;      // +0x08
    uint32_t extra;     // +0x10
};

// The allocator functor handed to the shared array code.  src: RTTI
struct AllocatorFunctor {
    void* vtable;                    // +0x00
    ScrapAllocator* allocator;       // +0x08
};

// The temporary array: the allocator followed by the shared array base.
// src: reasoned name (BSScrapArray)
struct ScrapArray {
    ScrapAllocator allocator;  // +0x00
    BSTArrayBase base;         // +0x18
};

// A reference-counted pathing request.  src: reasoned name
struct PathingRequest {
    void** vtable;   // +0x00
    long refCount;   // +0x08
};

// The object the request list belongs to.  src: reasoned name
struct RequestHolder {
    void** vtable;               // +0x00
    char pad08[0x48];
    PathingRequest* request;     // +0x50
};

// The functor's vtable.  src: RTTI
extern "C" char DAT_142c49db8[];

// Constructs the shared array base.  src: BSTArray
extern "C" void FUN_141b10d00(BSTArrayBase* base);

// Adds uninitialised elements through the functor.  src: BSTArray
extern "C" uint32_t FUN_141b10d50(BSTArrayBase* base, AllocatorFunctor* functor,
                                  uint32_t count, uint32_t itemSize);

// Frees the scratch array's block.  src: BSTArray
extern "C" void FUN_141b114b0(ScrapAllocator* allocator);

// Destroys the shared array base.  src: BSTArray
extern "C" void FUN_141b10fc0(BSTArrayBase* base);

// Fills the temporary list from the holder.  src: reasoned name
extern "C" bool FUN_1411e4d50(RequestHolder* self, ScrapAllocator* list);

// Returns whether the holder has a request, building one when it has none.
// src: reasoned name
bool FUN_1411e4f60(RequestHolder* self)
{
    ScrapArray array;

    array.allocator.data = NULL;
    array.allocator.size = 0;
    array.allocator.extra = 0;

    FUN_141b10d00(&array.base);

    AllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &array.allocator;

    FUN_141b10d50(&array.base, &functor, 2, 0x20);

    if (self->request == NULL)
    {
        if (FUN_1411e4d50(self, &array.allocator))
        {
            typedef void* (*GetRequestFn)(void* self);
            PathingRequest* request = static_cast<PathingRequest*>(
                reinterpret_cast<GetRequestFn>(self->vtable[6])(self));

            PathingRequest* old = self->request;
            if (request != old)
            {
                if (request != NULL)
                    _InterlockedIncrement(&request->refCount);

                self->request = request;

                if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
                    reinterpret_cast<void (*)(void*, uint32_t)>(old->vtable[0])(old, 1);
            }

            reinterpret_cast<void (*)(void*, ScrapAllocator*)>(
                self->request->vtable[4])(self->request, &array.allocator);
        }
    }

    bool result = self->request != NULL;

    if (array.allocator.size != 0)
    {
        FUN_141b114b0(&array.allocator);
        array.base.size = 0;
    }

    FUN_141b10fc0(&array.base);

    return result;
}
}   // namespace f4m_1411e4f60
