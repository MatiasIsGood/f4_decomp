// src/f4staging/f4blk_141a00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a080b0
namespace f4m_141a080b0 {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;
    union { void* ptr; double n; } v;
};

namespace hks {

struct VisitData_Header;
struct StringEntry
{
    unsigned __int64 m_flags;       // 0x00
    unsigned __int64 m_header;      // 0x08

    bool IsFlagged() const { return ((unsigned int)m_flags & 1) != 0; }
    bool IsMarkedBit() const { return (m_header >> 62) & 1; }
};

struct StringTable;
}

struct lua_State;

namespace hks {

struct StringTable
{
    StringEntry** m_table;          // 0x00
    char pad08[4];
    unsigned int m_mask;            // 0x0c
    unsigned int removeItem(lua_State* L, unsigned int index);
};

}

struct GlobalState
{
    char pad00[0x1a8];
    hks::StringTable m_stringTable; // 0x1a8
};

struct lua_State
{
    char pad00[0x10];
    GlobalState* m_global;          // 0x10
};

namespace hks {

struct HksGcWeights
{
    int w0;                         // 0x0c
    char pad[0x18 - 4];
    int w6;                         // 0x24
    char pad2[0x30 - 0x18 - 4];
};

class GarbageCollector
{
public:
    void processInternList();
private:
    __declspec(noreturn) void yield(VisitData_Header* h);

    int m_target;                   // 0x00
    int m_stepsLeft;                // 0x04
    int m_stepLimit;                // 0x08
    HksGcWeights m_costs;           // 0x0c
    int m_unit;                     // 0x3c
    char pad40[8];
    lua_State* m_mainState;         // 0x48
    char pad50[0x134 - 0x50];
    unsigned int m_stringTableIndex;// 0x134
    unsigned int m_stringTableSize; // 0x138
};

// src: PC_PDB_2019 0x141a080b0
void GarbageCollector::processInternList()
{
    lua_State* L = m_mainState;
    StringTable& table = L->m_global->m_stringTable;
    unsigned int size = table.m_mask + 1;
    if (size != m_stringTableSize)
    {
        m_stringTableSize = size;
        m_stringTableIndex = 0;
    }
    unsigned int index = m_stringTableIndex;
    int stepsLeft = m_stepsLeft;
    while (index < size)
    {
        StringEntry* e = table.m_table[table.m_mask & index];
        if (!e || (e->m_header & 0x8000000000000000ULL))
        {
            index++;
            continue;
        }
        if (!e->IsFlagged() && !e->IsMarkedBit())
        {
            index = table.removeItem(L, index);
            stepsLeft -= m_costs.w0;
        }
        else
        {
            e->m_flags &= ~1ULL;
            index++;
        }
        stepsLeft -= m_costs.w6;
        m_stringTableIndex = index;
        if (stepsLeft < m_target)
            yield(0);
    }
    m_stepsLeft = stepsLeft;
    m_stringTableIndex = 0;
}

}
}
}   // namespace f4m_141a080b0

// @f4 0x141a081b0
namespace f4m_141a081b0 {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;         // 0x00
    union
    {
        void* ptr;
        double n;
    } v;                    // 0x08
};

struct lua_State;

namespace hks {

struct Metatable;
enum Metamethod { MM_GC = 15 };

struct ChunkHeader { char pad[16]; };

struct UserData : public ChunkHeader
{
    void* m_env;            // 0x10
    Metatable* m_meta;      // 0x18
    char m_data[8];         // 0x20
};

struct ApiStack
{
    HksObject* m_top;       // 0x00
    char pad08[0x20 - 8];
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);

struct HksGcWeights
{
    int w0;
    int w1;
    int w2;
    char pad[48 - 12];
};

class GarbageCollector
{
public:
    int finalize(lua_State* s, UserData* ud);

    int m_target;           // 0x00
    int m_stepsLeft;        // 0x04
    int m_stepLimit;        // 0x08
    HksGcWeights m_costs;   // 0x0c
    int m_unit;             // 0x3c
    char pad40[8];          // 0x40
    lua_State* m_mainState; // 0x48
};

}

struct lua_State : public hks::ChunkHeader
{
    char pad10[8];
    char pad18[0x48 - 0x18];
    hks::ApiStack m_apistack;   // 0x48
};

void hksi_lua_call(lua_State* s, int nargs, int nresults);

inline bool isNil(HksObject o) { return (o.t & 0xf) == 0; }

// src: PC_PDB_2019 0x141a081b0
int hks::GarbageCollector::finalize(lua_State* s, UserData* ud)
{
    if (ud->m_meta)
    {
        HksObject gc = HKS_METATABLE_GET(m_mainState, ud->m_meta, MM_GC);
        if (!isNil(gc))
        {
            HksObject* top = s->m_apistack.m_top;
            top[0] = gc;
            HksObject self;
            self.t = 7;
            self.v.ptr = ud;
            top[1] = self;
            s->m_apistack.m_top = top + 2;
            hksi_lua_call(s, 1, 0);
            return m_costs.w2;
        }
    }
    return m_costs.w1;
}

}
}   // namespace f4m_141a081b0

