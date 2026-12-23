// src/f4staging/f4blk_140560000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140562070
namespace f4m_140562070 {
uint32_t FUN_1401316e0(void* stream);
void FUN_1401317f0(void* stream, void* buf, uint32_t size);

struct Rec_140562070
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool Load(void* stream);

    char pad[8];
    uint16_t data;

    bool FUN_140562070(void* stream);
};

bool Rec_140562070::FUN_140562070(void* stream)
{
    bool result = true;
    if (FUN_1401316e0(stream) != 0x42465045)
        result = Load(stream);
    else
        FUN_1401317f0(stream, &data, 2);
    return result;
}
}   // namespace f4m_140562070

// @f4 0x1405620d0
namespace f4m_1405620d0 {
// src: RTTI .?AVBGSEntryPointFunctionData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionData {
public:
    virtual void FUN_140563910();  // vtable slot 2
    virtual void FUN_1405620d0();  // vtable slot 3
};

// Does nothing in this class.
void BGSEntryPointFunctionData::FUN_1405620d0()
{
}
}   // namespace f4m_1405620d0

// @f4 0x1405620e0
namespace f4m_1405620e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int FUN_1405620e0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1405620e0

// @f4 0x1405620f0
namespace f4m_1405620f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_1405620f0(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_1405620f0

// @f4 0x140562100
namespace f4m_140562100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140562100(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140562100

// @f4 0x140562110
namespace f4m_140562110 {
struct TESLevItem;
struct SpellItem;
struct ActorValueInfo;
void *AllocateDefaultAlignedBytes(size_t size);
struct BGSEntryPointFunctionData {
  void *owner;
  unsigned short entry;
  BGSEntryPointFunctionData(void *source, unsigned short index)
      : owner(source), entry(index) {}
  virtual ~BGSEntryPointFunctionData();
  static void *operator new(size_t bytes) {
    return AllocateDefaultAlignedBytes(bytes);
  }
};
struct BGSEntryPointFunctionDataOneValue : BGSEntryPointFunctionData {
  float value;
  virtual ~BGSEntryPointFunctionDataOneValue();
  BGSEntryPointFunctionDataOneValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), value(0) {}
};
struct BGSEntryPointFunctionDataTwoValue : BGSEntryPointFunctionData {
  float first, second;
  virtual ~BGSEntryPointFunctionDataTwoValue();
  BGSEntryPointFunctionDataTwoValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), first(0), second(0) {}
};
struct BGSEntryPointFunctionDataLeveledList : BGSEntryPointFunctionData {
  TESLevItem *list;
  virtual ~BGSEntryPointFunctionDataLeveledList();
  BGSEntryPointFunctionDataLeveledList(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), list(0) {}
};
struct BGSEntryPointFunctionDataActivateChoice : BGSEntryPointFunctionData {
  void *label;
  void *activation;
  unsigned short flags;
  virtual ~BGSEntryPointFunctionDataActivateChoice();
};
struct BGSEntryPointFunctionDataSpellItem : BGSEntryPointFunctionData {
  SpellItem *spell;
  virtual ~BGSEntryPointFunctionDataSpellItem();
  BGSEntryPointFunctionDataSpellItem(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), spell(0) {}
};
struct BGSEntryPointFunctionDataBooleanGraphVariable
    : BGSEntryPointFunctionData {
  const char *variable;
  unsigned value;
  virtual ~BGSEntryPointFunctionDataBooleanGraphVariable();
  BGSEntryPointFunctionDataBooleanGraphVariable(void *owner,
                                                unsigned short index)
      : BGSEntryPointFunctionData(owner, index), variable(0), value(0) {}
};
struct BGSEntryPointFunctionDataText : BGSEntryPointFunctionData {
  const char *text;
  virtual ~BGSEntryPointFunctionDataText();
};
struct BGSEntryPointFunctionDataAVAndValue : BGSEntryPointFunctionData {
  ActorValueInfo *actorValue;
  float value;
  virtual ~BGSEntryPointFunctionDataAVAndValue();
  BGSEntryPointFunctionDataAVAndValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), actorValue(0), value(0) {}
};
extern BGSEntryPointFunctionDataActivateChoice *
FUN_1405631a0(BGSEntryPointFunctionDataActivateChoice *, void *,
              unsigned short);
