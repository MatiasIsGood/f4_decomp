// src/f4staging/f4blk_140bb0000_f_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140bbfa30
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bbfa30 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140bbfa30 (function name, parameters and the locals collector, mouseCollector and kbCollector)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool PushBack(void* apData, const Value& arValue);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(long aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = aiValue; }
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsArray() const { return GetType() == VT_Array; }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline void SetUndefined() { ChangeType(VT_Undefined); }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

        protected:
            ObjectInterface* pObjectInterface;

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
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            __forceinline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        // src: PDB 1.10.155 (class Movie: CreateObject, which has no map name)
        class Movie
        {
        public:
            // src: PDB 1.10.155 (Scaleform::GFx::Movie::CreateObject; no map name)
            void FUN_1420ff480(Value* apValue, const char* apClassName = 0, const Value* apArgs = 0, unsigned int auiArgCount = 0);
        };
    }
}

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41e60 (the destructor); src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x141b426a0 (class BSFixedStringCS and the constructor), 0x141b427e0 (the destructor), 0x141b42a90
// (QLength), 0x141b42900 (QString); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    BSFixedStringCS();
    ~BSFixedStringCS();

    unsigned int QLength() const;
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x1412c1230
namespace UIUtils
{
    void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString);
}

// src: PDB 1.10.155 (enumeration INPUT_DEVICE, the enumerators up to the gamepad)
enum INPUT_DEVICE
{
    ID_NONE = -1,
    ID_KEYBOARD = 0,
    ID_MOUSE = 1,
    ID_GAMEPAD = 2
};

// src: PDB 1.10.155 (enumeration UserEvents::INPUT_CONTEXT_ID, the first enumerator)
namespace UserEvents
{
    enum INPUT_CONTEXT_ID
    {
        ICI_MAIN_GAMEPLAY = 0
    };
}

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the protected constructor the array uses, the destructor,
// operator!=)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TAllocator> friend class BSTArray;

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArrayIterator: the base, the protected constructor the array uses, the destructor,
// operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TAllocator> friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin and end)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name)
    static void FUN_14054f730(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    // src: PC_PDB_2019 0x140bc0e10 (the instance for the set of BSFixedString)
    bool SetAtIfNotPresentImpl(const typename TTraits::LookupType& aKey, const typename TTraits::StoredType& aValue);

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::FUN_14054f730, abFreeMemory); }

private:
    // src: PC_PDB_2019 0x140541080 (the instance for the set of BSFixedString)
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and Clear)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    // src: PC_PDB_2019 0x140bc0830 (the instance for BSFixedString)
    bool GetIsElement(const LookupType& arElem) const;

    bool AddElementUnique(const LookupType& arElem) { return this->SetAtIfNotPresentImpl(arElem, arElem); }

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits; the typedef name is ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base and its private storage-operations base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PDB 1.10.155 (class BSInputDeviceManager: the singleton base and the size)
class BSInputDeviceManager : public BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PDB 1.10.155 (BSInputDeviceManager::QUsingGamepad; no map name)
    bool FUN_141b2bf40() const;

    // src: PC_PDB_2019 0x141b2bea0
    bool GetButtonNameFromID(INPUT_DEVICE aeDevice, int aiButtonID, BSFixedStringCS& arOutName) const;

    uint8_t unknown008[0x30];
};

// src: PDB 1.10.155 (class ControlMap: the singleton base, the context table, the nested types and ForEachRemappableEntry)
class ControlMap : public BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PDB 1.10.155 (struct ControlMap::UserEventMapping: the members the code reads and QInputKey)
    struct UserEventMapping
    {
        int QInputKey() const { return iInputKey; }

        BSFixedString EventID;
        int iInputKey;
        unsigned char byIndexInContext;
        bool bRemappable;
        uint8_t unknown00e[0xa];
    };

    // src: PDB 1.10.155 (struct ControlMap::InputContext)
    struct InputContext
    {
        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappings[3];
    };

    // src: PC_PDB_2019 0x140bbfe80 (the instance for the input mapping collector)
    template <class TFunc>
    void ForEachRemappableEntry(TFunc& arFunc)
    {
        BSTArray<UserEventMapping, BSTArrayHeapAllocator>& rMappings = pControlMapA[UserEvents::ICI_MAIN_GAMEPLAY]->DeviceMappings[arFunc.QDevice()];

        for (BSTArrayIterator<UserEventMapping> iter = rMappings.begin(), iterEnd = rMappings.end(); iter != iterEnd; ++iter)
            if ((*iter).bRemappable)
                arFunc((*iter).EventID, (*iter).QInputKey(), (*iter).byIndexInContext);
    }

    InputContext* pControlMapA[33];
    uint8_t unknown110[0x38];
};

