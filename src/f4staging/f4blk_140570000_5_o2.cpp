// src/f4staging/f4blk_140570000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>

// @f4 0x140575170
namespace f4m_140575170 {
__int64 FUN_140480130();
__int64 FUN_14008f820(__int64);
__int64 FUN_14008f850(__int64, int);
bool FUN_140148850(__int64, int);
__int64 FUN_140148890(__int64, int);
static __forceinline bool Cond_1(uint8_t* p)
{
    return p == 0 || p[0x1a] != 0x2d;
}

unsigned int FUN_140575170(__int64 arRef)
{
    uint8_t* p = *(uint8_t**)((uint8_t*)arRef + 0xe0);
    if (p[0x1a] != 0x2d)
        return *(uint32_t*)(p + 0x14);
    if ((uint8_t)FUN_140480130() != 0)
    {
        p = (uint8_t*)FUN_14008f820(*(__int64*)((uint8_t*)arRef + 0x100));
        if (p != 0 && FUN_140148850((__int64)(p + 0x68), 7))
            p = (uint8_t*)FUN_14008f850(*(__int64*)((uint8_t*)arRef + 0x100), 7);
    }
    while (p != 0 && FUN_140148850((__int64)(p + 0x68), 7))
    {
        p = (uint8_t*)FUN_140148890((__int64)(p + 0x68), 7);
        if (Cond_1(p))
            return 0;
    }
    return p != 0 ? *(uint32_t*)(p + 0x14) : 0;
}
}   // namespace f4m_140575170

// @f4 0x1405752e0
namespace f4m_1405752e0 {
struct Entry {
    void* key;
    uint32_t value;
};

struct Table {
    uint8_t pad0[0x20];
    Entry* entries;
    uint8_t pad28[0x8];
    uint32_t count;
};

bool FUN_1405752e0(Table* table, void* key)
{
    bool found = false;
    Entry* it = table->count == 0 ? nullptr : table->entries;
    Entry* end = table->count == 0 ? nullptr : table->entries + table->count;
    while (it != end) {
        if (it->key == key) {
            it->value = *(uint32_t*)((char*)key + 0x30);
            found = true;
            break;
        }
        ++it;
    }
    return found;
}
}   // namespace f4m_1405752e0

// @f4 0x140575330
namespace f4m_140575330 {
class TESQuest;

// src: PDB 1.10.155 (class BGSBaseAlias: vtable, members at their offsets)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    uint32_t uiAliasID;           // 0x18
    uint32_t uiFlags;             // 0x1C
};

// src: PDB 1.10.155 (class BGSQuestInstanceText: nested StringData, iterator stand-in, members)
class BGSQuestInstanceText
{
public:
    struct StringData
    {
        uint32_t uiAliasID;          // 0x00
        uint32_t uiFullNameFormID;   // 0x04
    };

    struct StringDataIterator
    {
        ~StringDataIterator() {}
        StringData* pCurrent;
    };

    void UpdateValueForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);
    void AddAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);
    static uint32_t GetFullNameFormIDForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);

    uint32_t uiID;                                                // 0x00
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;     // 0x08
};

// src: PC_PDB_2019 0x140575330
void BGSQuestInstanceText::UpdateValueForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest)
{
    if (!apQuest)
        return;
    if (!(static_cast<uint8_t>(apAlias->uiFlags >> 8) & 1))
        return;

    uint32_t uiAliasID = apAlias->uiAliasID;
    StringData* pEntry = 0;
    StringDataIterator it;
    it.pCurrent = 0;
    if (StringDataA.size != 0)
        it.pCurrent = static_cast<StringData*>(StringDataA.data);
    StringData* pFound = it.pCurrent;
    StringData* pEnd = StringDataA.size == 0 ? 0 : static_cast<StringData*>(StringDataA.data) + StringDataA.size;
    for (; it.pCurrent != pEnd; ++it.pCurrent, ++pFound)
    {
        if (it.pCurrent->uiAliasID == uiAliasID)
        {
            pEntry = pFound;
            break;
        }
    }
    if (pEntry)
        pEntry->uiFullNameFormID = GetFullNameFormIDForAlias(apAlias, apQuest);
    else
        AddAlias(apAlias, apQuest);
}
}   // namespace f4m_140575330

// @f4 0x1405753c0
namespace f4m_1405753c0 {
struct Record_1405753c0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    unsigned short value;
    unsigned char flags;
};

// src: reasoned - assigns the record's 16-bit value and flag byte.
void SetRecordValueAndFlags(Record_1405753c0* record, unsigned short value, unsigned char flags)
{
    record->value = value;
    record->flags = flags;
}
}   // namespace f4m_1405753c0

// @f4 0x1405753d0
namespace f4m_1405753d0 {
struct SaveBuffer;
struct SaveContext;

struct RecordHeader {
    uint32_t recordId;
    unsigned char recordData[0x34];
    uint16_t version;
    uint8_t flags;
};

extern "C" {
    void FUN_1405dd850(SaveBuffer*, SaveContext*, uint16_t, uint8_t);
    void FUN_140575430(SaveContext*, SaveBuffer*, uint32_t);
}

void FUN_1405753d0(const RecordHeader* record, SaveBuffer* buffer, SaveContext* context)
{
    if (buffer) {
        FUN_1405dd850(buffer, context, record->version, record->flags);
        FUN_140575430(context, buffer, record->recordId);
    }
}
}   // namespace f4m_1405753d0

// @f4 0x140575430
namespace f4m_140575430 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern uint32_t DAT_1438cce00;

extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(void* manager, uint32_t* state) throw();
void* FUN_1405dd5f0(void* object, uint32_t arg) throw();

