// src/f4staging/f4blk_141a00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <setjmp.h>
#include <stddef.h>
#include <limits.h>

// @f4 0x141a09090
namespace f4m_141a09090 {
// src: PC_PDB_2019 0x141a09090  hkbInternal::hks::GarbageCollector::pushGreyStack
namespace hkbInternal {
namespace hks {
class MemoryManager;
}
struct lua_State {
    char pad[0x10];
    hks::MemoryManager* m_mem;
};
struct HksObject {
    unsigned __int64 t;
    unsigned __int64 v;
};
namespace hks {
enum AllocTypes { ALLOC0 };
class MemoryManager {
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* p, size_t size, AllocTypes type);
};
int OutOfMemoryError(lua_State* L, size_t size);

class GarbageCollector {
public:
    void pushGreyStack(const HksObject* obj);
    char pad0[0x48];
    lua_State* m_mainState;
    char pad1[0x58 - 0x50];
    MemoryManager* m_memory;
    char pad2[0x78 - 0x60];
    HksObject* m_grey;
    size_t m_greyCount;
    size_t m_greyCap;
};

void GarbageCollector::pushGreyStack(const HksObject* obj)
{
    if (m_greyCount == m_greyCap) {
        size_t newCap = 0x20;
        if (m_greyCap) newCap = m_greyCap * 2;
        HksObject* old = m_grey;
        size_t bytes = newCap << 4;
        void* p = m_memory->allocateNoHeader(bytes, (AllocTypes)0x19);
        m_grey = (HksObject*)p;
        if (!m_grey) {
            do {
                OutOfMemoryError(m_mainState, bytes);
                p = m_memory->allocateNoHeader(bytes, (AllocTypes)0x19);
                m_grey = (HksObject*)p;
            } while (!m_grey);
        }
        if (old) {
            memcpy(m_grey, old, m_greyCount << 4);
            m_mainState->m_mem->release(old, m_greyCap << 4, (AllocTypes)0x19);
        }
        m_greyCap = newCap;
    }
    m_grey[m_greyCount] = *obj;
    ++m_greyCount;
}
}
}
}   // namespace f4m_141a09090

// @f4 0x141a091b0
namespace f4m_141a091b0 {
// Havok Script garbage collector: pushes a table onto the rehash stack, doubling the stack when full.

namespace hkbInternal
{
    namespace hks
    {
        struct HashTable;

        enum AllocTypes
        {
            kAllocGCStack = 0x1A
        };

        class MemoryManager
        {
        public:
            // src: PC_PDB_2019 0x141a06180
            void* allocateNoHeader(size_t size, AllocTypes type);
            // src: PC_PDB_2019 0x141a064d0
            void release(void* memory, size_t size, AllocTypes type);
        };
    }

    struct lua_State
    {
        uint64_t unk00;
        uint64_t unk08;
        hks::MemoryManager* memoryManager;
    };

    namespace hks
    {
        // src: PC_PDB_2019 0x141a1b330
        int OutOfMemoryError(lua_State* state, size_t size);

        class GarbageCollector
        {
        private:
            // src: PC_PDB_2019 0x141a091b0
            void pushTableRehashStack(HashTable* table);

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            lua_State* state;
            uint64_t unk50;
            MemoryManager* memoryManager;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            HashTable** rehashStack;
            size_t rehashCapacity;
            size_t rehashCount;
        };

        // src: PC_PDB_2019 0x141a091b0
        void GarbageCollector::pushTableRehashStack(HashTable* table)
        {
            if (rehashCount == rehashCapacity)
            {
                size_t newCapacity = 8;
                if (rehashCapacity)
                    newCapacity = rehashCapacity * 2;

                HashTable** oldStack = rehashStack;
                size_t newSize = newCapacity * sizeof(HashTable*);
                while ((rehashStack = (HashTable**)memoryManager->allocateNoHeader(newSize, kAllocGCStack)) == 0)
                    OutOfMemoryError(state, newSize);

                if (oldStack)
                {
                    memcpy(rehashStack, oldStack, rehashCount * sizeof(HashTable*));
                    state->memoryManager->release(oldStack, rehashCapacity * sizeof(HashTable*), kAllocGCStack);
                }
                rehashCapacity = newCapacity;
            }
            rehashStack[rehashCount] = table;
            ++rehashCount;
        }
    }
}
}   // namespace f4m_141a091b0

