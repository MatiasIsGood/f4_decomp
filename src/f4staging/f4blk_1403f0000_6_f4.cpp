// src/f4staging/f4blk_1403f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1403f6b80
namespace f4m_1403f6b80 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct TLSScope
{
    TLSScope(uint32_t a_type) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_type; }
    ~TLSScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};


class BGSLocalizedString
{
public:
    BGSLocalizedString(const char* apString);
    ~BGSLocalizedString();
    void* pData;
};

class TESWorldSpace
{
public:
    const BGSLocalizedString& GetMapNameForLocation(const NiPoint3& arPos) const;
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x28];
    BGSLocalizedString kFullName;
    char pad30[0x10];
    unsigned short cCellFlags;
    char pad42[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

extern unsigned int DAT_1458d0698;
extern BGSLocalizedString DAT_1458d0690;
extern "C" void __cdecl FUN_142b543e0();

static const BGSLocalizedString& EmptyMapName()
{
    if (!(DAT_1458d0698 & 1))
    {
        DAT_1458d0698 |= 1;
        ::new (&DAT_1458d0690) BGSLocalizedString("");
        atexit(FUN_142b543e0);
    }
    return DAT_1458d0690;
}

class TESObjectREFR
{
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void vf02b();
    virtual void vf02c();
    virtual void vf02d();
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual void vf03b();
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf04a();
    virtual void vf04b();
    virtual void vf04c();
    virtual void vf04d();
    virtual void vf04e();
    virtual void vf04f();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf05a();
    virtual void vf05b();
    virtual void vf05c();
    virtual void vf05d();
    virtual void vf05e();
    virtual void vf05f();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf06a();
    virtual void vf06b();
    virtual void vf06c();
    virtual void vf06d();
    virtual void vf06e();
    virtual void vf06f();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf07a();
    virtual void vf07b();
    virtual void vf07c();
    virtual void vf07d();
    virtual void vf07e();
    virtual void vf07f();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf08a();
    virtual void vf08b();
    virtual void vf08c();
    virtual void vf08d();
    virtual void vf08e();
    virtual void vf08f();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf09a();
    virtual void vf09b();
    virtual void vf09c();
    virtual void vf09d();
    virtual void vf09e();
    virtual void vf09f();
    virtual void vf0a0();
    virtual void vf0a1();
    virtual void vf0a2();
    virtual void vf0a3();
    virtual void vf0a4();
    virtual void vf0a5();
    virtual void vf0a6();
    virtual void vf0a7();
    virtual void vf0a8();
    virtual void vf0a9();
    virtual void vf0aa();
    virtual void vf0ab();
    virtual void vf0ac();
    virtual void vf0ad();
    virtual void vf0ae();
    virtual void vf0af();
    virtual void vf0b0();
    virtual void vf0b1();
    virtual void vf0b2();
    virtual void vf0b3();
    virtual void vf0b4();
    virtual void vf0b5();
    virtual void vf0b6();
    virtual void vf0b7();
    virtual void vf0b8();
    virtual void vf0b9();
    virtual void vf0ba();
    virtual void vf0bb();
    virtual void vf0bc();
    virtual void vf0bd();
    virtual TESObjectCELL* GetSaveParentCell() const;

    const BGSLocalizedString& GetMapNameForLocation() const;

    char pad08[0xb8 - 8];
    TESObjectCELL* pParentCell;
    char padc0[0x10];
    NiPoint3 kLocation;
};

// src: PC_PDB_2019 0x1403f6b80
const BGSLocalizedString& TESObjectREFR::GetMapNameForLocation() const
{
    TLSScope kScope(0x42);
    if (pParentCell && pParentCell->IsInterior())
        return pParentCell->kFullName;
    TESObjectCELL* pCell = pParentCell;
    if (!pCell)
        pCell = GetSaveParentCell();
    const BGSLocalizedString* pName;
    if (pCell && !pCell->IsInterior() && pCell->pWorldSpace)
        pName = &pCell->pWorldSpace->GetMapNameForLocation(kLocation);
    else
        pName = &EmptyMapName();
    return *pName;
}
}   // namespace f4m_1403f6b80

// @f4 0x1403f6c70
namespace f4m_1403f6c70 {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

void* FUN_141c93980(void* node, const BSFixedString& name, bool a, bool b);

struct Object_1403f6c70
{
    void* FUN_1403f6c70(void* node, const char* name);
};

// Looks the name up under the node.
void* Object_1403f6c70::FUN_1403f6c70(void* node, const char* name)
{
    return FUN_141c93980(node, BSFixedString(name), true, true);
}
}   // namespace f4m_1403f6c70

