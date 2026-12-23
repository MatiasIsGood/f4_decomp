// src/f4staging/f4blk_1405e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x1405e8140
namespace f4m_1405e8140 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSBaseAlias;
void FUN_14056bc80(BGSBaseAlias* self, BGSBaseAlias* alias);

class BGSBaseAlias
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual BGSBaseAlias* GetLinkedAlias();

    bool LinksToAlias() const { return ((flags >> 20) & 1) != 0; }
    void LinkToAlias(BGSBaseAlias* alias);
    void UpdateLinkedAliases() const;

    void* owner;
    uint32_t aliasID;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// The per-alias step of TESQuest's alias linking: link each alias that wants it, then refresh its linked aliases.
struct LinkQuestAliasesFunctor_1405e8140
{
    BSContainer::ForEachResult operator()(BGSBaseAlias* alias) const
    {
        if (alias)
        {
            if (alias->LinksToAlias())
            {
                BGSBaseAlias* linked = alias->GetLinkedAlias();
                if (linked)
                    FUN_14056bc80(alias, linked);
            }
            alias->UpdateLinkedAliases();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1405e7eb0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<LinkQuestAliasesFunctor_1405e8140>(const LinkQuestAliasesFunctor_1405e8140& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e8140

// @f4 0x1405e81e0
namespace f4m_1405e81e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    int m10;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* FUN_14000ab60(void*, void*);
void* FUN_1405e32d0(void*, int);

int FUN_1405e81e0(Object* apArg1, Object4* apArg2)
{
    Object3* tmp;
    int tmp2;
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        if ((apArg1->m0 & 0x80000000) != 0)
        {
            value2 = &apArg1->m8;
        }
        else
        {
            value2 = apArg1->m8;
        }
    }
    void* value4;
    if (apArg1->m10 == 0)
    {
        value4 = 0;
    }
    else
    {
        void* value3;
        if ((apArg1->m0 & 0x80000000) != 0)
        {
            value3 = &apArg1->m8;
        }
        else
        {
            value3 = apArg1->m8;
        }
        value4 = (uint8_t*)value3 + ((unsigned __int64)(unsigned int)apArg1->m10) * 4;
    }
    Object2* value15 = (Object2*)value2;
    if ((void*)value2 != (void*)value4)
    {
        Object2* cur = (Object2*)value2;
        void* value14;
        do
        {
            tmp2 = cur->m0;
            tmp = 0;
            FUN_14000ab60(&tmp2, &tmp);
            value14 = tmp;
            if (tmp != 0)
            {
                Object5* value9 = (Object5*)tmp;
                FUN_1405e32d0(apArg2->m0, tmp->m14);
                Object6* sub = (Object6*)&value9->m20;
                long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result3 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value14 = value9;
            }
            cur = (Object2*)((uint8_t*)cur + 0x4);
        } while (((void*)(cur)) != (void*)value4);
        value15 = cur;
    }
    return 1;
}
}   // namespace f4m_1405e81e0

// @f4 0x1405e82b0
namespace f4m_1405e82b0 {
struct Item {
    uint8_t pad0[0x28];
    uint8_t flags;
    uint8_t pad29[0x8f];
    uint32_t value;
};

struct Context {
    uint8_t pad0[0x1e0];
    uint32_t count;
};

struct Group {
    Item** items;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

extern Context* DAT_1458d0898;

void FUN_14058ce60(Item* item);

int FUN_1405e82b0(Group* self)
{
    Item** it = 0;
    if (self->count != 0) {
        it = self->items;
    }
    Item** end = 0;
    if (self->count != 0) {
        end = self->items + self->count;
    }
    for (; it != end; ++it) {
        Item* item = *it;
        if (item && (item->flags & 1)) {
            Context* ctx = DAT_1458d0898;
            if (ctx->count <= 0 || ((uint8_t)(item->value >> 8) & 1)) {
                FUN_14058ce60(item);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405e82b0

// @f4 0x1405e8320
namespace f4m_1405e8320 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool FUN_140cdc660(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* DAT_145a73360;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        FUN_140cdc660(DAT_145a73360, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 FUN_1405e8320(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::FUN_1405e8320(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e8320

// @f4 0x1405e83e0
namespace f4m_1405e83e0 {
// src: PC_PDB_2019 0x1405e83e0
// Shared/TESForms/Character/TESQuest.cpp
//
// BSTArray<TESTopic*,BSTArrayHeapAllocator>::ForEach<lambda>: walks the
// quest's topic array and releases and deletes every topic.

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESForm;

class TESTopic;

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* form);
};

class TESForm
{
public:
    virtual ~TESForm();
};

class TESTopic : public TESForm
{
public:
    uint8_t unk08[0x38];  // 0x08
    void* unk40;          // 0x40
};

extern TESDataHandler* DAT_1458cf080;

struct Releaser
{
    BSContainer::ForEachResult operator()(TESTopic* pTopic) const
    {
        if (pTopic)
        {
            DAT_1458cf080->ReleaseForm(pTopic);
            pTopic->unk40 = 0;
            delete pTopic;
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class TopicArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T** begin() const { return empty() ? 0 : (T**)data; }
    T** end() const { return empty() ? 0 : (T**)data + size; }
};

BSContainer::ForEachResult FUN_1405e83e0(TopicArray<TESTopic> const* apArray, Releaser const& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    TESTopic** pBegin = apArray->begin();
    TESTopic** pEnd = apArray->end();
    for (; pBegin != pEnd; ++pBegin)
    {
        eResult = arFunctor(*pBegin);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e83e0

// @f4 0x1405e8470
namespace f4m_1405e8470 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool FUN_140cdc660(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* DAT_145a73360;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        FUN_140cdc660(DAT_145a73360, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 FUN_1405e8470(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::FUN_1405e8470(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e8470

// @f4 0x1405e8670
namespace f4m_1405e8670 {
struct Item;
struct Context;

uint32_t FUN_1405f02a0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1405e8670(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405f02a0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405e8670

// @f4 0x1405e86e0
namespace f4m_1405e86e0 {
extern "C" void FUN_1406197a0(void* item);

class ItemArray
{
public:
    uint32_t FUN_1405e86e0();

    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1405e86e0()
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
        FUN_1406197a0(*element);
    return 1;
}
}   // namespace f4m_1405e86e0

// @f4 0x1405e8740
namespace f4m_1405e8740 {
struct ListedItem
{
    uint8_t unk00[0x28];
    uint8_t flags;

    void FUN_14058d820(void* target);
};

struct ItemVisitor
{
    void* unk00;
    void* target;
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ListedItem** begin()
    {
        ListedItem** first = 0;
        if (size)
            first = static_cast<ListedItem**>(data);
        return first;
    }
    ListedItem** end()
    {
        ListedItem** last = 0;
        if (size)
            last = static_cast<ListedItem**>(data) + size;
        return last;
    }

    int FUN_1405e8740(const ItemVisitor& visitor);
};

int ItemArray::FUN_1405e8740(const ItemVisitor& visitor)
{
    for (ListedItem* item : *this)
    {
        if (item && (item->flags & 1))
            item->FUN_14058d820(visitor.target);
    }
    return 1;
}
}   // namespace f4m_1405e8740

// @f4 0x1405e87b0
namespace f4m_1405e87b0 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class BGSDialogueBranch;
struct DIALOGUE_DATA {
    uint8_t flags;
    uint8_t type;
    uint16_t subtype;
};
class TESTopic {
public:
    uint8_t storage[0x30];
    DIALOGUE_DATA data;
    uint32_t priorityAndJournalIndex;
    BGSDialogueBranch* ownerBranch;
};

enum DIALOGUE_SUBTYPE : int;
class TESQuest {
public:
    class ContainsDialogueOfSubtypeFunctor {
    public:
        TESTopic* pResult;
        BGSDialogueBranch* pBranch;
        DIALOGUE_SUBTYPE eSubtype;

        BSContainer::ForEachResult operator()(TESTopic* topic)
        {
            if ((!pBranch || topic->ownerBranch == pBranch) && topic->data.subtype == eSubtype)
                pResult = topic;
            return pResult ? BSContainer::Stop : BSContainer::Continue;
        }
    };
};


template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template<class F> BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1405e87b0
template<class T, class Allocator> template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach(TESQuest::ContainsDialogueOfSubtypeFunctor&);
}   // namespace f4m_1405e87b0

// @f4 0x1405e8820
namespace f4m_1405e8820 {
class TESTopic
{
public:
    uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
    uint16_t unknown30;
    uint16_t usKeywordMode;
    uint32_t unknown34;
    void* pOwnerQuest;
    uint64_t unknown40;
    void* pKeyword;
};

enum ForEachResult { kStop, kContinue };

struct ContainsKeywordDialogueFunctor
{
    TESTopic* found;
    void* keyword;
    void* quest;

    ForEachResult operator()(TESTopic* const& apTopic)
    {
        TESTopic* topic = apTopic;
        if (!quest || topic->pOwnerQuest == quest) {
            switch (topic->usKeywordMode) {
            case 0:
                if (keyword == topic->pKeyword)
                    found = topic;
                break;
            case 2:
                if (keyword == nullptr)
                    found = topic;
                break;
            }
        }
        return found ? kStop : kContinue;
    }
};

class TESTopicArray
{
public:
    class iterator
    {
    public:
        iterator(TESTopic** apEntry) : entry(apEntry) {}
        TESTopic*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        TESTopic** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult FUN_1405e8820(ContainsKeywordDialogueFunctor& functor) const;

    TESTopic** data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x1405e8820 (BSTArray<TESTopic*>::ForEach<ContainsKeywordDialogueFunctor>; placeholder name)
ForEachResult TESTopicArray::FUN_1405e8820(ContainsKeywordDialogueFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1405e8820

// @f4 0x1405e88a0
namespace f4m_1405e88a0 {
struct Item;
struct Context;

uint32_t FUN_1405dd970(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1405e88a0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405dd970(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405e88a0

// @f4 0x1405e8990
namespace f4m_1405e8990 {
struct Item {
    uint8_t pad[0xb8];
    uint8_t flags;
};

struct List {
    Item** data;
    uint64_t capacity;
    uint32_t size;

    Item** begin() const
    {
        Item** p = 0;
        if (size)
            p = data;
        return p;
    }
    Item** end() const
    {
        Item** p = 0;
        if (size)
            p = data + size;
        return p;
    }
};

void FUN_14058da70(Item* item, uint8_t flag);

int FUN_1405e8990(List* list, const uint8_t* flag)
{
    Item** it = list->begin();
    Item** last = list->end();
    for (; it != last; ++it) {
        Item* item = *it;
        if (item) {
            uint8_t f = *flag;
            if (!f || (item->flags & 1))
                FUN_14058da70(item, f);
        }
    }
    return 1;
}
}   // namespace f4m_1405e8990

// @f4 0x1405e8a00
namespace f4m_1405e8a00 {
struct Node {
    uint8_t unk00[0xb0];
    Node* parent;    // +0xb0
    uint32_t flags;  // +0xb8

    bool FUN_1402c21f0();
    void FUN_14058eed0();

    // One level of the recursive flag lookup: ask the parent, else read bit 5.
    bool IsFlagSet() {
        if (parent)
            return parent->FUN_1402c21f0();
        return (flags >> 5) & 1;
    }
};

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    Node** begin() {
        Node** first = 0;
        if (size)
            first = static_cast<Node**>(data);
        return first;
    }
    Node** end() {
        Node** last = 0;
        if (size)
            last = static_cast<Node**>(data) + size;
        return last;
    }

    int FUN_1405e8a00();
};

int NodeArray::FUN_1405e8a00() {
    for (Node* node : *this) {
        if (node && node->IsFlagSet())
            node->FUN_14058eed0();
    }
    return 1;
}
}   // namespace f4m_1405e8a00

// @f4 0x1405e8a80
namespace f4m_1405e8a80 {
namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSScene
{
public:
    void RestartActiveActionForAlias(unsigned int aiAliasID);

    uint8_t  unk00[0x28];   // 0x00
    uint8_t  ucFlags28;     // 0x28
};

class TESQuest
{
public:
    class RestartSceneActionsOnForcedAliasRefFunctor
    {
    public:
        unsigned int iAliasID;  // 0x00
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;
    uint32_t  size;

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor& functor)
{
    T* iter = 0;
    if (size)
        iter = static_cast<T*>(allocator.data);
    T* end = 0;
    if (size)
        end = static_cast<T*>(allocator.data) + size;
    while (iter != end)
    {
        T pScene = *iter;
        if (pScene && (pScene->ucFlags28 & 1))
            pScene->RestartActiveActionForAlias(functor.iAliasID);
        ++iter;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult
BSTArray<BGSScene*, BSTArrayHeapAllocator>::ForEach<TESQuest::RestartSceneActionsOnForcedAliasRefFunctor>(
    TESQuest::RestartSceneActionsOnForcedAliasRefFunctor& functor);
}   // namespace f4m_1405e8a80

// @f4 0x1405e8af0
namespace f4m_1405e8af0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class name).  Reasoned field: how many menus hold the game in menu mode.
class UI {
public:
    bool GameIsPaused() const { return uiMenuModeCounter > 0; }

    uint8_t unk00[0x1e0];
    unsigned int uiMenuModeCounter;
};

extern UI* DAT_1458d0898;   // UI::pinstanceS

namespace TESAudio {
    bool QRadioCategoryPaused();
}

// src: PC_PDB_2019 (class and member names).  Reasoned flags.
class BGSScene {
public:
    enum {
        kFlag_RunInMenuMode = 1 << 8
    };

    void RunScene();

    bool IsActive() const { return (cActiveFlags & 1) != 0; }
    bool RunsInMenuMode() const { return ((uiFlags >> 8) & 1) != 0; }

    uint8_t unk00[0x28];
    uint8_t cActiveFlags;
    uint8_t unk29[0xb8 - 0x29];
    unsigned int uiFlags;
};

class TESQuest {
public:
    // src: PC_PDB_2019 (class and field names)
    class RunActiveSceneFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSScene* apScene)
        {
            if (apScene && apScene->IsActive()) {
                if (!DAT_1458d0898->GameIsPaused() ||
                    (apScene->RunsInMenuMode() && !TESAudio::QRadioCategoryPaused())) {
                    apScene->RunScene();
                }
            }
            return BSContainer::Continue;
        }

        TESQuest* pQuest;
    };
};

// src: PC_PDB_2019 0x1405e8af0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSScene*, BSTArrayHeapAllocator>::ForEach(TESQuest::RunActiveSceneFunctor&);
}   // namespace f4m_1405e8af0

// @f4 0x1405e8be0
namespace f4m_1405e8be0 {
// src: modding community (form header and reference counting)
struct TESFileArray;
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    T* get() const { return object; }

private:
    T* object;
};


// src: reasoned name for the owner of a resolved reference
class ScopedAliasedRef {
public:
    explicit ScopedAliasedRef(TESObjectREFR* ref) : object(ref) {}
    ~ScopedAliasedRef()
    {
        if (object)
            object->DecRef();
    }

    TESObjectREFR* get() const { return object; }

private:
    TESObjectREFR* object;
};

// src: PC_PDB_2019 0x14000ab60
class HandleManager;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t bits;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& ref) throw();
};

// src: PC_PDB_2019 0x1405e8be0 (quest fields and handle array types)
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* GetData() const { return static_cast<T*>(data); }
};

template <class T, unsigned InlineCount>
struct BSTSmallArray {
    uint32_t capacity;
    union {
        T* heapData;
        uint32_t inlineData[InlineCount];
    };
    BSTArrayBase elements;

    const T* GetData() const
    {
        return (capacity & 0x80000000u) ? reinterpret_cast<const T*>(inlineData) : heapData;
    }
};

// src: reasoned names for the quest's preceding subobjects
class BGSStoryManagerTreeForm : public TESForm {
    void* storyManagerData;
};

class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

struct AliasedLocationMap {
    void* allocator;
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const void* sentinel;
    void* allocation;
    void* entries;
};

struct FindAliasedRef;
class BGSQuestInstanceText;
class BGSBaseAlias;
class TESFile;

struct QuestFileOffset {
    TESFile* file;
    uint32_t offset;
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<QuestFileOffset> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    AliasedLocationMap pAliasedLocMap;
    BSTArray<BSTSmallArray<ObjectRefHandle, 1> > hAliasedHandlesA;

    template <class Callback>
    void ForEachAliasedRef(const Callback& arFunc) const;
};

// src: reasoned name for the predicate that records a matching form ID
struct FindAliasedRef {
    bool* found;
    uint32_t formID;

    bool operator()(const TESObjectREFR* ref) const
    {
        if (ref && ref->iFormID == formID)
            *found = true;
        return !*found;
    }
};

// src: PC_PDB_2019 0x1405e8be0
template <>
void TESQuest::ForEachAliasedRef(const FindAliasedRef& arFunc) const
{
    uint32_t handleIndex = 0;
    int keepGoing = 1;
    for (uint32_t aliasIndex = 0; aliasIndex < pAliasesA.size && keepGoing == 1; ++aliasIndex) {
        const BSTSmallArray<ObjectRefHandle, 1>* handles = &hAliasedHandlesA.GetData()[aliasIndex];
        handleIndex = 0;
        for (; handleIndex < handles->elements.size && keepGoing == 1; ++handleIndex) {
            const ObjectRefHandle* data = (handles->capacity & 0x80000000u)
                                              ? reinterpret_cast<const ObjectRefHandle*>(handles->inlineData)
                                              : handles->heapData;
            TESObjectREFR* object;
            {
                NiPointer<TESObjectREFR> lookup;
                ObjectRefHandle handle = data[handleIndex];
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, lookup);
                object = lookup.get();
            }
            ScopedAliasedRef ref(object);
            keepGoing = arFunc(ref.get());
        }
    }
}
}   // namespace f4m_1405e8be0

// @f4 0x1405e8e30
namespace f4m_1405e8e30 {
// src: PC_PDB_2019 0x1405e8e30
// void TESQuest::ForEachAliasedRef<lambda>(const lambda& arFunc) const (Shared/TESForms/Character/TESQuest.cpp): hands
// every reference filled into every alias of the quest to the functor until it asks to stop. This instance's lambda
// looks whether a reference also fills some alias other than a given one. Alias IDs are handed over by value.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
struct ObjectRefHandle
{
    ObjectRefHandle(const ObjectRefHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    bool operator==(const ObjectRefHandle& aRhs) const { return uiHandle == aRhs.uiHandle; }

    uint32_t uiHandle;   // 00
};

// src: PC_PDB_2019 (BGSBaseAlias, reduced)
class BGSBaseAlias
{
public:
    void* pVTable;            // 00
    void* pAliasNamePad;      // 08
    void* pOwningQuest;       // 10
    uint32_t uiAliasID;       // 18
};

// src: PC_PDB_2019 (BSTArray<T*, BSTArrayHeapAllocator>, reduced)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* const& operator[](uint32_t i) const { return ((T**)data)[i]; }
};

// src: PC_PDB_2019 (BSTSmallArray<ObjectRefHandle,1>)
struct HandleSmallArray
{
    const ObjectRefHandle* GetData() const { return bLocal ? (const ObjectRefHandle*)Local : pHeap; }
    const ObjectRefHandle& operator[](uint32_t i) const { return GetData()[i]; }

    uint32_t uiCapacity : 31;   // 00
    uint32_t bLocal : 1;
    union
    {
        ObjectRefHandle* pHeap;
        char Local[sizeof(ObjectRefHandle)];
    };                          // 08
    uint32_t uiSize;            // 10
};

// src: PC_PDB_2019 (BSTArray<BSTSmallArray<ObjectRefHandle,1>, BSTArrayHeapAllocator>, reduced)
struct HandleArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const HandleSmallArray& operator[](uint32_t i) const { return ((HandleSmallArray*)data)[i]; }
};

// src: PC_PDB_2019 (TESQuest, reduced to the alias arrays)
class TESQuest
{
public:
    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;

    char unk00[0x70];
    PointerArray<BGSBaseAlias> pAliasesA;   // 70
    char unk88[0xb8 - 0x88];
    HandleArrayArray hAliasedHandlesA;      // b8
};

template <class F>
void TESQuest::ForEachAliasedRef(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < pAliasesA.size && eResult == BSContainer::kContinue; ++i)
    {
        uint32_t uiAliasID = pAliasesA[i]->uiAliasID;
        const HandleSmallArray& rHandles = hAliasedHandlesA[i];
        for (uint32_t j = 0; j < rHandles.uiSize && eResult == BSContainer::kContinue; ++j)
            eResult = arFunc(uiAliasID, rHandles[j]);
    }
}

// The lambda: is the reference also in an alias other than the given one?
struct IsRefInOtherAliasFunctor
{
    BSContainer::ForEachResult operator()(uint32_t auiAliasID, ObjectRefHandle ahRef) const
    {
        if (auiAliasID != pAlias->uiAliasID)
            rbFound = (hRef == ahRef);
        return rbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbFound;                  // 00
    ObjectRefHandle hRef;           // 08
    const BGSBaseAlias* pAlias;     // 10
};

template void TESQuest::ForEachAliasedRef<IsRefInOtherAliasFunctor>(const IsRefInOtherAliasFunctor& arFunc) const;
}   // namespace f4m_1405e8e30

// @f4 0x1405e8ef0
namespace f4m_1405e8ef0 {
// Walks a list of entries and, for each entry, every handle in its matching handle list, until the visitor stops.

namespace BSContainer
{
    // src: PC_PDB_2019 (enum name)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore
{
public:
    // src: PC_PDB_2019 0x141b11be0
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT> > {
};

struct UnkEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
};

struct UnkOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<UnkEntry*, BSTArrayHeapAllocator> entries;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    BSTArray<BSTSmallArray<uint32_t, 2>, BSTArrayHeapAllocator> handleLists;
};

struct UnkVisitor;

BSContainer::ForEachResult FUN_1405e3f70(UnkVisitor* visitor, uint32_t id, uint32_t* handle);

void FUN_1405e8ef0(UnkOwner* owner, UnkVisitor* visitor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < owner->entries.size && result == BSContainer::kContinue; ++i) {
        uint32_t id = static_cast<UnkEntry**>(owner->entries.data)[i]->id;
        BSTSmallArray<uint32_t, 2>& handles = static_cast<BSTSmallArray<uint32_t, 2>*>(owner->handleLists.data)[i];
        for (uint32_t j = 0; j < handles.size && result == BSContainer::kContinue; ++j) {
            uint32_t handle = handles[j];
            result = FUN_1405e3f70(visitor, id, &handle);
        }
    }
}
}   // namespace f4m_1405e8ef0

// @f4 0x1405e8fc0
namespace f4m_1405e8fc0 {
class TESObjectREFR;
class BGSQuestInstanceText;
class TESFile;
class BGSLocation;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// BSUntypedPointerHandle<21, 5>: BSUntypedPointerHandle_21_5.h has the layout only. The game's handle has a user-declared
// copy constructor: a copy of it stays a load of its own (the layout alone would let the copy fold into its use), which
// is what the by-value handle of the functor below is in the game's code. It compares with operator==.
template <int V0, int V1> class BSUntypedPointerHandle;

template <> class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& a_rhs) : iBits(a_rhs.iBits) {}
    bool operator==(const BSUntypedPointerHandle& a_rhs) const { return iBits == a_rhs.iBits; }

    unsigned int iBits;   // 0x0
};

// BSPointerHandle<T0, T1>: BSPointerHandle.h has the layout only
template <class T0, class T1> class BSPointerHandle : public T1
{
};

// BSTArray<T, Allocator>: BSTArray_inst.h has the layout only; these are the two accessors this unit inlines
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return ((T*)this->data)[auiIndex]; }
    uint32_t GetSize() const { return this->size; }
};

// BSTSmallArrayHeapAllocator<Size>: BSTSmallArrayHeapAllocator_4.h has the bytes only. The top bit of the first word is
// set while the elements live in the buffer behind it, and clear while they live in a heap block.
template <uint32_t Size>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t unk00 : 31;
    uint32_t bUsingBuffer : 1;
    union
    {
        void* pHeapData;
        char Buffer[Size];
    };
};

// BSTSmallArray<T, N> (not in include/ yet): a BSTArray whose first N elements need no heap block
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* Data() const { return this->bUsingBuffer ? (T*)this->Buffer : (T*)this->pHeapData; }
    T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
    uint32_t GetSize() const { return this->size; }
};

// BSTTuple<T0, T1> (not in include/ yet): a pair
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

// BSTDefaultScatterTable<T0, T1> (TESForm.h declares it; not defined in include/ yet): no state of its own so far
template <class T0, class T1>
struct BSTDefaultScatterTable
{
};

// BSTHashMap<T0, T1, T2> (TESForm.h declares it; not defined in include/ yet): 0x30 bytes, layout not known yet
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

class TESQuest;

// BGSBaseAlias (not in include/ yet): BGSRefAlias::BGSRefAlias(TESQuest*, uint32_t) builds on its constructor
// 0x14056b810, which stores the string at 0x8, the quest at 0x10 and the alias ID at 0x18
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString unk08;   // 0x8
    TESQuest* unk10;       // 0x10
    unsigned int uiAliasID;   // 0x18
};

// BGSStoryManagerTreeForm (not in include/ yet): TESForm with one more field, which its constructor 0x140123fe0 zeroes
class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int unk20;
};

// TESFullName (not in include/ yet): BaseFormComponent with the name; its constructor 0x1400524a0 builds a
// BGSLocalizedString (8 bytes) at 0x8
class TESFullName : public BaseFormComponent
{
public:
    void* unk08;
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;                                               // 0x38
    unsigned int uiCurrentInstanceID;                                                                                  // 0x50
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;                                     // 0x58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;                                                          // 0x70
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;                                     // 0x88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // 0xB8

    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;
};

// The lambda TESQuest::GetFormIDAliasID (0x1405dd160) hands over: the alias ID to fill in, and the handle to find
struct lambda_cd9b20f196e5f2c63879ee1fb0f985d7
{
    unsigned int* puiAliasID;
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* phRef;

    BSContainer::ForEachResult operator()(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
};

inline BSContainer::ForEachResult lambda_cd9b20f196e5f2c63879ee1fb0f985d7::operator()(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const
{
    if (ahRef == *phRef) {
        *puiAliasID = auiAliasID;
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1405e8fc0
template <class F>
void TESQuest::ForEachAliasedRef(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t uiAlias = 0; uiAlias < pAliasesA.GetSize() && eResult == BSContainer::kContinue; uiAlias++) {
        // Q14: the alias ID is read before the handles of the alias are bound, as the compiled order shows
        uint32_t uiAliasID = pAliasesA[uiAlias]->uiAliasID;
        const BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>& handles = hAliasedHandlesA[uiAlias];
        for (uint32_t uiRef = 0; uiRef < handles.GetSize() && eResult == BSContainer::kContinue; uiRef++)
            eResult = arFunc(uiAliasID, handles[uiRef]);
    }
}

template void TESQuest::ForEachAliasedRef<lambda_cd9b20f196e5f2c63879ee1fb0f985d7>(const lambda_cd9b20f196e5f2c63879ee1fb0f985d7&) const;
}   // namespace f4m_1405e8fc0
