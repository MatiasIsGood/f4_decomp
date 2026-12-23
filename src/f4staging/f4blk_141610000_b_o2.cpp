// src/f4staging/f4blk_141610000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14161b080
namespace f4m_14161b080 {
struct HashMap_14161b080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141614bb0(HashMap_14161b080* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141619fa0(HashMap_14161b080* map);

void FUN_14161b080(HashMap_14161b080* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141614bb0(map, map->entries, keyHash, key, value, &result))
        FUN_141619fa0(map);
}
}   // namespace f4m_14161b080

// @f4 0x14161b3b0
namespace f4m_14161b3b0 {
// FUN_14161b3b0: swaps two 16-byte entries of the array through a temporary buffer.

struct Entry16
{
    unsigned char data[0x10];
};

void FUN_141b11260(void* a_first, void* a_second, void* a_scratch, unsigned int a_size);

struct Entry16List
{
    void FUN_14161b3b0(unsigned int a_first, unsigned int a_second);

    void* unk00;
    Entry16* entries;
};

void Entry16List::FUN_14161b3b0(unsigned int a_first, unsigned int a_second)
{
    Entry16 scratch;
    FUN_141b11260(&entries[a_first], &entries[a_second], &scratch, sizeof(Entry16));
}
}   // namespace f4m_14161b3b0

// @f4 0x14161b4c0
namespace f4m_14161b4c0 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_14161b4c0(void* apA, void* apB)
{
	char acBuffer[16];
	FUN_141b11260(apA, apB, acBuffer, 16);
}
}   // namespace f4m_14161b4c0

// @f4 0x14161b6b0
namespace f4m_14161b6b0 {
extern int DAT_145b02e88;
extern unsigned char DAT_145b02e80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bfc120();

void* FUN_14161b6b0()
{
    if ((DAT_145b02e88 & 1) == 0)
    {
        DAT_145b02e88 = DAT_145b02e88 | 1;
        FUN_141b41d40(DAT_145b02e80, "Enter");
        FUN_142936bcc(FUN_142bfc120);
    }
    return DAT_145b02e80;
}
}   // namespace f4m_14161b6b0

// @f4 0x14161b710
namespace f4m_14161b710 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145b02e90;
extern uint32_t DAT_145b02e98;
void FUN_142bfc130();

void FUN_141b41d40(FixedString* destination, const char* text);
int FUN_142936bcc(void (*cleanup)());

FixedString* FUN_14161b710()
{
    const uint32_t initialized = 1;
    if (!(DAT_145b02e98 & initialized))
    {
        DAT_145b02e98 |= initialized;
        FUN_141b41d40(&DAT_145b02e90, "Exit");
        FUN_142936bcc(FUN_142bfc130);
    }
    return &DAT_145b02e90;
}
}   // namespace f4m_14161b710

// @f4 0x14161bb00
namespace f4m_14161bb00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x57];
    unsigned char m68;
    uint8_t pad69[0x57];
    unsigned char mc0;
    uint8_t padc1[0x57];
    unsigned char m118;
    uint8_t pad119[0x57];
    unsigned char m170;
    uint8_t pad171[0x57];
    unsigned char m1c8;
    uint8_t pad1c9[0xb7];
    Object2* m280;
    uint8_t pad288[0x18];
    unsigned char m2a0;
    uint8_t pad2a1[0x17];
    void* m2b8;
    uint8_t pad2c0[0x8];
    int m2c8;
    uint8_t pad2cc[0x4];
    void* m2d0;
    uint8_t pad2d8[0x8];
    int m2e0;
    uint8_t pad2e4[0x4];
    unsigned char m2e8;
    uint8_t pad2e9[0xf];
    unsigned char m2f8;
    uint8_t pad2f9[0x7];
    int m300;
    uint8_t pad304[0x4];
    void* m308;
    uint8_t pad310[0x10];
    int m320;
    uint8_t pad324[0x4];
    unsigned char m328;
    uint8_t pad329[0x37];
    unsigned char m360;
    uint8_t pad361[0x7];
    void* m368;
    uint8_t pad370[0x8];
    Object8* m378;
    uint8_t pad380[0x8];
    Object7* m388;
    Object3* m390;
    Object6* m398;
};

