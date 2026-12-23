// src/f4staging/f4blk_141a30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141a34220
namespace f4m_141a34220 {
struct ScriptContext_141a338d0;

struct Stack_141a34220 {
    uint8_t unk00[0x48];
    uint8_t* top;
};

struct Context_141a34220 {
    Stack_141a34220* stack;
};

struct Value_141a34220 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Arg_141a34220 {
    uint8_t unk00[0x20];
    Value_141a34220* value;
};

void* FUN_141a34330(Context_141a34220* context);
void FUN_141a342e0(Context_141a34220* context, void* value);
void FUN_141a343d0(Context_141a34220* context);
void FUN_141a32550(ScriptContext_141a338d0*,void**,uint32_t);
void FUN_141a334c0(Context_141a34220* context);

void FUN_141a34220(Context_141a34220* context, Arg_141a34220* arg)
{
    Stack_141a34220* stack = context->stack;
    uint8_t* top = stack->top;
    *(void**)(top + 8) = arg;
    *(uint32_t*)top = 2;
    stack->top = top + 0x10;

    void* result = FUN_141a34330(context);
    if (result != 0) {
        FUN_141a342e0(context, result);
        context->stack->top -= 0x10;
        return;
    }

    FUN_141a343d0(context);
    int type = 0x12;
    FUN_141a32550((ScriptContext_141a338d0*)context, (void**)&type, 4);

    Value_141a34220* value = arg->value;
    Stack_141a34220* stack2 = context->stack;
    uint8_t* dest = stack2->top;
    *(uint64_t*)dest = value->unk00;
    *(uint64_t*)(dest + 8) = value->unk08;
    stack2->top = dest + 0x10;

    FUN_141a334c0(context);
    context->stack->top -= 0x20;
}
}   // namespace f4m_141a34220

// @f4 0x141a342e0
namespace f4m_141a342e0 {
// addr: 0x141a342e0
// src: reasoned from disassembly

void FUN_141a32550(void* self, const void* data, unsigned __int64 size);

void FUN_141a342e0(void* self, unsigned __int64 value)
{
    int tag = 14;
    FUN_141a32550(self, &tag, 4);
    FUN_141a32550(self, &value, 8);
}
}   // namespace f4m_141a342e0

// @f4 0x141a343d0
namespace f4m_141a343d0 {
struct Record_141a343d0 {
    uint32_t type;
    uint32_t unk04;
    uint64_t id;
};

struct Store_141a343d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Record_141a343d0* current;
    Record_141a343d0* limit;
};

struct Context_141a343d0 {
    Store_141a343d0* store;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t counter;
};

extern const char DAT_142df8d80[];

extern "C" void* FUN_141a34330(Context_141a343d0* context);
extern "C" char* FUN_141a0ad40(Store_141a343d0* store, Record_141a343d0* record, int flag);
extern "C" void FUN_141a0f9f0(Store_141a343d0* store, const char* format, char* name);
extern "C" void FUN_141a0b9a0(Store_141a343d0* store, Record_141a343d0* dest, Record_141a343d0* src, Record_141a343d0* srcEnd);

void FUN_141a343d0(Context_141a343d0* context)
{
    if (FUN_141a34330(context) != 0)
    {
        Store_141a343d0* store = context->store;
        Record_141a343d0* current = store->current;
        Record_141a343d0* previous = (Record_141a343d0*)((char*)current - 0x10);
        char* name = (previous < store->limit) ? 0 : FUN_141a0ad40(store, previous, 0);
        FUN_141a0f9f0(context->store, DAT_142df8d80, name);
    }

    Store_141a343d0* store = context->store;
    Record_141a343d0* current = store->current;
    current[0] = current[-1];
    store->current = current + 1;

    uint64_t counter = context->counter;
    ++counter;
    context->counter = counter;
    Store_141a343d0* store2 = context->store;
    Record_141a343d0* slot = store2->current;
    slot->id = counter;
    slot->type = 2;
    store2->current = slot + 1;

    Store_141a343d0* store3 = context->store;
    Record_141a343d0* end = store3->current;
    Record_141a343d0* limit = store3->limit;
    FUN_141a0b9a0(store3, limit + 1, end - 2, end - 1);
    store3->current -= 2;
}
}   // namespace f4m_141a343d0

