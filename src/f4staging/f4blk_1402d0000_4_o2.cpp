// src/f4staging/f4blk_1402d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"

// @f4 0x1402d43f0
namespace f4m_1402d43f0 {
struct SerializedValue;
struct StringValue;

struct StringValueDispatch
{
    void (*otherOperations[57])();
    uint32_t (*length)(StringValue* value);
    const char* (*text)(StringValue* value);
};

struct StringValue
{
    const StringValueDispatch* dispatch;
};

extern unsigned char* DAT_1458e2e80;

int FUN_1402d43f0(SerializedValue*, StringValue* value)
{
    size_t length = value->dispatch->length(value);
    const char* text = value->dispatch->text(value);

    const unsigned char stringTag = 9;
    *DAT_1458e2e80 = stringTag;
    ++DAT_1458e2e80;

    if (!length)
    {
        length = strlen(text);
    }
    memcpy_s(DAT_1458e2e80, length, text, length);
    DAT_1458e2e80 += length;
    return 1;
}
}   // namespace f4m_1402d43f0

// @f4 0x1402d44b0
namespace f4m_1402d44b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402d44b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402d44b0

// @f4 0x1402d4540
namespace f4m_1402d4540 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402d4540(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402d4540

// @f4 0x1402d4560
namespace f4m_1402d4560 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402d4560(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402d4560

// @f4 0x1402d4590
namespace f4m_1402d4590 {
// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];
// `vftable' of BSTArrayBase::IAllocatorFunctor  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c496c8[];

struct TESFile;  // src: PDB 1.10.155

// BSFixedStringCS  // src: PDB 1.10.155
struct BSFixedStringCS
{
    const char* pString;
};

// BGSLocalizedString  // src: PDB 1.10.155
struct BGSLocalizedString
{
    BSFixedStringCS StringData;
};

// BaseFormComponent  // src: PDB 1.10.155
struct BaseFormComponent
{
    void* __vftable;
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void* __vftable;
};

// BGSKeywordForm : BaseFormComponent, IKeywordFormBase  // src: PDB 1.10.155
struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase
{
    void** pKeywordsA;
    uint32_t uiNumKeywords;
};

// BGSInstanceNamingRules::RuleData  // src: PDB 1.10.155
struct RuleData
{
    BGSLocalizedString strText;             // 0x00
    BGSKeywordForm KeywordList;             // 0x08
    float fCompareVal;                      // 0x28
    uint8_t ucPropertyBridgeArrayIndex;     // 0x2c
    uint8_t ucOperator;                     // 0x2d
    uint16_t usIndex;                       // 0x2e
    bool bRevert;                           // 0x30
};

// BGSInstanceNamingRules::RuleSet : BSTArray<RuleData,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RuleSetFunctor
{
    const void* vftable;
    BSTArrayHeapAllocator* allocator;
};

// BGSLocalizedString::BGSLocalizedString  // src: PDB 1.10.155
void FUN_1401b2cf0(void* self);
// BGSKeywordForm::BGSKeywordForm  // src: PDB 1.10.155
void FUN_140140f00(void* self);
// BGSLocalizedString::LoadChunk  // src: PDB 1.10.155
void FUN_1401b30b0(void* self, TESFile& file);

// BSTArray<BGSInstanceNamingRules::RuleData,BSTArrayHeapAllocator>::Add<TESFile &>  // src: PDB 1.10.155
uint32_t FUN_1402d4590(RuleSet* rules, TESFile& file)
{
    RuleSetFunctor functor;
    functor.vftable = DAT_142c4a948;
    functor.allocator = rules;

    uint32_t index = rules->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), rules->capacity,
        sizeof(RuleData));
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        RuleData* pData = static_cast<RuleData*>(rules->data) + index;
        if (pData != nullptr)
        {
            FUN_1401b2cf0(&pData->strText);
            FUN_140140f00(&pData->KeywordList);
            pData->ucPropertyBridgeArrayIndex = 0xFF;
            pData->ucOperator = 0;
            pData->usIndex = 0x2710;
            pData->bRevert = false;
            pData->fCompareVal = 0.0f;
            FUN_1401b30b0(&pData->strText, file);
        }
    }
    return index;
}
}   // namespace f4m_1402d4590

// @f4 0x1402d4900
namespace f4m_1402d4900 {
class BGSKeyword;

// A string handle that is copied through the string pool.  // src: PDB 1.10.155
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);   // 0x141b42850

    BSStringPool::Entry* pData;   // 0x00
};

// A localized string, as the rule text of a naming rule.  // src: PDB 1.10.155
struct BGSLocalizedString
{
    BSFixedStringCS StringData;   // 0x00
};

