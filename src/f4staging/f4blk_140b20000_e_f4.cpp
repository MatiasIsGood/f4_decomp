// src/f4staging/f4blk_140b20000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b2ebb0
namespace f4m_140b2ebb0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask   = VTC_ConvertBit | 0x0F
            };

            enum ValueType
            {
                VT_Undefined     = 0x00,
                VT_Null          = 0x01,
                VT_Boolean       = 0x02,
                VT_Int           = 0x03,
                VT_UInt          = 0x04,
                VT_Number        = 0x05,
                VT_String        = 0x06,
                VT_StringW       = 0x07,
                VT_Object        = 0x08,
                VT_Array         = 0x09,
                VT_DisplayObject = 0x0A
            };

            union ValueUnion
            {
                int32_t IValue;
                uint32_t UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apVal, void* apObj);
                void ObjectRelease(Value* apVal, void* apObj);
                bool SetMember(void* apData, const char* apName, const Value& arVal, bool abIsDobj);
                uint32_t GetArraySize(void* apData) const;
                bool GetElement(void* apData, uint32_t auiIdx, Value* apVal) const;
                bool SetElement(void* apData, uint32_t auiIdx, const Value& arVal);
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            Value(const Value& arSrc) : pObjectInterface(0), Type(arSrc.Type)
            {
                mValue = arSrc.mValue;
                DataAux = arSrc.DataAux;
                if (arSrc.IsManagedValue())
                {
                    AcquireManagedValue(arSrc);
                }
            }

            ~Value()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                Type = VT_Undefined;
            }

            ValueType GetType() const
            {
                return static_cast<ValueType>(Type & VTC_TypeMask);
            }

            bool IsManagedValue() const
            {
                return (Type & VTC_ManagedBit) != 0;
            }

            bool IsDisplayObject() const
            {
                return GetType() == VT_DisplayObject;
            }

            void ChangeType(ValueType aeType)
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                Type = aeType;
            }

            void SetUInt(uint32_t auiVal)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiVal;
            }

            uint32_t GetArraySize() const
            {
                return pObjectInterface->GetArraySize(mValue.pData);
            }

            bool GetElement(uint32_t auiIdx, Value* apVal) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIdx, apVal);
            }

            bool SetElement(uint32_t auiIdx, const Value& arVal)
            {
                return pObjectInterface->SetElement(mValue.pData, auiIdx, arVal);
            }

            bool SetMember(const char* apName, const Value& arVal)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arVal, IsDisplayObject());
            }

        private:
            void AcquireManagedValue(const Value& arSrc)
            {
                pObjectInterface = arSrc.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;
        };
    }
}

namespace
{
    class ComponentCountVerifyFunc
    {
    public:
        virtual ~ComponentCountVerifyFunc();

        ComponentCountVerifyFunc(
            Scaleform::GFx::Value& aCategoryList,
            Scaleform::GFx::Value& aComponentsEntryList);

        uint32_t uiMatchCount;
        Scaleform::GFx::Value CategoryList;
        Scaleform::GFx::Value ComponentsEntryList;
    };

    // src: PC_PDB_2019 0x140b2ebb0
    ComponentCountVerifyFunc::ComponentCountVerifyFunc(
        Scaleform::GFx::Value& aCategoryList,
        Scaleform::GFx::Value& aComponentsEntryList)
        : uiMatchCount(0),
          CategoryList(aCategoryList),
          ComponentsEntryList(aComponentsEntryList)
    {
        for (uint32_t i = 0; i < CategoryList.GetArraySize(); ++i)
        {
            Scaleform::GFx::Value accountedFor;
            Scaleform::GFx::Value currComponent;
            CategoryList.GetElement(i, &currComponent);
            accountedFor.SetUInt(0);
            currComponent.SetMember("accountedFor", accountedFor);
            CategoryList.SetElement(i, currComponent);
            Scaleform::GFx::Value currObj;
            ComponentsEntryList.GetElement(i, &currObj);
            currObj.SetMember("accountedFor", accountedFor);
        }
    }
}
}   // namespace f4m_140b2ebb0
