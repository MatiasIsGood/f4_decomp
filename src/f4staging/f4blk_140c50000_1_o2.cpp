// src/f4staging/f4blk_140c50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <ctype.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140c51010
namespace f4m_140c51010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c51010(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c51010

// @f4 0x140c51060
namespace f4m_140c51060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c51060(ManagedObject* const& object)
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
}   // namespace f4m_140c51060

// @f4 0x140c510e0
namespace f4m_140c510e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c510e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c510e0

// @f4 0x140c51100
namespace f4m_140c51100 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c51100(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c51100

// @f4 0x140c51130
namespace f4m_140c51130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c51130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c51130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c51130* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c51130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c51130(void* context, Entry140c51130** item)
{
    EntryManager140c51130* manager = DAT_1458cd0a0;
    Entry140c51130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c51130

// @f4 0x140c51180
namespace f4m_140c51180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c51180(ManagedObject* const& object)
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
}   // namespace f4m_140c51180

// @f4 0x140c51200
namespace f4m_140c51200 {
namespace MagicSystem
{
    enum SpellType
    {
        kSpell,
        kDisease,
        kPower,
        kLesserPower,
        kAbility,
        kPoison,
        kEnchantment,
        kAlchemy
    };
}

class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004(); virtual void Unk005(); virtual void Unk006();
    virtual void Unk007(); virtual void Unk008(); virtual void Unk009(); virtual void Unk010(); virtual void Unk011(); virtual void Unk012();
    virtual void Unk013(); virtual void Unk014(); virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018();
    virtual void Unk019(); virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029(); virtual void Unk030();
    virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034(); virtual void Unk035(); virtual void Unk036();
    virtual void Unk037(); virtual void Unk038(); virtual void Unk039(); virtual void Unk040(); virtual void Unk041(); virtual void Unk042();
    virtual void Unk043(); virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048();
    virtual void Unk049(); virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059(); virtual void Unk060();
    virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064(); virtual void Unk065(); virtual void Unk066();
    virtual void Unk067(); virtual void Unk068(); virtual void Unk069(); virtual void Unk070(); virtual void Unk071(); virtual void Unk072();
    virtual void Unk073(); virtual void Unk074(); virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078();
    virtual void Unk079(); virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089(); virtual void Unk090();
    virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094(); virtual void Unk095(); virtual void Unk096();
    virtual void Unk097(); virtual void Unk098(); virtual void Unk099(); virtual void Unk100(); virtual void Unk101(); virtual void Unk102();
    virtual MagicSystem::SpellType GetSpellType() const;
};

class AlchemyItem : public MagicItem
{
public:
    struct Data
    {
        int32_t iCostOverride;
        uint32_t uiFlags;
        MagicItem* pAddictionItem;
    };

    uint8_t baseClasses[0x1a0];
    Data data;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsActive() const
    {
        return static_cast<uint8_t>(~(uiFlags >> 15)) & 1;
    }

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    uint64_t unknown50, unknown58, unknown60, unknown68, unknown70;
    uint64_t unknown78;
    uint32_t unknown80;
    uint32_t uiFlags;
};

enum ForEachResult { kStop, kContinue };

struct FindAppropriateDisplaceEffect
{
    MagicItem* spell;
    MagicItem* addiction;
    bool found;

    ForEachResult operator()(ActiveEffect* const& apEffect)
    {
        found = apEffect && apEffect->IsActive() &&
                (apEffect->pSpell == spell ||
                 (apEffect->pSpell->GetSpellType() == MagicSystem::kAlchemy &&
                  static_cast<AlchemyItem*>(apEffect->pSpell)->data.pAddictionItem == addiction));
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult FUN_140c51200(FindAppropriateDisplaceEffect& arFunctor) const;
};

// src: PC_PDB_2019 0x140c51200 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<FindAppropriateDisplaceEffect>; placeholder name)
ForEachResult ActiveEffectList::FUN_140c51200(FindAppropriateDisplaceEffect& arFunctor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = arFunctor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140c51200

// @f4 0x140c512d0
namespace f4m_140c512d0 {
class TESObjectREFR;

void FUN_140c51200(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c512d0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c512d0()
{
    unk18++;
    FUN_140c51200(this);
    unk18--;
}
}   // namespace f4m_140c512d0

// @f4 0x140c512f0
namespace f4m_140c512f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// An effect running on a magic target.  src: PC_PDB_2019 ActiveEffect (usUniqueID at 0x8c)
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint32_t refCount;
    void* hitEffectControllerVtable;
    void* hitEffectControllerEffect;
    void* hitEffectControllerTarget;
    void* hitEffectControllerAttach;
    void* PersistentSound;
    uint32_t hCaster;
    void* spSourceNode;
    void* pSpell;
    void* pEffect;
    void* pTarget;
    void* pSource;
    void* pHitEffects;
    void* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    uint32_t eConditionStatus;
    uint16_t usUniqueID;
};

// A reference to an ActiveEffect.  src: PC_PDB_2019 BSTSmartPointer<ActiveEffect>
struct Unknown140c512f0Ptr {
    ActiveEffect* pObject;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140c512f0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140c512f0Functor {
    const void* const* vtable;
    Unknown140c512f0Allocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140c512f0Result {
    kStop = 0,
    kContinue = 1,
};

// Collects the unique ids of the effects.  src: PC_PDB_2019 (anonymous namespace)::CollectUsedUniqueIDsFunctor
struct Unknown140c512f0Collect {
    Unknown140c512f0Result operator()(const Unknown140c512f0Ptr& effect)
    {
        if (effect.pObject) {
            uint16_t id = effect.pObject->usUniqueID;
            if (id) {
                Unknown140c512f0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &allocator;
                uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
                functor.vtable = DAT_142c496c8;
                uint16_t* slot = static_cast<uint16_t*>(allocator.data) + index;
                if (slot) {
                    *slot = id;
                }
            }
        }
        return kContinue;
    }

    Unknown140c512f0Allocator allocator;
    BSTArrayBase base;
};

// A position in the array.
class Unknown140c512f0Iterator {
public:
    explicit Unknown140c512f0Iterator(Unknown140c512f0Ptr* item) : item(item) {}
    Unknown140c512f0Ptr*& Get() { return item; }
    Unknown140c512f0Ptr& operator*() const { return *item; }
    Unknown140c512f0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c512f0Iterator& other) const { return item != other.item; }

    Unknown140c512f0Ptr* item;
};

// A BSTArray<BSTSmartPointer<ActiveEffect>> on the heap allocator.
class Unknown140c512f0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c512f0Iterator begin()
    {
        Unknown140c512f0Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140c512f0Ptr*>(data);
        }
        return Unknown140c512f0Iterator(first);
    }
    Unknown140c512f0Iterator end()
    {
        Unknown140c512f0Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140c512f0Ptr*>(data) + size;
        }
        return Unknown140c512f0Iterator(last);
    }

    // Visits every effect until the functor stops.  src: PC_PDB_2019 0x140c512f0 (BSTArray::ForEach)
    Unknown140c512f0Result FUN_140c512f0(Unknown140c512f0Collect& functor);
};

Unknown140c512f0Result Unknown140c512f0Array::FUN_140c512f0(Unknown140c512f0Collect& functor)
{
    Unknown140c512f0Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c512f0

// @f4 0x140c513c0
namespace f4m_140c513c0 {
class TESObjectREFR;

void FUN_140c512f0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c513c0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c513c0()
{
    unk18++;
    FUN_140c512f0(this);
    unk18--;
}
}   // namespace f4m_140c513c0

// @f4 0x140c513e0
namespace f4m_140c513e0 {
extern "C" void FUN_140c51200(void* object, void* argument);

// A reference-counted object with a byte liveness count.  src: reasoned name
struct RefCounted18
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x10];
    uint8_t m_uRefCount;   // 0x18
};

// The host's virtual getter.  src: reasoned name
struct GetterVtbl
{
    void* m_apSlots[7];
    RefCounted18* (*m_pfnGet)(void* self);
};

// The object the getter is called on.  src: reasoned name
struct GetterHost
{
    GetterVtbl* m_pVtable;  // 0x00
};

// src: reasoned name — calls the getter and applies the argument to a live result.
void FUN_140c513e0(GetterHost* self, void* argument)
{
    RefCounted18* result = self->m_pVtable->m_pfnGet(self);
    if (result)
    {
        ++result->m_uRefCount;
        FUN_140c51200(result, argument);
        --result->m_uRefCount;
    }
}
}   // namespace f4m_140c513e0

