// src/f4staging/f4blk_142700000_7_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <stdlib.h>

// @f4 0x142707180
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_142707180 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class T, template<class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount;

template<class T0, class T1>
struct BSTTuple
{
    T0 First;
    T1 Second;
};

namespace BSScript
{
class TypeInfo
{
public:
    TypeInfo()
    {
        uData = 0;
        uiUnknown0 = 0;
    }

    union
    {
        uint64_t uData;
        uint32_t uiUnknown0;  // meaning unknown
    };
};

class IFunction : public BSIntrusiveRefCounted
{
public:
    virtual ~IFunction();
    virtual void UnknownVirtual01() = 0;
    virtual void UnknownVirtual02() = 0;
    virtual void UnknownVirtual03() = 0;
    virtual TypeInfo UnknownVirtual04() const = 0;
    virtual uint32_t GetParamCount() const = 0;
    virtual void GetParam(uint32_t auiIndex, BSFixedString& arName, TypeInfo& arType) const = 0;
    virtual void UnknownVirtual07() = 0;
    virtual bool GetIsNative() const = 0;
    virtual bool GetIsStatic() const = 0;
};

namespace ByteCode
{
// The instruction stream has pointer alignment.
class __declspec(align(8)) PackedInstructionStream
{
public:
    uint32_t GetChecksum() const;
};
}

namespace Internal
{
class VDescTable
{
    typedef BSTTuple<BSFixedString, TypeInfo> Entry;

    static const Entry& QEmpty();

public:
    void GetLocal(uint32_t auiIndex, BSFixedString& arName, TypeInfo& arType) const;

    Entry* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};

extern BSTTuple<BSFixedString, TypeInfo> DAT_14671e6e8;
extern uint32_t DAT_14671e6f8;
void FUN_142c074e0();

inline const VDescTable::Entry& VDescTable::QEmpty()
{
    if (!(DAT_14671e6f8 & 1))
    {
        DAT_14671e6f8 |= 1;
        new (&DAT_14671e6e8) Entry();
        atexit(FUN_142c074e0);
    }
    return DAT_14671e6e8;
}

// @f4-second-body 0x1427094e0
inline void VDescTable::GetLocal(uint32_t auiIndex, BSFixedString& arName, TypeInfo& arType) const
{
    uint32_t uiIndex = usParamCount + auiIndex;
    const Entry& entry = uiIndex < usTotalEntries ? pEntries[uiIndex] : QEmpty();
    arName = entry.First;
    arType = entry.Second;
}

class ScriptFunction : public IFunction
{
public:
    BSFixedString uiUnknown10;  // meaning unknown
    BSFixedString uiUnknown18;  // meaning unknown
    BSFixedString uiUnknown20;  // meaning unknown
    TypeInfo uiUnknown28;  // meaning unknown
    VDescTable uiUnknown30;  // meaning unknown
    uint32_t uiUnknown40;  // meaning unknown
    ByteCode::PackedInstructionStream uiUnknown48;  // meaning unknown
};
}

namespace
{
// src: PC_PDB_2019 0x142707180
bool AreFunctionsIdenticalForStack(
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunction1,
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunction2)
{
    IFunction* pFirst = apFunction1.pPtr;
    if (pFirst && apFunction2.pPtr)
    {
        bool bIdentical;
        // Q14: Operand order preserves the call and compare order.
        if (apFunction2.pPtr->UnknownVirtual04().uData == pFirst->UnknownVirtual04().uData
            && apFunction1.pPtr->GetParamCount() == apFunction2.pPtr->GetParamCount())
        {
            const IFunction* pNative1 = apFunction1.pPtr;  // Cache before the other virtual call.
            const bool bNative2 = apFunction2.pPtr->GetIsNative();
            bIdentical = pNative1->GetIsNative() == bNative2
                && apFunction1.pPtr->GetIsStatic() == apFunction2.pPtr->GetIsStatic();
        }
        else
            bIdentical = false;

        for (uint32_t uiParam = 0; bIdentical && uiParam < apFunction1.pPtr->GetParamCount(); ++uiParam)
        {
            BSFixedString sparamName1;
            BSFixedString sparamName2;
            TypeInfo kparamType1;
            TypeInfo kparamType2;
            apFunction1.pPtr->GetParam(uiParam, sparamName1, kparamType1);
            apFunction2.pPtr->GetParam(uiParam, sparamName2, kparamType2);
            bIdentical = sparamName1.pData == sparamName2.pData
                && kparamType2.uData == kparamType1.uData;  // Q14: Compare in the target operand order.
        }

        if (!bIdentical || apFunction1.pPtr->GetIsNative())
            return bIdentical;

        const Internal::ScriptFunction* pFunction1 = static_cast<const Internal::ScriptFunction*>(apFunction1.pPtr);
        const Internal::ScriptFunction* pFunction2 = static_cast<const Internal::ScriptFunction*>(apFunction2.pPtr);
        const Internal::VDescTable& table1 = pFunction1->uiUnknown30;
        const Internal::VDescTable& table2 = pFunction2->uiUnknown30;
        // Q14: Keep the first count on the ScriptFunction access path for load scheduling.
        bIdentical = pFunction1->uiUnknown30.usTotalEntries - pFunction1->uiUnknown30.usParamCount
            == table2.usTotalEntries - table2.usParamCount;

        for (uint32_t uiLocal = 0; bIdentical && uiLocal < static_cast<uint32_t>(table1.usTotalEntries - table1.usParamCount); ++uiLocal)
        {
            BSFixedString slocalName1;
            BSFixedString slocalName2;
            TypeInfo klocalType1;
            TypeInfo klocalType2;
            table1.GetLocal(uiLocal, slocalName1, klocalType1);
            table2.GetLocal(uiLocal, slocalName2, klocalType2);
            bIdentical = slocalName1.pData == slocalName2.pData
                && klocalType2.uData == klocalType1.uData;  // Q14: Compare in the target operand order.
        }

        // Q14: Operand order preserves the checksum call order.
        if (bIdentical && pFunction1->uiUnknown48.GetChecksum() == pFunction2->uiUnknown48.GetChecksum())
            return true;
        return false;
    }

    if (!pFirst && !apFunction2.pPtr)
        return true;
    return false;
}
}
}
}   // namespace f4m_142707180
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