// @f4 0x141a08260
namespace f4m_141a08260 {
// src: PC_PDB_2019 0x141a08260  hkbInternal::hks::GarbageCollector::markMethod
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned int pad; void* v; };
namespace hks {
class InternString;
struct LocalName { InternString* name; unsigned __int64 range; };
struct DebugInfo {
    char pad0[0x18];
    unsigned int nUpvals;
    InternString** upvals;
    InternString* source;
    InternString* name;
    unsigned int nLocals;
    LocalName* locals;
};
class Method;
class GarbageCollector {
public:
    static int markMethod(Method* m);
private:
    static int markInternString(InternString* s);
};
class Method {
public:
    unsigned __int64 flags;
    char pad0[0x28 - 8];
    unsigned int nConst;
    HksObject* consts;
    unsigned int nChildren;
    Method** children;
    DebugInfo* debug;
};
int GarbageCollector::markMethod(Method* m)
{
    m->flags |= 1;
    int r = 1;
    unsigned int i;
    if (m->debug) {
        if (m->debug->source) { markInternString(m->debug->source); r = 2; }
        if (m->debug->name) { markInternString(m->debug->name); ++r; }
        for (i = 0; i < m->debug->nLocals; ++i)
            markInternString(m->debug->locals[i].name);
        r += m->debug->nLocals;
        for (i = 0; i < m->debug->nUpvals; ++i)
            markInternString(m->debug->upvals[i]);
        r += m->debug->nUpvals;
    }
    for (i = 0; i < m->nConst; ++i) {
        HksObject* o = &m->consts[i];
        if ((o->t & 0xf) == 4) {
            markInternString((InternString*)o->v);
            ++r;
        }
    }
    for (i = 0; i < m->nChildren; ++i)
        r += markMethod(m->children[i]);
    return r;
}
}
}
}   // namespace f4m_141a08260

// @f4 0x141a08390
namespace f4m_141a08390 {
struct Item_141a08390 {
    uint64_t first;            
    uint64_t* flags;           
};

struct Manager_141a08390 {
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
    Item_141a08390* items;     
    uint64_t itemCount;        
    uint64_t unk88;            
    uint64_t** sorted;         
    uint64_t unk98;            
    uint64_t sortedCount;      
};

extern "C" int DAT_141a31fb0(const void* a, const void* b);
extern "C" void (__cdecl *DAT_142c17a90)(void* base, size_t count, size_t size, int (__cdecl *compare)(const void*, const void*));

void FUN_141a093f0(Manager_141a08390* self, Item_141a08390* entry, int index, uint64_t param);
void FUN_141a08980(Manager_141a08390* self, uint64_t* key, int index, uint64_t param);

void FUN_141a08390(Manager_141a08390* self, uint64_t arg2)
{
    if (self->items != nullptr)
    {
        Item_141a08390* item = self->items + self->itemCount - 1;
        while (item >= self->items)
        {
            Item_141a08390 entry;
            entry.first = item->first;
            uint64_t* flags = item->flags;
            *flags &= ~1ULL;
            --self->itemCount;
            entry.flags = flags;
            --item;
            FUN_141a093f0(self, &entry, 0, arg2 - 1);
        }
    }

    if (self->sorted != nullptr && self->unk98 > 0)
    {
        DAT_142c17a90(self->sorted, self->sortedCount, 8, DAT_141a31fb0);
        uint64_t** p = self->sorted + self->sortedCount - 1;
        while (p >= self->sorted)
        {
            uint64_t* key = *p;
            do
            {
                --self->sortedCount;
                --p;
            } while (p >= self->sorted && *p == key);
            *key &= ~1ULL;
            FUN_141a08980(self, key, 0, arg2 - 1);
        }
    }
}
}   // namespace f4m_141a08390

// @f4 0x141a084c0
namespace f4m_141a084c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
namespace hks
{
struct InternString
{
    uint64_t unknown000;
    uint64_t unknown008;
};
}
}

int FUN_141a084c0(hkbInternal::hks::InternString* object)
{
    if ((object->unknown008 & 0x8000000000000000ull) == 0)
    {
        uint32_t wasUnmarked = ~(uint32_t)object->unknown000 & 1;
        object->unknown000 |= 1;
        return wasUnmarked;
    }
    return 0;
}
}   // namespace f4m_141a084c0

