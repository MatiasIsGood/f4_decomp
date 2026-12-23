// src/f4staging/f4blk_140150000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140154000
namespace f4m_140154000 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140154000(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x80000000u;
    else
        form->formFlags &= ~0x80000000u;
}
}   // namespace f4m_140154000

// @f4 0x140154020
namespace f4m_140154020 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask40(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x40;
    } else {
        fields[4] &= ~0x40;
    }
}
}   // namespace f4m_140154020

// @f4 0x140154040
namespace f4m_140154040 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140154040(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x20000000u;
    else
        form->formFlags &= ~0x20000000u;
}
}   // namespace f4m_140154040

// @f4 0x140154060
namespace f4m_140154060 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140154060(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x400u;
    else
        form->formFlags &= ~0x400u;
}
}   // namespace f4m_140154060

// @f4 0x140154080
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace f4m_140154080 {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
};
#endif

void FUN_140154080(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 11;
    if (form->hasFlag(mask) != enabled) {
        if (enabled) {
            form->formFlags |= mask;
        } else {
            form->formFlags &= ~mask;
        }
        form->AddChange(1);
    }
}
}   // namespace f4m_140154080
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x1401540d0
namespace f4m_1401540d0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_1401540d0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000u;
    else
        form->formFlags &= ~0x2000u;
}
}   // namespace f4m_1401540d0

// @f4 0x1401540f0
namespace f4m_1401540f0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_1401540f0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000u;
    else
        form->formFlags &= ~0x2000u;
}
}   // namespace f4m_1401540f0

// @f4 0x140154110
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace f4m_140154110 {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
};
#endif

void FUN_140154110(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 23;
    if (form->hasFlag(mask) != enabled) {
        if (enabled) {
            form->formFlags |= mask;
        } else {
            form->formFlags &= ~mask;
        }
        form->AddChange(1);
    }
}
}   // namespace f4m_140154110
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x140154160
namespace f4m_140154160 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140154160(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x1000000u;
    else
        form->formFlags &= ~0x1000000u;
}
}   // namespace f4m_140154160

// @f4 0x140154180
namespace f4m_140154180 {
class FlagOwner
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Refresh(int32_t mode);

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unkBits00 : 26;
    uint32_t unkBit26 : 1;
    uint32_t unkBits27 : 5;
};

// Sets or clears flag bit 26 and refreshes the object when the value changes.
void FUN_140154180(FlagOwner* owner, bool state)
{
    bool current = owner->unkBit26;
    if (current != state)
    {
        if (state)
            owner->unkBit26 = 1;
        else
            owner->unkBit26 = 0;
        owner->Refresh(1);
    }
}
}   // namespace f4m_140154180

// @f4 0x1401541d0
namespace f4m_1401541d0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_1401541d0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000u;
    else
        form->formFlags &= ~0x2000u;
}
}   // namespace f4m_1401541d0

// @f4 0x1401541f0
namespace f4m_1401541f0 {
// Answers whether the value lies in the accepted window: one through 2047 inclusive.
// Zero is not accepted, and neither is anything above the last accepted value, so the
// window is written with both of its real bounds rather than as a pair of exclusions.
bool FUN_1401541f0(unsigned int value)
{
    if (value >= 1 && value <= 2047)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1401541f0

// @f4 0x140154210
namespace f4m_140154210 {
// Reasoned: whether the id at 0x14 is in 1..2047.
struct FUN_140154210_Object
{
    bool FUN_140154210() const;

    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

bool FUN_140154210_Object::FUN_140154210() const
{
    return id - 1 <= 0x7FE ? true : false;
}
}   // namespace f4m_140154210

// @f4 0x1401544d0
namespace f4m_1401544d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual unsigned __int64 V70();
};

void FUN_1400552f0(unsigned __int64, unsigned __int64);

void FUN_1401544d0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = apThis->V70();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_1400552f0(v0, auiArg1);
	return;
	}
}
}   // namespace f4m_1401544d0

// @f4 0x140154520
namespace f4m_140154520 {
// src: reasoned name

void* FUN_140131cd0(void*, void*);

void* FUN_140154520(char* rcx, char* rdx)
{
    return FUN_140131cd0(rdx, rcx);
}
}   // namespace f4m_140154520