extern BGSEntryPointFunctionDataText *
FUN_140563270(BGSEntryPointFunctionDataText *, void *, unsigned short);

BGSEntryPointFunctionData *FUN_140562110(int type, void *owner,
                                         unsigned short index) {
  switch (type) {
  case 1:
    return new BGSEntryPointFunctionDataOneValue(owner, index);
  case 2:
    return new BGSEntryPointFunctionDataTwoValue(owner, index);
  case 3:
    return new BGSEntryPointFunctionDataLeveledList(owner, index);
  case 4: {
    BGSEntryPointFunctionDataActivateChoice *data =
        static_cast<BGSEntryPointFunctionDataActivateChoice *>(
            AllocateDefaultAlignedBytes(
                sizeof(BGSEntryPointFunctionDataActivateChoice)));
    return data ? FUN_1405631a0(data, owner, index) : 0;
  }
  case 5:
    return new BGSEntryPointFunctionDataSpellItem(owner, index);
  case 6:
    return new BGSEntryPointFunctionDataBooleanGraphVariable(owner, index);
  case 7: {
    BGSEntryPointFunctionDataText *data =
        static_cast<BGSEntryPointFunctionDataText *>(
            AllocateDefaultAlignedBytes(sizeof(BGSEntryPointFunctionDataText)));
    return data ? FUN_140563270(data, owner, index) : 0;
  }
  case 8:
    return new BGSEntryPointFunctionDataAVAndValue(owner, index);
  }
  return 0;
}
}   // namespace f4m_140562110

// @f4 0x140562380
namespace f4m_140562380 {
struct Source_140562380
{
    char unk000[0x2B8];
    uint32_t mode;
};

struct Target_140562380
{
    char unk00[0x18];
    uint32_t value;
};

bool FUN_1401317f0(Source_140562380* source, void* destination, uint32_t size);

bool FUN_140562380(Target_140562380* target, Source_140562380* source)
{
    bool matched = source->mode == 4;
    if (matched)
        FUN_1401317f0(source, &target->value, 4);
    return matched;
}
}   // namespace f4m_140562380

// @f4 0x1405623c0
namespace f4m_1405623c0 {
class BGSPerk;

class ActorValueInfo {
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

class ActorValue {
public:
    static const ActorValueInfo* RemapActorValueIndex(int index);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BGSEntryPointFunctionData {
public:
    BGSEntryPointFunctionData() : pParent(nullptr), ID(0) {}
    BGSEntryPointFunctionData(BGSPerk* parent, unsigned short id) : pParent(parent), ID(id) {}
    virtual ~BGSEntryPointFunctionData() {}
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual BGSEntryPointFunctionData* CheckConvert(unsigned char aucFunction) const;

    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    BGSPerk* pParent;
    unsigned short ID;
};

class BGSEntryPointFunctionDataAVAndValue : public BGSEntryPointFunctionData {
public:
    BGSEntryPointFunctionDataAVAndValue(const BGSEntryPointFunctionData& other)
        : BGSEntryPointFunctionData(other.pParent, other.ID), pActorValue(nullptr), fValue(0.0f) {}

    const ActorValueInfo* pActorValue;
    float fValue;
};

class BGSEntryPointFunctionDataTwoValue : public BGSEntryPointFunctionData {
public:
    virtual BGSEntryPointFunctionData* CheckConvert(unsigned char aucFunction) const;

