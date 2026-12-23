// src/f4staging/f4blk_142550000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142555020
namespace f4m_142555020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142554420(void*, int);

void* FUN_142555020(void* apArg1, int apArg2)
{
    FUN_142554420(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142555020

// @f4 0x142555080
namespace f4m_142555080 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class BSPathingRequest;
class BSPathingSolution;

template<class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw();
private:
    T* ptr;
};

class MovementMessagePathEvent : public MovementMessage {
public:
    virtual ~MovementMessagePathEvent();
    BSTSmartPointer<BSPathingRequest> request;
};

class MovementMessageNewPath : public MovementMessagePathEvent {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    virtual ~MovementMessageNewPath();
    BSTSmartPointer<BSPathingSolution> path;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142555080
MovementMessage* BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Create() const
{
    return new MovementMessageNewPath;
}
}   // namespace f4m_142555080

// @f4 0x1425550f0
namespace f4m_1425550f0 {
void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct MovementPathHandle {
    MovementPathHandle()
    {
        value = 0;
    }

    void* value;
};

class MovementMessage {
public:
    MovementMessage()
    {
        type = 0;
        agent = 0;
    }

    virtual void Slot0();

    uint32_t type;
    void* agent;
};

class MovementMessagePathComplete : public MovementMessage {
public:
    MovementMessagePathComplete()
    {
    }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
    }

    virtual void Slot1();

    MovementPathHandle path;
};

// Creates a path-complete movement message from the pool, or returns null when the allocation fails.
MovementMessagePathComplete* FUN_1425550f0()
{
    return new MovementMessagePathComplete;
}
}   // namespace f4m_1425550f0

// @f4 0x142555160
namespace f4m_142555160 {
// Creates a MovementMessagePathFailed message on the game heap.  src: RTTI (vtable name)

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void* FUN_141b0efd0(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class MovementMessage
{
public:
	MovementMessage() : unk08(0), unk10(0) {}

	virtual void Unk00() = 0;

	static void* operator new(size_t a_size)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		return DAT_1438cc980.FUN_141b0efd0(a_size, 0, false);
	}

	uint32_t unk08;  // 08
	uint64_t unk10;  // 10
};

struct PathPointer
{
	PathPointer() : ptr(0) {}

	void* ptr;  // 00
};

class MovementMessagePathFailed : public MovementMessage  // src: RTTI
{
public:
	MovementMessagePathFailed() {}

	virtual void Unk00();

	PathPointer unk18;  // 18
};

MovementMessagePathFailed* FUN_142555160()
{
	return new MovementMessagePathFailed();
}
}   // namespace f4m_142555160

