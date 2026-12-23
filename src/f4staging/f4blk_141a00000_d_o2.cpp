// src/f4staging/f4blk_141a00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x141a0d8b0
namespace f4m_141a0d8b0 {
// src: PC_PDB_2019 0x141a0d8b0 hkbInternal::hks::StructProto::dumpPrototype
namespace hkbInternal {
struct HksObject { unsigned int t; union { unsigned long long v; int b; }; };
struct lua_State;
namespace hks {
struct InternString;
struct StructSlot {                                                            // src: reasoned
  InternString* m_name; unsigned short m_structId; unsigned char m_type; char pad0b;
  int m_flags; char pad10; unsigned char m_position; char pad12[6];
};
struct StructProto {                                                           // src: reasoned
  unsigned long long m_numSlots; int m_8; int m_c; char pad10[4]; unsigned short m_typeId; char pad16[2];
  InternString* m_name; StructSlot m_slots[1];
};
struct HashTable;
struct BytecodeWriter;
HksObject* FUN_141a1bc60(const HashTable* t, HksObject* ret, const HksObject* key);            // HashTable::getValue
void FUN_141a1d310(HashTable* t, lua_State* s, const HksObject* key, const HksObject* value);   // HashTable::tableInsert
void FUN_141a1d710(BytecodeWriter* w, InternString* str);                                     // BytecodeWriter::dumpString
void FUN_141a1d6c0(BytecodeWriter* w, unsigned long long n);                                  // BytecodeWriter::dumpSize
void FUN_141a1d5d0(BytecodeWriter* w, int n);                                                 // BytecodeWriter::dumpInt
const StructProto* FUN_141a0df00(lua_State* s, unsigned short id);                            // StructUtil::findProto
void FUN_141a0d8b0(lua_State* s, HashTable* dumped, BytecodeWriter* w, const StructProto* p)
{
  HksObject key;
  key.t = 2;
  key.v = p->m_typeId;
  HksObject found;
  FUN_141a1bc60(dumped, &found, &key);
  if ((found.t & 0xf) == 0) {
    found.t = 2;
    found.v = p->m_typeId;
    key.b = 1;
    key.t = 1;
    FUN_141a1d310(dumped, s, &found, &key);
    FUN_141a1d710(w, p->m_name);
    FUN_141a1d6c0(w, p->m_typeId);
    FUN_141a1d5d0(w, p->m_8);
    FUN_141a1d5d0(w, p->m_c);
    FUN_141a1d6c0(w, p->m_numSlots);
    for (unsigned long long i = 0; i < p->m_numSlots; i++) {
      const StructSlot& slot = p->m_slots[i];
      FUN_141a1d710(w, slot.m_name);
      FUN_141a1d6c0(w, slot.m_structId);
      FUN_141a1d5d0(w, slot.m_type);
      FUN_141a1d5d0(w, slot.m_flags);
      FUN_141a1d6c0(w, slot.m_position);
    }
    for (unsigned long long i = 0; i < p->m_numSlots; i++) {
      const StructSlot& slot = p->m_slots[i];
      if (slot.m_type == 0xc)
        FUN_141a0d8b0(s, dumped, w, FUN_141a0df00(s, slot.m_structId));
    }
  }
}
}
}
}   // namespace f4m_141a0d8b0

// @f4 0x141a0da20
namespace f4m_141a0da20 {
namespace hkbInternal {

enum HksObjectType { HKS_TYPE_NIL };

namespace hks {

class InternString;

class StructSlot
{
protected:
    friend class StructProto;
    StructSlot(InternString* name, unsigned short protoIndex, HksObjectType type, unsigned int index) throw();

public:
    char data[24];
};

class StructProto
{
public:
    unsigned char addSlotImpl(InternString* name, HksObjectType type, unsigned short protoIndex);