// @f4 0x140154540
namespace f4m_140154540 {
// Does nothing (an empty override or callback).
void FUN_140154540()
{
}
}   // namespace f4m_140154540

// @f4 0x140154610
namespace f4m_140154610 {
void FUN_140147480(uint64_t);
void FUN_1401474c0(uint64_t, uint64_t);
void FUN_140147b40(uint64_t, uint64_t);
void FUN_1401474b0(uint64_t);

void FUN_140154610(uint64_t argument1,uint64_t argument2)

{
  uint8_t value1 [368];
  uint8_t value2 [368];
  
  FUN_140147480((uint64_t)(value2));
  FUN_140147480((uint64_t)(value1));
  FUN_1401474c0((uint64_t)(value2),(uint64_t)(argument1));
  FUN_1401474c0((uint64_t)(value1),(uint64_t)(argument2));
  FUN_140147b40((uint64_t)(value2),(uint64_t)(value1));
  FUN_1401474b0((uint64_t)(value1));
  FUN_1401474b0((uint64_t)(value2));
  return;
}
}   // namespace f4m_140154610

// @f4 0x1401546a0
namespace f4m_1401546a0 {
extern "C" void FUN_140147480(void* self);
extern "C" void FUN_1401474c0(void* self, void* arg);
extern "C" void FUN_140147bd0(void* self, void* arg);
extern "C" void FUN_1401474b0(void* self);

extern "C" void FUN_1401546a0(void* arg)
{
    uint8_t buffer[0x170];
    FUN_140147480(buffer);
    FUN_1401474c0(buffer, arg);
    FUN_140147bd0(buffer, arg);
    FUN_1401474b0(buffer);
}
}   // namespace f4m_1401546a0

// @f4 0x1401546f0
namespace f4m_1401546f0 {
struct EffectShaderFilter {
    unsigned int category;
    unsigned int reserved;
    unsigned int identifier;
    unsigned int options;
};

struct ShaderLookupEntry {
    unsigned int identifier;
    char reserved[20];
};

struct TESEffectShader {
    char base[0x1A];
    unsigned char lookupIndex;
};

extern unsigned int DAT_1436d6810;
extern ShaderLookupEntry DAT_1436d67e0[];

bool FUN_1401546f0(const TESEffectShader* shader, const EffectShaderFilter* filter) {
    bool result = false;
    if (filter && filter->category == DAT_1436d6810 && filter->options == 0) {
        if (filter->identifier == DAT_1436d67e0[shader->lookupIndex].identifier) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1401546f0

// @f4 0x140154740
namespace f4m_140154740 {
// Fills a record header for the form when there is a header and no parent group: the form record's code, the form type's code as the flags, everything else zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

struct FORM_GROUP;

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140154740(FORM* header, FORM_GROUP* group);   // TESForm's CreateGroupData

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A
};

void TESForm::FUN_140154740(FORM* header, FORM_GROUP* group)
{
    if (header && !group)
    {
        header->form = DAT_1436d67e0[2].recordCode;
        header->formID = 0;
        header->flags = DAT_1436d67e0[formType].recordCode;
        header->length = 0;
        header->versionControl = 0;
        header->formVersion = 0;
        header->vcVersion = 0;
    }
}
}   // namespace f4m_140154740

// @f4 0x140154780
namespace f4m_140154780 {
// Always false (a trivial override).
bool FUN_140154780()
{
    return false;
}
}   // namespace f4m_140154780

// @f4 0x140154790
namespace f4m_140154790 {
// Always false (a trivial override).
bool FUN_140154790()
{
    return false;
}
}   // namespace f4m_140154790

// @f4 0x1401547a0
namespace f4m_1401547a0 {
// Sets or clears bits in a word of the object it is given, then hands the object to one of the
// slots of that object's own table and answers with what the slot answers.  The third argument
// picks which of the two happens: when it is set, the bits named by the second argument are turned
// on in the word; when it is clear, exactly those bits are turned off and every other bit of the
// word is left as it was.  The hand-off is the last thing done and is left to answer for this
// function: it goes to the slot by jump, with the object and the flag 1.
// src: no name is recoverable for this function.  Nothing in the executable points at it as data -
// its cross-references are all code, so it sits in no table of pointers and is not itself a table
// body - and it reads no string; the table it jumps through belongs to its argument, not to it.
// The two operations and the flag they are chosen by are what it is called here for.

// The object, as far as this function sees it: the table it dispatches through, and the word at
// +0x18 whose bits are written here.
struct BitsOwner_1401547a0
{
    void**        table;   // 0x00 its own table; the slot at +0x68 is what this hands the object to
    unsigned char gap_08[0x10];
    uint16_t      bits;    // 0x18
};

// What that slot is called with: the object, and a flag this function passes as 1.  Whatever it
// answers becomes this function's answer unchanged.
typedef bool (*Handoff_1401547a0)(BitsOwner_1401547a0* self, uint32_t flag);

bool FUN_1401547a0(BitsOwner_1401547a0* self, uint16_t mask, bool setNotClear)
{
    if (setNotClear)
    {
        self->bits |= mask;
    }
    else
    {
        self->bits &= (uint16_t)~mask;
    }

    return ((Handoff_1401547a0)self->table[0x68 / sizeof(void*)])(self, 1);
}
}   // namespace f4m_1401547a0

// @f4 0x1401547d0
namespace f4m_1401547d0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt14ByFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[5]) & 0xffffff;
}
}   // namespace f4m_1401547d0

