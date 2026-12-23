// src/f4staging/f4blk_140210000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1402121a0
namespace f4m_1402121a0 {
// TESDataHandler::ForEachFormOfType<<lambda_cc0c30fc9b1ae766fd9f33bf5711b2fa>>
extern "C" void FUN_140224d00(void* aHandler, int aFormType, void* aFunctor);
// BGSListForm::ForEachInList<<lambda_251a9a0428dea41ea9ddd4e3921f872e>>
extern "C" void FUN_140225750(void* aList, void* aFunctor);

extern "C" unsigned __int64 DAT_1458cf080;

struct TESFormLike {
    void* vftable;
    void* sourceFiles;
    char pad_10[0xa];
    unsigned char formType;  // +0x1a
};

struct LambdaClosure {
    unsigned char* retVal;  // +0x0  the outer result flag
    void* container;        // +0x8  captured array/list container
};

struct FormFunctor {
    void* pElements;       // +0x0  first element of the form array
};

struct RetValFunctor {
    unsigned char* retVal;  // +0x0  local result slot
    void* context;         // +0x8  captured context pointer
};

// <lambda_251a9a0428dea41ea9ddd4e3921f872e>::operator()  // src: PC_PDB_2019 0x1402121a0
bool FUN_1402121a0(LambdaClosure* self, TESFormLike* aForm)
{
    if (aForm != nullptr)
    {
        int cFormType = aForm->formType;
        switch (cFormType)
        {
        case 4:
        {
            FormFunctor* container = (FormFunctor*)self->container;
            if (aForm != (TESFormLike*)container->pElements)
            {
                RetValFunctor functor;
                functor.retVal = reinterpret_cast<unsigned char*>(&aForm);
                functor.context = self->retVal;
                FUN_140224d00((void*)DAT_1458cf080, 0x8f, &functor);
            }
            break;
        }
        case 0x5e:
        {
            unsigned char localResult = 0;
            RetValFunctor functor;
            functor.retVal = &localResult;
            functor.context = self->container;
            FUN_140225750(aForm, &functor);
            *self->retVal |= localResult;
            break;
        }
        }
    }

    return *self->retVal == 0;
}
}   // namespace f4m_1402121a0

// @f4 0x140212270
namespace f4m_140212270 {
// src: reasoned (a form: flag bit 5 at 0x10 marks it deleted)
struct Form_140212270
{
    bool IsDeleted() const { return (flags >> 5) & 1; }

    uint8_t  unk00[0x10];
    uint32_t flags; // 0x10
};

// src: reasoned (the player data: the current form at 0xC10)
struct Player_140212270
{
    uint8_t         unk000[0xC10];
    Form_140212270* current; // 0xC10
};

Player_140212270* FUN_14006b2a0();
bool              FUN_1401f5a40(void* reference, Form_140212270* form);

// src: reasoned (the search: the form looked for, and where to record a hit)
struct Search_140212270
{
    int32_t FUN_140212270(void* reference);

    Form_140212270** form;  // 0x00
    bool*            found; // 0x08
};

// Records a hit when the reference matches the form (or any form, when it is the player's current one). Always continues.
int32_t Search_140212270::FUN_140212270(void* reference)
{
    if (*form && !(*form)->IsDeleted())
    {
        Player_140212270* player = FUN_14006b2a0();
        if (FUN_1401f5a40(reference, player->current == *form ? NULL : *form))
            *found = true;
    }
    return 1;
}
}   // namespace f4m_140212270

// @f4 0x140212650
namespace f4m_140212650 {
class BGSKeyword;
class TESObjectREFR;

struct BaseForm {
    void* vtable;
    void* field08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
};

class RefCountedPart {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
};

class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    void* vtable;
    void* field08;
    void* field10;
    void* field18;
    RefCountedPart refPart;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    void* fieldc8;
    void* fieldd0;
    void* fieldd8;
    BaseForm* baseForm;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

extern BGSKeyword* DAT_1458dffe8;
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
const uint32_t* FUN_140411410(TESObjectREFR* ref, uint32_t* handle);

// FUN_140212650: points out at the reference's linked reference, or at its own handle for one form type.
void FUN_140212650(TESObjectREFR* self, SmartPtr_14000ac90& out)
{
    if (self->baseForm->formType == 0x1f) {
        uint32_t handle;
        const uint32_t* h = FUN_140411410(self, &handle);
        ResolveHandle_14000ac90(h, out);
        return;
    }
    TESObjectREFR* linked = self->GetLinkedRef(DAT_1458dffe8);
    TESObjectREFR* old = out.ptr;
    if (old != linked) {
        if (linked) _InterlockedIncrement((long*)&linked->refPart.refCount);
        out.ptr = linked;
        if (old) {
            RefCountedPart* part = &old->refPart;
            if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
                part->DeleteThis();
        }
    }
}
}   // namespace f4m_140212650