    float fValue1;
    float fValue2;
};

// src: PC_PDB_2019 0x1405623c0
BGSEntryPointFunctionData* BGSEntryPointFunctionDataTwoValue::CheckConvert(unsigned char aucFunction) const {
    BGSEntryPointFunctionDataAVAndValue* converted = nullptr;
    if (aucFunction == 5 || aucFunction == 12 || aucFunction == 13 || aucFunction == 14) {
        converted = new BGSEntryPointFunctionDataAVAndValue(*this);
        converted->fValue = fValue2;
        const ActorValueInfo* av = ActorValue::RemapActorValueIndex(static_cast<int>(fValue1));
        uint32_t formID = av ? av->formID : 0;
        converted->pActorValue = reinterpret_cast<const ActorValueInfo*>(static_cast<uintptr_t>(formID));
    }
    return converted;
}
}   // namespace f4m_1405623c0

// @f4 0x140562490
namespace f4m_140562490 {
extern "C" bool FUN_1401317f0(void* source, void* destination, uint32_t size);

struct ConvertibleNode_140562490 {
    uint8_t unk00[0x2b8];
    uint32_t kind;
};

struct NodeOutput_140562490 {
    uint8_t unk00[0x18];
    float x;
    float y;
};

struct PointPair_140562490 {
    float x;
    float y;
};

bool FUN_140562490(NodeOutput_140562490* output, ConvertibleNode_140562490* node)
{
    bool matches = node->kind == 8;
    if (matches) {
        PointPair_140562490 point;
        FUN_1401317f0(node, &point, 8);
        output->x = point.x;
        output->y = point.y;
    }
    return matches;
}
}   // namespace f4m_140562490

// @f4 0x1405624f0
namespace f4m_1405624f0 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cfbd0[];
extern unsigned char DAT_1436cb140[];

void FUN_1405624f0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = FUN_140152c90(value521);
            const uint64_t callResult881 = FUN_142936c62(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfbd0), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult881;
        }
    }
}
}   // namespace f4m_1405624f0

// @f4 0x140562560
namespace f4m_140562560 {
extern "C" void FUN_1401317f0(void* self, void* out, uint32_t count);

struct Cls_140562560 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    float unk20;
};

extern "C" bool FUN_140562560(Cls_140562560* self, void* other)
{
    bool bl = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(other) + 0x2b8) == 8;
    if (bl) {
        struct { uint32_t a; float b; } out;
        FUN_1401317f0(other, &out, 8);
        self->unk18 = static_cast<uint64_t>(out.a);
        self->unk20 = out.b;
    }
    return bl;
}
}   // namespace f4m_140562560

// @f4 0x1405625c0
namespace f4m_1405625c0 {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef_1405625c0
{
    void* item;
    unsigned int id;
};

struct Holder_1405625c0
{
    char unk00[0x18];
    CompiledRef_1405625c0 ref;
};

// The game's own type descriptors: TESForm (the source type) and TESLevItem (the target).
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436d64d0[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* FUN_140152c90(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void FUN_1405625c0(Holder_1405625c0* a_self, TESForm* a_form)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = a_form->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = (void*)FUN_142936c62(FUN_140152c90(id), 0,
                                               (const void*)DAT_1436cb140,
                                               (const void*)DAT_1436d64d0, 0);
        if (a_self->ref.item == nullptr) {
            a_form->vt1c8();
        }
    }
}
}   // namespace f4m_1405625c0

// @f4 0x140562650
namespace f4m_140562650 {
struct Object {
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint8_t unknown020[0x298];
    uint32_t unknown2b8;
};

void FUN_1401317f0(Object* object, uint32_t* value, uint32_t count);

uint8_t FUN_140562650(Object* object, Object* source)
{
    bool equal = (source->unknown2b8 == 4);
    uint8_t result = equal;
    if (equal)
    {
        uint32_t value = 0;
        FUN_1401317f0(source, &value, 4);
        object->unknown018 = value;
    }
    return result;
}
}   // namespace f4m_140562650

// @f4 0x1405626b0
namespace f4m_1405626b0 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cec50[];
extern unsigned char DAT_1436cb140[];

