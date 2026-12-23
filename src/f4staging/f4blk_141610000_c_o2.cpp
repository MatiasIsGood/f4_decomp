// src/f4staging/f4blk_141610000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x14161c070
namespace f4m_14161c070 {
class hkbStateMachine;
struct BSFixedString;

struct BSMovementDataChangedEvent
{
    char data[8];
};

struct PushediStateInfo
{
    const hkbStateMachine* pMachine;
    int iStateToSet;
    int iPriority;
};

struct StateQueueEntry
{
    int first;
    PushediStateInfo second;
};

struct StateQueue
{
    uint32_t flags;
    union
    {
        void* data_;
        char inlineBuffer[24];
    };
    uint32_t size;
};

class BShkbAnimationGraph
{
public:
    char pad0[0x300];
    StateQueue iStateQueueA;
    char pad328[0x3c3 - 0x328];
    bool bIsInLoad;

    void PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine);
};

extern BSFixedString DAT_145b02d00;

extern "C" void FUN_1416443d0(StateQueue* array, uint32_t index, uint32_t count);
extern "C" bool FUN_14162e7e0(BShkbAnimationGraph* graph, const BSFixedString& name, int value);
extern "C" void FUN_141642930(void* source, const BSMovementDataChangedEvent& event);


// src: PC_PDB_2019 0x14161c070
void BShkbAnimationGraph::PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine)
{
    if (iStateQueueA.size > 0)
    {
        StateQueue* queue = &iStateQueueA;
        StateQueueEntry* entries = (queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_;
        int oldState = entries[0].second.iStateToSet;
        uint32_t found = 0xffffffff;
        uint32_t index = 0;

        while (index < queue->size && found == 0xffffffff)
        {
            StateQueueEntry* entry = ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_) + index;
            if (entry->first == aiPriority && entry->second.iStateToSet == aiiStateToSet && entry->second.pMachine == &arStateMachine)
                found = index;
            ++index;
        }

        if (found != 0xffffffff)
            FUN_1416443d0(queue, found, 1);

        bool notify = false;
        if (iStateQueueA.size > 0)
        {
            if (oldState == ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet)
                return;
            FUN_14162e7e0(this, DAT_145b02d00, ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet);
            notify = true;
        }
        else
        {
            FUN_14162e7e0(this, DAT_145b02d00, 0);
            notify = oldState != 0;
        }

        if (notify && !bIsInLoad)
        {
            BSMovementDataChangedEvent event;
            FUN_141642930((uint8_t*)this + 0xc0, event);
        }
    }
}
}   // namespace f4m_14161c070

// @f4 0x14161c410
namespace f4m_14161c410 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x267];
    unsigned char m328; // +0x328
    uint8_t pad329[0x1f];
    int m348; // +0x348
    uint8_t pad34c[0x77];
    unsigned char m3c3; // +0x3c3
};

struct StackObj28
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414a5bd0(void*, void*, void*);
unsigned char FUN_14161eb80(void*, void*, void*, void*);
void FUN_14163c150(void*, void*);
void FUN_141642930(void*, void*);
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);

void FUN_14161c410(Object* apArg1, void* apArg2, void* apArg3)
{
    unsigned char tmp[8];
    StackObj28 tmp2;
    int tmp3;
    FUN_1414a5bd0(tmp, apArg2, apArg3);
    FUN_141b41ca0(&tmp2);
    tmp2.m8 = 1;
    if ((FUN_14161eb80(apArg1, apArg2, apArg3, tmp)) != 0)
    {
        if (apArg1->m348 == 0)
        {
            tmp2.m8 = 0;
            FUN_14163c150(&apArg1->m328, tmp);
        }
        else
        {
            if (apArg1->m3c3 == 0)
            {
                FUN_141642930(&apArg1->mc0, &tmp3);
            }
        }
    }
    FUN_141b41e60(&tmp2);
}
}   // namespace f4m_14161c410

// @f4 0x14161c4c0
namespace f4m_14161c4c0 {
void FUN_141b41ed0(void* destination, void* source);

struct Object
{
    uint8_t unknown000[0x328];
    uint32_t flags;
    uint8_t unknown32c[0x4];
    void* first;
    void* second;
    uint8_t unknown340[0x8];
    uint32_t count;
};

bool FUN_14161c4c0(Object* object, void* out, void* destination)
{
    bool active = object->count != 0;
    if (active)
    {
        void* source = (object->flags & 0x80000000) != 0 ? &object->first : object->first;
        *static_cast<void**>(out) = *static_cast<void**>(source);
        void* next = static_cast<uint8_t*>(source) + 8;
        FUN_141b41ed0(destination, next);
    }
    return active;
}
}   // namespace f4m_14161c4c0

// @f4 0x14161c520
namespace f4m_14161c520 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern float DAT_146542c2c;
extern uint32_t DAT_145b02960;

struct Object_14161c520 {
    uint32_t unk00;             
    int32_t refCount;           
    uint8_t unk08[0x30];        
    float duration;             
    uint8_t flags;              
    uint8_t unk3d[3];           
};

struct GeneratorOutput_14161c520 {
    Object_14161c520* object; 
    uint8_t flag;               
};

inline bool IsOutputValid_14161c520(GeneratorOutput_14161c520* output)
{
    Object_14161c520* object = output->object;
    if (object->refCount <= 2)
        return false;
    if (object->flags & 0x10)
        return false;
    return !(0.0f >= object->duration);
}

struct HkbCharacter_14161c520 {
    uint8_t unk00[8];        
};

struct PhysicsWorld_14161c520 {
    uint8_t unk00[0x30];     
    void* physicsInterface;  
};

struct ScratchResult_14161c520 {
    void* ptr;               
    uint8_t flag;            
};