// @f4 0x141a34490
namespace f4m_141a34490 {
namespace hkbInternal
{
    struct HksValue
    {
        void* p;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    };

    struct lua_State
    {
        char pad[0x48];
        ApiStack m_apistack;
    };

    void hks_obj_rawseti(lua_State* L, const HksObject* t, int i, const HksObject* v);

    namespace hks
    {
        class Serializer
        {
        public:
            lua_State* m_state;                 // 0x00
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            unsigned __int64 m_reference;       // 0x28
            const char* m_buffer;
            unsigned __int64 m_bufferSize;
            unsigned __int64 m_bufferPos;

            void createUnpersistReference();
        };

        // src: PC_PDB_2019 0x141a34490
        void Serializer::createUnpersistReference()
        {
            lua_State* L = m_state;
            HksObject* top = L->m_apistack.top;
            *top = top[-1];
            L->m_apistack.top = top + 1;
            unsigned __int64 ref = m_reference + 1;
            m_reference = ref;
            lua_State* L2 = m_state;
            hks_obj_rawseti(L2, L2->m_apistack.base + 1, (int)ref, L2->m_apistack.top - 1);
            L2->m_apistack.top -= 1;
        }
    }
}
}   // namespace f4m_141a34490

// @f4 0x141a344f0
namespace f4m_141a344f0 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}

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

struct HksObject
{
	unsigned int t;
	HksValue v;
};

namespace hks
{
struct ApiStack
{
	HksObject* top;
	HksObject* base;
	HksObject* alloc_top;
	HksObject* bottom;
};
}

struct lua_State
{
	char _pad0[0x48];
	hks::ApiStack m_apistack;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);

namespace hks
{
class Serializer
{
public:
	struct Header
	{
		unsigned char m_tag[4];
		unsigned int m_version;
	};

	void persist();
	void write(const void* data, unsigned int size);
	void persistTop();

	lua_State* m_state;
	const char* (*m_reader)(lua_State*, void*, unsigned __int64*);
	int (*m_writer)(lua_State*, const void*, unsigned __int64, void*);
	void* m_readerData;
	void* m_writerData;
	unsigned __int64 m_reference;
	const char* m_buffer;
	unsigned __int64 m_bufferSize;
	unsigned __int64 m_bufferPos;
};
}
}

void FUN_141a03880(hkbInternal::lua_State* s, int narr, int nrec);
void FUN_141a32550(hkbInternal::hks::Serializer* self, const void* data, unsigned int size);
void FUN_141a334c0(hkbInternal::hks::Serializer* self);

// src: PC_PDB_2019 0x141a344f0
void hkbInternal::hks::Serializer::persist()
{
	hksi_lua_createtable(m_state, 0, 8);

	lua_State* state = m_state;
	HksObject* top = state->m_apistack.top;
	HksObject saved = top[-1];
	__int64 n = static_cast<int>(top - state->m_apistack.base) - 1;
	if (n > 1)
	{
		HksObject* dst = top - 1;
		__int64 i = n - 1;
		do
		{
			HksObject* prev = dst - 1;
			*dst = *prev;
			dst = prev;
			--i;
		}
		while (i != 0);
	}
	top[-n] = saved;
	state->m_apistack.top = top;

	Header header;
	header.m_tag[0] = 'K';
	header.m_tag[1] = 'O';
	header.m_tag[2] = 'R';
	header.m_tag[3] = 'E';
	header.m_version = 4;
	FUN_141a32550(this, &header, 8);
	FUN_141a334c0(this);
}
}   // namespace f4m_141a344f0

