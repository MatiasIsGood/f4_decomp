// src/f4staging/f4blk_142520000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x142520350
namespace f4m_142520350 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_142520350 { uint32_t key; Entry_142520350* next; };

struct Table_142520350 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_142520350* sentinel;
    uint8_t pad18[0x8];
    Entry_142520350* entries;

    __forceinline Entry_142520350* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_142520350* result = 0;
        if (entries) {
            Entry_142520350* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_142520350 {
    uint8_t pad0[0x8];
    Table_142520350 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_142520350(Owner_142520350* table, uint32_t key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_142520350

// @f4 0x1425203f0
namespace f4m_1425203f0 {
struct BSNavmeshTriangle
{
    uint16_t auiVertices[3];
    uint16_t auiEdges[3];
    uint32_t uiUnk0C;
    uint32_t uiFlags10;
    uint8_t uiFlags14;
    uint8_t uiPad15[3];
};

struct BSNavmesh
{
    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
    uint64_t uiUnk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    uint16_t uiTriIndex;

    const BSNavmeshTriangle& GetTriangle() const
    {
        return pNavmesh->pTriangles[uiTriIndex];
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex;
};

namespace BSPathing
{
struct CheckLineOfSightFilter
{
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge) = 0;
};
}

struct CheckLineOfSightFilterMisc : BSPathing::CheckLineOfSightFilter
{
    bool bIsLargeCreature;

    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge);
};

// src: PC_PDB_2019 0x1425203f0
bool CheckLineOfSightFilterMisc::CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge)
{
    const BSNavmeshTriangle& rTri = hMatchingEdge.GetTriangle();
    if ((rTri.uiFlags14 & 4) == 0 &&
        (!bIsLargeCreature || (rTri.uiFlags14 & 1) == 0) &&
        (static_cast<uint8_t>(rTri.uiFlags10 >> 31) & 1) == 0 &&
        (rTri.uiFlags14 & 8) == 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425203f0

// @f4 0x142520440
namespace f4m_142520440 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d79dc0[];
}

void FUN_142520440(void* self)
{
    *(void**)self = DAT_142d79dc0;
}
}   // namespace f4m_142520440

// @f4 0x142520460
namespace f4m_142520460 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302e610[];
}

void FUN_142520460(void* self)
{
    *(void**)self = DAT_14302e610;
}
}   // namespace f4m_142520460

// @f4 0x142520480
namespace f4m_142520480 {
struct Log_142520480 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 0.
void FUN_142520480(Log_142520480* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(0, format, arguments);
}
}   // namespace f4m_142520480

// @f4 0x1425204b0
namespace f4m_1425204b0 {
struct Log_1425204b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 1.
void FUN_1425204b0(Log_1425204b0* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(1, format, arguments);
}
}   // namespace f4m_1425204b0

// @f4 0x1425204f0
namespace f4m_1425204f0 {
struct Log_1425204f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 2.
void FUN_1425204f0(Log_1425204f0* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(2, format, arguments);
}
}   // namespace f4m_1425204f0

// @f4 0x142520530
namespace f4m_142520530 {
struct Log_142520530 {
    virtual void Unused0();
    virtual void Print(void* channel, uint32_t level, const char* format, va_list arguments);
};

// Formats a message on the given channel with the log's second virtual function at level 0.
void FUN_142520530(Log_142520530* log, void* channel, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(channel, 0, format, arguments);
}
}   // namespace f4m_142520530

// @f4 0x142520570
namespace f4m_142520570 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302e610[];
}

void FUN_142520570(void* self)
{
    *(void**)self = DAT_14302e610;
}
}   // namespace f4m_142520570

// @f4 0x142520590
namespace f4m_142520590 {
class NullPathBuilderTracker;

void FUN_142520590(NullPathBuilderTracker*)
{
}
}   // namespace f4m_142520590

// @f4 0x1425205a0
namespace f4m_1425205a0 {
class NullPathBuilderTracker;

void FUN_1425205a0(NullPathBuilderTracker*)
{
}
}   // namespace f4m_1425205a0

// @f4 0x1425205b0
namespace f4m_1425205b0 {
class NullPathBuilderTracker;

void FUN_1425205b0(NullPathBuilderTracker*)
{
}
}   // namespace f4m_1425205b0

// @f4 0x1425205c0
namespace f4m_1425205c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BSPathBuilder;
struct Object2_1425205c0;
struct Object3_1425205c0;
struct Object4_1425205c0;
struct Object5_1425205c0;
struct Object6_1425205c0;

struct BSPathBuilder
{
    BSPathBuilder(Object2_1425205c0* aspRequest, Object4_1425205c0* aspSolution);
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    Object6_1425205c0* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2_1425205c0
{
    Object3_1425205c0* m0; // +0x0
};

struct Object3_1425205c0
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4_1425205c0
{
    Object5_1425205c0* m0; // +0x0
};

struct Object5_1425205c0
{
    int m0; // +0x0
};

struct Object6_1425205c0
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x47];
    unsigned char m58; // +0x58
};


