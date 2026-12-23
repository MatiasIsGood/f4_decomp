// src/f4staging/f4blk_141310000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14131f2f0
namespace f4m_14131f2f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    const char* QString() const;
    void* pData;
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

int FormatTextBuffer(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace BSScript
{
    class IComplexType
    {
    public:
        virtual void Destroy(unsigned int auiFlags);
        virtual unsigned int GetRawType() const = 0;
        volatile long refCount;
        unsigned int pad0C;
    };

    class IFunction
    {
    public:
        virtual void Destroy(unsigned int auiFlags);
        volatile long refCount;
    };

    template <class T>
    class SmartPtr
    {
    public:
        SmartPtr() : p(0) {}
        ~SmartPtr() { if (p) Release(p); }
        SmartPtr(T* ap) : p(ap) { if (p) _InterlockedIncrement(&p->refCount); }
        SmartPtr(const SmartPtr& arOther) : p(arOther.p) { if (p) _InterlockedIncrement(&p->refCount); }
        SmartPtr& operator=(const SmartPtr& arOther)
        {
            T* ap = arOther.p;
            T* old = p;
            if (ap != old)
            {
                if (ap) _InterlockedIncrement(&ap->refCount);
                p = ap;
                if (old) Release(old);
            }
            return *this;
        }
        SmartPtr& operator=(T* ap)
        {
            if (ap != p)
            {
                T* old = p;
                p = ap;
                if (ap) _InterlockedIncrement(&ap->refCount);
                if (old) Release(old);
            }
            return *this;
        }
        operator T*() const { return p; }
        T* operator->() const { return p; }
        static void Release(T* ap) { if (_InterlockedDecrement(&ap->refCount) == 0) ap->Destroy(1); }
        T* p;
    };

    class TypeInfo
    {
    public:
        TypeInfo() : data(0) {}
        TypeInfo& operator=(unsigned int auiRaw) { *(unsigned int*)&data = auiRaw; return *this; }
        bool IsArrayRaw(unsigned int v) const { return (v - 0xb) <= 6 || (data & 1) != 0; }
        unsigned int GetRawType() const
        {
            unsigned int v = (unsigned int)data;
            unsigned int result = v;
            if (v >= 0x12)
            {
                IComplexType* pComplex = (IComplexType*)(IsArrayRaw(v) ? (data & ~(unsigned __int64)1) : data);
                result = pComplex->GetRawType() + (IsArrayRaw(v) ? 10 : 0);
            }
            return result;
        }
        unsigned __int64 data;
    };

    class PropertyTypeInfo
    {
    public:
        BSFixedString parentObjName;
        BSFixedString propertyName;
        TypeInfo type;
        unsigned int permissions;
        SmartPtr<IFunction> getFunction;
        SmartPtr<IFunction> setFunction;
        unsigned int autoVarIndex;
        unsigned int userFlags;
        BSFixedString docString;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        PropertyTypeInfo GetProperty(const BSFixedString& aName, bool abSearchParents) const;
        bool GetVariableIsConst(unsigned int auiIndex, bool abSearchParents) const;
        BSFixedString name;
        SmartPtr<ObjectTypeInfo> parentTypeInfo;
        ObjectTypeInfo* GetParent() const { return parentTypeInfo.p; }
    };

    class Variable
    {
    public:
        Variable() : value(0) { varType = 0u; }
        ~Variable() { Cleanup(); }
        TypeInfo varType;
        unsigned __int64 value;
    private:
        void Cleanup();
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aArg) : arg(aArg) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const { arMessage = cache; }
            T arg;
            BSFixedString cache;
        };
    }

    class IObjectHandlePolicy
    {
    public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;
    };

    class IVirtualMachine
    {
    public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy() const;
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void PostError(const ICachedErrorMessage* apMessage, unsigned int auiSeverity);
    };

    namespace BoundScript
    {
        class SimpleValue;
    }

}

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry;

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    unsigned __int64 pad00;
    Entry* entries;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    unsigned __int64 pad00;
    unsigned int pad08;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    const void* sentinel;
    typename Traits::entry_type* entries;
    template <class T> friend class BSTScatterTableKernel;
