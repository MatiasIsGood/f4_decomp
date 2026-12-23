// src/f4staging/f4blk_140d10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140d158e0
namespace f4m_140d158e0 {
// addr: 0x140d158e0
// src: public PC_PDB_2019 0x140d158e0
struct EffectItemBase140d158e0 {};
class EffectItem : public EffectItemBase140d158e0 {
public:
    char pad[0x28];
    bool Compare(const EffectItem* apOther) const;
};
struct EffectArray140d158e0 {
    EffectItem* data;
    unsigned int pad8;
    unsigned int pad12;
    unsigned int count;
};
struct ItemObj140d158e0 {
    char pad[0x98];
    EffectItem** data;
    unsigned int pad_a0;
    unsigned int pad_a4;
    unsigned int count;
};
bool FUN_140d158e0(ItemObj140d158e0* apItem, EffectArray140d158e0* arEffectDataA) {
    if (apItem && arEffectDataA->count == apItem->count) {
        bool ok = true;
        for (unsigned int i = 0; i < arEffectDataA->count && ok; ++i) {
            EffectItem* o = i < apItem->count ? apItem->data[i] : 0;
            EffectItem* d = arEffectDataA->data;
            ok = !d[i].Compare(o);
        }
        return ok;
    }
    return false;
}
}   // namespace f4m_140d158e0

// @f4 0x140d15970
namespace f4m_140d15970 {
// FUN_140d15970: whether the pointer held at +0x00 is the given one.
// src: reasoned (name unknown)
struct Object_140d15970 {
    void* target;  // 00

    bool FUN_140d15970(const void* a_target);
};

bool Object_140d15970::FUN_140d15970(const void* a_target)
{
    return target == a_target;
}
}   // namespace f4m_140d15970

// @f4 0x140d15980
namespace f4m_140d15980 {
bool FUN_140d15980(const unsigned __int64* value, unsigned __int64 expected)
{
    return *value == expected;
}
}   // namespace f4m_140d15980

// @f4 0x140d15990
namespace f4m_140d15990 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0;
    uint32_t m8;
};

struct Object2
{
    void* m0;
    void* m8;
    uint32_t m10;
    uint32_t m14;
};

struct Object3
{
    void* m0[19];
    void** m98;
    void* ma0;
    uint32_t ma8;
};

void FUN_14006d0a0(void*, void*);
void FUN_140d09aa0(void*, void*, uint32_t);
void FUN_140d09c70(void*, uint32_t);
void FUN_140d0a110(void*, uint32_t);

void FUN_140d15990(Object2* apArg1, const Object& apArg2)
{
    if (apArg2.m0 != 0)
    {
        FUN_140d09aa0(apArg1, apArg2.m0, 0);
        uint32_t value5 = apArg1->m14 + 4;
        uint32_t value6 = apArg2.m8;
        if (value5 > apArg1->m10)
        {
            FUN_140d0a110(apArg1, value5);
        }
        (*(uint32_t*)((uint8_t*)apArg1->m8 + apArg1->m14)) = value6;
        apArg1->m14 = value5;
        uint32_t count = apArg2.m0->ma8;
        FUN_140d09c70(apArg1, count);
        for (uint32_t i = 0; i < count; ++i)
        {
            Object3* obj = apArg2.m0;
            void* item = (i < obj->ma8) ? obj->m98[i] : 0;
            if (item != 0)
            {
                FUN_14006d0a0(item, apArg1);
            }
        }
    }
}
}   // namespace f4m_140d15990

// @f4 0x140d15a60
namespace f4m_140d15a60 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458cf080;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140073440(unsigned __int64);
void FUN_140d14ea0(unsigned __int64, unsigned __int64, unsigned int);
void FUN_14010e850(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_140d15a60(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x100, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = FUN_140073440(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	FUN_140d14ea0(v0, auiArg0, (unsigned char)((unsigned char)auiArg1));
	FUN_14010e850(DAT_1458cf080, v0);
	return v0;
}
}   // namespace f4m_140d15a60

// @f4 0x140d15b00
namespace f4m_140d15b00 {
class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstance, unsigned int *apuiInitFence) throw();

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *GetData() const { return static_cast<T *>(this->data); }
};

extern SettingT<GameSettingCollection> sCreatedPotionNamePrefix;
extern SettingT<GameSettingCollection> sCreatedPoisonNamePrefix;

