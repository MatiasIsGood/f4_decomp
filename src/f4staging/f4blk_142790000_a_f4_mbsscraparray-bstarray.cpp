// src/f4staging/f4blk_142790000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x14279a8d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14279a8d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

// BSFixedString.h is flag-only under Q5; private definition provides ~BSFixedString (0x141b41e60).
class BSFixedString {
public:
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    explicit BSTArray(uint32_t aInitialSize) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor, aInitialSize, sizeof(T));
    }

    ~BSTArray() {
        T* buffer = static_cast<T*>(Allocator::QBuffer());
        if (buffer) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buffer[i].~T();
            }
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(Allocator::QBuffer())[aIndex];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t aInitialSize) : BSTArray<T, BSScrapArrayAllocator>(aInitialSize) {}
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static uint32_t Hash(const Key& arKey);
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static uint32_t Hash(const BSFixedString& arKey) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return crc;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t InitialSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef Storage storage_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class PrevFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, uint32_t aHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PrevFunctor& arPrevFunctor);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;

    struct const_iterator {
        const entry_type* cur;
        const entry_type* end;

        const_iterator(const entry_type* apCur, const entry_type* apEnd) : cur(apCur), end(apEnd) {}

        const_iterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return cur != arOther.cur;
        }
    };

    const_iterator begin() const {
        const_iterator it(0, 0);
        if (pEntries) {
            it.cur = pEntries;
            it.end = pEntries + uiSize;
            while (pEntries && it.cur < it.end && !it.cur->next) {
                ++it.cur;
            }
        }
        return it;
    }

    const_iterator end() const {
        const entry_type* endPtr = pEntries ? pEntries + uiSize : 0;
        return const_iterator(endPtr, endPtr);
    }

    uint32_t size() const {
        return uiSize - uiFreeCount;
    }

    void Reserve(uint32_t aCount) {
        ReserveImpl(aCount);
    }

    bool SetAt(const key_type& arKey, const value_type& arValue) {
        return SetAtImpl(arKey, arValue);
    }

    template <class Functor>
    void ForEach(const Functor& arFunctor) const {
        const_iterator it = begin();
        const_iterator endIt = end();
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != endIt && result == BSContainer::Continue) {
            result = arFunctor(it.cur->key, it.cur->value);
            ++it;
        }
    }

protected:
    void ReserveImpl(uint32_t aCount);

    bool SetAtImpl(const key_type& arKey, const value_type& arValue) {
        uint32_t hash = hash_policy::Hash(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prev;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, hash, arKey, arValue, prev)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

    uint32_t uiPadding00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
    allocator_type m_allocator;
    entry_type* pEntries;
};

template <class Key, class Value>
class BSTScrapHashMap {
public:
    typedef BSTScatterTableTraits<
        Key,
        Value,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
        8> traits_type;

    uint32_t size() const {
        return m_table.size();
    }

    void Reserve(uint32_t aCount) {
        m_table.Reserve(aCount);
    }

    bool SetAt(const Key& arKey, const Value& arValue) {
        return m_table.SetAt(arKey, arValue);
    }

    template <class Functor>
    void ForEach(const Functor& arFunctor) const {
        m_table.ForEach(arFunctor);
    }

private:
    uint64_t uiReserved00;
    BSTScatterTableBase<traits_type> m_table;
};

struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap;

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace BSScript {
    class IVirtualMachine;
    class ErrorLogger;
    class ILoader;
    class ITypeLinkedCallback;
    class IFunction;
    class PropertyGroupInfo;
    class StructTypeInfo;

    class TypeInfo {
    public:
        uint64_t data;
    };

    class Variable {
    public:
        uint64_t raw[2];
    };

    class PropertyTypeInfo;

    class ObjectTypeInfo {
    public:
        uint32_t GetVariableCount() const;
        void GetVariableHash(BSTScrapHashMap<BSFixedString, uint32_t>& arHash, bool abIncludeParents) const;
    };

    namespace ByteCode {
        struct Argument {
            uint64_t raw[2];
        };
    }

    namespace UnlinkedTypes {
        struct Property;
        struct Function;
        struct ObjStruct;

        struct DebugInfo {
            uint64_t raw[13];
        };

        struct ObjVariable {
            uint64_t raw[2];
        };

        struct Object {
            BSFixedString sSourceFilename;
            __int64 CompilationTime;
            BSFixedString sUsername;
            BSFixedString sComputerName;
            bool bHasDebugInfo;
            DebugInfo ObjDebugInfo;
            BSTScrapHashMap<BSFixedString, unsigned char> UserFlagInfo;
            BSFixedString sName;
            BSFixedString sParentClass;
            BSFixedString sDocString;
            bool bConst;
            unsigned int uiUserFlags;
            BSTScrapHashMap<BSFixedString, ObjVariable> Variables;
            BSTScrapHashMap<BSFixedString, Property*> Properties;
            BSTScrapHashMap<BSFixedString, Function*> StaticFunctions;
            BSTScrapHashMap<BSFixedString, ObjStruct*> ChildStructs;
            BSTScrapHashMap<BSFixedString, Function*> EmptyState;
            BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, Function*>*> States;
            unsigned int uiTotalStateFunctions;
            BSTScrapHashMap<BSFixedString, ByteCode::Argument> InitialValues;
            BSFixedString sAutoState;
        };
    }

    namespace Internal {
        struct LinkedType {
            BSFixedString sName;
            BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
            BSTScrapHashMap<BSFixedString, unsigned char> UserFlagCrossRef;
            BSFixedString sDocString;
            BSTScrapHashMap<BSFixedString, TypeInfo> VariablesTypes;
            BSTScrapHashMap<BSFixedString, unsigned int> VariablesFlags;
            BSTScrapHashMap<BSFixedString, bool> VariableConst;
            BSTScrapHashMap<BSFixedString, unsigned int> VariableOrder;
            BSTScrapHashMap<BSFixedString, PropertyTypeInfo> Properties;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> > StaticFunctions;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> > EmptyState;
            BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> >*> States;
            BSScrapArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> > PropertyGroupsA;
            BSFixedString sInitialState;
            BSTScrapHashMap<BSFixedString, Variable> InitialValues;
            unsigned int uiUserFlags;
            bool bValid;
            bool bConst;
        };
    }

    class IObjectProcessor {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor : public IObjectProcessor {
    public:
        IVirtualMachine* pVM;
        ErrorLogger& rErrorHandler;
        ILoader* pLoader;
        ITypeLinkedCallback* pTypeLinkedCallback;
        bool bForceReload;
        BSScrapArray<BSFixedString> LoadedParentsA;
        BSScrapArray<BSFixedString> ObjectsToTypecheckA;
        BSScrapArray<BSFixedString> ProcessQueueA;
        BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rClassMap;
        BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rStructMap;

    protected:
        bool ConvertObjectVariables(UnlinkedTypes::Object const& aUnlinkedClass, Internal::LinkedType& arLinkerOutput);
    };
}

uint32_t FUN_1427a04a0(BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const void* apCompare, uint32_t auiLow, uint32_t auiHigh);
void FUN_1427a05a0(BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const void* apCompare, uint32_t auiLow, uint32_t auiHigh);

template <class T, class Functor, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Functor& arCompare) {
    if (arArray.size > 1) {
        uint32_t uiLow = 0;
        uint32_t uiHigh = arArray.size - 1;
        if (uiLow < uiHigh) {
            uint32_t uiPivot = FUN_1427a04a0(arArray, &arCompare, uiLow, uiHigh);
            if (uiPivot > 0) {
                FUN_1427a05a0(arArray, &arCompare, uiLow, uiPivot - 1);
            }
            if (uiPivot < arArray.size - 1) {
                FUN_1427a05a0(arArray, &arCompare, uiPivot + 1, uiHigh);
            }
        }
    }
}

struct ConvertObjectVarFunctor {
    const BSScript::UnlinkedTypes::Object* unlinkedClass;
    bool* varsValid;
    BSScript::LinkerProcessor* processor;
    BSScript::Internal::LinkedType* linkerOutput;
    BSScrapArray<BSFixedString>* variableOrder;

    BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSScript::UnlinkedTypes::ObjVariable& arVar) const {
        return FUN_14279c7a0(arName, arVar);
    }

    BSContainer::ForEachResult FUN_14279c7a0(const BSFixedString& arName, const BSScript::UnlinkedTypes::ObjVariable& arVar) const;
};

// src: PC_PDB_2019 0x14279a8d0
bool BSScript::LinkerProcessor::ConvertObjectVariables(BSScript::UnlinkedTypes::Object const& aUnlinkedClass, BSScript::Internal::LinkedType& arLinkerOutput) {
    arLinkerOutput.VariablesTypes.Reserve(aUnlinkedClass.Variables.size());
    arLinkerOutput.VariablesFlags.Reserve(aUnlinkedClass.Variables.size());
    arLinkerOutput.InitialValues.Reserve(aUnlinkedClass.InitialValues.size());

    BSScrapArray<BSFixedString> variableOrderA(aUnlinkedClass.Variables.size());

    bool bvarsValid = true;
    ConvertObjectVarFunctor varFunctor;
    varFunctor.unlinkedClass = &aUnlinkedClass;
    varFunctor.varsValid = &bvarsValid;
    varFunctor.processor = this;
    varFunctor.linkerOutput = &arLinkerOutput;
    varFunctor.variableOrder = &variableOrderA;
    aUnlinkedClass.Variables.ForEach(varFunctor);

    ObjectTypeInfo* pParentTypeInfo = arLinkerOutput.pParentTypeInfo;
    uint32_t uiParentVarCount = pParentTypeInfo ? pParentTypeInfo->GetVariableCount() : 0;
    arLinkerOutput.VariableOrder.Reserve(uiParentVarCount + aUnlinkedClass.Variables.size());
    if (pParentTypeInfo) {
        pParentTypeInfo->GetVariableHash(arLinkerOutput.VariableOrder, true);
    }

    ArrayQuickSort(variableOrderA, [](const BSFixedString&, const BSFixedString&) -> bool { return false; });

    for (uint32_t i = 0; i < variableOrderA.size; ++i) {
        arLinkerOutput.VariableOrder.SetAt(variableOrderA[i], i + uiParentVarCount);
    }

    return bvarsValid;
}
}   // namespace f4m_14279a8d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
