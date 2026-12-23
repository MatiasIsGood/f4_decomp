// src/f4staging/f4blk_1402e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1402e8020
namespace f4m_1402e8020 {
struct Source_FUN_1402e8020 {
    virtual void Slot0();
    virtual bool Query(void* key, void* extra);
};

struct Target_FUN_1402e8020 {
        void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* slot58;
        void* unk60;
    void* key68;
};

struct Holder_FUN_1402e8020 {
        void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    Source_FUN_1402e8020 source;
};

extern void* DAT_145aa4388;

bool FUN_14072af80(void** slot, void* a, void* b);

bool FUN_1402e8020(Target_FUN_1402e8020* self, Holder_FUN_1402e8020* holder, bool enable) {
    bool found;
    if (holder) {
        found = holder->source.Query(self->key68, 0);
        if (found && self->slot58 && enable) {
            return FUN_14072af80(&self->slot58, DAT_145aa4388, DAT_145aa4388);
        }
    } else {
        found = false;
    }
    return found;
}
}   // namespace f4m_1402e8020

// @f4 0x1402e8090
namespace f4m_1402e8090 {
extern "C" void* DAT_145aa4388;
extern "C" bool  FUN_14072af80(void* field, void* a, void* b);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x58];
    void*   m_pField58;  // 0x58
};

// src: reasoned name
bool FUN_1402e8090(Self* self)
{
    if (self->m_pField58)
    {
        void* global = DAT_145aa4388;
        if (!FUN_14072af80(&self->m_pField58, global, global))
            return false;
    }

    return true;
}
}   // namespace f4m_1402e8090

// @f4 0x1402e80e0
namespace f4m_1402e80e0 {
struct Form;
struct CollectedForms;

struct LeveledEntry
{
    Form* form;
    uint32_t entryInfo;
};

struct LeveledEntries
{
    LeveledEntry* entries;
    size_t capacity;
    uint32_t count;