// @f4 0x141a092d0
namespace f4m_141a092d0 {
namespace hkbInternal {

namespace hks {
enum AllocTypes { HKS_MEMCAT_WEAKSTACK = 24 };   // type name from the callee symbol; enumerator named here, value from the call

struct HashTable;

// The memory manager of a Lua runtime.
class MemoryManager {
public:
    void* allocateNoHeader(unsigned __int64 size, AllocTypes type);
    void release(void* p, unsigned __int64 size, AllocTypes type);
};

// The state shared by every thread of a Lua runtime; its memory manager comes first.
struct HksGlobal {
    MemoryManager m_memory;
};
}

struct lua_State {
    char unk000[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

int OutOfMemoryError(lua_State* L, unsigned __int64 size);

// The collector of a Lua runtime (layout from the pack's PDB types; only the members this function uses are named).
// src: PC_PDB_2019
class GarbageCollector {
public:
    // One weak table waiting for the collector, with its weakness mode.
    struct WeakEntry {
        int m_weakness;
        HashTable* m_table;
    };

    // A growable array of weak tables.
    struct WeakStack {
        WeakEntry* m_entries;
        int m_size;
        int m_capacity;
    };

private:
    void pushWeakTable(HashTable* t, int weakness);

    char unk000[0x48];
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    char unk060[0x48];
    WeakStack m_weakStack;
    char unk0b8[0x98];
};

// Pushes a weak table onto the weak stack, doubling the stack (out of the collector's memory) when it is full.
// src: PC_PDB_2019 0x141a092d0
void GarbageCollector::pushWeakTable(HashTable* t, int weakness)
{
    int index = m_weakStack.m_size;
    int capacity = m_weakStack.m_capacity;
    m_weakStack.m_size = index + 1;
    if (index + 1 > capacity) {
        unsigned __int64 newBytes = (__int64)(capacity * 2) * sizeof(WeakEntry);
        WeakEntry* entries = static_cast<WeakEntry*>(m_memory->allocateNoHeader(newBytes, HKS_MEMCAT_WEAKSTACK));
        while (entries == 0) {
            OutOfMemoryError(m_mainState, newBytes);
            entries = static_cast<WeakEntry*>(m_memory->allocateNoHeader(newBytes, HKS_MEMCAT_WEAKSTACK));
        }
        memcpy(entries, m_weakStack.m_entries, (__int64)index * sizeof(WeakEntry));
        m_mainState->m_global->m_memory.release(m_weakStack.m_entries, (__int64)capacity * sizeof(WeakEntry), HKS_MEMCAT_WEAKSTACK);
        m_weakStack.m_entries = entries;
        m_weakStack.m_capacity = capacity * 2;
    }
    WeakEntry* entry = &m_weakStack.m_entries[index];
    entry->m_table = t;
    entry->m_weakness = weakness;
}

}
}
}   // namespace f4m_141a092d0

// @f4 0x141a093f0
namespace f4m_141a093f0 {
// src: PDB 1.10.155 GarbageCollector::markTObject

namespace hkbInternal {

struct lua_State;

namespace hks {

struct VisitData_Header;
struct HashTable;
struct UserData;
struct HksClosure;
struct cclosure;
class InternString;
class StructInst;
struct TObject;

class GarbageCollector
{
public:
    void markTObject(TObject* object, VisitData_Header* data, unsigned __int64 work);

private:
    static int markInternString(InternString* string);

    void markState_extend(lua_State* state, VisitData_Header* data, unsigned __int64 work);
    void markTable_extend(HashTable* table, VisitData_Header* data, unsigned __int64 work);
    void markUserdata_extend(UserData* userdata, VisitData_Header* data, unsigned __int64 work);
    void markClosure_extend(HksClosure* closure, VisitData_Header* data, unsigned __int64 work);
    void markCClosure_extend(cclosure* closure, VisitData_Header* data, unsigned __int64 work);
    void markStruct_extend(StructInst* instance, VisitData_Header* data, unsigned __int64 work);
    __declspec(noreturn) void yield(VisitData_Header* data);