// @f4 0x1401547e0
namespace f4m_1401547e0 {
// Reasoned: whether the form id at 0x14 matches in its low 24 bits (the same object in any file).
struct FUN_1401547e0_Form
{
    bool FUN_1401547e0(uint32_t formID) const;

    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

bool FUN_1401547e0_Form::FUN_1401547e0(uint32_t id) const
{
    return ((formID ^ id) & 0xFFFFFF) == 0;
}
}   // namespace f4m_1401547e0

// @f4 0x1401549f0
namespace f4m_1401549f0 {
class TESFile;

TESFile* FUN_14012f980(TESFile* file, uint32_t index);
void FUN_140131fa0(TESFile* file, uint32_t& id);

// A form.  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    static void AddCompileIndex(uint32_t& id, TESFile* file);
};

// Turns a file-relative form id into a load-order one (hard-coded ids 1-0x7ff stay as they are).  src: modding community (CommonLibF4 + Address Library)
void TESForm::AddCompileIndex(uint32_t& id, TESFile* file)
{
    if (id - 1 > 0x7FE && file) {
        TESFile* master = FUN_14012f980(file, (id >> 24) + 1);
        if (!master) {
            master = file;
        }
        FUN_140131fa0(master, id);
    }
}
}   // namespace f4m_1401549f0

// @f4 0x140154a50
namespace f4m_140154a50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
};
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(void* manager, uint32_t* state) throw();
void FUN_140157570(void* object) throw();
void FUN_1401577a0(void* object) throw();

struct ScopedMemoryContext_140154a50
{
    explicit ScopedMemoryContext_140154a50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140154a50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Block_140154a50
{
    char pad[8];
    char body[8];
};

extern Block_140154a50* DAT_1458d36c8;
extern void* DAT_1458d36d0;

void FUN_140154a50()
{
    ScopedMemoryContext_140154a50 scope(0x62);
    Block_140154a50* a = DAT_1458d36c8;
    if (a)
    {
        FUN_140157570(a->body);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a, false);
        DAT_1458d36c8 = 0;
    }
    void* b = DAT_1458d36d0;
    if (b)
    {
        FUN_1401577a0(b);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(b, false);
        DAT_1458d36d0 = 0;
    }
}
}   // namespace f4m_140154a50

// @f4 0x140154b40
namespace f4m_140154b40 {
// src: RTTI
struct TESForm {
    void* unk00;
    void* unk08;
    void* unk10;
    uint16_t unk18;
    uint8_t formType;
};

typedef void* (*FormComponentFactory)(TESForm* form, uint32_t signature, void* request);

extern FormComponentFactory DAT_1458d36f0[];

static inline FormComponentFactory& GetFactory(uint32_t type)
{
    return DAT_1458d36f0[type];
}

void* FUN_140154b40(TESForm* form, uint32_t signature, void* request)
{
    if (GetFactory(form->formType))
        return GetFactory(form->formType)(form, signature, request);
    return 0;
}
}   // namespace f4m_140154b40

