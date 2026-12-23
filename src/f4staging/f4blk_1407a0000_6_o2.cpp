// src/f4staging/f4blk_1407a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1407a6390
namespace f4m_1407a6390 {
class PathingRequestOptimalLocation;
class PathBuilderOptimalLocation
{
public:
    class PathBuilderOptimalLocationPath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a6390

// @f4 0x1407a64c0
namespace f4m_1407a64c0 {
// Deleting destructor of the auto-registering path builder factory for optimal-location pathing requests: resets the
// object to the base factory and frees it when asked to.

class PathingRequestOptimalLocation;  // src: RTTI

class PathBuilderOptimalLocation  // src: RTTI
{
public:
	class PathBuilderOptimalLocationPath;
};

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class IPathBuilderFactoryBase  // src: RTTI
{
public:
	virtual ~IPathBuilderFactoryBase() {}
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase  // src: RTTI
{
public:
	AutoRegisterPathBuilderFactory() {}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation,
                                       PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::
	AutoRegisterPathBuilderFactory();
}   // namespace f4m_1407a64c0

// @f4 0x1407a6630
namespace f4m_1407a6630 {
// src: PC_PDB_2019 0x1407a6630
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    void operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    void operator+=(const NiPoint3& p) { x += p.x; y += p.y; z += p.z; }
    void operator*=(float scale) { x *= scale; y *= scale; z *= scale; }
};
struct Triangle {
    unsigned short vertex[3], edge[3];
    float height;
    unsigned int flags, cover;
};
struct BSNavmeshInfo;
struct BSNavmesh {
    virtual ~BSNavmesh();
    long refCount;
    NiPoint3* vertices;
    unsigned vertexCapacity, vertexAllocator, vertexCount;
    Triangle* triangles;
    BSNavmeshInfo* FUN_1424acdf0();
};
struct MeshPointer {
    BSNavmesh* mesh;
    MeshPointer() : mesh(0) {}
    void Release() {
        BSNavmesh* held = mesh;
        if (held && (_InterlockedExchangeAdd(&held->refCount, -1) - 1 == 0)) delete held;
    }
};
struct Filter { void* vtable; float minimum, maximum; unsigned char flags; };
Filter* FUN_14248c5c0(Filter*, unsigned char, float, float);
struct Location {
    NiPoint3 position;
    BSNavmeshInfo* info;
    void* cell;
    void* space;
    unsigned short triangle;
    bool FUN_142489fb0(Filter&);
    bool FUN_1424898f0(MeshPointer&, unsigned short&) const;
};
struct Request {
    void* vtable;
    long refCount;
    Location start;
    NiPoint3 startOffset;
    unsigned startFlags;
    void* startData;
    Location goal;
    NiPoint3 goalOffset, extents;
    float radius, height;
    void* actor;
    void* agent;
    void* pathingData;
    NiPoint3 heading;
    unsigned movement;
    float speed, tolerance;
    unsigned short restrictions, mode;
    unsigned char traversal;
};
struct TriLocation {
    BSNavmesh* mesh;
    unsigned short triangle;
    NiPoint3 position;
    void* context;
};
class BSScrapArrayAllocator { public: void* heap; void* data; unsigned capacity; };

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ReserveFunctor;
void FUN_141b10d00(unsigned*);
void FUN_141b10fc0(unsigned*);
void FUN_141b114b0(BSScrapArrayAllocator*);
bool FUN_141b10d50(unsigned*, const ReserveFunctor&, unsigned, unsigned);
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {

    ScrapArray() { heap = 0; data = 0; capacity = 0; FUN_141b10d00(&size); }
    void Reserve(unsigned elementSize) {
        size = 0;
        FUN_141b10d50(&size, ReserveFunctor(this), 32, elementSize);
    }
    void Clear() {
        if (data) { FUN_141b114b0(this); size = 0; }
        FUN_141b10fc0(&size);
    }
};
struct Lock {};
void FUN_142494ca0(Lock*);
void FUN_142494cd0(Lock*);
// Storage for the NavMeshSearchSLPoint object constructed and destroyed by the search routines.
typedef std::aligned_storage<0x200, 8>::type Search;
void FUN_14078d3c0(Search*, const Request&, const ScrapArray&, const ScrapArray&);
void FUN_14078d460(Search*);
bool FUN_14078d860(Search*, TriLocation&, TriLocation&, ScrapArray&, ScrapArray&);
struct VirtualNodes { unsigned FUN_14079af50(NiPoint3, const BSNavmeshInfo*); };
struct Solution {
    void* base;
    VirtualNodes nodes;
    void FUN_14249cb80(int,int);
    void AddNode(const NiPoint3& point, BSNavmesh* mesh) {
        const BSNavmeshInfo* info = mesh->FUN_1424acdf0();
        nodes.FUN_14079af50(point, info);
    }
};
struct Pathing {
    virtual ~Pathing();
    virtual void Update();
    virtual void Clear();
    virtual void GetLoadedMeshes(ScrapArray&);
    bool FUN_142492800(Request&, Solution&, const NiPoint3&, const NiPoint3&, const ScrapArray&, const ScrapArray&);
};
extern Pathing* DAT_1458ceb18;

bool FUN_1407a6630(Request* const& request, Solution* const& solution) {
    bool result = false;
    Filter filter;
    FUN_14248c5c0(&filter, request->traversal, 0.0f, 64.0f);
    if (request->start.FUN_142489fb0(filter)) {
        MeshPointer startMesh;
        unsigned short startTriangle = 0xffff;
        if (request->start.FUN_1424898f0(startMesh, startTriangle)) {
            TriLocation start;
            start.mesh = startMesh.mesh;
            start.triangle = startTriangle;
            NiPoint3 startPosition(request->start.position);
            if (request->goal.FUN_142489fb0(filter)) {
                MeshPointer goalMesh;
                unsigned short goalTriangle = 0xffff;
                if (request->goal.FUN_1424898f0(goalMesh, goalTriangle)) {
                    TriLocation goal;
                    goal.mesh = goalMesh.mesh;
                    goal.triangle = goalTriangle;
                    Lock lock;
                    FUN_142494ca0(&lock);
                    {
                        ScrapArray loaded;
                        DAT_1458ceb18->GetLoadedMeshes(loaded);
                        ScrapArray ignored;
                        Search search;
                        FUN_14078d3c0(&search, *request, loaded, ignored);
                        {
                            ScrapArray nodes;
                            nodes.Reserve(sizeof(TriLocation));
                            ScrapArray links;
                            links.Reserve(24);
                            if (FUN_14078d860(&search, start, goal, nodes, links)) {
                                TriLocation end = static_cast<TriLocation*>(nodes.data)[nodes.size - 1];
                                const Triangle& tri = end.mesh->triangles[end.triangle];
                                NiPoint3 endPosition(end.mesh->vertices[tri.vertex[0]]);
                                endPosition += end.mesh->vertices[tri.vertex[1]];
                                endPosition += end.mesh->vertices[tri.vertex[2]];
                                endPosition *= 0.333333f;
                                solution->AddNode(startPosition, start.mesh);
                                solution->AddNode(endPosition, end.mesh);
                                solution->FUN_14249cb80(0, 1);
                                result = DAT_1458ceb18->FUN_142492800(*request, *solution, startPosition, endPosition, nodes, links);
                            }
                            links.Clear();
                            nodes.Clear();
                        }
                        FUN_14078d460(&search);
                        ignored.Clear();
                        loaded.Clear();
                    }
                    FUN_142494cd0(&lock);
                }
                goalMesh.Release();
            }
        }
        startMesh.Release();
    }
    return result;
}
}   // namespace f4m_1407a6630

// @f4 0x1407a6b10
namespace f4m_1407a6b10 {
class PathingRequestSafeStraightLine;
class PathBuilderSafeStraightLine
{
public:
    class PathBuilderSafeStraightLinePath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a6b10

// @f4 0x1407a6c00
namespace f4m_1407a6c00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a6c00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407a6c00

// @f4 0x1407a6dc0
namespace f4m_1407a6dc0 {

class NiTexture;
template <class T> class NiPointer;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    enum ErrorCode { kErrorNone = 0 };

