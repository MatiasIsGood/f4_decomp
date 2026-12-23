// src/f4staging/f4blk_140b60000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b659a0
namespace f4m_140b659a0 {
// src: PC_PDB_2019 0x140b659a0 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; virtual slots without a name are named by their vtable offset)

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMember(void*, const char*, const Value&, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Boolean = 2,
                VT_Number = 5,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                bool BValue;
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

namespace ModManagerPluginUtility
{
    unsigned int GetNumberOfModsInDataFolder();
}

namespace ModManager
{
    void ShowPlatformModLimit(Scaleform::GFx::Value* apCategoryObject);
}

// .data globals of the game with no name in the shared map:
extern bool DAT_14377ff08;           // a .data byte tested twice: when set, the count is DAT_145a67a24 and the limit is shown
extern unsigned int DAT_145a67a24;   // a .data dword read as the count when that byte is set
extern float DAT_14377fed8;          // a .data float (0.85 in the executable) the count's fraction is compared with

// src: PC_PDB_2019 0x140b659a0
void ModManager::ShowPlatformModLimit(Scaleform::GFx::Value* apCategoryObject)
{
    bool bLimitExist = false;
    if (apCategoryObject)
    {
        double dModCount;
        if (DAT_14377ff08)
            dModCount = static_cast<double>(DAT_145a67a24);
        else
            dModCount = static_cast<double>(ModManagerPluginUtility::GetNumberOfModsInDataFolder());

        if (DAT_14377ff08)
            bLimitExist = true;
        else
            bLimitExist = dModCount / 4294967295.0 >= DAT_14377fed8;   // the count over the constant 4294967295.0; fast math multiplies by its reciprocal

        if (bLimitExist)
        {
            apCategoryObject->SetMember("modCount", Scaleform::GFx::Value(dModCount));
            apCategoryObject->SetMember("modLimit", Scaleform::GFx::Value(4294967295.0));
        }
    }
    apCategoryObject->SetMember("modLimitExist", Scaleform::GFx::Value(bLimitExist));
}
}   // namespace f4m_140b659a0
