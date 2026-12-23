// src/f4staging/f4blk_142790000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14279b610
namespace f4m_14279b610 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;
namespace BSContainer { enum ForEachResult { Stop, Continue }; }

namespace BSScript {
class ObjectTypeInfo;
typedef BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ParentTypePtr;
namespace UnlinkedTypes {
struct ObjStruct;
struct ChildStructTable {
    struct Entry {
        BSFixedString key;
        ObjStruct* value;
        Entry* next;
    };
    void* scrapHeap;
    unsigned int policy, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
struct Iterator {
  enum Position { First, Last };
  const Entry *current, *limit;
  Iterator(unsigned capacity, const Entry *data, Position pos)
      : current(0), limit(0) {
    if (pos == First) {
      if (data) {
        limit = data + capacity;
        current = data;
        while (!atOccupiedOrEnd())
          ++current;
      }
    } else {
      current = data ? data + capacity : 0;
      limit = current;
    }
  }
  bool atOccupiedOrEnd() const { return current >= limit || current->next != 0; }
  Iterator &operator++() {
    do {
      ++current;
    } while (current < limit && !current->next);
    return *this;
  }
  bool operator!=(const Iterator &other) const {
    return current != other.current;
  }
};
    template<class Visitor>
    __forceinline void ForEach(const Visitor& visitor) const {
        Iterator it(capacity, entries, Iterator::First);
        Iterator end(capacity, entries, Iterator::Last);
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end && result == BSContainer::Continue) {
            result = visitor(it.current->key, it.current->value);
            ++it;
        }
    }
};
struct Object {
    unsigned char objectMetadataAndMembers[0x170];
    ChildStructTable ChildStructs;
};
}
class LinkerProcessor {
protected:
    void ConvertChildStructs(const UnlinkedTypes::Object& aUnlinkedClass,
                             const ParentTypePtr& apParentType, bool abForceReload);
};
struct CreateChildStruct {
    const UnlinkedTypes::Object& object;
    LinkerProcessor* linker;
    const ParentTypePtr& parent;
    bool& forceReload;
    BSContainer::ForEachResult operator()(const BSFixedString&, UnlinkedTypes::ObjStruct*) const;
};
struct LinkChildStruct {
    const UnlinkedTypes::Object& object;
    LinkerProcessor* linker;
    BSContainer::ForEachResult operator()(const BSFixedString&, UnlinkedTypes::ObjStruct*) const;
};
}
extern BSContainer::ForEachResult FUN_14279e3c0(const BSScript::CreateChildStruct*, const BSFixedString&, BSScript::UnlinkedTypes::ObjStruct*);
extern BSContainer::ForEachResult FUN_14279e660(const BSScript::LinkChildStruct*, const BSFixedString&, BSScript::UnlinkedTypes::ObjStruct*);
namespace BSScript {
inline BSContainer::ForEachResult CreateChildStruct::operator()(const BSFixedString& key, UnlinkedTypes::ObjStruct* child) const {
    return FUN_14279e3c0(this, key, child);
}
inline BSContainer::ForEachResult LinkChildStruct::operator()(const BSFixedString& key, UnlinkedTypes::ObjStruct* child) const {
    return FUN_14279e660(this, key, child);
}
// src: PC_PDB_2019 0x14279b610
void LinkerProcessor::ConvertChildStructs(const UnlinkedTypes::Object& aUnlinkedClass,
                                         const ParentTypePtr& apParentType, bool abForceReload) {
    {
        CreateChildStruct create = {aUnlinkedClass, this, apParentType, abForceReload};
        aUnlinkedClass.ChildStructs.ForEach(create);
    }
    {
        LinkChildStruct link = {aUnlinkedClass, this};
        aUnlinkedClass.ChildStructs.ForEach(link);
    }
}
}
}   // namespace f4m_14279b610

// @f4 0x14279bb70
namespace f4m_14279bb70 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

namespace BSScript {
// A script object type being linked.  src: modding community (Buffout 4 PDB)
class ObjectTypeInfo;

// Links the script types the virtual machine loads.  src: modding community (Buffout 4 PDB)
class LinkerProcessor {
public:
    // The check run on each object type (a lambda of the game, called as its own function).  src: reasoned
    struct TypeCheck {
        // _lambda_adca726c99bbb16ae76c37c241f2092b_::operator()  // src: modding community (Buffout 4 PDB)
        int32_t FUN_14279f0d0(ObjectTypeInfo*& type);

        LinkerProcessor* processor;
    };

    // BSScript::LinkerProcessor::TypeCheckObjects  // src: modding community (Buffout 4 PDB)
    void TypeCheckObjects();

    uint8_t pad000[0x58];  // src: reasoned (the loaded types start at +0x58)
    PointerArray<ObjectTypeInfo> loadedTypes;
};

// Checks every loaded type, until a check does not ask to go on.
void LinkerProcessor::TypeCheckObjects()
{
    TypeCheck check = { this };
    for (ObjectTypeInfo*& type : loadedTypes) {
        if (check.FUN_14279f0d0(type) != 1) {
            break;
        }
    }
}
}
}   // namespace f4m_14279bb70