    unsigned __int64 m_slotsSize;       // 0x00
    int m_hasMeta;                      // 0x08
    int m_hasBacking;                   // 0x0c
    int m_isForward;                    // 0x10
    unsigned short m_protoIndex;        // 0x14
    InternString* m_name;               // 0x18
    StructSlot m_slots[1];              // 0x20
};

// src: PC_PDB_2019 0x141a0da20
unsigned char StructProto::addSlotImpl(InternString* name, HksObjectType type, unsigned short protoIndex)
{
    new (&m_slots[m_slotsSize]) StructSlot(name, protoIndex, type, (unsigned char)m_slotsSize);
    unsigned char index = (unsigned char)m_slotsSize;
    m_slotsSize++;
    return index;
}

}}
}   // namespace f4m_141a0da20

// @f4 0x141a0da70
namespace f4m_141a0da70 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;

enum HksObjectType
{
};

namespace hks {

class InternString;

class StructProto
{
public:
    void FUN_141a0da70(lua_State* state, HksObjectType type, const StructProto* source);

protected:
    unsigned char addSlotImpl(InternString* name, HksObjectType type, uint16_t size);

    struct Slot
    {
        uint32_t unknown000;
        uint8_t unknown004[0x14];
    };

    uint8_t unknown000[0x08];
    uint32_t unknown008;
    uint8_t unknown00c[0x08];
    uint16_t size;
    uint8_t unknown016[0x16];
    Slot slots[1];
};

}

}

extern hkbInternal::hks::InternString DAT_14383bd68;

void hkbInternal::hks::StructProto::FUN_141a0da70(hkbInternal::lua_State* state, hkbInternal::HksObjectType type, const hkbInternal::hks::StructProto* source)
{
    uint16_t slotSize = 0;
    if (source != NULL)
        slotSize = source->size;
    uint32_t slot = addSlotImpl(&DAT_14383bd68, type, slotSize);
    slots[slot].unknown000 = 1;
    unknown008 = 1;
}
}   // namespace f4m_141a0da70

// @f4 0x141a0dac0
namespace f4m_141a0dac0 {
extern uint8_t DAT_14383bda0;

struct Object_141a0dac0 {
    uint8_t unk00[0x0c];   
    uint32_t state;        
    uint8_t unk10[0x1c];   
    uint32_t entries[1];   
};

uint8_t FUN_141a0da20(Object_141a0dac0* self, const void* table, int a3, int a4);

void FUN_141a0dac0(Object_141a0dac0* self)
{
    uint8_t index = FUN_141a0da20(self, &DAT_14383bda0, 5, 0xffff);
    self->entries[index * 6] = 2;
    self->state = 1;
}
}   // namespace f4m_141a0dac0

// @f4 0x141a0db10
namespace f4m_141a0db10 {
extern "C" {
extern uint8_t DAT_142dfabb8;
extern uint8_t DAT_142dfabf8;
}

struct NameHolder_141a0db10 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint32_t unk10;                   
    uint8_t name;                     
};

struct Node_141a0db10 {
    uint64_t unk00;                   
    uint16_t id;                      
    uint8_t kind;                     
};

struct Context_141a0db10 {
    uint64_t unk00;                   
    uint32_t count;                   
    uint32_t unk0c;                   
    uint64_t unk10;                   
    NameHolder_141a0db10* nameHolder; 
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    Node_141a0db10 node;              
};

struct Extra_141a0db10 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint32_t unk10;                   
    uint16_t code;                    
};

struct SourceObject_141a0db10 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    Extra_141a0db10* extra;           
};

struct Argument_141a0db10 {
    uint32_t type;                    
    uint32_t unk04;                   
    SourceObject_141a0db10* object;   
};

struct Owner_141a0db10 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    Context_141a0db10* context;       
    void* result;                     
};

extern "C" {
void FUN_141a0f9f0(void* arg2, void* data, void* name);
void FUN_141a0e390(void* arg2, Node_141a0db10* node, Argument_141a0db10* arg3, void* data, void* name);
}

