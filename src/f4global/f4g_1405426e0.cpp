#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "MemoryManager.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>

typedef BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> VMPtr;
extern const char DAT_142c9c490[];
namespace WildCard { bool Match(const char*, const char*, unsigned); }

extern const char DAT_142c67454[];
extern const char DAT_142ca2148[];
extern const char DAT_142ca21d0[];
extern const char DAT_142ca2130[];
extern const char DAT_142ca2110[];
extern const char DAT_142ca20f8[];
class ConsoleLog {
public:
    void PrintLine(const char*, ...);
};
extern ConsoleLog* DAT_1458e0ae0;

struct BSTArrayIteratorBase { ~BSTArrayIteratorBase() {} };
template<class T>
struct NameIterator : BSTArrayIteratorBase {
    T* current;
    NameIterator(T* value) : current(value) {}
    bool operator!=(const NameIterator& rhs) const { return current != rhs.current; }
    NameIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
};

template<class T, class Heap>
struct ManagedArray : BSTArray<T, Heap> {
    __forceinline ~ManagedArray() {
        T* first = static_cast<T*>(this->data);
        if (first) {
            if (this->size) {
                size_t count = this->size;
                do {
                    first->~T();
                    ++first;
                } while (--count);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    bool empty() const { return this->size == 0; }
    NameIterator<T> begin() { return NameIterator<T>(empty() ? 0 : static_cast<T*>(this->data)); }
    NameIterator<T> end() { return NameIterator<T>(empty() ? 0 : static_cast<T*>(this->data) + this->size); }
};

typedef ManagedArray<BSFixedString, BSScrapArrayAllocator> VariableNames;

class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;

    uint64_t Read(size_t width) {
        const size_t end = bitOffset + width;
        uint64_t value = words[0] >> bitOffset;
        if (end > 64)
            value += words[1] << (64 - bitOffset);
        bitOffset = end & 63;
        words += end >> 6;
        return value & ((uint64_t(1) << width) - 1);
    }
    unsigned Read32() {
        const size_t end = bitOffset + 32;
        uint64_t value = words[0] >> bitOffset;
        if (end > 64)
            value += words[1] << (64 - bitOffset);
        bitOffset = end & 63;
        words += end >> 6;
        return unsigned(value);
    }
};

namespace BSScript {
struct PropertyIterator {
    BSFixedString* current;
    PropertyIterator(BSFixedString* p) : current(p) {}
    ~PropertyIterator() {}
    PropertyIterator operator+(size_t n) const { return PropertyIterator(current + n); }
};
struct PropertyNames : BSTArray<BSFixedString, BSTArrayHeapAllocator> {
    PropertyIterator begin() { return PropertyIterator(static_cast<BSFixedString*>(data)); }
    PropertyIterator end() { return begin() + size; }
};
class PropertyGroupInfo : public BSIntrusiveRefCounted {
public:
    BSFixedString sGroupName, sDocString;
    unsigned uiUserFlags;
    PropertyNames kPropertyNames;
    ~PropertyGroupInfo();
    __forceinline void Release() {
        if (!DecRef()) {
            this->~PropertyGroupInfo();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

struct GroupRef {
    PropertyGroupInfo* pPtr;
    __forceinline ~GroupRef() { if (pPtr) pPtr->Release(); }
};
typedef ManagedArray<GroupRef, BSTArrayHeapAllocator> Groups;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
    unsigned GetVariableIndex(const BSFixedString&) const;
    struct VariableInfo {
        BSFixedString sName;
        TypeInfo type;
        bool bConst;
    };
    const VariableInfo* QVariables() const {
        return reinterpret_cast<const VariableInfo*>(static_cast<const uint64_t*>(pData) + uiUserFlagCount);
    }
    const void* QVariableUserFlags() const {
        // Sizes below are in words of the packed type-data buffer.
        return reinterpret_cast<const uint64_t*>(QVariables() + uiVariableCount)
            + 3 * uiInitialValueCount + 9 * uiPropertyCount + uiStaticFunctionCount
            + uiEmptyStateMemberFunctionCount + 2 * uiNamedStateCount;
    }

    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<GroupRef, BSTArrayHeapAllocator> kPropertyGroups;
    unsigned eLinkedValid : 2;
    unsigned bConst : 1;
    unsigned uiUserFlagCount : 5;
    unsigned uiVariableCount : 10;
    unsigned uiVariableUserFlagCount : 6;
    unsigned uiInitialValueCount : 10;
    unsigned uiPropertyCount : 10;
    unsigned uiStaticFunctionCount : 9;
    unsigned uiEmptyStateMemberFunctionCount : 11;
    unsigned uiNamedStateCount : 7;
    unsigned uiInitialState : 7;
    void* pData;
};
struct TypeRef {
    ObjectTypeInfo* pPtr;
    TypeRef(ObjectTypeInfo* type) : pPtr(0) {
        if (type) {
            _InterlockedIncrement(reinterpret_cast<long*>(&type->uiRefCount));
            pPtr = type;
        }
    }
    ~TypeRef() {
        ObjectTypeInfo* type = pPtr;
        if (type) {
            if (!type->DecRef())
                delete type;
        }
    }
};
class Object {
public:
    unsigned bConstructed : 1;
    unsigned bInitialized : 1;
    unsigned bValid : 1;
    unsigned uiRemainingPropsToInit : 29;
    ObjectTypeInfo* pType;
    BSFixedString sCurrentState;
    void IncRef();
    unsigned DecRef();
    ~Object();
};
struct ObjectRef {
    Object* pPtr;
    ObjectRef(Object* object) : pPtr(object) { object->IncRef(); }
    __forceinline ~ObjectRef() {
        Object* object = pPtr;
        if (object && !object->DecRef()) {
            object->~Object();
            MemoryManager::Instance().Deallocate(object, false);
        }
    }
};
}

namespace GameScript { class TimerEventHandler; }
extern GameScript::TimerEventHandler* DAT_1459da230;
struct TimerCallback;
struct TimerVTable {
    void* copy;
    void* move;
    void* invoke;
    void* targetType;
    void (*destroy)(TimerCallback*, bool);
};
extern const TimerVTable DAT_142ca26c8, DAT_142ca2708;
struct TimerCallback {
    const TimerVTable* vtable;
    void* storage[2];
    TimerCallback* target;
    TimerCallback(const TimerVTable& table) : vtable(&table), target(this) {}
    ~TimerCallback() { if (target) target->vtable->destroy(target, target != this); }
};

struct ObjectHeader {
    bool& printed;
    __forceinline void Print() const {
        if (!printed) {
            printed = true;
            DAT_1458e0ae0->PrintLine(DAT_142c9c490);
        }
    }
};
struct ScriptHeader {
    bool& printed;
    const ObjectHeader& object;
    BSScript::TypeRef& type;
    __forceinline void Print() const {
        if (!printed) {
            printed = true;
            object.Print();
            DAT_1458e0ae0->PrintLine(DAT_142c67454, type.pPtr->sName.QString());
        }
    }
};
struct GroupHeader {
    bool& printed;
    ScriptHeader& script;
    BSScript::GroupRef& group;
};
struct VariableHeader {
    bool& printed;
    __forceinline void Print() const {
        if (!printed) {
            printed = true;
            DAT_1458e0ae0->PrintLine(DAT_142ca21d0);
        }
    }
};
// The array argument is the scrap allocation and count used for the sorted names.
extern unsigned FUN_140035720(VariableNames*, const BSFixedString&);
struct NameCollector {
    VariableNames& names;
    int operator()(const BSFixedString& name, const BSScript::TypeInfo&, unsigned, bool) const {
        FUN_140035720(&names, name);
        return 1;
    }
};
struct PropertyGroupPrinter {
    BSScript::GroupRef& defaultGroup;
    bool& found;
    BSScript::ObjectRef& object;
    BSScript::TypeRef& type;
    VariableNames& names;
    const VMPtr& context;
    const BSFixedString& filter;
    ScriptHeader& header;
    __forceinline PropertyGroupPrinter(
        BSScript::GroupRef& aDefaultGroup, bool& aFound,
        BSScript::ObjectRef& aObject, BSScript::TypeRef& aType,
        VariableNames& aNames, const VMPtr& aContext,
        const BSFixedString& aFilter, ScriptHeader& aHeader)
        : defaultGroup(aDefaultGroup), found(aFound), object(aObject),
          type(aType), names(aNames), context(aContext),
          filter(aFilter), header(aHeader) {}
};
struct PropertyPrinter {
    bool& filtered;
    const BSFixedString& filter;
    BSScript::TypeRef& type;
    GroupHeader& header;
    BSScript::ObjectRef& object;
    const VMPtr& context;
    VariableNames& names;
    bool& found;
    __forceinline PropertyPrinter(
        bool& aFiltered, const BSFixedString& aFilter,
        BSScript::TypeRef& aType, GroupHeader& aHeader,
        BSScript::ObjectRef& aObject, const VMPtr& aContext,
        VariableNames& aNames, bool& aFound)
        : filtered(aFiltered), filter(aFilter), type(aType),
          header(aHeader), object(aObject), context(aContext),
          names(aNames), found(aFound) {}
};
struct VariablePrinter {
    bool& filtered;
    const BSFixedString& filter;
    ScriptHeader& header;
    VariableHeader& variables;
    bool& found;
    BSScript::ObjectRef& object;
    BSScript::TypeRef& type;
    const VMPtr& context;
    __forceinline void operator()(const BSFixedString& name) const;
};
typedef int CompareNames(const BSFixedString&, const BSFixedString&);
extern CompareNames FUN_140532bc0;
// Each timer visitor occupies three words of inline storage followed by its target.
extern void FUN_14146e560(GameScript::TimerEventHandler*, const BSScript::Object&, const TimerCallback&);
// The game-time visitor has the same layout and a separate dispatch table.
extern void FUN_14146e680(GameScript::TimerEventHandler*, const BSScript::Object&, const TimerCallback&);
extern int FUN_140540c20(BSScript::ObjectTypeInfo*, const NameCollector&, int);

// Both sort calls pass the scrap array and a reference to the comparison function.
extern unsigned FUN_14053ca60(VariableNames&, CompareNames&, unsigned, unsigned);
extern void FUN_14053cc50(VariableNames&, CompareNames&, unsigned, unsigned);
// The merge writes a heap array of single-pointer group references.
extern void FUN_1426f48c0(BSScript::ObjectTypeInfo*, BSScript::Groups&, int);
// The visitor receives the merged array and references to all eight captures.
extern int FUN_14053db60(BSScript::Groups*, const PropertyGroupPrinter&);
extern int FUN_140539c80(const PropertyPrinter&, const BSFixedString&);
// The variable printer receives the two retained handles and the VM by reference.
extern bool FUN_140532e60(const BSScript::ObjectRef&, const BSScript::TypeRef&, unsigned,
                          const BSFixedString&, const VMPtr&);

__forceinline void VariablePrinter::operator()(const BSFixedString& name) const {
    if (filtered && !WildCard::Match(name.QString(), filter.QString(), 0))
        return;
    header.Print();
    variables.Print();
    found = FUN_140532e60(object, type, type.pPtr->GetVariableIndex(name), name, context) || found;
}

static __forceinline void PrintProperties(BSScript::PropertyNames& properties, const PropertyPrinter& printer) {
    BSFixedString* first = !properties.size ? 0 : properties.begin().current;
    BSFixedString* end = !properties.size ? 0 : properties.end().current;
    for (; first != end; ++first)
        if (FUN_140539c80(printer, *first) != 1)
            break;
}

// The inlined header callback reads one captured flag reference from the final argument.
// src: REASONED 0x1405426e0, console output for one script instance and optional name filter
bool PrintPapyrusObject(BSScript::Object* apObj, const VMPtr& apVM,
                        const BSFixedString& asVarMatchPattern, const ObjectHeader& aPrintHeader)
{
    bool found = false;
    bool bfilteringForVariables = asVarMatchPattern.QLength() != 0;
    BSScript::TypeRef ptype(apObj->pType);
    if (ptype.pPtr) {
        bool blocalHeaderPrinted = false;
        ScriptHeader printLocalHeader = { blocalHeaderPrinted, aPrintHeader, ptype };
        if (!bfilteringForVariables) {
            printLocalHeader.Print();
            FUN_14146e560(DAT_1459da230, *apObj, TimerCallback(DAT_142ca26c8));
            FUN_14146e680(DAT_1459da230, *apObj, TimerCallback(DAT_142ca2708));
            DAT_1458e0ae0->PrintLine(DAT_142ca20f8, apObj->sCurrentState.QString());
        }
        VariableNames svarNamesA;
        NameCollector collector = { svarNamesA };
        BSScript::ObjectTypeInfo* info = ptype.pPtr;
        int result = 1;
        if (info->eLinkedValid == 3) {
            if (info->pParentTypeInfo)
                result = FUN_140540c20(info->pParentTypeInfo, collector, 0);
            BSBitReader flags = { static_cast<const uint64_t*>(info->QVariableUserFlags()), 0 };
            const BSScript::ObjectTypeInfo::VariableInfo* variable = info->QVariables();
            const BSScript::ObjectTypeInfo::VariableInfo* end = variable + info->uiVariableCount;
            for (; variable != end && result == 1; ++variable) {
                unsigned userFlags = 0;
                if (info->uiVariableUserFlagCount > 0) {
                    if (info->uiVariableUserFlagCount < 32)
                        userFlags = unsigned(flags.Read(info->uiVariableUserFlagCount));
                    else
                        userFlags = flags.Read32();
                }
                result = collector(variable->sName, variable->type, userFlags, variable->bConst);
            }
        }
        if (svarNamesA.size > 1) {
            unsigned last = svarNamesA.size - 1;
            if (0 < last) {
                unsigned pivot = FUN_14053ca60(svarNamesA, FUN_140532bc0, 0, last);
                if (pivot)
                    FUN_14053cc50(svarNamesA, FUN_140532bc0, 0, pivot - 1);
                if (pivot < svarNamesA.size - 1)
                    FUN_14053cc50(svarNamesA, FUN_140532bc0, pivot + 1, last);
            }
        }
        BSScript::Groups ppropertyGroupsA;
        FUN_1426f48c0(ptype.pPtr, ppropertyGroupsA, 0);
        bool bprintedProperties = false;
        BSScript::ObjectRef spobj(apObj);
        BSScript::GroupRef pungroupedGroup = { 0 };
        FUN_14053db60(&ppropertyGroupsA,
            PropertyGroupPrinter(pungroupedGroup, bprintedProperties, spobj, ptype,
                                 svarNamesA, apVM, asVarMatchPattern, printLocalHeader));
        if (pungroupedGroup.pPtr) {
            bool matched = false;
            bool filterProperties = asVarMatchPattern.QLength() != 0;
            BSScript::PropertyNames& properties = pungroupedGroup.pPtr->kPropertyNames;
            bool groupPrinted;
            if (pungroupedGroup.pPtr->kPropertyNames.size > 0) {
                groupPrinted = false;
                GroupHeader groupHeader = { groupPrinted, printLocalHeader, pungroupedGroup };
                PrintProperties(properties,
                    PropertyPrinter(filterProperties, asVarMatchPattern, ptype, groupHeader,
                                    spobj, apVM, svarNamesA, matched));
            }
            bprintedProperties = matched || bprintedProperties;
        }
        if (!bprintedProperties && blocalHeaderPrinted) {
            if (bfilteringForVariables)
                DAT_1458e0ae0->PrintLine(DAT_142ca2110);
            else
                DAT_1458e0ae0->PrintLine(DAT_142ca2130);
        }
        bool bprintedVarHeader = false;
        VariableHeader printVarHeader = { bprintedVarHeader };
        if (!bfilteringForVariables)
            printVarHeader.Print();
        bool bprintedVars = false;
        VariablePrinter printer = { bfilteringForVariables, asVarMatchPattern, printLocalHeader,
                                    printVarHeader, bprintedVars, spobj, ptype, apVM };
        for (BSFixedString& name : svarNamesA)
            printer(name);
        if (!bprintedVars && bprintedVarHeader)
            DAT_1458e0ae0->PrintLine(DAT_142ca2148);
        found = bprintedVars || bprintedProperties;
    }
    return found;
}