void FUN_1405626b0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = FUN_140152c90(value521);
            const uint64_t callResult881 = FUN_142936c62(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cec50), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult881;
        }
    }
}
}   // namespace f4m_1405626b0

// @f4 0x140562720
namespace f4m_140562720 {
struct Object {
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint8_t unknown020[0x298];
    uint32_t unknown2b8;
};

void FUN_1401317f0(Object* object, uint32_t* value, uint32_t count);

uint8_t FUN_140562720(Object* object, Object* source)
{
    bool equal = (source->unknown2b8 == 4);
    uint8_t result = equal;
    if (equal)
    {
        uint32_t value = 0;
        FUN_1401317f0(source, &value, 4);
        object->unknown018 = value;
    }
    return result;
}
}   // namespace f4m_140562720

// @f4 0x140562780
namespace f4m_140562780 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_140562780
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct NiPointer_140562780
{
    NiPointer_140562780() : object(NULL) {}

    // Drops the reference (written out by hand at the end of the scope).
    void Release()
    {
        NiRefObject_140562780* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->DeleteThis(1);
        }
    }

    NiRefObject_140562780* object;
};

struct Actor_140562780;

// The arguments handed to the handler.
struct Arguments_140562780
{
    Actor_140562780* actor; // 0x00
    uint32_t         value; // 0x08
};

void FUN_140563000(NiRefObject_140562780* object, const Arguments_140562780* arguments) throw();

struct Lookup_140562780
{
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03();
    virtual bool Find(NiPointer_140562780* result) throw(); // slot 4
};

struct Actor_140562780
{
    uint8_t          unk00[0x1A];
    uint8_t          formType; // 0x1A
    uint8_t          unk1B[0x2D];
    Lookup_140562780 lookup;   // 0x48
};

struct Data_140562780
{
    uint8_t unk00[0x10];
    uint8_t value; // 0x10
};

struct Handler_140562780
{
    void FUN_140562780(Actor_140562780* reference, const Data_140562780* data);
};

// For an actor with data: finds its object and hands it the actor and the value.
void Handler_140562780::FUN_140562780(Actor_140562780* reference, const Data_140562780* data)
{
    if (reference)
    {
        Actor_140562780* actor = reference->formType == 0x41 ? reference : NULL;
        if (actor && data)
        {
            Arguments_140562780 arguments;
            arguments.actor = actor;
            arguments.value = data->value;
            NiPointer_140562780 found;
            if (actor->lookup.Find(&found))
            {
                FUN_140563000(found.object, &arguments);
            }
            found.Release();
        }
    }
}
}   // namespace f4m_140562780

// @f4 0x1405628a0
namespace f4m_1405628a0 {
// The thread-local form type.  src: reasoned name (TLS offset 0x9c0)
extern "C" __declspec(thread) int DAT_146a8c9c0;

// The entry-point text builder.  src: traced callee
extern "C" void FUN_1401b30b0(void* p, void* a2);

// The entry-point function data.  src: RTTI (BGSEntryPointFunctionDataText)
struct EntryPointData {
    uint8_t m_pad000[0x18];
};

// Builds the text with the thread-local form type overridden.  src: reasoned name
bool FUN_1405628a0(EntryPointData* self, void* a2)
{
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    FUN_1401b30b0((char*)self + 0x18, a2);
    DAT_146a8c9c0 = saved;
    return true;
}
}   // namespace f4m_1405628a0