void FUN_141a0db10(Owner_141a0db10* owner, void* arg2, Argument_141a0db10* arg3)
{
    if (owner->context->count == 0)
        FUN_141a0f9f0(arg2, &DAT_142dfabb8, &owner->context->nameHolder->name);

    Node_141a0db10* node = &owner->context->node;
    uint32_t selector = arg3->type & 0xf;

    if (selector != 0) {
        uint8_t kind = node->kind;
        if (kind != 0) {
            if (selector != kind || (kind == 0xc && arg3->object->extra->code != node->id))
                FUN_141a0e390(arg2, node, arg3, &DAT_142dfabf8, &owner->context->nameHolder->name);
        }
    }

    if ((arg3->type & 0xf) == 0) {
        owner->result = 0;
    } else {
        owner->result = ((arg3->type & 0xf) == 0xc)
            ? (void*)((uintptr_t)arg3->object | 1)
            : arg3->object;
    }
}
}   // namespace f4m_141a0db10

// @f4 0x141a0dbf0
namespace f4m_141a0dbf0 {
namespace hkbInternal {

union HksValue {
    void*    ptr;
    unsigned long long bits;
};

struct HksObject {
    unsigned int t;
    HksValue     v;
};

namespace hks {

struct ProtoEntry {
    void*         name;
    unsigned int  reserved;
    unsigned int  hidden;
    unsigned char ordinal;
    unsigned char slot;
    unsigned char pad[6];
};

struct StructProto {
    unsigned long long count;
    unsigned long long reserved[3];
    ProtoEntry         entries[1];
};

struct HashTable {
    HksObject getNext(HksObject* key);
};

struct ChunkHeader {
    void* link;
    void* owner;
};

struct StructInst : ChunkHeader {
    HksValue     m_slotStorage[1];
    StructProto* m_proto;
    HksValue     m_slotExtra;
    HashTable*   m_hash;

    unsigned char slotType(unsigned int slot) const
    {
        const unsigned char* types = (const unsigned char*)m_slotStorage + (slot & 7);
        return types[(slot & ~7ull) * 8];
    }

