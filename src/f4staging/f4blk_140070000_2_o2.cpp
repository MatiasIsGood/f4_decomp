// src/f4staging/f4blk_140070000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140072120
namespace f4m_140072120 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool) throw();

struct FullNameComponent;
struct FullNameMethods {
  void (*componentMethods[8])();
  const char *(*getName)(const FullNameComponent *);
};
struct FullNameComponent {
  const FullNameMethods *methods;
  const char *name() const { return methods->getName(this); }
};
struct EffectSetting {
  char recordData[0x20];
  FullNameComponent displayName;
};
template <class T> struct BSSimpleList {
  T item;
  BSSimpleList *next;
  BSSimpleList(T entry = 0) : item(entry), next(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  void addHead(const T &value) {
    if (!value)
      return;
    if (item) {
      BSSimpleList *node = new BSSimpleList(item);
      node->next = next;
      next = node;
      item = value;
    } else {
      item = value;
    }
  }
};
typedef BSSimpleList<EffectSetting *> RecordList;
extern RecordList DAT_1458d04b8;
struct EffectFilter;
bool FUN_14006fb70(EffectSetting *, const EffectFilter *, bool, unsigned);

RecordList *FUN_140072120(const EffectFilter *filter, bool matchAny,
                          unsigned requiredFlags, bool sortByName) {
  RecordList *result = new RecordList;
  for (RecordList *source = &DAT_1458d04b8; source; source = source->next) {
    EffectSetting *entry = source->item;
    if (!entry)
      break;
    if (filter && !FUN_14006fb70(entry, filter, matchAny, requiredFlags))
      continue;
    if (sortByName) {
      bool inserted = false;
      RecordList *node = result;
      RecordList *previous = 0;
      while (node && !inserted) {
        if (!node->item) {
          node->item = entry;
          inserted = true;
        } else if (strcmp(entry->displayName.name(),
                          node->item->displayName.name()) <= 0) {
          if (!previous) {
            result->addHead(entry);
          } else {
            RecordList *added = new RecordList(entry);
            previous->next = added;
            added->next = node;
          }
          inserted = true;
        } else if (!node->next) {
          node->next = new RecordList(entry);
          inserted = true;
        }
        previous = node;
        node = node->next;
      }
    } else {
      result->addHead(entry);
    }
  }
  return result;
}
}   // namespace f4m_140072120

// @f4 0x140072420
namespace f4m_140072420 {
class TESFullName : public BaseFormComponent {
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    void* unk08;
};

class EffectSetting : public TESForm, public TESFullName {
};

// The list's members; the shared BSSimpleList holds only its layout so far.
class EffectSettingList : public BSSimpleList<EffectSetting*> {
public:
    EffectSettingList()
    {
        m_item = 0;
        m_pkNext = 0;
    }
    explicit EffectSettingList(EffectSetting* const& item)
    {
        m_item = item;
        m_pkNext = 0;
    }

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool IsEmpty() const { return !m_item; }
    EffectSettingList* GetNext() const { return static_cast<EffectSettingList*>(m_pkNext); }

    bool IsInList(EffectSetting* item) const
    {
        const BSSimpleList<EffectSetting*>* node = this;
        while (node) {
            if (node->m_item == item)
                return true;
            node = node->m_pkNext;
        }
        return false;
    }