// Placeholders the shared map does not name (src: PDB 1.10.155 for their names): the zero-initialised function-local
// static pinstanceS of the singleton base's QInstancePtr, one per instance, which the game reads where the code calls
// QInstance(), and this file's set of the mapped event names.
extern BSInputDeviceManager* DAT_145a5f668;   // BSInputDeviceManager's pinstanceS
extern ControlMap* DAT_1459da210;             // ControlMap's pinstanceS
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143782458;   // nsStartMenu_InputMapping::CurrentMappingsA

namespace nsStartMenu_InputMapping
{
    // src: PDB 1.10.155 (class InputMappingCollector: the members, the constructors, operator= and QDevice); src:
    // PC_PDB_2019 0x140bc0480 (operator())
    class InputMappingCollector
    {
    public:
        InputMappingCollector(Scaleform::GFx::Movie& arMovie, INPUT_DEVICE aeDevice, Scaleform::GFx::Value& arEntryList, bool abUsePCKey)
            : rMovie(arMovie), eDevice(aeDevice), rEntryList(arEntryList), bUsePCKey(abUsePCKey)
        {
        }

        INPUT_DEVICE QDevice() const { return eDevice; }

        void operator()(const BSFixedString& arMappingName, int aiInputKey, unsigned int uiSortIndex)
        {
            if (!DAT_143782458.GetIsElement(arMappingName))
            {
                Scaleform::GFx::Value mappingObj;
                BSFixedStringCS buttonName;

                DAT_145a5f668->GetButtonNameFromID(eDevice, aiInputKey, buttonName);

                if (buttonName.QLength() > 0)
                {
                    Scaleform::GFx::Value tempVal;

                    rMovie.FUN_1420ff480(&mappingObj);

                    UIUtils::CreateManagedString(rMovie, &tempVal, arMappingName.QString());
                    mappingObj.SetMember("text", tempVal);
                    UIUtils::CreateManagedString(rMovie, &tempVal, buttonName.QString());
                    mappingObj.SetMember(bUsePCKey ? "PCKeyName" : "buttonName", tempVal);
                    mappingObj.SetMember("sortIndex", Scaleform::GFx::Value(static_cast<unsigned long>(uiSortIndex)));
                    mappingObj.SetMember("buttonID", Scaleform::GFx::Value(static_cast<long>(aiInputKey)));

                    rEntryList.PushBack(mappingObj);
                    tempVal.SetUndefined();

                    DAT_143782458.AddElementUnique(arMappingName);
                }
            }
        }

    private:
        InputMappingCollector(const InputMappingCollector&);
        InputMappingCollector& operator=(const InputMappingCollector&);

        Scaleform::GFx::Movie& rMovie;
        INPUT_DEVICE eDevice;
        Scaleform::GFx::Value& rEntryList;
        bool bUsePCKey;
    };

    void DoSendInputMappings(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arEntryList)
    {
        DAT_143782458.Clear(false);

        if (arEntryList.IsArray())
        {
            if (DAT_145a5f668->FUN_141b2bf40())
            {
                InputMappingCollector collector(arMovie, ID_GAMEPAD, arEntryList, false);
                DAT_1459da210->ForEachRemappableEntry(collector);
            }
            else
            {
                InputMappingCollector mouseCollector(arMovie, ID_MOUSE, arEntryList, true);
                DAT_1459da210->ForEachRemappableEntry(mouseCollector);
                InputMappingCollector kbCollector(arMovie, ID_KEYBOARD, arEntryList, true);
                DAT_1459da210->ForEachRemappableEntry(kbCollector);
            }
        }
    }
}
}   // namespace f4m_140bbfa30
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