    HksObject getNext(HksObject* key) const;
};

} // namespace hks
} // namespace hkbInternal

extern hkbInternal::HksObject DAT_145b0a498;

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a0dbf0
HksObject StructInst::getNext(HksObject* key) const
{
    const StructProto* proto = m_proto;
    unsigned long long index;
    unsigned int type = key->t & 0xf;

    if (type == 0) {
        index = 0;
    } else {
        if (type != 4)
            goto tryHash;
        const ProtoEntry* found = 0;
        for (unsigned long long i = 0; i < proto->count; ++i) {
            if (proto->entries[i].name == key->v.ptr) {
                found = &proto->entries[i];
                break;
            }
        }
        if (!found)
            goto tryHash;
        index = (unsigned int)(found->ordinal + 1);
    }

    for (; index < proto->count; ++index) {
        const ProtoEntry& e = proto->entries[(unsigned char)index];
        if (e.hidden == 0) {
            if (slotType(e.slot) != 0) {
                HksObject result;
                void* name = e.name;
                key->t = 4;
                key->v.ptr = name;
                result.t = slotType(e.slot) & 0xf;
                result.v.bits = m_slotStorage[e.slot].bits;
                return result;
            }
        }
    }
    key->t = 0;

tryHash:
    if (m_hash)
        return m_hash->getNext(key);
    return DAT_145b0a498;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a0dbf0

// @f4 0x141a0dd60
namespace f4m_141a0dd60 {
// src: PC_PDB_2019 0x141a0dd60
// hkbInternal::hks::StructInst::struct_next_implementation

namespace hkbInternal {

union HksValue
{
    unsigned long long m_i;
    double             m_n;
    void*              m_p;
};

struct HksObject
{
    unsigned int t;
    HksValue     v;
};

namespace hks {

// One element of a struct definition. Each element is 0x38 bytes with the
// assigned-object value at +0x00, its status at +0x2c and the slot index at
// +0x31.
struct SlotView
{
    unsigned long long m_object;
    unsigned int       m_unk08;
    int                m_status;
    unsigned char      m_unk10;
    unsigned char      m_typeByte;
    unsigned char      m_pad12[6];
};

// The struct definition: slot count first, then the slot array.
struct ProtoView
{
    unsigned long long m_count;
    unsigned char      m_pad08[0x18];
    SlotView           m_slots[1];
};

struct HashTable
{
    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;
};

class StructInst
{
public:
    unsigned char m_pad00[0x10];
    HksValue      m_slotStorage[1];
    void*         m_pDef;
    void*         m_pad20;
    HashTable*    m_pHash;
    void struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const;
};

// Walks the definition's slots for the next assigned member and reports it in
// `key`/`val`; once the slots are exhausted, iteration continues into the
// hash part of the table, or ends.
void StructInst::struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const
{
    const ProtoView* def = (const ProtoView*)m_pDef;
    unsigned long long index;

    if ((it.t & 0xf) == 0)
        index = 0x40000000;
    else
    {
        index = it.v.m_i;
        if (index - 0x40000000 > 0x3fffffff)
            goto hashPart;
    }

    {
        const unsigned long long n = def->m_count;
        index = (index & 0xbfffffff) + 1;

        for (; index < n; ++index)
        {
            const SlotView& e = def->m_slots[(unsigned int)index];
            if (e.m_status != 0)
                continue;

            // A slot counts as assigned when its storage byte is set; the byte
            // is addressed as (index & 7) plus its group of eight.
            const unsigned int slot = e.m_typeByte;
            if (*((const unsigned char*)this + 0x10 + (slot & 7) + (slot & ~7ULL) * 8) == 0)
                continue;

            it.t = 2;
            it.v.m_i = index | 0x40000000;
            key.v.m_i = e.m_object;
            key.t = 4;

            HksObject o;
            o.t = *((const unsigned char*)this + 0x10 + (e.m_typeByte & 7) + (e.m_typeByte & ~7ULL) * 8) & 0xf;
            o.v.m_i = *(const unsigned long long*)((const char*)this + e.m_typeByte * 8 + 0x10);
            val = o;
            return;
        }
    }

    it.v.m_i = 0;
    it.t = 2;

hashPart:
    if (m_pHash)
        m_pHash->hksNext(it, key, val);
    else
        it.t = 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a0dd60

// @f4 0x141a0dea0
namespace f4m_141a0dea0 {
struct Variant_141a0dea0
{
    uint32_t type;
    uint32_t unk04;
    void* payload;
};

struct Holder_141a0dea0
{
    uint8_t unk00[0x10];
    void* inner;
};

struct Inner_141a0dea0
{
    uint8_t unk00[0x1e8];
    void* target;
};

void FUN_141a1baa0(void* target, Variant_141a0dea0* out, Variant_141a0dea0* in);

void* FUN_141a0dea0(Holder_141a0dea0* holder, void* payload)
{
    Inner_141a0dea0* inner = (Inner_141a0dea0*)holder->inner;

    Variant_141a0dea0 input;
    input.type = 4;
    input.payload = payload;

    Variant_141a0dea0 output;
    output = input;

    FUN_141a1baa0(inner->target, &input, &output);

    if ((input.type & 0xf) == 7)
        return (uint8_t*)input.payload + 0x20;
    return 0;
}
}   // namespace f4m_141a0dea0

// @f4 0x141a0df00
namespace f4m_141a0df00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class StructProto;

struct ProtoTable {
    uint8_t unknown000[0x1d8];
    StructProto const** prototypes;
};

}

struct lua_State {
    uint8_t unknown000[0x10];
    hks::ProtoTable* unknown010;
};

namespace hks {

StructProto const* FUN_141a0df00(lua_State* state, unsigned int index)
{
    return state->unknown010->prototypes[index - 1];
}

}
}
}   // namespace f4m_141a0df00

// @f4 0x141a0df20
namespace f4m_141a0df20 {
struct EntryArray_141a0df20
{
    char pad00[0x1d8];
    void** entries;      
    uint16_t count;      
};

struct Owner_141a0df20
{
    char pad00[0x10];
    EntryArray_141a0df20* array;  
};

void* FUN_141a0df20(Owner_141a0df20* owner, uint32_t index)
{
    if (index != 0)
    {
        EntryArray_141a0df20* array = owner->array;
        if (index <= array->count)
            return array->entries[index - 1];
    }
    return 0;
}
}   // namespace f4m_141a0df20

// @f4 0x141a0df50
namespace f4m_141a0df50 {
// src: PC_PDB_2019 0x141a0df50 hkbInternal::hks::StructUtil::newStructProto
extern char DAT_142dfac70[];
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct StructSlot { char pad0[8]; unsigned short m_structId; char pad0a[14]; };                 // src: reasoned
struct StructProto { unsigned long long m_numSlots; char pad8[0xc]; unsigned short m_typeId; char pad16[2]; unsigned long long m_name; StructSlot m_slots[1]; }; // src: reasoned
struct MemoryManager { char pad[1]; };
struct GlobalState {                                                                              // src: reasoned
  char pad0[0x1d8]; StructProto** m_structs; unsigned short m_numStructs; unsigned short m_structCapacity;
  char pad1e4[4]; unsigned long long m_structTable;
};
struct CallStack { char pad[1]; };
}
struct lua_State {
  char pad0[0x10]; hks::GlobalState* m_global; hks::CallStack m_callStack; char pad19[0x2f];
  HksObject* m_top; HksObject* m_base; HksObject* m_stackLast;
};
int FUN_141a0f9f0(lua_State* s, const char* fmt, ...);                                  // hksi_luaL_error
void* FUN_141a03b80(lua_State* s, unsigned long long size);                              // hksi_lua_newuserdata
void FUN_141a0b830(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v); // hks_obj_settable
namespace hks {
void FUN_141a076a0(CallStack* cs, lua_State* s, int n);                                  // CallStack::growApiStack
void* FUN_141a1b3a0(lua_State* s, unsigned long long size, int type);                   // getMemoryNoHeader
void FUN_141a064d0(GlobalState* mm, void* p, unsigned long long size, int type);        // MemoryManager::release
static inline void pushObject(lua_State* s, unsigned int t, unsigned long long v)
{
  HksObject o;
  o.v = v;
  o.t = t;
  HksObject* top = s->m_top;
  *top = o;
  s->m_top = top + 1;
}
StructProto* FUN_141a0df50(lua_State* s, const StructProto* src)
{
  unsigned short id = s->m_global->m_numStructs + 1;
  if (id >= 0x400)
    FUN_141a0f9f0(s, DAT_142dfac70);
  if (s->m_top + 3 > s->m_stackLast)
    FUN_141a076a0(&s->m_callStack, s, 3);
  pushObject(s, 5, s->m_global->m_structTable);
  pushObject(s, 4, src->m_name);
  unsigned long long size = (src->m_numSlots - 1) * sizeof(StructSlot) + sizeof(StructProto);
  StructProto* p = (StructProto*)FUN_141a03b80(s, size);
  memcpy(p, src, size);
  FUN_141a0b830(s, s->m_top - 3, s->m_top - 2, s->m_top - 1);
  HksObject** ptop = &s->m_top;
  *ptop -= 3;
  GlobalState* g = s->m_global;
  if (g->m_structCapacity == g->m_numStructs) {
    StructProto** arr = (StructProto**)FUN_141a1b3a0(s, sizeof(StructProto*) * (g->m_structCapacity * 2), 0x13);
    memcpy(arr, s->m_global->m_structs, s->m_global->m_structCapacity * sizeof(StructProto*));
    FUN_141a064d0(s->m_global, s->m_global->m_structs, s->m_global->m_structCapacity * sizeof(StructProto*), 0x13);
    s->m_global->m_structCapacity = s->m_global->m_structCapacity * 2;
    s->m_global->m_structs = arr;
  }
  p->m_typeId = id;
  s->m_global->m_structs[s->m_global->m_numStructs] = p;
  s->m_global->m_numStructs++;
  for (unsigned char i = 0; i < p->m_numSlots; ++i)
    if (p->m_slots[i].m_structId == 0x3ff)
      p->m_slots[i].m_structId = id;
  return p;
}
}
}
}   // namespace f4m_141a0df50
