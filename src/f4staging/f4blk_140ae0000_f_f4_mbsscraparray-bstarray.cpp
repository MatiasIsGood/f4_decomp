// src/f4staging/f4blk_140ae0000_f_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140aef450
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140aef450 {
// The lists are built in the thread's scrap heap; the game constructs and destroys the element-count base of those
// arrays with its own out-of-line copies.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class BGSInventoryInterface;
class BGSKeyword;
class NiAVObject;
class TESObjectREFR;
class TESWaterForm;
template <class T> class NiPointer;

// src: PC_PDB_2019 (BSTTuple)
template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 (BSScrapArray: BSTArray over the scrap-heap allocator)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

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
    bool empty() const { return size == 0; }
};

// The form types this comparison covers.  src: modding community (ENUM_FORM_ID values)
enum
{
    FORM_ID_ARMOR = 0x1d,
    FORM_ID_WEAPON = 0x2b,
};

// src: modding community (WEAPON_TYPE values)
enum WEAPON_TYPE
{
    WEAPON_TYPE_GRENADE = 10,
    WEAPON_TYPE_MINE = 11,
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle)
    struct Handle
    {
        unsigned int id;
    };
}

// src: modding community (BSTSmallArray: N inline items or a heap block, then the count)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    const T* QBuffer() const { return (uiCapacityAndLocal & 0x80000000) ? aLocal : pHeap; }
    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    unsigned int uiCapacityAndLocal;   // 0x00: the top bit is set while the inline buffer is in use
    union
    {
        T* pHeap;                      // 0x08
        T aLocal[N];                   // 0x08
    };
    unsigned int uiSize;               // 0x10
};

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 0x20 bytes)
class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle hInvHandle;              // 0x00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 0x08
};

// The keyword list of a form, seen through its IKeywordFormBase part.  src: modding community (vtable slot 1)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: modding community (TESBoundObject vtable slots 74-87)
class TESBoundObject : public TESForm
{
public:
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType();
    virtual bool IsAutoCalc();
    virtual void SetAutoCalc(bool abVal);
    virtual void Clone3D(TESObjectREFR* apReplace, NiPointer<NiAVObject>* apClone, bool abDeepClone);
    virtual void UnClone3D(TESObjectREFR* apReplace);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR* apReplace);
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apInstanceData);
    virtual const TBO_InstanceData* GetBaseInstanceData() const;   // slot 87 (+0x2b8)
};

// src: modding community (TESObjectWEAP: the weapon type inside its data)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData;

    bool IsThrown() const { return cWeaponType == WEAPON_TYPE_GRENADE || cWeaponType == WEAPON_TYPE_MINE; }

    char cComponents[0x2cf - 0x20];   // 0x20: the form components and the weapon data ahead of the type
    unsigned char cWeaponType;        // 0x2cf
};

// src: modding community (TESObjectARMO: its keyword list)
class TESObjectARMO : public TESBoundObject
{
public:
    char cComponents[0x210 - 0x20];   // 0x20: the form components ahead of the keywords
    BGSKeywordForm keywords;          // 0x210
};

// src: PC_PDB_2019 (ExtraDataList::GetInstanceData)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (BGSInventoryItem and its stacks)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        unsigned int uiRefCount;    // 0x08
        Stack* pNextStack;          // 0x10
        ExtraDataList* pExtra;      // 0x18
        unsigned int uiCount;       // 0x20
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;    // 0x00
    Stack* pStackData;          // 0x08
};

// src: PC_PDB_2019 (BGSInventoryInterface::RequestInventoryItem)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& aruiHandleID) const;
};

// src: PC_PDB_2019 (CombatFormulas::GetWeaponDisplayRateOfFire)
class CombatFormulas
{
public:
    static float GetWeaponDisplayRateOfFire(const TESObjectWEAP& arWeapon, const TESObjectWEAP::InstanceData* apInstanceData);
};

typedef BSTTuple<const BGSInventoryItem*, unsigned int> ComparisonItem;
typedef BSTTuple<unsigned int, float> TypeInfo;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

namespace PipboyInventoryUtils
{
    bool DoSlotsOverlap(const TESObjectARMO* apArmor, const TESObjectARMO* apOtherArmor);
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<TypeInfo>& arInfo);
    void FillResistTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<TypeInfo>& arInfo, float afScale);
}

// PowerArmor::GetFrameKeyword
BGSKeyword* FUN_1401e2a10();
namespace
{
    // The equipped items an object is compared with.
    void GetComparisonItems(const TESBoundObject* apObject, BSScrapArray<ComparisonItem>& arItems);
}