// @f4 0x141a084f0
namespace f4m_141a084f0 {
namespace hkbInternal {
namespace hks {

struct HashTable;
struct Metatable;

struct ChunkHeader {
    union {
        uint64_t m_flags;
        struct {
            uint8_t m_marked : 1;
        };
    };
    uint64_t m_unk08;
};

struct UserData : ChunkHeader {
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

struct VisitData_Header {
    VisitData_Header* m_prev;
};

struct VisitData_Userdata : VisitData_Header {
    int m_type;
    UserData* m_userdata;
};

struct HksGcWeights {
    int m_weights[12];
};

class GarbageCollector {
public:
    void checkDepth(unsigned __int64 depthCount, VisitData_Header* visitData);

private:
    void markUserdata_extend(UserData* data, VisitData_Header* prev, unsigned __int64 depthCount);
    void markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount);
    void markTable_extend(HashTable* table, VisitData_Header* prev, unsigned __int64 depthCount);
    __declspec(noreturn) void yield(VisitData_Header* visitData);

    int m_target;
    int m_stepsLeft;
    int m_stepLimit;
    HksGcWeights m_costs;
    int m_unit;
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a084f0
void hkbInternal::hks::GarbageCollector::markUserdata_extend(UserData* data, VisitData_Header* prev, unsigned __int64 depthCount)
{
    if (!data->m_marked) {
        data->m_flags |= 1;
        m_stepsLeft -= m_costs.m_weights[5];
        VisitData_Userdata visitData;
        visitData.m_prev = prev;
        visitData.m_type = 7;
        visitData.m_userdata = data;
        if (data->m_env != NULL) {
            markTable_extend(data->m_env, &visitData, depthCount - 1);
        }
        if (m_stepsLeft < m_target) {
            yield(&visitData);
        }
        checkDepth(depthCount, &visitData);
        markUserdata_common(data, &visitData, depthCount);
    }
}
}   // namespace f4m_141a084f0

// @f4 0x141a08590
namespace f4m_141a08590 {
// src: PC_PDB_2019 0x141a08590

namespace hkbInternal
{
namespace hks
{
    struct HashTable;
    class StructInst;
    struct Metatable;
    struct VisitData_Header;
    struct VisitData_Userdata;

    // The allocation header every collectable userdata block starts with.
    struct ChunkHeader
    {
        uint64_t m_flags;   // 0x00
        uint64_t m_size;    // 0x08
    };

    // A userdata block: the header, its environment table, its metatable and the payload.
    struct UserData : ChunkHeader
    {
        HashTable* m_env;    // 0x10
        Metatable* m_meta;   // 0x18
        char m_data[8];      // 0x20
    };

    class GarbageCollector
    {
    private:
        void markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount);
        void markTable_extend(HashTable* table, VisitData_Header* visitData, unsigned __int64 depthCount);
        void markStruct_extend(StructInst* inst, VisitData_Header* visitData, unsigned __int64 depthCount);
    };

