// src/f4staging/f4blk_140140000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x140148010
namespace f4m_140148010 {
extern void* DAT_142c496c8;
extern void* DAT_142c58b88;
extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);

struct AllocatorFunctor_140148010 {
    void* vftable;
    void* m_o08;
};

struct Elem16_140148010 {
    uint64_t m_o00;
    uint8_t m_o08;
    uint8_t m_o09[7];
};

void FUN_140148010(void* a1, void* a2) {
    char* dst = (char*)a1;
    char* src = (char*)a2;
    uint32_t count = *(uint32_t*)(src + 0x10);
    Elem16_140148010* end = nullptr;
    Elem16_140148010* begin = nullptr;
    if (count != 0) {
        begin = *(Elem16_140148010**)src;
        end = begin + count;
    }

    for (Elem16_140148010* it = begin; it != end; ++it) {
        if (it->m_o08 == 0xff) {
            continue;
        }

        uint32_t cap = *(uint32_t*)dst & 0x7fffffffu;

        AllocatorFunctor_140148010 functor;
        functor.vftable = &DAT_142c58b88;
        functor.m_o08 = dst;

        uint32_t idx = FUN_141b10d80(dst + 0x408, &functor, cap, 8);
        functor.vftable = &DAT_142c496c8;

        if (idx != (uint32_t)-1) {
            uint64_t* base = (*(uint32_t*)dst & 0x80000000u) ? (uint64_t*)(dst + 8) : *(uint64_t**)(dst + 8);
            uint64_t* elem = base + idx;
            if (elem != nullptr) {
                *elem = it->m_o00;
            }
        }
    }
}
}   // namespace f4m_140148010

// @f4 0x1401480f0
namespace f4m_1401480f0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1401480f0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1401480f0() throw() {}
};

extern uint8_t DAT_1436d6438;

#pragma pack(push, 1)
class TESActorBaseData
{
public:
    TESActorBaseData();
    virtual ~TESActorBaseData();

    uint32_t flags;             // 0x08
    uint16_t low;               // 0x0c
    uint16_t high;              // 0x0e
    uint32_t pad10;
    uint16_t level;             // 0x14
    uint32_t pad16;
    uint16_t pad1a;
    uint32_t pad1c;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    uint64_t pad48;
    BSTArray_1401480f0<void*> array;    // 0x50
};
#pragma pack(pop)

TESActorBaseData::TESActorBaseData()
{
    flags = 0;
    low = 0;
    high = 1;
    pad10 = 0;
    level = DAT_1436d6438;
    pad28 = 0;
    pad20 = 0;
    pad30 = 0;
    pad38 = 0;
    pad48 = 0;
    pad40 = 0;
    pad16 = 0;
    pad1c = 0;
}
}   // namespace f4m_1401480f0

// @f4 0x1401481d0
namespace f4m_1401481d0 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned __int64 uc;
	unsigned short u14;
	unsigned int u16;
	char pad1a[0x2];
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
#pragma pack(pop)

extern unsigned char DAT_1436d6438;

void FUN_1401481d0(Object* apThis)
{
	apThis->uc = 0x10000;
	apThis->u8 = 0;
	unsigned int v0 = DAT_1436d6438;
	apThis->u28 = 0;
	apThis->u20 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u14 = (unsigned short)v0;
	apThis->u48 = 0;
	apThis->u40 = 0;
	apThis->u16 = 0;
	apThis->u1c = 0;
}
}   // namespace f4m_1401481d0

// @f4 0x140148210
namespace f4m_140148210 {
struct FactionRank;
struct MemoryManager;

struct FactionStorage
{
    FactionRank* entries;
    uint32_t capacity;
};

struct FactionRanks
{
    FactionStorage storage;
    uint32_t count;
    void Clear();
};

struct ActorBaseData
{
    const void* dispatch;
    uint32_t actorFlags;
    uint16_t magickaOffset;
    uint16_t staminaOffset;
    uint16_t level;
    uint16_t minimumLevel;
    uint16_t maximumLevel;
    uint16_t speedMultiplier;
    uint16_t disposition;
    uint16_t healthOffset;
    uint32_t templateFlags;
    void* deathItem;
    void* voiceType;
    void* templateActor;
    void* templateForms;
    void* legendaryChance;
    void* dialogueData;
    FactionRanks factions;