    int32_t m_yieldThreshold;  // +0x00
    int32_t m_workRemaining;   // +0x04
    uint8_t m_padding[0x18];   // +0x08
    int32_t m_stringCost;      // +0x20
};

struct TObject
{
    int32_t type;   // +0x00
    uint32_t unk04; // +0x04
    void* data;     // +0x08
};

void GarbageCollector::markTObject(TObject* object, VisitData_Header* data, unsigned __int64 work)
{
    switch (object->type & 0xF)
    {
    case 4:
        if (!markInternString(static_cast<InternString*>(object->data)))
            return;

        {
            int32_t remaining = m_workRemaining - m_stringCost;

            if (remaining < m_yieldThreshold)
                yield(data);
            else
                m_workRemaining = remaining;
        }
        return;
    case 8:
        markState_extend(static_cast<lua_State*>(object->data), data, work);
        return;
    case 5:
        markTable_extend(static_cast<HashTable*>(object->data), data, work);
        return;
    case 7:
        markUserdata_extend(static_cast<UserData*>(object->data), data, work);
        return;
    case 9:
        markClosure_extend(static_cast<HksClosure*>(object->data), data, work);
        return;
    case 10:
        markCClosure_extend(static_cast<cclosure*>(object->data), data, work);
        return;
    case 12:
        markStruct_extend(static_cast<StructInst*>(object->data), data, work);
        return;
    case 6:
    case 11:
        break;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a093f0

// @f4 0x141a09520
namespace f4m_141a09520 {
namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TSTRING = 4,
    TTABLE = 5,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TSTRUCT = 12
};

struct UserData;
struct HksClosure;
struct cclosure;
class StructInst;
class InternString;
struct HashTable;

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes)
struct VisitData_Header
{
    VisitData_Header* m_prev;             // 00
};

// src: PC_PDB_2019 (hkbInternal::hks::HksGcWeights)
struct HksGcWeights
{
    int m_removeString;
    int m_finalizeUserdataNoMM;
    int m_finalizeUserdataGcMM;
    int m_cleanCoroutine;
    int m_removeWeak;
    int m_markObject;
    int m_traverseString;
    int m_traverseUserdata;
    int m_traverseCoroutine;
    int m_traverseWeakTable;
    int m_freeChunk;
    int m_sweepTraverse;
};

class GarbageCollector
{
private:
    static int markInternString(InternString* s);
    void markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount);
    void markUserdata_extend(UserData* u, VisitData_Header* prev, unsigned __int64 depthCount);
    void markState_extend(lua_State* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void markCClosure_extend(cclosure* c, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void markClosure_extend(HksClosure* c, VisitData_Header* prev, unsigned __int64 depthCount);
    __declspec(noreturn) void yield(VisitData_Header* resume);   // jumps back to m_jumpPoint

    int m_target;                         // 00
    int m_stepsLeft;                      // 04
    int m_stepLimit;                      // 08
    HksGcWeights m_costs;                 // 0C
};

// src: reasoned name (basic type of a value, read from a copy; an int, so the switch index is sign-extended as in the game)
// Q14: the accessors take the object by value: the game copies all 16 bytes (movups) and reads the tag and the
// pointer from that copy, as in the verified markTable_extend 0x141a08980.
inline int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (the collectable object a value points to)
inline void* getPointer(HksObject obj)
{
    return obj.v.ptr;
}

// src: PC_PDB_2019 0x141a09520
void GarbageCollector::markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount)
{
    switch (getBasicType(obj))
    {
    case TSTRING:
        if (markInternString(static_cast<InternString*>(getPointer(obj))))
        {
            const int stepsLeft = m_stepsLeft - m_costs.m_markObject;
            if (stepsLeft < m_target)
                yield(prev);
            m_stepsLeft = stepsLeft;
        }
        break;
    case TTHREAD:
        markState_extend(static_cast<hkbInternal::lua_State*>(getPointer(obj)), prev, depthCount);
        break;
    case TTABLE:
        markTable_extend(static_cast<HashTable*>(getPointer(obj)), prev, depthCount);
        break;
    case TUSERDATA:
        markUserdata_extend(static_cast<UserData*>(getPointer(obj)), prev, depthCount);
        break;
    case TIFUNCTION:
        markClosure_extend(static_cast<HksClosure*>(getPointer(obj)), prev, depthCount);
        break;
    case TCFUNCTION:
        markCClosure_extend(static_cast<cclosure*>(getPointer(obj)), prev, depthCount);
        break;
    case TSTRUCT:
        markStruct_extend(static_cast<StructInst*>(getPointer(obj)), prev, depthCount);
        break;
    }
}
}
}
}   // namespace f4m_141a09520

// @f4 0x141a096a0
namespace f4m_141a096a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0;
    uint8_t padd8[0x8];
    void* me0;
};

struct Object2
{
    unsigned char m0;
    uint8_t pad1[0x47];
    void* m48;
    uint8_t pad50[0x8];
    void* m58;
    void* m60;
    uint8_t pad68[0x50];
    void* mb8;
};

struct Slot
{
    uint8_t pad0[0x10];
};

void FUN_141a093f0(Object*, void*, int, unsigned __int64);

void FUN_141a096a0(Object* apArg1, unsigned __int64 apArg2)
{
    if (apArg1->md0 != 0)
    {
        void* value = apArg1->md0;
        Object2* cur = (Object2*)value;
        do
        {
            apArg1->me0 = cur;
            if ((cur->m0 & 1) != 0)
            {
                if (cur->m48 != 0)
                {
                    __int64 count = ((Slot*)((uint8_t*)cur->m58 + 0x50) - (Slot*)cur->m48) - 1;
                    memset(cur->m48, 0, count * sizeof(Slot));
                }
                void* value5 = cur->m60;
                if ((void*)cur->m60 < (void*)(*(void**)&cur->m48))
                {
                    void* value3 = cur->m60;
                    void* cur2 = value3;
                    do
                    {
                        FUN_141a093f0(apArg1, cur2, 0, apArg2 - 1);
                        cur2 = (uint8_t*)cur2 + 0x10;
                    } while (((void*)(cur2)) < (void*)(*(void**)&cur->m48));
                    value5 = cur2;
                }
            }
            cur = (Object2*)cur->mb8;
        } while (cur != 0);
        apArg1->me0 = cur;
        return;
    }
    apArg1->me0 = 0;
}
}   // namespace f4m_141a096a0