extern BGSInventoryInterface* DAT_1458d4980;   // the inventory interface
extern Actor* DAT_145aa4388;                   // the player

// The instance data a weapon stack fires with: the stack's own, or the weapon's base data.
__forceinline const TESObjectWEAP::InstanceData* GetWeaponInstanceData(const TESObjectWEAP* apWeapon, const BGSInventoryItem::Stack* apStack)
{
    const TBO_InstanceData* pdata = apStack ? apStack->pExtra->GetInstanceData() : 0;
    if (!pdata)
        pdata = apWeapon->GetBaseInstanceData();
    return reinterpret_cast<const TESObjectWEAP::InstanceData*>(pdata);
}

namespace InventoryUserUIUtils
{
    // src: PC_PDB_2019 0x140aef450
    bool GetIsBetterThanEquipped(const InventoryUserUIInterfaceEntry& arEntry)
    {
        float fdifference = 0.0f;
        const BGSInventoryItem* pitem = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle.id);
        // Q14: the object is stored through a reference, which keeps its null case apart from the test below.
        TESBoundObject* pobject;
        TESBoundObject*& rpobject = pobject;
        rpobject = pitem ? pitem->pObject : 0;
        if (pobject && (pobject->cFormType == FORM_ID_WEAPON || pobject->cFormType == FORM_ID_ARMOR))
        {
            BSScrapArray<ComparisonItem> comparisonItems;
            GetComparisonItems(pobject, comparisonItems);
            const int eformType = pobject->cFormType;
            switch (eformType)
            {
            case FORM_ID_WEAPON:
            {
                const BGSInventoryItem* pcompareItem = 0;
                unsigned int uicompareStack = 0;
                const bool bthrown = static_cast<TESObjectWEAP*>(pobject)->IsThrown();
                for (BSScrapArray<ComparisonItem>::const_iterator it = comparisonItems.begin(), itEnd = comparisonItems.end(); it != itEnd; ++it)
                {
                    const ComparisonItem equipped(*it);
                    const TESObjectWEAP* pequippedWeapon = static_cast<TESObjectWEAP*>(equipped.first->pObject);
                    if (pequippedWeapon)
                    {
                        if ((bthrown && pequippedWeapon->IsThrown()) || (!bthrown && !pequippedWeapon->IsThrown()))
                        {
                            pcompareItem = equipped.first;
                            uicompareStack = equipped.second;
                        }
                    }
                }

                float fcompareRate = 1.0f;
                BSScrapArray<TypeInfo> itemDamageInfo;
                const BGSInventoryItem::Stack* pstack = pitem->GetStackAt(arEntry.usStackIndexA[0]);
                PipboyInventoryUtils::FillDamageTypeInfo(*pitem, pstack, itemDamageInfo);
                float fitemRate = 1.0f;
                const TESObjectWEAP* pweapon = static_cast<TESObjectWEAP*>(pitem->pObject);
                if (pweapon)
                    fitemRate = CombatFormulas::GetWeaponDisplayRateOfFire(*pweapon, GetWeaponInstanceData(pweapon, pstack));

                BSScrapArray<TypeInfo> compareDamageInfo;
                if (!comparisonItems.empty() && pcompareItem)
                {
                    const BGSInventoryItem::Stack* pcompareStack = pcompareItem->GetStackAt(uicompareStack);
                    PipboyInventoryUtils::FillDamageTypeInfo(*pcompareItem, pcompareStack, compareDamageInfo);
                    const TESObjectWEAP* pcompareWeapon = static_cast<TESObjectWEAP*>(pcompareItem->pObject);
                    if (pcompareWeapon)
                        fcompareRate = CombatFormulas::GetWeaponDisplayRateOfFire(*pcompareWeapon, GetWeaponInstanceData(pcompareWeapon, pcompareStack));
                }

                for (BSScrapArray<TypeInfo>::const_iterator it = itemDamageInfo.begin(), itEnd = itemDamageInfo.end(); it != itEnd; ++it)
                {
                    const unsigned int uitype = it->first;
                    float fdamage = fitemRate * it->second;
                    for (BSScrapArray<TypeInfo>::const_iterator itCompare = compareDamageInfo.begin(), itCompareEnd = compareDamageInfo.end(); itCompare != itCompareEnd; ++itCompare)
                    {
                        const TypeInfo compareDamage(*itCompare);
                        if (compareDamage.first == uitype)
                            fdamage -= compareDamage.second * fcompareRate;
                    }
                    fdifference += fdamage;
                }
                break;
            }
            case FORM_ID_ARMOR:
            {
                TESObjectARMO* parmor = static_cast<TESObjectARMO*>(pobject);
                if (!parmor->keywords.HasKeyword(FUN_1401e2a10(), 0))
                {
                    if (PowerArmor::QActorInPowerArmor(*DAT_145aa4388))
                        break;
                }
                else if (!PowerArmor::QActorInPowerArmor(*DAT_145aa4388))
                {
                    break;
                }

                BSScrapArray<TypeInfo> itemResistInfo;
                PipboyInventoryUtils::FillResistTypeInfo(*pitem, pitem->GetStackAt(arEntry.usStackIndexA[0]), itemResistInfo, 1.0f);
                BSScrapArray<TypeInfo> compareResistInfo;
                for (BSScrapArray<ComparisonItem>::const_iterator it = comparisonItems.begin(), itEnd = comparisonItems.end(); it != itEnd; ++it)
                {
                    const ComparisonItem equipped(*it);
                    if (PipboyInventoryUtils::DoSlotsOverlap(parmor, static_cast<TESObjectARMO*>(equipped.first->pObject)))
                        PipboyInventoryUtils::FillResistTypeInfo(*equipped.first, equipped.first->GetStackAt(equipped.second), compareResistInfo, 1.0f);
                }

                for (BSScrapArray<TypeInfo>::const_iterator it = itemResistInfo.begin(), itEnd = itemResistInfo.end(); it != itEnd; ++it)
                {
                    const unsigned int uitype = it->first;
                    float fresist = it->second;
                    for (BSScrapArray<TypeInfo>::const_iterator itCompare = compareResistInfo.begin(), itCompareEnd = compareResistInfo.end(); itCompare != itCompareEnd; ++itCompare)
                    {
                        if (itCompare->first == uitype)
                            fresist -= itCompare->second;
                    }
                    fdifference += fresist;
                }
                break;
            }
            }
        }
        return fdifference > 0.0f;
    }
}
}   // namespace f4m_140aef450
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aef920
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140aef920 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140aef920 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types, the local names DamageValuesPerType and tempVal)

