// src/f4staging/f4blk_142790000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14279d610
namespace f4m_14279d610 {
// <lambda_61338f74f586bda617c214665a009445>::operator() in BSScript::LinkerProcessor (BSScriptLinkerProcessor.cpp):
// the per-function callback while linking an object's functions. Converts the unlinked function (empty state); on
// failure posts an error naming the function and object (kError) and clears the shared result flag; when the
// result is still good and a function was built, inserts it into the type's function map (hash, SetAt, rehash and
// retry until it fits). Always continues the walk.
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_143083328 as the vptr (user OK 2026-12-03).
// The lambda itself is written as a closure struct with a FUN_ placeholder member for the same reason.

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    operator bool() const { return ptr != 0; }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity);

private:
    void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

template <class T>
inline void ErrorLogger::PostError(const T& arFunctor, Severity aeSeverity) {
    PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
}

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function;
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct ConvertFunctionClosure_14279d610;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};

// BSTScatterTableKernel<...BSFixedString -> BSTSmartPointer<IFunction>...> stand-in: the SetAt/Rehash instantiations
// bind as placeholders.
struct FunctionMapEntry_14279d610;
struct NoOpPreviousValueFunctor_14279d610 {};
class FunctionMap_14279d610 {
public:
    bool FUN_1427a3520(FunctionMapEntry_14279d610* apEntries, unsigned int auiHash, const BSFixedString& arKey,
                       const BSTSmartPointer<IFunction>& arValue, NoOpPreviousValueFunctor_14279d610& arFunctor);   // SetAt
    void FUN_1427aa940();   // Rehash

    static unsigned int CalculateHash(const BSFixedString& arKey) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }

    void Insert(const BSFixedString& arKey, const BSTSmartPointer<IFunction>& arValue) {
        const unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor_14279d610 kFunctor;
        while (!FUN_1427a3520(pEntries, uiHash, arKey, arValue, kFunctor))
            FUN_1427aa940();
    }

    char pad00[0x20];
    FunctionMapEntry_14279d610* pEntries;   // 20
};

class ObjectTypeInfo {
public:
    char pad00[0x140];
    FunctionMap_14279d610 FunctionMap;   // 140
};
}

extern BSFixedString DAT_14671eb98;   // sEmptyStateNameC
extern const void* const DAT_143083328[];   // vtable of CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>

namespace BSScript {
// the error lambda's closure: [&arFunctionName, &arObject]
struct ConvertFunctionErrorClosure_14279d610 {
    ConvertFunctionErrorClosure_14279d610(const BSFixedString& arName, const UnlinkedTypes::Object& arObj) : arFunctionName(arName), arObject(arObj) {}
    static const void* const* Vtable() { return DAT_143083328; }

    const BSFixedString& arFunctionName;
    const UnlinkedTypes::Object& arObject;
};

enum ForEachResult_14279d610 { kStop = 0, kContinue = 1 };

// the per-function lambda's closure: [this, &arObject, &bResult, &arTypeInfo]
struct ConvertFunctionClosure_14279d610 {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    bool& bResult;
    ObjectTypeInfo& arTypeInfo;

    ForEachResult_14279d610 FUN_14279d610(const BSFixedString& arFunctionName, UnlinkedTypes::Function& arFunction) const;
};
}

// src: PC_PDB_2019 0x14279d610
BSScript::ForEachResult_14279d610 BSScript::ConvertFunctionClosure_14279d610::FUN_14279d610(const BSFixedString& arFunctionName, UnlinkedTypes::Function& arFunction) const {
    BSTSmartPointer<IFunction> spFunction;
    if (!pThis->ConvertFunction(arObject, arFunction, arFunctionName, DAT_14671eb98, 0, spFunction)) {
        pThis->rErrorHandler.PostError(ConvertFunctionErrorClosure_14279d610(arFunctionName, arObject), ErrorLogger::kError);
        bResult = false;
    }
    if (bResult && spFunction)
        arTypeInfo.FunctionMap.Insert(arFunctionName, spFunction);
    return kContinue;
}
}   // namespace f4m_14279d610

// @f4 0x14279dc20
namespace f4m_14279dc20 {
// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

public:
    static MemoryManager& Get();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* allocation, bool aligned);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::Get() // src: reasoned from lazy initialization
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
}

bool FUN_141b10f40(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

namespace BSScript {

// src: reasoned from allocation and insertion
template <class T, class Allocator>
struct PropertyArray {
    Allocator allocator;
    BSTArrayBase header;

    const T* end() const
    {
        return header.size ? static_cast<const T*>(allocator.data) + header.size : nullptr;
    }

    template <class Function>
    void ForEach(Function& function) const
    {
        const T* current = nullptr;
        if (header.size)
            current = static_cast<const T*>(allocator.data);
        const T* end = this->end();

        for (; current != end; ++current) {
            if (function.FUN_14279e010(*current) != 1)
                break;
        }
    }

    void Reserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        FUN_141b10f40(&header, functor, allocator.capacity, count, sizeof(T));
    }

    void Add(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        const uint32_t index = header.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* entry = static_cast<T*>(allocator.data) + index;
            if (entry)
                new (entry) T(value);
        }
    }
};

