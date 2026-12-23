// src/f4staging/f4blk_141a30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <utility>

// @f4 0x141a36070
namespace f4m_141a36070 {
extern uint8_t DAT_142df8fb8[];
extern uint8_t DAT_142df9ec8[];
extern void FUN_141a16ea0(uint64_t, uint8_t);
extern void FUN_141a34760(uint64_t);
extern void FUN_141a36650(uint64_t, uint64_t);

void FUN_141a36070(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142df9ec8);
  FUN_141a36650((uint64_t)(argument1), (uint64_t)("</havokscriptheap>\n"));
  FUN_141a16ea0((uint64_t)(argument1[3]), (uint8_t)(1));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142df8fb8);
  FUN_141a34760((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141a36070

// @f4 0x141a360c0
namespace f4m_141a360c0 {
namespace hkbInternal
{
	struct HksObject
	{
		unsigned int t;
		unsigned int pad04;
		void* ptr;
	};

	// Whether a value is a garbage-collected object (no symbol yet).
	bool FUN_141a36740(const HksObject* apObject);

	struct HksGlobal
	{
		unsigned char pad00[0x1d0];
		void* m_registry;
	};

	struct lua_State
	{
		unsigned char pad00[0x10];
		HksGlobal* m_global;
		unsigned char pad18[0x48 - 0x18];
		HksObject* m_top;
		unsigned char pad50[0x60 - 0x50];
		HksObject* m_base;
		unsigned char pad68[0x78 - 0x68];
		void* m_globalTable;
	};

	const char* hksi_hks_getname(lua_State* s);

	namespace hks
	{
		class HeapVisualizer
		{
		public:
			virtual void pre(lua_State* obj);

		private:
			void print_object_start(void* apObject, const char* apType);
			void write(const char* apFormat, ...);
			void print_link(void* apTarget, const char* apName);
			void print_field_link(int aiIndex, void* apTarget, bool abWeak);
		};
	}
}

// src: PC_PDB_2019 0x141a360c0
void hkbInternal::hks::HeapVisualizer::pre(lua_State* obj)
{
	print_object_start(obj, "lua_State");
	write("\t\t<name>%s</name>\n", hksi_hks_getname(obj));
	print_link(obj->m_global->m_registry, "Registry");
	print_link(obj->m_globalTable, "Global Table");
	int index = 1;
	for (HksObject* slot = obj->m_base; slot < obj->m_top; ++slot)
	{
		if (FUN_141a36740(slot))
		{
			print_field_link(index, slot->ptr, false);
			++index;
		}
	}
	write("\t</object>\n");
}
}   // namespace f4m_141a360c0

// @f4 0x141a36350
namespace f4m_141a36350 {
// src: PC_PDB_2019 0x141a36350
extern const char DAT_142dfa528[];
extern const char DAT_142dfa4e8[];
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
class ChunkHeader { public: unsigned long long m_bits; void* m_next; };
class HashTable;
struct UserData : ChunkHeader { HashTable* m_env; };
}
struct lua_State { char pad[0x70]; HksObject globals; };
namespace hks {
class HeapVisualizer {
public:
  char pad[0x18]; void* m_file; lua_State* m_root;
  friend void FUN_141a36350(HeapVisualizer* self, UserData* obj);
private:
  void print_object_start(void* p, const char* name);
  void write(const char* fmt, ...);
  void print_link(void* p, const char* name);
};
void FUN_141a36350(HeapVisualizer* self, UserData* obj)
{
  self->print_object_start(obj, "UserData");
  self->write(DAT_142dfa528, (obj->m_bits >> 10) - 0x20);
  HashTable* env = obj->m_env;
  if (env != (HashTable*)self->m_root->globals.v)
    self->print_link(env, "environment");
  self->write(DAT_142dfa4e8);
}
}
}
}   // namespace f4m_141a36350

