// src/f4staging/f4blk_140c60000_f_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c6f950
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140c6f950 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class ActiveEffectBase {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
};

class ActiveEffect : public ActiveEffectBase {
public:
    virtual int Compare(ActiveEffect* apOther) = 0;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(QBuffer())[auiIndex];
    }
    uint32_t QSize() const { return size; }
};

struct ActiveEffectComparer {
    int operator()(const BSTSmartPointer<ActiveEffect>& arLhs, const BSTSmartPointer<ActiveEffect>& arRhs) const {
        if (arLhs.pPtr && arRhs.pPtr)
            return arLhs.pPtr->Compare(arRhs.pPtr);
        return 0;
    }
};
static inline void Help_1(bool& arbFoundExact)
{
    arbFoundExact = true;
}

static __forceinline bool Cond_1(int iLow, int32_t iHigh)
{
    return iLow <= iHigh;
}

static inline bool Cond_2(uint32_t uiSize)
{
    return uiSize == 0;
}

// src: PC_PDB_2019 0x140c6f950
uint32_t FindFirstGreaterEqualSorted(
    const BSTArray<BSTSmartPointer<ActiveEffect> >& arArray,
    const BSTSmartPointer<ActiveEffect>& arValue,
    const ActiveEffectComparer& arFunctor,
    bool& arbFoundExact)
{
    uint32_t ret_p2;
    arbFoundExact = false;
    int32_t iFound = -1;
    uint32_t uiSize = arArray.QSize();
    int32_t iLow = 0;
    if (Cond_2(uiSize))
        { ret_p2 = static_cast<uint32_t>(iLow); goto exit_p2; }
    int32_t iHigh = static_cast<int32_t>(uiSize) - 1;
    if (Cond_1(iLow, iHigh))
    {
        do
        {
                if (iFound != -1)
                    { ret_p2 = static_cast<uint32_t>(iFound); goto exit_p2; }
        int32_t iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
        if (iCmp > 0)
            iLow = iMid + 1;
        else if (iCmp < 0)
            iHigh = iMid - 1;
        else
        {
            struct Guard_1 { bool& arbFoundExact; ~Guard_1() { Help_1(arbFoundExact);
        }
    }
    guard_1 = { arbFoundExact
}
                    ;
                    iFound = iMid;
                }
            } while (Cond_1(iLow, iHigh));
    }
    if (iFound != -1)
        { ret_p2 = static_cast<uint32_t>(iFound); goto exit_p2; }
    ret_p2 = static_cast<int32_t>(iLow);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140c6f950
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