    void FUN_140148210();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_141b111f0(FactionStorage* storage);

inline void FreeTemplateForms(void* forms)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, forms, false);
}

inline void FactionRanks::Clear()
{
    if (storage.entries)
    {
        FUN_141b111f0(&storage);
        count = 0;
    }
}

void ActorBaseData::FUN_140148210()
{
    factions.Clear();
    FreeTemplateForms(templateForms);
    templateForms = 0;
}
}   // namespace f4m_140148210

// @f4 0x140148490
namespace f4m_140148490 {
class TESForm {
public:
  virtual ~TESForm();
  const void *sourceFiles;
  unsigned flags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool isActorTemplate() const {
    enum { NPC = 45, LeveledNPC = 46 };
    return formType == NPC || formType == LeveledNPC;
  }
};
class TESFaction : public TESForm {};
class TESGlobal : public TESForm {};
class TESLevItem : public TESForm {};
class BGSVoiceType : public TESForm {};
class TESFile;
extern TESFile *FUN_140153690(TESForm *, int);
extern void FUN_1401549f0(unsigned &, TESFile *);
extern TESForm *FUN_140152c90(unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned mode) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = mode;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};
struct FactionRank {
  TESFaction *faction;
  signed char rank;
};
struct FactionIterator {
  FactionRank *value;
  FactionIterator(FactionRank *p) : value(p) {}
  FactionRank *operator->() const { return value; }
  bool operator!=(const FactionIterator &other) const {
    return value != other.value;
  }
  FactionIterator &operator++() {
    ++value;
    return *this;
  }
};
struct FactionRanks : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  FactionRank *entries() const { return static_cast<FactionRank *>(data); }
  FactionRank *begin() const { return empty() ? 0 : entries(); }
  FactionRank *end() const { return empty() ? 0 : entries() + size; }
  FactionRank *erase(FactionRank *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(FactionRank));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> inline unsigned storedID(T *form) {
  return static_cast<unsigned>(reinterpret_cast<uintptr_t>(form));
}
template <class T> inline void linkFile(T *&form, TESFile *file, unsigned &id) {
  id = storedID(form);
  if (id) {
    FUN_1401549f0(id, file);
    form = dynamic_cast<T *>(FUN_140152c90(id));
  }
}
inline bool linkTemplate(TESForm *&form, TESForm *owner, unsigned &id) {
  id = storedID(form);
  if (id && owner) {
    FUN_1401549f0(id, FUN_140153690(owner, -1));
    form = FUN_140152c90(id);
    return form != 0;
  }
  return true;
}
class TESActorBaseData {
public:
  virtual ~TESActorBaseData();
  unsigned actorBaseFlags;
  short xpOffset;
  unsigned short level, minLevel, maxLevel, disposition, templateFlags;
  short bleedoutOverride;
  int changeFlags;
  TESLevItem *deathItem;
  BGSVoiceType *voiceType;
  TESForm *baseTemplateForm;
  TESForm **templateForms;
  TESGlobal *legendChance;
  TESForm *legendTemplate;
  FactionRanks factions;

  void InitComponent(TESForm *owner);
};