struct Object2
{
    uint8_t pad0[0xc];
    void* mc;
    uint8_t pad14[0x4];
    int m14;
};

struct Object3
{
    void* m0;
    unsigned char m8;
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct Object6
{
    void* m0;
    unsigned char m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3();
    int m8;
    unsigned short ma;
};

struct Object9
{
    uint8_t pad0[0x22a00];
    uint32_t m22a00;
};

extern Object9* DAT_1438ccfd0;
extern int DAT_145b02960;
extern unsigned char DAT_142dbed28[];
extern unsigned char DAT_142dbee58[];
extern void* DAT_145a58600;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void FUN_140005280(void*, void*);
void FUN_1414aea50(void*, void*);
void FUN_14161d2d0(void*);
void FUN_141628000(void*, int);
void FUN_141634de0(void*);
void FUN_141635090(void*);
void FUN_141635330(void*);
void FUN_1416353d0(void*);
void FUN_141635470(void*);
void FUN_141635510(void*);
void FUN_1416355b0(void*);
void FUN_14163dca0(void*, bool);
void FUN_1416f3d50(void*, void*);
void FUN_14187dd20(void*);
void FUN_14187e9c0(void*, int);
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);
void FUN_141b11be0(void*);
void FUN_141b41e60(void*);
bool FUN_141b6e100(void*);

void* FUN_14161bb00(Object* apArg1)
{
    apArg1->m0 = DAT_142dbee58;
    if (apArg1->m378 != 0)
    {
        FUN_14187e9c0(&apArg1->m1c8, 0);
        if (apArg1->m280 != 0)
        {
            Object2* value2 = apArg1->m280;
            *(void**)((uint8_t*)value2 + 0xc) = 0;
            *(int*)((uint8_t*)value2 + 0x14) = 0;
        }
    }
    if (DAT_145a58600 != 0)
    {
        FUN_1416f3d50(DAT_145a58600, apArg1);
    }
    void* value11 = apArg1->m390;
    if (apArg1->m390 != 0)
    {
        void* value8 = apArg1->m390;
        if (apArg1->m390->m8 != 0)
        {
            void* value4 = apArg1->m390;
            void* value5 = apArg1->m390->m0;
            Object4* result3 = (Object4*)TlsGetValue((unsigned long)DAT_145b02960);
            FUN_1414aea50(result3->m58, value5);
            value8 = value4;
        }
        {
            Object4* result5 = (Object4*)TlsGetValue((unsigned long)DAT_145b02960);
            result5->m58->vf2(value8, 0x10);
        }
        value11 = value8;
    }
    if (apArg1->m398 != 0)
    {
        void* value16 = apArg1->m398;
        if (apArg1->m398->m8 != 0)
        {
            void* value12 = apArg1->m398;
            void* value13 = apArg1->m398->m0;
            Object4* result7 = (Object4*)TlsGetValue((unsigned long)DAT_145b02960);
            FUN_1414aea50(result7->m58, value13);
            value16 = value12;
        }
        Object4* result9 = (Object4*)TlsGetValue((unsigned long)DAT_145b02960);
        result9->m58->vf2(value16, 0x10);
    }
    apArg1->m398 = 0;
    apArg1->m390 = 0;
    FUN_141628000(&apArg1->m1c8, 0);
    FUN_14161d2d0(apArg1);
    if (apArg1->m388 != 0)
    {
        Object7* value22 = apArg1->m388;
        long newRefCount22 = _InterlockedDecrement((long*)&apArg1->m388->m8);
        if (newRefCount22 == 0)
        {
            value22->vf1();
        }
    }
    if (apArg1->m378 != 0 && *(uint16_t*)((uint8_t*)apArg1->m378 + 0xa) != 0)
    {
        Object8* value24 = apArg1->m378;
        long* refCount = (long*)&value24->m8;
        long oldRefCount;
        long newRefCount;
        do
        {
            oldRefCount = *refCount;
            newRefCount = (oldRefCount & 0xffff0000) | ((oldRefCount - 1) & 0xffff);
        } while (_InterlockedCompareExchange(refCount, newRefCount, oldRefCount) != oldRefCount);
        if ((newRefCount & 0xffff) == 0)
        {
            value24->vf3();
        }
    }
    (&apArg1->m378)[0] = 0;
    void* handle = apArg1->m368;
    if (handle != 0)
    {
        Object9* value26 = DAT_1438ccfd0;
        unsigned char result15 = FUN_141b6e100(handle);
        if (result15 != 0)
        {
            const uint32_t& q = value26->m22a00 + 0x1f;
            uint64_t slot = q % 32;
            uint64_t offset = slot * 3;
            offset = offset + 0x44e0;
            FUN_140005280((uint8_t*)value26 + offset * 8, handle);
        }
    }
    FUN_141b41e60(&apArg1->m360);
    FUN_141634de0((uint8_t*)apArg1 + 0x328);
    uint8_t* queue = (uint8_t*)apArg1 + 0x300;
    void* value35 = ((*(uint32_t*)queue & 0x80000000) != 0) ? (void*)(queue + 8) : *(void**)(queue + 8);
    if (value35 != 0)
    {
        FUN_141b11be0(queue);
        *(uint32_t*)(queue + 0x20) = 0;
    }
    FUN_141b10fc0(queue + 0x20);
    FUN_14163dca0(&apArg1->m2e8, true);
    FUN_141b10fc0(&apArg1->m2f8);
    if (apArg1->m2d0 != 0)
    {
        FUN_141b111f0(&apArg1->m2d0);
        apArg1->m2e0 = 0;
    }
    FUN_141b10fc0(&apArg1->m2e0);
    FUN_141b11250(&apArg1->m2d0);
    if (apArg1->m2b8 != 0)
    {
        FUN_141b111f0(&apArg1->m2b8);
        apArg1->m2c8 = 0;
    }
    FUN_141b10fc0(&apArg1->m2c8);
    FUN_141b11250(&apArg1->m2b8);
    FUN_141635090(&apArg1->m2a0);
    FUN_14187dd20(&apArg1->m1c8);
    FUN_1416355b0(&apArg1->m170);
    FUN_141635510(&apArg1->m118);
    FUN_141635470(&apArg1->mc0);
    FUN_1416353d0(&apArg1->m68);
    FUN_141635330(&apArg1->m10);
    apArg1->m0 = DAT_142dbed28;
    return DAT_142dbed28;
}
}   // namespace f4m_14161bb00