// @f4 0x141a363d0
namespace f4m_141a363d0 {
extern unsigned char DAT_142dfa4e8[];
extern unsigned char DAT_142dfa540[];
extern unsigned char DAT_142dfa550[];
extern unsigned char DAT_142dfa560[];
void FUN_141a36650(__int64, __int64);
void FUN_141a36650(__int64, __int64, int);
void FUN_141a36680(__int64, __int64, __int64);
void FUN_141a366a0(__int64, int, __int64, int);
void FUN_141a366e0(__int64, __int64, __int64);
unsigned char FUN_141a36740(__int64);

void FUN_141a363d0(__int64 obj, __int64 obj2)
{
    __int64 cursor;
    unsigned int value;
    FUN_141a36680(obj, obj2, (__int64)DAT_142dfa550);
    FUN_141a36650(obj, (__int64)DAT_142dfa560, (int)(unsigned int)*(short*)((char*)obj2 + 0x20));
    unsigned int index = 0;
    if ((short)(unsigned short)index < (short)*(unsigned short*)((char*)obj2 + 0x20)) {
        cursor = obj2 + 48;
        do {
            if (cursor != 0) {
                if (FUN_141a36740(cursor) != 0) {
                    FUN_141a366a0(obj, index + 1, *(__int64*)((char*)cursor + 8), 0);
                }
            }
            value = *(short*)((char*)obj2 + 0x20);
            ++index;
            cursor += 16;
        } while ((int)index < (int)value);
    }
    __int64 value2 = *(__int64*)((char*)obj2 + 0x18);
    if (value2 != *(__int64*)((char*)*(__int64*)((char*)obj + 0x20) + 0x78)) {
        FUN_141a366e0(obj, value2, (__int64)DAT_142dfa540);
    }
    FUN_141a36650(obj, (__int64)DAT_142dfa4e8);
}
}   // namespace f4m_141a363d0

// @f4 0x141a36570
namespace f4m_141a36570 {
namespace hkbInternal {
namespace hks {
class HeapVisualizer;
struct Method;
}
}
namespace hkbInternal {
namespace hks {
class HeapVisualizer {
protected:
    virtual void pre(hkbInternal::hks::Method * obj);
private:
    void write(char const *, ...);
    void print_object_start(void *, char const *);
    void print_field_link(int, void *, bool);
    void print_label(char const *);
};
}
}

// src: PC_PDB_2019 0x141a36570
void hkbInternal::hks::HeapVisualizer::pre(hkbInternal::hks::Method * obj)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)obj;
    int64_t v1;
    uint32_t v2;
    char *v3;
    char *v5;

    ((hkbInternal::hks::HeapVisualizer *)(self))->print_object_start((void *)(a1), (char const *)("Method"));
    v1 = *(int64_t *)(a1 + 0x48);
    v5 = "unnamed";
    v3 = "unknown";
    if (v1 != 0) {
        v5 = (char *)(*(int64_t *)(v1 + 0x30) + 0x14);
        v3 = (char *)(*(int64_t *)(v1 + 0x28) + 0x14);
    }
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t\t<name>%s</name>\n"), v5);
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t\t<source>"));
    ((hkbInternal::hks::HeapVisualizer *)(self))->print_label((char const *)(v3));
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("</source>\n"));
    for (v2 = 0; v2 < *(uint32_t *)(a1 + 0x38); v2 = v2 + 1) {
        ((hkbInternal::hks::HeapVisualizer *)(self))->print_field_link((int)(uint64_t)v2 + 3, (void *)(*(uint8_t **)(*(int64_t *)(a1 + 0x40) + (uint64_t)v2 * 8)), false);
    }
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t</object>\n"));
    return;
}
}   // namespace f4m_141a36570

// @f4 0x141a36650
namespace f4m_141a36650 {
namespace hkbInternal
{
    struct HksFile;
    struct lua_State;

    int hksf_vfprint(HksFile* file, const char* fmt, char* args);

    namespace hks
    {
        class Visitor
        {
        public:
            void* unk00[3];
        };

        class HeapVisualizer : public Visitor
        {
        public:
            HksFile* m_file;
            lua_State* m_root;

        private:
            void write(const char* fmt, ...);
        };

        // src: PC_PDB_2019 0x141a36650
        void HeapVisualizer::write(const char* fmt, ...)
        {
            va_list args;
            va_start(args, fmt);
            hksf_vfprint(m_file, fmt, args);
            va_end(args);
        }
    }
}
}   // namespace f4m_141a36650