// src: PC_PDB_2019 (BSTArrayConstIterator and BSTArray's const begin() / end(), the shared map's names); src: PDB 1.10.155 (the member)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: its constructor, destructor and const begin() / end())
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (TAllocator::QBuffer())
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    bool empty() const { return size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(TAllocator::data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(TAllocator::data) + size); }
};

// src: PC_PDB_2019 (class BSScrapArray, struct BSTTuple); src: PDB 1.10.155 (BSScrapArray's constructor, BSTTuple's members)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}

    TFirst First;
    TSecond Second;
};

namespace Scaleform
{
    // src: PC_PDB_2019 0x14210ebf0 (RefCountImpl::AddRef); src: PDB 1.10.155 (the base chain; RefCountImpl's own base is not written)
    class RefCountImpl
    {
    public:
        void AddRef();
    };

    template <class TBase, int iStatId>
    class RefCountBaseStatImpl : public TBase
    {
    };

    template <class TObject, int iStatId>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, iStatId>
    {
    };

    // src: PDB 1.10.155 (class Ptr: the counted pointer; the members the function uses)
    template <class TObject>
    class Ptr
    {
    public:
        Ptr(TObject* apObject)
        {
            if (apObject)
                apObject->AddRef();
            pObject = apObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator TObject*() const { return pObject; }

    protected:
        TObject* pObject;
    };

    namespace GFx
    {
        class Value;

        // src: PC_PDB_2019 0x142107210 (Movie::Release); src: PDB 1.10.155 (class Movie and its base)
        class Movie : public RefCountBase<Movie, 327>
        {
        public:
            void Release();
        };

        // src: PDB 1.10.155 (class MovieImpl: the movie the script values belong to)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool PushBack(void*, const Value&);
                bool RemoveElements(void*, unsigned int, int);
                void ObjectRelease(Value*, void*);

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