    // Marks one userdata. The metatable pointer carries a tag in its low bit: a set bit means the
    // userdata's metatable is a struct instance, a clear bit means it is a hash table.
    void GarbageCollector::markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount)
    {
        Metatable* meta = data->m_meta;
        if (!meta)
            return;

        --depthCount;

        if ((uintptr_t)meta & 1)
            markStruct_extend((StructInst*)((uintptr_t)meta & ~(uintptr_t)1), (VisitData_Header*)visitData, depthCount);
        else
            markTable_extend((HashTable*)meta, (VisitData_Header*)visitData, depthCount);
    }
}
}
}   // namespace f4m_141a08590

// @f4 0x141a085c0
namespace f4m_141a085c0 {
struct State {
    union { uintptr_t markBits; unsigned char markByte; };
    char stackAndGlobals[0x60];
    void* pending;
    char environment[0x38];
    void* name;
    void* owner;
    State* next;
};
struct VisitHeader { VisitHeader* previous; };
struct StateVisit : VisitHeader {
    int type;
    State* state;
    int stage;
    void* pending;
};
void FUN_141a084c0(void* name);
struct GarbageCollector {
    int target, stepsLeft;
    char costTable[0x18];
    int stateCost;
    char collectorState[0xac];
    State* head;
    State* tail;
    void FUN_141a0a770(size_t depth, VisitHeader*);
    void FUN_141a086b0(State*, StateVisit*, size_t);
    __declspec(noreturn) void FUN_141a0a810(VisitHeader*);
    void FUN_141a085c0(State*, VisitHeader*, size_t);
};
void GarbageCollector::FUN_141a085c0(State* state, VisitHeader* previous, size_t depth) {
    if (state->markByte & 1)
        return;
    state->markBits |= 1;
    StateVisit visit;
    visit.previous = previous;
    visit.type = 8;
    visit.state = state;
    visit.stage = 0;
    visit.pending = state->pending;
    stepsLeft -= stateCost;
    if (state->name) {
        FUN_141a084c0(state->name);
        stepsLeft -= stateCost;
    }
    state->next = 0;
    if (head)
        tail->next = state;
    else
        head = state;
    tail = state;
    if (stepsLeft < target)
        FUN_141a0a810(&visit);
    FUN_141a0a770(depth, &visit);
    FUN_141a086b0(state, &visit, depth);
}
}   // namespace f4m_141a085c0

// @f4 0x141a086b0
namespace f4m_141a086b0 {
typedef uint64_t code_t(...);


void FUN_141a085c0(int *a1,uint64_t * __restrict a2,uint64_t a3,int64_t a4);
void FUN_141a08980(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141a093f0(int *a1, uint32_t *a2, uint64_t, uint64_t);

void FUN_141a086b0(int64_t a1,int64_t a2,int64_t a3,uint64_t a4)
{
  uint64_t *pu1;
  
  switch(*(int *)(0x18 + a3)) {
  case 0:
    pu1 = *(uint64_t **)(a3 + 0x20);
    while (pu1 != (uint64_t *)0x0) {
      *pu1 = *pu1 | 1;
      *(int *)(a1 + 4) = *(int *)(a1 + 4) - *(int32_t *)(a1 + 0x20);
      FUN_141a093f0((int *)(a1),(uint32_t *)(pu1[4]),a3,-2 + a4);
      pu1 = (uint64_t *)pu1[5];
      *(uint64_t **)(0x20 + a3) = pu1;
    }
    *(uint32_t *)(a3 + 0x18) = 1;
  case 1:
    *(int32_t *)(a3 + 0x18) = 2;
    FUN_141a08980(a1,*(uint64_t *)(a2 + 0x78),a3,a4 + -1);
switchD_141a086e8_caseD_2:
    if (*(uint64_t *)(*(int64_t *)(a2 + 0x10) + 0x200) == a2) {
      *(uint32_t *)(a3 + 0x18) = 3;
      FUN_141a08980(a1,*(uint64_t *)(*(int64_t *)(0x10 + a2) + 0x1d0u),a3, a4 + -1);
switchD_141a086e8_caseD_3:
      *(uint32_t *)(a3 + 0x18) = 4;
      FUN_141a08980(a1,*(uint64_t *)(*(int64_t *)(0x10 + a2) + 0x1e8),a3, a4 + -1);
      goto switchD_141a086e8_caseD_4;
    }
    break;
  case 2:
    goto switchD_141a086e8_caseD_2;
  case 3:
    goto switchD_141a086e8_caseD_3;
  case 4:
switchD_141a086e8_caseD_4:
    *(uint32_t *)(0x18 + a3) = 5;
  case 5:
    if (*(int64_t *)(a1 + 0x50) != 0) {
      FUN_141a085c0((int *)(a1),(uint64_t *)(*(int64_t *)(a1 + 0x50)),a3,a4);
    }
    break;
  default:
    break;
  }
  return;
}
}   // namespace f4m_141a086b0

// @f4 0x141a087f0
namespace f4m_141a087f0 {
struct Item_141a087f0 {
    void* target;                 
    void* unk08;                  
    void* unk10;                  
};

struct Object_141a087f0 {
    uint64_t count;               
    uint64_t unk08;               
    uint64_t unk10;               
    void* first;                  
    Item_141a087f0 items[1];      
};

void FUN_141a084c0(void* target);

void FUN_141a087f0(void* unused, Object_141a087f0* object)
{
    FUN_141a084c0(object->first);
    for (uint64_t i = 0; i < object->count; ++i) {
        uint8_t index = (uint8_t)i;
        FUN_141a084c0(object->items[index].target);
    }
}
}   // namespace f4m_141a087f0

// @f4 0x141a08840
namespace f4m_141a08840 {
struct GarbageCollector_141a08840 {
    int m_target;              
    int m_stepsLeft;           
    uint8_t unk08[0x18];       
    int unk20;                 
};

struct CClosure_141a08840 {
    union {
        uint64_t flags;        
        uint8_t mark;          
    };
    uint8_t unk08[0x18];       
    int16_t unk20;             
};

struct VisitData_141a08840 {
    void* prev;                
    uint32_t unk08;            
    CClosure_141a08840* cc;    
    int32_t unk18;             
};

void FUN_141a0a770(GarbageCollector_141a08840* collector, uint64_t depthCount, VisitData_141a08840* visitData);
void FUN_141a088d0(GarbageCollector_141a08840* collector, CClosure_141a08840* cc, VisitData_141a08840* visitData, uint64_t depthCount);
__declspec(noreturn) void FUN_141a0a810(GarbageCollector_141a08840* collector, VisitData_141a08840* visitData);

// src: PC_PDB_2019 0x141a08840
void FUN_141a08840(GarbageCollector_141a08840* collector, CClosure_141a08840* cc, void* prev, uint64_t depthCount)
{
    if (cc->mark & 1)
        return;

    cc->flags |= 1;

    int16_t count = cc->unk20;
    VisitData_141a08840 visitData;
    (&visitData.prev)[0] = prev;
    visitData.unk18 = count;
    int stepsLeft = collector->m_stepsLeft;
    (&visitData.unk08)[0] = 10;
    stepsLeft -= collector->unk20;
    (&visitData.cc)[0] = cc;

    if (stepsLeft < collector->m_target) {
        FUN_141a0a810(collector, &visitData);
    } else {
        collector->m_stepsLeft = stepsLeft;
        FUN_141a0a770(collector, depthCount, &visitData);
        FUN_141a088d0(collector, cc, &visitData, depthCount);
    }
}
}   // namespace f4m_141a08840

// @f4 0x141a088d0
namespace f4m_141a088d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
};

void FUN_141a084c0(void*);
void FUN_141a08980(void*, void*, Object*, void*);
void FUN_141a093f0(void*, void*, Object*, void*);

void FUN_141a088d0(void* apArg1, Object2* apArg2, Object* apArg3, void* apArg4)
{
    int value5 = apArg3->m18;
    if (apArg3->m18 != 0)
    {
        int value = apArg3->m18;
        int value2 = apArg3->m18 - 1;
        int cur = value;
        int cur2 = value2;
        do
        {
            apArg3->m18 = cur2;
            FUN_141a093f0(apArg1, (uint8_t*)apArg2 + (((__int64)cur2 + 3) << 4), apArg3, (uint8_t*)apArg4 - 1);
            cur = cur - 1;
            cur2 = cur2 - 1;
        } while ((cur) != 0);
        value5 = cur;
    }
    if (apArg2->m28 != 0)
    {
        FUN_141a084c0(apArg2->m28);
    }
    if (apArg2->m18 != 0)
    {
        FUN_141a08980(apArg1, apArg2->m18, apArg3, (uint8_t*)apArg4 - 1);
    }
}
}   // namespace f4m_141a088d0