// @f4 0x141a36680
namespace f4m_141a36680 {
void FUN_141a36650(void*, const char*, void*, void*);

void FUN_141a36680(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a36650(apArg1, "\011<object address=\"%p\" type=\"%s\" >\012", apArg2, apArg3);
}
}   // namespace f4m_141a36680

// @f4 0x141a366a0
namespace f4m_141a366a0 {
extern const char DAT_142dfa3e0[];
extern const char DAT_142dfa3e8[];

void FUN_141a36650(void* context, const char* format, int value, void* arg, const char* boolText);

void FUN_141a366a0(void* context, int value, void* arg, bool flag)
{
    const char* boolText = flag ? "true" : "false";
    FUN_141a36650(context, DAT_142dfa3e0, value, arg, boolText);
}
}   // namespace f4m_141a366a0

// @f4 0x141a366e0
namespace f4m_141a366e0 {
void FUN_141a36650(void*, const char*, void*, void*);

void FUN_141a366e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a36650(apArg1, "\011\011<link destination=\"%p\" label=\"%s\" />\012", apArg2, apArg3);
}
}   // namespace f4m_141a366e0

// @f4 0x141a36700
namespace f4m_141a36700 {
extern void FUN_141a0a9d0(uint64_t, uint64_t, uint64_t);
extern void FUN_141a36650(uint64_t, uint64_t);

void FUN_141a36700(uint64_t argument1,uint64_t argument2)
{
  uint8_t buffer208 [512];

  FUN_141a0a9d0((uint64_t)(buffer208), (uint64_t)(0x200), (uint64_t)(argument2));
  FUN_141a36650((uint64_t)(argument1), (uint64_t)(buffer208));
  return;
}
}   // namespace f4m_141a36700

// @f4 0x141a36740
namespace f4m_141a36740 {
bool FUN_141a36740(const uint32_t& value)
{
    uint32_t masked = value & 0xf;
    if (masked - 4 <= 6 || masked == 0xc)
        return true;
    return false;
}
}   // namespace f4m_141a36740