// @f4 0x140154b60
namespace f4m_140154b60 {
// addr: 0x140154b60
// src: reasoned name

struct D140154b60 {
    char pad[0x1a];
    uint8_t index;
};

typedef int (*Fn140154b60)(void*, int, int);
extern Fn140154b60 DAT_1458d36f0[];

int FUN_140154b60(D140154b60* self, int a, int b)
{
    auto callAt = [](uint8_t i, D140154b60* s, int x, int y) { return DAT_1458d36f0[i](s, x, y); };
    if (DAT_1458d36f0[self->index])
        return callAt(self->index, self, a, b);
    return 0;
}
}   // namespace f4m_140154b60

// @f4 0x140154b80
namespace f4m_140154b80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
struct MemoryManager {
  void *FUN_141b0efd0(size_t, unsigned, bool);
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
  }
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScatterEntry {
  unsigned __int64 key, value;
  ScatterEntry *next;
};
struct ScatterTable {
  char policies[12];
  unsigned capacity, free, good;
  const void *sentinel;
  void *allocator;
  ScatterEntry *entries;
  static unsigned bucketCount(unsigned requested) {
    unsigned n = 1, shifts = 31;
    while (n < requested && shifts--)
      n *= 2;
    return n;
  }
  void setCapacity(unsigned n, const void *end) {
    capacity = n;
    free = n;
    good = n;
    sentinel = end;
  }
  void clearLinks() {
    if (entries) {
      unsigned count = capacity;
      ScatterEntry *entry = entries;
      while (count--)
        (entry++)->next = 0;
    }
  }
};
extern ScatterTable *DAT_1458d36c8;
extern ScatterTable *DAT_1458d36d0;
extern const unsigned DAT_1436d776c, DAT_1436d7768;
struct MemoryContext {
  unsigned prev;
  explicit MemoryContext(unsigned n) : prev(DAT_146a8c9c0) {
    DAT_146a8c9c0 = n;
  }
  void restore() const { DAT_146a8c9c0 = prev; }
};
void FUN_140154b80() {
  MemoryContext context(98);
  if (!DAT_1458d36c8) {
    void *block = MemoryManager::GetSingleton()->FUN_141b0efd0(
        sizeof(ScatterTable), 0, false);
    if (block) {
      ScatterTable *table = new (block) ScatterTable;
      unsigned n = ScatterTable::bucketCount(262144);
      table->setCapacity(n, &DAT_1436d776c);
      table->entries = static_cast<ScatterEntry *>(
          MemoryManager::GetSingleton()->FUN_141b0efd0(n * sizeof(ScatterEntry),
                                                       0, false));
      table->clearLinks();
      DAT_1458d36c8 = table;
    } else
      DAT_1458d36c8 = 0;
  }
  if (!DAT_1458d36d0) {
    void *block = MemoryManager::GetSingleton()->FUN_141b0efd0(
        sizeof(ScatterTable), 0, false);
    if (block) {
      ScatterTable *table = new (block) ScatterTable;
      unsigned n = ScatterTable::bucketCount(4001);
      table->setCapacity(n, &DAT_1436d7768);
      table->entries = static_cast<ScatterEntry *>(
          MemoryManager::GetSingleton()->FUN_141b0efd0(n * sizeof(ScatterEntry),
                                                       0, false));
      table->clearLinks();
      DAT_1458d36d0 = table;
    } else
      DAT_1458d36d0 = 0;
  }
  context.restore();
}
}   // namespace f4m_140154b80