extern int DAT_1438cce00;
extern unsigned char DAT_143031288[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void* FUN_141b0f450(void*, void*);
void* FUN_142488da0(void*, void*, void*);
void* FUN_1424891f0(void*, void*);
void* FUN_14248a7f0(void*);
void* FUN_14248aa70(void*);

// src: PC_PDB_2019 0x1425205c0
BSPathBuilder::BSPathBuilder(Object2_1425205c0* aspRequest, Object4_1425205c0* aspSolution)
{
    this->m0 = DAT_143031288;
    FUN_142488da0(&this->m8, aspRequest, aspSolution);
    this->m38 = (Object6_1425205c0*)aspRequest->m0;
    if (aspRequest->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspRequest->m0->m8);
    }
    this->m40 = aspSolution->m0;
    if (aspSolution->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspSolution->m0->m0);
    }
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = FUN_141b0e470(DAT_1438cc980);
    Object6_1425205c0* value6 = this->m38;
    this->m50 = 0;
    this->m48 = result3;
    FUN_14248aa70(&value6->m10);
    FUN_14248aa70(&this->m38->m58);
    FUN_1424891f0(&this->m8, &this->m38->m10);
    FUN_14248a7f0(&this->m8);
}
}   // namespace f4m_1425205c0

// @f4 0x1425206a0
namespace f4m_1425206a0 {
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_1424891c0(void* self);
extern "C" void* DAT_143031288;
extern "C" void* DAT_142d79dc0;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1425206a0 {
    volatile long refCount;
};

struct RefCounted2_1425206a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1425206a0 {
    void* vtable;
    uint8_t unk08[0x30];
    void* unk38;
    void* unk40;
};

extern "C" void FUN_1425206a0(Cls_1425206a0* self)
{
    void* rsi = self->unk40;
    self->vtable = &DAT_143031288;
    if (rsi != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1425206a0*>(rsi)->refCount) == 0) {
            FUN_14249c4f0(rsi);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rsi, false);
        }
    }
    void* rcx = self->unk38;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted2_1425206a0*>(rcx)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    FUN_1424891c0(&self->unk08);
    self->vtable = &DAT_142d79dc0;
}
}   // namespace f4m_1425206a0

// @f4 0x142520bf0
namespace f4m_142520bf0 {
class BSPathBuilder;

bool FUN_142520bf0(const BSPathBuilder*)
{
    return true;
}
}   // namespace f4m_142520bf0

// @f4 0x142520c00
namespace f4m_142520c00 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class MovementMessage;
class ScrapHeap;
class IPathBuilderTracker;
template<class T> class BSTArray;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arOther) throw();
    ~BSPathingLocation() throw();
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    void SetLocation(BSPathingLocation& arLocation) throw();
};
template<class T, unsigned N> class BSTSmallArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T* heap;
        char storage[N * sizeof(T)];
    };
public:
    BSTArrayBase count;
    T& operator[](unsigned i) { return (local ? reinterpret_cast<T*>(storage) : heap)[i]; }
};
class BSPathingNode;
class BSPathingNodeArray {
public:
    void* data;
    unsigned capacity, pad;
    unsigned size;
};
class BSPathingSolution {
public:
    unsigned refCount;
    BSTSmallArray<BSVirtualPathingNode,2> VirtualPathingNodes;
    unsigned uiCurrentVirtualNode;
    int iLastLoadedNode;
    BSPathingNodeArray DetailedPathNodes;
    unsigned pad;
    bool bComplete;
    void ClearCurrentDetailedPath() throw();
};
IPathBuilderTracker& FUN_1424c2a60(BSPathingRequest*) throw();
IPathBuilderTracker& FUN_1424c3d40() throw();
void FUN_142520480(IPathBuilderTracker*, const char*, ...) throw();
extern const char DAT_143031560[];
void FUN_1424a3b40(void* self, unsigned aiIndex, unsigned aiHowMany) throw();

namespace BSPathing {
enum UPDATE_DETAILED_PATH_RESULT { UDPR_FAILED = -1, UDPR_NO_CHANGE = 0, UDPR_CLEARED = 1, UDPR_BUILT = 2 };
}

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};
class BSPathBuilder : public IPathBuilder {
    BSPathingLocation StartLocation;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;

    IPathBuilderTracker& GetLog() const { return spRequest ? FUN_1424c2a60(spRequest) : FUN_1424c3d40(); }
    bool FindLoadedNodeIndices(unsigned aiFirstHighLevelNode, int& arFirstLoadedNodeIndex, int& arLastLoadedNodeIndex) throw();
    bool BuildDetailedPathForLoadedVirtualNodes() throw();
    bool BuildDetailedPath(unsigned aiFirstHighLevelNode) throw();
public:
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateDetailedPath(unsigned aiCurrentVirtualNodeIndex, const NiPoint3& aCurrentActorLocation);
};