// @f4 0x141a368f0
namespace f4m_141a368f0 {
namespace hkbInternal {

struct HksValue
{
    union {
        float n;
        void* p;
    };
};

struct HksObject
{
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

class GenericChunkHeader { public: void* a; void* b; };
struct ChunkHeader : GenericChunkHeader {};

struct GarbageCollector
{
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    bool isMarking() const { return m_state == 1; }
    char pad[0x60];
    unsigned int m_state;
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

struct StructProto
{
    char pad[0x14];
    unsigned short id;
};

struct StructObj
{
    char pad[0x18];
    StructProto* proto;
};

class StructSlot
{
public:
    char pad[8];
    unsigned short protoId;
    unsigned char type;
    char pad2[13];
};

struct StructLayout
{
    char header[0x20];
    StructSlot slots[1];
};

struct StructInst : ChunkHeader
{
    void* firstValue;
    StructLayout* layout;
};

namespace StructUtil
{
    void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
}

}

extern const char DAT_assign[];

template <int N>
void _hks_obj_rawsetslot_assignment(lua_State* s, hks::StructInst* st, const HksObject* value, unsigned int slotIndex, unsigned int slotName, unsigned int slotPosIndex);

// src: PC_PDB_2019 0x141a368f0
template <>
void _hks_obj_rawsetslot_assignment<1>(lua_State* s, hks::StructInst* st, const HksObject* value, unsigned int slotIndex, unsigned int slotName, unsigned int slotPosIndex)
{
    const hks::StructSlot* slot = &st->layout->slots[slotIndex];
    unsigned int valueType = value->t & 0xf;
    if (valueType != 0)
    {
        unsigned char slotType = slot->type;
        if (slotType != 0 &&
            (valueType != slotType ||
             (slotType == 0xc && ((const hks::StructObj*)value->v.p)->proto->id != slot->protoId)))
            hks::StructUtil::throwTypeError(s, slot, value, "Assignment check in hks_rawsetslot failed:");
    }
    size_t pos = slotPosIndex;
    unsigned char* tags = (unsigned char*)&st->firstValue + (pos & 7) + (pos & ~(size_t)7) * 8;
    tags[0] = (unsigned char)(value->t & 0xf);
    (&st->firstValue)[pos] = value->v.p;
    hks::GarbageCollector* gc = &s->m_global->m_collector;
    if (gc->isMarking())
        gc->writeBarrier(st, value);
}

}
}   // namespace f4m_141a368f0

// @f4 0x141a369c0
namespace f4m_141a369c0 {
extern void FUN_141a0e390(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a369c0(uint64_t argument1,int64_t argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5,uint32_t argument6)
{
  int64_t value1;
  uint8_t value2;

  value1 = *(int64_t *)(argument2 + 0x18) + 0x20 + (argument4 & 0xffffffff) * 0x18;
  if ((((*argument3 & 0xf) != 0) && (value2 = *(uint8_t *)(value1 + 10), value2 != 0)) &&
     (((*argument3 & 0xf) != (uint32_t)value2 ||
      ((value2 == 0xc &&
       (*(short *)(*(int64_t *)(*(int64_t *)(argument3 + 2) + 0x18) + 0x14) != *(short *)(value1 + 8)
       )))))) {
    FUN_141a0e390((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument3), (uint64_t)("Assignment check in hks_rawsetslot failed:"));
  }
  *(uint8_t *)((uint64_t)(argument6 & 7) + argument2 + 0x10 +
           ((uint64_t)argument6 & 0xfffffffffffffff8) * 8) = (uint8_t)*argument3 & 0xf;
  *(uint64_t *)(argument2 + 0x10 + (uint64_t)argument6 * 8) = *(uint64_t *)(argument3 + 2);
  return;
}
}   // namespace f4m_141a369c0

// @f4 0x141a36a70
namespace f4m_141a36a70 {
void FUN_141a36a80();

void FUN_141a36a70(void)
{
    FUN_141a36a80();
    return;
}
}   // namespace f4m_141a36a70

// @f4 0x141a36a80
namespace f4m_141a36a80 {
// src: PC_PDB_2019 0x141a36a80

namespace hkbInternal
{
struct lua_State;

void hksi_luaL_where(lua_State* s, int level);
const char* hksi_lua_pushvfstring(lua_State* s, const char* fmt, char* argp);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 length);
void hksi_hks_traceback(lua_State* s, lua_State* next, int first, int count);
void hksi_lua_concat(lua_State* s, int count);

namespace hks
{
void hksi_prepareLError(lua_State* s, const char* fmt, const char* extraMessage, char* argp);
}
}

extern const char DAT_142c55330;

void hkbInternal::hks::hksi_prepareLError(hkbInternal::lua_State* s, const char* fmt,
    const char* extraMessage, char* argp)
{
    int level = 4;
    hkbInternal::hksi_luaL_where(s, 0);
    hkbInternal::hksi_lua_pushvfstring(s, fmt, argp);
    if (extraMessage)
    {
        hkbInternal::hksi_lua_pushlstring(s, extraMessage, strlen(extraMessage));
        level = 5;
    }
    hkbInternal::hksi_lua_pushlstring(s, &DAT_142c55330, 1);
    hkbInternal::hksi_hks_traceback(s, s, 0, 10);
    hkbInternal::hksi_lua_concat(s, level);
}
}   // namespace f4m_141a36a80

// @f4 0x141a36b40
namespace f4m_141a36b40 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
namespace hkbInternal {
    struct lua_State;
    enum HksError {};
    int hkss_stringPrint(char*, unsigned __int64, char const*, ...);
    int hksi_hks_error(lua_State* s, HksError errorCode);
}
namespace hkbInternal { namespace hks {
    void hksi_prepareLError(lua_State* s, char const* fmt, char const* extraMessage, char* argp);
    class InternString
    {
    public:
        char m_pad[0x14u];
        char m_data[1];
    };
    class StructProto
    {
    public:
        char m_pad[0x18];
        InternString* m_name;
    };
    struct TypeNameTable
    {
        char m_hdr[0x10];
        const char* m_names[16];
    };
    extern TypeNameTable DAT_14383b5d0;
    namespace StructUtil
    {
        void throwTypeError(lua_State* s, int expectedType, StructProto* expectedProto, int actualType, StructProto* actualProto, const char* fmt, char* argp);
        void throwTypeError(lua_State* s, int expectedType, StructProto* __restrict expectedProto, int actualType, StructProto* actualProto, const char* fmt, char* argp)
        {
            if (expectedType != 0)
            {
                if (actualType != 0)
                {
                    unsigned __int64 n;
                    char extra[512];
                    if (expectedType == actualType)
                    {
                        if (expectedType != 12 || expectedProto == actualProto)
                            return;
                        n = hkss_stringPrint(extra, 512, " (expected instance of '%s'", (char*)expectedProto->m_name + 0x14);
                    }
                    else if (expectedType == 12)
                        n = hkss_stringPrint(extra, 512, " (expected instance of '%s'", (char*)expectedProto->m_name + 0x14);
                    else
                        n = hkss_stringPrint(extra, 512, " (expected '%s'", DAT_14383b5d0.m_names[(unsigned __int64)(__int64)expectedType]);
                    char* end = extra + 512;
                    char* p = extra + (unsigned __int64)n;
                    if (actualType == 12)
                        hkss_stringPrint(p, end - p, ", but got instance of '%s')", (char*)actualProto->m_name + 0x14);
                    else
                        hkss_stringPrint(p, end - p, ", but got '%s')", DAT_14383b5d0.m_names[actualType]);
                    hksi_prepareLError(s, fmt, extra, argp);
                    hksi_hks_error(s, (HksError)-100);
                }
            }
        }
    }
}}
}   // namespace f4m_141a36b40

