// src/f4staging/f4blk_141dd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dd0000
namespace f4m_141dd0000 {
// src: PC_PDB_2019 0x141dd0000
class hclListener {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void notifyA(void* out, const void* in);
    virtual void v5();
    virtual void notifyB(void* out, const void* in);
};

struct ItemA { int key; char v[12]; };
struct ItemB { int key; char pad[4]; char v[24]; };
struct hclEntry {
    char pad0[0x28];
    ItemA* dataA;
    int countA;
    char pad1[4];
    ItemB* dataB;
    int countB;
};

struct hclTable {
    char pad[0x58];
    hclEntry** entries;
};

struct hclInstance {
    char pad0[0x10];
    hclTable* table;
    int index;
    char pad1[0x30 - 0x1c];
    hclListener** listenersA;
    char pad2[8];
    hclListener** listenersB;
};

class hclWorld {
public:
    char pad0[0x10];
    hclInstance** instances;
    int numInstances;
    void triggerPreStepNotifications() const;
};

void hclWorld::triggerPreStepNotifications() const
{
    char outA[8];
    char outB[8];
    for (int i = 0; i < numInstances; i++) {
        hclInstance* inst = instances[i];
        hclEntry* e = inst->table->entries[inst->index];
        for (int j = 0; j < e->countA; j++) {
            inst->listenersA[e->dataA[j].key]->notifyB(outA, e->dataA[j].v);
        }
        for (int j = 0; j < e->countB; j++) {
            inst->listenersB[e->dataB[j].key]->notifyA(outB, e->dataB[j].v);
        }
    }
}
}   // namespace f4m_141dd0000

// @f4 0x141dd0120
namespace f4m_141dd0120 {
// src: PC_PDB_2019 0x141dd0120
// hclWorld::triggerPostStepNotifications
// Forwards a post-step notification from the active state of every cloth instance
// to that instance's actions and to its world listeners.

struct hkReferencedObject {
    void* m_vtable;
    int m_referenceCount;
    int m_padding;
};

struct hclAction;
struct hclWorldListener;
struct hclClothState;

// The table that owns the cloth states of one instance.
struct hclClothStateTable {
    char m_padding[0x58];
    hclClothState* const* m_states;
};

struct hclClothInstance : hkReferencedObject {
    hclClothStateTable* m_stateTable;          // 0x10
    int m_stateIndex;                          // 0x18
    int m_padding0;                            // 0x1c
    char m_padding1[0x10];                     // 0x20
    hclAction* const* m_actions;               // 0x30
    char m_padding2[0x8];                      // 0x38
    hclWorldListener* const* m_listeners;      // 0x40
};

struct hclClothInstanceArray {
    hclClothInstance* const* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclWorld : hkReferencedObject {
    hclClothInstanceArray m_clothInstances;    // 0x10

    void triggerPostStepNotifications() const;
};

// One entry of a state's action list: an index into the instance's action array.
struct hclActionIndex {
    int m_index;
    int m_padding[3];
};

// One entry of a state's listener list: an index into the instance's listener array.
struct hclListenerIndex {
    int m_index;
    int m_padding[7];
};

struct hclClothState {
    char m_padding0[0x28];
    hclActionIndex const* m_actionIndices;     // 0x28
    int m_numActionIndices;                    // 0x30
    int m_padding1;                            // 0x34
    hclListenerIndex const* m_listenerIndices; // 0x38
    int m_numListenerIndices;                  // 0x40
    int m_padding2;                            // 0x44
};

struct hclAction {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void postStep(void* result);       // vtable slot 7, 0x38
    virtual ~hclAction();
};

struct hclWorldListener {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void postStep(void* result);       // vtable slot 5, 0x28
    virtual ~hclWorldListener();
};

void hclWorld::triggerPostStepNotifications() const
{
    for (int i = 0; i < m_clothInstances.m_size; ++i)
    {
        const hclClothInstance* instance = m_clothInstances.m_data[i];
        const hclClothState* state = instance->m_stateTable->m_states[instance->m_stateIndex];
        for (int a = 0; a < state->m_numActionIndices; ++a)
        {
            char result;
            instance->m_actions[state->m_actionIndices[a].m_index]->postStep(&result);
        }
        for (int b = 0; b < state->m_numListenerIndices; ++b)
        {
            char result;
            instance->m_listeners[state->m_listenerIndices[b].m_index]->postStep(&result);
        }
    }
}
}   // namespace f4m_141dd0120

// @f4 0x141dd0240
namespace f4m_141dd0240 {
struct ListenerBase_141dd0240 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* sender, float value);
};