    __forceinline void AddHead(EffectSetting* item)
    {
        if (m_item) {
            EffectSettingList* node = new EffectSettingList(m_item);
            node->m_pkNext = m_pkNext;
            m_pkNext = node;
            m_item = item;
        } else {
            m_item = item;
        }
    }
};

class EffectSettingCollection : public EffectSettingList {
public:
    static BSSimpleList<EffectSetting*>* GetEffectSettings(BSSimpleList<EffectSetting*> const& aExclusionList, bool abSortByEffectName);
};

extern EffectSettingCollection DAT_1458d04b8;

static __forceinline int CompareNames(EffectSetting& left, EffectSetting& right)
{
    const char* r = right.GetFullName();
    const char* l = left.GetFullName();
    return strcmp(l, r);
}

// src: PC_PDB_2019 0x140072420
BSSimpleList<EffectSetting*>* EffectSettingCollection::GetEffectSettings(BSSimpleList<EffectSetting*> const& aExclusionList, bool abSortByEffectName)
{
    EffectSettingList* result = new EffectSettingList;

    for (EffectSettingList* node = &DAT_1458d04b8; node; node = node->GetNext()) {
        EffectSetting* setting = node->m_item;
        if (!setting)
            break;

        if (static_cast<const EffectSettingList&>(aExclusionList).IsInList(setting))
            continue;

        if (abSortByEffectName) {
            bool added = false;
            EffectSettingList* current = result;
            EffectSettingList* previous = 0;
            for (; current && !added; current = current->GetNext()) {
                if (!current->m_item) {
                    current->m_item = setting;
                    added = true;
                } else if (CompareNames(*setting, *current->m_item) <= 0) {
                    if (!previous) {
                        result->AddHead(setting);
                    } else {
                        EffectSettingList* inserted = new EffectSettingList(setting);
                        previous->m_pkNext = inserted;
                        inserted->m_pkNext = current;
                    }
                    added = true;
                } else if (!current->m_pkNext) {
                    current->m_pkNext = new EffectSettingList(setting);
                    added = true;
                }
                previous = current;
            }
        } else {
            result->AddHead(setting);
        }
    }

    return result;
}
}   // namespace f4m_140072420

// @f4 0x140072710
namespace f4m_140072710 {
struct EffectSetting_140072710 {
    virtual ~EffectSetting_140072710() {}
    // vtable +0x1d0 = slot 58 (0x1d0 / 8 = 58)
    virtual const char* v01(); virtual const char* v02(); virtual const char* v03(); virtual const char* v04();
    virtual const char* v05(); virtual const char* v06(); virtual const char* v07(); virtual const char* v08();
    virtual const char* v09(); virtual const char* v10(); virtual const char* v11(); virtual const char* v12();
    virtual const char* v13(); virtual const char* v14(); virtual const char* v15(); virtual const char* v16();
    virtual const char* v17(); virtual const char* v18(); virtual const char* v19(); virtual const char* v20();
    virtual const char* v21(); virtual const char* v22(); virtual const char* v23(); virtual const char* v24();
    virtual const char* v25(); virtual const char* v26(); virtual const char* v27(); virtual const char* v28();
    virtual const char* v29(); virtual const char* v30(); virtual const char* v31(); virtual const char* v32();
    virtual const char* v33(); virtual const char* v34(); virtual const char* v35(); virtual const char* v36();
    virtual const char* v37(); virtual const char* v38(); virtual const char* v39(); virtual const char* v40();
    virtual const char* v41(); virtual const char* v42(); virtual const char* v43(); virtual const char* v44();
    virtual const char* v45(); virtual const char* v46(); virtual const char* v47(); virtual const char* v48();
    virtual const char* v49(); virtual const char* v50(); virtual const char* v51(); virtual const char* v52();
    virtual const char* v53(); virtual const char* v54(); virtual const char* v55(); virtual const char* v56();
    virtual const char* v57();
    virtual const char* GetFormEditorID();
};

extern "C" {
extern BSSimpleList<EffectSetting_140072710*> DAT_1458d04b8;
}

// src: PC_PDB_2019 0x140072710
EffectSetting_140072710* fn_140072710(const char* name) {
    BSSimpleList<EffectSetting_140072710*>* node = &DAT_1458d04b8;
    do {
        EffectSetting_140072710* item = node->m_item;
        if (!item) {
            break;
        }
        if (strcmp(item->GetFormEditorID(), name) == 0) {
            return item;
        }
        node = node->m_pkNext;
    } while (node);
    return 0;
}
}   // namespace f4m_140072710

