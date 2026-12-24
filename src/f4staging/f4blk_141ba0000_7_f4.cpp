// src/f4staging/f4blk_141ba0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x141ba71e0
namespace f4m_141ba71e0 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Array{char fields[0x12];unsigned short count;void FUN_140137090(unsigned short);};
struct Object_FUN_141ba7570{char fields[0x140];unsigned short flags;unsigned value;char rest[8];Array children;char tail[0xc];Object_FUN_141ba7570();static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,16,true);}void FUN_141b984c0(Object_FUN_141ba7570*,void*);Object_FUN_141ba7570* FUN_141ba71e0(void*);};
Object_FUN_141ba7570* Object_FUN_141ba7570::FUN_141ba71e0(void* clone){Context context(0x3b);Object_FUN_141ba7570* result=new Object_FUN_141ba7570;result->children.FUN_140137090(children.count);FUN_141b984c0(result,clone);result->flags=flags;result->value=value;return result;}
}   // namespace f4m_141ba71e0

// @f4 0x141ba74e0
namespace f4m_141ba74e0 {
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
class NiSwitchNode : public NiObject {
public:
    // NiSwitchNode::NiSwitchNode  // src: modding community (Buffout 4 PDB)
    NiSwitchNode* FUN_141ba7570();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiSwitchNode::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x170, 0x10, true);  // sizeof(NiSwitchNode)
    if (memory) {
        return static_cast<NiSwitchNode*>(memory)->FUN_141ba7570();
    }
    return 0;
}
}   // namespace f4m_141ba74e0

// @f4 0x141ba76c0
namespace f4m_141ba76c0 {
class NiAVObject;
template <class T> class NiPointer;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T> class NiPointer
{
public:
    T* object;

    ~NiPointer()
    {
        T* current = object;
        if (current != 0)
        {
            long remainingReferences = _InterlockedDecrement(&current->refCount);
            if (remainingReferences == 0)
                current->DeleteThis();
        }
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = object;
        T* incoming = other.object;
        if (previous != incoming)
        {
            T* assigned = incoming;
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            object = assigned;
            if (previous != 0)
            {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->DeleteThis();
            }
        }
        return *this;
    }
};

class NiSwitchNode
{
public:
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result);

private:
    unsigned char inheritedSceneData[0x120];
    NiAVObject** children;
    unsigned short childCapacity;
    unsigned short childCount;
    unsigned short childrenInUse;
    unsigned short childGrowth;
    uint64_t childManagement;
    uint16_t flags;
    int activeIndex;
    float savedTime;
    unsigned int revision;
    void* revisionArrayType;
    unsigned int* childRevIds;         // src: PDB 1.10.155 m_kChildRevID
    unsigned short revCapacity;
    unsigned short revCount;
    unsigned short revUsed;
};

void FUN_141b98ba0(NiSwitchNode* node, NiAVObject* child, NiPointer<NiAVObject>* result);

// src: PC_PDB_2019 0x141ba76c0
void NiSwitchNode::DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result)
{
    NiPointer<NiAVObject> spObject;
    revision = 1;
    unsigned int count = childCount;
    unsigned int index = 0;
    if (count != 0)
    {
        NiAVObject** entries = children;
        do
        {
            if (child == entries[index])
            {
                if (index < revCount)
                {
                    unsigned int oldRev = childRevIds[index];
                    childRevIds[index] = 0;
                    if (oldRev != 0)
                        --revUsed;
                    const unsigned int last = static_cast<unsigned short>(revCount - 1);
                    if (index == last)
                        revCount = last;
                }
                break;
            }
        } while (++index < count);
    }
    spObject.object = 0;
    FUN_141b98ba0(this, child, &spObject);

    const unsigned int active = static_cast<unsigned int>(activeIndex);
    if (static_cast<int>(active) > -1)
    {
        if (static_cast<int>(active) >= childCount || children[active] == 0)
            activeIndex = -1;
    }

    result = spObject;
}
}   // namespace f4m_141ba76c0