struct Dispatcher_141dd0240 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t field30;
    uint64_t unk38;
    ListenerBase_141dd0240** listeners;
    int32_t listenerCount;
};

void FUN_141dd0240(Dispatcher_141dd0240* dispatcher, float value)
{
    for (int32_t i = 0; i < dispatcher->listenerCount; ++i) {
        ListenerBase_141dd0240* listener = dispatcher->listeners[i];
        listener->unk30(dispatcher, value);
    }
}
}   // namespace f4m_141dd0240

// @f4 0x141dd02c0
namespace f4m_141dd02c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct Pool_141dd02c0
{
    char pad00[0x50];
    void** items;               // 0x50
    int count;                  // 0x58
    char pad5c[4];
    char* used;                 // 0x60
    char pad68[8];
    char lock[0x28];            // 0x70
};

void* FUN_141dd02c0(Pool_141dd02c0* pool)
{
    EnterCriticalSection(pool->lock);
    int i = 0;
    for (int64_t n = 0; n < pool->count; ++n, ++i)
    {
        if (!pool->used[n])
        {
            int64_t slot = i;
            pool->used[slot] = 1;
            LeaveCriticalSection(pool->lock);
            return pool->items[slot];
        }
    }
    LeaveCriticalSection(pool->lock);
    return 0;
}
}   // namespace f4m_141dd02c0

// @f4 0x141dd0350
namespace f4m_141dd0350 {
struct SubscriberList_141dd0350 {
    uint8_t unk00[0x50];
    void** entries;
    int count;
    uint8_t unk5c[4];
    uint8_t* flags;
    uint8_t unk68[8];
    CRITICAL_SECTION lock;
};

void FUN_141dd0350(SubscriberList_141dd0350* list, void* target)
{
    EnterCriticalSection(&list->lock);
    int64_t count = list->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        void** entry = list->entries;
        do {
            if (*entry == target) {
                list->flags[(int64_t)index] = 0;
                break;
            }
            ++i;
            ++index;
            entry = entry + 1;
        } while (i < count);
    }
    LeaveCriticalSection(&list->lock);
}
}   // namespace f4m_141dd0350

// @f4 0x141dd03d0
namespace f4m_141dd03d0 {
struct Record_141dd03d0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    int value;
};
unsigned int FUN_141dd03d0(const Record_141dd03d0* record)
{
    return record->value > 0;
}
}   // namespace f4m_141dd03d0

// @f4 0x141dd03e0
namespace f4m_141dd03e0 {
// Answers whether the flag at offset 0x98 is set.
bool FUN_141dd03e0(const char* object)
{
    return object[0x98] != 0;
}
}   // namespace f4m_141dd03e0

// @f4 0x141dd0400
namespace f4m_141dd0400 {
class hclClothInstance;
class hclCollidable;
class hclAction;
class hclWorldListener;

class hclWorld : public hkReferencedObject
{
public:
    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
    hkArray<void*, hkContainerHeapAllocator> m_buffers;
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;

private:
    void _calcBufferStrategy(int maxNumThreads, bool& reuseBuffers, hkUint32& totalBufferSize) const;
    void allocateBuffers(void* runtimeBuffer, int maxNumThreads);
};

class hclClothInstance
{
public:
    void* _prepareTempBuffers(const hclWorld* world, void* buffer) const;
};

// src: PC_PDB_2019 0x141dd0400
void hclWorld::allocateBuffers(void* runtimeBuffer, int maxNumThreads)
{
    hkUint32 totalBufferSize;
    {
        bool reuseBuffers;
        _calcBufferStrategy(maxNumThreads, reuseBuffers, totalBufferSize);

        if (!reuseBuffers)
        {
            m_buffers.clear();
            for (int i = 0; i < m_clothInstances.getSize(); i++)
            {
                runtimeBuffer = m_clothInstances[i]->_prepareTempBuffers(this, runtimeBuffer);
            }
            return;
        }
    }

    m_buffers.setSize(maxNumThreads, nullptr);
    m_bufferInUse.setSize(maxNumThreads, false);

    const hkUint32 bufferSize = totalBufferSize;
    for (int i = 0; i < maxNumThreads; i++)
    {
        m_buffers[i] = static_cast<char*>(runtimeBuffer) + (i * bufferSize) / maxNumThreads;
    }
}
}   // namespace f4m_141dd0400