// @f4 0x1400727a0
namespace f4m_1400727a0 {
struct NamedStateFlags {
    bool enabled : 1;
};
class EffectSetting {
public:
    bool IsNamedStateEnabled() const
    {
        return reinterpret_cast<const NamedStateFlags*>(reinterpret_cast<const uint8_t*>(this) + 0x73)->enabled;
    }
};
extern EffectSetting* FUN_140072710(const char* name);

bool FUN_1400727a0(const char* name)
{
    EffectSetting* setting = FUN_140072710(name);
    if (setting)
        return setting->IsNamedStateEnabled();
    return false;
}
}   // namespace f4m_1400727a0

// @f4 0x1400727d0
namespace f4m_1400727d0 {
class EffectSetting;
extern EffectSetting* FUN_140072710(const char* name);

void FUN_1400727d0(const char* name)
{
    EffectSetting* setting = FUN_140072710(name);
    if (setting)
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(setting) + 0x70) |= 0x1000000;
}
}   // namespace f4m_1400727d0

// @f4 0x1400727f0
namespace f4m_1400727f0 {
class EffectSetting;
extern EffectSetting* FUN_140072710(const char* name);

void FUN_1400727f0(const char* name)
{
    EffectSetting* setting = FUN_140072710(name);
    if (setting)
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(setting) + 0x70) &= ~0x1000000u;
}
}   // namespace f4m_1400727f0

// @f4 0x140072810
namespace f4m_140072810 {
inline const char *QueryComparableText(const void *owner) {
  const void *component = static_cast<const uint8_t *>(owner) + 0x20;
  typedef const char *(*Query)(const void *);
  return reinterpret_cast<Query>(
      (*static_cast<void *const *const *>(component))[8])(component);
}

// src: reasoned comparison of the text supplied by two embedded interfaces.
int CompareEmbeddedInterfaceText(const void *first, const void *second) {
  const char *right = QueryComparableText(second);
  const char *left = QueryComparableText(first);
  return strcmp(left, right);
}
}   // namespace f4m_140072810

// @f4 0x140072880
namespace f4m_140072880 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class EffectSetting
{
public:
    virtual ~EffectSetting();
};

void FUN_140071ee0(BSSimpleList<EffectSetting*>* list, void (*fn)(EffectSetting*, void*), void* context);

// src: PC_PDB_2019 0x140072880
class EffectSettingCollection : public BSSimpleList<EffectSetting*>
{
public:
    void ClearData();
};

void EffectSettingCollection::ClearData()
{
    BSSimpleList<EffectSetting*>* it = this;
    while (it && it->m_item)
    {
        delete it->m_item;
        it = it->m_pkNext;
    }
    while (m_pkNext)
    {
        BSSimpleList<EffectSetting*>* next = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        BSSimpleList<EffectSetting*>* node = m_pkNext;
        if (node)
        {
            FUN_140071ee0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(node, false);
        }
        m_pkNext = next;
    }
    m_item = 0;
}
}   // namespace f4m_140072880

// @f4 0x140072950
namespace f4m_140072950 {
extern char DAT_1438cc980[];         // MemoryManager singleton storage
extern unsigned DAT_1438cce00;       // MemoryManager init state
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apInstance, unsigned* apState);
};

class EffectSetting;
class EffectSettingCollection : public BSSimpleList<EffectSetting*> {
public:
    static void AddEffect(EffectSetting* apSetting);
};
extern EffectSetting* DAT_1458d04b8;                      // global effect list head item
extern BSSimpleList<EffectSetting*>* DAT_1458d04c0;      // global effect list head next

