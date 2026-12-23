// src/f4staging/f4blk_1405d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1405d0040
namespace f4m_1405d0040 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405d0040(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405d0040

// @f4 0x1405d00a0
namespace f4m_1405d00a0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405d00a0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405d00a0

// @f4 0x1405d0100
namespace f4m_1405d0100 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405d0100(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405d0100

// @f4 0x1405d0160
namespace f4m_1405d0160 {
// Returns zero.
int FUN_1405d0160() { return 0; }
}   // namespace f4m_1405d0160

// @f4 0x1405d0170
namespace f4m_1405d0170 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405d0170(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405d0170

// @f4 0x1405d0180
namespace f4m_1405d0180 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESNPC;

const OBJECT_TYPE kTESNPCObjectType = static_cast<OBJECT_TYPE>(13);
typedef ConcreteObjectFormFactory<
    TESNPC, static_cast<ENUM_FORM_ID>(0x2D),
    kTESNPCObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> TESNPCObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESNPCObjectFactory*)
{
    return kTESNPCObjectType;
}
}   // namespace f4m_1405d0180

// @f4 0x1405d0190
namespace f4m_1405d0190 {
// FUN_1405d0190: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1405d0190 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1405d0190(const Entry_1405d0190* a_it, const Entry_1405d0190* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1405d0190* FUN_1405d0190(Entry_1405d0190* a_begin, Entry_1405d0190* a_end)
{
    while (IsEmpty_1405d0190(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1405d0190

// @f4 0x1405d01b0
namespace f4m_1405d01b0 {
// FUN_1405d01b0: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1405d01b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1405d01b0(const Entry_1405d01b0* a_it, const Entry_1405d01b0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1405d01b0* FUN_1405d01b0(Entry_1405d01b0* a_begin, Entry_1405d01b0* a_end)
{
    while (IsEmpty_1405d01b0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1405d01b0

// @f4 0x1405d01d0
namespace f4m_1405d01d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1405d01d0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1405d01d0

// @f4 0x1405d01e0
namespace f4m_1405d01e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_1405d01e0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1405d01e0

// @f4 0x1405d01f0
namespace f4m_1405d01f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1405d01f0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1405d01f0

// @f4 0x1405d0200
namespace f4m_1405d0200 {
// Returns the fixed count of items this family of objects holds.
int32_t FUN_1405d0200()
{
    return 6;
}
}   // namespace f4m_1405d0200

// @f4 0x1405d0210
namespace f4m_1405d0210 {
class TESBoundObject;
class TBO_InstanceData;
class TESNPC {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry DAT_143715700[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x1405d0210
template <>
const char* Bridge<TESNPC::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = DAT_143715700[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace f4m_1405d0210

// @f4 0x1405d0250
namespace f4m_1405d0250 {
extern "C" {
    extern const void* DAT_143715718[];
}

void* FUN_1405d0250(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_143715718[offset];
}
}   // namespace f4m_1405d0250

// @f4 0x1405d0270
namespace f4m_1405d0270 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_1405d0270
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_1405d0270
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_1405d0270* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_1405d0270 DAT_143715700[];

// The owner of the lookup (its members are not used here).
struct TableReader_1405d0270
{
	float FUN_1405d0270(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_1405d0270::FUN_1405d0270(uint32_t a_index) const
{
	return DAT_143715700[a_index].GetFloat();
}
}   // namespace f4m_1405d0270

// @f4 0x1405d02a0
namespace f4m_1405d02a0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_143715728[];

uint8_t FUN_1405d02a0(void* object, uint32_t index)
{
    return DAT_143715728[index].unknown000;
}
}   // namespace f4m_1405d02a0

// @f4 0x1405d02c0
namespace f4m_1405d02c0 {
extern uint8_t DAT_143715710[];

uint32_t FUN_1405d02c0(uint64_t argument1,int64_t argument2)



{

  int value1;

  uint32_t value2;

  int64_t *value3;

  

  value2 = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(DAT_143715710);

  do {

    if ((*value3 != 0) && (argument2 != 0)) {

      value1 = _stricmp((const char*)(*value3), (const char*)(argument2));

      if (value1 == 0) {

        return value2;

      }

    }

    value2 = value2 + 1;

    value3 = value3 + 6;

  } while (value2 < 6);

  return 0xffffffff;

}
}   // namespace f4m_1405d02c0

// @f4 0x1405d0330
namespace f4m_1405d0330 {
extern "C" {
    extern const void* DAT_143715710[];
}

void* FUN_1405d0330(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_143715710[offset];
}
}   // namespace f4m_1405d0330

// @f4 0x1405d0350
namespace f4m_1405d0350 {
class TESBoundObject;
class TBO_InstanceData;
class TESNPC {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry DAT_143715700[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x1405d0350
template <>
bool Bridge<TESNPC::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(DAT_143715700[auiIndex], instance, value);
}
}
}
}   // namespace f4m_1405d0350

// @f4 0x1405d0380
namespace f4m_1405d0380 {
// addr: 0x1405d0380
// src: public symbol name, PC_PDB_2019 0x1405d0380

// A colour with four float channels.
struct NiColorA_1405d0380
{
    float r;  // 0x00
    float g;  // 0x04
    float b;  // 0x08
    float a;  // 0x0c
};

// NiColorA::GetRGBA: scales each channel to a byte and packs them with red
// in the lowest byte and alpha in the highest.
void FUN_1405d0380(NiColorA_1405d0380* self, unsigned int* auiOut)
{
    unsigned char aucChannel[4];
    unsigned int auiHigh[1];

    aucChannel[1] = (unsigned char)(unsigned int)(self->g * 255.0f);
    aucChannel[2] = (unsigned char)(unsigned int)(self->b * 255.0f);
    auiHigh[0] = (unsigned int)(self->a * 255.0f) << 8;
    *auiOut = (((auiHigh[0] | aucChannel[2]) << 8 | aucChannel[1]) << 8) | (unsigned char)(unsigned int)(self->r * 255.0f);
}
}   // namespace f4m_1405d0380

// @f4 0x1405d03e0
namespace f4m_1405d03e0 {
struct NiRTTI;
extern const NiRTTI DAT_1458d4c08;

class BSTransformExtra {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTransformExtra::GetRTTI() const
{
    return &DAT_1458d4c08;
}
}   // namespace f4m_1405d03e0

// @f4 0x1405d03f0
namespace f4m_1405d03f0 {
struct Data_1405d03f0
{
    uint8_t unk00[0x30];
    uint8_t value[8]; // 0x30
};

extern uint8_t DAT_143848810[]; // the default value

// A 0xa0-byte entry: its own value at 0, or an override at 0x88.
struct Entry_1405d03f0
{
    uint8_t         value[0x88]; // 0x00
    Data_1405d03f0* override;    // 0x88
    uint8_t         unk90[0x10];
};

struct Owner_1405d03f0
{
    uint8_t          unk000[0x30];
    uint8_t          value[0x118]; // 0x30
    Entry_1405d03f0* entries;      // 0x148
};

struct Ref_1405d03f0
{
    void* FUN_1405d03f0() const;

    Owner_1405d03f0* owner; // 0x00
    int32_t          index; // 0x08
};

void* Ref_1405d03f0::FUN_1405d03f0() const
{
    if (owner)
    {
        if (index >= 0)
        {
            Entry_1405d03f0* entry = &owner->entries[index];
            return entry->override ? entry->override->value : entry->value;
        }
        return owner->value;
    }
    return DAT_143848810;
}
}   // namespace f4m_1405d03f0

// @f4 0x1405d0430
namespace f4m_1405d0430 {
float FUN_1405d0430(int apArg1)
{
    if (apArg1 == 0)
    {
        return -2.0f;
    }
    return 2.0f;
}
}   // namespace f4m_1405d0430

// @f4 0x1405d0450
namespace f4m_1405d0450 {
// src: reasoned
struct Owner_1405d0450
{
    void* FUN_1405d0450(int32_t index) const;

    uint8_t unk000[0x698];
    void**  slots[1]; // 0x698, indexed
};

// The value in the indexed slot, or NULL when the slot is empty.
void* Owner_1405d0450::FUN_1405d0450(int32_t index) const
{
    void** slot = slots[index];
    return slot ? *slot : NULL;
}
}   // namespace f4m_1405d0450

// @f4 0x1405d0470
namespace f4m_1405d0470 {
struct FUN_140319dc0_Result
{
    uint8_t unknown000;
};

class FUN_140319dc0_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual FUN_140319dc0_Result* unknown010() = 0;
};

FUN_140319dc0_Result* FUN_1405d0470(FUN_140319dc0_Object* object)
{
    FUN_140319dc0_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace f4m_1405d0470

// @f4 0x1405d06d0
namespace f4m_1405d06d0 {
struct DispatchView1405d06d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView1405d06d0* view, uint32_t index, uint32_t width);

void FUN_1405d06d0(void* self, uint32_t index)
{
    DispatchView1405d06d0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_1405d06d0

// @f4 0x1405d0810
namespace f4m_1405d0810 {
struct PointerCollection
{
    uint8_t collectionState[0x78];
    const void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const void* key) const
    {
        const uint32_t entryCount = count;
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < entryCount; ++index)
        {
            if (found != uint32_t(-1))
            {
                break;
            }
            if (entries[index] == key)
            {
                found = index;
            }
        }
        return found;
    }
};

bool FUN_1405d0810(const PointerCollection* collection, const void* key)
{
    return collection->Find(key) != uint32_t(-1);
}
}   // namespace f4m_1405d0810

// @f4 0x1405d0880
namespace f4m_1405d0880 {
// Does nothing (an empty override or callback).
void FUN_1405d0880()
{
}
}   // namespace f4m_1405d0880

// @f4 0x1405d0890
namespace f4m_1405d0890 {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuOpenCloseEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuOpenCloseEvent*));
}
}   // namespace f4m_1405d0890

// @f4 0x1405d08c0
namespace f4m_1405d08c0 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_1405d08c0(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_1405d08c0

// @f4 0x1405d08f0
namespace f4m_1405d08f0 {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSRelationshipPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSRelationship*));
}
}   // namespace f4m_1405d08f0

// @f4 0x1405d0920
namespace f4m_1405d0920 {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESBoundObjectPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESBoundObject*));
}
}   // namespace f4m_1405d0920

// @f4 0x1405d0950
namespace f4m_1405d0950 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_1405d0950(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1405d0950

// @f4 0x1405d09d0
namespace f4m_1405d09d0 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1405d09d0(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1405d09d0

// @f4 0x1405d0a20
namespace f4m_1405d0a20 {
// Does nothing (an empty override or callback).
void FUN_1405d0a20()
{
}
}   // namespace f4m_1405d0a20

// @f4 0x1405d0a30
namespace f4m_1405d0a30 {
// Does nothing (an empty override or callback).
void FUN_1405d0a30()
{
}
}   // namespace f4m_1405d0a30

// @f4 0x1405d0a40
namespace f4m_1405d0a40 {
// Does nothing (an empty override or callback).
void FUN_1405d0a40()
{
}
}   // namespace f4m_1405d0a40

// @f4 0x1405d0a50
namespace f4m_1405d0a50 {
// Does nothing (an empty override or callback).
void FUN_1405d0a50()
{
}
}   // namespace f4m_1405d0a50

// @f4 0x1405d0a60
namespace f4m_1405d0a60 {
// Does nothing (an empty override or callback).
void FUN_1405d0a60()
{
}
}   // namespace f4m_1405d0a60

// @f4 0x1405d0a70
namespace f4m_1405d0a70 {
// Does nothing (an empty override or callback).
void FUN_1405d0a70()
{
}
}   // namespace f4m_1405d0a70

// @f4 0x1405d0a80
namespace f4m_1405d0a80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1405d0a80(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1405d0a80

// @f4 0x1405d0a90
namespace f4m_1405d0a90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1405d0a90(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1405d0a90

// @f4 0x1405d0aa0
namespace f4m_1405d0aa0 {
struct Ret {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_1405d0aa0() { return *(void**)((char*)FUN_14006b1f0() + 0x8); }
}   // namespace f4m_1405d0aa0

// @f4 0x1405d0b70
namespace f4m_1405d0b70 {
// A node of a sorted tree of 64-bit keys: up to six keys and seven children.
struct KeyTreeNode {
    uint64_t keys[6];
    KeyTreeNode* children[7];
    uint32_t keyCount;
};

struct KeyTree {
    void* unk00;
    void* unk08;
    KeyTreeNode* root;

    bool Contains(const uint64_t& key) const;
};

// src: reasoned name (a bisecting membership test that returns found/not found)
// Returns whether the tree holds the key, bisecting each node's sorted keys and descending into the child that
// would hold it.
bool KeyTree::Contains(const uint64_t& key) const
{
    if (root) {
        KeyTreeNode* node = root;
        bool found = false;
        do {
            uint32_t count = node->keyCount;
            uint32_t low = 0;
            uint32_t high = count;
            while (low < high) {
                uint32_t middle = (low + high) >> 1;
                if (key <= node->keys[middle]) {
                    high = middle;
                } else {
                    low = middle + 1;
                }
            }
            if (high < count && node->keys[high] == key) {
                found = true;
                break;
            }
            node = node->children[high];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1405d0b70

// @f4 0x1405d0fc0
namespace f4m_1405d0fc0 {
// FUN_1405d0fc0: the pointer at +0x238 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1405d0fc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    void*    value;  // 238
};

Inner_1405d0fc0* FUN_14006b1f0();

void* FUN_1405d0fc0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1405d0fc0
