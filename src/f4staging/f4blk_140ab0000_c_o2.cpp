// src/f4staging/f4blk_140ab0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include <type_traits>

// @f4 0x140abc080
namespace f4m_140abc080 {
class DynamicMemoryManagementPol;
template<class C, int N, class Policy> class BSStringT {
public:
    BSStringT& operator+=(const C*);
    C* pString;
    unsigned short sLen, sMaxLen;
};
namespace detail { template<class C, int B> class BSFixedString { public: const C* data; }; }
const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, 1>&);
class TESObjectREFR { public: const char* GetDisplayFullName(); };
struct CachedCategory { unsigned int value; bool valid; void* calculation; };
struct HUDNameContext { CachedCategory* category; void* first; void* second; void* third; void* fourth; void* fifth; };
unsigned int FUN_140abbe90(void*);
const char* FUN_140abbd60(void*);
TESObjectREFR** FUN_140ac6420(void*);
const detail::BSFixedString<char, 1>* FUN_140ac6b60(void*);
const char** FUN_140ac6c10(void*);
const char** FUN_140ac75d0(void*);
extern const char DAT_142c4bb83[];
extern const char DAT_142c55330[];

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
BSString* FUN_140abc080(HUDNameContext* context, BSString* result)
{
    result->pString = 0;
    result->sLen = 0;
    result->sMaxLen = 0;
    CachedCategory* category = context->category;
    if (!category->valid) {
        category->value = FUN_140abbe90(category->calculation);
        if (!category->valid) category->valid = true;
    }
    char buffer[512];
    switch (category->value) {
    case 1: {
        char* remainder = 0;
        const char* value = *FUN_140ac6c10(context->first);
        strcpy_s(buffer, sizeof(buffer), value ? value : DAT_142c4bb83);
        *result += strtok_s(buffer, DAT_142c55330, &remainder);
        break;
    }
    case 2:
        *result += (*FUN_140ac6420(context->second))->GetDisplayFullName();
        break;
    case 3:
        *result += *FUN_140ac75d0(context->third);
        break;
    case 4: {
        char* remainder = 0;
        strcpy_s(buffer, sizeof(buffer), FUN_140abbd60(context->fourth));
        *result += strtok_s(buffer, DAT_142c55330, &remainder);
        break;
    }
    case 5:
        *result += GetTextAfterLocalizationId_1401b2e10(*FUN_140ac6b60(context->fifth));
        break;
    }
    return result;
}
}   // namespace f4m_140abc080