// @f4 0x141a08980
namespace f4m_141a08980 {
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
// src: reasoned name (the low four bits of the tag are the basic type; 4 = string)
enum
{
    TSTRING = 4
};

// src: reasoned name (metamethod index; 0 = __mode)
enum Metamethod
{
    HKS_METAMETHOD_MODE = 0
};

struct Metatable;
class StructInst;

// src: PC_PDB_2019 (hkbInternal::hks::InternString; the length keeps two flag bits on top)
struct InternString
{
    void* m_next;                         // 00
    unsigned __int64 m_lengthbits;        // 08
    unsigned int m_hash;                  // 10
    char m_data[1];                       // 14

    unsigned __int64 getLength() const { return m_lengthbits & 0x3FFFFFFFFFFFFFFFull; }
    const char* getData() const { return m_data; }
};

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;             // 00: bit 0 = marked
    ChunkHeader* m_next;                  // 08
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48; only the metatable is read here)
struct HashTable : public ChunkHeader
{
    Metatable* m_meta;                    // 10
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes)
struct VisitData_Header
{
    VisitData_Header* m_prev;             // 00
};

// src: reasoned name (resume point of a table walk: kind, table, array index, hash index and the weak mode bits)
struct ResumeData_Table
{
    int m_type;                           // 08
    HashTable* m_table;                   // 10
    unsigned int m_arrayIndex;            // 18
    unsigned int m_hashIndex;             // 1c
    int m_weakMode;                       // 20: bit 0 weak values, bit 1 weak keys
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Table, 0x28)
struct VisitData_Table
{
    VisitData_Header h2;
    ResumeData_Table m_data;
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

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* meta, Metamethod method);