// @f4 0x141a345b0
namespace f4m_141a345b0 {
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State
    {
        uint64_t unk00;
        uint64_t unk08;
        void* m_global;
        uint64_t m_callStack[6];
        hks::ApiStack m_apistack;
    };

    void hksi_lua_createtable(lua_State* L, int narr, int nrec);
    int hksi_luaL_error(lua_State* L, const char* fmt, ...);

    inline void hksi_lua_remove(lua_State* L, int index)
    {
        HksObject* top = L->m_apistack.top;
        __int64 fromTop = index - (int)(top - L->m_apistack.base);
        if (fromTop < 0)
        {
            HksObject* p = top + fromTop;
            __int64 count = -fromTop;
            count &= 0x0fffffffffffffffLL;
            count += count;
            __movsq((unsigned __int64*)p, (const unsigned __int64*)(p + 1), (size_t)count);
        }
        L->m_apistack.top = top - 1;
    }

    namespace hks
    {
        class Serializer
        {
        public:
            void unpersist();

        private:
            void read(void* buffer, unsigned __int64 size);
            void unpersistNext();

            lua_State* m_state;
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            unsigned __int64 m_reference;
            const char* m_buffer;
            unsigned __int64 m_bufferSize;
            unsigned __int64 m_bufferPos;
        };
    }
}

extern char DAT_142df8c60[];
extern char DAT_142df8ca8[];

// src: PC_PDB_2019 0x141a345b0
void hkbInternal::hks::Serializer::unpersist()
{
    hksi_lua_createtable(m_state, 8, 0);

    struct
    {
        unsigned char tag[4];
        int version;
    } header;
    read(&header, sizeof(header));

    if (header.tag[0] != 'K' || header.tag[1] != 'O' || header.tag[2] != 'R' || header.tag[3] != 'E')
        hksi_luaL_error(m_state, DAT_142df8c60, header.tag[0], header.tag[1], header.tag[2], header.tag[3]);
    if (header.version != 4)
        hksi_luaL_error(m_state, DAT_142df8ca8, header.version, 4);

    unpersistNext();
    hksi_lua_remove(m_state, 1);
}
}   // namespace f4m_141a345b0

// @f4 0x141a346f0
namespace f4m_141a346f0 {
extern uint64_t FUN_141a064f0(uint64_t, uint64_t);

int64_t FUN_141a346f0(uint64_t argument1,uint64_t argument2,int64_t argument3,uint32_t argument4)
{
  int64_t value1;

  value1 = FUN_141a064f0((uint64_t)(argument1), (uint64_t)(argument3));
  *(int64_t *)(value1 + 8) = argument3;
  *(uint32_t *)(value1 + 0x10) = argument4;
  memcpy((void *)(value1 + 0x14), (const void *)(argument2), (size_t)(argument3));
  *(uint8_t *)(value1 + 0x14 + argument3) = 0;
  return value1;
}
}   // namespace f4m_141a346f0

// @f4 0x141a34760
namespace f4m_141a34760 {
namespace hkbInternal {

// The allocator hook of a script state: frees when the new size is zero.
typedef void* (*ScriptAllocator)(void* userData, void* memory, size_t oldSize, size_t newSize);

struct GlobalState {
    ScriptAllocator allocator;
    void* userData;
};

struct lua_State {
    void* unk00;
    void* unk08;
    GlobalState* global;
};

namespace hks {

    class Visitor {
    public:
        struct Node {
            void destroy(lua_State* L);

            // One level of destroy(): free both children, then this node.
            void DestroyTree(lua_State* L)
            {
                if (left) {
                    left->destroy(L);
                    left = 0;
                }
                if (right) {
                    right->destroy(L);
                    right = 0;
                }
                GlobalState* g = L->global;
                g->allocator(g->userData, this, sizeof(Node), 0);
            }

            void* key;
            Node* left;
            Node* right;
        };

        virtual void reset();

        Node* visited;
        lua_State* m_state;
    };

