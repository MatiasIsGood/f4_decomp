// src/f4staging/f4blk_141a00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141a0c060
namespace f4m_141a0c060 {
struct Object_141a0c060
{
    uint8_t* data;      
    uint32_t unk08;
    uint32_t kind;      
};

const char* FUN_141a0c060(Object_141a0c060* obj)
{
    switch (obj->kind)
    {
    case 0:
        return (const char*)(obj->data + 0x14);
    case 1:
        return "meta";
    case 2:
        return "proxytable";
    case 3:
        return "__structure_internals__";
    default:
        return 0;
    }
}
}   // namespace f4m_141a0c060

// @f4 0x141a0c0a0
namespace f4m_141a0c0a0 {
// src: PC_PDB_2019 0x141a0c0a0
namespace hkbInternal {
namespace hks {
struct InternString;
struct StructSlot {
  InternString* m_name;
  unsigned short m_protoIndex;
  unsigned char m_type;
  int m_specialSlot;
  unsigned char m_slotIndex;
  unsigned char m_slotPosIndex;
  StructSlot(InternString* name, unsigned short protoIndex, unsigned int type, unsigned int slotIndex);
};
StructSlot::StructSlot(InternString* name, unsigned short protoIndex, unsigned int type, unsigned int slotIndex)
{
  m_name = name;
  m_protoIndex = protoIndex;
  m_type = (unsigned char)type;
  m_slotIndex = (unsigned char)slotIndex;
  m_slotPosIndex = (unsigned char)((unsigned long long)slotIndex / 7 * 8 + 1 + (unsigned long long)slotIndex % 7);
}
}
}
}   // namespace f4m_141a0c0a0

// @f4 0x141a0c100
namespace f4m_141a0c100 {
namespace hkbInternal {struct lua_State;enum HksObjectType {TNIL=0};namespace hks {
class InternString;
extern "C" InternString DAT_14383bdd8;
enum StructSlotType {SLOT_DEFAULT=3};
struct StructSlot {InternString* m_name;unsigned short m_protoIndex;unsigned char m_type;StructSlotType m_specialSlot;unsigned char m_slotIndex,m_slotPosIndex;
 StructSlot(){memset(this,0,sizeof(*this));m_slotPosIndex=0;m_name=&DAT_14383bdd8;m_specialSlot=SLOT_DEFAULT;}
};
class StructProto {public:unsigned __int64 m_slotsSize;int m_hasMeta,m_hasBacking,m_isForward;unsigned short m_protoIndex;InternString* m_name;StructSlot m_slots[1];
 StructProto(lua_State*,InternString*);protected:void addMeta(lua_State*,HksObjectType,const StructProto*);void addBacking(lua_State*);
};
}}
extern "C" hkbInternal::hks::InternString DAT_14383bdd8;
// src: PC_PDB_2019 0x141a0c100
hkbInternal::hks::StructProto::StructProto(lua_State* s,InternString* name):m_slotsSize(0),m_hasMeta(0),m_hasBacking(0),m_isForward(0),m_protoIndex(1023),m_name(name){
 ++m_slotsSize;addMeta(s,TNIL,0);addBacking(s);m_hasMeta=0;m_hasBacking=0;
}
}   // namespace f4m_141a0c100

// @f4 0x141a0c190
namespace f4m_141a0c190 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
};


uint32_t FUN_141a0c190(Object* __restrict apArg1)
{
    auto t1 = apArg1->m0;
    return ((unsigned __int64)(((((((((t1))))))))) < 0xe0);
}
}   // namespace f4m_141a0c190

// @f4 0x141a0c1b0
namespace f4m_141a0c1b0 {
uint64_t FUN_141a0c1b0(uint64_t *argument1,uint64_t argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value2 = 0;
  if (*argument1 != 0) {
    value1 = argument1 + 4;
    do {
      if (*value1 == argument2) {
        return 0;
      }
      value2 = value2 + 1;
      value1 = value1 + 3;
    } while (value2 < *argument1);
  }
  return 1;
}
}   // namespace f4m_141a0c1b0

// @f4 0x141a0c1e0
namespace f4m_141a0c1e0 {
void FUN_141a0da20(void*, void*, int, int);

void FUN_141a0c1e0(void* apArg1, void* apArg2)
{
    FUN_141a0da20(apArg1, apArg2, 0, 0xffff);
}
}   // namespace f4m_141a0c1e0