struct ScopedMemoryContext_140575430
{
    explicit ScopedMemoryContext_140575430(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140575430() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Request_140575430
{
    Request_140575430(void* source) throw() : source(source), resolved(0), buffer(0), count(0) {}
    ~Request_140575430() throw()
    {
        void* memory = buffer;
        if (memory)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
        }
    }

    void* source;
    void* resolved;
    void* buffer;
    uint32_t count;
};

struct Owner_140575430
{
    void FUN_140575b40(Request_140575430* request) throw();
    void FUN_140575430(void* source, uint32_t arg) throw();
};

void Owner_140575430::FUN_140575430(void* source, uint32_t arg) throw()
{
    ScopedMemoryContext_140575430 scope(0x6c);
    Request_140575430 request(source);
    if (source)
        request.resolved = FUN_1405dd5f0(source, arg);
    FUN_140575b40(&request);
}
}   // namespace f4m_140575430

// @f4 0x1405754f0
namespace f4m_1405754f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1405754f0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405754f0

// @f4 0x140575520
namespace f4m_140575520 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140575520(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140575520

// @f4 0x140575560
namespace f4m_140575560 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140575560(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140575560

// @f4 0x1405755e0
namespace f4m_1405755e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405755e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405755e0

// @f4 0x140575670
namespace f4m_140575670 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140575670(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140575670

// @f4 0x140575690
namespace f4m_140575690 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140575690(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140575690

// @f4 0x140575700
namespace f4m_140575700 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140575700(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140575700

// @f4 0x140575750
namespace f4m_140575750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140575750(ManagedObject* const& object)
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
}   // namespace f4m_140575750

// @f4 0x140575810
namespace f4m_140575810 {
struct Item;
struct Context;

uint32_t FUN_140576330(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140575810(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140576330(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140575810

// @f4 0x140575880
namespace f4m_140575880 {
struct Item;
struct Context;

uint32_t FUN_140576400(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140575880(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140576400(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140575880

// @f4 0x1405758f0
namespace f4m_1405758f0 {
struct Pair_1405758f0
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
};

struct PairList_1405758f0
{
    Pair_1405758f0* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Pair_1405758f0* begin() { return size == 0 ? 0 : data; }
    Pair_1405758f0* end() { return size == 0 ? 0 : data + size; }
};

struct Request_1405758f0
{
    uint32_t key;               // 0x00
    char pad04[4];
    void* result;               // 0x08

    int Visit(const Pair_1405758f0* pair);
};

void* FUN_140152c90(uint32_t value) throw();

inline int Request_1405758f0::Visit(const Pair_1405758f0* pair)
{
    int status = 1;
    if (pair->key == key)
    {
        result = FUN_140152c90(pair->value);
        status = 0;
    }
    return status;
}

int FUN_1405758f0(PairList_1405758f0* list, Request_1405758f0* request)
{
    Pair_1405758f0* it = list->begin();
    int result = 1;
    Pair_1405758f0* last = list->end();
    for (; it != last; ++it)
    {
        result = request->Visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405758f0

// @f4 0x140575ae0
namespace f4m_140575ae0 {
class TESGlobal : public TESForm
{
};

struct ScriptReader;

bool FUN_140d06bc0(ScriptReader* a_reader, unsigned int* a_formID);
TESForm* FUN_140152c90(unsigned int a_formID);

// Reads a form ID and looks the form up as a global variable; returns whether the read succeeded.
bool FUN_140575ae0(ScriptReader* a_reader, TESGlobal** a_global)
{
	unsigned int formID = 0;
	bool result = FUN_140d06bc0(a_reader, &formID);
	*a_global = dynamic_cast<TESGlobal*>(FUN_140152c90(formID));
	return result;
}
}   // namespace f4m_140575ae0

// @f4 0x140575b40
namespace f4m_140575b40 {
// ReplaceTagsWithText<InstanceDataParserFunc> (src: PC_PDB_2019 0x140575b40): copies the text into a scrap buffer, then rebuilds
// it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member capitalizes
// the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as it is.
// The body is the one of its sibling instance ReplaceTagsWithText<EffectItemReplaceTagsFunc> (0x14006da50).
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=, InstanceDataParserFunc::operator())
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140576270 (its operator(), defined in the game's BGSQuestInstanceText.cpp)
struct InstanceDataParserFunc
{
    const char* operator()(const char* apTag, const char* apMember, const char* apLabel);
};

template <class ReplaceFunc>
void ReplaceTagsWithText(BSString& aInOutText, ReplaceFunc& arReplaceFunc);

template <>
void ReplaceTagsWithText<InstanceDataParserFunc>(BSString& aInOutText, InstanceDataParserFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace f4m_140575b40

// @f4 0x140575e70
namespace f4m_140575e70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140575e70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140575e70

// @f4 0x140575e90
namespace f4m_140575e90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140575e90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140575e90

// @f4 0x140575f30
namespace f4m_140575f30 {
uint64_t FUN_1405dd5f0(uint64_t, uint64_t);

int64_t * FUN_140575f30(int64_t *argument1,int64_t argument2,uint32_t argument3)



{

  int64_t value1;

  

  *argument1 = argument2;

  argument1[1] = 0;

  argument1[2] = 0;

  *(uint32_t *)(argument1 + 3) = 0;

  if (*argument1 != 0) {

    value1 = FUN_1405dd5f0((uint64_t)(*argument1),(uint64_t)(argument3));

    argument1[1] = value1;

  }

  return argument1;

}
}   // namespace f4m_140575f30

// @f4 0x140575fe0
namespace f4m_140575fe0 {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140575fe0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceText_GlobalValueDataArray::FUN_140575fe0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140575fe0