// @f4 0x14161be00
namespace f4m_14161be00 {
// A Havok behavior variable value (one word).
class hkbVariableValue {
public:
    int m_value;
};

class hkbBehaviorGraph;

// src: RTTI and Havok variable value storage.
class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
};

namespace BShkbUtils {
    // src: PC_PDB_2019 0x1417043a0
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* graph);
}

namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// src: reasoned names from the string-to-index scatter table.
class VariableIndexMap {
public:
    struct Entry {
        BSFixedString key;
        int index;
        const Entry* next;
    };

    bool GetAt(const BSFixedString& key, int& index) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.pData), 0);
        const Entry* result = nullptr;
        const Entry* entry = entries ? &entries[crc & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            const BSStringPool::Entry* keyData = key.pData;
            do {
                if (entry->key.pData == keyData) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        const bool found = result != nullptr;
        if (found) {
            index = result->index;
        }
        return found;
    }

private:
    unsigned int mutationCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

namespace BShkbHkxDB {
    // src: RTTI. The loader and project metadata precede the variable index map.
    class ProjectDBData {
        std::aligned_storage<0x80, 8>::type projectMetadata;
    public:
        VariableIndexMap variableIndices;
    };
}

// Bases and members of BShkbAnimationGraph (layout from the 2019 PC symbols; unmodelled members are opaque storage).
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    std::aligned_storage<216, 8>::type CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;

public:
    hkbVariableValue* GetVariableSlot(const BSFixedString& arVarName) const;
};

// src: PC_PDB_2019 0x14161be00
hkbVariableValue* BShkbAnimationGraph::GetVariableSlot(const BSFixedString& arVarName) const
{
    hkbVariableValue* slot = nullptr;
    hkbVariableValueSet* variables = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    int index;
    if (variables && pProjectDBData->variableIndices.GetAt(arVarName, index) &&
        index >= 0 && index < variables->m_wordVariableValues.getSize()) {
        slot = &variables->m_wordVariableValues[index];
    }
    return slot;
}
}   // namespace f4m_14161be00