    LeveledEntry* Iterator(uint32_t index) const
    {
        LeveledEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

struct CollectionContext
{
    CollectedForms* result;
    uint32_t request;
};

struct FormCollection
{
    uint8_t formState[0x50];
    LeveledEntries* leveledEntries;

    void FUN_1402e80e0(CollectedForms* result, uint32_t request);
};

void FUN_140155450(CollectedForms* result);
uint32_t FUN_1402e8640(CollectionContext* context, Form* form, uint32_t entryInfo);

void FormCollection::FUN_1402e80e0(CollectedForms* result, uint32_t request)
{
    FUN_140155450(result);
    LeveledEntries* list = leveledEntries;
    CollectionContext context = { result, request };
    if (list)
    {
        LeveledEntry* current = list->Iterator(0);
        LeveledEntry* end = list->Iterator(list->count);
        for (; current != end; ++current)
        {
            if (!FUN_1402e8640(&context, current->form, current->entryInfo))
                break;
        }
    }
}
}   // namespace f4m_1402e80e0

// @f4 0x1402e8170
namespace f4m_1402e8170 {
extern "C" bool FUN_1403fc990(void* self);
extern "C" bool FUN_1402e81e0(void* self, void* a, void* b, uint8_t c);

struct Cls_1402e8170 {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

extern "C" bool FUN_1402e8170(void* self, Cls_1402e8170* obj, void* a, uint8_t b)
{
    if (FUN_1403fc990(obj)) {
        if (FUN_1402e81e0(self, obj->unk_f8, a, b)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402e8170

// @f4 0x1402e81e0
namespace f4m_1402e81e0 {
struct Node_1402e81e0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t unk18;                 
};

struct CallArgs_1402e81e0 {
    bool* flagArg;                  
    bool* result;                   
    void* value;                    
    Node_1402e81e0** node;          
    void** context;                 
};

void FUN_141b114b0(Node_1402e81e0* node);
void FUN_1402e93a0(CallArgs_1402e81e0* args, void* context);

bool FUN_1402e81e0(void* context, void* value, Node_1402e81e0* node, bool flag)
{
    bool result = true;
    Node_1402e81e0* activeNode = node;
    if (node != 0 && node->unk08 != 0) {
        FUN_141b114b0(activeNode);
        activeNode->unk18 = 0;
    }
    if (context != 0) {
        CallArgs_1402e81e0 args;
        args.flagArg = &flag;
        args.result = &result;
        args.value = value;
        args.node = &node;
        args.context = &context;
        FUN_1402e93a0(&args, context);
    }
    return result;
}
}   // namespace f4m_1402e81e0

// @f4 0x1402e8280
namespace f4m_1402e8280 {
template<class T0, class T1> struct BSTTuple {
    T0 first;
    T1 second;
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class TESBoundObject;

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int i;
        float f;
    };
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> RequiredItem;
typedef BSTTuple<TESBoundObject*, unsigned int> OwnedItem;

// BGSTypedFormValuePair::GetPairAtIndex
extern const RequiredItem* FUN_140155560(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apPairs, unsigned int auiIndex);

struct HasComponentClosure {
    unsigned int& uihas;
    TESForm*& prequireditem;
    unsigned int& uiscaledcount;
    bool& bhasit;
    unsigned int*& apiOutNeedsMore;
    HasComponentClosure(unsigned int& arHas, TESForm*& arItem, unsigned int& arCount, bool& arHasIt, unsigned int*& arNeedsMore)
        : uihas(arHas), prequireditem(arItem), uiscaledcount(arCount), bhasit(arHasIt), apiOutNeedsMore(arNeedsMore) {}
};

// BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSScrapArrayAllocator>::ForEach<lambda>
extern void FUN_1402e9080(const BSScrapArray<OwnedItem>* apArray, const HasComponentClosure& arFunctor);

class BGSConstructibleObject {
public:
    static bool RequiredItemArrayHasItem(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apRequiredItemA, unsigned int auiItemIndex,
                                         const BSScrapArray<OwnedItem>* apOutItemA, unsigned int* apiOutNeedsMore);
};

// src: PC_PDB_2019 0x1402e8280
bool BGSConstructibleObject::RequiredItemArrayHasItem(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apRequiredItemA,
                                                      unsigned int auiItemIndex, const BSScrapArray<OwnedItem>* apOutItemA,
                                                      unsigned int* apiOutNeedsMore) {
    TESForm* prequireditem;
    bool bhasit = true;
    const RequiredItem* ppair = FUN_140155560(apRequiredItemA, auiItemIndex);
    if (ppair) {
        prequireditem = ppair->first;
        unsigned int uirequiredcount = ppair->second.i;
        if (prequireditem && uirequiredcount) {
            if (apiOutNeedsMore)
                *apiOutNeedsMore = uirequiredcount;
            bhasit = false;
            if (apOutItemA) {
                if (prequireditem->cFormType == 8) {   // component
                    unsigned int uiscaledcount = uirequiredcount;
                    unsigned int uihas = 0;
                    FUN_1402e9080(apOutItemA, HasComponentClosure(uihas, prequireditem, uiscaledcount, bhasit, apiOutNeedsMore));
                    if (!bhasit && apiOutNeedsMore)
                        *apiOutNeedsMore = uiscaledcount - uihas;
                } else if (prequireditem->IsBoundObject()) {
                    unsigned int uiindex = 0xffffffff;
                    for (unsigned int i = 0; i < apOutItemA->size && uiindex == 0xffffffff; ++i) {
                        if (reinterpret_cast<TESBoundObject*>(prequireditem) == static_cast<const OwnedItem*>(apOutItemA->data)[i].first)
                            uiindex = i;
                    }
                    if (uiindex != 0xffffffff) {
                        unsigned int uihas = static_cast<const OwnedItem*>(apOutItemA->data)[uiindex].second;
                        if (uihas >= uirequiredcount) {
                            bhasit = true;
                            if (apiOutNeedsMore)
                                *apiOutNeedsMore = 0;
                        } else if (apiOutNeedsMore) {
                            *apiOutNeedsMore = uirequiredcount - uihas;
                        }
                    }
                }
            }
        }
    }
    return bhasit;
}
}   // namespace f4m_1402e8280

// @f4 0x1402e8400
namespace f4m_1402e8400 {
extern "C" bool FUN_1403fc990(void* self);
extern "C" bool FUN_1402e81e0(void* self, void* a, void* b, uint8_t c);

struct Cls_1402e8400 {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Cls_1402e8400_arg {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

extern "C" bool FUN_1402e8400(Cls_1402e8400* self, Cls_1402e8400_arg* arg, void* r8, uint8_t r9)
{
    void* rbp = self->unk50;
    if (FUN_1403fc990(arg)) {
        if (FUN_1402e81e0(rbp, arg->unk_f8, r8, r9)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402e8400

// @f4 0x1402e8480
namespace f4m_1402e8480 {
class BGSKeyword;
class BGSArtObject;
class BGSPerk;
class BGSSoundDescriptorForm;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class BGSLocalizedStringDL {
public:
    uint32_t uiID;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class TESCondition {
public:
    void* pHead;
};

template <int Type>
class BGSTypedKeywordValue {
public:
    unsigned short usKeywordIndex;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCur = 0) : pCur(apCur) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    T& operator*() const { return *pCur; }

    T* pCur;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() const { return iterator((this->size == 0) ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator((this->size == 0) ? 0 : static_cast<T*>(this->data) + this->size); }

    template <class Func>
    void ForEach(Func& aFunc) const {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            if (aFunc(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
};

class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm* apForm) const;

    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<unsigned int>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

class TESDataHandler {
public:
    void* pSingletonData[12];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* DAT_1458cf080;

class BGSConstructibleObject :
    public TESForm,
    public BGSPickupPutdownSounds,
    public TESDescription {
public:
    struct ConstructibleObjectData {
        uint16_t usNumConstructed;
        uint16_t usWorkbenchKeywordIndex;
    };

    static BGSConstructibleObject* FindRecipe(const TESForm* apForm);

    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    ConstructibleObjectData Data;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

struct FindRecipeFunctor {
    const TESForm* pForm;
    BGSConstructibleObject* pResult;

    BSContainer::ForEachResult operator()(TESForm* apEntry) {
        if (!apEntry) {
            return BSContainer::kContinue;
        }
        if (apEntry->cFormType == 0x8f) {
            BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apEntry);
            if (pRecipe->pCreatedItem == pForm) {
                pResult = pRecipe;
            } else if (pRecipe->pCreatedItem && pRecipe->pCreatedItem->cFormType == 0x5e) {
                if (static_cast<BGSListForm*>(pRecipe->pCreatedItem)->GetItemIndex(pForm) >= 0) {
                    pResult = pRecipe;
                }
            }
        }
        return pResult ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1402e8480
BGSConstructibleObject* BGSConstructibleObject::FindRecipe(const TESForm* apForm) {
    FindRecipeFunctor func = { apForm, 0 };
    DAT_1458cf080->pFormArrayA[143].ForEach(func);
    return func.pResult;
}
}   // namespace f4m_1402e8480

// @f4 0x1402e85b0
namespace f4m_1402e85b0 {
// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    // TESForm::SetInGameFormFlags(ushort,bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1401547a0(uint16_t flags, bool set);
};

// The lambda.  src: reasoned (a lambda's operator(), written as a functor)
struct SetFormFlagOne {
    uint32_t operator()(TESForm* form) const;
};

// Sets in-game flag 1 on the form.  src: reasoned
uint32_t SetFormFlagOne::operator()(TESForm* form) const
{
    if (form) {
        form->FUN_1401547a0(1, true);
    }
    return 1;
}
}   // namespace f4m_1402e85b0

// @f4 0x1402e85e0
namespace f4m_1402e85e0 {
// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    // TESForm::SetInGameFormFlags(ushort,bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1401547a0(uint16_t flags, bool set);
};

// The lambda's static thunk.  src: reasoned (a lambda's cdecl helper, written as a static function)
struct SetFormFlagOne {
    static uint32_t __cdecl Invoke(TESForm* form);
};

// Sets in-game flag 1 on the form.  src: reasoned
uint32_t __cdecl SetFormFlagOne::Invoke(TESForm* form)
{
    if (form) {
        form->FUN_1401547a0(1, true);
    }
    return 1;
}
}   // namespace f4m_1402e85e0

// @f4 0x1402e8640
namespace f4m_1402e8640 {
class NiAVObject;
class TESLeveledList;
class ValueArray;

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct ScrapArrayStorage
{
    BSScrapArrayAllocator allocator;
    uint32_t size;
};

struct ContainerItemExtra
{
    TESForm* pOwnerForm;
    union
    {
        void* pOwnerGlobal;
        int32_t iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

struct INSTANCE_FILTER
{
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    ScrapArrayStorage KeywordChanceA;
};

struct CALCED_OBJECT
{
    TESForm* pObject;
    const char* pOverrideName;
    int32_t iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

void FUN_141b10d00(void*);
void FUN_141b10fc0(void*);
void FUN_141b114b0(NiAVObject*);
void* FUN_14007e920(void*);
void FUN_14007e940(void*);
const CALCED_OBJECT& FUN_14015b460(CALCED_OBJECT*, const CALCED_OBJECT*);
void FUN_14015bdb0(TESLeveledList*, unsigned short, unsigned short, void*, int, bool, INSTANCE_FILTER*, const char*);
uint32_t FUN_140154f60(ValueArray*, const TESForm*);
void FUN_140155000(ValueArray*&, const TESForm*, uint32_t);

struct Lambda
{
    ValueArray** pArray;
    uint16_t level;

    BSContainer::ForEachResult FUN_1402e8640(TESForm* apForm, unsigned int auiValue) const;
};

BSContainer::ForEachResult Lambda::FUN_1402e8640(TESForm* apForm, unsigned int auiValue) const
{
    if (apForm->cFormType == 0x38)
    {
        ScrapArrayStorage calcedobjA;
        calcedobjA.allocator.heap = 0;
        calcedobjA.allocator.data = 0;
        calcedobjA.allocator.capacity = 0;
        FUN_141b10d00(&calcedobjA.size);

        FUN_14015bdb0(
            (TESLeveledList*)((uint8_t*)apForm + 0x68),
            level,
            (unsigned short)auiValue,
            &calcedobjA,
            0,
            false,
            0,
            0);

        CALCED_OBJECT* first = (CALCED_OBJECT*)calcedobjA.allocator.data;
        uint32_t count = calcedobjA.size;
        CALCED_OBJECT* current = count == 0 ? 0 : first;
        CALCED_OBJECT* end = count == 0
            ? 0
            : (CALCED_OBJECT*)((uint8_t*)first + (uintptr_t)count * 0x58);

        for (; current != end; current = (CALCED_OBJECT*)((uint8_t*)current + 0x58))
        {
            CALCED_OBJECT item;
            FUN_14007e920(&item.ItemExtra);
            item.InstanceFilter.uiLevelOverride = 0;
            item.InstanceFilter.cTierStartLevel = 0;
            item.InstanceFilter.cAltLevelsPerTier = 0;
            item.InstanceFilter.bEpic = false;
            item.InstanceFilter.KeywordChanceA.allocator.heap = 0;
            item.InstanceFilter.KeywordChanceA.allocator.data = 0;
            item.InstanceFilter.KeywordChanceA.allocator.capacity = 0;
            FUN_141b10d00(&item.InstanceFilter.KeywordChanceA.size);

            FUN_14015b460(&item, current);
            FUN_140155000(
                *pArray,
                item.pObject,
                FUN_140154f60(*pArray, item.pObject) + (uint32_t)item.iCount);

            if (item.InstanceFilter.KeywordChanceA.allocator.data != 0)
            {
                FUN_141b114b0((NiAVObject*)&item.InstanceFilter.KeywordChanceA.allocator);
                item.InstanceFilter.KeywordChanceA.size = 0;
            }
            FUN_141b10fc0(&item.InstanceFilter.KeywordChanceA.size);
            FUN_14007e940(&item.ItemExtra);
        }

        uint32_t cleanupCount = calcedobjA.size;
        CALCED_OBJECT* cleanupData = (CALCED_OBJECT*)calcedobjA.allocator.data;
        if (cleanupData != 0)
        {
            if (cleanupCount != 0)
            {
                uint8_t* cursor = (uint8_t*)cleanupData + 0x50;
                uintptr_t remaining = cleanupCount;
                do
                {
                    if (*(uint64_t*)(cursor - 0x10) != 0)
                    {
                        FUN_141b114b0((NiAVObject*)(cursor - 0x18));
                        *(uint32_t*)cursor = 0;
                    }
                    FUN_141b10fc0(cursor);
                    FUN_14007e940(cursor - 0x38);
                    cursor += 0x58;
                    --remaining;
                } while (remaining != 0);
            }
            FUN_141b114b0((NiAVObject*)&calcedobjA.allocator);
            calcedobjA.size = 0;
        }
        FUN_141b10fc0(&calcedobjA.size);
    }
    else
    {
        FUN_140155000(*pArray, apForm, (FUN_140154f60(*pArray, apForm)) + auiValue);
    }

    return BSContainer::Continue;
}
}   // namespace f4m_1402e8640

// @f4 0x1402e8a50
namespace f4m_1402e8a50 {
unsigned GetWorkshopComponentCount(bool flag, unsigned id);
bool FUN_1402e8810(void* owner, void* item, unsigned count, void* extra, uint64_t zero, void* other);

struct ComponentCheckClosure {
    bool* flag;
    bool* result;
    void* owner;
    void** extra;
    void** other;

    uint32_t FUN_1402e8a50(void* item, unsigned id);
};

uint32_t ComponentCheckClosure::FUN_1402e8a50(void* item, unsigned id) {
    unsigned count = GetWorkshopComponentCount(*flag, id);
    *result = FUN_1402e8810(owner, item, count, *extra, 0, *other) && *result;
    return 1;
}
}   // namespace f4m_1402e8a50

// @f4 0x1402e8b00
namespace f4m_1402e8b00 {
uint32_t FUN_140154f60(uint8_t *, uint8_t *);

int FUN_1402e8b00(uint64_t *a1,int64_t *a2)
{
    int64_t v1;
    int *v2;

    v1 = *a2;
    if ((v1 != 0) && (*(char *)(v1 + 0x1a) == '#')) {
        v2 = (int *)*a1;
        *v2 = *v2 + (FUN_140154f60(*(uint8_t **)(v1 + 0x158),*(uint8_t **)a1[1])) * (int)a2[1];
        if (*(uint32_t *)*a1 >= *(uint32_t *)a1[2]) {
            *(uint8_t *)a1[3] = 1;
            if (*(uint32_t **)a1[4] != (uint32_t *)0x0) {
                **(uint32_t **)a1[4] = 0;
            }
        }
    }
    return *(char *)a1[3] == '\0';
}
}   // namespace f4m_1402e8b00

// @f4 0x1402e8bb0
namespace f4m_1402e8bb0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e8bb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e8bb0

// @f4 0x1402e8c30
namespace f4m_1402e8c30 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e8c30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e8c30

// @f4 0x1402e8cb0
namespace f4m_1402e8cb0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e8cb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e8cb0

// @f4 0x1402e8d20
namespace f4m_1402e8d20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e8d20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402e8d20

// @f4 0x1402e8d70
namespace f4m_1402e8d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e8d70(ManagedObject* const& object)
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
}   // namespace f4m_1402e8d70

// @f4 0x1402e8df0
namespace f4m_1402e8df0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402e8df0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402e8df0

// @f4 0x1402e8e10
namespace f4m_1402e8e10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402e8e10(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402e8e10

// @f4 0x1402e8e80
namespace f4m_1402e8e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e8e80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402e8e80

// @f4 0x1402e8ed0
namespace f4m_1402e8ed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e8ed0(ManagedObject* const& object)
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
}   // namespace f4m_1402e8ed0

// @f4 0x1402e8f30
namespace f4m_1402e8f30 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1402e8f30: hash a 64-bit value with the supplied seed.
uint32_t FUN_1402e8f30(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402e8f30

// @f4 0x1402e8f50
namespace f4m_1402e8f50 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1402e8f50(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1402e8f50

// @f4 0x1402e8f70
namespace f4m_1402e8f70 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402e8f70(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402e8f70