// @f4 0x14279bbd0
namespace f4m_14279bbd0 {
// src: PC_PDB_2019 0x14279bbd0
// BSScript::LinkerProcessor::TypeCheckProperties (BSScript/BSScriptLinkerProcessor.cpp): type checks every property of
// the object type and of its parents (ObjectTypeInfo::ForEachProperty, parents last, inlined for the top level).

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class LinkerProcessor;
    class ObjectTypeInfo;

    // src: PC_PDB_2019 (BSScript::PropertyTypeInfo, reduced)
    struct PropertyTypeInfo
    {
        char kData[0x40];
    };

    // src: PC_PDB_2019 (ObjectTypeInfo::PropertyInfo)
    struct PropertyInfo
    {
        BSFixedString sName;            // 00
        PropertyTypeInfo kInfo;         // 08
    };

    struct UserFlagInfo { void* pData; };                       // 08 bytes
    struct VariableInfo { void* pData[3]; };                    // 18 bytes
    struct InitialValueInfo { void* pData[3]; };                // 18 bytes

    // The lambda of TypeCheckProperties: [this, &aObjectType, &bsuccess]
    struct TypeCheckPropertyFunctor
    {
        BSContainer::ForEachResult FUN_14279f2d0(const BSFixedString& asPropName, const PropertyTypeInfo& aPropInfo) const;

        LinkerProcessor* pThis;
        const ObjectTypeInfo* pObjectType;
        bool* pSuccess;
    };

    enum ParentOrder
    {
        kParentsFirst = 0,
        kParentsNone = 1,
        kParentsLast = 2
    };

    // src: PC_PDB_2019 (BSScript::ObjectTypeInfo, reduced)
    class ObjectTypeInfo
    {
    public:
        BSContainer::ForEachResult FUN_1427a1510(TypeCheckPropertyFunctor& aFunctor, ParentOrder aeOrder) const;

        const PropertyInfo* GetPropertyIter() const
        {
            const UserFlagInfo* pUserFlags = (const UserFlagInfo*)pData;
            const VariableInfo* pVariables = (const VariableInfo*)(pUserFlags + uiUserFlagCount);
            const InitialValueInfo* pInitialValues = (const InitialValueInfo*)(pVariables + uiVariableCount);
            return (const PropertyInfo*)(pInitialValues + uiInitialValueCount);
        }

        void* pVTable;                                  // 00
        unsigned int uiRefCount;                        // 08
        BSFixedString sName;                            // 10
        ObjectTypeInfo* pParentTypeInfo;                // 18 BSTSmartPointer
        BSFixedString sDocString;                       // 20
        char kPropertyGroups[0x18];                     // 28
        unsigned int eLinkedValid : 2;                  // 40
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;          // 44
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;  // 48
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;                                    // 50
    };

    // src: PC_PDB_2019 (BSScript::LinkerProcessor, reduced)
    class LinkerProcessor
    {
    protected:
        bool TypeCheckProperties(const ObjectTypeInfo& aObjectType);
    };

    bool LinkerProcessor::TypeCheckProperties(const ObjectTypeInfo& aObjectType)
    {
        bool bsuccess = true;
        TypeCheckPropertyFunctor kFunctor = { this, &aObjectType, &bsuccess };

        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (aObjectType.eLinkedValid == 3)
        {
            const PropertyInfo* pIter = aObjectType.GetPropertyIter();
            const PropertyInfo* pEnd = pIter + aObjectType.uiPropertyCount;
            for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter)
            {
                eResult = kFunctor.FUN_14279f2d0(pIter->sName, pIter->kInfo);
            }
            if (aObjectType.pParentTypeInfo && eResult == BSContainer::kContinue)
            {
                aObjectType.pParentTypeInfo->FUN_1427a1510(kFunctor, kParentsLast);
            }
        }
        return bsuccess;
    }
}
}   // namespace f4m_14279bbd0

// @f4 0x14279bd60
namespace f4m_14279bd60 {
// The argument block handed to the traversal helper.  src: reasoned name
struct VisitContext
{
    void*    m_pFirst;    // +0x00
    void*    m_pSecond;   // +0x08
    uint8_t* m_pFlag;     // +0x10
};

extern "C" void FUN_1427a1630(void* self, VisitContext** ppContext, uint32_t uiMode);

// Builds a context with the "keep going" flag set and visits the object with it.
// src: reasoned name
uint8_t FUN_14279bd60(void* pFirst, void* pSecond)
{
    uint8_t ucFlag = 1;

    VisitContext context;
    context.m_pFirst = pFirst;
    context.m_pSecond = pSecond;
    context.m_pFlag = &ucFlag;

    VisitContext* pContext = &context;
    FUN_1427a1630(pSecond, &pContext, 2);

    return ucFlag;
}
}   // namespace f4m_14279bd60
