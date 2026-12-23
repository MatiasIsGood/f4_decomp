// src/f4staging/f4blk_140140000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1401412d0
namespace f4m_1401412d0 {
// Does nothing (an empty override or callback).
void FUN_1401412d0()
{
}
}   // namespace f4m_1401412d0

// @f4 0x1401412e0
namespace f4m_1401412e0 {
inline void *QueryOptionalObject(void *object) {
  if (object) {
    typedef void *(*Query)(void *);
    return reinterpret_cast<Query>((*static_cast<void ***>(object))[1])(object);
  }
  return 0;
}

// src: reasoned optional virtual result with a caller-provided fallback.
void *QueryObjectOrFallback(void *fallback, void *object) {
  void *value = QueryOptionalObject(object);
  return value ? value : fallback;
}
}   // namespace f4m_1401412e0

// @f4 0x140141320
namespace f4m_140141320 {
class BGSKeyword;
class BGSKeywordForm;

class IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const class TBO_InstanceData* apData) const = 0;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual BGSKeyword* GetDefaultKeyword() const;

    bool HasKeywordInArray(const BGSKeyword* apKeyword) const
    {
        bool bFound = false;
        for (uint32_t i = 0; i < uiNumKeywords && !bFound; ++i)
            bFound = pKeywordsA[i] == apKeyword;
        return bFound;
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x140141320
bool BGSKeywordForm::HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const
{
    const BGSKeywordForm* pForm;
    if (apData)
    {
        const BGSKeywordForm* pDataForm = apData->GetKeywordData();
        const BGSKeywordForm* pSelf = this;
        pForm = pDataForm ? pDataForm : pSelf;
    }
    else
        pForm = this;
    const BGSKeyword* pDefault = pForm->GetDefaultKeyword();
    return apKeyword && ((pDefault && pDefault == apKeyword) || pForm->HasKeywordInArray(apKeyword));
}
}   // namespace f4m_140141320

// @f4 0x1401413c0
namespace f4m_1401413c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BGSKeyword;
class BGSKeywordForm;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1401413c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1401413c0 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown1401413c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// The data of an instance of a template object.  src: PC_PDB_2019 0x1401413c0 (parameter type)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* Unknown08() const;
};

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual BGSKeyword* Unknown38() const;

    void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    const BGSKeywordForm* GetDataKeywordForm(const TBO_InstanceData* apData) const
    {
        const BGSKeywordForm* pDataForm = apData->Unknown08();
        return pDataForm ? pDataForm : this;
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x1401413c0
void BGSKeywordForm::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const
{
    const BGSKeywordForm* pForm = apData ? GetDataKeywordForm(apData) : this;
    const BGSKeyword* pDefault = pForm->Unknown38();
    if (pDefault) {
        arOutKeywordA.Add(pDefault);
    }
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        const BGSKeyword* pKeyword = pKeywordsA[i];
        arOutKeywordA.Add(pKeyword);
    }
}
}   // namespace f4m_1401413c0

// @f4 0x1401414e0
namespace f4m_1401414e0 {
struct BGSKeywordForm_1414e0 {
    uint8_t unk00[0x18];
};

struct TESForm_1414e0 {
    uint8_t unk00[0x1A];
    uint8_t formType;

    // src: PC_PDB_2019 0x1401414e0
    static const BGSKeywordForm_1414e0* GetFormAsKeywordFormConst(const TESForm_1414e0* form);
};

const BGSKeywordForm_1414e0* TESForm_1414e0::GetFormAsKeywordFormConst(const TESForm_1414e0* form) {
    const BGSKeywordForm_1414e0* ret = 0;
    if (form) {
        switch (form->formType) {
        case 0x15:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x40);
            break;
        case 0x2D:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x158);
            break;
        case 0x11:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x21:
        case 0x30:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x78);
            break;
        case 0x1D:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x208);
            break;
        case 0x2B:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x150);
            break;
        case 0x6B:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x30);
            break;
        case 0x1B:
        case 0x1C:
        case 0x20:
        case 0x29:
        case 0x2A:
        case 0x37:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0xD0);
            break;
        case 0x22:
        case 0x23:
        case 0x2F:
        case 0x36:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x128);
            break;
        case 0x2C:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x130);
            break;
        case 0x1E:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x140);
            break;
        case 0x1F:
        case 0x26:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0xF8);
            break;
        case 0x31:
        case 0x81:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x68);
            break;
        default:
            break;
        }
    }
    return ret;
}
}   // namespace f4m_1401414e0