extern int FormatTextBuffer(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();

class TESForm {
public:
  void **vtbl;
  void Copy(TESForm *apCopy) { ((void (*)(TESForm *, TESForm *))vtbl[0x1b0 / 8])(this, apCopy); }
};

class TESBoundObject : public TESForm {
public:
  void CopyBoundData(TESBoundObject *apCopy) throw();
};

class BGSLocalizedString {
public:
  void SetString(const char *apData) throw();
  void *data;
};

class BaseFormComponent {
public:
  virtual ~BaseFormComponent();
  virtual unsigned int GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void CopyComponent(BaseFormComponent *apCopy, TESForm *apOwner);
  virtual void CopyComponent(BaseFormComponent *apCopy);
};
class TESFullName : public BaseFormComponent {
public:
  virtual unsigned int GetFullNameLength() const;
  virtual const char *GetFullName() const;
  BGSLocalizedString strFullName;
};

class EffectSetting;
class EffectItem {
public:
  char pad[0x10];
  EffectSetting *pEffectSetting;
};

class EffectSetting {
public:
  char form[0x20];
  TESFullName fullName;
};

class MagicItem : public TESBoundObject {
public:
  char pad[0x60];
  TESFullName fullName;
  char keywords[0x20];
  BSTArray<EffectItem *> listOfEffects;
  void SetCastingType(int aeType) { ((void (*)(MagicItem *, int))vtbl[0x340 / 8])(this, aeType); }
  void SetDelivery(int aeDelivery) { ((void (*)(MagicItem *, int))vtbl[0x350 / 8])(this, aeDelivery); }
  EffectItem *GetEffect(unsigned int i) const { return i < listOfEffects.size ? listOfEffects.GetData()[i] : 0; }
};

class AlchemyItem : public MagicItem {
public:
  AlchemyItem() throw();
  char rest[0x1e0 - 0xb0];
  static void *operator new(size_t n) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(n, 0, false);
  }
};

class BGSDefaultObjectManager {
public:
  TESForm *objectArray[400];
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

class TESDataHandler {
public:
  bool AddFormToDataHandler(TESForm *pNew) throw();
};
extern TESDataHandler *DAT_1458cf080;

class BGSCreatedObjectManager {
public:
  static void SetEffectItemData(const BSTArray<EffectItem> &arEffectDataA, MagicItem &arCreatedItem) throw();
};

struct MemoryContext {
  unsigned int previous;
  MemoryContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace MagicItemCreationHelpers {
// src: PC_PDB_2019 0x140d15b00
AlchemyItem *CreateNewPotion(const BSTArray<EffectItem> &arEffectDataA, bool abPoison) {
  AlchemyItem *ptemp = new AlchemyItem;
  TESForm *pDefault = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objectArray[abPoison ? 246 : 245];
  if (pDefault) {
    ptemp->Copy(pDefault);
    ptemp->CopyBoundData((TESBoundObject *)pDefault);
  } else {
    ptemp->SetCastingType(1);
    ptemp->SetDelivery(abPoison ? 1 : 0);
  }
  if (arEffectDataA.size)
    BGSCreatedObjectManager::SetEffectItemData(arEffectDataA, *ptemp);
  if (EffectItem *pEffect = ptemp->GetEffect(0)) {
    char buffer[260];
    FormatTextBuffer(buffer, 260, "%s%s", abPoison ? sCreatedPoisonNamePrefix.uValue.str : sCreatedPotionNamePrefix.uValue.str,
                     pEffect->pEffectSetting->fullName.GetFullName());
    MemoryContext context(98);
    ptemp->fullName.strFullName.SetString(buffer);
  }
  DAT_1458cf080->AddFormToDataHandler(ptemp);
  return ptemp;
}
}
}   // namespace f4m_140d15b00

// @f4 0x140d15ce0
namespace f4m_140d15ce0 {
class Object_140d15ce0
{
public:
    virtual ~Object_140d15ce0();
};

struct Entry_140d15ce0
{
    Object_140d15ce0* object;
    int32_t refCount;
    int32_t pad0C;
};

extern void* DAT_1458cf080;
void FUN_14010ec30(void* registry, Object_140d15ce0* object);

template <class T>
struct Array_140d15ce0 : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
    void RemoveAt(uint32_t index)
    {
        uint32_t count = size - index - 1 < 1 ? size - index - 1 : 1;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
};

struct Owner_140d15ce0
{
    Array_140d15ce0<Entry_140d15ce0> entries;

    void FUN_140d15ce0(uint32_t index);
};

void Owner_140d15ce0::FUN_140d15ce0(uint32_t index)
{
    if (index < entries.size)
    {
        --entries[index].refCount;
        if (entries[index].refCount == 0)
        {
            FUN_14010ec30(DAT_1458cf080, entries[index].object);
            delete entries[index].object;
            entries[index].object = 0;
            entries.RemoveAt(index);
        }
    }
}
}   // namespace f4m_140d15ce0