// @f4 0x140c51420
namespace f4m_140c51420 {
void FUN_140c512f0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c51420(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        FUN_140c512f0(result2, arg1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace f4m_140c51420

// @f4 0x140c51460
namespace f4m_140c51460 {
// ReplaceTagsWithText<ActiveEffectReplaceTagsFunc> (src: PC_PDB_2019 0x140c51460): copies the text into a scrap buffer, then rebuilds
// it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member capitalizes
// the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as it is.
// The body is the one of its sibling instance ReplaceTagsWithText<EffectItemReplaceTagsFunc> (0x14006da50).
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=, ActiveEffectReplaceTagsFunc::operator())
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

// src: PC_PDB_2019 0x140c51a50 (its operator(), defined in the game's ActiveEffect.cpp)
class ActiveEffectReplaceTagsFunc
{
public:
    const char* operator()(const char* apTag, const char* apMember, const char* apLabel);
};

template <class ReplaceFunc>
void ReplaceTagsWithText(BSString& aInOutText, ReplaceFunc& arReplaceFunc);

template <>
void ReplaceTagsWithText<ActiveEffectReplaceTagsFunc>(BSString& aInOutText, ActiveEffectReplaceTagsFunc& arReplaceFunc)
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
}   // namespace f4m_140c51460

// @f4 0x140c51790
namespace f4m_140c51790 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ushort>: a BSTArray<ushort, BSScrapArrayAllocator>.
class UshortScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    UshortScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UshortScrapArray* UshortScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(uint16_t));
    return this;
}
}   // namespace f4m_140c51790