// src: RTTI TESActorBaseData and public BaseFormComponent slot 4.
void TESActorBaseData::InitComponent(TESForm *owner) {
  MemoryContext context(98);
  TESFile *file = owner ? FUN_140153690(owner, -1) : 0;
  for (FactionIterator it = factions.begin(); it != factions.end();) {
    if (it->faction) {
      unsigned factionID = storedID(it->faction);
      FUN_1401549f0(factionID, file);
      it->faction = dynamic_cast<TESFaction *>(FUN_140152c90(factionID));
      if (it->faction) {
        ++it;
        continue;
      }
    }
    it = factions.erase(it.value);
  }

  unsigned id;
  linkFile(voiceType, file, id);
  linkFile(deathItem, file, id);
  if (linkTemplate(baseTemplateForm, owner, id) && baseTemplateForm &&
      !baseTemplateForm->isActorTemplate())
    baseTemplateForm = 0;
  if (linkTemplate(legendTemplate, owner, id) && legendTemplate &&
      !legendTemplate->isActorTemplate())
    legendTemplate = 0;
  id = storedID(legendChance);
  if (id && owner) {
    FUN_1401549f0(id, FUN_140153690(owner, -1));
    legendChance = dynamic_cast<TESGlobal *>(FUN_140152c90(id));
  }
  if (templateForms) {
    for (unsigned i = 0; i < 13; ++i) {
      if (linkTemplate(templateForms[i], owner, id) && templateForms[i] &&
          !templateForms[i]->isActorTemplate())
        templateForms[i] = 0;
    }
  }
  context.restore();
}
}   // namespace f4m_140148490

// @f4 0x1401487f0
namespace f4m_1401487f0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightWordAt16ByF(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[11]) >> 0xf;
}
}   // namespace f4m_1401487f0

// @f4 0x140148800
namespace f4m_140148800 {
struct FlaggedRecord
{
    const void* dispatch;
    void* owner;
    uint32_t identifier;
    uint16_t state;
    uint16_t flags;
};

void FUN_140148800(FlaggedRecord* record, bool enabled)
{
    const uint16_t enabledMask = 0x8000;
    if (enabled)
        record->flags |= enabledMask;
    else
        record->flags &= static_cast<uint16_t>(~enabledMask);
}
}   // namespace f4m_140148800