class GarbageCollector
{
public:
    void checkDepth(unsigned __int64 depthCount, VisitData_Header* prev);

private:
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markWeakTable(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void pushWeakTable(HashTable* t, int weakMode);
    __declspec(noreturn) void yield(VisitData_Header* resume);   // jumps back to m_jumpPoint

    int m_target;                         // 00
    int m_stepsLeft;                      // 04
    int m_stepLimit;                      // 08
    HksGcWeights m_costs;                 // 0C
    int m_unit;                           // 3C
    void* m_jumpPoint;                    // 40
    lua_State* m_mainState;               // 48
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: both accessors take the object by value: the game copies all 16 bytes (movups) and reads the tag and the
// pointer from that copy.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (the string a value holds)
inline const InternString* getString(HksObject obj)
{
    return (const InternString*)obj.v.ptr;
}

// src: PC_PDB_2019 0x141a08980
void GarbageCollector::markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount)
{
    if (t->m_flags & 1)
        return;

    int weakMode = 0;
    if (t->m_meta)
    {
        const HksObject mode = HKS_METATABLE_GET(m_mainState, t->m_meta, HKS_METAMETHOD_MODE);
        if (getBasicType(mode) == TSTRING)
        {
            const InternString* str = getString(mode);
            const unsigned __int64 len = str->getLength();
            const char* p = str->getData();
            for (unsigned __int64 i = 0; i < len; ++i)
            {
                if (p[i] == 'k')
                    weakMode |= 2;
                else if (p[i] == 'v')
                    weakMode |= 1;
            }
        }
    }

    VisitData_Table visitData;
    visitData.h2.m_prev = prev;
    visitData.m_data.m_type = 5;
    visitData.m_data.m_table = t;
    visitData.m_data.m_arrayIndex = 0;
    visitData.m_data.m_hashIndex = 0;
    visitData.m_data.m_weakMode = weakMode;

    if (weakMode)
        pushWeakTable(t, weakMode);
    t->m_flags |= 1;

    Metatable* meta = t->m_meta;
    if (meta)
    {
        if ((unsigned __int64)meta & 1)
            markStruct_extend((StructInst*)((unsigned __int64)meta & ~1ull), &visitData.h2, depthCount - 1);
        else
            markTable_extend((HashTable*)meta, &visitData.h2, depthCount - 1);
    }

    const int stepsLeft = m_stepsLeft - m_costs.m_markObject;
    if (stepsLeft < m_target)
        yield(&visitData.h2);
    m_stepsLeft = stepsLeft;

    checkDepth(depthCount, &visitData.h2);
    if (weakMode)
        markWeakTable(t, &visitData, depthCount - 1);
    else
        markTable_common(t, &visitData, depthCount);
}
}
}
}   // namespace f4m_141a08980

// @f4 0x141a08ae0
namespace f4m_141a08ae0 {
namespace hkbInternal {

struct HksObject {
    unsigned int m_type;
    unsigned int m_pad;
    unsigned __int64 m_value;
};

namespace hks {

struct Metatable;
struct VisitData_Header {
    unsigned __int64 m_flags;
};

struct ResumeData_Table {
    unsigned __int64 m_field0;
    unsigned __int64 m_field8;
    unsigned int m_arrayIndex;
    unsigned int m_hashIndex;
    unsigned __int64 m_field24;
};

struct VisitData_Table {
    VisitData_Header h2;
    ResumeData_Table m_data;
};

struct Node;

struct HashTable {
    unsigned __int64 m_chunk0;
    unsigned __int64 m_chunk8;
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    unsigned int m_pad48;
    Node* m_freeNode;
    Node* m_lastNode;
};

struct Node {
    HksObject m_value;
    HksObject m_key;
};

inline unsigned int objectType(HksObject obj) { return obj.m_type & 0xF; }

class GarbageCollector {
    void markTRegister(HksObject value, VisitData_Header* visitData, unsigned __int64 depthCount);