// @f4 0x140c51820
namespace f4m_140c51820 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
class UshortScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    UshortScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UshortScrapBSTArray* UshortScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(uint16_t));
    return this;
}
}   // namespace f4m_140c51820

// @f4 0x140c518f0
namespace f4m_140c518f0 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c518f0(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((arg0 + 0x18) - 0x8)) = 0;
    FUN_141b10d00((arg0 + 0x18));
    out1.f0 = DAT_142c49db8;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x18), &out1, 0x100, 2);
    return arg0;
}
}   // namespace f4m_140c518f0

// @f4 0x140c519a0
namespace f4m_140c519a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140c519a0(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140c519a0

// @f4 0x140c51a00
namespace f4m_140c51a00 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_140c51a00(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_140c51a00

// @f4 0x140c51a50
namespace f4m_140c51a50 {
// Replaces one tag of an active effect's description text: the magnitude
// (adjusted for negation, percentage display and difficulty), the duration
// (rounded), the area, or the value of a named global; any other tag is kept
// as it is. The result is written between the prefix and suffix and returned.

class DynamicMemoryManagementPol;

extern char DAT_142c4bb83[];

template <class CharT, int Capacity, class Policy>
class BSStringT
{
public:
    bool Set(const CharT* text, size_t length);

    const CharT* c_str() const { return data ? data : DAT_142c4bb83; }

    CharT*   data;
    uint16_t size;
    uint16_t capacity;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol>
{
};

int FormatBSString(BSString* out, const char* format, ...);

class ActorValueInfo
{
public:
    uint8_t  pad000[0x16c];
    uint32_t flags;

    bool IsPercentage() const { return ((flags >> 23) & 1) != 0; }
};

class EffectSetting
{
public:
    bool ShouldNegateMagnitude(const ActorValueInfo& actorValue);

    uint8_t         pad000[0x70];
    uint32_t        flags;
    uint8_t         pad074[0x64];
    ActorValueInfo* primaryActorValue;

    bool IsDetrimental() const { return ((flags >> 1) & 1) != 0; }
    bool HidesDuration() const { return ((flags >> 9) & 1) != 0; }
    bool HidesMagnitude() const { return ((flags >> 10) & 1) != 0; }
    bool HidesArea() const { return ((flags >> 11) & 1) != 0; }
};

class Effect
{
public:
    uint32_t GetHostileFlag() const;
    bool IsHostile() const { return static_cast<uint8_t>(GetHostileFlag()) != 0; }
};

class EffectItem : public Effect
{
public:
    int GetArea() const;

    uint8_t        pad000[0x10];
    EffectSetting* setting;
};

class ActiveEffect
{
public:
    float GetMagnitude() const;

    uint8_t     pad000[0x50];
    EffectItem* effect;
    uint8_t     pad058[0x24];
    float       duration;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t         pad000[0xd8];
    ActorValueInfo* health;
};

class Actor
{
public:
    float DifficultyLevelAdjustHealthModifier(float value);
};

struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct TESGlobal : TESForm
{
    uint8_t pad1b[0x15];
    float   value;
};

extern Actor* DAT_145aa4388;
extern char DAT_142c4e2d0[];
extern char DAT_142c4e2dc[];
extern const float DAT_142c4b7a8;
extern const float DAT_142c4b1a0;

TESForm* FUN_140152eb0(const char* editorID);

inline float RoundToNearest(float value)
{
    int whole = static_cast<int>(value);
    return static_cast<float>(whole + (value - static_cast<float>(whole) >= DAT_142c4b1a0));
}

struct ActiveEffectReplaceTagsFunc
{
    BSString      text;
    ActiveEffect* activeEffect;
    const char*   prefix;
    const char*   suffix;

    const char* FUN_140c51a50(const char* tag, const char* unused, const char* label);
};

const char* ActiveEffectReplaceTagsFunc::FUN_140c51a50(const char* tag, const char* unused, const char* label)
{
    text.Set(DAT_142c4bb83, 0);
    if (activeEffect)
    {
        if (!_stricmp(tag, DAT_142c4e2d0))
        {
            if (!activeEffect->effect->setting->HidesMagnitude())
            {
                float magnitude = activeEffect->GetMagnitude();
                ActorValueInfo* actorValue = activeEffect->effect->setting->primaryActorValue;
                if (actorValue)
                {
                    if (activeEffect->effect->setting->ShouldNegateMagnitude(*actorValue))
                        magnitude = -magnitude;
                    if (actorValue->IsPercentage())
                        magnitude *= DAT_142c4b7a8;
                }
                if (ActorValue::QInstance().health == actorValue && activeEffect->effect->IsHostile() &&
                    !activeEffect->effect->setting->IsDetrimental())
                    magnitude = DAT_145aa4388->DifficultyLevelAdjustHealthModifier(magnitude);
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(magnitude), suffix);
            }
        }
        else if (!_stricmp(tag, DAT_142c4e2dc))
        {
            if (!activeEffect->effect->setting->HidesDuration())
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(RoundToNearest(activeEffect->duration)), suffix);
        }
        else if (!_stricmp(tag, "AREA"))
        {
            if (!activeEffect->effect->setting->HidesArea())
                FormatBSString(&text, "%s%d%s", prefix, activeEffect->effect->GetArea(), suffix);
        }
        else if (!_stricmp(tag, "GLOBAL"))
        {
            TESForm* form = FUN_140152eb0(label);
            if (form && form->formType == 0xb)
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(static_cast<TESGlobal*>(form)->value), suffix);
        }
        else
        {
            FormatBSString(&text, "%s%s%s", prefix, tag, suffix);
        }
    }
    return text.c_str();
}
}   // namespace f4m_140c51a50