// @f4 0x140212850
namespace f4m_140212850 {
class BGSKeyword;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 0x14014f2a0
class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

// src: PC_PDB_2019 0x140243fc0
template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    void* pArray;
    unsigned int uiSize;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class layout: arrayOfForms at +0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> arrayOfForms;
};

// src: PC_PDB_2019 (class layouts)
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    void* pPickupSound;
    void* pPutdownSound;
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int uiDescriptionID;
};

struct BGSConstructibleObjectData
{
    unsigned short usNumConstructed;
    unsigned short usWorkshopPriority;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    void* pRequiredItemA;                                  // +0x50
    void* Conditions;                                      // +0x58
    TESForm* pCreatedItem;                                 // +0x60
    BGSKeyword* pBenchKeyword;                             // +0x68
    BGSConstructibleObjectData Data;                       // +0x70
    BGSTypedKeywordValueArray<9> FilterKeywordA;           // +0x78
};

// The scatter table (BSTHashMap<unsigned int, unsigned int>); src: PC_PDB_2019 (callee names)
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pHeap;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, PreviousValueFunctor& arFunctor);

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    __forceinline void SetAt(Key akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

    __forceinline void Insert(const Key& akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>::Table
{
};

// The two created-item -> recipe maps the workshop builds (names unknown).
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_1436dbd80;
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_1436dbdb0;

// src: reasoned name (form type of BGSListForm)
const unsigned char kFormType_BGSListForm = 0x5e;

// <lambda_2d05d3c4a723e7b941bfcf93fc91bcfe>: compiled out of line at 0x140212a90.
struct lambda_2d05d3c4a723e7b941bfcf93fc91bcfe
{
    bool& scrappable;
    BGSConstructibleObject*& precipe;

    BSContainer::ForEachResult FUN_140212a90(TESForm* apForm) const;
};

// <lambda_9f4fa36a795b03867aa439c5b8cce08c> (by-reference capture of the filter keyword)
struct lambda_9f4fa36a795b03867aa439c5b8cce08c
{
    BGSKeyword* const& rpFilterKeyword;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140212850
BSContainer::ForEachResult lambda_9f4fa36a795b03867aa439c5b8cce08c::operator()(TESForm* apForm) const
{
    BGSConstructibleObject* precipe = static_cast<BGSConstructibleObject*>(apForm);
    if (precipe && !static_cast<bool>((precipe->iFormFlags >> 5) & 1))
    {
        TESForm* pCreatedItem = precipe->pCreatedItem;
        if (pCreatedItem)
        {
            bool scrappable = rpFilterKeyword ? precipe->FilterKeywordA.HasKeyword(rpFilterKeyword) : false;
            if (pCreatedItem->cFormType == kFormType_BGSListForm)
            {
                lambda_2d05d3c4a723e7b941bfcf93fc91bcfe kFunctor = { scrappable, precipe };
                BGSListForm* pList = static_cast<BGSListForm*>(pCreatedItem);
                for (TESForm* pForm : pList->arrayOfForms)
                {
                    if (kFunctor.FUN_140212a90(pForm) == BSContainer::kStop)
                        break;
                }
            }
            else if (scrappable)
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                DAT_1436dbd80.Insert(uiFormID, uiRecipeID);
            }
            else if (!TESContainer::ContainerCanHoldForm(pCreatedItem))
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                DAT_1436dbdb0.Insert(uiFormID, uiRecipeID);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140212850

// @f4 0x140212a90
namespace f4m_140212a90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern unsigned char DAT_1436dbd80[];
extern unsigned char DAT_1436dbdb0[];
extern void* DAT_1436dbda0;
extern void* DAT_1436dbdd0;
unsigned char FUN_1400345a0(void*, void*, int, void*, void*, void*);
void FUN_1400363d0(void*);
unsigned char FUN_14014f2a0(Object3*);
void FUN_141b107a0(void*, int, int);

int FUN_140212a90(Object* apArg1, Object3* apArg2)
{
    int tmp;
    int tmp2;
    int tmp3;
    char tmp4;
    unsigned __int64 value10 = (unsigned __int64)apArg2;
    if (apArg2 != 0)
    {
        if (apArg1->m0->m0 != 0)
        {
            Object5* value2 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value3 = apArg2->m14;
            tmp3 = value2->m14;
            FUN_141b107a0(&tmp2, value3, 0);
            int value4 = tmp2;
            if ((FUN_1400345a0(DAT_1436dbd80, DAT_1436dbda0, tmp2, &tmp, &tmp3, &tmp4)) != 0)
            {
                return 1;
            }
            do
            {
                FUN_1400363d0(DAT_1436dbd80);
            } while ((FUN_1400345a0(DAT_1436dbd80, DAT_1436dbda0, value4, &tmp, &tmp3, &tmp4)) == 0);
            return 1;
        }
        unsigned __int64 value9 = (unsigned __int64)apArg2;
        if (FUN_14014f2a0(apArg2) == 0)
        {
            Object5* value6 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value7 = apArg2->m14;
            tmp3 = value6->m14;
            FUN_141b107a0(&tmp2, value7, 0);
            int value8 = tmp2;
            if ((FUN_1400345a0(DAT_1436dbdb0, DAT_1436dbdd0, tmp2, &tmp, &tmp3, &tmp4)) == 0)
            {
                do
                {
                    FUN_1400363d0(DAT_1436dbdb0);
                } while ((FUN_1400345a0(DAT_1436dbdb0, DAT_1436dbdd0, value8, &tmp, &tmp3, &tmp4)) == 0);
            }
            value9 = value8;
        }
        value10 = value9;
    }
    return 1;
}
}   // namespace f4m_140212a90

// @f4 0x140212c30
namespace f4m_140212c30 {
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

struct RecipeMapEntry {
    unsigned int itemID;
    unsigned int recipeID;
    RecipeMapEntry* next;
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<
    unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>,
    8>> RecipeMapKernel;

struct RecipeMap {
    unsigned char allocatorState[12];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const RecipeMapEntry* endOfChain;
    unsigned char allocatorPadding[8];
    RecipeMapEntry* entries;

    void ResetFreeEntries() {
        freeCount = capacity;
        nextFree = capacity;
    }
};

extern "C" RecipeMap DAT_1436dbd78;
extern "C" RecipeMap DAT_1436dbda8;

namespace Workshop {
// src: PC_PDB_2019 0x140212c30
void ClearItemRecipeMaps() {
    RecipeMapEntry* entry = DAT_1436dbd78.entries;
    if (entry) {
        for (unsigned int remaining = DAT_1436dbd78.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        DAT_1436dbd78.capacity = 0;
    }
    DAT_1436dbd78.ResetFreeEntries();

    entry = DAT_1436dbda8.entries;
    if (entry) {
        for (unsigned int remaining = DAT_1436dbda8.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        DAT_1436dbda8.capacity = 0;
    }
    DAT_1436dbda8.ResetFreeEntries();
}
}
}   // namespace f4m_140212c30

// @f4 0x140212d50
namespace f4m_140212d50 {
struct Context_140212d50;

extern Context_140212d50* DAT_1458dfde8;

struct Filter_140212d50
{
    virtual void unk00();
    virtual bool Accepts(Context_140212d50* context, void* unk) throw(); // slot 1
};

struct Item_140212d50
{
    uint8_t          unk00[0x50];
    Filter_140212d50 filter; // 0x50
};

struct List_140212d50;

Item_140212d50** FUN_14024b470(List_140212d50* list) throw(); // reserves a slot

struct Collector_140212d50
{
    uint32_t FUN_140212d50(Item_140212d50* item);

    List_140212d50* list; // 0x00
};

// Adds the item to the list when its filter accepts the current context; always returns 1.
uint32_t Collector_140212d50::FUN_140212d50(Item_140212d50* item)
{
    if (DAT_1458dfde8 && item->filter.Accepts(DAT_1458dfde8, NULL))
    {
        Item_140212d50** slot = FUN_14024b470(list);
        if (slot)
        {
            *slot = item;
        }
    }
    return 1;
}
}   // namespace f4m_140212d50

// @f4 0x140212dc0
namespace f4m_140212dc0 {
void FUN_140227be0(void*, void*);

int FUN_140212dc0(void* apArg1, void* apArg2)
{
    FUN_140227be0(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140212dc0

// @f4 0x140212e10
namespace f4m_140212e10 {
struct Form;

struct Point3
{
    float x;
    float y;
    float z;
};

// Four floats on a 16-byte boundary, the last one unused.
union AlignedPoint
{
    __m128 quad;
    struct
    {
        float x;
        float y;
        float z;
        float w;
    } lanes;
};

// The interface the reference carries at +0x50.
struct KeywordHolder
{
    virtual ~KeywordHolder();
    virtual bool HasKeyword(Form* keyword, unsigned int data);
};

struct Reference
{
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
    KeywordHolder keywords;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    __m128 position;
};

extern Form* DAT_1458dfde8;

bool FUN_1401f4960(Reference* reference, void* filter);

// The state a search for the closest matching reference keeps between calls.
struct ClosestReferenceSearch
{
    const Point3* origin;
    float* closestDistanceSquared;
    void* filter;
    Reference** closest;

    int FUN_140212e10(Reference* reference);
};

// Keeps the reference if it carries the keyword, is closer than the closest so far and passes the filter.
int ClosestReferenceSearch::FUN_140212e10(Reference* reference)
{
    Form* keyword = DAT_1458dfde8;
    if (keyword && reference->keywords.HasKeyword(keyword, 0))
    {
        AlignedPoint point;
        point.lanes.x = origin->x;
        point.lanes.y = origin->y;
        point.lanes.z = origin->z;
        __m128 offset = _mm_sub_ps(reference->position, point.quad);
        offset = _mm_mul_ps(offset, offset);
        __m128 rest = _mm_shuffle_ps(offset, offset, 0x99);
        offset = _mm_add_ss(offset, rest);
        rest = _mm_shuffle_ps(rest, rest, 0x55);
        offset = _mm_add_ss(offset, rest);
        float distanceSquared = _mm_cvtss_f32(offset);
        if (!(distanceSquared >= *closestDistanceSquared) && FUN_1401f4960(reference, filter))
        {
            *closestDistanceSquared = distanceSquared;
            *closest = reference;
        }
    }
    return 1;
}
}   // namespace f4m_140212e10

// @f4 0x140212f10
namespace f4m_140212f10 {
struct PackageForm {
    void* GetLinked() const { return (flags & 1) ? 0 : linked; }

    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* linked;
};

void FUN_140227ca0(PackageForm* form, void* data);

struct MatchContext {
    PackageForm** target;
    void* data;
};

// Visitor: handles form when it links to the same thing as the target; always continues.
uint32_t FUN_140212f10(MatchContext* context, PackageForm* form) {
    if (form->GetLinked() == (*context->target)->GetLinked()) {
        FUN_140227ca0(form, context->data);
    }
    return 1;
}
}   // namespace f4m_140212f10

// @f4 0x140212f80
namespace f4m_140212f80 {
struct Arg;
struct Target;
void FUN_14021f130(Target* target);

struct Holder {
    Target* target;
};

// Handles the target when the flag is set; always continues.
int FUN_140212f80(Holder* holder, Arg* arg, int flag)
{
    if (flag)
        FUN_14021f130(holder->target);
    return 1;
}
}   // namespace f4m_140212f80

// @f4 0x140212fb0
namespace f4m_140212fb0 {
extern "C" {
void FUN_141b10930(void*);
void FUN_141b10bf0(void*);
void* FUN_1404011f0(void*);
void* FUN_1401a5f80();
void FUN_140224790(void*, void*);
void FUN_1403fbb00(void*, void*, void*, uint32_t, void*, void*, void*);
extern void* DAT_145aa4388;
}

struct ReadLockGuard {
    void* lock;
    ReadLockGuard(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLockGuard() { if (lock) FUN_141b10bf0(lock); }
};

struct FormBase {
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct InvItem {
    FormBase* object;
    void* stack;
};

struct InvArray {
    InvItem* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;

    bool empty() const { return size == 0; }
    InvItem* begin() const { return empty() ? 0 : data; }
    InvItem* end() const { return empty() ? 0 : data + size; }
};

struct InvList {
    uint8_t pad0[0x58];
    InvArray items;
    uint8_t pad70[0x8];
    uint64_t rwLock;
};

struct RefrObj {
    uint8_t pad0[0xe0];
    FormBase* baseObj;
    uint8_t padE8[0x10];
    InvList* invList;
};

struct ContainerClosure {
    void* scratch;
    FormBase*** foundPtr;
};

struct SmartPtrArg {
    void* ptr;
    SmartPtrArg() : ptr(0) {}
    SmartPtrArg(const SmartPtrArg& o) : ptr(o.ptr) {}
};

extern "C" void FUN_140212fb0(RefrObj* self) {
    if (self->baseObj->formType != 0x37) {
        return;
    }

    FormBase* found = 0;
    {
        FormBase** foundPtr = &found;
        InvList* inv = self->invList;
        if (inv) {
            ReadLockGuard guard(&inv->rwLock);
            InvItem* it = inv->items.begin();
            InvItem* end = inv->items.end();
            if (it != end) {
                FormBase* obj = it->object;
                if (obj && obj->formType == 0x32) {
                    *foundPtr = obj;
                }
            }
        } else {
            void* cont = FUN_1404011f0(self);
            if (cont) {
                void* scratch = FUN_1401a5f80();
                ContainerClosure closure;
                closure.scratch = scratch;
                closure.foundPtr = &foundPtr;
                FUN_140224790(cont, &closure);
            }
        }
    }

    if (found) {
        SmartPtrArg extra;
        FUN_1403fbb00(DAT_145aa4388, found, &extra, 1, 0, 0, 0);
    }
}
}   // namespace f4m_140212fb0