// @f4 0x1405628f0
namespace f4m_1405628f0 {
// src: RTTI (BGSEntryPointFunctionDataActivateChoice, virtual slot 2) and the shared symbol map.
class TESFile;
class TESForm;
class SpellItem;

class TESForm {
public:
    virtual void unkVirtual();
    TESFile* GetFile(int fileIndex);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
};

class SpellItem : public TESForm {
public:
    virtual void unkVirtual();
};

TESForm* FUN_140152c90(int formID);

class BGSEntryPointFunctionDataActivateChoice {
public:
    void ResolveSpellItem(TESForm* owner);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    union {
        unsigned int formID;
        SpellItem* spellItem;
    } form;
};

void BGSEntryPointFunctionDataActivateChoice::ResolveSpellItem(TESForm* owner)
{
    unsigned int formID = this->form.formID;
    if (formID == 0 || owner == NULL)
        return;
    TESFile* file = owner->GetFile(-1);
    TESForm::AddCompileIndex(formID, file);
    TESForm* resolved = FUN_140152c90(formID);
    this->form.spellItem = dynamic_cast<SpellItem*>(resolved);
}
}   // namespace f4m_1405628f0

// @f4 0x140562990
namespace f4m_140562990 {
class BSFile;
class BGSPerk;
class SpellItem;
class TESObjectCELL;
class TESBitArrayFile;

// src: PC_PDB_2019 (CHUNK_ID: subrecord codes as the four bytes read from the file)
enum CHUNK_ID
{
    CHUNK_EPF2 = '2FPE',
    CHUNK_EPF3 = '3FPE',
    CHUNK_EPFD = 'DFPE'
};

// src: PC_PDB_2019 (FORM: the header of the record being read)
struct FORM
{
    unsigned int form;            // 00
    unsigned int length;          // 04
    unsigned int flags;           // 08
    unsigned int formID;          // 0c
    unsigned int versionControl;  // 10
    unsigned short formVersion;   // 14
    unsigned short vcVersion;     // 16
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, TESFile*>, the scatter table's fields)
struct TESFileMap
{
    unsigned int uiPad00;      // 00
    unsigned int uiPad04;      // 04
    unsigned int uiSize;       // 08
    unsigned int uiFree;       // 0c
    unsigned int uiFreeOffset; // 10
    unsigned int uiPad14;      // 14
    void* pEOL;                // 18
    void* pAllocator;          // 20
    void* pEntries;            // 28
};

// src: PC_PDB_2019 (TESFile, the members up to the current chunk)
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);

    int m_lastError;                          // 000
    TESFile* pThreadSafeParent;               // 008
    TESFileMap ThreadSafeFileMap;             // 010
    void* spPageCache;                        // 040
    BSFile* m_pLockedFile;                    // 048
    BSFile* m_pFile;                          // 050
    TESBitArrayFile* pFormUserDataBitArray;   // 058
    TESBitArrayFile* pFormVersionBitArray;    // 060
    TESBitArrayFile* pFormIDBitArray;         // 068
    char m_Filename[260];                     // 070
    char m_Path[260];                         // 174
    char* m_pBuffer;                          // 278
    unsigned int m_uiBufferAllocSize;         // 280
    unsigned int m_firstCellOffset;           // 284
    unsigned int m_currCellOffset;            // 288
    TESObjectCELL* m_pCurrCell;               // 290
    unsigned int m_currRefOffset;             // 298
    FORM m_currentform;                       // 29c
    CHUNK_ID m_currentchunkID;                // 2b4
    unsigned int m_actualChunkSize;           // 2b8
};

// src: PC_PDB_2019 (BGSLocalizedString)
class BGSLocalizedString
{
public:
    void LoadChunk(TESFile& arFile);

    void* pData;
};

// src: PC_PDB_2019 (BGSEntryPointFunctionData; the ID is the one CreateFunctionDataOfType takes, name reasoned)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();

    BGSPerk* pPerk;          // 08
    unsigned short usID;     // 10
};

// src: PC_PDB_2019 (BGSEntryPointFunctionDataActivateChoice)
class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData
{
public:
    virtual bool LoadImpl(TESFile* apFile);

    BGSLocalizedString ActivateChoiceLabel;   // 18
    SpellItem* pSpell;                        // 20 (the form ID until the form is resolved)
    unsigned short usFlags;                   // 28
};