struct HkbContext_14161c520 {
    uint8_t unk00[0x60];     
};

struct Graph_14161c520 {
    uint8_t unk000[0x1c8];                    
    HkbCharacter_14161c520 characterInstance; 
    uint8_t unk1d0[0x38];                     
    void* ragdollDriver;                      
    uint8_t unk210[0x168];                    
    void* behaviorGraph;                      
    uint8_t unk380[0x10];                     
    GeneratorOutput_14161c520* pOutput;       
    GeneratorOutput_14161c520* pLastOutput;   
    uint8_t unk3a0[0xc];                      
    float currentWeight;                      
    uint8_t unk3b0[8];                        
    PhysicsWorld_14161c520* physicsWorld;     
};

struct ThreadStorage_14161c520 {
    uint8_t unk00[0x58];     
    void* allocator;         
};

struct Heap_14161c520;
void FUN_141b0f450(void*,void*);
Heap_14161c520* FUN_141b0e470(uint64_t* heap);
void FUN_141b14580(Heap_14161c520* heap, void* ptr);
void FUN_141720530(HkbContext_14161c520* context, HkbCharacter_14161c520* character, void* physicsInterface, void* attachmentManager);
void FUN_141632ef0(ScratchResult_14161c520* result, HkbCharacter_14161c520* character, void* behaviorGraph, void* workingMemory);
uint16_t FUN_14161e410(Graph_14161c520* graph, float weight, GeneratorOutput_14161c520& output, uint16_t index);
void FUN_1416fde80(void* driver, float weight, const HkbContext_14161c520& context, GeneratorOutput_14161c520& output);
void FUN_1414aea50(void* allocator, void* ptr);
void FUN_1417205b0(HkbContext_14161c520* context);


// src: PC_PDB_2019 0x14161c520
void FUN_14161c520(Graph_14161c520* graph, void* workingMemory)
{
    PhysicsWorld_14161c520* physicsWorld = graph->physicsWorld;
    if (!physicsWorld)
        return;

    GeneratorOutput_14161c520* output = graph->pOutput;
    if (!output || !IsOutputValid_14161c520(output))
        return;

    GeneratorOutput_14161c520 blendedOutput;
    ScratchResult_14161c520 scratch;
    HkbContext_14161c520 context;

    FUN_141720530(&context, &graph->characterInstance, physicsWorld->physicsInterface, 0);
    FUN_141632ef0(&scratch, &graph->characterInstance, graph->behaviorGraph, workingMemory);

    GeneratorOutput_14161c520* lastOutput = graph->pLastOutput;
    void* scratchPtr = scratch.ptr;
    blendedOutput.object = (Object_14161c520 *)(scratchPtr);
    blendedOutput.flag = 0;

    GeneratorOutput_14161c520* selected = output;
    if (lastOutput && graph->pOutput && IsOutputValid_14161c520(lastOutput) && IsOutputValid_14161c520(graph->pOutput)) {
        FUN_14161e410(graph, graph->currentWeight, blendedOutput, 0xffff);
        selected = &blendedOutput;
    }

    FUN_1416fde80(graph->ragdollDriver, DAT_146542c2c, context, *selected);

    if (blendedOutput.flag) {
        void* held = blendedOutput.object;
        void* allocator = ((ThreadStorage_14161c520*)TlsGetValue(DAT_145b02960))->allocator;
        FUN_1414aea50(allocator, held);
    }

    if (!scratch.flag) {
        if ((*reinterpret_cast<int*>(&DAT_1438cce00)) != 2)
            FUN_141b0f450((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), (void*)(reinterpret_cast<int*>(&DAT_1438cce00)));
        Heap_14161c520* heap =FUN_141b0e470(reinterpret_cast<uint64_t*>(&DAT_1438cc980));
        FUN_141b14580(heap, scratchPtr);
    }

    FUN_1417205b0(&context);
}
}   // namespace f4m_14161c520

// @f4 0x14161ca20
namespace f4m_14161ca20 {
struct Object;
struct Type1_208;

struct Object
{
	char pad00[0x208];
	Type1_208* p208;
};

struct Type1_208
{
	char pad00[0x1e];
	unsigned char u1e;
};

void FUN_14161cd70();

void FUN_14161ca20(Object* apThis)
{
	FUN_14161cd70();
	Type1_208* v0 = apThis->p208;
	apThis->p208->u1e = 0;
}
}   // namespace f4m_14161ca20

// @f4 0x14161ccd0
namespace f4m_14161ccd0 {
uint64_t FUN_14161d9a0(uint64_t, uint32_t, uint32_t);
class DispatchInterface14161ccd0_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141704940(uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t FUN_14161d3a0(uint64_t, uint64_t);

uint64_t FUN_14161ccd0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(value141);
        *reinterpret_cast<uint32_t*>(value211 + 0x38) = 0x3f800000;
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        FUN_14161d3a0(arg1, value311);
    }
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(arg1 + 0x3c0);
    FUN_14161d9a0(arg1, static_cast<uint32_t>(value431), 0);
    const uint64_t callResult671 = reinterpret_cast<DispatchInterface14161ccd0_43*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult671) != 0) {
        return callResult671;
    } else {
        const uint16_t value771 = *reinterpret_cast<const uint16_t*>(arg1 + 0x3c0);
        if (static_cast<uint16_t>(static_cast<uint32_t>(value771)) == 0) {
            return callResult671;
        } else {
            const uint64_t value891 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1f8);
            const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value891);
            const int16_t value1171 = *reinterpret_cast<const int16_t*>(value1071 + 0x34);
            return FUN_141704940((static_cast<uint64_t>(static_cast<int64_t>(value1171)) + value1071), arg1 + 0x2a0, static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value771))), arg1 + 0x360);
        }
    }
}
}   // namespace f4m_14161ccd0
