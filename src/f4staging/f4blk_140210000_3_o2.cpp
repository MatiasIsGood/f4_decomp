// src/f4staging/f4blk_140210000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1402130f0
namespace f4m_1402130f0 {
struct Entity;
extern bool DAT_1458df5f1;

bool FUN_1401f4960(Entity* entity);
bool FUN_1401f2ee0(Entity* entity);
bool FUN_1401f4a60(Entity* entity, bool includeDisabled);
bool FUN_1401f49d0(Entity* entity);

bool FUN_1402130f0(Entity* source, Entity* candidate, bool applyExtraFilter)
{
    if (source && !DAT_1458df5f1 && candidate
        && (FUN_1401f4960(source) || FUN_1401f2ee0(candidate))
        && FUN_1401f4a60(candidate, false))
    {
        if (!applyExtraFilter || !FUN_1401f49d0(candidate))
            return true;
    }
    return false;
}
}   // namespace f4m_1402130f0

// @f4 0x140213720
namespace f4m_140213720 {
class BGSKeyword;
class TESForm;

class TESBoundObject {
public:
  char header[0x14];
  unsigned formID;
};

class TESObjectREFR {
public:
  struct Methods {
    void *before[0xc0];
    bool (*IsDead)(const TESObjectREFR *, bool);
  };
  Methods *vtbl;
  char formFields[0x8];
  unsigned formFlags;
  unsigned formID;
  char pad18[2];
  unsigned char formType;
  char pad1b[0xe0 - 0x1b];
  TESBoundObject *objectReference;
  bool IsDestroyed() const { return (formFlags >> 23) & 1; }
  bool IsDead(bool abNotEssential) const { return vtbl->IsDead(this, abNotEssential); }
  bool IsSpline() const;
};

extern TESBoundObject *FUN_14040bc80(const TESObjectREFR *self);

static __forceinline TESBoundObject *GetObjectReference(const TESObjectREFR &arRef) {
  if ((arRef.formType == 0x41 ? &arRef : 0) != 0)
    return FUN_14040bc80(&arRef);
  return arRef.objectReference;
}

struct ConditionCheckParams {
  char data[0x70];
  ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apForm);
};

class TESCondition {
public:
  void *head;
  bool IsTrueForAllButFunction(ConditionCheckParams &aParamData, unsigned aiFunction) const;
};

template <int T> class BGSTypedKeywordValueArray {
public:
  bool HasKeyword(BGSKeyword *apKeyword) const;
};

class BGSConstructibleObject {
public:
  char header[0x58];
  TESCondition conditions;
  char pad60[0x78 - 0x60];
  BGSTypedKeywordValueArray<9> keywords;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}

struct FormIDEntry {
  unsigned key;
  FormIDEntry *next;
};

struct FormIDSet {
  void *header;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  FormIDEntry *sentinel;
  void *allocator;
  FormIDEntry *entries;
  __forceinline bool Contains(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    if (entries) {
      FormIDEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key)
            return true;
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return false;
  }
};

extern TESObjectREFR *DAT_145aa4388;
extern BGSKeyword *DAT_1458df7c8;
extern FormIDSet DAT_1436dbda8;

namespace Workshop {
bool IsActiveExplosive(TESObjectREFR &arRef);
BGSConstructibleObject *GetRecipe(unsigned aFormID);
bool IsInventoryItem(const TESObjectREFR &arRefr);
bool IsWorkshopItem(const TESObjectREFR &arRefr);
bool CanStoreRef(TESObjectREFR &arRef);
}

// src: PC_PDB_2019 0x140213720
bool Workshop::CanStoreRef(TESObjectREFR &arRef) {
  bool bExplosive = IsActiveExplosive(arRef);
  BGSConstructibleObject *pRecipe = GetRecipe(GetObjectReference(arRef)->formID);
  ConditionCheckParams params(DAT_145aa4388, DAT_145aa4388, 0);
  bool bScrappable = !pRecipe || pRecipe->conditions.IsTrueForAllButFunction(params, 0x12b3) ||
                     pRecipe->keywords.HasKeyword(DAT_1458df7c8);
  bool bDead = arRef.IsDestroyed() || arRef.IsDead(false);
  return !bExplosive && !bDead && bScrappable &&
         (IsInventoryItem(arRef) || DAT_1436dbda8.Contains(GetObjectReference(arRef)->formID) ||
          (arRef.IsSpline() && IsWorkshopItem(arRef)));
}
}   // namespace f4m_140213720

// @f4 0x1402138c0
namespace f4m_1402138c0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Target_1402138c0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

struct Request_1402138c0
{
    Target_1402138c0* target;   // 0x00
    uint32_t count;             // 0x08
};

extern bool DAT_1436dc1e8;
extern const char* DAT_1436dc0e0;
extern float DAT_1436dbbe8;

void FUN_140ae1e90(const char* text, int a, bool b, bool c);
void FUN_140206fa0(Target_1402138c0* target, int64_t value);

