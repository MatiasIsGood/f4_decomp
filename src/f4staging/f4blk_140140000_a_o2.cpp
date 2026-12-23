// src/f4staging/f4blk_140140000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <cstdint>
#include "TESForm.h"
#include <string.h>

// @f4 0x14014a0d0
namespace f4m_14014a0d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESFaction: its flags at 0x58)
class TESFaction
{
public:
    bool IsFlag2Set() const { return ((uiFlags >> 2) & 1) != 0; }

    char cTESFaction[0x58];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (FACTION_RANK, 16 bytes)
struct FACTION_RANK
{
    TESFaction* pFaction;
    signed char cRank;
};

enum PC_FACTION_FLAG
{
};

// src: PC_PDB_2019 (TESActorBaseData, 104 bytes: FactionsA at 0x50)
class TESActorBaseData
{
public:
    void SetPCFactionFlags(PC_FACTION_FLAG aeflag);

    void* pVTable;
    char cData[0x48];
    BSTArray<FACTION_RANK> FactionsA;
};

// src: PC_PDB_2019 (TESActorBase: its TESActorBaseData at 0x68)
class TESActorBase
{
public:
    char cTESActorBase[0x68];
    TESActorBaseData kActorBaseData;
};

// src: PC_PDB_2019 (Actor::GetActorBase)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

extern Actor* DAT_145aa4388;   // the player

// The faction flag setters of TESActorBaseData.cpp, by PC_FACTION_FLAG.
void FUN_14014a4e0(TESFaction* apFaction);
void FUN_14014a4c0(TESFaction* apFaction);
void FUN_14014a500(TESFaction* apFaction);

// The rank the actor base data has in the faction: -1 when it is listed with no rank, -2 when it is not listed (a faction
// with flag 2 never counts).
inline signed char GetFactionRank(const TESActorBaseData& arData, const TESFaction* apFaction)
{
    for (BSTArray<FACTION_RANK>::const_iterator it = arData.FactionsA.begin(), itEnd = arData.FactionsA.end(); it != itEnd; ++it)
    {
        if (apFaction == it->pFaction && !it->pFaction->IsFlag2Set())
            return it->cRank;
    }
    return -2;
}

// Sets a faction flag on each faction of the actor base, except those the player is listed in with no rank.
// src: PC_PDB_2019 0x14014a0d0
void TESActorBaseData::SetPCFactionFlags(PC_FACTION_FLAG aeflag)
{
    void (*pSetFlag)(TESFaction*) = 0;
    switch (aeflag)
    {
    case 0:
        pSetFlag = &FUN_14014a4e0;
        break;
    case 1:
        pSetFlag = &FUN_14014a4c0;
        break;
    case 2:
        pSetFlag = &FUN_14014a500;
        break;
    }
    if (pSetFlag)
    {
        for (BSTArray<FACTION_RANK>::const_iterator it = FactionsA.begin(), itEnd = FactionsA.end(); it != itEnd; ++it)
        {
            TESFaction* pFaction = it->pFaction;
            if (pFaction && GetFactionRank(DAT_145aa4388->GetActorBase()->kActorBaseData, pFaction) != -1)
                pSetFlag(it->pFaction);
        }
    }
}
}   // namespace f4m_14014a0d0

// @f4 0x14014a1e0
namespace f4m_14014a1e0 {
struct Entry_14014a1e0 {
    uint64_t key;
    int8_t value;
    char pad[7];
};

struct Table_14014a1e0 {
    char pad[0x50];
    Entry_14014a1e0* data;
    uint32_t capacity;
    uint32_t pad2;
    uint32_t size;
};

bool FUN_14014a1e0(Table_14014a1e0* self, uint64_t key)
{
    Entry_14014a1e0* last = 0;
    Entry_14014a1e0* it = last;
    uint32_t n = self->size;
    if (n != 0) {
        it = self->data;
        last = it + n;
    }
    bool found = false;
    for (; it != last; ++it) {
        if (key == it->key) {
            found = it->value > -1;
            break;
        }
    }
    return found;
}
}   // namespace f4m_14014a1e0

// @f4 0x14014a230
namespace f4m_14014a230 {
// The thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t DAT_146a8c9c0; }

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// The object whose field is cleared.  src: reasoned name
struct GuardObject {
    uint8_t m_pad00[0x50];
    void* m_pField50;      // +0x50
    uint8_t m_pad58[8];
    uint32_t m_uField60;   // +0x60
};

// Guards the thread-local state while clearing the field.  src: reasoned name
void FUN_14014a230(GuardObject* self)
{
    TlsState state;
    state.m_uSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;

    if (self->m_pField50)
        self->m_uField60 = 0;

    DAT_146a8c9c0 = state.m_uSaved;
}
}   // namespace f4m_14014a230