    // src: PC_PDB_2019 0x141a34760
    void Visitor::reset()
    {
        if (visited) {
            visited->DestroyTree(m_state);
            visited = 0;
        }
    }

}  // namespace hks

}  // namespace hkbInternal
}   // namespace f4m_141a34760

// @f4 0x141a347f0
namespace f4m_141a347f0 {
void FUN_141a473b0();

void FUN_141a347f0(void)
{
    FUN_141a473b0();
    return;
}
}   // namespace f4m_141a347f0

// @f4 0x141a34800
namespace f4m_141a34800 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_141a46ca0(uint64_t, uint64_t);
extern void FUN_141a473b0(uint64_t, uint64_t);
extern void FUN_141a47520(uint64_t, uint64_t);
extern void FUN_141a478b0(uint64_t, uint64_t);

void FUN_141a34800(int64_t *argument1,int64_t argument2)
{
  FUN_141a46ca0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1c0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2f8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x88)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x430)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x48));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x330)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x48));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xc0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x48));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x468)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x48));
  FUN_141a478b0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x68)));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x70));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x328)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x70));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x70));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x70));
  FUN_141a47520((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0xa8)));
  FUN_141a473b0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0xb0)));
  return;
}
}   // namespace f4m_141a34800

// @f4 0x141a34920
namespace f4m_141a34920 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};


void FUN_141a34920(Object2* apArg1, Object* apArg2)
{
    void* value2 = apArg2->m20;
    if (apArg2->m20 == &apArg2->m10)
    {
        void* value = apArg2->m20;
        apArg1->vf62(apArg2->m20);
        apArg1->vf101(value);
        apArg1->vf23(value);
        apArg1->vf140(value);
        value2 = value;
    }
}
}   // namespace f4m_141a34920

// @f4 0x141a34990
namespace f4m_141a34990 {
namespace hkbInternal {
namespace hks {

class InternString;

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(InternString* obj);
};

}
}

// The base visitor does not descend into interned strings.
// src: PC_PDB_2019 0x141a34990
void hkbInternal::hks::Visitor::visit_children(InternString* obj)
{
}
}   // namespace f4m_141a34990

// @f4 0x141a349a0
namespace f4m_141a349a0 {
namespace hkbInternal {
struct HksObject {
    unsigned t;
    union { float number; void *object; } v;
    static unsigned type(HksObject value) { return value.t & 15; }
};
namespace hks {
class StructInst;
struct HashTable {
    struct Node { HksObject m_key, m_value; };
    void *chunkHeader[2];
    uintptr_t m_meta;
    unsigned m_version, m_mask;
    Node *m_hashPart;
    HksObject *m_arrayPart;
    unsigned m_arraySize;
};
class Visitor {
    typedef void (*VisitObject)(Visitor *, HksObject &);
    struct Operations {
        void *beforeChildren[23];
        VisitObject children;
        void *beforeTarget[38];
        VisitObject target;
        void *beforePre[38];
        VisitObject pre;
        void *beforePost[38];
        VisitObject post;
    } *ops;
protected:
    template <class T> void visit_item(T *);
    __forceinline void visit_item(HksObject &item) {
        ops->target(this, item);
        ops->pre(this, item);
        ops->children(this, item);
        ops->post(this, item);
    }
    // The four indirect calls use the same visitor table, represented here by its active slots.
    void visit_children(HashTable *obj);
};

// src: PC_PDB_2019 0x141a349a0
void Visitor::visit_children(HashTable *obj) {
    for (unsigned i = 0; i < obj->m_arraySize; ++i) {
        if (HksObject::type(obj->m_arrayPart[i])) {
            HksObject key;
            key.v.number = static_cast<float>(i + 1);
            key.t = 3;
            HksObject value = obj->m_arrayPart[i];
            visit_item(key);
            visit_item(value);
        }
    }
    for (unsigned i = 0; i < obj->m_mask + 1; ++i) {
        if (HksObject::type(obj->m_hashPart[i].m_value)) {
            const HksObject &entryKey = obj->m_hashPart[i].m_key;
            HksObject key = entryKey;
            HksObject value = obj->m_hashPart[i].m_value;
            visit_item(key);
            visit_item(value);
        }
    }
    if (obj->m_meta) {
        if (obj->m_meta & 1)
            visit_item(reinterpret_cast<StructInst *>(obj->m_meta & ~uintptr_t(1)));
        else
            visit_item(reinterpret_cast<HashTable *>(obj->m_meta));
    }
}
}
}
}   // namespace f4m_141a349a0