// @f4 0x141a09780
namespace f4m_141a09780 {
namespace hkbInternal {
namespace hks { struct HksGlobal; }
struct lua_State { void *chunk[2]; hks::HksGlobal *m_global; };
struct HksObject { unsigned t; void *v; };

namespace hks {
struct Method;
struct HashTable;
struct UserData;
struct HksClosure;
struct cclosure;
class StructInst;
class StructProto;
struct UpValue;
enum GC_Call_Type : int;
struct ResumeData_Header { int m_type; };
struct ResumeData_State { ResumeData_Header h; lua_State *m_state; int m_phase; UpValue *m_pending; };
struct ResumeData_Table { ResumeData_Header h; HashTable *m_table; unsigned m_arrayIndex, m_hashIndex; int m_weakness; };
struct ResumeData_Userdata { ResumeData_Header h; UserData *m_data; };
struct ResumeData_Closure { ResumeData_Header h; HksClosure *m_closure; int m_index; };
struct ResumeData_CClosure { ResumeData_Header h; cclosure *m_cclosure; int m_upvalueIndex; };
struct ResumeData_StructInst { ResumeData_Header h; StructInst *m_struct; unsigned m_slotIndex; };
union ResumeData_Entry {
    ResumeData_State State;
    ResumeData_Table Table;
    ResumeData_Userdata Userdata;
    ResumeData_Closure Closure;
    ResumeData_CClosure CClosure;
    ResumeData_StructInst Struct;
};
struct VisitData_Header { VisitData_Header *m_prev; };
struct VisitData_State { VisitData_Header h2; ResumeData_State m_data; };
struct VisitData_Table { VisitData_Header h2; ResumeData_Table m_data; };
struct VisitData_Userdata { VisitData_Header h2; ResumeData_Userdata m_data; };
struct VisitData_Closure { VisitData_Header h2; ResumeData_Closure m_data; };
struct VisitData_CClosure { VisitData_Header h2; ResumeData_CClosure m_data; };
struct VisitData_StructInst { VisitData_Header h2; ResumeData_StructInst m_data; };
struct CodeGenerator {
    void *compilerBase[2];
    lua_State *m_state;
    CodeGenerator *m_next;
    void markMethods(void (*mark)(lua_State *, Method *));
};
class BytecodeReader {
public:
    lua_State *m_state;
    BytecodeReader *m_next;
    Method *getReadMethod();
};
class BytecodeWriter;
// The returned pointer is the table passed to markTable_extend.
extern HashTable *FUN_141a1d580(BytecodeWriter *);
extern BytecodeWriter *FUN_141a1d590(BytecodeWriter *);
extern void FUN_141a320e0(lua_State *, Method *);
struct LuaObject { void *owner; HksObject value; LuaObject *next; };
struct HksGlobal {
    char runtimeAndRegistry[472];
    StructProto **m_protoList;
    unsigned short m_protoSize, m_protoAllocSize;
    HashTable *m_structProtoByName;
    struct { size_t flags; UserData *m_next; } m_userDataList;
    char stateAndCompiler[1416 - 512];
    LuaObject *m_luaplusObjectList;
};
class MemoryManager {
public:
    void *m_allocator, *m_allocatorUd;
    int m_chunkColor;
    size_t m_used;
    void initializeSweep();
    int sweep(int, int, int, int);
};
class GarbageCollector {
    int m_target, m_stepsLeft, m_stepLimit;
    struct { int markCosts[10], m_freeChunk, m_sweepTraverse; } m_costs;
    int m_unit;
    jmp_buf *m_jumpPoint;
    lua_State *m_mainState, *m_finalizerState;
    MemoryManager *m_memory;
    int m_phase;
    struct { ResumeData_Entry *m_storage; int m_numEntries; unsigned m_numAllocated; } m_resumeStack;
    char markingStacks[72];
    HksObject m_safeTableValue;
    lua_State *m_startOfStateStackList, *m_endOfStateStackList, *m_currentState;
    HksObject m_safeValue;
    CodeGenerator *m_compiler;
    BytecodeReader *m_bytecodeReader;
    BytecodeWriter *m_bytecodeWriter;
    int m_pauseMultiplier, m_stepMultiplier;
    bool m_stopped;
    void *m_gcPolicy;
    size_t m_pauseTriggerMemoryUsage;
    int m_stepTriggerCountdown;
    unsigned m_stringTableIndex, m_stringTableSize;
    UserData *m_lastBlackUD, *m_activeUD;