// src: PC_PDB_2019 0x140072950
void EffectSettingCollection::AddEffect(EffectSetting* apSetting) {
    if (!apSetting)
        return;
    if (DAT_1458d04b8) {
        BSSimpleList<EffectSetting*>* pNode = static_cast<BSSimpleList<EffectSetting*>*>(MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<EffectSetting*>), 0, false));
        if (pNode) {
            pNode->m_item = DAT_1458d04b8;
            pNode->m_pkNext = 0;
        } else {
            pNode = 0;
        }
        pNode->m_pkNext = DAT_1458d04c0;
        DAT_1458d04c0 = pNode;
        DAT_1458d04b8 = apSetting;
    } else {
        DAT_1458d04b8 = apSetting;
    }
}
}   // namespace f4m_140072950

// @f4 0x1400729f0
namespace f4m_1400729f0 {
// src: PC_PDB_2019 0x1400729f0
class EffectSetting;extern BSSimpleList<EffectSetting*>DAT_1458d04b8;
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Heap DAT_1438cc980;void FUN_140071ee0(BSSimpleList<EffectSetting*>*,bool,bool);
class EffectSettingCollection:public BSSimpleList<EffectSetting*>{public:static void RemoveEffect(EffectSetting*);};
void EffectSettingCollection::RemoveEffect(EffectSetting*apSetting){if(apSetting){BSSimpleList<EffectSetting*>*next=DAT_1458d04b8.m_pkNext;if(next||DAT_1458d04b8.m_item){BSSimpleList<EffectSetting*>*current=&DAT_1458d04b8;BSSimpleList<EffectSetting*>*previous=current;while(current){if(current->m_item==apSetting)break;previous=current;current=current->m_pkNext;}if(current){if(current==&DAT_1458d04b8){if(next){DAT_1458d04b8.m_pkNext=next->m_pkNext;DAT_1458d04b8.m_item=next->m_item;next->m_pkNext=0;FUN_140071ee0(next,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(next,false);}else DAT_1458d04b8.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;FUN_140071ee0(current,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(current,false);}}}
}}
}   // namespace f4m_1400729f0

// @f4 0x140072b20
namespace f4m_140072b20 {
// A node of a global singly linked list: the element pointer, then the next node.
struct ListNode {
    void* item;
    ListNode* next;
};

extern ListNode DAT_1458d04b8;

void FUN_140153e00(void* item, int32_t mode);

void FUN_140072b20(void)
{
    ListNode* node = &DAT_1458d04b8;
    do {
        if (node->item == 0) {
            break;
        }
        FUN_140153e00(node->item, 0);
        node = node->next;
    } while (node != 0);
}
}   // namespace f4m_140072b20

// @f4 0x140072b60
namespace f4m_140072b60 {
extern uint8_t DAT_1458d04b8;
void* FUN_140072880(void*);

void* FUN_140072b60(void) {
    return FUN_140072880(&DAT_1458d04b8);
}
}   // namespace f4m_140072b60

// @f4 0x140072b80
namespace f4m_140072b80 {
class RegisteredObject {
public:
    virtual ~RegisteredObject();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void Process() = 0;
};
struct RegisteredObjectNode {
    RegisteredObject* object;
    RegisteredObjectNode* next;
};
extern RegisteredObjectNode DAT_1458d04b8;

// src: reasoned name; visits the registered objects until the end of the list or an empty entry.
void ProcessRegisteredObjects()
{
    RegisteredObjectNode* node = &DAT_1458d04b8;
    do {
        if (!node->object)
            break;
        node->object->Process();
        node = node->next;
    } while (node);
}
}   // namespace f4m_140072b80

// @f4 0x140072bc0
namespace f4m_140072bc0 {
// src: STRING (mangled symbol "?Allocate@MemoryManager@@QEAAPEAX_KI_N@Z")
struct MemoryManager {
    void *Allocate(uint64_t size, unsigned int alignment, bool inPlace);
};

// src: reasoned name (the form the effect strings describe)
struct Effect;

typedef void (*EffectInitFn)(Effect *self, uint32_t formId, bool flag);
typedef void (*EffectSetEditorIdFn)(Effect *self, const char *editorId);

struct Effect {
    void **vtbl;               // 0x00
    uint8_t unk08[0x68];
    int32_t unk70;             // 0x70
    int32_t unk74;             // 0x74
    uint8_t unk78[0x8];
    void *unk80;               // 0x80
    void *unk88;               // 0x88
    uint8_t unk90[0x3c];
    int32_t unkCC;             // 0xcc
    uint8_t unkD0[0x8];
    void *unkD8;               // 0xd8
    uint8_t unkE0[0x10];
    int64_t unkF0;             // 0xf0
    void *unkF8;               // 0xf8
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void *DAT_1458cf080;
extern void *DAT_1458d04b0;
extern const char DAT_142c4e750[];   // "UMON"
extern const char DAT_142c4e738[];   // "Usage Monitor Effect"

void *FUN_140152c90(uint32_t formId);
void FUN_141b0f450(void *lock, void *state);
void *FUN_14006e5e0(void *object);
void FUN_14006f8f0(Effect *effect, const char *name);
void FUN_14006fc80(Effect *effect, int32_t value);
void FUN_14010e850(void *manager, Effect *effect);

// Builds the "Usage Monitor Effect" form (editor id "UMON", form id 0x14b)
// and publishes it through the global effect pointer.
void FUN_140072bc0(void)
{
    if (FUN_140152c90(0x14b) != 0) {
        DAT_1458d04b0 = 0;
        return;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void *storage = DAT_1438cc980.Allocate(0x1b0, 0, false);
    Effect *effect;
    if (storage != 0)
        effect = (Effect *)FUN_14006e5e0(storage);
    else
        effect = 0;
    ((EffectInitFn)effect->vtbl[0x41])(effect, 0x14b, true);
    ((EffectSetEditorIdFn)effect->vtbl[0x3b])(effect, DAT_142c4e750);
    effect->unk70 = 2;
    FUN_14006f8f0(effect, DAT_142c4e738);
    effect->unk74 = 0;
    effect->unkD8 = 0;
    effect->unkF8 = 0;
    effect->unkCC = 0;
    effect->unk80 = 0;
    effect->unk88 = 0;
    FUN_14006fc80(effect, 1);
    effect->unkF0 = 1;
    FUN_14010e850(DAT_1458cf080, effect);
    DAT_1458d04b0 = effect;
}
}   // namespace f4m_140072bc0

// @f4 0x140072ce0
namespace f4m_140072ce0 {
class EffectSetting;
extern EffectSetting* DAT_1458d04b0;

// src: reasoned name; returns the shared effect-setting reference.
EffectSetting* GetSharedEffectSetting()
{
    return DAT_1458d04b0;
}
}   // namespace f4m_140072ce0

// @f4 0x140072cf0
namespace f4m_140072cf0 {
// src: reasoned name; clears two adjacent eight-byte values.
void* ClearValuePairStorage(void* storage)
{
    return memset(storage, 0, 2 * sizeof(uint64_t));
}
}   // namespace f4m_140072cf0

// @f4 0x140072d10
namespace f4m_140072d10 {
struct EffectCollection;
extern void FUN_140072880(EffectCollection* collection);
extern void FUN_1400713e0(EffectCollection* collection);

// src: reasoned name; performs both stages of collection cleanup.
void CleanupEffectCollection(EffectCollection* collection)
{
    FUN_140072880(collection);
    FUN_1400713e0(collection);
}
}   // namespace f4m_140072d10

// @f4 0x140072eb0
namespace f4m_140072eb0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140072eb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140072eb0

// @f4 0x140072f30
namespace f4m_140072f30 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140072f30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140072f30

// @f4 0x140072fc0
namespace f4m_140072fc0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140072fc0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140072fc0

// @f4 0x140072fe0
namespace f4m_140072fe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140072fe0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140072fe0