// @f4 0x140154db0
namespace f4m_140154db0 {
class MemoryManager;
class TESForm;
class MemoryManager {
    friend class TESForm;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    void FreeFormBuffer();
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d36d8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: PC_PDB_2019 0x140154db0
void TESForm::FreeFormBuffer()
{
    uint8_t *self = (uint8_t *)this;
    struct { uint32_t v; } w_v1;
    uint8_t *v2;
    bool v4;

    v2 = DAT_1458d36d8;
    v4 = DAT_1438cce00 != 2;
    w_v1.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    if (v4) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
    DAT_146a8c9c0 = w_v1.v;
    DAT_1458d36d8 = (uint8_t *)0x0;
    return;
}
}   // namespace f4m_140154db0

// @f4 0x140154e40
namespace f4m_140154e40 {
extern "C" void* FUN_140138af0(void* obj);

struct Cls_140154e40;

struct Vtbl_140154e40 {
    uint8_t unk00[0x240];
    uint32_t (__fastcall* GetSomething)(Cls_140154e40* self);
};

struct Cls_140154e40 {
    Vtbl_140154e40* vtable;
};

extern "C" uint32_t FUN_140154e40(Cls_140154e40* self)
{
    void* sub = FUN_140138af0(self);
    if (sub != nullptr) {
        return *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(sub) + 8);
    }
    uint32_t result = self->vtable->GetSomething(self);
    if (result == 0xFFFFFFFFU) {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140154e40

// @f4 0x140154e80
namespace f4m_140154e80 {
int FUN_140154e80()
{
    return -1;
}
}   // namespace f4m_140154e80

// @f4 0x140154e90
namespace f4m_140154e90 {
float FUN_140154e90()
{
    return 0.0f;
}
}   // namespace f4m_140154e90

// @f4 0x140154ea0
namespace f4m_140154ea0 {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" TargetStruct* FUN_140154ea0(TargetStruct* self)
{
    if (self != nullptr)
    {
        if (self->unk1a == 0x41)
        {
            return self;
        }
    }
    return nullptr;
}
}   // namespace f4m_140154ea0

// @f4 0x140154ec0
namespace f4m_140154ec0 {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" TargetStruct* FUN_140154ec0(TargetStruct* self)
{
    if (self != nullptr)
    {
        if (self->unk1a == 0x41)
        {
            return self;
        }
    }
    return nullptr;
}
}   // namespace f4m_140154ec0

// @f4 0x140154ee0
namespace f4m_140154ee0 {
struct Form140154ee0 {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

// True for forms of type 0x19 or 0x1A.
bool FUN_140154ee0(Form140154ee0* form)
{
    bool result = false;
    if (form) {
        int type = form->formType;
        if (type >= 0x19 && type <= 0x1A)
            result = true;
    }
    return result;
}
}   // namespace f4m_140154ee0

// @f4 0x140154f10
namespace f4m_140154f10 {
struct KeyedEntry {
    void* key;
    void* value;
};

// A small BSTArray of keyed entries.  src: modding community (BSTArray)
struct KeyedEntryArray {
    KeyedEntry* begin() const { return size == 0 ? 0 : data; }
    KeyedEntry* end() const { return size == 0 ? 0 : data + size; }

    KeyedEntry* Find(void* key) {
        for (KeyedEntry* it = begin(), *last = end(); it != last; ++it) {
            if (it->key == key) {
                return it;
            }
        }
        return 0;
    }

    KeyedEntry* data;
    uint64_t capacity;
    uint32_t size;
};

// Returns the entry whose key is key, or null.
KeyedEntry* FUN_140154f10(KeyedEntryArray* array, void* key) {
    return array ? array->Find(key) : 0;
}
}   // namespace f4m_140154f10

// @f4 0x140154f60
namespace f4m_140154f60 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

inline const Pair* FindPair(FormValues* values, const TESForm* form)
{
    if (values) {
        const Pair* pair = values->begin();
        const Pair* end = values->end();
        const Pair* result = nullptr;
        while (pair != end) {
            if (pair->first == form) {
                result = pair;
                break;
            }
            ++pair;
        }
        return result;
    }
    return 0;
}

// src: PC_PDB_2019 0x140154f60
unsigned int GetFormValue(FormValues* values, const TESForm* form)
{
    const Pair* pair = FindPair(values, form);
    return pair ? pair->second.integer : 0;
}
}
}   // namespace f4m_140154f60

// @f4 0x140154fb0
namespace f4m_140154fb0 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

inline const Pair* FindPair(FormValues* values, const TESForm* form)
{
    if (values) {
        const Pair* pair = values->begin();
        const Pair* end = values->end();
        const Pair* result = nullptr;
        while (pair != end) {
            if (pair->first == form) {
                result = pair;
                break;
            }
            ++pair;
        }
        return result;
    }
    return nullptr;
}

// src: PC_PDB_2019 0x140154fb0
float GetFormValueFloat(FormValues* apPairs, const TESForm* apForm)
{
    const Pair* pair = FindPair(apPairs, apForm);
    return pair ? pair->second.real : 0.0f;
}
}
}   // namespace f4m_140154fb0