    void markState_extend(lua_State *, VisitData_Header *, size_t);
    void markState_common(lua_State *, VisitData_State *, size_t);
    void markWeakTable(HashTable *, VisitData_Table *, size_t);
    void markTable_common(HashTable *, VisitData_Table *, size_t);
    void markUserdata_common(UserData *, VisitData_Userdata *, size_t);
    void markClosure_common(HksClosure *, VisitData_Closure *, size_t);
    void markCClosure_common(cclosure *, VisitData_CClosure *, size_t);
    void markStruct_common(StructInst *, VisitData_StructInst *, size_t);
    void markGreyStack(size_t);
    void markTObject(HksObject *, VisitData_Header *, size_t);
    void markStateStacks(size_t);
    void markTable_extend(HashTable *, VisitData_Header *, size_t);
    void markStructProto(const StructProto *);
    void processAllCoroutines();
    void cleanWeakTables();
    void finalizeUserdata(lua_State *);
    void processInternList();
    __declspec(noreturn) void yield(VisitData_Header *);
    int increment(lua_State *, GC_Call_Type, int);
};

// src: PC_PDB_2019 0x141a09780
int GarbageCollector::increment(lua_State *callingState, GC_Call_Type callType, int size)
{
    if (m_jumpPoint)
        return 0;
    jmp_buf jumpBuffer;
    m_jumpPoint = &jumpBuffer;
    int result = 0;
    do {
        if (setjmp(jumpBuffer)) {
            m_stepsLeft = m_stepLimit;
        } else {
            switch (m_phase) {
            case 0:
                m_resumeStack.m_numEntries = 0;
                m_startOfStateStackList = 0;
                m_endOfStateStackList = 0;
                m_currentState = 0;
                m_phase = 1;
                markState_extend(m_mainState, 0, 300);
            case 1:
                while (m_resumeStack.m_numEntries > 0) {
                    ResumeData_Entry &entry = m_resumeStack.m_storage[--m_resumeStack.m_numEntries];
                    switch (entry.State.h.m_type) {
                    case 8: {
                        lua_State *state = entry.State.m_state;
                        VisitData_State visit = {0, entry.State};
                        markState_common(state, &visit, 300);
                        break;
                    }
                    case 5: {
                        VisitData_Table visit = {0, entry.Table};
                        if (entry.Table.m_weakness)
                            markWeakTable(entry.Table.m_table, &visit, 299);
                        else
                            markTable_common(entry.Table.m_table, &visit, 300);
                        break;
                    }
                    case 7: {
                        VisitData_Userdata visit = {0, entry.Userdata};
                        markUserdata_common(visit.m_data.m_data, &visit, 300);
                        break;
                    }
                    case 9: {
                        VisitData_Closure visit = {0, entry.Closure};
                        markClosure_common(entry.Closure.m_closure, &visit, 300);
                        break;
                    }
                    case 10: {
                        VisitData_CClosure visit = {0, entry.CClosure};
                        markCClosure_common(entry.CClosure.m_cclosure, &visit, 300);
                        break;
                    }
                    case 12: {
                        VisitData_StructInst visit = {0, entry.Struct};
                        markStruct_common(entry.Struct.m_struct, &visit, 300);
                        break;
                    }
                    }
                }
                markGreyStack(300);
                if (m_safeTableValue.t & 15)
                    markTObject(&m_safeTableValue, 0, 300);
                if (m_safeValue.t & 15)
                    markTObject(&m_safeValue, 0, 300);
                for (LuaObject *obj = m_mainState->m_global->m_luaplusObjectList; obj; obj = obj->next)
                    markTObject(&obj->value, 0, 300);
                markStateStacks(300);
                for (CodeGenerator *gen = m_compiler; gen; gen = gen->m_next)
                    gen->markMethods(FUN_141a320e0);
                for (BytecodeReader *r = m_bytecodeReader; r; r = r->m_next)
                    if (Method *method = r->getReadMethod())
                        FUN_141a320e0(0, method);
                for (BytecodeWriter *w = m_bytecodeWriter; w; w = FUN_141a1d590(w))
                    markTable_extend(FUN_141a1d580(w), 0, 300);
                for (size_t i = 0; i < m_mainState->m_global->m_protoSize; ++i)
                    markStructProto(m_mainState->m_global->m_protoList[i]);
                m_memory->m_chunkColor = 1;
                m_phase = 2;
            case 2:
                processAllCoroutines();
                cleanWeakTables();
                m_phase = 3;
                m_lastBlackUD = reinterpret_cast<UserData *>(&m_mainState->m_global->m_userDataList);
                m_activeUD = m_mainState->m_global->m_userDataList.m_next;
            case 3:
                finalizeUserdata(callingState);
                m_phase = 4;
            case 4:
                processInternList();
                m_memory->m_chunkColor = 0;
                m_memory->initializeSweep();
                m_phase = 5;
            case 5:
                m_stepsLeft = m_memory->sweep(m_stepsLeft, m_costs.m_freeChunk, m_costs.m_sweepTraverse, m_target);
                if (m_stepsLeft < m_target)
                    yield(0);
                m_phase = 6;
            case 6:
                double pause = static_cast<double>(m_pauseMultiplier);
                pause *= 0.01;
                double used = static_cast<double>(m_memory->m_used);
                m_pauseTriggerMemoryUsage = static_cast<size_t>(used * pause);
                m_phase = 0;
            }
            result = 1;
        }
    } while (!result && m_target == INT_MIN);
    m_jumpPoint = 0;
    return result;
}
}
}
}   // namespace f4m_141a09780