int FUN_1402138c0(void* unused, Request_1402138c0* req)
{
    if (DAT_1436dc1e8) {
        const char* prefix = DAT_1436dc0e0;
        if (prefix && *prefix) {
            char text[0x104];
            FormatTextBuffer(text, sizeof(text), "%s %s %u", prefix, req->target->GetName(), req->count);
            FUN_140ae1e90(text, 0, true, true);
        }
    }
    float seconds = (float)req->count * DAT_1436dbbe8;
    float minimum = 1.0f;
    if (seconds >= minimum)
        minimum = seconds;
    FUN_140206fa0(req->target, (int64_t)minimum);
    return 1;
}
}   // namespace f4m_1402138c0

// @f4 0x140213e10
namespace f4m_140213e10 {
class TESForm;

extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);

int FUN_1400431d0(char* apBuffer, size_t aSize, const char* apFormat, ...);   // BSsprintf
const char* FUN_1401599b0(const TESForm* apForm);                              // TESFullName::GetFullName

extern const char DAT_142c65fb8[];
extern float DAT_142c48d60;
extern float DAT_1436dbbe8;

struct WorkshopLambda
{
    const bool* pHideCount;
    char* pText;

    int FUN_140213e10(TESForm* apForm, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x140213e10
int WorkshopLambda::FUN_140213e10(TESForm* apForm, unsigned int auiCount) const
{
    if (apForm && auiCount)
    {
        uint32_t count;
        if (*pHideCount)
            count = 0;
        else
        {
            float scaled = (float)auiCount * DAT_1436dbbe8;
            float value = DAT_142c48d60;
            if (scaled >= value)
                value = scaled;
            count = (uint32_t)value;
        }
        char cbuffer[0x100];
        FUN_1400431d0(cbuffer, 0x100, DAT_142c65fb8, FUN_1401599b0(apForm), count);
        strcat_s(pText, 0x400, cbuffer);
    }
    return 1;
}
}   // namespace f4m_140213e10

// @f4 0x140213ee0
namespace f4m_140213ee0 {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;    // 46
    virtual bool IsObject() const;         // 47
    virtual bool IsMagicItem() const;      // 48
    virtual bool IsWater() const;          // 49

    uint64_t sourceFiles;   // 08
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
    uint16_t inGameFormFlags;  // 18
    uint8_t formType;       // 1a
};

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSComponent, form type 8 = CMPO)
class BGSComponent : public TESBoundObject
{
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
    uint32_t GetComponentItemCount(BGSComponent* apComponent, bool abIncludeScrap) const;
};

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

// src: PC_PDB_2019 (FormatTextBuffer)
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const float DAT_1436dbbe8;   // required-count scale
extern const float DAT_142c48d60;   // minimum required count
extern const char DAT_142c65fc8[];  // "name: have/need" line format

// src: PC_PDB_2019 (the Workshop.cpp lambda that appends one "have/need" line per required item)
struct WorkshopRequirementLineFunctor
{
    TESObjectREFR** ppContainer;    // 00
    char* pText;                    // 08

    // src: PC_PDB_2019 0x140213ee0 (<lambda_6ce5cb09dd1a0b48004079e4ef2cf62c>::operator())
    BSContainer::ForEachResult FUN_140213ee0(TESBoundObject* apObject, uint32_t auiRequired) const;
};

BSContainer::ForEachResult WorkshopRequirementLineFunctor::FUN_140213ee0(TESBoundObject* apObject, uint32_t auiRequired) const
{
    if (apObject && auiRequired) {
        float fRequired = auiRequired * DAT_1436dbbe8;
        float fMin = DAT_142c48d60;
        if (fRequired >= fMin)
            fMin = fRequired;
        uint32_t uiRequired = (uint32_t)fMin;
        uint32_t uiCount = 0;
        if (apObject->IsBoundObject()) {
            const TESObjectREFR* pContainer = *ppContainer;
            uiCount = pContainer->GetInventoryObjectCount(apObject);
        }
        if (apObject->formType == 8)
            uiCount += (*ppContainer)->GetComponentItemCount(static_cast<BGSComponent*>(apObject), true);
        char cbuffer[256];
        FormatTextBuffer(cbuffer, 256, DAT_142c65fc8, TESFullName::GetFullName(apObject), uiCount, uiRequired);
        strcat_s(pText, 1024, cbuffer);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140213ee0

// @f4 0x140213fe0
namespace f4m_140213fe0 {
extern int32_t DAT_1458df5fc; // current value
extern int32_t DAT_1438cce04;

// The change notification.
struct Message_140213fe0
{
    int32_t value;  // 0x00
    uint8_t unk04;  // 0x04
    uint8_t unk05;  // 0x05
    uint8_t notify; // 0x06
};

void* FUN_14022a2a0();
void  FUN_140246cc0(void* target, Message_140213fe0* message);

// Sets the value and sends a notification when it changed.
void FUN_140213fe0(int32_t value)
{
    int32_t old = DAT_1458df5fc;
    DAT_1458df5fc = value;
    if (value != old)
    {
        Message_140213fe0 message;
        message.value = DAT_1438cce04;
        message.unk04 = 0;
        message.unk05 = 0;
        message.notify = 1;
        FUN_140246cc0(FUN_14022a2a0(), &message);
    }
}
}   // namespace f4m_140213fe0