// @f4 0x14014a270
namespace f4m_14014a270 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct FACTION_RANK {
    uint32_t faction;
    uint8_t rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            size = 0;
        }
    }

    template <class U, class V>
    bool CopyTo(BSTArray<U, V>& dest) const;
};

struct ACTOR_BASE_DATA {
    uint32_t flags;
    uint16_t magickaOffset;
    uint16_t staminaOffset;
    uint16_t level;
    uint16_t calcMinLevel;
    uint16_t calcMaxLevel;
    uint16_t speedMult;
    uint16_t baseDisposition;
    uint16_t templateFlags;
};

struct BaseFormComponent {
    void* vftable;
};

class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;

class TESActorBaseData : public BaseFormComponent {
public:
    ACTOR_BASE_DATA actorData;
    int32_t iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;

protected:
    void CopyFactions(TESActorBaseData const& arCopyFrom);
};

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() {
        DAT_146a8c9c0 = previous;
    }
};

// src: PC_PDB_2019 0x14014a270
void TESActorBaseData::CopyFactions(TESActorBaseData const& arCopyFrom) {
    AllocationContextScope scope;
    scope.Enter(0x62);

    BSTArray<FACTION_RANK, BSTArrayHeapAllocator>* factions = &FactionsA;
    factions->Clear();

    DAT_146a8c9c0 = 0x62;
    arCopyFrom.FactionsA.CopyTo<FACTION_RANK, BSTArrayHeapAllocator>(*factions);
    scope.Leave();
}
}   // namespace f4m_14014a270

// @f4 0x14014a320
namespace f4m_14014a320 {
struct TESForm;
struct FormMap;

struct FormEntry
{
    FormEntry* next;
    TESForm* key;
    bool value;
};

struct FormMapDispatch
{
    void* destroy;
    uint32_t (*BucketFor)(FormMap* map, TESForm* form);
    bool (*KeysEqual)(FormMap* map, TESForm* left, TESForm* right);
};

struct FormMap
{
    const FormMapDispatch* dispatch;
    uint32_t bucketCount;
    FormEntry** buckets;

    bool HasTrueValue(TESForm* form)
    {
        uint32_t index = dispatch->BucketFor(this, form);
        FormEntry* entry = buckets[index];
        while (entry)
        {
            if (dispatch->KeysEqual(this, form, entry->key))
                return entry->value;
            entry = entry->next;
        }
        return false;
    }
};

struct FormQuery
{
    bool* result;
};

extern FormMap DAT_1458d35f8;
bool FUN_140149410(TESForm* form);

void FUN_14014a320(FormQuery* query, TESForm* form)
{
    if (DAT_1458d35f8.HasTrueValue(form))
        *query->result = true;
    else
        *query->result = FUN_140149410(form);
}
}   // namespace f4m_14014a320

// @f4 0x14014a3f0
namespace f4m_14014a3f0 {
uint64_t FUN_1401495d0(uint64_t);

void FUN_14014a3f0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value101);
        if (!(arg2 != value161)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint8_t*>(value241) = 1;
        } else {
            const uint8_t value371 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
            if (!(value371 != 0x2d)) {
                const uint64_t callResult431 = FUN_1401495d0(value161);
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                *reinterpret_cast<uint8_t*>(value481) = static_cast<uint8_t>(callResult431);
            }
        }
    }
}
}   // namespace f4m_14014a3f0

// @f4 0x14014a4c0
namespace f4m_14014a4c0 {
void FUN_1405a61c0(void*, unsigned, bool);

void FUN_14014a4c0(void* self)
{
    FUN_1405a61c0(self, 0x10, true);
}
}   // namespace f4m_14014a4c0

// @f4 0x14014a4e0
namespace f4m_14014a4e0 {
void FUN_1405a61c0(void*, unsigned, bool);

void FUN_14014a4e0(void* self)
{
    FUN_1405a61c0(self, 0x20, true);
}
}   // namespace f4m_14014a4e0

// @f4 0x14014a500
namespace f4m_14014a500 {
class TESFaction { public: void SetPCAnEnemy(bool, bool); };

void FUN_14014a500(TESFaction* self)
{
    self->SetPCAnEnemy(true, true);
}
}   // namespace f4m_14014a500