// @f4 0x141a34bd0
namespace f4m_141a34bd0 {
struct Source_141a34bd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t first;
    uint64_t second;
};

void FUN_141a46b40(uint64_t target, uint64_t value);
void FUN_141a47740(uint64_t target, uint64_t value);
void FUN_141a47140(uint64_t target, uint64_t value);

void FUN_141a34bd0(uint64_t target, Source_141a34bd0* source)
{
    uint64_t first = source->first;
    FUN_141a46b40(target, first);

    uint64_t second = source->second;
    if (second != 0) {
        if ((second & 1) != 0)
            FUN_141a47740(target, second & 0xfffffffffffffffe);
        else
            FUN_141a46b40(target, second);
    }

    FUN_141a47140(target, source->unk08);
}
}   // namespace f4m_141a34bd0

// @f4 0x141a34c30
namespace f4m_141a34c30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18u];
    void* __restrict m18; // +0x18
    short m20; // +0x20
    uint32_t pad24; // +0x24
    uint32_t pad28; // +0x28
    uint32_t pad2c; // +0x2c
    uint32_t m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};

void FUN_141a46b40(void*, void*);

void FUN_141a34c30(Object2* apArg1, Object* apArg2)
{
    FUN_141a46b40(apArg1, apArg2->m18);
    int value8;
    value8 = 0;
    if (0 < (&apArg2->m20)[0])
    {
        int cur = 0;
        void* value3;
        do
        {
            uintptr_t base = (uintptr_t)apArg2 + 0x30;
            uint8_t* elem = (uint8_t*)(base + ((uintptr_t)cur << 4));
            value3 = elem;
            apArg1->vf62((bool*)elem);
            apArg1->vf101(elem);
            apArg1->vf23(elem);
            apArg1->vf140(elem);
            cur = 1 + cur;
        } while ((cur) < apArg2->m20);
        value8 = cur;
    }
}
}   // namespace f4m_141a34c30

// @f4 0x141a34cd0
namespace f4m_141a34cd0 {
namespace hkbInternal
{
	namespace hks
	{
		struct Method
		{
			uint8_t unk00[0x10];
			uint16_t m_numUpvals;  // 10
		};
		struct HashTable;
		class UpValue;

		struct HksClosure
		{
			uint8_t unk00[0x10];
			Method* m_method;      // 10
			HashTable* m_env;      // 18
			uint8_t unk20;         // 20
			uint8_t m_bytes[0x17]; // 21
			UpValue* m_upvals[1];  // 38
		};

