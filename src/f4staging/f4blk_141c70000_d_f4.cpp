// src/f4staging/f4blk_141c70000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <float.h>

// @f4 0x141c7d070
namespace f4m_141c7d070 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticle = 0x3e
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiPSysData : public NiObject
{
protected:
    __declspec(nothrow) NiPSysData();

    unsigned char m_padding[0xb0 - 0x10];
};

class BSStripPSysData : public NiPSysData
{
public:
    __declspec(nothrow) BSStripPSysData()
        : pStripList(nullptr), fStartCapSize(0), fEndCapSize(0), fPointAge(0), usMaxPointCount(0), bDoZPrePass(false) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSStripPSysData* clone, NiCloningProcess& kCloning);

private:
    struct StripData;
    StripData* pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
    unsigned char m_padding[9];
};

// src: PC_PDB_2019 0x141c7d070
NiObject* BSStripPSysData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    BSStripPSysData* clone = new BSStripPSysData;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141c7d070

// @f4 0x141c7d530
namespace f4m_141c7d530 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiPSysData : public NiObject {
protected:
    // NiPSysData::NiPSysData  // src: PC_PDB_2019 0x141c645a0
    NiPSysData();
    uint8_t pad010[0xA0];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSStripPSysData : public NiPSysData {
public:
    BSStripPSysData() : field0b0(0), field0b8(0), field0c0(0.0f), field0c4(0), field0c6(0) {}
    static NiObject* CreateObject();

    void* field0b0;  // src: reasoned (+0xb0)
    void* field0b8;  // src: reasoned (+0xb8)
    float field0c0;  // src: reasoned (+0xc0)
    uint16_t field0c4;  // src: reasoned (+0xc4)
    uint8_t field0c6;  // src: reasoned (+0xc6)
    uint8_t unk0c7;  // src: reasoned (not set by the constructor)
    uint64_t unk0c8;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c7d530
NiObject* BSStripPSysData::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSStripPSysData), 0, false);
    if (memory) {
        return new (memory) BSStripPSysData;
    }
    return 0;
}
}   // namespace f4m_141c7d530

// @f4 0x141c7d600
namespace f4m_141c7d600 {
void* NiMalloc(size_t size);

class NiPSysData {
public:
    NiPSysData(unsigned short maxParticles, bool hasColors, bool hasRotationSpeeds);
    virtual ~NiPSysData();

private:
    unsigned char particleSystemData[0xa8];
};

class BSStripPSysData : public NiPSysData {
public:
    BSStripPSysData(unsigned short maxParticles, bool hasColors, unsigned short maxSegments,
                   float pointLifetime, float pointInterval, bool connectParticles);
    virtual ~BSStripPSysData();

private:
    struct StripPoint {
        unsigned char data[0xb8];
    };

    struct Strip {
        StripPoint* points;
        int firstPoint;
        int pointCount;
        int capacity;
        int lastPoint;
        int previousPointCount;
        float lastPointTime;
        float updateTime;
    };

    Strip* strips;
    float pointLifetime;
    float pointInterval;
    float elapsedTime;
    unsigned short pointsPerStrip;
    bool connectParticles;
};

// src: PC_PDB_2019 0x141c7d600
BSStripPSysData::BSStripPSysData(unsigned short maxParticles, bool hasColors, unsigned short maxSegments,
                               float pointLifetime, float pointInterval, bool connectParticles)
    : NiPSysData(maxParticles, hasColors, false), pointLifetime(pointLifetime), pointInterval(pointInterval),
      elapsedTime(0.0f), pointsPerStrip(maxSegments + 1), connectParticles(connectParticles)
{
    strips = static_cast<Strip*>(NiMalloc(maxParticles * sizeof(Strip)));
    for (unsigned short index = 0; index < maxParticles; ++index) {
        strips[index].points = static_cast<StripPoint*>(NiMalloc(pointsPerStrip * sizeof(StripPoint)));
        strips[index].firstPoint = 0;
        strips[index].pointCount = 0;
        strips[index].capacity = pointsPerStrip;
        strips[index].lastPointTime = -FLT_MAX;
        strips[index].lastPoint = -1;
        strips[index].previousPointCount = 0;
        strips[index].updateTime = 0.0f;
    }
}
}   // namespace f4m_141c7d600