// @f4 0x140141640
namespace f4m_140141640 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140141640
{
    explicit ScopedMemoryContext_140141640(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140141640() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned) throw();
};

struct Buffer_140141640
{
    char pad00[0x10];
    void* data;                 // 0x10
    uint32_t count;             // 0x18

    void FUN_140141640();
};

void Buffer_140141640::FUN_140141640()
{
    ScopedMemoryContext_140141640 scope(0x62);
    void* block = data;
    if (block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        data = 0;
    }
    count = 0;
}
}   // namespace f4m_140141640

// @f4 0x140141840
namespace f4m_140141840 {
extern "C" uint32_t FUN_140142070(void* self, void* item);

struct Container_140141840 {
    uint64_t unk00;
    uint64_t unk08;
    void** data;
    uint32_t size;
    uint32_t pad1c;
};

extern "C" void FUN_140141840(Container_140141840* self, void* item)
{
    if (item == nullptr) {
        return;
    }
    uint32_t index = FUN_140142070(self, item);
    if (index != 0xFFFFFFFF) {
        uint32_t count = self->size;
        void** data = self->data;
        void* last = data[count - 1];
        data[index] = last;
        --self->size;
    }
}
}   // namespace f4m_140141840

// @f4 0x140141880
namespace f4m_140141880 {
struct BGSKeyword; // src: PDB 1.10.155
struct TESBoundObject; // src: PDB 1.10.155

struct BaseFormComponent // src: PDB 1.10.155
{
  void *vtable;
};

struct IKeywordFormBase // src: PDB 1.10.155
{
  void *vtable;
};

struct TESForm : BaseFormComponent // src: PDB 1.10.155
{
  void *sourceFiles; // 0x08
  unsigned int iFormFlags; // 0x10
  unsigned int iFormID; // 0x14
  unsigned short sInGameFormFlags; // 0x18
  unsigned char cFormType; // 0x1a
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase // src: PDB 1.10.155
{
  BGSKeyword **pKeywordsA; // 0x10
  unsigned int uiNumKeywords; // 0x18
};

struct BGSKeyword : TESForm // src: PDB 1.10.155
{
};

struct KeywordContainer // src: reasoned
{
  unsigned char pad[0x78];
  BGSKeywordForm keywordForm; // 0x78
};

struct TESBoundObject : TESForm // src: PDB 1.10.155
{
  unsigned char pad[0x198];
  KeywordContainer *keywordData; // 0x1b8
};

struct TBO_InstanceData // src: PDB 1.10.155
{
  void *vtable;
};

union ModData // src: PDB 1.10.155
{
  BGSKeyword *pform;
  unsigned __int64 raw;
};

struct BGSModPropertyMod // src: PDB 1.10.155 (BGSMod::Property::Mod)
{
  ModData Data; // 0x00
  unsigned int uiTarget : 11; // 0x08
  unsigned int eOp : 2;
  unsigned int eType : 3;
  short sStep; // 0x0c
};

typedef BGSKeywordForm *(*GetKeywordDataFn)(TBO_InstanceData *, const BGSModPropertyMod *, const TESBoundObject *, __int64);
typedef BGSKeywordForm *(*GetKeywordData1Fn)(TBO_InstanceData *);
typedef void (*InstanceFn)(TBO_InstanceData *);
typedef void (*CopyComponentFn)(BGSKeywordForm *, BaseFormComponent *);
typedef BGSKeyword *(*GetDefaultKeywordFn)(BGSKeywordForm *);

TESForm *FUN_1401414e0(const TESBoundObject *apObj);
void FUN_140141640(BGSKeywordForm *form);
void FUN_1401416e0(BGSKeywordForm *form, BGSKeyword *keyword);
void FUN_140141840(BGSKeywordForm *form, BGSKeyword *keyword);

// Adds or removes a keyword on the form's instance data. // src: PDB 1.10.155 (BGSKeywordForm::ModKeywords)
void FUN_140141880(TBO_InstanceData *arData, const BGSModPropertyMod *arMod, const TESBoundObject *apObj, __int64 acRank)
{
  BGSKeyword *pform = arMod->Data.pform;
  if (pform == nullptr || pform->cFormType != 4)
    return;

  void **getVtable = *(void ***)arData;
  BGSKeywordForm *keywords = ((GetKeywordDataFn)getVtable[1])(arData, arMod, apObj, acRank);
  if (keywords == nullptr)
  {
    if (arMod->eOp == 1)
      return;
    void **createVtable = *(void ***)arData;
    ((InstanceFn)createVtable[3])(arData);
    void **getVtable2 = *(void ***)arData;
    keywords = ((GetKeywordData1Fn)getVtable2[1])(arData);

    TESForm *source = FUN_1401414e0(apObj);
    if (source != nullptr)
    {
      void **formVtable = *(void ***)keywords;
      ((CopyComponentFn)formVtable[6])(keywords, source);
      if (apObj->cFormType == 45)
      {
        KeywordContainer *container = apObj->keywordData;
        if (container != nullptr)
        {
          for (unsigned int i = 0; i < container->keywordForm.uiNumKeywords; ++i)
          {
            BGSKeyword *keyword = container->keywordForm.pKeywordsA[i];
            if (keyword != nullptr)
              FUN_1401416e0(keywords, keyword);
          }
          BGSKeywordForm *keywordForm = &container->keywordForm;
          void **keywordVtable = *(void ***)keywordForm;
          BGSKeyword *defaultKeyword = ((GetDefaultKeywordFn)keywordVtable[7])(keywordForm);
          if (defaultKeyword != nullptr)
            FUN_1401416e0(keywords, defaultKeyword);
        }
      }
    }
  }

  if (keywords == nullptr)
    return;

  int op = static_cast<int>(arMod->eOp);
  switch (op)
  {
  case 0:
    FUN_140141640(keywords);
    // fall through
  case 2:
    FUN_1401416e0(keywords, pform);
    break;
  case 1:
    FUN_140141840(keywords, pform);
    break;
  }

  if (keywords->uiNumKeywords == 0)
  {
    void **deleteVtable = *(void ***)arData;
    ((InstanceFn)deleteVtable[2])(arData);
  }
}
}   // namespace f4m_140141880

// @f4 0x1401419f0
namespace f4m_1401419f0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401419f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401419f0

// @f4 0x140141a40
namespace f4m_140141a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140141a40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140141a40

// @f4 0x140141aa0
namespace f4m_140141aa0 {
void FUN_1401416e0(void* target, void* source);

int FUN_140141aa0(void*** handle, void* source)
{
    if (source != 0)
        FUN_1401416e0(**handle, source);
    return 1;
}
}   // namespace f4m_140141aa0

// @f4 0x140141ae0
namespace f4m_140141ae0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140141ae0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140141ae0

// @f4 0x140141b60
namespace f4m_140141b60 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140141b60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140141b60

// @f4 0x140141be0
namespace f4m_140141be0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140141be0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140141be0

// @f4 0x140141c70
namespace f4m_140141c70 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140141c70(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140141c70

// @f4 0x140141c90
namespace f4m_140141c90 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140141c90(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140141c90

// @f4 0x140141cc0
namespace f4m_140141cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140141cc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140141cc0

// @f4 0x140141d10
namespace f4m_140141d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140141d10(ManagedObject* const& object)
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
}   // namespace f4m_140141d10

// @f4 0x140141d90
namespace f4m_140141d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140141d90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140141d90

// @f4 0x140141de0
namespace f4m_140141de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140141de0(ManagedObject* const& object)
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
}   // namespace f4m_140141de0

// @f4 0x140141e40
namespace f4m_140141e40 {
// Forward declarations
struct BGSKeyword; // src: PDB 1.10.155

struct IKeywordFormBase // src: PDB 1.10.155
{
  void *vtable; // offset 0x8 in BGSKeywordForm (second base)
};

struct BGSKeywordForm // src: PDB 1.10.155
{
  void *vtable1; // offset 0x0 (BaseFormComponent vtable)
  void *vtable2; // offset 0x8 (IKeywordFormBase vtable)
  BGSKeyword **pKeywordsA; // offset 0x10
  unsigned int uiNumKeywords; // offset 0x18
};

struct FindKeywordFTor // src: PDB 1.10.155
{
  BGSKeyword *pKeyword; // offset 0x0
  int uiIndex; // offset 0x8
  unsigned int uiRunningIndex; // offset 0xc
};

void FUN_140141e40(BGSKeywordForm *form, FindKeywordFTor *arFunc)
{
  unsigned int idx = 0;
  if (form->uiNumKeywords > 0)
  {
    BGSKeyword *pKeyword = arFunc->pKeyword;
    unsigned int uiRunningIndex = arFunc->uiRunningIndex;
    do
    {
      int notFound = 1;
      if (form->pKeywordsA[idx] == pKeyword)
      {
        notFound = 0;
        arFunc->uiIndex = uiRunningIndex;
      }
      arFunc->uiRunningIndex = ++uiRunningIndex;
      if (notFound != 1)
        idx = form->uiNumKeywords;
      idx = idx + 1;
    }
    while (idx < form->uiNumKeywords);
  }
  const BGSKeyword *defaultKeyword = ((const BGSKeyword *(*)(BGSKeywordForm *))((void **)form->vtable1)[0x38 / 8])(form);
  if (defaultKeyword != nullptr)
  {
    if (defaultKeyword == arFunc->pKeyword)
      arFunc->uiIndex = arFunc->uiRunningIndex;
    ++arFunc->uiRunningIndex;
  }
}
}   // namespace f4m_140141e40

// @f4 0x140141eb0
namespace f4m_140141eb0 {
struct Visitor;
struct VisitedForm;
void FUN_1401416e0(Visitor* visitor, VisitedForm* form);

struct VisitorHolder {
    Visitor* visitor;
};

struct VisitContext {
    VisitorHolder* holder;
};

class FormGroup {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual VisitedForm* GetExtra();