    template <class T> class EntryDB;
    template <class TTraits, class TDB> struct EntryDBTraits {
        struct CArgs {};
    };
    template <class TData, class TArgs> class Entry {};

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
        RHandleType() : pEntry(0) {}
    };
}

namespace BSTextureDB {
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs> TexEntry;
    typedef BSResource::RHandleType<TexEntry, BSResource::EntryDB<DBTraits> > TexHandle;

    BSResource::ErrorCode Request(const char* apName, TexHandle& arHandle, bool abA, bool abB,
        uint32_t auiA, uint32_t auiB, bool abC, bool abD, bool abE);
}

class TESWorldSpace {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual const char* GetEditorID();
};

class BGSTerrainManager {
public:
    uint64_t unk00;
    TESWorldSpace* pWorldSpace;
};

class BGSTerrainNode {
public:
    BGSTerrainManager* pManager;
};

extern "C" void FUN_1407cac80(char* apBuf, uint32_t auiBufLen, const char* apWorldName);
extern "C" void FUN_1407cacb0(char* apBuf, uint32_t auiBufLen, const char* apWorldName);

class BGSTerrainUtils {
public:
    static void BuildObjectSpecTextureAtlasFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName);
};

namespace BGSBtoDB {
    struct DBTraits {
        struct ArgsType {
            BGSTerrainNode* pNode;
            int32_t iCellX;
            int32_t iCellY;
            BSTextureDB::TexHandle Diffuse;
            BSTextureDB::TexHandle Normal;
            BSTextureDB::TexHandle Specular;