		class Visitor
		{
		public:
			virtual void Unk000();
			virtual void Unk001();
			virtual void Unk002();
			virtual void Unk003();
			virtual void Unk004();
			virtual void Unk005();
			virtual void Unk006();
			virtual void Unk007();
			virtual void Unk008();
			virtual void Unk009();
			virtual void Unk010();
			virtual void Unk011();
			virtual void Unk012();
			virtual void Unk013();
			virtual void Unk014();
			virtual void Unk015();
			virtual void Unk016();
			virtual void Unk017();
			virtual void Unk018();
			virtual void Unk019();
			virtual void Unk020();
			virtual void visit_cbyte0(const uint8_t* p);
			virtual void Unk022();
			virtual void Unk023();
			virtual void Unk024();
			virtual void Unk025();
			virtual void Unk026();
			virtual void Unk027();
			virtual void Unk028();
			virtual void Unk029();
			virtual void Unk030();
			virtual void Unk031();
			virtual void Unk032();
			virtual void Unk033();
			virtual void Unk034();
			virtual void Unk035();
			virtual void Unk036();
			virtual void Unk037();
			virtual void Unk038();
			virtual void Unk039();
			virtual void Unk040();
			virtual void Unk041();
			virtual void Unk042();
			virtual void Unk043();
			virtual void Unk044();
			virtual void Unk045();
			virtual void Unk046();
			virtual void Unk047();
			virtual void Unk048();
			virtual void Unk049();
			virtual void Unk050();
			virtual void Unk051();
			virtual void Unk052();
			virtual void Unk053();
			virtual void Unk054();
			virtual void Unk055();
			virtual void Unk056();
			virtual void Unk057();
			virtual void Unk058();
			virtual void Unk059();
			virtual void visit_cbyte1(const uint8_t* p);
			virtual void Unk061();
			virtual void Unk062();
			virtual void Unk063();
			virtual void Unk064();
			virtual void Unk065();
			virtual void Unk066();
			virtual void Unk067();
			virtual void Unk068();
			virtual void Unk069();
			virtual void Unk070();
			virtual void Unk071();
			virtual void Unk072();
			virtual void Unk073();
			virtual void Unk074();
			virtual void Unk075();
			virtual void Unk076();
			virtual void Unk077();
			virtual void Unk078();
			virtual void Unk079();
			virtual void Unk080();
			virtual void Unk081();
			virtual void Unk082();
			virtual void Unk083();
			virtual void Unk084();
			virtual void Unk085();
			virtual void Unk086();
			virtual void Unk087();
			virtual void Unk088();
			virtual void Unk089();
			virtual void Unk090();
			virtual void Unk091();
			virtual void Unk092();
			virtual void Unk093();
			virtual void Unk094();
			virtual void Unk095();
			virtual void Unk096();
			virtual void Unk097();
			virtual void Unk098();
			virtual void visit_cbyte2(const uint8_t* p);
			virtual void Unk100();
			virtual void Unk101();
			virtual void Unk102();
			virtual void Unk103();
			virtual void Unk104();
			virtual void Unk105();
			virtual void Unk106();
			virtual void Unk107();
			virtual void Unk108();
			virtual void Unk109();
			virtual void Unk110();
			virtual void Unk111();
			virtual void Unk112();
			virtual void Unk113();
			virtual void Unk114();
			virtual void Unk115();
			virtual void Unk116();
			virtual void Unk117();
			virtual void Unk118();
			virtual void Unk119();
			virtual void Unk120();
			virtual void Unk121();
			virtual void Unk122();
			virtual void Unk123();
			virtual void Unk124();
			virtual void Unk125();
			virtual void Unk126();
			virtual void Unk127();
			virtual void Unk128();
			virtual void Unk129();
			virtual void Unk130();
			virtual void Unk131();
			virtual void Unk132();
			virtual void Unk133();
			virtual void Unk134();
			virtual void Unk135();
			virtual void Unk136();
			virtual void Unk137();
			virtual void visit_cbyte3(const uint8_t* p);
			virtual void visit_children(HksClosure* obj);

		protected:
			template <class T> void visit_item(T* item);
		};

		// src: PC_PDB_2019 0x141a34cd0
		void Visitor::visit_children(HksClosure* obj)
		{
			visit_item(obj->m_method);
			visit_item(obj->m_env);
			visit_cbyte1(obj->m_bytes);
			visit_cbyte2(obj->m_bytes);
			visit_cbyte0(obj->m_bytes);
			visit_cbyte3(obj->m_bytes);
			UpValue** upvals = obj->m_upvals;
			for (int i = 0; i < obj->m_method->m_numUpvals; ++i, ++upvals)
				visit_item(*upvals);
		}
	}
}
}   // namespace f4m_141a34cd0