// @f4 0x140abc1c0
namespace f4m_140abc1c0 {
class CopySource;
struct CopyResult;

void FUN_140abc080(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* FUN_140abc1c0(const CopySourceHolder* holder, CopyResult* out)
{
    FUN_140abc080(holder->source, out);
    return out;
}
}   // namespace f4m_140abc1c0

// @f4 0x140abc240
namespace f4m_140abc240 {
namespace {

struct LazyValue {
    uint8_t value;
    uint8_t initialized;
    uint16_t pad0;
    uint32_t pad1;
    uint64_t data;
};

struct RolloverQuery {
    LazyValue* label;       // 0x00
    LazyValue* secondary;   // 0x08
    void* activateInfo;     // 0x10
    void* displayInfo;      // 0x18
    LazyValue* target;      // 0x20
    void* objectInfo;       // 0x28
    LazyValue* commandFlag; // 0x30
    void* commandInfo;      // 0x38
    void* prefixInfo;       // 0x40
    LazyValue* note;        // 0x48
    void* noteInfo;         // 0x50
};

struct OutputString {
    char* text;
    uint32_t length;
};

template <uint8_t (*Compute)(uint64_t*)>
bool Resolve(LazyValue* field)
{
    if (!field->initialized) {
        field->value = Compute(&field->data);
        if (!field->initialized)
            field->initialized = 1;
    }
    return field->value != 0;
}

} // namespace

extern "C" {
extern const char DAT_142c4bb83[];
extern const char DAT_142c55330[];
extern const char DAT_142c7cb48[];

uint8_t FUN_140abada0(uint64_t*);
uint8_t FUN_140abbc90(uint64_t*);
uint8_t FUN_140aba770(uint64_t*);
uint8_t FUN_140ab9bb0(uint64_t*);
uint8_t FUN_140abb5d0(uint64_t*);
void* FUN_140ac6c10(void*);
void* FUN_140ac7d40(void*);
void** FUN_140ac6420(void*);
uint32_t* FUN_140ac7550(void*);
const char** FUN_140ac6510(void*);
const char* FUN_140abbd60(void*);
const char* FUN_14040b760(void*);
void FUN_14006e150(OutputString*, const char*);
int FUN_14006e490(OutputString*, const char*, const char*, const char*);
}

OutputString* FUN_140abc240(RolloverQuery* query, OutputString* output) // src: PC_PDB_2019 0x140abc240
{
    output->text = nullptr;
    output->length = 0;

    char ptemp[0x200];
    const char* text = nullptr;
    char* pstrtokRemainder;

    if (Resolve<FUN_140abada0>(query->label)) {
        if (Resolve<FUN_140abbc90>(query->secondary)) {
            pstrtokRemainder = nullptr;
            const char** info = static_cast<const char**>(FUN_140ac6c10(query->activateInfo));
            text = *info ? *info : DAT_142c4bb83;
            strcpy_s(ptemp, 0x200, text);
            strtok_s(ptemp, DAT_142c55330, &pstrtokRemainder);
            text = pstrtokRemainder;
        } else {
            const char** info = static_cast<const char**>(FUN_140ac7d40(query->displayInfo));
            text = *info ? *info : DAT_142c4bb83;
        }
    } else if (Resolve<FUN_140aba770>(query->target)) {
        if (*FUN_140ac6420(query->objectInfo) == nullptr) {
            text = *FUN_140ac6510(query->prefixInfo);
        } else if (Resolve<FUN_140ab9bb0>(query->commandFlag)
                   || *FUN_140ac7550(query->commandInfo) == 1
                   || *FUN_140ac7550(query->commandInfo) == 3) {
            text = *FUN_140ac6510(query->prefixInfo);
        } else {
            void* object = *FUN_140ac6420(query->objectInfo);
            const char** prefix = FUN_140ac6510(query->prefixInfo);
            const char* name = FUN_14040b760(object);
            FUN_14006e490(output, DAT_142c7cb48, *prefix, name);
            return output;
        }
    } else if (Resolve<FUN_140abb5d0>(query->note)) {
        pstrtokRemainder = nullptr;
        text = FUN_140abbd60(query->noteInfo);
        strcpy_s(ptemp, 0x200, text);
        strtok_s(ptemp, DAT_142c55330, &pstrtokRemainder);
        text = pstrtokRemainder;
    } else {
        return output;
    }

    FUN_14006e150(output, text);
    return output;
}
}   // namespace f4m_140abc240

// @f4 0x140abc460
namespace f4m_140abc460 {
class CopySource;
struct CopyResult;

void FUN_140abc240(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* FUN_140abc460(const CopySourceHolder* holder, CopyResult* out)
{
    FUN_140abc240(holder->source, out);
    return out;
}
}   // namespace f4m_140abc460

// @f4 0x140abc4a0
namespace f4m_140abc4a0 {
uint64_t FUN_140ac7b10(uint64_t);
uint64_t FUN_14006e150(uint64_t, uint64_t);
uint64_t FUN_140ac6640(uint64_t);
uint64_t FUN_140abada0(uint64_t);

extern unsigned char DAT_142c4bb83[];

struct ObservedLayout2 {
    uint64_t field0;
    uint32_t field8;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
};

uint64_t FUN_140abc4a0(const ObservedLayout1* typed1, ObservedLayout2* typed2)
{
    typed2->field0 = static_cast<uint64_t>(0);
    typed2->field8 = 0;
    const uint64_t value291 = typed1->field0;
    const uint8_t value321 = *reinterpret_cast<const uint8_t*>(value291 + 0x1);
    if (!(value321 != static_cast<uint8_t>(0))) {
        const uint64_t callResult411 = FUN_140abada0(value291 + 0x8);
        const uint8_t value461 = *reinterpret_cast<const uint8_t*>(value291 + 0x1);
        *reinterpret_cast<uint8_t*>(value291) = static_cast<uint8_t>(callResult411);
        if (!(value461 != 0)) {
            *reinterpret_cast<uint8_t*>(value291 + 0x1) = 1;
        }
    }
    const uint8_t value581 = *reinterpret_cast<const uint8_t*>(value291);
    if (!(value581 == 0)) {
        const uint64_t value631 = typed1->field8;
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value631 + 0x4);
        if (!(value671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value631 + 0x8);
            const uint64_t callResult771 = FUN_140ac6640(value731);
            const uint8_t value821 = *reinterpret_cast<const uint8_t*>(value631 + 0x4);
            const uint32_t value861 = *reinterpret_cast<const uint32_t*>(callResult771);
            *reinterpret_cast<uint32_t*>(value631) = value861;
            if (!(value821 != 0)) {
                *reinterpret_cast<uint8_t*>(value631 + 0x4) = 1;
            }
        }
        const uint32_t value961 = *reinterpret_cast<const uint32_t*>(value631);
        if (!(value961 != 1)) {
            const uint64_t value1011 = typed1->field10;
            const uint64_t callResult1051 = FUN_140ac7b10(value1011);
            const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(callResult1051);
            FUN_14006e150(reinterpret_cast<uintptr_t>(typed2), (value1171 != 0) ? value1171 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
        }
    }
    return reinterpret_cast<uintptr_t>(typed2);
}
}   // namespace f4m_140abc4a0

// @f4 0x140abc550
namespace f4m_140abc550 {
class CopySource;
struct CopyResult;

void FUN_140abc4a0(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* FUN_140abc550(const CopySourceHolder* holder, CopyResult* out)
{
    FUN_140abc4a0(holder->source, out);
    return out;
}
}   // namespace f4m_140abc550

// @f4 0x140abc580
namespace f4m_140abc580 {
// Leaf of the world-location accessor: follows the stored handle through the
// cache lookup and returns the value carried by the resolved record.
// FUN_140abc580  (provenance: no bound symbol; address-named)

// Resolved record: payload of interest sits at offset 0xe0.
struct ResolvedRecord {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    uint64_t value;  // offset 0xe0
};

struct CachedHandle {
    ResolvedRecord* record;  // offset 0
};

struct Holder {
    CachedHandle* handle;  // offset 0
};

extern "C" CachedHandle* FUN_140ac6420(CachedHandle* handle);

uint64_t FUN_140abc580(Holder* self) {
    CachedHandle* handle = FUN_140ac6420(self->handle);
    return handle->record->value;
}
}   // namespace f4m_140abc580

// @f4 0x140abc5c0
namespace f4m_140abc5c0 {
uint64_t FUN_140ac6420(uint64_t);

uint32_t FUN_140abc5c0(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
    if (!(value91 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        const uint64_t callResult191 = FUN_140ac6420(value151);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(callResult191);
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value281 + 0xe0);
        *reinterpret_cast<uint64_t*>(value61) = value311;
        if (!(value241 != 0)) {
            *reinterpret_cast<uint8_t*>(value61 + 0x8) = 1;
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value61);
    const uint8_t value501 = *reinterpret_cast<const uint8_t*>(value471 + 0x1a);
    return static_cast<uint32_t>(value501);
}
}   // namespace f4m_140abc5c0

// @f4 0x140abc630
namespace f4m_140abc630 {
class LookupKey;
class StateKey;

// src: reasoned name. What the first lookup returns: a pointer that is null when nothing is there.
struct PresenceRef {
    void* object;
};

PresenceRef* FUN_140ac6420(LookupKey* key);  // finds the object for the key
uint32_t* FUN_140ac7490(StateKey* key);      // the state for the key

// src: reasoned name. Holds an object key and a state key.
struct StateQuery {
    LookupKey* object;  // 00
    StateKey* state;    // 08
};

// src: reasoned name. Whether the object exists and its state is 0x32.
bool FUN_140abc630(const StateQuery* query)
{
    return FUN_140ac6420(query->object)->object && *FUN_140ac7490(query->state) == 0x32;
}
}   // namespace f4m_140abc630

// @f4 0x140abc690
namespace f4m_140abc690 {
uint64_t FUN_140ac6420(uint64_t);
uint64_t FUN_140ac7490(uint64_t);
uint64_t FUN_140aba770(uint64_t);

uint8_t FUN_140abc690(uint64_t *argument1)

{
  char *destination1;
  int64_t *destination2;
  int *value3;
  char value4;
  
  destination1 = (char *)*argument1;
  if (destination1[1] != '\0') goto done;
  destination2 = (int64_t *)FUN_140ac6420((uint64_t)(*(uint64_t *)(destination1 + 8)));
  if (*destination2 == 0) {
finish:
    value4 = '\0';
  }
  else {
    value3 = (int *)FUN_140ac7490((uint64_t)(*(uint64_t *)(destination1 + 0x10)));
    if (*value3 != 0x32) goto finish;
    value4 = '\x01';
  }
  *destination1 = value4;
  if (destination1[1] == '\0') {
    destination1[1] = '\x01';
  }
done:
  if (*destination1 != '\0') {
    destination1 = (char *)argument1[1];
    if (destination1[1] == '\0') {
      value4 = (char)(FUN_140aba770((uint64_t)(destination1 + 8)));
      *destination1 = value4;
      if (destination1[1] == '\0') {
        destination1[1] = '\x01';
      }
    }
    if (*destination1 == '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140abc690

// @f4 0x140abc730
namespace f4m_140abc730 {
uint64_t FUN_140ac6420(uint64_t);
uint64_t FUN_140089f10(uint64_t);

uint8_t FUN_140abc730(uint64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  

  value1 = (int64_t *)FUN_140ac6420((uint64_t)(*argument1));

  if (*value1 != 0) {

    value1 = (int64_t *)FUN_140ac6420((uint64_t)(*argument1));

    value2 = FUN_140089f10((uint64_t)(*(uint64_t *)(*value1 + 0x100)));

    if (value2 != 0) {

      return 1;

    }

  }

  return 0;

}
}   // namespace f4m_140abc730

// @f4 0x140abc7a0
namespace f4m_140abc7a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object5
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
};

void* FUN_140089f10(void*);
int FUN_140abbe90(void*);
Object3* FUN_140ac6420(void*);

bool FUN_140abc7a0(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        unsigned char value2;
        if (FUN_140ac6420(apArg1->m0->m8)->m0 != 0 && FUN_140089f10(FUN_140ac6420(value->m8)->m0->m100) != 0)
        {
            value2 = 1;
        }
        else
        {
            value2 = 0;
        }
        value->m0 = value2;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    void* value6 = value3;
    if (value3->m0 != 0)
    {
        Object5* value5 = apArg1->m8;
        if (apArg1->m8->m4 == 0)
        {
            Object5* value4 = apArg1->m8;
            value4->m0 = FUN_140abbe90(apArg1->m8->m8);
            if (value4->m4 == 0)
            {
                value4->m4 = 1;
            }
            value5 = value4;
        }
        if (value5->m0 != 3)
        {
            return true;
        }
        value6 = value5;
    }
    return false;
}
}   // namespace f4m_140abc7a0

// @f4 0x140abc850
namespace f4m_140abc850 {
// The object reached through the outer pointer holds a pointer to a record whose
// leading integer is examined here.
struct Abc850Record {
    int type;
};

struct Abc850Source {};

struct Abc850Outer {
    Abc850Source* source;
};

Abc850Record* FUN_140ac7490(Abc850Source* source);

bool FUN_140abc850(Abc850Outer* outer) {
    return FUN_140ac7490(outer->source)->type == 0x29;
}
}   // namespace f4m_140abc850

// @f4 0x140abc880
namespace f4m_140abc880 {
uint64_t FUN_140ac6420(uint64_t);

uint64_t FUN_140abc880(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
    if (!(value91 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        const uint64_t callResult191 = FUN_140ac6420(value151);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(callResult191);
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value281 + 0xe0);
        *reinterpret_cast<uint64_t*>(value61) = value311;
        if (!(value241 != 0)) {
            *reinterpret_cast<uint8_t*>(value61 + 0x8) = 1;
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value61);
    if ((value471 == 0) || !((*reinterpret_cast<const uint8_t*>(value471 + 0x1a)) == 0x29)) {
        return static_cast<uint64_t>(0);
    } else {
        return value471;
    }
}
}   // namespace f4m_140abc880

// @f4 0x140abc8f0
namespace f4m_140abc8f0 {
uint64_t FUN_140ac6420(uint64_t);
uint64_t FUN_140ac7490(uint64_t);
uint64_t FUN_140ac7cc0(uint64_t);

uint64_t FUN_140abc8f0(uint64_t *a1)
{
    char *v1;
    struct { uint64_t *v; } w_v2;
    int *v3;
    int64_t *v4;

    v1 = (char *)*a1;
    if (v1[1] == '\0') {
        v3 = (int *)FUN_140ac7490(*(uint64_t *)(v1 + 8));
        *v1 = *v3 == 0x29;
        if (v1[1] == '\0') {
            v1[1] = '\x01';
        }
    }
    if (*v1 != '\0') {
        v4 = (int64_t *)FUN_140ac7cc0(a1[1]);
        return *(uint64_t *)(*v4 + 0x158);
    }
    w_v2.v = (uint64_t *)a1[2];
    if (*(char *)(w_v2.v + 1) == '\0') {
        v4 = (int64_t *)FUN_140ac6420(w_v2.v[2]);
        *w_v2.v = *(uint64_t *)(*v4 + 0xe0);
        if (*(char *)(w_v2.v + 1) == '\0') {
            *(uint8_t *)(w_v2.v + 1) = 1;
        }
    }
    return *w_v2.v;
}
}   // namespace f4m_140abc8f0

// @f4 0x140abc9b0
namespace f4m_140abc9b0 {
extern uint64_t DAT_145a5fc90;
uint64_t FUN_140ac6420(uint64_t);
uint64_t FUN_140abc8f0(uint64_t);
uint64_t FUN_1412707b0(uint64_t, uint64_t);

uint8_t FUN_140abc9b0(uint64_t *argument1)

{
  uint64_t *destination1;
  int64_t *value2;
  uint64_t value3;
  char value4;
  
  value2 = (int64_t *)FUN_140ac6420((uint64_t)(*argument1));
  if (*value2 != 0) {
    destination1 = (uint64_t *)argument1[1];
    if (*(char *)(destination1 + 1) == '\0') {
      value3 = FUN_140abc8f0((uint64_t)(destination1 + 2));
      *destination1 = value3;
      if (*(char *)(destination1 + 1) == '\0') {
        *(uint8_t *)(destination1 + 1) = 1;
      }
    }
    value4 = (char)(FUN_1412707b0((uint64_t)(DAT_145a5fc90),(uint64_t)(*destination1)));
    if (value4 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140abc9b0

// @f4 0x140abca30
namespace f4m_140abca30 {
typedef uint64_t code_t(...);

extern uint64_t DAT_14372fcf8;
int64_t * FUN_140ac6420(int64_t *a1);
int64_t * FUN_140ac8970(int64_t *a1);

bool FUN_140abca30(uint64_t *a1)
{
  char *pc1;
  uint8_t *_Str2;
  uint64_t *pu3;
  int64_t l4;
  int64_t *pl5;
  char *_Str1;
  bool b6;

  pu3 = (uint64_t *)FUN_140ac6420((int64_t *)(*a1));
  l4 = (**(code_t **)(*(int64_t *)*pu3 + 0x5b0))(*pu3);
  if (l4 != 0) {
    _Str2 = (uint8_t *)(DAT_14372fcf8);
    pl5 = (int64_t *)FUN_140ac8970((int64_t *)(a1[1]));
    pc1 = (char *)*pl5;
    _Str1 = "";
    if (pc1 != (char *)0x0) {
      _Str1 = pc1;
    }
    b6 = false;
    if (_Str2 != (uint8_t *)0x0) {
      if (_stricmp(_Str1, (const char *)_Str2) == 0) {
        b6 = true;
      }
    } else if (pc1 == (char *)0x0) {
      b6 = true;
    }
    if (b6) {
      return true;
    }
  }
  return false;
}
}   // namespace f4m_140abca30

// @f4 0x140abcac0
namespace f4m_140abcac0 {
extern "C" const char* DAT_14372f5a8;
extern "C" const char DAT_142c4bb83[];

struct StrWrap {
    const char* str;

    int Compare(const char* other) const {
        const char* s = str ? str : DAT_142c4bb83;
        if (other) {
            return _stricmp(s, other);
        }
        return (str != 0) ? 1 : 0;
    }
};

extern "C" const StrWrap* FUN_140ac8970(void* obj);

struct Holder {
    void* obj;
};

extern "C" bool FUN_140abcac0(const Holder* self) {
    const char* target = DAT_14372f5a8;
    const StrWrap* w = FUN_140ac8970(self->obj);
    return w->Compare(target) == 0;
}
}   // namespace f4m_140abcac0

// @f4 0x140abcb50
namespace f4m_140abcb50 {
struct Sub_140abcb50 { char pad[8]; };
struct Item_140abcb50 { char pad[8]; };

bool FUN_140abcac0(void* sub);
bool FUN_140abca30(void* sub);
Item_140abcb50** FUN_140ac6420(void* owner);
bool FUN_140410140(Item_140abcb50* item);

struct Lazy_140abcb50 {
    bool value;
    bool valid;
    char pad[6];
    Sub_140abcb50 sub;
};

struct Owner_140abcb50 {
    Lazy_140abcb50* condA;
    void* owner;
    Lazy_140abcb50* condB;

    bool FUN_140abcb50();
};

bool Owner_140abcb50::FUN_140abcb50() {
    Lazy_140abcb50* a = condA;
    if (!a->valid) {
        bool v = FUN_140abcac0(&a->sub);
        a->value = v;
        if (!a->valid) a->valid = true;
    }
    if (!a->value) {
        if (*FUN_140ac6420(owner) != 0) {
            Lazy_140abcb50* b = condB;
            if (!b->valid) {
                bool v = FUN_140abca30(&b->sub);
                b->value = v;
                if (!b->valid) b->valid = true;
            }
            if (!b->value && FUN_140410140(*FUN_140ac6420(owner))) return true;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140abcb50

// @f4 0x140abcc00
namespace f4m_140abcc00 {
int FUN_141b42170(void* p);

// Holds the spin lock for its scope.
struct BSAutoLock_140abcc00
{
    explicit BSAutoLock_140abcc00(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_140abcc00() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Data_140abcc00
{
    char pad0[0x528];
    char member[0x540 - 0x528];     // 0x528
    bool ready;                     // 0x540
    char pad1[0x548 - 0x541];
    BSSpinLock lock;                // 0x548
};

struct Holder_140abcc00
{
    Data_140abcc00* data;

    bool FUN_140abcc00();
};

bool Holder_140abcc00::FUN_140abcc00()
{
    Data_140abcc00* d = data;
    bool ready;
    {
        BSAutoLock_140abcc00 guard(&d->lock);
        ready = d->ready;
    }
    return ready && FUN_141b42170(data->member);
}
}   // namespace f4m_140abcc00

// @f4 0x140abccb0
namespace f4m_140abccb0 {
// Resolves the value held in the first lazily-initialized slot.
bool FUN_140abada0(void* sub);
// Resolves the integer held in the second lazily-initialized slot.
int* FUN_140ac6640(void* sub);

// Sub-object whose address is handed to the first resolver.
struct SubA {
    char unk00;
};

// A byte-sized cached value with a one-shot guard, sub-object at offset 8.
struct CacheA {
    bool value;        // 0x0
    bool initialized;  // 0x1
    int unk04;         // 0x4
    SubA sub;          // 0x8
};

// A 32-bit cached value with a one-shot guard, resolver pointer at offset 8.
struct CacheB {
    int value;         // 0x0
    bool initialized;  // 0x4
    void* sub;         // 0x8
};

// Owner holding the two lazily-initialized slots.
struct Owner {
    CacheA* first;   // 0x0
    CacheB* second;  // 0x8
};

int FUN_140abccb0(Owner* self) {
    CacheA* a = self->first;
    if (!a->initialized) {
        a->value = FUN_140abada0(&a->sub);
        if (!a->initialized)
            a->initialized = true;
    }
    if (a->value) {
        CacheB* b = self->second;
        if (!b->initialized) {
            b->value = *FUN_140ac6640(b->sub);
            if (!b->initialized)
                b->initialized = true;
        }
        switch (b->value) {
        case 0:
            return 0x1a;
        case 1:
            return 0x1b;
        }
    }
    return 0x22;
}
}   // namespace f4m_140abccb0

// @f4 0x140abcd70
namespace f4m_140abcd70 {
// addr: 0x140abcd70
// src: public symbols, PC_PDB_2019 0x140abcd70

struct LockedFlag_140abcd70
{
    bool IsSet()
    {
        BSAutoLock<BSSpinLock> guard(lock);
        return value;
    }

    bool value;
    uint8_t pad01[7];
    BSSpinLock lock;
};

struct HUDRolloverModel_140abcd70
{
    uint8_t pad000[0x538];
    uint32_t value;
    uint8_t pad53C[4];
    LockedFlag_140abcd70 valid;
};

struct Lambda_140abcd70
{
    uint32_t FUN_140abcd70();

    HUDRolloverModel_140abcd70* self;
};

uint32_t Lambda_140abcd70::FUN_140abcd70()
{
    if (self->valid.IsSet())
    {
        return self->value;
    }
    return 0x22;
}
}   // namespace f4m_140abcd70

// @f4 0x140abce20
namespace f4m_140abce20 {
extern "C" int FUN_140abcd70(void* self);
extern "C" int FUN_140abccb0(void* self);

struct Cls_140abce20 {
    void* unk00;
    void* unk08;
};

struct Node_140abce20 {
    int value;
    uint8_t valid;
    uint8_t unk_field_1[3];
    void* unk08;
};

extern "C" bool FUN_140abce20(Cls_140abce20* self)
{
    Node_140abce20* a = static_cast<Node_140abce20*>(self->unk00);
    if (a->valid == 0) {
        int r = FUN_140abcd70(&a->unk08);
        a->value = r;
        if (a->valid == 0) {
            a->valid = 1;
        }
    }
    Node_140abce20* b = static_cast<Node_140abce20*>(self->unk08);
    if (b->valid == 0) {
        int r = FUN_140abccb0(b->unk08);
        b->value = r;
        if (b->valid == 0) {
            b->valid = 1;
        }
    }
    return a->value != b->value;
}
}   // namespace f4m_140abce20

// @f4 0x140abcec0
namespace f4m_140abcec0 {
enum CrosshairMode
{
    INVALID = 0,
    HOLSTERED = 1,
    MELEE = 2,
    HAND_TO_HAND = 3,
    GUN = 4,
    ADS_NO_SCOPE = 5,
    ADS = 6,
    COMMAND = 7,
    ACTIVATE = 8
};

template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

template <class TFunctor>
class BSTCachedCalculation;

class HUDRolloverModel;
class lambda_93f6bb602d78c5515970ab71c23b7e0a;
class lambda_e9b5912bfaf07e2906df034070109dc4;
class lambda_5a817c840c9f9d8a8a0880b297b4e4ed;
class lambda_4fb85a08f9654f1b5e6f6ea5af460f37;
class lambda_34357358392e405b1fc4c5107cadc693;
class lambda_d446bb1e501fc3edb675fd42c15d57eb;
class lambda_f869debaeec46f69b86f8ad22d64165d;
class lambda_4a847f2b1b62f6b42ea0048b4261237a;
class lambda_ffd5fc989af2362490fe5078ce0c7b78;
class lambda_cbd5779dc508b30efb9b5e3d90f1c272;
class lambda_46d9b811a0317e3fbecbfe2986656634;
class lambda_b9f595b149132af044412d54a73e03d1;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_6a9bf61a07403d15e32d451c0a13a74c;
class lambda_de2e78296680cee40c0ba07f7abfa906;

bool FUN_140ab9a10(const class lambda_a7aca2418be375bbf678a8f5ed5d5859* apClosure);

class lambda_a7aca2418be375bbf678a8f5ed5d5859
{
public:
    bool operator()() const;
    HUDRolloverModel* __this;
};

template <>
class BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140ab9a10(&Functor));
        return this->QValue();
    }
    lambda_a7aca2418be375bbf678a8f5ed5d5859 Functor;
};

bool FUN_140abba20(const class lambda_f9cf8c493007a86a599fa5a389cc1725* apClosure);

class lambda_f9cf8c493007a86a599fa5a389cc1725
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_93f6bb602d78c5515970ab71c23b7e0a>& pipboyActive;
    BSTCachedCalculation<lambda_e9b5912bfaf07e2906df034070109dc4>& rolloverSuppressed;
    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_5a817c840c9f9d8a8a0880b297b4e4ed>& showingCompanionMenu;
    BSTCachedCalculation<lambda_4fb85a08f9654f1b5e6f6ea5af460f37>& dialogueRefUsed;
    BSTCachedCalculation<lambda_34357358392e405b1fc4c5107cadc693>& useMultiActivateButtons;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_d446bb1e501fc3edb675fd42c15d57eb>& suppressCommandText;
    BSTCachedCalculation<lambda_f869debaeec46f69b86f8ad22d64165d>& useActivateText;
    BSTCachedCalculation<lambda_4a847f2b1b62f6b42ea0048b4261237a>& useAutoLoadDoorText;
};

template <>
class BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140abba20(&Functor));
        return this->QValue();
    }
    lambda_f9cf8c493007a86a599fa5a389cc1725 Functor;
};

class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
};

template <>
class BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }
    lambda_ffd5fc989af2362490fe5078ce0c7b78 Functor;
};

bool FUN_140ab9db0(const lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak;
};

template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140ab9db0(&Functor));
        return this->QValue();
    }
    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor;
};

bool FUN_140ab9f30(const lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent;
};

template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140ab9f30(&Functor));
        return this->QValue();
    }
    lambda_46d9b811a0317e3fbecbfe2986656634 Functor;
};

bool FUN_140aba6b0(const lambda_b9f595b149132af044412d54a73e03d1* apClosure);

class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;
};

template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(FUN_140aba6b0(&Functor));
        return this->QValue();
    }
    lambda_b9f595b149132af044412d54a73e03d1 Functor;
};

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    uint8_t unknown00C[0x4];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int QIndex() const { return uiIndex; }
private:
    unsigned int uiIndex;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        bool GetFlags(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
        uint8_t unknown010[0x100];
        unsigned int uiFlags;
        uint8_t unknown114[0x23];
        char eType;
    };
    uint8_t unknown068[0x130];
    InstanceData WeaponData;
};