// @f4 0x14014a530
namespace f4m_14014a530 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014a530(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014a530

// @f4 0x14014a5b0
namespace f4m_14014a5b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014a5b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014a5b0

// @f4 0x14014a640
namespace f4m_14014a640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014a640(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14014a640

// @f4 0x14014a690
namespace f4m_14014a690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014a690(ManagedObject* const& object)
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
}   // namespace f4m_14014a690

// @f4 0x14014a710
namespace f4m_14014a710 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14014a710(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014a710

// @f4 0x14014a730
namespace f4m_14014a730 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14014a730(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014a730

// @f4 0x14014a780
namespace f4m_14014a780 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14014a780: hash a 64-bit value with the supplied seed.
uint32_t FUN_14014a780(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14014a780

// @f4 0x14014a7a0
namespace f4m_14014a7a0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14014a7a0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14014a7a0

// @f4 0x14014a960
namespace f4m_14014a960 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14014a960Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown14014a960Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown14014a960Iterator {
public:
    explicit Unknown14014a960Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14014a960Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14014a960Iterator& other) const { return item != other.item; }

    T* item;
};

// One 16-byte item of the array.
struct Unknown14014a960Item {
    uint64_t unk00;
    uint64_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown14014a960Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown14014a960Item T;

    Unknown14014a960Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown14014a960Iterator<const T>(first);
    }
    Unknown14014a960Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown14014a960Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown14014a960Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown14014a960Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_1400b61d0(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_14014a960(const Unknown14014a960Array* source, Unknown14014a960Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_1400b61d0(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_14014a960

// @f4 0x14014ab00
namespace f4m_14014ab00 {
uint32_t FUN_14014ab00(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x408);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_14014ab00

// @f4 0x14014ab60
namespace f4m_14014ab60 {
struct TESFaction;  // src: PDB 1.10.155

// BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>> // src: PDB 1.10.155
struct BSTArray_TESFaction_1024 {
    union {
        struct {
            uint32_t uiAllocSize : 31;
            uint32_t uiUsingInternalBuffer : 1;
            union {
                unsigned char InternalA[8];
                void* pExternal;
            } Buffer;
        } Core;
        unsigned char BufferSpaceExtension[1032];
    } ExtendedBuffer;
    uint32_t size;
};

// Find<TESFaction*, BSTSmallArrayHeapAllocator<1024>, TESFaction*>  // src: PDB 1.10.155
int FUN_14014ab60(const BSTArray_TESFaction_1024* arArray, TESFaction* const* arValue)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    uint32_t i = 0;

    if (iSize == 0)
        goto done;
    void** pBuffer;
scan:
    if (result != -1)
        goto done;
    if (arArray->ExtendedBuffer.Core.uiUsingInternalBuffer)
        pBuffer = (void**)arArray->ExtendedBuffer.Core.Buffer.InternalA;
    else
        pBuffer = (void**)arArray->ExtendedBuffer.Core.Buffer.pExternal;
    if (pBuffer[i] == (void*)*arValue)
        result = (int)i;
    ++i;
    if (i < iSize)
        goto scan;
done:
    return result;
}
}   // namespace f4m_14014ab60

// @f4 0x14014abc0
namespace f4m_14014abc0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_14014abc0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_14014abc0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14014abc0

// @f4 0x14014ac40
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESGlobal_DEFINED")
namespace f4m_14014ac40 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESGlobal_DEFINED
#define F4_FORM_REFERENCE_TESGlobal_DEFINED
class TESGlobal : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14014ac40(FormReference<TESGlobal>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESGlobal*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14014ac40
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESGlobal_DEFINED")

// @f4 0x14014acc0
namespace f4m_14014acc0 {
bool FUN_14014acc0(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x408);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_14014acc0

// @f4 0x14014ad30
namespace f4m_14014ad30 {
bool FUN_14014ad30(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 1032);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_14014ad30

// @f4 0x14014ada0
namespace f4m_14014ada0 {
extern "C" void FUN_141b14580(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void FUN_14014ada0(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            FUN_141b14580(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_14014ada0

// @f4 0x14014ae40
namespace f4m_14014ae40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_14014bf30(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14014ae40(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_14014ae40(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_14014bf30(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14014ae40

// @f4 0x14014afb0
namespace f4m_14014afb0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14014c280(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14014ae40(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14014afb0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14014ae40(table, table->entries, keyHash, key, value, extra)) {
        FUN_14014c280(table);
    }
}
}   // namespace f4m_14014afb0