// src: PC_PDB_2019 0x140562990 (Shared/TESForms/Character/BGSEntryPointFunction.cpp)
// Reads the label (EPF2), flags (EPF3, whose layout changed with the form version) and spell (EPFD) subrecords.
bool BGSEntryPointFunctionDataActivateChoice::LoadImpl(TESFile* apFile)
{
    bool bResult = true;
    switch (apFile->GetTESChunk())
    {
    case CHUNK_EPF2:
        ActivateChoiceLabel.LoadChunk(*apFile);
        break;

    case CHUNK_EPF3:
        if (apFile->m_currentform.formVersion < 35)
        {
            apFile->GetChunkData(&usFlags, sizeof(usFlags));
            usID = 0xffff;
        }
        else if (apFile->m_currentform.formVersion < 127)
        {
            bResult = apFile->m_actualChunkSize == 4;
            if (bResult)
            {
                struct
                {
                    unsigned short usFlags;
                    unsigned short usID;
                } saveData;
                apFile->GetChunkData(&saveData, apFile->m_actualChunkSize);
                usFlags = saveData.usFlags;
                usID = saveData.usID;
            }
        }
        else
        {
            bResult = apFile->m_actualChunkSize == 2;
            if (bResult)
                apFile->GetChunkData(&usFlags, sizeof(usFlags));
        }
        break;

    case CHUNK_EPFD:
        bResult = apFile->m_actualChunkSize == 4;
        if (bResult)
        {
            unsigned int spellID = 0;
            apFile->GetChunkData(&spellID, sizeof(spellID));
            pSpell = (SpellItem*)(unsigned __int64)spellID;
        }
        break;
    }
    return bResult;
}
}   // namespace f4m_140562990

// @f4 0x140562b00
namespace f4m_140562b00 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140562b00(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140562b00

// @f4 0x140562b30
namespace f4m_140562b30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140562b30(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140562b30

// @f4 0x140562b90
namespace f4m_140562b90 {
struct RefBase {
    virtual void Slot0() throw();
    virtual void ReleaseThis() throw();

    long refCount;
};

struct TargetObj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    RefBase refBase;
};

struct SmartPtr {
    TargetObj* ptr;

    SmartPtr(TargetObj* p) throw() : ptr(p) {
        if (p) {
            _InterlockedIncrement(&p->refBase.refCount);
        }
    }

    ~SmartPtr() throw() {
        if (ptr) {
            RefBase* base = &ptr->refBase;
            if (((_InterlockedExchangeAdd(&base->refCount, -1) - 1) & 0x3ff) == 0) {
                base->ReleaseThis();
            }
        }
    }
};

struct Owner {
    uint64_t a;
    uint64_t b;
    uint32_t c;
    uint32_t id;
};

class Holder {
public:
    void Run(TargetObj* a, TargetObj* b);

    uint64_t a;
    Owner* owner;
    uint16_t index;
};

extern "C" void FUN_140436d00(uint32_t id, uint16_t index, const SmartPtr& a, const SmartPtr& b);

void Holder::Run(TargetObj* a, TargetObj* b)
{
    uint16_t idx = index;
    Owner* o = owner;
    if (idx != 0xffff && o) {
        FUN_140436d00(o->id, idx, a, b);
    }
}
}   // namespace f4m_140562b90

// @f4 0x140562c60
namespace f4m_140562c60 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140562c60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140562c60

// @f4 0x140562ce0
namespace f4m_140562ce0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140562ce0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140562ce0

// @f4 0x140562d60
namespace f4m_140562d60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140562d60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140562d60

// @f4 0x140562df0
namespace f4m_140562df0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140562df0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140562df0

// @f4 0x140562e10
namespace f4m_140562e10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140562e10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140562e10

// @f4 0x140562e40
namespace f4m_140562e40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140562e40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140562e40

// @f4 0x140562e90
namespace f4m_140562e90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140562e90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140562e90

// @f4 0x140562f10
namespace f4m_140562f10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140562f10(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140562f10

// @f4 0x140562f60
namespace f4m_140562f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140562f60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140562f60