// src: PC_PDB_2019
class PropertyGroupInfo {
    friend struct ConvertPropertyGroup;
    PropertyGroupInfo(const BSFixedString& name, const BSFixedString& documentation, unsigned int flags);

public:
    ~PropertyGroupInfo();

    static void* operator new(size_t size)
    {
        return MemoryManager::Get().Allocate(size, 0, false);
    }

    static void operator delete(void* allocation)
    {
        MemoryManager::Get().Deallocate(allocation, false);
    }

    void AddRef() { _InterlockedIncrement(&refCount); }

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~PropertyGroupInfo();
            operator delete(this);
        }
    }

    long refCount;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSTArrayHeapAllocator> properties;
};

// src: reasoned from intrusive ownership of property groups
struct PropertyGroupPtr {
    PropertyGroupInfo* info;

    explicit PropertyGroupPtr(PropertyGroupInfo* value) : info(value)
    {
        if (info)
            info->AddRef();
    }

    PropertyGroupPtr(const PropertyGroupPtr& other) : info(other.info)
    {
        if (other.info)
            other.info->AddRef();
    }

    ~PropertyGroupPtr()
    {
        PropertyGroupInfo* retained = info;
        if (retained)
            retained->Release();
    }

    PropertyGroupPtr& operator=(const PropertyGroupPtr& other)
    {
        PropertyGroupInfo* incoming = other.info;
        PropertyGroupInfo* previous = info;
        if (incoming != previous) {
            if (incoming)
                incoming->AddRef();
            info = incoming;
            if (previous)
                previous->Release();
        }
        return *this;
    }
};

namespace UnlinkedTypes {

// src: PC_PDB_2019
struct PropertyGroupInfo {
    uint64_t unknown00;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSScrapArrayAllocator> properties;
};

} // namespace UnlinkedTypes

namespace Internal {

// src: PC_PDB_2019
struct LinkedType {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    PropertyArray<PropertyGroupPtr, BSScrapArrayAllocator> propertyGroups;
};

} // namespace Internal

// src: PC_PDB_2019
class ICachedErrorMessage;
void FUN_14270a140(ICachedErrorMessage*);

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    ~ICachedErrorMessage() { FUN_14270a140(this); }

    const void* dispatchTable;
};

// src: PC_PDB_2019
class ErrorLogger {
    enum class Severity : int { Warning = 1 };

    void PostCachedError(const ICachedErrorMessage& message, Severity severity);

public:
    void PostWarning(const ICachedErrorMessage& message)
    {
        PostCachedError(message, Severity::Warning);
    }
};

// src: PC_PDB_2019
class LinkerProcessor {
public:
    uint64_t unknown00;
    uint64_t unknown08;
    ErrorLogger* errorLogger;
};

// src: reasoned from property group error captures
struct EmptyPropertyGroupMessage {
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;
};

extern const void* DAT_143083388;

// src: reasoned from cached error dispatch and string storage
struct CachedPropertyGroupMessage {
    ICachedErrorMessage base;
    const EmptyPropertyGroupMessage* formatter;
    BSFixedString text;

    CachedPropertyGroupMessage(const EmptyPropertyGroupMessage& message)
        : formatter(SetFormatter(message))
    {
    }

    const EmptyPropertyGroupMessage* SetFormatter(const EmptyPropertyGroupMessage& message)
    {
        base.dispatchTable = &DAT_143083388;
        return &message;
    }
};

// src: reasoned from property conversion captures
struct ConvertProperty {
    Internal::LinkedType& linkedType;
    PropertyGroupPtr& newGroupInfo;
    const void* properties;
    LinkerProcessor* const& processor;
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;

    int FUN_14279e010(void* const& entry) const;
};

// src: reasoned from property group conversion captures
struct ConvertPropertyGroup {
    PropertyGroupPtr& ungrouped;
    Internal::LinkedType& linkedType;
    const void* properties;
    LinkerProcessor* processor;
    const BSFixedString& objectName;

    int FUN_14279dc20(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const;
};

} // namespace BSScript

extern const BSFixedString DAT_14671eba0;

// src: PC_PDB_2019 0x14279dc20
int BSScript::ConvertPropertyGroup::FUN_14279dc20(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const
{
    if (apCurInfo) {
        if (apCurInfo->properties.header.size > 0) {
            PropertyGroupPtr pnewGroupInfo(new PropertyGroupInfo(apCurInfo->name, apCurInfo->documentation,
                                                                   apCurInfo->flags));
            pnewGroupInfo.info->properties.Reserve(apCurInfo->properties.header.size);
            if (apCurInfo->name.data == DAT_14671eba0.data)
                ungrouped = pnewGroupInfo;

            ConvertProperty convert = {linkedType, pnewGroupInfo, properties, processor,
                                       apCurInfo, objectName};
            apCurInfo->properties.ForEach(convert);
            linkedType.propertyGroups.Add(pnewGroupInfo);
        } else {
            EmptyPropertyGroupMessage format = {apCurInfo, objectName};
            ErrorLogger* logger = processor->errorLogger;
            CachedPropertyGroupMessage message(format);
            logger->PostWarning(message.base);
        }
    }
    return 1;
}
}   // namespace f4m_14279dc20