// @f4 0x140148820
namespace f4m_140148820 {
// Reasoned: sets or clears one of the 16 flags (0x16); a negative index is ignored.
struct FUN_140148820_Object
{
    void FUN_140148820(int32_t index, bool set);

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

void FUN_140148820_Object::FUN_140148820(int32_t index, bool set)
{
    if (index >= 0)
    {
        uint16_t mask = (uint16_t)(1 << index);
        if (set)
            flags |= mask;
        else
            flags &= ~mask;
    }
}
}   // namespace f4m_140148820

// @f4 0x140148850
namespace f4m_140148850 {
// Reasoned: whether the given flag (0x16) is set; a negative index counts as set.
struct FUN_140148850_Object
{
    bool FUN_140148850(int32_t index) const;

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

bool FUN_140148850_Object::FUN_140148850(int32_t index) const
{
    if (index >= 0)
        return (flags & (uint16_t)(1 << index)) ? true : false;
    return true;
}
}   // namespace f4m_140148850

// @f4 0x140148880
namespace f4m_140148880 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_140148880(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140148880

// @f4 0x140148890
namespace f4m_140148890 {
// addr: 0x140148890
// src: reasoned name

struct Self_140148890
{
    char pad000[0x16];
    uint16_t m_w16;
    char pad018[0x18];
    void* m_p30;
    void** m_p38;
};

void* FUN_140148890(Self_140148890* self, int a2)
{
    void* p = NULL;
    bool ok = true;
    if (a2 >= 0)
        ok = (self->m_w16 & (uint16_t)(1 << a2)) != 0;
    if (ok)
    {
        if (self->m_p38)
            p = self->m_p38[a2];
        if (!p)
            p = self->m_p30;
    }
    return p;
}
}   // namespace f4m_140148890

// @f4 0x1401488e0
namespace f4m_1401488e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_1401488e0(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_1401488e0

// @f4 0x1401488f0
#pragma push_macro("MemoryManager_1401488f0")
namespace f4m_1401488f0 {
// addr: 0x1401488f0
// src: reasoned from PC_PDB_2019 0x1401488f0

#define MemoryManager_1401488f0 MemoryManager

class TESForm_1401488f0;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_1401488f0 {
public:
    static MemoryManager_1401488f0& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_1401488f0*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// Which part of an actor base a template form supplies.
enum TEMPLATE_USE_FLAG_1401488f0 {
    TEMPLATE_USE_FLAG_COUNT_1401488f0 = 13
};

class TESActorBaseData_1401488f0 {
public:
    // SetTemplateForm
    void FUN_1401488f0(TESForm_1401488f0* apTemplate, TEMPLATE_USE_FLAG_1401488f0 aeFlag);

private:
    void* pVtbl;                            // +0x00
    uint8_t actorData[20];                  // +0x08
    int32_t iChangeFlags;                   // +0x1c
    void* pDeathItem;                       // +0x20
    void* pVoiceType;                       // +0x28
    TESForm_1401488f0* pBaseTemplateForm;   // +0x30
    TESForm_1401488f0** ppTemplateFormA;    // +0x38
};

// Stores the template form for one use flag. The per-flag table is allocated on
// first use and released again once every slot is empty.
void TESActorBaseData_1401488f0::FUN_1401488f0(TESForm_1401488f0* apTemplate, TEMPLATE_USE_FLAG_1401488f0 aeFlag)
{
    if (aeFlag >= TEMPLATE_USE_FLAG_COUNT_1401488f0)
        return;

    if (apTemplate != nullptr)
    {
        if (ppTemplateFormA == nullptr)
        {
            ppTemplateFormA = (TESForm_1401488f0**)MemoryManager_1401488f0::GetSingleton().Allocate(
                sizeof(TESForm_1401488f0*) * TEMPLATE_USE_FLAG_COUNT_1401488f0, 0, false);
            memset(ppTemplateFormA, 0, sizeof(TESForm_1401488f0*) * TEMPLATE_USE_FLAG_COUNT_1401488f0);
        }
        ppTemplateFormA[aeFlag] = apTemplate;
        return;
    }

    if (ppTemplateFormA == nullptr)
        return;

    ppTemplateFormA[aeFlag] = nullptr;
    bool bAnyRemaining = false;
    for (uint32_t i = 0; i < TEMPLATE_USE_FLAG_COUNT_1401488f0 && !bAnyRemaining; ++i)
        bAnyRemaining = (ppTemplateFormA[i] != nullptr);
    if (bAnyRemaining)
        return;

    TESForm_1401488f0** ppOldForms = ppTemplateFormA;
    MemoryManager_1401488f0::GetSingleton().Deallocate(ppOldForms, false);
    ppTemplateFormA = nullptr;
}
}   // namespace f4m_1401488f0
#pragma pop_macro("MemoryManager_1401488f0")

// @f4 0x140148a20
namespace f4m_140148a20 {
// Answers whether an actor base takes any of the checked template parts from a leveled character: with all parts
// checked the base template form alone may answer, otherwise each checked part's template form is tested in turn.
// An actor base that uses no template parts answers false.
// Names from the PDB (src: PDB 1.10.155): TESActorBaseData with GetUsesLeveledTemplate, actorData, pBaseTemplateForm
// and ppTemplateFormA, ACTOR_BASE_DATA with sTemplateUseFlags, TESForm's cFormType, LVLN_ID; class names also from RTTI.
// The types are private stand-ins until include/ has them, with offset names for the ranges this function does not
// touch.

// src: PDB 1.10.155
enum ENUM_FORM_ID
{
    LVLN_ID = 0x2E
};

// src: RTTI; member from PDB 1.10.155
class TESForm
{
public:
    uint8_t unknown000[0x1A];
    uint8_t cFormType;   // 1A
};

// src: PDB 1.10.155 (member)
struct ACTOR_BASE_DATA
{
    uint8_t  unknown000[0xE];
    uint16_t sTemplateUseFlags;   // 0E
    uint8_t  unknown010[0x4];
};

// src: RTTI; members from PDB 1.10.155
class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(uint32_t checkFlags) const;

    uint8_t         unknown000[0x8];
    ACTOR_BASE_DATA actorData;           // 08
    uint8_t         unknown01C[0x14];
    TESForm*        pBaseTemplateForm;   // 30
    TESForm**       ppTemplateFormA;     // 38
};

bool TESActorBaseData::GetUsesLeveledTemplate(uint32_t checkFlags) const
{
    if (actorData.sTemplateUseFlags)
    {
        if (checkFlags == static_cast<uint32_t>(-1) && pBaseTemplateForm && pBaseTemplateForm->cFormType == LVLN_ID)
            return true;

        bool usesLeveled = false;
        if (ppTemplateFormA)
        {
            // one template form per template use flag
            for (uint32_t i = 0; i < 13 && !usesLeveled; ++i)
                usesLeveled = (checkFlags & (1 << i)) > 0 && ppTemplateFormA[i] && ppTemplateFormA[i]->cFormType == LVLN_ID;
        }
        return usesLeveled;
    }
    return false;
}
}   // namespace f4m_140148a20

// @f4 0x140148a90
namespace f4m_140148a90 {
struct FUN_140148a90_Obj {  // src: reasoned
    uint8_t pad0[0x16];
    uint16_t count;
    uint8_t pad1[0x30 - 0x18];
    void* direct;
    void** table;
    bool FUN_140148a90();
};

bool FUN_140148a90_Obj::FUN_140148a90()
{
    bool found = false;
    if (count != 0) {
        found = direct != 0;
        if (!found) {
            void** p = table;
            if (p) {
                for (uint32_t i = 0; i < 13 && !found; i++)
                    found = p[i] != 0;
            }
        }
    }
    return found;
}
}   // namespace f4m_140148a90

// @f4 0x140148ae0
namespace f4m_140148ae0 {
// Attached object; only its type byte is read.
struct AttachedObject
{
    uint8_t headerData[0x1a];
    uint8_t type;  // 0x1a
};

// Container with one primary attachment and thirteen masked slots.
struct AttachmentSet
{
    uint8_t headerData[0x16];
    uint16_t count;                // 0x16
    uint8_t pad[0x18];
    AttachedObject* primary;       // 0x30
    AttachedObject** slots;        // 0x38
};

// True when the primary (for an all-slots mask) or any slot selected by mask holds a type 0x2e object.
bool FUN_140148ae0(const AttachmentSet* set, uint32_t mask)
{
    if (set->count)
    {
        if (mask == 0xffffffff && set->primary && set->primary->type == 0x2e)
            return true;

        AttachedObject** slots = set->slots;
        bool found = false;
        if (slots)
        {
            uint32_t index = 0;
            uint32_t bit = 1;
            for (; index < 13; ++index)
            {
                if (found)
                    break;
                found = (mask & bit) > 0 && *slots && (*slots)->type == 0x2e;
                bit = _rotl(bit, 1);
                ++slots;
            }
        }
        return found;
    }
    return false;
}
}   // namespace f4m_140148ae0

// @f4 0x140148b50
namespace f4m_140148b50 {
struct Target_140148b50
{
    char pad[0x30];
    float chance;       // 0x30
};

struct Owner_140148b50
{
    char pad[0x40];
    Target_140148b50* target;   // 0x40
    void* other;                // 0x48
};

extern uint32_t DAT_1436d6490;
extern uint32_t DAT_1458d35f0;
extern void* DAT_145aa4388;

uint32_t FUN_140eb06b0(void* p);
void FUN_140664d10(uint32_t id, float* a, float* b);
uint32_t FUN_141b12d20(uint32_t lo, uint32_t hi);

bool FUN_140148b50(Owner_140148b50* self)
{
    float base = (float)DAT_1436d6490;
    float chance;
    if (self->target)
        chance = self->target->chance;
    else
        chance = 0.0f;
    float a = 1.0f;
    float b = 1.0f;
    FUN_140664d10(FUN_140eb06b0(DAT_145aa4388), &a, &b);
    chance = chance * a;
    ++DAT_1458d35f0;
    if (DAT_1458d35f0 > (uint32_t)(int64_t)(b * base))
    {
        if (self->other && self->target)
        {
            if (!((float)FUN_141b12d20(0, 100) >= chance))
            {
                DAT_1458d35f0 = 0;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140148b50