// @f4 0x141a0c200
namespace f4m_141a0c200 {
void FUN_141a0da20(void*, void*, void*, int);

void FUN_141a0c200(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a0da20(apArg1, apArg2, apArg3, 0xffff);
}
}   // namespace f4m_141a0c200

// @f4 0x141a0c220
namespace f4m_141a0c220 {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    unsigned short m14; // +0x14
};

void FUN_141a0da20(void*, void*, int, int);

void FUN_141a0c220(void* apArg1, void* apArg2, Object* apArg3)
{
    FUN_141a0da20(apArg1, apArg2, 0xc, apArg3->m14);
}
}   // namespace f4m_141a0c220

// @f4 0x141a0c240
namespace f4m_141a0c240 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


void FUN_141a0c240(Object* apArg1)
{
    apArg1->mc = 1;
}
}   // namespace f4m_141a0c240

// @f4 0x141a0c250
namespace f4m_141a0c250 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x8];
    int m8; // +0x8
    char padc[0x34];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    int FUN_141a0c250(Object2* apArg2) throw();
};

struct Object2
{
    uint8_t pad0[20];
    unsigned short m14; // +0x14
};


int Object::FUN_141a0c250(Object2* apArg2)
{
    this->m8 = 1;
    this->m42 = 0xc;
    auto t1 = apArg2->m14;
    this->m40 = apArg2->m14;
    return (((t1)));
}
}   // namespace f4m_141a0c250

// @f4 0x141a0c270
namespace f4m_141a0c270 {
// src: PC_PDB_2019 0x141a0c270
namespace hkbInternal
{
enum HksObjectType
{
    TYPE_NONE = 0,
    TYPE_STRUCT = 1
};

namespace hks
{

struct InternString;

struct StructSlot
{
    unsigned __int64 unk00;
    unsigned short f08;
    unsigned char f0a;
    unsigned char unk0b;
    void* unk10;
};

class StructProto
{
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[2];
    void enableMeta(HksObjectType eType);
};

}}

void hkbInternal::hks::StructProto::enableMeta(hkbInternal::HksObjectType eType)
{
    m_hasMeta = 1;
    m_slots[1].f0a = (unsigned char)eType;
    m_slots[1].f08 = 0;
}
}   // namespace f4m_141a0c270