// @f4 0x141dd0700
#pragma push_macro("HK_NULL")
namespace f4m_141dd0700 {
// Havok Cloth world step: queues one full-cloth job per cloth instance.

class hkJobQueue;
class hclWorld;
class hclClothInstance;
class hclClothData;
class hclClothState;
class hclSimClothData;
class hclBufferDefinition;
class hclTransformSetDefinition;
class hclOperator;
class hclCollidable;
class hclAction;
class hclWorldListener;
struct hclFullClothJob;

#ifndef HK_NULL
#  define HK_NULL 0
#endif

// src: Havok 2013 hkCriticalSection.h (the Win32 critical section, 40 bytes)
__declspec(align(8)) class hkCriticalSection
{
public:
    void* m_criticalSection[5];
};

// src: Havok 2013 hkJobQueue.h
enum hkJobType
{
    HK_JOB_TYPE_DYNAMICS,
    HK_JOB_TYPE_COLLIDE,
    HK_JOB_TYPE_COLLISION_QUERY,
    HK_JOB_TYPE_RAYCAST_QUERY,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_COMBINE,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_BLEND,
    HK_JOB_TYPE_ANIMATION_MAPPING,
    HK_JOB_TYPE_BEHAVIOR,
    HK_JOB_TYPE_CLOTH,
};

// src: Havok 2013 hkJobQueue.h
enum hkJobSpuType
{
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED,
};

// src: PC_PDB_2019 0x141dd0700
enum hclJobSubType
{
    CLOTH_JOB_FULLCLOTH,
    CLOTH_JOB_OPERATOR_SEQUENCE,
    CLOTH_JOB_END,
};

// src: PDB 1.10.155
class hclOperatorExecutionData
{
public:
    float m_timeStep;                    // 0x00
    hclWorld* m_world;                   // 0x08
    hclClothInstance* m_clothInstance;   // 0x10
    void* m_runtimeBuffer;               // 0x18
    hkBool m_onTheFlyNotifications;      // 0x20
    float m_stateTiming;                 // 0x24
};

// src: PDB 1.10.155
struct hkJob
{
    hkJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : m_jobSubType((unsigned char)jobSubType),
          m_jobType((unsigned char)jobType),
          m_jobSpuType((unsigned char)jobSpuType),
          m_size(size),
          m_threadAffinity(-1)
    {
    }

    __declspec(align(16)) unsigned char m_jobSubType;   // 0x00
    unsigned char m_jobType;      // 0x01
    unsigned char m_jobSpuType;   // 0x02
    unsigned short m_size;        // 0x04
    short m_threadAffinity;       // 0x06
};

// src: PDB 1.10.155
struct hclJob : hkJob
{
    hclJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : hkJob(jobType, jobSubType, size, jobSpuType)
    {
    }

    hclOperatorExecutionData m_executionData;   // 0x10
};

struct hclFullClothJob : hclJob
{
    hclFullClothJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : hclJob(jobType, jobSubType, size, jobSpuType)
    {
    }
};

// src: PDB 1.10.155
class hclClothState : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                    // 0x10
    hkArray<unsigned int, hkContainerHeapAllocator> m_operators;            // 0x18
};

// src: PDB 1.10.155
class hclClothData : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                                         // 0x10
    hkArray<hclSimClothData const*, hkContainerHeapAllocator> m_simClothDatas;                   // 0x18
    hkArray<hclBufferDefinition const*, hkContainerHeapAllocator> m_bufferDefinitions;           // 0x28
    hkArray<hclTransformSetDefinition const*, hkContainerHeapAllocator> m_transformSetDefinitions; // 0x38
    hkArray<hclOperator const*, hkContainerHeapAllocator> m_operators;                          // 0x48
    hkArray<hclClothState const*, hkContainerHeapAllocator> m_clothStateDatas;                   // 0x58
};

