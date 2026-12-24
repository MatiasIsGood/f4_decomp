// src/f4staging/f4blk_141c70000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"


// @f4 0x141c72120
namespace f4m_141c72120 {
struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e2a828;
void FUN_141b0f450(char* manager, int* state);
void* FUN_141b0efd0(char* manager, size_t size, unsigned int alignment, bool aligned);
void FUN_141c80240(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* FUN_141c72120()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e2a828;
        result = object;
    }
    return result;
}
}   // namespace f4m_141c72120

// @f4 0x141c724d0
namespace f4m_141c724d0 {
struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e2aa68;
void FUN_141b0f450(char* manager, int* state);
void* FUN_141b0efd0(char* manager, size_t size, unsigned int alignment, bool aligned);
void FUN_141c80240(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* FUN_141c724d0()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e2aa68;
        result = object;
    }
    return result;
}
}   // namespace f4m_141c724d0

// @f4 0x141c72980
namespace f4m_141c72980 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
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

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiPSysGravityFieldModifier : public NiObject {
public:
    // NiPSysGravityFieldModifier::NiPSysGravityFieldModifier  // src: modding community (Buffout 4 PDB)
    NiPSysGravityFieldModifier* FUN_141c72f70();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysGravityFieldModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x68, 0, false);  // sizeof(NiPSysGravityFieldModifier)
    if (memory) {
        return static_cast<NiPSysGravityFieldModifier*>(memory)->FUN_141c72f70();
    }
    return 0;
}
}   // namespace f4m_141c72980