// @f4 0x141a34d90
namespace f4m_141a34d90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace hkbInternal
{
namespace hks
{

struct Visitor;
struct Object2_141a34d90;

struct Visitor
{
    void visit_children(Object2_141a34d90* obj);
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf18(void*);
    virtual void* vf19(void*);
    virtual void* vf20(void*);
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void* vf57(void*);
    virtual void* vf58(void*);
    virtual void* vf59(void*);
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void* vf96(void*);
    virtual void* vf97(void*);
    virtual void* vf98(void*);
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void* vf135(void*);
    virtual void* vf136(void*);
    virtual void* vf137(void*);
};

struct Object2_141a34d90
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    void* m48; // +0x48
};

void* FUN_141a46a30(Visitor*, void*);

// src: PC_PDB_2019 0x141a34d90
void Visitor::visit_children(Object2_141a34d90* obj)
{
    this->vf59(&obj->m18);
    this->vf98(&obj->m18);
    this->vf20(&obj->m18);
    this->vf137(&obj->m18);
    this->vf58(&obj->m28);
    this->vf97(&obj->m28);
    this->vf19(&obj->m28);
    this->vf136(&obj->m28);
    this->vf57(&obj->m38);
    this->vf96(&obj->m38);
    this->vf18(&obj->m38);
    this->vf135(&obj->m38);
    if (obj->m48 != 0)
    {
        FUN_141a46a30(this, obj->m48);
    }
}
}
}
}   // namespace f4m_141a34d90

// @f4 0x141a34e90
namespace f4m_141a34e90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_141a46b40(void*, void*);

void FUN_141a34e90(void* apArg1, Object* apArg2)
{
    FUN_141a46b40(apArg1, apArg2->m8);
}
}   // namespace f4m_141a34e90

// @f4 0x141a34ea0
namespace f4m_141a34ea0 {
struct Item_141a34ea0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Node_141a34ea0 {
    uintptr_t key;
    Node_141a34ea0* left;
    Node_141a34ea0* right;
};

struct ItemList_141a34ea0 {
    Item_141a34ea0* items;
    int count;
};

class Manager_141a34ea0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100(Item_141a34ea0* item);
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230(Item_141a34ea0* item);
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368(Item_141a34ea0* item);
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0(Item_141a34ea0* item);

    Node_141a34ea0* node;
};

bool FUN_141a4d000(Node_141a34ea0* node, Item_141a34ea0* item);
void FUN_141a4ca10(Manager_141a34ea0* manager, Item_141a34ea0* item);

void FUN_141a34ea0(Manager_141a34ea0* manager, ItemList_141a34ea0* list)
{
    for (int index = 0; index < list->count; index++) {
        Item_141a34ea0* item = &list->items[index];
        manager->unk230(item);
        if (item != 0) {
            Node_141a34ea0* node = manager->node;
            bool found = false;
            if (node != 0) {
                uintptr_t key = node->key;
                if ((uintptr_t)item < key && node->left != 0)
                    found = FUN_141a4d000(node->left, item);
                else if ((uintptr_t)item > key && node->right != 0)
                    found = FUN_141a4d000(node->right, item);
                else
                    found = ((uintptr_t)item == key);
            }
            if (!found) {
                FUN_141a4ca10(manager, item);
                manager->unk368(item);
                manager->unk100(item);
                manager->unk4a0(item);
            }
        }
    }
}
}   // namespace f4m_141a34ea0

// @f4 0x141a34fa0
namespace f4m_141a34fa0 {
struct ItemList_141a34fa0 {
    uint8_t* data;
    uint64_t count;
};

struct Processor_141a34fa0 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8(void* item);
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0(void* item);
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328(void* item);
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460(void* item);
};

void FUN_141a34fa0(Processor_141a34fa0* processor, ItemList_141a34fa0* list)
{
    for (uint64_t i = 0; i < list->count; ++i)
    {
        void* item = list->data + i * 0x10;
        processor->unk1f0(item);
        processor->unk328(item);
        processor->unk0b8(item);
        processor->unk460(item);
    }
}
}   // namespace f4m_141a34fa0
