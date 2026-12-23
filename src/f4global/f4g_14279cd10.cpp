#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_TypeInfo.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

extern unsigned DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void FUN_142b57d10();
// The private logger entry receives the cached message by reference.
extern void FUN_14270a8f0(BSScript::ErrorLogger*, const BSScript::ICachedErrorMessage&,
                          BSScript::ErrorLogger::Severity);
extern const void *DAT_1430832c8[], *DAT_1430832e0[], *DAT_1430832f8[], *DAT_143083310[];
extern BSFixedString DAT_14671eb98;
static __forceinline const BSFixedString& EmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

namespace BSScript
{
class IFunction : public BSIntrusiveRefCounted
{
  public:
    virtual ~IFunction();
};
struct FunctionPtr
{
    IFunction* ptr;
    __forceinline FunctionPtr() : ptr(0) {}
    __forceinline void Assign(IFunction* replacement)
    {
        IFunction* previous = ptr;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(reinterpret_cast<long*>(&replacement->uiRefCount));
            ptr = replacement;
            if (previous && !_InterlockedDecrement(reinterpret_cast<long*>(&previous->uiRefCount)))
                delete previous;
        }
    }
    __forceinline ~FunctionPtr()
    {
        IFunction* function = ptr;
        if (function && !_InterlockedDecrement(reinterpret_cast<long*>(&function->uiRefCount)))
            delete function;
    }
};
class LinkerProcessor
{
  public:
    void* methods;
    void* pVM;
    ErrorLogger* rErrorHandler;
};
struct PropertyNameContext
{
    const BSFixedString* property;
    const void* owner;
};
struct PropertyErrorContext
{
    const BSFixedString* property;
    const void* owner;
    const void* propertySlot;
};
template <const void** Table> struct __declspec(novtable) PropertyError : ICachedErrorMessage
{
    const void* Message;
    BSFixedString sCachedValue;
    struct MessageBinding
    {
        static __forceinline const void* Bind(PropertyError* message, const void* context)
        {
            *reinterpret_cast<const void***>(message) = Table;
            return context;
        }
    };
    __forceinline PropertyError(const void* context) : Message(MessageBinding::Bind(this, context)) {}
    virtual void GetErrorMsg(BSFixedString&) const;
};
namespace UnlinkedTypes
{
class Function;
struct Object
{
    char definitions[0xc0];
    BSFixedString sName;
};
struct Property
{
    unsigned ePermissions;
    BSFixedString sType;
    Function *pGetFunction, *pSetFunction;
    BSFixedString sAutoVar, sDocString;
    unsigned uiUserFlags;
};
}
extern void FUN_141b10830(unsigned&, unsigned __int64, unsigned);
template <class T> struct Lookup
{
    struct Entry
    {
        BSFixedString key;
        T value;
        Entry* next;
    };
    char allocator[12];
    unsigned capacity;
    unsigned freeCount, lastFree;
    Entry* sentinel;
    void* arena;
    Entry* entries;
    static __forceinline unsigned Hash(const BSFixedString& key)
    {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
    __forceinline bool GetAt(const BSFixedString& key, T& out) const
    {
        Entry* found = Find(key);
        bool success = found != 0;
        if (success)
            out = found->value;
        return success;
    }
    __forceinline Entry* Find(const BSFixedString& key) const
    {
        unsigned hash = Hash(key);

        Entry* result = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};
template <> __forceinline bool Lookup<TypeInfo>::GetAt(const BSFixedString& key, TypeInfo& out) const
{
    Entry* found = Find(key);
    bool success = found != 0;
    if (success)
        new (&out) TypeInfo(found->value);
    return success;
}
struct OutputTable
{
    char allocatorAndCounts[0x20];
    void* entries;
};
struct ClassTables
{
    char stateTables[0x48];
    Lookup<TypeInfo> types;
    char nameTables[0x60];
    Lookup<unsigned> indices;
    char allocatorState[8];
    OutputTable properties;
};
struct PropertyVisitor
{
    LinkerProcessor* linker;
    const UnlinkedTypes::Object* owner;
    bool* success;
    ClassTables* tables;
    template <const void** Table>
    __forceinline void Report(const BSFixedString& name, UnlinkedTypes::Property** slot)
    {
        PropertyErrorContext context = {&name, owner, slot};
        ErrorLogger* logger = linker->rErrorHandler;
        {
            PropertyError<Table> error(&context);
            FUN_14270a8f0(logger, error, ErrorLogger::ERR_ERROR);
        }
        *success = false;
    }
    template <const void** Table> __forceinline void Report(const BSFixedString& name)
    {
        PropertyNameContext context = {&name, owner};
        ErrorLogger* logger = linker->rErrorHandler;
        {
            PropertyError<Table> error(&context);
            FUN_14270a8f0(logger, error, ErrorLogger::ERR_ERROR);
        }
        *success = false;
    }
};
class PropertyTypeInfo
{
  public:
    BSFixedString sParentObjName, sPropertyName;
    TypeInfo kType;
    unsigned ePermissions;
    FunctionPtr kGetFunction, kSetFunction;
    unsigned uiAutoVarIndex, uiUserFlags;
    BSFixedString sDocString;
    __forceinline PropertyTypeInfo(const BSFixedString& owner, const BSFixedString& name, TypeInfo type,
                                   unsigned access, unsigned index, unsigned flags, const BSFixedString& doc,
                                   const FunctionPtr& getter, const FunctionPtr& setter)
        : sParentObjName(owner), sPropertyName(name), kType(type), ePermissions(access),
          uiAutoVarIndex(index), uiUserFlags(flags), sDocString(doc)
    {
        if ((ePermissions == 1 || ePermissions == 3) && uiAutoVarIndex == ~0u)
            kGetFunction.Assign(getter.ptr);
        if ((ePermissions == 2 || ePermissions == 3) && uiAutoVarIndex == ~0u)
            kSetFunction.Assign(setter.ptr);
    }
};
}
using namespace BSScript;
extern bool FUN_1427993c0(LinkerProcessor*, const BSFixedString&, TypeInfo&);
// The callback passes the lookup and intrusive function pointer by address.
extern bool FUN_14279b4e0(LinkerProcessor*, const UnlinkedTypes::Object&, UnlinkedTypes::Function&,
                          const BSFixedString&, const BSFixedString&, const Lookup<unsigned>*, FunctionPtr&);
struct NoOpPreviousValueFunctor
{
};
// The table calls use the kernel subobject and the current entry buffer.
extern bool FUN_1427a3880(OutputTable*, void*, unsigned, const BSFixedString&, const PropertyTypeInfo&,
                          NoOpPreviousValueFunctor&);
extern void FUN_1427aab20(OutputTable*);

static __forceinline void Insert(PropertyVisitor* visitor, const BSFixedString& name,
                                 const PropertyTypeInfo& info)
{
    OutputTable& properties = visitor->tables->properties;
    unsigned hash = Lookup<unsigned>::Hash(name);
    NoOpPreviousValueFunctor ignore;
    void* entries = properties.entries;
    while (!FUN_1427a3880(&properties, entries, hash, name, info, ignore))
    {
        FUN_1427aab20(&properties);
        entries = properties.entries;
    }
}

// The callback receives its captures first, then the name and property.
// src: PC_PDB_2019 0x14279cd10
int FUN_14279cd10(PropertyVisitor* visitor, const BSFixedString& asName, UnlinkedTypes::Property* apProp)
{
    if (apProp)
    {
        // Initialize the full type word before setting its raw type tag.
        union {
            TypeInfo value;
            unsigned raw;
        } converted;
        converted.value.uData = 0;
        converted.raw = 0;
        TypeInfo& outType = converted.value;
        if (!FUN_1427993c0(visitor->linker, apProp->sType, outType))
            visitor->Report<DAT_1430832c8>(asName);

        unsigned index = ~0u;
        const BSFixedString& empty = EmptyString();
        TypeInfo propType = outType;
        if (apProp->sAutoVar.pData != empty.pData)
        {
            TypeInfo varType;

            if (visitor->tables->indices.GetAt(apProp->sAutoVar, index) &&
                visitor->tables->types.GetAt(apProp->sAutoVar, varType))
            {
                if (propType.uData != varType.uData)
                    visitor->Report<DAT_1430832e0>(asName, &apProp);
            }
            else
            {
                visitor->Report<DAT_1430832f8>(asName, &apProp);
            }
        }
        FunctionPtr pconvertedGetFunc, pconvertedSetFunc;
        if (apProp->pGetFunction)
            *visitor->success = FUN_14279b4e0(visitor->linker, *visitor->owner, *apProp->pGetFunction, asName,
                                              DAT_14671eb98, &visitor->tables->indices, pconvertedGetFunc) &&
                                *visitor->success;
        if (apProp->pSetFunction)
            *visitor->success = FUN_14279b4e0(visitor->linker, *visitor->owner, *apProp->pSetFunction, asName,
                                              DAT_14671eb98, &visitor->tables->indices, pconvertedSetFunc) &&
                                *visitor->success;
        Insert(visitor, asName,
               PropertyTypeInfo(visitor->owner->sName, asName, propType, apProp->ePermissions, index,
                                apProp->uiUserFlags, apProp->sDocString, pconvertedGetFunc,
                                pconvertedSetFunc));
    }
    else
    {
        visitor->Report<DAT_143083310>(asName);
    }
    return 1;
}