// @f4 0x1425551d0
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425551d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_1425551d0(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1425551d0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x1425551f0
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425551f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_1425551f0(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1425551f0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142555210
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_142555210 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_142555210(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_142555210
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142555230
namespace f4m_142555230 {
extern int DAT_145ac6804;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142555230()
{
    if (DAT_145ac6804 == 0)
    {
        FUN_141b10470(&DAT_145ac6804, "MovementMessagePathFailed", 0, 0);
    }
    return DAT_145ac6804;
}
}   // namespace f4m_142555230

// @f4 0x142555270
namespace f4m_142555270 {
extern int DAT_145ac6800;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142555270()
{
    if (DAT_145ac6800 == 0)
    {
        FUN_141b10470(&DAT_145ac6800, "MovementMessagePathComplete", 0, 0);
    }
    return DAT_145ac6800;
}
}   // namespace f4m_142555270

// @f4 0x1425552b0
namespace f4m_1425552b0 {
extern int DAT_145ac6804;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1425552b0()
{
    if (DAT_145ac6804 == 0)
    {
        FUN_141b10470(&DAT_145ac6804, "MovementMessagePathFailed", 0, 0);
    }
    return DAT_145ac6804;
}
}   // namespace f4m_1425552b0

// @f4 0x1425552f0
namespace f4m_1425552f0 {
extern "C" uint64_t FUN_1424acdf0(uint64_t value);

struct Src_1425552f0 {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src_1425552f0* FUN_1425552f0(Src_1425552f0* out, Src_1425552f0* in)
{
    out->unk00 = FUN_1424acdf0(in->unk00);
    out->unk08 = in->unk08;
    return out;
}
}   // namespace f4m_1425552f0

// @f4 0x142555330
namespace f4m_142555330 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char DAT_143035ef0[];

struct FUN_142555330_Struct {
    uint32_t* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

extern "C" int FUN_142555330(FUN_142555330_Struct* self, char* buffer, uint32_t value)
{
    uint32_t* p = self->unk00;
    uint32_t nav;
    if (p != nullptr) {
        nav = *p;
    } else {
        nav = 0;
    }
    uint32_t vert = self->unk08;
    return FUN_1400431d0(buffer, value, DAT_143035ef0, nav, vert);
}
}   // namespace f4m_142555330

// @f4 0x142555370
namespace f4m_142555370 {
extern "C" uint64_t FUN_1424acdf0(uint64_t value);

struct Src_1425552f0 {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src_1425552f0* FUN_142555370(Src_1425552f0* out, Src_1425552f0* in)
{
    out->unk00 = FUN_1424acdf0(in->unk00);
    out->unk08 = in->unk08;
    return out;
}
}   // namespace f4m_142555370

// @f4 0x1425553b0
namespace f4m_1425553b0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct Location_1425553b0 {
    const uint32_t* navmesh;
    uint16_t triangle;
};

// Prints a navmesh triangle location as "(Nav <id>, Tri <index>)" into the buffer.
int FUN_1425553b0(const Location_1425553b0* location, char* buffer, uint32_t size)
{
    return FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u)", location->navmesh ? *location->navmesh : 0, location->triangle);
}
}   // namespace f4m_1425553b0

// @f4 0x1425553f0
namespace f4m_1425553f0 {
void* FUN_1424acdf0(void* navmesh);

// Copies a navmesh location: the navmesh through FUN_1424acdf0, the 16-bit index at +0x8 and the 32-bit value at +0x10.
char* FUN_1425553f0(char* target, const char* source)
{
    *reinterpret_cast<void**>(target) = FUN_1424acdf0(*reinterpret_cast<void* const*>(source));
    *reinterpret_cast<uint16_t*>(target + 8) = *reinterpret_cast<const uint16_t*>(source + 8);
    *reinterpret_cast<uint32_t*>(target + 0x10) = *reinterpret_cast<const uint32_t*>(source + 0x10);
    return target;
}
}   // namespace f4m_1425553f0

// @f4 0x142555430
namespace f4m_142555430 {
extern const char DAT_143035f20[];  // "(Nav 0x%08x, Tri %u, Edge %d)"

int FUN_1400431d0(char* apBuffer, unsigned __int64 aiSize, char* apFormat, ...);  // BSsprintf(char*,unsigned __int64,char*,...)  // src: F4SE address library

struct BSNavmeshInfo {  // src: PDB 1.10.155
    unsigned int NavMeshID;
};

struct BSNavmeshTriHandle {  // src: PDB 1.10.155
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {  // src: PDB 1.10.155
    int iEdgeIndex;
    void FUN_142555430(char* apBuffer, unsigned int aiSize);  // BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
};

// BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
void BSNavmeshEdgeHandle::FUN_142555430(char* apBuffer, unsigned int aiSize)
{
    unsigned int navMeshID = pNavMeshInfo != nullptr ? pNavMeshInfo->NavMeshID : 0;
    char* buffer = apBuffer;
    unsigned int bufferSize = aiSize;
    FUN_1400431d0(buffer, bufferSize, (char*)DAT_143035f20, navMeshID, usTriangle, iEdgeIndex);
}
}   // namespace f4m_142555430

// @f4 0x142555480
namespace f4m_142555480 {
extern "C" void* FUN_1424acdf0(void* self);

struct Src_142555480 {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Dst_142555480 {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Dst_142555480* FUN_142555480(Dst_142555480* dst, Src_142555480* src)
{
    dst->unk00 = FUN_1424acdf0(src->unk00);
    dst->unk08 = src->unk08;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk18 = src->unk18;
    return dst;
}
}   // namespace f4m_142555480

// @f4 0x1425554d0
namespace f4m_1425554d0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct NavForm_1425554d0 { uint32_t formID; };

struct NavLoc_1425554d0
{
    NavForm_1425554d0* nav;  // 0x00
    uint16_t tri;            // 0x08
    char pad[6];
    float x;                 // 0x10
    float y;                 // 0x14
    float z;                 // 0x18

    void FUN_1425554d0(char* buffer, uint32_t size);
};

void NavLoc_1425554d0::FUN_1425554d0(char* buffer, uint32_t size)
{
    uint32_t id = nav ? nav->formID : 0;
    FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u, (%g, %g, %g)", id, tri, x, y, z);
}
}   // namespace f4m_1425554d0

// @f4 0x142555540
namespace f4m_142555540 {
void* FUN_1424acdf0(void* source); // copies the shared data

// src: reasoned
struct Record_142555540
{
    Record_142555540(const Record_142555540& other);

    void*    shared; // 0x00
    uint16_t flags;  // 0x08
    uint8_t  unk0A[6];
    uint32_t a;      // 0x10
    uint32_t unk14;
    uint32_t b;      // 0x18
    uint32_t c;      // 0x1C
    uint32_t d;      // 0x20
};

// Copy constructor.
Record_142555540::Record_142555540(const Record_142555540& other)
{
    shared = FUN_1424acdf0(other.shared);
    flags = other.flags;
    a = other.a;
    b = other.b;
    c = other.c;
    d = other.d;
}
}   // namespace f4m_142555540

// @f4 0x142555590
namespace f4m_142555590 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct NavMeshInfo {
    uint32_t formID;
};

struct NavMeshEdge {
    void FUN_142555590(char* buffer, uint32_t size);

    NavMeshInfo* navMesh;
    uint16_t triangle;
    uint8_t unk0a[6];
    int32_t edge;
    uint32_t unk14;
    float x;
    float y;
    float z;
};

// Formats the edge for debug output.
void NavMeshEdge::FUN_142555590(char* buffer, uint32_t size) {
    uint32_t navID = navMesh ? navMesh->formID : 0;
    FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u, Edge %d, (%g, %g, %g))", navID, triangle, edge, x, y, z);
}
}   // namespace f4m_142555590

// @f4 0x142555620
namespace f4m_142555620 {
extern const float DAT_143845850;

class BSPathingLocation
{
public:
    BSPathingLocation();
    char pad00[0x30];
};

class BSPrecisionTimer
{
public:
    BSPrecisionTimer()
        : iStart(0)
        , iLimit(0)
    {
    }

    static long long GetTimer();
    long long iStart;
    long long iLimit;
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float afUpdateTime);
    virtual ~BSPathingSearchRayCast();

    BSPathingLocation StartLocation;
    BSPathingLocation GoalLocation;
    void* spRequest;
    char pad70[0x90 - 0x70];
    int iStackSize;
    int pad94;
    void* pHavokWorld;
    void* pPickData;
    BSPrecisionTimer UpdateTimer;
    float fMaxDrop;
    float fMaxStep;
    float fMaxJump;
};

// src: PC_PDB_2019 0x142555620
BSPathingSearchRayCast::BSPathingSearchRayCast(float afUpdateTime)
    : spRequest(0)
    , iStackSize(0)
    , pHavokWorld(0)
    , pPickData(0)
    , UpdateTimer()
    , fMaxDrop(256.0f)
    , fMaxStep(32.0f)
    , fMaxJump(0.0f)
{
    if (afUpdateTime >= 3.402823466e+38f)
    {
        return;
    }
    UpdateTimer.iStart = BSPrecisionTimer::GetTimer();
    UpdateTimer.iLimit = (long long)(DAT_143845850 * afUpdateTime);
}
}   // namespace f4m_142555620

// @f4 0x1425556d0
namespace f4m_1425556d0 {
uint64_t FUN_1424891c0(uint64_t);
class DispatchInterface1425556d0_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_143036138[];

uint64_t FUN_1425556d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_143036138);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (value2 == 0) {
        const uint64_t callResult1 = FUN_1424891c0(arg1 + 0x38);
        return FUN_1424891c0(arg1 + 0x8);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t callResult1 = FUN_1424891c0(arg1 + 0x38);
        return FUN_1424891c0(arg1 + 0x8);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1425556d0_2a*>(value2)->Invoke(1);
    FUN_1424891c0(arg1 + 0x38);
    return FUN_1424891c0(arg1 + 0x8);
}
}   // namespace f4m_1425556d0

// @f4 0x142555fb0
namespace f4m_142555fb0 {
typedef void* (*ResolveInstanceMethod)(void* source);

extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void* FUN_141b0efd0(void* allocator, size_t size, unsigned int alignment, bool aligned);
unsigned char* FUN_14001f760(void* storage);
void** FUN_142489a50(void* component);

// src: REASONED resolves the source instance and initializes its companion configuration.
bool InitializeCompanionConfiguration(unsigned char* owner) {
    unsigned char* component = *reinterpret_cast<unsigned char**>(owner + 0x68);
    void* source = *FUN_142489a50(component + 0x10);
    auto methods = *static_cast<ResolveInstanceMethod**>(source);
    void* instance = methods[7](source);
    *reinterpret_cast<void**>(owner + 0x98) = instance;
    if (!instance) {
        return false;
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = FUN_141b0efd0(DAT_1438cc980, 0xE0, 16, true);
    unsigned char* configuration = storage ? FUN_14001f760(storage) : nullptr;
    *reinterpret_cast<unsigned char**>(owner + 0xA0) = configuration;
    *reinterpret_cast<uint32_t*>(configuration + 0x0C) = 0x6002A;
    return true;
}
}   // namespace f4m_142555fb0