private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue, F& arFunctor);

    void Rehash() { BSTScatterTableBase<Traits>::Rehash(); }
};

typedef BSTScatterTableTraits<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage> >, 8> VariableTableTraits;

namespace BSScript
{
    typedef BSTScatterTableKernel<VariableTableTraits> VariableTable;

    class ScriptObject
    {
    public:
        unsigned __int64 pad00;
        VariableTable variables;
    };
}

namespace GameScript
{
namespace
{
    class ConvertPropertyFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BSFixedString& asPropName, const BSScript::BoundScript::SimpleValue& aValue);
    private:
        bool ConvertSimpleValueToVar(const BSScript::BoundScript::SimpleValue& aValue, const BSScript::TypeInfo& aType, const BSFixedString& asName, const char* apLabel, BSScript::Variable& arVar);

        unsigned __int64 mHandle;
        BSScript::ObjectTypeInfo* mpTypeInfo;
        BSScript::IVirtualMachine* mpVM;
        unsigned __int64 pad18;
        BSScript::ScriptObject* mpObject;
        unsigned int mCount;
        bool mbConstOnly;
    };

    extern const char DAT_142d8f900[];

    class AutoMemContextScope
    {
    public:
        AutoMemContextScope() : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x14; }
        ~AutoMemContextScope() { DAT_146a8c9c0 = uiSaved; }
        uint32_t uiSaved;
    };

    BSContainer::ForEachResult ConvertPropertyFunctor::operator()(const BSFixedString& asPropName, const BSScript::BoundScript::SimpleValue& aValue) // src: PC_PDB_2019 0x14131f2f0
    {
        if ((*(const unsigned int*)&aValue & 0xffff0000) != 0x30000)
        {
            BSScript::PropertyTypeInfo propType = mpTypeInfo->GetProperty(asPropName, true);
            if (propType.type.GetRawType() == 0)
            {
                BSScript::SmartPtr<BSScript::ObjectTypeInfo> pParent = mpTypeInfo->parentTypeInfo;
                while (pParent && propType.type.GetRawType() == 0)
                {
                    propType = pParent->GetProperty(asPropName, true);
                    pParent = pParent->GetParent();
                }
            }

            if (mbConstOnly && (propType.autoVarIndex == 0xffffffffu || !mpTypeInfo->GetVariableIsConst(propType.autoVarIndex, true)))
            {
                ++mCount;
            }
            else
            {
                AutoMemContextScope memScope;
                if (propType.type.GetRawType() != 0)
                {
                    BSScript::Variable newVar;
                    if (ConvertSimpleValueToVar(aValue, BSScript::TypeInfo(propType.type), asPropName, "Property", newVar))
                    {
                        BSScript::VariableTable& table = mpObject->variables;
                        uint32_t crc;
                        BSCRC32::GenerateCRC(crc, (unsigned __int64)asPropName.pData, 0);
                        uint32_t hash = crc;
                        BSScript::VariableTable::NoOpPreviousValueFunctor f;
                        while (!table.SetAt(table.entries, hash, asPropName, newVar, f))
                            table.Rehash();
                    }
                    else
                    {
                        ++mCount;
                    }
                }
                else
                {
                    BSFixedString sobjAttachedToString;
                    mpVM->GetObjectHandlePolicy()->ConvertHandleToString(mHandle, sobjAttachedToString);
                    char buf[0x200];
                    const char* pObjStr = sobjAttachedToString.QString();
                    const char* pTypeName = mpTypeInfo->name.QString();
                    const char* pPropName = asPropName.QString();
                    FormatTextBuffer(buf, 0x200, DAT_142d8f900, pPropName, pTypeName, pObjStr);
                    {
                        BSScript::IVirtualMachine* pVM = mpVM;
                        BSScript::Internal::CachedErrorMessageImpl<char*> smsg(buf);
                        pVM->PostError(&smsg, 1);
                    }
                    ++mCount;
                }
            }
        }
        else
        {
            ++mCount;
        }
        return BSContainer::kContinue;
    }
}
}
}   // namespace f4m_14131f2f0