// @f4 0x141a09cf0
namespace f4m_141a09cf0 {
struct Context_141a09cf0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint64_t counter;                   
};

struct AllocatedObject_141a09cf0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint64_t unk48;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
    uint64_t unk68;                     
    uint64_t unk70;                     
    uint64_t unk78;                     
    uint64_t unk80;                     
    uint64_t unk88;                     
    uint64_t unk90;                     
    uint64_t unk98;                     
    uint64_t unkA0;                     
    void* unkA8;                        
};

struct FunctionState_141a09cf0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    Context_141a09cf0* context;         
    AllocatedObject_141a09cf0* object;  
};

extern "C" uint8_t DAT_14383bd30;
extern "C" uint8_t DAT_142df8a98;
extern "C" uint8_t DAT_141a09ee0;

AllocatedObject_141a09cf0* FUN_141a03a80(Context_141a09cf0* context);
void FUN_141a042a0(AllocatedObject_141a09cf0* object, void* callback, int arg, void* name, int flags);

void FUN_141a09cf0(FunctionState_141a09cf0* state)
{
    AllocatedObject_141a09cf0* object = FUN_141a03a80(state->context);
    state->object = object;
    object->unkA8 = &DAT_14383bd30;
    FUN_141a042a0(state->object, &DAT_141a09ee0, 0, &DAT_142df8a98, 0);
    state->context->counter += (uint64_t)-16;
}
}   // namespace f4m_141a09cf0