// @f4 0x1403f6e40
namespace f4m_1403f6e40 {
// TESObjectREFR::CollectAllKeywords (0x1403f6e40): gathers every keyword of the reference: its instance data's or base
// object's keywords, the keywords of the aliases that hold it, then the keyword overrides of its extra data.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};



class BGSKeyword;
class BGSBaseAlias;
class TESForm;
class TESBoundObject;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t FUN_14004c8a0(const T& arItem);    // AddUnique
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual BGSKeyword* GetDefaultKeyword() const;      // 38

    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    // Adds this form's keywords and its default keyword.
    __forceinline void CollectKeywords(BSScrapArray<const BGSKeyword*>& arKeywords) const
    {
        const BGSKeyword* pKeyword;
        for (uint32_t i = 0; i < uiNumKeywords; ++i)
        {
            pKeyword = ppKeywords[i];
            if (pKeyword)
                arKeywords.FUN_14004c8a0(pKeyword);
        }
        if (BGSKeyword* pDefault = GetDefaultKeyword())
        {
            pKeyword = pDefault;
            arKeywords.FUN_14004c8a0(pKeyword);
        }
    }

    char cPad08[0x10 - 0x08];
    BGSKeyword** ppKeywords;    // 10
    uint32_t uiNumKeywords;     // 18
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;     // 08
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    char cPad00[0x18];
};

// The aliases that hold a reference.  type 0x88
class ExtraAliasInstanceArray
{
public:
    struct ALIAS_INSTANCE
    {
        void* pQuest;                       // 00
        const BGSBaseAlias* pAlias;         // 08
        void* pInstancedPackages;           // 10
    };

    char cPad00[0x18];
    BSTArray<ALIAS_INSTANCE> Aliases;       // 18
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(const_cast<BSReadWriteLock*>(&kExtraRWLock));
        return kExtraList.GetExtraData(aucType);
    }
    void ApplyKeywordOverrides(BSScrapArray<const BGSKeyword*>& arKeywords) const;

    char cPad00[0x08];
    BaseExtraList kExtraList;               // 08
    BSReadWriteLock kExtraRWLock;           // 20
};

// Alias keywords hash the alias pointer itself.
template <>
struct BSTScatterTableDefaultHashPolicy<const BGSBaseAlias*>
{
    unsigned int operator()(const BGSBaseAlias* const& kKey) const { return (unsigned int)((unsigned __int64)kKey >> 3); }
};

extern BSTHashMap<const BGSBaseAlias*, BGSKeywordForm*, BSTDefaultScatterTable> DAT_143714250;     // the keywords of each alias

class TESObjectREFR
{
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;

    char cPad08[0x90 - 0x08];
    TESBoundObject* pObjectReference;       // 90
    char cPad98[0xb0 - 0x98];
    ExtraDataList* pExtraList;              // b0
};

// src: PC_PDB_2019 0x1403f6e40
void TESObjectREFR::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const
{
    const TBO_InstanceData* pInstanceData = apInstanceData ? apInstanceData : pExtraList->GetInstanceData();
    BGSKeywordForm* pKeywordForm = pInstanceData ? pInstanceData->GetKeywordData() : 0;
    if (!pKeywordForm)
        pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm((TESForm*)pObjectReference);
    if (pKeywordForm)
        pKeywordForm->CollectKeywords(arKeywords);

    const ExtraAliasInstanceArray* pAliasArray = (const ExtraAliasInstanceArray*)pExtraList->GetByType(0x88);
    if (pAliasArray)
    {
        const uint32_t uiCount = pAliasArray->Aliases.size;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            const BGSBaseAlias* pAlias = pAliasArray->Aliases[i].pAlias;
            if (pAlias)
            {
                const BSTScatterTableEntry<const BGSBaseAlias*, BGSKeywordForm*, BSTScatterTableDefaultKVStorage>* pEntry = DAT_143714250.GetEntry(pAlias);
                if (pEntry && pEntry->kValue)
                    pEntry->kValue->CollectKeywords(arKeywords);
            }
        }
    }
    pExtraList->ApplyKeywordOverrides(arKeywords);
}
}   // namespace f4m_1403f6e40
