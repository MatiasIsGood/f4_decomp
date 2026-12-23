// src/f4staging/f4blk_141bd0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bd6910
namespace f4m_141bd6910 {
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
class NiTriBasedGeomData : public NiObject {
protected:
    // NiTriBasedGeomData::NiTriBasedGeomData  // src: PC_PDB_2019 0x141bdb180
    NiTriBasedGeomData();
    uint8_t pad010[0x70];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData() : field080(0), field088(0), field090(0) {}
    static NiObject* CreateObject();

    uint16_t field080;  // src: reasoned (+0x80)
    uint8_t unk082;  // src: reasoned (not set by the constructor)
    uint8_t unk083;  // src: reasoned (not set by the constructor)
    uint32_t unk084;  // src: reasoned (not set by the constructor)
    void* field088;  // src: reasoned (+0x88)
    void* field090;  // src: reasoned (+0x90)
    uint64_t unk098;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd6910
NiObject* NiTriStripsData::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiTriStripsData), 0, false);
    if (memory) {
        return new (memory) NiTriStripsData;
    }
    return 0;
}
}   // namespace f4m_141bd6910

// @f4 0x141bd6ea0
namespace f4m_141bd6ea0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();
void NiFree(void* p);

struct SharedBlock_141bd6ea0
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

class NiTriStripsData;
SharedBlock_141bd6ea0* FUN_141b94eb0(NiTriStripsData* data) throw();
void FUN_141bc9a60(SharedBlock_141bd6ea0* block) throw();

class NiGeometryData_FUN_141bdb0e0
{
public:
    virtual ~NiGeometryData_FUN_141bdb0e0();

    char pad08[0x88 - 8];
    void* field88;                  // 0x88
    void* field90;                  // 0x90
};

// src: RTTI (class name)
class NiTriStripsData : public NiGeometryData_FUN_141bdb0e0
{
public:
    virtual ~NiTriStripsData();
};

static inline void ReleaseBlock(SharedBlock_141bd6ea0* block)
{
    if (--block->refCount == 0)
    {
        FUN_141bc9a60(block);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
    }
}

NiTriStripsData::~NiTriStripsData()
{
    if (FUN_141b94eb0(this))
    {
        ReleaseBlock(FUN_141b94eb0(this));
        ReleaseBlock(FUN_141b94eb0(this));
    }
    else
    {
        NiFree(field88);
        NiFree(field90);
    }
}
}   // namespace f4m_141bd6ea0