// @f4 0x141a09d50
namespace f4m_141a09d50 {
// src: PC_PDB_2019 0x141a09d50

namespace hkbInternal {

struct HksObject {
    unsigned int type;
    unsigned int aux;
    unsigned __int64 value;
};

struct lua_State {
    char pad0[0x10];
    void* m_global;
    char pad1[0x48 - 0x18];
    HksObject* m_top;
    HksObject* m_base;
};

namespace hks {

struct State;

enum AllocTypes { ALLOC_USERDATA = 0x1b };

class MemoryManager {
public:
    void release(void* ptr, unsigned __int64 size, AllocTypes type);
};

struct UserData {
    unsigned __int64 header;
    UserData* next;
};

struct VisitData_Header;

void swap_state_contents(State* a, State* b);

class GarbageCollector {
private:
    void finalizeUserdata(lua_State* callingState);
    void createFinalizerState();
    __declspec(noreturn) void yield(VisitData_Header* visit);

    char pad0[0x48];
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    char pad1[0xb8 - 0x58];
    int m_finalizing;
    char pad3[0x148 - 0xbc];
    UserData* m_activeUD;
};

}

int hksi_lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);
float hks_obj_tonumber(lua_State* L, const HksObject* obj);

}

using namespace hkbInternal;
using namespace hkbInternal::hks;

static __forceinline void PushCopyOfTop(lua_State* L)
{
    HksObject* top = L->m_top;
    top[0] = top[-1];
    L->m_top = top + 1;
}

static __forceinline void ClearToLimit(lua_State* L)
{
    HksObject* limit = L->m_base + 1;
    for (HksObject* p = L->m_top; p < limit; ++p)
        p->type = 0;
    L->m_top = limit;
}

void GarbageCollector::finalizeUserdata(lua_State* callingState)
{
    m_finalizing = 1;
    if (!m_finalizerState)
        createFinalizerState();
    swap_state_contents(reinterpret_cast<State*>(callingState), reinterpret_cast<State*>(m_finalizerState));
    PushCopyOfTop(callingState);
    int err = hksi_lua_pcall(callingState, 0, 1, 0);
    while (err != 0) {
        UserData* next = m_activeUD->next;
        ClearToLimit(callingState);
        MemoryManager* memory = static_cast<MemoryManager*>(m_mainState->m_global);
        memory->release(m_activeUD, m_activeUD->header >> 10, ALLOC_USERDATA);
        m_activeUD = next;
        PushCopyOfTop(callingState);
        err = hksi_lua_pcall(callingState, 0, 1, 0);
    }
    int result = 0;
    if (callingState->m_base + 1 >= callingState->m_top)
        result = 0;
    else
        result = static_cast<int>(hks_obj_tonumber(callingState, callingState->m_base + 1));
    ClearToLimit(callingState);
    swap_state_contents(reinterpret_cast<State*>(callingState), reinterpret_cast<State*>(m_finalizerState));
    m_finalizing = 0;
    if (result)
        return;
    yield(0);
}
}   // namespace f4m_141a09d50