            protected:
                MovieImpl* pMovieRoot;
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
                VT_UInt = 4,
                VT_Number = 5,
                VT_Array = 9,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsArray() const { return GetType() == VT_Array; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            Movie* GetMovie() const { return pObjectInterface->GetMovieImpl(); }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

            bool RemoveElements(unsigned int auiIndex, int aiCount = -1)
            {
                return pObjectInterface->RemoveElements(mValue.pData, auiIndex, aiCount);
            }

            bool ClearElements()
            {
                return RemoveElements(0);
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
                unsigned long UIValue;
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiArgCount);

class BGSInventoryItem;

// src: PDB 1.10.155 (enum BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct FillEquippedDamageTypesFunctor;

// The call operator of this function's lambda (src: PDB 1.10.155): the shared map has no name at this address.
BSContainer::ForEachResult FUN_140af2c00(const FillEquippedDamageTypesFunctor* apClosure, const BGSInventoryItem& arItem);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PC_PDB_2019 0x140af6110 (the closure's name); src: PDB 1.10.155 (its capture DamageValuesPerType)
struct FillEquippedDamageTypesFunctor
{
    FillEquippedDamageTypesFunctor(BSScrapArray<BSTTuple<unsigned int, float> >& arDamageValuesPerType) : DamageValuesPerType(arDamageValuesPerType) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return FUN_140af2c00(this, arItem); }

    BSScrapArray<BSTTuple<unsigned int, float> >& DamageValuesPerType;
};

// src: PC_PDB_2019 0x140af6110 (class TESObjectREFR: only the member the code calls)
class TESObjectREFR
{
public:
    void ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const;
};

namespace InventoryUserUIUtils
{
    void GetTotalDamageTypesInfo(Scaleform::GFx::Value& aInfoArray);
}

// a .data global with no name in the shared map: the reference whose equipped items are walked
extern TESObjectREFR* DAT_145aa4388;

// src: PC_PDB_2019 0x140aef920
void InventoryUserUIUtils::GetTotalDamageTypesInfo(Scaleform::GFx::Value& aInfoArray)
{
    if (aInfoArray.IsArray())
    {
        BSScrapArray<BSTTuple<unsigned int, float> > DamageValuesPerType;
        DAT_145aa4388->ForEachEquippedItem(FillEquippedDamageTypesFunctor(DamageValuesPerType));

        aInfoArray.ClearElements();

        Scaleform::Ptr<Scaleform::GFx::Movie> pMovie = aInfoArray.GetMovie();
        Scaleform::GFx::Value tempVal;
        for (BSTTuple<unsigned int, float> damage : DamageValuesPerType)
        {
            FUN_1420ff480(pMovie, &tempVal, 0, 0, 0);
            tempVal.SetMember("type", static_cast<unsigned long>(damage.First));
            tempVal.SetMember("value", damage.Second);
            aInfoArray.PushBack(tempVal);
        }
    }
}
}   // namespace f4m_140aef920
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aefb70
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140aefb70 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140aefb70 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types, the local names TotalResistanceValues,
// SlotResistanceValues, tempArray and tempVal)

// src: PC_PDB_2019 (BSTArrayConstIterator and BSTArray's const begin() / end(), the shared map's names); src: PDB 1.10.155 (the member and the declared destructor)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: its constructor, destructor and const begin() / end())
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (TAllocator::QBuffer())
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data) + size); }
};

// src: PC_PDB_2019 (class BSScrapArray, struct BSTTuple); src: PDB 1.10.155 (BSScrapArray's constructor, BSTTuple's members and its declared copy constructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arOther);

    TFirst First;
    TSecond Second;
};

namespace Scaleform
{
    // src: PC_PDB_2019 0x14210ebf0 (RefCountImpl::AddRef); src: PDB 1.10.155 (the base chain; RefCountImpl's own base is not written)
    class RefCountImpl
    {
    public:
        void AddRef();
    };

    template <class TBase, int iStatId>
    class RefCountBaseStatImpl : public TBase
    {
    };

    template <class TObject, int iStatId>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, iStatId>
    {
    };

    // src: PDB 1.10.155 (class Ptr: the counted pointer; the members the function uses)
    template <class TObject>
    class Ptr
    {
    public:
        Ptr(TObject* apObject)
        {
            if (apObject)
                apObject->AddRef();
            pObject = apObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator TObject*() const { return pObject; }
        TObject* operator->() const { return pObject; }

    protected:
        TObject* pObject;
    };

    namespace GFx
    {
        class Value;

        // src: PC_PDB_2019 0x142107210 (Movie::Release); src: PDB 1.10.155 (class Movie and its base)
        class Movie : public RefCountBase<Movie, 327>
        {
        public:
            void CreateArray(Value* apValue);
            void Release();
        };

        // src: PDB 1.10.155 (class MovieImpl: the movie the script values belong to)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool PushBack(void*, const Value&);
                bool RemoveElements(void*, unsigned int, int);
                void ObjectRelease(Value*, void*);

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