// src: PC_PDB_2019 0x142520c00
BSPathing::UPDATE_DETAILED_PATH_RESULT BSPathBuilder::UpdateDetailedPath(unsigned aiCurrentVirtualNodeIndex, const NiPoint3& aCurrentActorLocation) {
    unsigned numNodes = spSolution->VirtualPathingNodes.count.size;
    FUN_142520480(&GetLog(), DAT_143031560, aiCurrentVirtualNodeIndex, numNodes - 1);
    int inewFirstLoadedNodeIndex = -1;
    int inewLastLoadedNodeIndex = -1;
    if (!FindLoadedNodeIndices(aiCurrentVirtualNodeIndex, inewFirstLoadedNodeIndex, inewLastLoadedNodeIndex)) {
        if (spSolution->DetailedPathNodes.size == 0)
            return BSPathing::UDPR_NO_CHANGE;
        spSolution->ClearCurrentDetailedPath();
        return BSPathing::UDPR_CLEARED;
    }
    if (spSolution->DetailedPathNodes.size > 0) {
        const int iLastLoaded = inewLastLoadedNodeIndex;
        if (spSolution->iLastLoadedNode >= iLastLoaded)
            return BSPathing::UDPR_NO_CHANGE;
        spSolution->uiCurrentVirtualNode = aiCurrentVirtualNodeIndex;
        BSPathingLocation actorLocation(aCurrentActorLocation, spSolution->VirtualPathingNodes[aiCurrentVirtualNodeIndex].Location);
        spSolution->VirtualPathingNodes[aiCurrentVirtualNodeIndex].SetLocation(actorLocation);
        unsigned numDetailed = spSolution->DetailedPathNodes.size;
        FUN_1424a3b40(&spSolution->DetailedPathNodes, numDetailed - 1, 1);
        spSolution->iLastLoadedNode = iLastLoaded;
        bPathUpdate = true;
        if (!BuildDetailedPathForLoadedVirtualNodes() || spSolution->bComplete)
            return BSPathing::UDPR_FAILED;
        FUN_1424a3b40(&spSolution->DetailedPathNodes, numDetailed - 1, 1);
    }
    else if (!BuildDetailedPath(aiCurrentVirtualNodeIndex))
        return BSPathing::UDPR_FAILED;
    return BSPathing::UDPR_BUILT;
}
}   // namespace f4m_142520c00

// @f4 0x142520dd0
namespace f4m_142520dd0 {
void FUN_1407a3f40(void* target);

// Calls FUN_1407a3f40 on the object's pointer at offset 0x40 and returns 1.
uint32_t FUN_142520dd0(char* object)
{
    FUN_1407a3f40(*reinterpret_cast<void**>(object + 0x40));
    return 1;
}
}   // namespace f4m_142520dd0

// @f4 0x142520df0
namespace f4m_142520df0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x4];
    void* m10;
    uint8_t pad18[0x68];
    unsigned int m80;
};

void FUN_14248aa70(void*);
void FUN_1424fb9d0(void*);
unsigned char FUN_142522350(void*, int, void*, void*);
unsigned char FUN_142522500(void*, int);

int FUN_142520df0(Object* apArg1, int apArg2)
{
    int tmp;
    int tmp2;
    tmp2 = -1;
    tmp = -1;
    if ((FUN_142522350(apArg1, apArg2, &tmp2, &tmp)) == 0)
    {
        return 0;
    }
    Object2* value = apArg1->m40;
    int value5 = 0;
    int cur2 = 0;
    if (value->m80 > (unsigned int)cur2)
    {
        do
        {
            void* value4;
            if ((value->m8 & 0x80000000) != 0)
            {
                value4 = (uint8_t*)value + 0x10;
            }
            else
            {
                value4 = value->m10;
            }
            FUN_14248aa70((uint8_t*)value4 + (((unsigned __int64)(unsigned int)cur2) * 0x38));
            value = apArg1->m40;
            cur2 = cur2 + 1;
        } while ((unsigned int)cur2 < value->m80);
    }
    int value10 = tmp2;
    int value11 = tmp;
    if (tmp2 <= tmp)
    {
        int value6 = tmp2;
        int value7 = tmp;
        int cur3 = value6;
        do
        {
            void* value9;
            if ((apArg1->m40->m8 & 0x80000000) != 0)
            {
                value9 = &apArg1->m40->m10;
            }
            else
            {
                value9 = apArg1->m40->m10;
            }
            FUN_1424fb9d0((uint8_t*)value9 + (((unsigned __int64)(unsigned int)cur3) * 0x38));
            cur3 = cur3 + 1;
        } while ((cur3) <= value7);
        value10 = cur3;
        value11 = value7;
    }
    return ((FUN_142522500(apArg1, apArg2)) == 0 ? -1 : 2);
}
}   // namespace f4m_142520df0