// @f4 0x141a09ee0
namespace f4m_141a09ee0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3f];
    void* m98; // +0x98
};

void FUN_141a09f30(void*, void*);
void FUN_141a0a040(void*, void*);

int FUN_141a09ee0(Object* apArg1)
{
    if ((unsigned __int64)apArg1->m10->m98 != -1)
    {
        FUN_141a09f30(&apArg1->m10->m58, apArg1);
        return 1;
    }
    FUN_141a0a040(&apArg1->m10->m58, apArg1);
    return 1;
}
}   // namespace f4m_141a09ee0

// @f4 0x141a09f30
namespace f4m_141a09f30 {
// src: PC_PDB_2019 0x141a09f30

namespace hkbInternal {

struct lua_State;

namespace hks {

struct UserData {
    unsigned __int64 m_header;
    void* m_payload;
};

struct GlobalHolder {
    char pad[0x10];
    void* releaseTarget;
};

struct GarbageCollector {
    int m_target;
    int m_stepsLeft;
    char pad0[0x20];
    int m_stepLimit2;
    char pad1[0x1c];
    void* m_holder;
    char pad2[0xf0];
    void* m_lastBlackUD;
    void* m_activeUD;

private:
    void finalizeUserdataWorker(lua_State*);
};

} // namespace hks

struct lua_State {
    char pad0[0x10];
    void* m_global;
    char pad1[0x30];
    void* m_finalizerStack;
    char pad2[0x08];
    int m_status;
};

} // namespace hkbInternal

extern "C" {
    int FUN_141a081b0(hkbInternal::hks::GarbageCollector*, hkbInternal::lua_State*, hkbInternal::hks::UserData*);
    void FUN_141a064d0(void*, hkbInternal::hks::UserData*, unsigned __int64, unsigned int);
}

void hkbInternal::hks::GarbageCollector::finalizeUserdataWorker(lua_State* callingState)
{
    UserData* ud = (UserData*)m_activeUD;
    void* stack;
    if (!ud) goto tail;

    for (;;)
    {
        void* next = ud->m_payload;
        int stepsLeft;
        if ((ud->m_header & 1) == 0)
        {
            UserData* last = (UserData*)m_lastBlackUD;
            last->m_payload = next;
            m_activeUD = ud;
            int steps = FUN_141a081b0(this, callingState, ud);
            GlobalHolder* holder = (GlobalHolder*)m_holder;
            next = ud->m_payload;
            unsigned __int64 size = ud->m_header >> 10;
            FUN_141a064d0(holder->releaseTarget, ud, size, 0x1b);
            stepsLeft = m_stepsLeft - steps;
        }
        else
        {
            m_lastBlackUD = ud;
            ud->m_header &= ~1ull;
            stepsLeft = m_stepsLeft - m_stepLimit2;
        }
        m_activeUD = next;
        if (stepsLeft < m_target) goto finish;
        m_stepsLeft = stepsLeft;
        ud = (UserData*)next;
        if (next) continue;
        goto tail;

    finish:
        stack = callingState->m_finalizerStack;
        *(unsigned int*)((char*)stack + 8) = 0;
        goto common;
    }

tail:
    m_lastBlackUD = (void*)((char*)callingState->m_global + 0x1f0);
    stack = callingState->m_finalizerStack;
    *(float*)((char*)stack + 8) = 1.0f;

common:
    *(unsigned int*)stack = 3;
    callingState->m_finalizerStack = (void*)((char*)stack + 0x10);
}
}   // namespace f4m_141a09f30
