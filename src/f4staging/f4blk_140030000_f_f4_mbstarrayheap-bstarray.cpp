// src/f4staging/f4blk_140030000_f_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x14003ff50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14003ff50 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14003ff50 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BSConnectPoint
{
public:
    class ChildOrigin;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// src: PDB 1.10.155 (class BSTArrayIterator: the pointer member, the dereference, the increment and the comparison)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin, end, operator[] and AddUninitialized)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (class BSScrapArray over the kit's scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
};

namespace
{
    // src: PDB 1.10.155 (struct ModDamageData: its constructor, its members and the member template DataForMod)
    struct ModDamageData
    {
        ModDamageData(BGSMod::Attachment::Mod* apMod, const BSConnectPoint::ChildOrigin* apOrigin)
            : pMod(apMod), pOrigin(apOrigin), bIsVisible(false), bWasVisible(false), bExplode(false), bSomethingVisible(false)
        {
        }

        template <class TContainer>
        static ModDamageData& DataForMod(TContainer& arContainer, BGSMod::Attachment::Mod* apMod,
                                         const BSConnectPoint::ChildOrigin* apOrigin);

        BGSMod::Attachment::Mod* pMod;                    // 00
        const BSConnectPoint::ChildOrigin* pOrigin;       // 08
        bool bIsVisible;                                  // 10
        bool bWasVisible;                                 // 11
        bool bExplode;                                    // 12
        bool bSomethingVisible;                           // 13
    };
}

// src: PC_PDB_2019 0x14003ff50
template <>
ModDamageData& ModDamageData::DataForMod<BSScrapArray<ModDamageData>>(BSScrapArray<ModDamageData>& arContainer,
                                                                       BGSMod::Attachment::Mod* apMod,
                                                                       const BSConnectPoint::ChildOrigin* apOrigin)
{
    for (BSTArrayIterator<ModDamageData> iter = arContainer.begin(), iterEnd = arContainer.end(); iter != iterEnd; ++iter)
    {
        if ((*iter).pMod == apMod) return *iter;
    }

    const unsigned int uiIndex = arContainer.AddUninitialized();
    if (uiIndex != 0xffffffff)
    {
        new (&arContainer[uiIndex]) ModDamageData(apMod, apOrigin);
    }
    return arContainer[uiIndex];
}
}   // namespace f4m_14003ff50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