// @f4 0x14161bee0
namespace f4m_14161bee0 {
struct Object;
class Arg1;

struct Member1c8_Object
{
	char data[0x1b0];
};

struct Object
{
	char pad00[0x1c8];
	Member1c8_Object k1c8;
	unsigned __int64 u378;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64);
};

void FUN_1416a56e0(Arg1*, void*);

void FUN_14161bee0(Object* apThis, Arg1* apArg1)
{
	FUN_1416a56e0(apArg1, &apThis->k1c8);
	apArg1->V1(apThis->u378);
}
}   // namespace f4m_14161bee0

// @f4 0x14161bf20
namespace f4m_14161bf20 {
struct StateMachine_14161bf20 {
    uint64_t unk00;                               
};

struct PushedState_14161bf20 {
    int key;                                      
    uint32_t unk04;                               
    const StateMachine_14161bf20* machine;        
    int stateId;                                  
    uint32_t unk14;                               
};

union StateStorage_14161bf20 {
    PushedState_14161bf20* data;                  
    PushedState_14161bf20 inlineState;            
};

struct PushedStateArray_14161bf20 {
    uint32_t flags;                               
    uint32_t unk04;                               
    StateStorage_14161bf20 storage;               
    uint32_t count;                               
};

static __forceinline PushedState_14161bf20* stateData_14161bf20(PushedStateArray_14161bf20* array)
{
    return (array->flags & 0x80000000u) ? &array->storage.inlineState : array->storage.data;
}

struct Object_14161bf20 {
    uint8_t unk00;                                
};

struct MovementEvent_14161bf20 {
    uint32_t unk00;                               
};

struct Object2_14161bf20 {
    const char* text;                             
};

struct Graph_14161bf20 {
    uint8_t unk00[0xc0];                          
    Object_14161bf20 eventSource;            
    uint8_t unkC1[0x23f];                         
    PushedStateArray_14161bf20 pushedStates;      
    uint8_t unk328[0x9b];                         
    uint8_t flag3c3;                              
};

extern Object2_14161bf20 DAT_145b02d00;

bool FUN_1416424d0(PushedStateArray_14161bf20* array, uint32_t index, const PushedState_14161bf20& value);
bool FUN_14162e7e0(Graph_14161bf20* graph, const Object2_14161bf20& name, int value);
void FUN_141642930(Object_14161bf20* source, const MovementEvent_14161bf20& event);

void FUN_14161bf20(Graph_14161bf20* self, int stateId, int key, const StateMachine_14161bf20* machine)
{
    int low = 0;
    int previousStateId;
    if (self->pushedStates.count > 0)
        previousStateId = stateData_14161bf20(&self->pushedStates)[0].stateId;
    else
        previousStateId = 0;

    PushedStateArray_14161bf20* states = &self->pushedStates;

    PushedState_14161bf20 entry;
    entry.machine = machine;
    int insertionIndex = -1;
    entry.key = key;
    entry.stateId = stateId;

    if (states->count == 0) {
        insertionIndex = low;
    } else {
        int high = (int)states->count - 1;
        while (low <= high) {
            if (insertionIndex != -1)
                break;
            int mid = low + ((high - low) >> 1);
            int midKey = stateData_14161bf20(states)[(uint32_t)mid].key;
            if (key >= midKey) {
                if (midKey < key)
                    high = mid - 1;
                else
                    insertionIndex = mid;
            } else {
                low = mid + 1;
            }
        }
    }
    if (insertionIndex == -1)
        insertionIndex = low;

    if (insertionIndex != -1)
        FUN_1416424d0(states, (uint32_t)insertionIndex, entry);

    if (self->pushedStates.count == 1 || previousStateId != stateData_14161bf20(states)[0].stateId) {
        int newStateId = stateData_14161bf20(states)[0].stateId;
        FUN_14162e7e0(self, DAT_145b02d00, newStateId);
        if (!self->flag3c3) {
            MovementEvent_14161bf20 event;
            FUN_141642930(&self->eventSource, event);
        }
    }
}
}   // namespace f4m_14161bf20