// The keyword list a naming rule tests.  // src: PDB 1.10.155
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    // A keyword form is copied through the component's own virtual copy.  // src: reasoned
    BGSKeywordForm& operator=(const BGSKeywordForm& arOther)
    {
        CopyComponent(&const_cast<BGSKeywordForm&>(arOther));
        return *this;
    }

    BGSKeyword** pKeywordsA;       // 0x10
    unsigned int uiNumKeywords;    // 0x18
};

// The naming rules of a form: per rule a text, its keywords and the value it compares.  // src: PDB 1.10.155
class BGSInstanceNamingRules
{
public:
    class RuleData
    {
    public:
        BGSLocalizedString strText;               // 0x00
        BGSKeywordForm KeywordList;               // 0x08
        float fCompareVal;                        // 0x28
        uint8_t ucPropertyBridgeArrayIndex;       // 0x2c
        uint8_t ucOperator;                       // 0x2d
        uint16_t usIndex;                         // 0x2e
        bool bRevert;                             // 0x30
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// Copies every rule into the destination array, growing it only when its buffer is too small.
// src: PC_PDB_2019 0x1402d4900
template <>
template <>
bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::CopyTo<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>(BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BGSInstanceNamingRules::RuleData& rItem : *this)
        {
            arDestArray[uiIndex++] = rItem;
        }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BGSInstanceNamingRules::RuleData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BGSInstanceNamingRules::RuleData& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                {
                    arDestArray[uiIndex++] = rItem;
                }
                else
                {
                    arDestArray.Add(rItem);
                }
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402d4900

// @f4 0x1402d4ab0
namespace f4m_1402d4ab0 {
struct ClipEntry
{
    uint64_t clipHandle;
    void* controllerVtable;
    uint64_t controllerState;
    uint64_t controllerFlags;
    uint64_t controllerData;
    uint32_t clipFlags;
    bool looping;
    bool enabled;
    uint16_t priority;
    bool inserted;
};

struct ClipArray
{
    ClipEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct ClipCollector;
int FUN_1402d3ad0(ClipCollector* collector, const ClipEntry& entry);

int FUN_1402d4ab0(const ClipArray& clips, ClipCollector* collector)
{
    ClipEntry* end = 0;
    ClipEntry* entry = end;
    if (clips.count)
    {
        entry = clips.entries;
        end = entry + clips.count;
    }

    int result = 1;
    for (; entry != end; ++entry)
    {
        const int visitResult = FUN_1402d3ad0(collector, *entry);
        result = visitResult;
        if (visitResult != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402d4ab0

// @f4 0x1402d4b20
namespace f4m_1402d4b20 {
struct Event;
struct EventHandle
{
    Event** event;
};

struct EventGroup
{
    virtual void DispatchSlot0();
    virtual void DispatchSlot1();
    virtual void DispatchSlot2();
    virtual void DispatchSlot3();
    virtual void Visit(Event* event);

    void* listeners;
    uint32_t listenerCount;
    uint32_t listenerCapacity;
    void* pendingAdds;
    void* pendingRemovals;
    uint32_t dispatchDepth;
};

struct EventGroupEntry
{
    uint64_t groupId;
    EventGroup group;
};

struct EventGroups
{
    EventGroupEntry* entries;
    void* allocator;
    uint32_t count;

    EventGroupEntry* GetIterator(uint32_t index, uint32_t length)
    {
        EventGroupEntry* iterator = 0;
        if (length)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t FUN_1402d4b20(const EventHandle& event);
};

uint32_t EventGroups::FUN_1402d4b20(const EventHandle& event)
{
    const uint32_t length = count;
    EventGroupEntry* begin = GetIterator(0, length);
    EventGroupEntry* end = GetIterator(length, length);
    for (; begin != end; ++begin)
    {
        begin->group.Visit(*event.event);
    }
    return 1;
}
}   // namespace f4m_1402d4b20

// @f4 0x1402d4ba0
namespace f4m_1402d4ba0 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t FUN_1402d37f0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1402d4ba0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1402d4ba0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_1402d37f0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402d4ba0

// @f4 0x1402d4c10
namespace f4m_1402d4c10 {
class FUN_1402d3310Target;

extern "C" void FUN_1402d3310(void* object, void* element);

class ObjectArray
{
public:
    uint32_t FUN_1402d4c10(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::FUN_1402d4c10(ObjectArray* target)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            FUN_1402d3310(*(void**)target, item);
    }
    return 1;
}
}   // namespace f4m_1402d4c10

// @f4 0x1402d4c70
namespace f4m_1402d4c70 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t FUN_1402d3ef0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1402d4c70(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1402d4c70(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_1402d3ef0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402d4c70

// @f4 0x1402d4ce0
namespace f4m_1402d4ce0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1402d3de0(void* context, void* item);

void FUN_1402d4ce0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1402d3de0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1402d4ce0

// @f4 0x1402d4d50
namespace f4m_1402d4d50 {
// The game's shared instance-name buffer cursor.  src: PC_PDB_2019 0x1402d4d50
extern char* DAT_1458e2e80;

// A keyword's editor string, reached through the keyword's vftable.
// src: PC_PDB_2019 0x1402d4d50
class BGSKeyword
{
public:
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual void unused07() = 0;
    virtual void unused08() = 0;
    virtual void unused09() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual void unused27() = 0;
    virtual void unused28() = 0;
    virtual void unused29() = 0;
    virtual void unused30() = 0;
    virtual void unused31() = 0;
    virtual void unused32() = 0;
    virtual void unused33() = 0;
    virtual void unused34() = 0;
    virtual void unused35() = 0;
    virtual void unused36() = 0;
    virtual void unused37() = 0;
    virtual void unused38() = 0;
    virtual void unused39() = 0;
    virtual void unused40() = 0;
    virtual void unused41() = 0;
    virtual void unused42() = 0;
    virtual void unused43() = 0;
    virtual void unused44() = 0;
    virtual void unused45() = 0;
    virtual void unused46() = 0;
    virtual void unused47() = 0;
    virtual void unused48() = 0;
    virtual void unused49() = 0;
    virtual void unused50() = 0;
    virtual void unused51() = 0;
    virtual void unused52() = 0;
    virtual void unused53() = 0;
    virtual void unused54() = 0;
    virtual void unused55() = 0;
    virtual void unused56() = 0;
    virtual uint32_t GetEditorIDLength() const = 0;
    virtual const char* GetEditorID() const = 0;
};

// The callback inlined into ForEachKeyword: append one keyword's editor ID,
// separated by a tab, to the shared name buffer.  src: PC_PDB_2019 0x1402d4d50
struct lambda_58078e5e59719004ea5cd80b37c8b5b2
{
    void operator()(BGSKeyword* keyword) const
    {
        size_t length = keyword->GetEditorIDLength();
        const char* text = keyword->GetEditorID();
        *DAT_1458e2e80 = 9;
        ++DAT_1458e2e80;
        if (length == 0)
        {
            length = static_cast<size_t>(-1);
            while (text[++length])
                ;
        }
        memcpy_s(DAT_1458e2e80, length, text, length);
        DAT_1458e2e80 += length;
    }
};

// A form that owns keywords.  src: PC_PDB_2019 0x1402d4d50
class BGSKeywordForm
{
public:
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual BGSKeyword* GetFallbackKeyword() const = 0;

    template <class T> void ForEachKeyword(const T& arFunc) const;

    void* reserved08;
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x1402d4d50
template <> void BGSKeywordForm::ForEachKeyword<lambda_58078e5e59719004ea5cd80b37c8b5b2>(const lambda_58078e5e59719004ea5cd80b37c8b5b2& arFunc) const
{
    for (uint32_t i = 0; i < uiNumKeywords; ++i)
        arFunc(pKeywordsA[i]);
    BGSKeyword* fallback = GetFallbackKeyword();
    if (fallback)
        arFunc(fallback);
}
}   // namespace f4m_1402d4d50

// @f4 0x1402d4e60
namespace f4m_1402d4e60 {
struct Context_1402d4e60 {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    uint64_t field08;   
    void** elements;    
    uint32_t count;     
};

struct Matcher_1402d4e60 {
    virtual void unk00();
    virtual bool unk08(void* element, void* arg);
};

struct MatcherHolder_1402d4e60 {
    uint64_t unk00;                 
    Matcher_1402d4e60 iface;        
};

struct CallbackState_1402d4e60 {
    bool* flag;                          
    MatcherHolder_1402d4e60** matcher;   
    void** arg;                          
};

void FUN_1402d4e60(Context_1402d4e60* context, CallbackState_1402d4e60* state)
{
    for (uint32_t i = 0; i < context->count; ++i)
    {
        void* element = context->elements[i];
        *state->flag = (*state->matcher)->iface.unk08(element, *state->arg);
        if (!*state->flag)
            i = context->count;
    }

    void* remaining = context->unk38();
    if (remaining != 0)
        *state->flag = (*state->matcher)->iface.unk08(remaining, *state->arg);
}
}   // namespace f4m_1402d4e60