// @f4 0x141a36d60
namespace f4m_141a36d60 {
extern unsigned char DAT_142df50b0[];

uint32_t FUN_141a36d60(uint32_t value)
{
    uint32_t result = 0;
    value--;
    if (value >= 0x100)
    {
        do
        {
            value >>= 8;
            result += 8;
        } while (value >= 0x100);
    }
    return DAT_142df50b0[value] + result;
}
}   // namespace f4m_141a36d60

// @f4 0x141a36e40
namespace f4m_141a36e40 {
int FUN_141a36e40(int a, int b) { return a & b; }
}   // namespace f4m_141a36e40

// @f4 0x141a36e50
namespace f4m_141a36e50 {
namespace hkbInternal {
namespace hks {

// Folds two integers into the running script hash.
unsigned int FUN_141a36e40(unsigned int hash, unsigned int value);

// The hash of a real number: the value is truncated to an integer and folded into the running hash.
// src: PC_PDB_2019 0x141a36e50
unsigned int HASH_NUMBER(unsigned int hash, float value)
{
    return FUN_141a36e40(hash, (unsigned int)(int)value);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a36e50

// @f4 0x141a36e60
namespace f4m_141a36e60 {
uint32_t FUN_141a36e60(uint32_t mask, uint64_t address)
{
    uint32_t hash = static_cast<uint32_t>(address >> 3);
    hash *= 0x9e3779b1;
    return hash & mask;
}
}   // namespace f4m_141a36e60

// @f4 0x141a36e80
namespace f4m_141a36e80 {
uint64_t FUN_141a36e80(uint64_t mask, uint64_t value)
{
    return (((value >> 3) ^ value) >> 5 ^ value) & mask;
}
}   // namespace f4m_141a36e80

// @f4 0x141a36ea0
namespace f4m_141a36ea0 {
// src: PC_PDB_2019 0x141a36ea0
// Hashes a script object with the caller's mask, dispatching on its type tag.

unsigned int FUN_141a36e50(unsigned int mask, float value);
unsigned int FUN_141a36e60(unsigned int mask, const void* value, unsigned int kind);
unsigned int FUN_141a36e80(unsigned int mask, const void* value);

union HksValue
{
    const void* pointer;
    float number;
};

struct HksObject
{
    unsigned int type;
    unsigned int unused;
    HksValue value;
};

__forceinline unsigned int choose(unsigned int mask, const HksObject* object, unsigned int kind)
{
    if (kind != 0)
    {
        const void* value = object->value.pointer;
        if (--kind != 0)
            return FUN_141a36e60(mask, value, kind);
        return FUN_141a36e80(mask, value);
    }
    return FUN_141a36e50(mask, object->value.number);
}

unsigned int FUN_141a36ea0(unsigned int mask, const HksObject* object)
{
    return choose(mask, object, (object->type & 0x0f) - 3);
}
}   // namespace f4m_141a36ea0

// @f4 0x141a36ed0
namespace f4m_141a36ed0 {
extern "C" unsigned int FUN_141a36e50(float first, float second);
extern "C" unsigned int FUN_141a36e60(void* context, void* payload);
extern "C" unsigned int FUN_141a36e80(void* context, void* payload);

unsigned int FUN_141a36ed0(void* context, const __m128* value)
{
    __m128 raw = _mm_loadu_ps((const float*)value);
    __m128i bits = _mm_castps_si128(raw);
    int type = _mm_cvtsi128_si32(bits) & 0xF;

    switch (type)
    {
    case 3:
        {
            float number = *(const float*)((const uint8_t*)value + 8);
            return FUN_141a36e50(number, number);
        }
    case 4:
        return FUN_141a36e80(context, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    default:
        return FUN_141a36e60(context, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    }
}
}   // namespace f4m_141a36ed0

// @f4 0x141a36f10
namespace f4m_141a36f10 {
struct State_141a3d050;

struct Container_141a36f10 {
    uint8_t unk00[0x48];
    uint8_t* begin;
    uint8_t* end;
};
void* FUN_141a0f680(State_141a3d050*,uint32_t,uint32_t);
int FUN_141a0fe70(Container_141a36f10* self, void* data);
void FUN_141a03320(Container_141a36f10* self);
void FUN_141a03200(Container_141a36f10* self, int index, int count);

int64_t FUN_141a36f10(Container_141a36f10* self)
{
    void* data = 0;
    int64_t count = (self->begin - self->end) >> 4;
    if ((int)count > 0)
    {
        data = FUN_141a0f680((State_141a3d050*)self, 1, 0);
        uint8_t* p = self->begin;
        uint8_t* end = self->end;
        while (p < end)
        {
            *(int*)p = 0;
            p += 0x10;
        }
        self->begin = end;
    }

    if (FUN_141a0fe70(self, data))
        FUN_141a03320(self);

    FUN_141a03200(self, 0, -1);

    return (self->begin - self->end) >> 4;
}
}   // namespace f4m_141a36f10

// @f4 0x141a36fb0
namespace f4m_141a36fb0 {
namespace hkbInternal
{
    struct lua_State;

    const char* luaL_optlstring(lua_State* s, int arg, const char* def, size_t* len);
    int luaL_error(lua_State* s, const char* message, ...);

    int FUN_141a0fe70(lua_State* s, const char* text);
}

namespace hkbInternal
{
    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_chunkId;
            uint64_t m_chunkSize;
        };

        struct CallStack
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };

        struct HksObject
        {
            uint32_t type;
            uint32_t meta;
            uint64_t value;
        };

        struct ApiStack
        {
            HksObject* top;
        };
    }

    struct lua_State
    {
        hks::ChunkHeader base;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    namespace hks
    {
        int base_loadfile(lua_State* s);
    }
}

// src: PC_PDB_2019 0x141a36fb0
int hkbInternal::hks::base_loadfile(hkbInternal::lua_State* s)
{
    const char* text = hkbInternal::luaL_optlstring(s, 1, 0, 0);
    if (text == 0)
        return hkbInternal::luaL_error(s, "Filename not provided to loadfile(). The Havok Script VM does not support getting the name from STDIN.");

    if (hkbInternal::FUN_141a0fe70(s, text) != 0)
    {
        hkbInternal::hks::HksObject* top = s->m_apistack.top;
        hkbInternal::hks::HksObject* next = top + 1;
        top->type = 0;
        s->m_apistack.top = next;

        std::swap(next[-1], next[-2]);

        s->m_apistack.top = next;
        return 2;
    }
    return 1;
}
}   // namespace f4m_141a36fb0
