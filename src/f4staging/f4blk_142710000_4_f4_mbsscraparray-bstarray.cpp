// src/f4staging/f4blk_142710000_4_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>

// @f4 0x142714140
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142714140 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage;

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);
    bool operator==(const BSFixedString& aRhs) const { return pData == aRhs.pData; }

    static __forceinline const BSFixedString& QEmptyStringInline();

    BSStringPool::Entry* pData;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern void FUN_142b57d10();

__forceinline const BSFixedString& BSFixedString::QEmptyStringInline()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray(unsigned int auiReserve, unsigned int auiSize)
    {
        ScrapArrayFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        size = 0;
        bool bReserved = InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                        Max(auiSize, auiReserve), sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (bReserved && auiSize) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0; i < auiSize; ++i, ++pItem) {
                new (pItem) T;
            }
            size = auiSize;
        }
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0, uiCount = size; i < uiCount; ++i, ++pItem) {
                pItem->~T();
            }
            Deallocate();
            size = 0;
        }
    }
    static unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }
    bool empty() const { return size == 0; }
    T* begin() { T* p = static_cast<T*>(data); if (empty()) p = 0; return p; }
    T* end() { return empty() ? 0 : static_cast<T*>(data) + size; }
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    struct const_iterator {
        const_iterator(const Entry* apEntry, const Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        bool AtEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        const Entry& operator*() const { return *pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pEntries) {
            it.pEntry = pEntries;
            it.pEnd = pEntries + uiCapacity;
            while (it.AtEmpty()) {
                ++it.pEntry;
            }
        }
        return it;
    }
    const_iterator end() const
    {
        const Entry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + uiCapacity;
        }
        return const_iterator(pEnd, pEnd);
    }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class F>
    __forceinline void ForEach(F aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        for (BSContainer::ForEachResult eResult = BSContainer::kContinue; it != itEnd && eResult == BSContainer::kContinue; ++it) {
            eResult = aFunctor(*it);
        }
    }

    static unsigned int Hash(const K& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        return uiHash;
    }
    __forceinline bool GetAt(const K& arKey, V& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->second;
        }
        return bFound;
    }

    __forceinline const Entry* Find(const K& arKey) const
    {
        unsigned int uiHash = Hash(arKey);
        const Entry* pResult = 0;
        if (pEntries) {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->first == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned int uiPad;        // 0x00
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiGood;       // 0x0C
    const Entry* pSentinel;    // 0x10
    void* pAllocator;          // 0x18
    const Entry* pEntries;     // 0x20
};

struct BSTHashMapPad {
    unsigned __int64 uiPad;
};

template <class K, class V>
class BSTHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

namespace BSScript {
class TypeInfo {
public:
    unsigned __int64 uiData;
};
bool TypeAsString(const TypeInfo& akTypeInfo, BSFixedString& arsTypeAsString);

class ObjectTypeInfo {
public:
    TypeInfo GetVariable(const BSFixedString& asName, bool abCheckValid) const;
};

namespace Internal {
class WritableStringTable {
public:
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;

    __forceinline bool WriteStringInline(BSStorage& arOutput, const BSFixedString& aString) const
    {
        unsigned int uiIndex;
        return pStringMap->GetAt(aString, uiIndex) && WriteSizedInt(uiIndex, arOutput);
    }

    void* pStrings;                                    // 0x00
    BSTHashMap<BSFixedString, unsigned int>* pStringMap;   // 0x08

private:
    bool WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const;
};
}
}

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct OrderNamesClosure {
    __forceinline BSContainer::ForEachResult operator()(const BSTScatterTableEntry<BSFixedString, unsigned int>& aEntry) const
    {
        bSuccess = aEntry.second >= auiOffset;
        if (bSuccess) {
            unsigned int uiIndex = aEntry.second - auiOffset;
            bSuccess = uiIndex < arNames.size && arNames[uiIndex] == BSFixedString::QEmptyStringInline();
            if (bSuccess) {
                arNames[uiIndex] = aEntry.first;
            }
        }
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& bSuccess;
    BSScrapArray<BSFixedString>& arNames;
    const unsigned int& auiOffset;
};

struct VariableTypeClosure {
    const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo;
};

struct BSTArrayIterator {
    BSTArrayIterator(BSFixedString* apItem) : pItem(apItem) {}
    BSFixedString* pItem;
};

static __forceinline bool WriteVarEntry(BSStorage& arOutput,
                                        const BSScript::Internal::WritableStringTable& arStringTable,
                                        const VariableTypeClosure& aGetType, const BSFixedString& asName)
{
    BSScript::TypeInfo type = aGetType.apObjTypeInfo->GetVariable(asName, true);
    bool bWritten = arStringTable.WriteString(arOutput, asName);
    BSFixedString sType;
    BSScript::TypeAsString(type, sType);
    return bWritten && arStringTable.WriteStringInline(arOutput, sType);
}

// BSScript::Internal::`anonymous namespace'::SortAndWriteVarEntries<lambda> (BSScriptUtilities.cpp). The template
// argument is the aGetType lambda, so the target keeps its FUN_ name; the lambda and the ForEach visitor are inlined.
// src: PC_PDB_2019 0x142714140
bool FUN_142714140(BSStorage& arOutput, const BSScript::Internal::WritableStringTable& arStringTable,
                   const BSTScrapHashMap<BSFixedString, unsigned int>& arVariableHash, unsigned int auiOffset,
                   const VariableTypeClosure& aGetType)
{
    BSScrapArray<BSFixedString> orderedNamesA(arVariableHash.size(), arVariableHash.size());
    bool bSuccess = true;
    OrderNamesClosure orderNames = {bSuccess, orderedNamesA, auiOffset};
    arVariableHash.ForEach(orderNames);

    if (bSuccess) {
        for (BSTArrayIterator itName = orderedNamesA.begin(), itEnd = orderedNamesA.end(); itName.pItem != itEnd.pItem; ++itName.pItem) {
            bSuccess = WriteVarEntry(arOutput, arStringTable, aGetType, *itName.pItem);
            if (!bSuccess) {
                break;
            }
        }
    }
    return bSuccess;
}
}   // namespace f4m_142714140
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