// src: PDB 1.10.155
class hclClothInstance : public hkReferencedObject
{
public:
    hkBool _checkInstanceValidity() const;   // 0x141ddcbf0

    const hclClothData* m_clothData;   // 0x10
    unsigned int m_currentState;       // 0x18
    float m_stateTiming;               // 0x1c
};

// src: PDB 1.10.155
__declspec(align(8)) class hclWorld : public hkReferencedObject
{
public:
    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;                  // 0x10
    hkArray<hclCollidable const*, hkContainerHeapAllocator> m_worldCollidables;             // 0x20
    hkArray<hclAction const*, hkContainerHeapAllocator> m_actions;                          // 0x30
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;                  // 0x40
    hkArray<void*, hkContainerHeapAllocator> m_buffers;                                     // 0x50
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;                                  // 0x60
    hkCriticalSection m_buffersCriticalSection;                                             // 0x70
    hkBool m_useLockedCache;                                                                // 0x98
    hkBool m_onTheFlyNotifications;                                                         // 0x99

private:
    void _fullClothInitStep(hkJobQueue* jobQueue, hkReal timestep, bool onlyValid, void* buffer,
                            hkArray<hclFullClothJob, hkContainerHeapAllocator>* apOUTJobA);
};

extern const char DAT_142e44ca0[];   // "World\\hclWorld.cpp"
extern const char DAT_142e44cb8[];   // "Invalid \""
extern const char DAT_142e44cc8[];   // "\" cloth instance. Ignoring."

extern "C" int FUN_1416ddfb0(int id, const char* description, const char* file, int line);   // hkError::messageWarning
extern "C" void FUN_1416de070(void* stream, void* buffer, int bufferSize);                   // hkErrStream::hkErrStream
extern "C" void FUN_1416de130(void* stream);                                                 // hkErrStream::~hkErrStream
extern "C" void FUN_1418eff10(void* queue, const void* job, int priority);                   // hkJobQueue::addJob

void hclWorld::_fullClothInitStep(hkJobQueue* jobQueue, hkReal timestep, bool onlyValid, void* buffer,
                                  hkArray<hclFullClothJob, hkContainerHeapAllocator>* apOUTJobA)
{
    const int numInstances = m_clothInstances.getSize();

    for (int i = 0; i < numInstances; i++)
    {
        hclClothInstance* instance = m_clothInstances[i];

        if (onlyValid && !instance->_checkInstanceValidity())
        {
            char assertBuf[512];
            // The stream object is built and torn down by hand, so the block needs no unwinding.
            __declspec(align(8)) char streamStorage[sizeof(hkErrStream)];
            hkErrStream& ostr = *(hkErrStream*)streamStorage;
            FUN_1416de070(streamStorage, assertBuf, 512);
            ostr << DAT_142e44cb8 << instance->m_clothData->m_name.cString() << DAT_142e44cc8;
            FUN_1416ddfb0(0xabba7812, assertBuf, DAT_142e44ca0, 367);
            FUN_1416de130(streamStorage);
            continue;
        }

        const hclClothState* state = instance->m_clothData->m_clothStateDatas[instance->m_currentState];
        if (state->m_operators.getSize() == 0)
        {
            instance->m_stateTiming = 0.0f;
            continue;
        }

        hclOperatorExecutionData runtimeData;
        runtimeData.m_timeStep = timestep;
        runtimeData.m_world = this;
        runtimeData.m_clothInstance = instance;
        runtimeData.m_runtimeBuffer = HK_NULL;
        runtimeData.m_stateTiming = 0.0f;
        runtimeData.m_onTheFlyNotifications = m_onTheFlyNotifications;

        hclFullClothJob fullClothJob(HK_JOB_TYPE_CLOTH, CLOTH_JOB_FULLCLOTH, sizeof(hclFullClothJob),
                                     HK_JOB_SPU_TYPE_DISABLED);
        fullClothJob.m_executionData = runtimeData;

        if (apOUTJobA != HK_NULL)
        {
            apOUTJobA->pushBack(fullClothJob);
        }
        else if (jobQueue != HK_NULL)
        {
            FUN_1418eff10(jobQueue, &fullClothJob, 1);
        }
    }
}
}   // namespace f4m_141dd0700
#pragma pop_macro("HK_NULL")

