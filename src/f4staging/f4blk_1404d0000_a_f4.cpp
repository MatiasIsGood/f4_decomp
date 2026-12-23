// src/f4staging/f4blk_1404d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1404dae10
#pragma push_macro("VSLOT")
namespace f4m_1404dae10 {
#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(0)
    {
        if (arRhs.pPtr)
        {
            T* pNew = arRhs.pPtr;
            RefCountPolicy<T>::Acquire(pNew);
            pPtr = pNew;
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class ObjectTypeInfo;

    // src: PC_PDB_2019 (BSScript::IComplexType)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const = 0;

        unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        unsigned int uiRefCount;   // 08
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoType = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayStart = 11,
            kArrayEnd = 18
        };

        bool IsArray() const
        {
            unsigned int eType = static_cast<unsigned int>(uData);
            return (eType >= kArrayStart && eType < kArrayEnd) || (uData & 1);
        }

        IComplexType* GetComplexType() const
        {
            return IsArray() ? reinterpret_cast<IComplexType*>(uData & ~1ui64) : reinterpret_cast<IComplexType*>(uData);
        }

        RawType GetRawType() const
        {
            unsigned int eType = static_cast<unsigned int>(uData);
            if (eType < kArrayEnd)
                return static_cast<RawType>(eType);
            int eComplexType = GetComplexType()->GetRawType();
            return static_cast<RawType>(eComplexType + (IsArray() ? 10 : 0));
        }

        unsigned __int64 uData;
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    class Variable
    {
    public:
        Variable() : varType()
        {
            varType.uData = 0;
            value.u = 0;
        }
        ~Variable() { Cleanup(); }

        const TypeInfo& GetType() const { return varType; }
        int GetInt() const { return varType.GetRawType() == TypeInfo::kInt ? value.i : 0; }
        float GetFloat() const { return varType.GetRawType() == TypeInfo::kFloat ? value.f : 0.0f; }
        bool GetBool() const { return varType.GetRawType() == TypeInfo::kBool ? value.b : false; }

        void Cleanup();

        TypeInfo varType;   // 00
        union
        {
            int i;
            float f;
            bool b;
            unsigned __int64 u;
        } value;            // 08
    };

    // src: PC_PDB_2019 (BSScript::ObjectTypeInfo)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        const BSFixedString& GetName() const { return sName; }
        unsigned int GetVariableIndex(const BSFixedString& asVarName) const;
        bool HasUserFlag(const BSFixedString& asFlagName, bool abCheckValid) const;

        BSFixedString sName;   // 10
    };

    // src: PC_PDB_2019 (BSScript::Object)
    class Object
    {
    public:
        void* pad00;                                  // 00
        BSTSmartPointer<ObjectTypeInfo> spType;       // 08
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, slots 0-38)
    class IVirtualMachine
    {
    public:
        unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        virtual ~IVirtualMachine();
        VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37)
        virtual bool GetVariableValue(unsigned __int64 ahObject, const BSFixedString& asClassName, unsigned int auiIndex, Variable& arValue) const = 0;   // 130

        unsigned int uiRefCount;   // 08
    };
}

extern BSFixedString DAT_1459d9d70;   // sUserFlagConditional

// src: PC_PDB_2019 0x1404da810 (FindAndConvertPapyrusVariableValue, same source file)
bool FUN_1404da810(unsigned __int64 ahObj, const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjType, const BSFixedString& asVarName, BSScript::IVirtualMachine& arkVM, float& arfValue)
{
    arfValue = 0.0f;
    unsigned int uiIndex = apObjType->GetVariableIndex(asVarName);
    if (uiIndex == static_cast<unsigned int>(-1))
        return false;

    BSScript::Variable kValue;
    if (arkVM.GetVariableValue(ahObj, apObjType->GetName(), uiIndex, kValue))
    {
        switch (kValue.GetType().GetRawType())
        {
        case BSScript::TypeInfo::kInt:
            arfValue = static_cast<float>(kValue.GetInt());
            break;
        case BSScript::TypeInfo::kFloat:
            arfValue = kValue.GetFloat();
            break;
        case BSScript::TypeInfo::kBool:
            if (kValue.GetBool())
                arfValue = 1.0f;
            break;
        }
    }
    return true;
}

// The closure of the lambda FindPapyrusObjectOnRef hands to the VM's bound-object walk (captures by reference).
struct lambda_f95be250e8271d8ad375030edbfb2dd7
{
    BSContainer::ForEachResult operator()(BSScript::Object* apObj) const;

    bool& bfound;
    unsigned __int64& hobjHandle;
    const BSFixedString*& pVarName;
    BSTSmartPointer<BSScript::IVirtualMachine>& pvm;
    float& afReturnValue;
};

// src: PC_PDB_2019 0x1404dae10
BSContainer::ForEachResult lambda_f95be250e8271d8ad375030edbfb2dd7::operator()(BSScript::Object* apObj) const
{
    if (apObj)
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo> pobjType = apObj->spType;
        if (pobjType->HasUserFlag(DAT_1459d9d70, true))
        {
            bfound = FUN_1404da810(hobjHandle, pobjType, *pVarName, *pvm, afReturnValue);
        }
    }
    return bfound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1404dae10
#pragma pop_macro("VSLOT")