// @f4 0x141a0c290
namespace f4m_141a0c290 {
namespace hkbInternal { namespace hks {

struct InternString { char dummy; };
struct StructSlot
{
    unsigned __int64 m_a;
    unsigned short m_b;
    unsigned char m_c;
    unsigned int m_d;
    unsigned char m_e;
    unsigned char m_f;
    char m_pad[6];
};

inline bool slotsEqual(const StructSlot& a, const StructSlot& b)
{
    return b.m_a == a.m_a && b.m_b == a.m_b && b.m_c == a.m_c &&
           b.m_d == a.m_d && b.m_e == a.m_e && b.m_f == a.m_f;
}

class StructProto
{
public:
    int isEqual(const StructProto* other) const;
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PC_PDB_2019 0x141a0c290
int StructProto::isEqual(const StructProto* other) const
{
    if (m_name != other->m_name)
        return 0;
    if (m_slotsSize != other->m_slotsSize)
        return 0;
    if (m_hasMeta != other->m_hasMeta)
        return 0;
    if (m_hasBacking != other->m_hasBacking)
        return 0;
    for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        if (!slotsEqual(other->m_slots[i], m_slots[i]))
            return 0;
    return 1;
}

}}
}   // namespace f4m_141a0c290

// @f4 0x141a0c320
namespace f4m_141a0c320 {
extern const char *DAT_14383b5d0[];

namespace hkbInternal {
struct lua_State;
const char *hksi_lua_pushfstring(lua_State *, const char *, ...);
namespace hks {
class InternString {
  public:
    void *m_next;
    size_t m_lengthbits;
    unsigned m_hash;
    char m_data[30];
};
class StructSlot {
  public:
    InternString *m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
    const char *getUserFriendlyName() const;
};
class StructProto {
  public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString *m_name;
    StructSlot m_slots[1];
    static InternString *getLoadedSlotName(lua_State *, int, const StructSlot *);
    static int isEqualForLoading(lua_State *, int, const StructProto *, const StructProto *);
};
namespace StructUtil {
const StructProto *findProto(lua_State *, unsigned);
}
// src: PC_PDB_2019 0x141a0c320
int StructProto::isEqualForLoading(lua_State *s, int storagePlace, const StructProto *vmProto,
                                   const StructProto *loadedProto) {
    if (!vmProto)
        return 1;
    if (vmProto->m_slotsSize != loadedProto->m_slotsSize) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': %i slots in the "
                             "loaded version, but %i slots in the VM",
                             vmProto->m_name->m_data, loadedProto->m_slotsSize - 3,
                             vmProto->m_slotsSize - 3);
        return 0;
    }
    if (vmProto->m_hasMeta != loadedProto->m_hasMeta) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': meta slot exists in "
                             "the %s, but not in the %s",
                             vmProto->m_name->m_data, vmProto->m_hasMeta ? "VM" : "loaded version",
                             vmProto->m_hasMeta ? "loaded version" : "VM");
        return 0;
    }
    if (vmProto->m_hasBacking != loadedProto->m_hasBacking) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': proxytable option "
                             "defined in the %s, but not in the %s",
                             vmProto->m_name->m_data,
                             vmProto->m_hasBacking ? "VM" : "loaded version",
                             vmProto->m_hasBacking ? "loaded version" : "VM");
        return 0;
    }
    for (size_t i = 0; i < vmProto->m_slotsSize; ++i) {
        const StructSlot &vm = vmProto->m_slots[i], &loaded = loadedProto->m_slots[i];
        if (vm.m_name != loaded.m_name) {
            hksi_lua_pushfstring(s,
                                 "Conflict when loading structure prototype '%s': name or slot "
                                 "order conflict; VM slot is '%s', loaded slot is '%s'",
                                 vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                 loaded.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type != loaded.m_type) {
            const char *loadedType, *vmType;
            if (!loaded.m_type) {
                loadedType = vmType = DAT_14383b5d0[0];
            } else {
                loadedType = loaded.m_type != 12
                                 ? DAT_14383b5d0[loaded.m_type + 2]
                                 : getLoadedSlotName(s, storagePlace, &loaded)->m_data;
                vmType = DAT_14383b5d0[0];
            }
            if (vm.m_type)
                vmType = vm.m_type != 12
                             ? DAT_14383b5d0[vm.m_type + 2]
                             : StructUtil::findProto(s, vm.m_protoIndex)->m_name->m_data;
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' defined with type '%s' "
                "in the VM, but with type '%s' in the loaded version",
                vmProto->m_name->m_data, vm.getUserFriendlyName(), vmType, loadedType);
            return 0;
        }
        if (vm.m_specialSlot != loaded.m_specialSlot) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' differs in internal "
                "definition. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_slotPosIndex != loaded.m_slotPosIndex) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': structure layout differs on slot "
                "'%s'. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type == 12) {
            InternString *vmName = StructUtil::findProto(s, vm.m_protoIndex)->m_name;
            InternString *loadedName = getLoadedSlotName(s, storagePlace, &loaded);
            if (vmName != loadedName) {
                hksi_lua_pushfstring(s,
                                     "Conflict when loading structure prototype '%s': slot '%s' "
                                     "listed as containing structure '%s' in the VM, and structure "
                                     "'%s' in the loaded version.",
                                     vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                     vmName->m_data, loadedName->m_data);
                return 0;
            }
        }
    }
    return 1;
}
}
}
}   // namespace f4m_141a0c320