    void FUN_140141eb0(VisitContext* context);

    uint64_t unk08;
    VisitedForm** forms;
    uint32_t count;
};

// Visits every form and the extra one.
void FormGroup::FUN_140141eb0(VisitContext* context) {
    for (uint32_t i = 0; i < count; ++i) {
        VisitedForm* form = forms[i];
        if (form) {
            FUN_1401416e0(context->holder->visitor, form);
        }
    }
    VisitedForm* extra = GetExtra();
    if (extra) {
        FUN_1401416e0(context->holder->visitor, extra);
    }
}
}   // namespace f4m_140141eb0

// @f4 0x140141f68
namespace f4m_140141f68 {
struct BGSKeywordFormPrimaryBase_140141f68 {
    virtual ~BGSKeywordFormPrimaryBase_140141f68();
};

struct BGSKeywordFormSecondaryBase_140141f68 {
    virtual ~BGSKeywordFormSecondaryBase_140141f68();
};

class BGSKeywordForm : public BGSKeywordFormPrimaryBase_140141f68, public BGSKeywordFormSecondaryBase_140141f68 {
public:
    // src: RTTI 0x140141f68
    virtual ~BGSKeywordForm();
};


template <class T>
void InstantiateVtable_140141f68() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140141f68<BGSKeywordForm>();
}   // namespace f4m_140141f68

// @f4 0x140141f80
namespace f4m_140141f80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140140f30(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140141f80(void* object, uint32_t flags)
{
    FUN_140140f30(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140141f80

// @f4 0x140141fe0
namespace f4m_140141fe0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* mgr, uint32_t* initFlag);
void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

class IKeywordFormBase {  // src: RTTI
public:
    virtual ~IKeywordFormBase() {}

    static void FreeData(void* ptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    }
};

IKeywordFormBase* FUN_140141fe0(IKeywordFormBase* self, uint32_t flags) {  // src: RTTI
    self->IKeywordFormBase::~IKeywordFormBase();
    if (flags & 1) {
        IKeywordFormBase::FreeData(self);
    }
    return self;
}
}   // namespace f4m_140141fe0