enum WEAPON_STATE
{
    WEAPON_SHEATHED = 0,
    WEAPON_WANT_TO_DRAW = 1,
    WEAPON_DRAWING = 2,
    WEAPON_DRAWN = 3,
    WEAPON_WANT_TO_SHEATH = 4,
    WEAPON_SHEATHING = 5,
    WEAPON_STATE_COUNT = 6
};

enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

class ActorState
{
public:
    WEAPON_STATE GetWeaponState() const { return WEAPON_STATE(nWeaponState); }
    GUN_STATE QGunState() const { return GUN_STATE(nGunState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t unknown008[0x10];
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter : public Actor
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern BGSEquipIndex DAT_1458e2998;

class lambda_8022aa1ecef21b90f81b2e7ef14cf80a
{
public:
    CrosshairMode operator()() const;

    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725>& showRollover;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
};

// src: PC_PDB_2019 0x140abcec0
CrosshairMode lambda_8022aa1ecef21b90f81b2e7ef14cf80a::operator()() const
{
    CrosshairMode mode = ACTIVATE;
    if (pickRefIsQuickContainer())
    {
        mode = ACTIVATE;
    }
    else if (showRollover())
    {
        if (useCommandText() && hasActorDoingPlayerCommand() && (!playerShouldActivate() || inRoboticsExpertCommandMode()))
        {
            mode = COMMAND;
        }
        else
        {
            mode = ACTIVATE;
        }
    }
    else
    {
        BGSObjectInstanceT<TESObjectWEAP> weaponInstance = pPlayer->GetCurrentWeapon(DAT_1458e2998);
        const WEAPON_STATE state = pPlayer->GetWeaponState();
        // Q14: Bind the base pointer after the first state read so VC11
        // reloads the packed state only on the ranged crosshair path.
        const ActorState* playerState = pPlayer.m_pObject;
        if (state != WEAPON_WANT_TO_DRAW && state != WEAPON_DRAWING && state != WEAPON_DRAWN)
        {
            mode = HOLSTERED;
        }
        else
        {
            TESObjectWEAP* pWeapon = weaponInstance.QObject();
            if (!pWeapon)
            {
                mode = HAND_TO_HAND;
            }
            else if (static_cast<unsigned int>(pWeapon->WeaponData.eType + 1) <= 7)
            {
                mode = MELEE;
            }
            else
            {
                const bool sighted = playerState->QGunState() == GUN_STATE_SIGHTED ||
                                     playerState->QGunState() == GUN_STATE_FIRING_SIGHTED;
                if (sighted)
                {
                    const TESObjectWEAP::InstanceData* pInstanceData = weaponInstance.QInstanceData();
                    mode = (pInstanceData ? pInstanceData->GetFlags(0x200000)
                                          : pWeapon->WeaponData.GetFlags(0x200000)) ? ADS : ADS_NO_SCOPE;
                }
                else
                {
                    mode = GUN;
                }
            }
        }
    }
    return mode;
}
}   // namespace f4m_140abcec0
