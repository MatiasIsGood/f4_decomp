// src/f4staging/f4blk_141270000_1_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141271f10
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141271f10 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141271f10 (function name and local)
// src: PDB 1.10.155 (class, member, layout, and names of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template, member, conversion and dereference)
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value;

        // src: PDB 1.10.155 (class Movie: CreateArray); src: PC_PDB_2019 (the base is a gap here)
        class Movie
        {
        public:
            void CreateArray(Value* apValue);
        };

        // src: PDB 1.10.155 (class Value: the script value; the members; the destructor releases a managed object)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool SetArraySize(void*, unsigned int);
                void ObjectRelease(Value*, void*);

                unsigned char unknown008[0x8];  // the PDB's leading base is a gap here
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
                VT_Null = 1,
                VT_Boolean = 2,
                VT_Int = 3,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetArraySize(unsigned int auiSize) { return pObjectInterface->SetArraySize(mValue.pData, auiSize); }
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
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(QBuffer()); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(QBuffer()) + size; }
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(QBuffer()); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size; }
    T* QBuffer() { return static_cast<T*>(TAllocator::QBuffer()); }
    const T* QBuffer() const { return static_cast<const T*>(TAllocator::QBuffer()); }
};

// src: PDB 1.10.155 (class PipboyObject)
struct PipboyObject
{
    uint8_t unknown000[0x98];
};

// src: PDB 1.10.155 (class PipboyInventoryData: SortedItems at +0x150; the size, 0x198)
class PipboyInventoryData
{
public:
    // src: PDB 1.10.155 (member template)
    template <class TFunctor>
    void ForEachItem(const TFunctor& arFunc) const;

    uint8_t unknown000[0x150];
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;  // 150
};

// src: PDB 1.10.155 (class PipboyDataManager: InventoryData at +0x358; the size, 0xd48)
class PipboyDataManager
{
public:
    uint8_t unknown000[0x358];
    PipboyInventoryData InventoryData;  // 358
};

// The data manager singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base (src: PDB 1.10.155), which the
// game reads where the code asks for the data manager.
extern PipboyDataManager* DAT_1458d0af0;

class FavoritesMenu;

// The lambda of this function, written out as the closure the compiler generates (its constructor, its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the constructor, the captured locals' names; the closure named as the shared map names it)
class lambda_eaef85d283fa556c9c45e047921135dd
{
public:
    lambda_eaef85d283fa556c9c45e047921135dd(FavoritesMenu* _This, Scaleform::GFx::Value& _FavInfoArray)
        : __this(_This), favInfoArray(_FavInfoArray) {}
    int operator()(PipboyObject* apItem) const;

    class FavoritesMenu* __this;
    Scaleform::GFx::Value& favInfoArray;
};

// src: PDB 1.10.155 (PipboyInventoryData::ForEachItem, the instance for this function's lambda; the game inlines it here)
template <>
inline void PipboyInventoryData::ForEachItem<lambda_eaef85d283fa556c9c45e047921135dd>(
    const lambda_eaef85d283fa556c9c45e047921135dd& arFunc) const
{
    for (PipboyObject* pItem : SortedItems)
    {
        if (arFunc(pItem) != BSContainer::Continue)
            break;
    }
}

// src: PDB 1.10.155 (class, member, base; the size, 0x148)
class FavoritesMenu
{
public:
    void PopulateFavorites();

    // base GameMenuBase is a gap; MenuObj at +0x20, pUIMovie at +0x40 (src: PDB 1.10.155)
    uint8_t unknown000[0x20];
    Scaleform::GFx::Value MenuObj;                 // 20
    Ptr<Scaleform::GFx::Movie> pUIMovie;           // 40
};

void FavoritesMenu::PopulateFavorites()
{
    Scaleform::GFx::Value favInfoArray;
    pUIMovie->CreateArray(&favInfoArray);
    favInfoArray.SetArraySize(12);
    DAT_1458d0af0->InventoryData.ForEachItem(lambda_eaef85d283fa556c9c45e047921135dd(this, favInfoArray));
    MenuObj.SetMember("favInfoArray", favInfoArray);
}
}   // namespace f4m_141271f10
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