// @f4 0x140c51ce0
namespace f4m_140c51ce0 {
struct ScrapArray16_140c51ce0 : BSScrapArrayAllocator {
    BSTArrayBase base;
};
struct Source_140c51ce0 {
    char pad[0x8c];
    uint16_t value;
};

int FUN_140c51ce0(ScrapArray16_140c51ce0* array, Source_140c51ce0** source) {
    Source_140c51ce0* s = *source;
    if (s) {
        uint16_t value = s->value;
        if (value) {
            uint32_t capacity = array->capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
            uint32_t index = array->base.AddUninitialized(functor, capacity, 2);
            uint16_t* slot = (uint16_t*)array->data + index;
            if (slot)
                *slot = value;
        }
    }
    return 1;
}
}   // namespace f4m_140c51ce0

// @f4 0x140c51d70
namespace f4m_140c51d70 {
class Ref_140c51d70 {
public:
    virtual ~Ref_140c51d70();
    virtual void V008();
    virtual void V010();
    virtual void V018();
    virtual void V020();
    virtual void V028();
    virtual void V030();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0a0();
    virtual void V0a8();
    virtual void V0b0();
    virtual void V0b8();
    virtual void V0c0();
    virtual void V0c8();
    virtual void V0d0();
    virtual void V0d8();
    virtual void V0e0();
    virtual void V0e8();
    virtual void V0f0();
    virtual void V0f8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual void V198();
    virtual void V1a0();
    virtual void V1a8();
    virtual void V1b0();
    virtual void V1b8();
    virtual void V1c0();
    virtual void V1c8();
    virtual void V1d0();
    virtual void V1d8();
    virtual void V1e0();
    virtual void V1e8();
    virtual void V1f0();
    virtual void V1f8();
    virtual void V200();
    virtual void V208();
    virtual void V210();
    virtual void V218();
    virtual void V220();
    virtual void V228();
    virtual void V230();
    virtual void V238();
    virtual void V240();
    virtual void V248();
    virtual void V250();
    virtual void V258();
    virtual void V260();
    virtual void V268();
    virtual void V270();
    virtual void V278();
    virtual void V280();
    virtual void V288();
    virtual void V290();
    virtual void V298();
    virtual void V2a0();
    virtual void V2a8();
    virtual void V2b0();
    virtual void V2b8();
    virtual void V2c0();
    virtual void V2c8();
    virtual void V2d0();
    virtual void V2d8();
    virtual void V2e0();
    virtual void V2e8();
    virtual void V2f0();
    virtual void V2f8();
    virtual void V300();
    virtual void V308();
    virtual void V310();
    virtual void V318();
    virtual void V320();
    virtual void V328();
    virtual void V330();
    virtual int GetType();
    unsigned char pad08[0x1a8];
    void* pOwner;
};

struct Effect_140c51d70 {
    unsigned char pad00[0x48];
    Ref_140c51d70* pRef;
    unsigned char pad50[0x34];
    uint32_t uiFlags;
    bool IsActive() const { return (~(uiFlags >> 15) & 1) != 0; }
};

struct Matcher_140c51d70 {
    Ref_140c51d70* pTarget;
    void* pOwner;
    bool bMatched;
};

// src: PC_PDB_2019 0x140c51d70
int FUN_140c51d70(Matcher_140c51d70* apMatcher, Effect_140c51d70** appEffect)
{
    Effect_140c51d70* pEffect = *appEffect;
    apMatcher->bMatched = pEffect && pEffect->IsActive() &&
        (pEffect->pRef == apMatcher->pTarget ||
         (pEffect->pRef->GetType() == 7 && (*appEffect)->pRef->pOwner == apMatcher->pOwner));
    return apMatcher->bMatched ? 0 : 1;
}
}   // namespace f4m_140c51d70