// @f4 0x141dd0940
namespace f4m_141dd0940 {
struct Element_141dd0940;
struct World_141dd0940;
struct Group_141dd0940;
struct A_141dd0940;

struct Item2_141dd0940
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint32_t unk20();
};

struct Element_141dd0940
{
    uint8_t unk00[0x10];                         
    A_141dd0940* a;                              
    int32_t aIndex;                              
    uint8_t unk1c[0x14];                         
    Item2_141dd0940** b;                         
};

struct GroupEntry_141dd0940
{
    int32_t index;                               
    uint8_t unk04[0xc];                          
};

struct Group_141dd0940
{
    uint8_t unk00[0x18];                         
    int32_t* firstIndices;                       
    int32_t firstCount;                          
    GroupEntry_141dd0940* secondEntries;         
    int32_t secondCount;                         
};

struct Item_141dd0940
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual uint32_t unk48(const World_141dd0940* world, Element_141dd0940* element);
    virtual void unk50();
    virtual uint32_t unk58(Element_141dd0940* element);
};

struct A_141dd0940
{
    uint8_t unk00[0x48];                         
    Item_141dd0940** itemTable;                  
    uint8_t unk50[0x8];                          
    Group_141dd0940** groupTable;                
};

struct World_141dd0940
{
    uint8_t unk00[0x10];                         
    Element_141dd0940** elements;                
    int32_t count;                               
};

void FUN_141dd0940(const World_141dd0940* world, int factor, bool& overflow, uint32_t& total)
{
    uint32_t maxValue = 0;
    uint32_t* totalPtr = &total;
    bool* overflowPtr = &overflow;
    *totalPtr = maxValue;
    for (int32_t i = 0; i < world->count; ++i)
    {
        uint32_t maxItem = 0;
        uint32_t sum = 0;
        Element_141dd0940* element = world->elements[i];
        Group_141dd0940* group = element->a->groupTable[element->aIndex];
        for (int32_t j = 0; j < group->firstCount; ++j)
        {
            Item_141dd0940* item = element->a->itemTable[group->firstIndices[j]];
            uint32_t value = item->unk58(element);
            if (value > maxItem)
                maxItem = value;
            sum += item->unk48(world, element);
        }
        sum += maxItem;
        for (int32_t k = 0; k < group->secondCount; ++k)
        {
            Item2_141dd0940* item2 = element->b[group->secondEntries[k].index];
            if (item2)
                sum += item2->unk20();
        }
        *totalPtr += sum;
        if (sum > maxValue)
            maxValue = sum;
    }
    uint32_t limit = maxValue * factor;
    if (*totalPtr > limit)
    {
        *totalPtr = limit;
        *overflowPtr = true;
    }
    else
    {
        *overflowPtr = false;
    }
}
}   // namespace f4m_141dd0940

// @f4 0x141dd0b20
namespace f4m_141dd0b20 {
// src: RTTI
class hclWorldListener
{
public:
    hclWorldListener() {}
    virtual ~hclWorldListener();

    void FUN_141dd0b20();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void hclWorldListener::FUN_141dd0b20()
{
    this->hclWorldListener::hclWorldListener();
}
}   // namespace f4m_141dd0b20

// @f4 0x141dd0b40
namespace f4m_141dd0b40 {
int FUN_141dd0b40(void* unused1, void* unused2, const void* source, void* destination)
{
    memcpy(destination, source, 0x100);
    return 0;
}
}   // namespace f4m_141dd0b40

// @f4 0x141dd0be0
namespace f4m_141dd0be0 {
// Same code as 0x142302720 (matched). Original name unknown.
int FUN_141dd0be0(void* self) { return 1; }
}   // namespace f4m_141dd0be0

// @f4 0x141dd0d70
namespace f4m_141dd0d70 {
// src: PDB 1.10.155

void quickSortRecursive_141dd0d70(
    void** pArr,
    int d,
    int h,
    bool (*cmpLess)(void*, void*))
{
    int i, j;
    __declspec(align(16)) void* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                void* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141dd0d70(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141dd0d70