// @f4 0x141a0c660
namespace f4m_141a0c660 {
namespace hkbInternal {

struct HksObject {
    int m_type;
    int m_padding;
    unsigned __int64 m_value;
};

struct lua_State;

namespace hks {

struct InternString {
    unsigned __int64 m_chunkHeader;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct StructSlot {
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

}

struct HksGlobal {
    char m_padding[0x1c8];
    HksObject m_loadedSlotNames;
};

struct lua_State {
    char m_chunkHeader[0x10];
    HksGlobal* m_global;
    char m_callStack[0x30];
    HksObject* m_apistack;
    HksObject* m_apistackBase;
    char m_padding[0x18];
    HksObject m_globals;
    HksObject m_cEnv;
};

void FUN_141a0b8c0(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

namespace hks {

struct StructProto {
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];

    static InternString* getLoadedSlotName(lua_State* s, int storagePlace, const StructSlot* slot);
};

}
}

hkbInternal::hks::InternString* FUN_141a51170(hkbInternal::HksObject* object);

// src: PC_PDB_2019 0x141a0c660
hkbInternal::hks::InternString* hkbInternal::hks::StructProto::getLoadedSlotName(
    hkbInternal::lua_State* s, int storagePlace, const hkbInternal::hks::StructSlot* slot)
{
    HksObject* top = s->m_apistack;
    top->m_value = slot->m_protoIndex;
    top->m_type = 2;
    HksObject* newTop = top + 1;
    s->m_apistack = newTop;

    HksObject* table;
    if (storagePlace > -10000) {
        if (storagePlace > 0) {
            table = s->m_apistackBase - 1 + storagePlace;
        } else {
            table = &newTop[storagePlace];
        }
    } else if (storagePlace == -10000) {
        table = (HksObject*)((char*)s->m_global + 0x1c8);
    } else if (storagePlace == -10002) {
        table = &s->m_globals;
    } else if (storagePlace == -10001) {
        HksObject* objects = *(HksObject**)((char*)s->m_apistackBase - 8);
        unsigned __int64 value = *(unsigned __int64*)((char*)objects + 0x18);
        s->m_cEnv.m_type = 5;
        s->m_cEnv.m_value = value;
        table = &s->m_cEnv;
    } else {
        HksObject* objects = *(HksObject**)((char*)s->m_apistackBase - 8);
        table = (HksObject*)((char*)objects + ((size_t)(-10003 - storagePlace) + 3) * 16);
    }

    FUN_141a0b8c0(s, table, newTop - 1, newTop - 1);

    HksObject* stackTop = &s->m_apistack[-1];
    InternString* result = *(InternString**)((char*)(((uintptr_t)stackTop < (uintptr_t)s->m_apistackBase)
                                                         ? (void*)0
                                                         : FUN_141a51170(&s->m_apistack[-1])) + 0x18);
    s->m_apistack = stackTop;
    return result;
}
}   // namespace f4m_141a0c660

// @f4 0x141a0c770
namespace f4m_141a0c770 {
struct SearchState_141a0c770
{
    uint32_t status;                     
    uint32_t unk04;                      
    uint32_t value;                      
};

struct ResultState_141a0c770
{
    uint32_t status;                     
    uint32_t unk04;                      
    void* object;                        
};

struct SourceData_141a0c770
{
    uint32_t unk00;                      
    uint32_t unk04;                      
    uint32_t unk08;                      
    uint32_t unk0c;                      
    uint32_t unk10;                      
    uint32_t unk14;                      
    uint32_t unk18;                      
    uint32_t count;                      

    void FUN_141a1d310(void* context, SearchState_141a0c770* search, ResultState_141a0c770* result);
    void FUN_141a1bfa0(ResultState_141a0c770* result, SearchState_141a0c770* search);
};

struct Context_141a0c770
{
    void* FUN_141a1b560(uint32_t first, uint32_t count);
    void* FUN_141a0df00(uint16_t value);
    void FUN_141a0d8b0(void* item, void* target, void* found);
};

struct Target_141a0c770
{
    void FUN_141a1d5d0(uint32_t flags);
    void FUN_141a1d710(uint32_t flags);
};

void FUN_141a0c770(Context_141a0c770* context, SourceData_141a0c770* source, Target_141a0c770* target, uint32_t enabled)
{
    target->FUN_141a1d5d0(1);

    if (enabled != 0)
    {
        void* item = context->FUN_141a1b560(0, source->count + 1);

        SearchState_141a0c770 search;
        ResultState_141a0c770 result;
        search.value = 1;
        result.object = item;
        search.status = 1;
        result.status = 5;

        source->FUN_141a1d310(context, &search, &result);

        search.status = 0;
        source->FUN_141a1bfa0(&result, &search);

        while ((result.status & 0xf) != 0)
        {
            if ((search.status & 0xf) == 2)
            {
                void* found = context->FUN_141a0df00(search.value);
                context->FUN_141a0d8b0(item, target, found);
            }
            source->FUN_141a1bfa0(&result, &search);
        }
    }

    target->FUN_141a1d710(0);
}
}   // namespace f4m_141a0c770