    // src: PC_PDB_2019 0x141a08ae0
    void markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
};

void GarbageCollector::markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount)
{
    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    unsigned int arraySize = t->m_arraySize;

    while (arrayIndex < arraySize) {
        HksObject* array = t->m_arrayPart;
        markTRegister(array[arrayIndex], &visitData->h2, depthCount - 1);
        visitData->m_data.m_arrayIndex = ++arrayIndex;
    }

    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    unsigned int hashEnd = t->m_mask + 1;
    Node* nodes = t->m_hashPart;

    while (hashIndex < hashEnd) {
        Node& node = nodes[hashIndex];
        if (objectType(node.m_key) != 0) {
            markTRegister(node.m_value, &visitData->h2, depthCount - 1);
            markTRegister(node.m_key, &visitData->h2, depthCount - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a08ae0

// @f4 0x141a08bf0
namespace f4m_141a08bf0 {
namespace hkbInternal
{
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
// src: reasoned name (the low four bits of the tag are the basic type; 4 = string)
enum
{
    TNIL = 0,
    TSTRING = 4
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader; not read here)
struct ChunkHeader
{
    void* m_next;
    unsigned __int64 m_flags;
};

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes; not read here)
struct VisitData_Header
{
    unsigned __int64 m_header;
};

// src: reasoned name (resume point of a table walk: array index, hash index and the weak mode bits)
struct ResumeData_Table
{
    unsigned __int64 m_unk00;
    unsigned __int64 m_unk08;
    unsigned int m_arrayIndex;  // 0x10
    unsigned int m_hashIndex;   // 0x14
    unsigned int m_weakMode;    // 0x18: bit 0 weak values, bit 1 weak keys
    unsigned int m_pad1c;
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Table, 0x28)
struct VisitData_Table
{
    VisitData_Header h2;
    ResumeData_Table m_data;
};

class GarbageCollector
{
private:
    void markWeakTable(HashTable* h, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markTRegister(HksObject obj, VisitData_Header* visitData, unsigned __int64 depthCount);
};

// src: PC_PDB_2019 0x141a08bf0
void GarbageCollector::markWeakTable(HashTable* h, VisitData_Table* visitData, unsigned __int64 depthCount)
{
    // Q14: keys' flag declared before the values' flag (the order sets the game's register choice).
    const int markKeys = !((visitData->m_data.m_weakMode >> 1) & 1);
    const int markValues = !(visitData->m_data.m_weakMode & 1);

    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    const unsigned int arraySize = h->m_arraySize;
    while (arrayIndex < arraySize)
    {
        HksObject* obj = &h->m_arrayPart[arrayIndex];   // Q14: one array-part load per entry, as the game
        if (markValues || getBasicType(*obj) == TSTRING)
            markTRegister(*obj, &visitData->h2, depthCount - 1);
        ++arrayIndex;
        visitData->m_data.m_arrayIndex = arrayIndex;
    }

    const unsigned int hashSize = h->m_mask + 1;
    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    HashTable::Node* nodes = h->m_hashPart;
    while (hashIndex < hashSize)
    {
        HashTable::Node* n = &nodes[hashIndex];
        if (getBasicType(n->m_value) != TNIL)
        {
            if (markKeys || getBasicType(n->m_key) == TSTRING)
                markTRegister(n->m_key, &visitData->h2, depthCount - 1);
            if (markValues || getBasicType(n->m_value) == TSTRING)
                markTRegister(n->m_value, &visitData->h2, depthCount - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}
}
}
}   // namespace f4m_141a08bf0

// @f4 0x141a08d50
namespace f4m_141a08d50 {
struct Writer_141a08d50
{
    int limit;                  
    int position;               
    int unk08;                  
    int unk0c;                  
    int unk10;                  
    int unk14;                  
    int unk18;                  
    int unk1c;                  
    int start;                  
};

struct Record_141a08d50
{
    void* item;                 
    uint32_t unk08;             
    uint64_t* state;            
    uint32_t unk18;             
};

struct FlagByte_141a08d50
{
    uint8_t flag;               
};

extern "C" void FUN_141a0a770(Writer_141a08d50* writer, void* arg, Record_141a08d50* record);
extern "C" void FUN_141a08de0(Writer_141a08d50* writer, uint64_t* state, Record_141a08d50* record, void* arg);
extern "C" __declspec(noreturn) void FUN_141a0a810(Writer_141a08d50* writer, Record_141a08d50* record);

void FUN_141a08d50(Writer_141a08d50* writer, uint64_t* state, void* item, void* arg)
{
    if ((((FlagByte_141a08d50*)state)->flag & 1) == 0)
    {
        *state |= 1;
        int available = writer->position - writer->start;
        Record_141a08d50 record = { item, 12, state, 0 };
        if (available >= writer->limit)
        {
            writer->position = available;
            FUN_141a0a770(writer, arg, &record);
            FUN_141a08de0(writer, state, &record, arg);
        }
        else
        {
            FUN_141a0a810(writer, &record);
        }
    }
}
}   // namespace f4m_141a08d50

// @f4 0x141a08de0
namespace f4m_141a08de0 {
// src: PC_PDB_2019 0x141a08de0 (function name, parameter names)

namespace hkbInternal
{

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct lua_State;

namespace hks
{

class InternString;
struct HashTable;
struct HksClosure;
struct UserData;
struct cclosure;
class StructInst;
class StructProto;
class StructSlot;

} // namespace hks

// src: PDB 1.10.155 (union, the size, 0x8)
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x10)
struct HksObject
{
    unsigned int t;
    unsigned int unknown004;
    HksValue v;
};

namespace hks
{

enum StructSlotType
{
    HKS_SLOT_NORMAL = 0,
    HKS_SLOT_META = 1,
    HKS_SLOT_BACKING = 2,
    HKS_SLOT_PADDING = 3
};

// src: PDB 1.10.155 (class, member, the size, 0x8)
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PDB 1.10.155 (class, base, member, the size, 0x10)
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x18)
class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char unknown00b;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    unsigned char unknown012[6];
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x38)
class StructProto
{
public:
    StructSlot* getSlotMaleable(unsigned int index);

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    unsigned short unknown016;
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x20)
class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return reinterpret_cast<const StructProto*>(m_slotStorage[1].ptr); }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const
    {
        unsigned __int64 slot = offset & 7;
        unsigned __int64 index = static_cast<unsigned __int64>(offset) & 0xfffffffffffffff8ULL;
        return static_cast<HksObjectType>(reinterpret_cast<const unsigned char*>(m_slotStorage + index)[slot]);
    }
    HksValue getValuePosOffset(const unsigned int offset) const { return m_slotStorage[offset]; }

    HksValue m_slotStorage[2];
};

// src: PDB 1.10.155 (struct, member, the size, 0x8)
struct VisitData_Header
{
    VisitData_Header* m_prev;
};

// src: PDB 1.10.155 (struct, member, the size, 0x4)
struct ResumeData_Header
{
    HksObjectType m_type;
    unsigned int unknown004;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct ResumeData_StructInst
{
    ResumeData_Header h;
    StructInst* m_struct;
    unsigned int m_slotIndex;
    unsigned int unknown014;
};

// src: PDB 1.10.155 (struct, base member and data member, the size, 0x20)
struct VisitData_StructInst
{
    VisitData_Header h2;
    ResumeData_StructInst m_data;
};

// src: PDB 1.10.155 (class, the size, 0x150)
class GarbageCollector
{
private:
    void markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_common(StructInst* t, VisitData_StructInst* visitData, unsigned __int64 depthCount);

    unsigned char unknown000[0x150];
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a08de0
void hkbInternal::hks::GarbageCollector::markStruct_common(StructInst* t, VisitData_StructInst* visitData,
                                                           unsigned __int64 depthCount)
{
    const StructProto* proto = t->getProto();
    unsigned __int64 slotsSize = proto->m_slotsSize;
    unsigned int slotIndex = visitData->m_data.m_slotIndex;
    while (slotIndex < slotsSize)
    {
        const StructSlot* slot = &proto->m_slots[slotIndex];
        if (slot->m_specialSlot == HKS_SLOT_NORMAL)
        {
            if (t->getValueTypePosOffset(slot->m_slotPosIndex) != TNIL)
            {
                HksObject obj;
                obj.t = t->getValueTypePosOffset(slot->m_slotPosIndex) & 0xf;
                obj.v = t->getValuePosOffset(slot->m_slotPosIndex);
                markTRegister(obj, &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_META)
        {
            void* ptr = t->m_slotStorage[2].ptr;
            if (ptr)
            {
                if (reinterpret_cast<unsigned __int64>(ptr) & 1)
                    markStruct_extend(reinterpret_cast<StructInst*>(reinterpret_cast<unsigned __int64>(ptr) & ~1ULL),
                                      &visitData->h2, depthCount - 1);
                else
                    markTable_extend(static_cast<HashTable*>(ptr), &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_BACKING)
        {
            HashTable* table = t->m_slotStorage[slot->m_slotPosIndex].table;
            if (table)
                markTable_extend(table, &visitData->h2, depthCount - 1);
        }
        visitData->m_data.m_slotIndex = ++slotIndex;
    }
}
}   // namespace f4m_141a08de0

// @f4 0x141a08f20
namespace f4m_141a08f20 {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct ChunkHeader
{
    uint64_t m_flags;       // 0x00
    uint64_t m_extra;       // 0x08
    bool isMarked() const { return (m_flags & 1) != 0; }
    void mark() { m_flags |= 1; }
};

struct HksClosure : public ChunkHeader
{
    char pad10[64 - 16];
};

struct VisitData_Header
{
    VisitData_Header* m_prev;       // 0x00
};

struct VisitData_Closure : public VisitData_Header
{
    int m_type;                     // 0x08
    HksClosure* m_closure;          // 0x10
    int m_state;                    // 0x18
};

struct HksGcWeights
{
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;
    int w5;
    char pad[48 - 24];
};

class GarbageCollector
{
public:
    void checkDepth(uint64_t depthCount, VisitData_Header* visitData);

    int m_target;           // 0x00
    int m_stepsLeft;        // 0x04
    int m_stepLimit;        // 0x08
    HksGcWeights m_costs;   // 0x0c
    char pad3c[336 - 0x3c];

private:
    void markClosure_common(HksClosure* c, VisitData_Closure* visitData, uint64_t depthCount);
    void markClosure_extend(HksClosure* c, VisitData_Header* prev, uint64_t depthCount);
    __declspec(noreturn) void yield(VisitData_Header* visitData);
};

// src: PC_PDB_2019 0x141a08f20
void GarbageCollector::markClosure_extend(HksClosure* c, VisitData_Header* prev, uint64_t depthCount)
{
    if (!c->isMarked())
    {
        c->mark();
        VisitData_Closure visitData;
        visitData.m_prev = prev;
        visitData.m_type = 9;
        visitData.m_closure = c;
        visitData.m_state = -2;
        int stepsLeft = m_stepsLeft - m_costs.w5;
        if (stepsLeft < m_target)
            yield(&visitData);
        m_stepsLeft = stepsLeft;
        checkDepth(depthCount, &visitData);
        markClosure_common(c, &visitData, depthCount);
    }
}

}}
}   // namespace f4m_141a08f20