            protected:
                MovieImpl* pMovieRoot;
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
                VT_UInt = 4,
                VT_Number = 5,
                VT_Array = 9,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsArray() const { return GetType() == VT_Array; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            Movie* GetMovie() const { return pObjectInterface->GetMovieImpl(); }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

            bool RemoveElements(unsigned int auiIndex, int aiCount = -1)
            {
                return pObjectInterface->RemoveElements(mValue.pData, auiIndex, aiCount);
            }

            bool ClearElements()
            {
                return RemoveElements(0);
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
                unsigned long UIValue;
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiArgCount);

class BGSInventoryItem;

// src: PDB 1.10.155 (enum BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct FillEquippedResistTypesClosure;

// The call operator of this function's lambda (src: PDB 1.10.155): the shared map has no name at this address.
BSContainer::ForEachResult FUN_140af2c70(const FillEquippedResistTypesClosure* apClosure, const BGSInventoryItem& arItem);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The struct's name is our own word: the shared map names no type for this closure.
// src: PDB 1.10.155 (its captures TotalResistanceValues and SlotResistanceValues)
struct FillEquippedResistTypesClosure
{
    FillEquippedResistTypesClosure(BSScrapArray<BSTTuple<unsigned int, float> >& arTotalResistanceValues,
                                   BSScrapArray<BSTTuple<unsigned int, float> > (&arSlotResistanceValues)[9])
        : TotalResistanceValues(arTotalResistanceValues), SlotResistanceValues(arSlotResistanceValues)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return FUN_140af2c70(this, arItem); }

    BSScrapArray<BSTTuple<unsigned int, float> >& TotalResistanceValues;
    BSScrapArray<BSTTuple<unsigned int, float> > (&SlotResistanceValues)[9];
};

// src: PDB 1.10.155 (class TESObjectREFR: only the member the code calls)
class TESObjectREFR
{
public:
    // TESObjectREFR::ForEachEquippedItem (src: PDB 1.10.155), this lambda's instance: the shared map has no real name at
    // this address.
    void FUN_140af6060(const FillEquippedResistTypesClosure& arFunctor) const;
};

namespace InventoryUserUIUtils
{
    void GetTotalResistTypesInfo(Scaleform::GFx::Value& aTotalInfoArray, Scaleform::GFx::Value& aSlotInfoArray);
}

// a .data global with no name in the shared map: the player reference, whose equipped items are walked (pPlayer, src: PDB 1.10.155)
extern TESObjectREFR* DAT_145aa4388;

// src: PC_PDB_2019 0x140aefb70
void InventoryUserUIUtils::GetTotalResistTypesInfo(Scaleform::GFx::Value& aTotalInfoArray, Scaleform::GFx::Value& aSlotInfoArray)
{
    if (aTotalInfoArray.IsArray() && aSlotInfoArray.IsArray())
    {
        BSScrapArray<BSTTuple<unsigned int, float> > TotalResistanceValues;
        BSScrapArray<BSTTuple<unsigned int, float> > SlotResistanceValues[9];
        DAT_145aa4388->FUN_140af6060(FillEquippedResistTypesClosure(TotalResistanceValues, SlotResistanceValues));

        aTotalInfoArray.ClearElements();

        Scaleform::Ptr<Scaleform::GFx::Movie> pMovie = aTotalInfoArray.GetMovie();
        Scaleform::GFx::Value tempVal;
        for (const BSTTuple<unsigned int, float>& resist : TotalResistanceValues)
        {
            FUN_1420ff480(pMovie, &tempVal, 0, 0, 0);
            tempVal.SetMember("type", static_cast<unsigned long>(resist.First));
            tempVal.SetMember("value", resist.Second);
            aTotalInfoArray.PushBack(tempVal);
        }

        aSlotInfoArray.ClearElements();
        Scaleform::GFx::Value tempArray;
        for (unsigned int uiSlot = 0; uiSlot < 9; ++uiSlot)
        {
            pMovie->CreateArray(&tempArray);
            for (const BSTTuple<unsigned int, float>& resist : SlotResistanceValues[uiSlot])
            {
                FUN_1420ff480(pMovie, &tempVal, 0, 0, 0);
                tempVal.SetMember("type", static_cast<unsigned long>(resist.First));
                tempVal.SetMember("value", resist.Second);
                tempArray.PushBack(tempVal);
            }
            aSlotInfoArray.PushBack(tempArray);
        }
    }
}
}   // namespace f4m_140aefb70
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