// @f4 0x140c51df0
namespace f4m_140c51df0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c51df0(void* arg0, char* arg1)
{
    *reinterpret_cast<uint8_t*>((arg1 + 0x40)) = 0x1;
    *reinterpret_cast<char**>((arg1 + 0x30)) = 0;
    return 1;
}
}   // namespace f4m_140c51df0

// @f4 0x140c51e10
namespace f4m_140c51e10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActiveEffect;

void FUN_140c4e550(ActiveEffect* object);  // ActiveEffect's destructor

// src: RTTI (slot 0 of ActiveEffect's vtable, .?AVActiveEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c51e10

// @f4 0x140c51e70
namespace f4m_140c51e70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActiveEffectReferenceEffectController;

void FUN_140c7d770(ActiveEffectReferenceEffectController* object);  // ActiveEffectReferenceEffectController's destructor

// src: RTTI (slot 0 of ActiveEffectReferenceEffectController's vtable, .?AVActiveEffectReferenceEffectController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffectReferenceEffectController* object, unsigned int flags)
{
    FUN_140c7d770(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c51e70

// @f4 0x140c51ed0
namespace f4m_140c51ed0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (slot 0 of ActiveEffect::ForEachHitEffectVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffect::ForEachHitEffectVisitor* object, unsigned int flags)
{
    object->ActiveEffect::ForEachHitEffectVisitor::~ForEachHitEffectVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c51ed0

// @f4 0x140c51f20
namespace f4m_140c51f20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (.?AVStopHitEffectsVisitor@?A0xfc20e86a@@; in an anonymous namespace in the original)
class StopHitEffectsVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual ~StopHitEffectsVisitor() {}
};

// src: RTTI (slot 0 of StopHitEffectsVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StopHitEffectsVisitor* object, unsigned int flags)
{
    object->StopHitEffectsVisitor::~StopHitEffectsVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c51f20

// @f4 0x140c51f70
namespace f4m_140c51f70 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned short u0;
};

struct Elem2_8
{
	unsigned short u0;
};



unsigned int FUN_140c51f70(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 2);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned short)apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_140c51f70

// @f4 0x140c51fd0
namespace f4m_140c51fd0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140c51fd0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140c51fd0