            ArgsType(BGSTerrainNode* apNode, short asCellX, short asCellY);
        };
    };
}

// src: PC_PDB_2019 0x1407a6dc0
BGSBtoDB::DBTraits::ArgsType::ArgsType(BGSTerrainNode* apNode, short asCellX, short asCellY)
    : pNode(apNode), iCellX(asCellX), iCellY(asCellY)
{
    TESWorldSpace* pWorld = apNode->pManager->pWorldSpace;
    char name[260];

    FUN_1407cac80(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Diffuse, true, false, 3, 0, false, true, false);
    FUN_1407cacb0(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Normal, true, false, 3, 0, false, false, false);
    BGSTerrainUtils::BuildObjectSpecTextureAtlasFileName(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Specular, true, false, 3, 0, false, false, false);
}
}   // namespace f4m_1407a6dc0

// @f4 0x1407a6f70
namespace f4m_1407a6f70 {
// Pointer-owning member whose move assignment releases any previous target.
struct OwnedHandle {
    void* object;
};

// Move assignment: the array descriptor is copied field by field, then the
// three owned handles are moved into place.
struct MoveTarget {
    void* data;
    uint32_t capacity;
    uint32_t size;
    OwnedHandle first;
    OwnedHandle second;
    OwnedHandle third;
};

void FUN_1407ab2b0(OwnedHandle* destination, OwnedHandle* source);

MoveTarget* FUN_1407a6f70(MoveTarget* self, MoveTarget* other)
{
    self->data = other->data;
    self->capacity = other->capacity;
    self->size = other->size;
    FUN_1407ab2b0(&self->first, &other->first);
    FUN_1407ab2b0(&self->second, &other->second);
    FUN_1407ab2b0(&self->third, &other->third);
    return self;
}
}   // namespace f4m_1407a6f70

// @f4 0x1407a6fd0
namespace f4m_1407a6fd0 {
uint64_t FUN_141c97460(uint64_t, uint8_t);

uint64_t FUN_1407a6fd0(uint64_t arg1)
{
    FUN_141c97460((arg1 + 16), 1);
    FUN_141c97460(arg1 + 0x18, 1);
    return FUN_141c97460(arg1 + 0x20, 1);
}
}   // namespace f4m_1407a6fd0
