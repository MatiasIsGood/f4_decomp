// src/f4staging/f4blk_142710000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1427180c0
namespace f4m_1427180c0 {
class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(this->data)[aIndex]; }
};

namespace BSScript {

class TypeInfo {
public:
    uint64_t uiRawType;   // field name guessed
};

class Variable {
public:
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStrings, bool abObjectHandleOnly) const;   // third flag name guessed

    TypeInfo VarType;
    uint64_t uiValue;
};

class Array : public BSIntrusiveRefCounted {
public:
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;

    TypeInfo ElementType;
    mutable BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

}

extern const char DAT_14307be20[];   // sseperatorC
extern const char DAT_14307be24[];   // sellipsisC

// src: PC_PDB_2019 0x1427180c0
void BSScript::Array::CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const
{
    unsigned int uiRemaining = auiBufferSize - 6;
    if (auiBufferSize > uiRemaining) {
        BSAutoLock<BSSpinLock> kLock(ElementsLock);
        asBuffer[0] = '[';
        asBuffer[1] = '\0';
        char* pOut = asBuffer + 1;

        MemoryManager::AutoScrapBuffer elementBufferMemory(auiBufferSize, 8);
        char* pElementBuffer = static_cast<char*>(elementBufferMemory.pBuffer);

        bool bTruncated = false;
        for (uint32_t i = 0; i < ElementsA.QSize() && !bTruncated; ++i) {
            ElementsA[i].CastToString(pElementBuffer, auiBufferSize, true, abObjectHandleOnly);
            uint32_t uiLength = (uint32_t)strlen(pElementBuffer);
            uint32_t uiNeeded = uiLength + (i != 0 ? 2 : 0);
            uint32_t uiLimit = (i == ElementsA.QSize() - 1) ? uiRemaining - 2 : uiRemaining - 7;
            bTruncated = uiNeeded >= uiLimit;
            if (i != 0) {
                strcpy_s(pOut, uiRemaining, DAT_14307be20);
                uiRemaining -= 2;
                pOut += 2;
            }
            if (!bTruncated) {
                strcpy_s(pOut, uiRemaining, pElementBuffer);
                uiRemaining -= uiLength;
                pOut += uiLength;
            } else {
                strcpy_s(pOut, uiRemaining, DAT_14307be24);
                uiRemaining -= 3;
                pOut += 3;
            }
        }
        pOut[0] = ']';
        pOut[1] = '\0';
    } else if (auiBufferSize == uiRemaining) {   // as the game tests it; never true for unsigned sizes
        strcpy_s(asBuffer, auiBufferSize, "[...]");
    }
}
}   // namespace f4m_1427180c0

// @f4 0x142718450
#pragma push_macro("VSLOT")
namespace f4m_142718450 {
// BSScript::Array::LoadArray: reads auiElementCount variables from the save storage under the script-array memory
// context. Each element is read into a temporary; if an array is being filled, a good element is copied in (object
// references to the base "ScriptObject" type go through FromObject), and a failed read posts an error naming the
// element (kError). Stops at the first failure and returns whether every read succeeded.
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_abf18b61e9a88b34f8d4407b67f904e0>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_14307bee0 as the vptr (user OK 2026-12-03).

#define VSLOT(n) virtual void VirtualSlot##n();

extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext {
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

class BSStorage;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSScript {
class Object;
class IVMSaveLoadInterface;

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };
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

class ObjectTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }

    void* pVtable;           // 00
    unsigned int uiRefCount; // 08
    BSFixedString sName;     // 10
};

class TypeInfo {
public:
    enum RawType { kNone = 0, kObject, kString, kInt, kFloat, kBool, kVar, kStruct };

    TypeInfo() : uiData(0) { eType = 0; }

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;

    union {
        unsigned int eType;
        unsigned __int64 uiData;
    };
};

class IVirtualMachine;

class Variable {
public:
    Variable() { kValue.p = 0; }
    ~Variable() { Cleanup(); }

    Variable& operator=(const Variable& arOther) {
        Assign(arOther);
        return *this;
    }

    const TypeInfo& GetType() const { return kType; }
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
    void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject);
    bool ReadVariable(const BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);

private:
    void Assign(const Variable& arOther);
    void Cleanup();

    TypeInfo kType;   // 00
    union {
        int i;
        unsigned int u;
        float f;
        bool b;
        void* p;
    } kValue;         // 08
};

class IVirtualMachine {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60)
    virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);   // +0x1e8

    template <class T>
    void PostErrorToLogger(const T& arFunctor, ErrorLogger::Severity aeSeverity) {
        PostError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }
};

class Array {
public:
    static bool LoadArray(Array* apArrayToLoad, unsigned int auiElementCount, const BSStorage& arStorage,
                          const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);

    unsigned int uiRefCount;                         // 00
    TypeInfo ElementType;                            // 08
    BSSpinLock ElementsLock;                         // 10
    BSTArray<Variable> ElementsA;                    // 18
};
}

extern BSFixedString DAT_14671e8b0;   // sBaseObjectNameC
extern const void* const DAT_14307bee0[];   // vtable of CachedErrorMessageImpl<lambda_abf18b61e9a88b34f8d4407b67f904e0>

namespace BSScript {
// the read-error lambda's closure: [&aSaveLoadInterface, &apArrayToLoad, &i]
struct LoadArrayErrorClosure_142718450 {
    LoadArrayErrorClosure_142718450(const IVMSaveLoadInterface& arInterface, Array*& arpArray, unsigned int& arIndex)
        : aSaveLoadInterface(arInterface), apArrayToLoad(arpArray), i(arIndex) {}
    static const void* const* Vtable() { return DAT_14307bee0; }

    const IVMSaveLoadInterface& aSaveLoadInterface;
    Array*& apArrayToLoad;
    unsigned int& i;
};
}

// src: PC_PDB_2019 0x142718450
bool BSScript::Array::LoadArray(Array* apArrayToLoad, unsigned int auiElementCount, const BSStorage& arStorage,
                                const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid) {
    AutoMemContext kContext(0x14);
    bool bResult = true;
    for (unsigned int i = 0; bResult && i < auiElementCount; ++i) {
        Variable kElement;
        bResult = kElement.ReadVariable(arStorage, aSaveLoadInterface, arVM, arbDataValid);
        if (apArrayToLoad) {
            if (bResult) {
                Variable& rDest = apArrayToLoad->ElementsA[i];
                if (kElement.GetType().GetRawType() == TypeInfo::kObject && kElement.GetType().GetObjectTypeInfo()->GetName() == DAT_14671e8b0)
                    rDest.FromObject(kElement.AsObjectReference());
                else
                    rDest = kElement;
            } else {
                arVM.PostErrorToLogger(LoadArrayErrorClosure_142718450(aSaveLoadInterface, apArrayToLoad, i), ErrorLogger::kError);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_142718450
#pragma pop_macro("VSLOT")

// @f4 0x142718610
namespace f4m_142718610 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142718610Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
// BSTArrayBase::InitialReserve  src: f4decomp_symbols.json
bool FUN_141b10d50(BSTArrayBase* base, const Unknown142718610Functor& functor, uint32_t count, uint32_t itemSize);

// A count of references kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

namespace BSScript {

// The type of a script value.  src: PC_PDB_2019 BSScript::TypeInfo
class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct,
        kNoneArray = 11,
        kObjectArray,
        kStringArray,
        kIntArray,
        kFloatArray,
        kBoolArray,
        kVarArray
    };

    static const uint64_t uiComplexTypeIsArrayFlagC = 1;

    TypeInfo(RawType aType)
    {
        uData.uiRawType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(const TypeInfo& aType) : uData(aType.uData) {}

    uint32_t GetRawType() const { return static_cast<uint32_t>(uData.uiRawType); }
    bool IsComplex() const { return GetRawType() >= 0x12; }
    bool IsArray() const
    {
        uint32_t type = GetRawType();
        return (type >= kNoneArray && type <= kVarArray) || (IsComplex() && (uData.uiRawType & uiComplexTypeIsArrayFlagC));
    }

    union Data {
        RawType eRawType;
        uint64_t uiRawType;
    } uData;
};

// A script value.  src: PC_PDB_2019 BSScript::Variable
class Variable {
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}
    explicit Variable(const TypeInfo& aType) : VarType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void Swap(Variable& aOther)
    {
        TypeInfo type(VarType);
        VarType = aOther.VarType;
        aOther.VarType = type;
        uint64_t value = uiValue;
        uiValue = aOther.uiValue;
        aOther.uiValue = value;
    }

private:
    void Cleanup();

public:
    TypeInfo VarType;
    uint64_t uiValue;
};

// A BSTArray<Variable>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown142718610Array {
public:
    Unknown142718610Array()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    void Reserve(uint32_t count)
    {
        Unknown142718610Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(Variable));
    }

    void Push(Variable& item)
    {
        Unknown142718610Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Variable));
        functor.vtable = DAT_142c496c8;
        Variable* slot = static_cast<Variable*>(allocator.data) + index;
        if (slot) {
            Variable* added = new (slot) Variable();
            item.Swap(*added);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The element type of an array type; any other type unchanged.
inline TypeInfo ElementTypeOf(const TypeInfo& aType)
{
    TypeInfo result(aType);
    if (result.IsArray()) {
        if (result.IsComplex()) {
            result.uData.uiRawType &= ~TypeInfo::uiComplexTypeIsArrayFlagC;
        } else {
            uint32_t type = result.GetRawType();
            if (type >= TypeInfo::kNoneArray && type <= TypeInfo::kVarArray) {
                type -= 10;
            }
            result.uData.eRawType = static_cast<TypeInfo::RawType>(type);
        }
    }
    return result;
}

// A BSSpinLock that starts unlocked.
struct Unknown142718610Lock : BSSpinLock {
    Unknown142718610Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// A script array.  src: PC_PDB_2019 BSScript::Array
class Array : public BSIntrusiveRefCounted {
private:
    Array(const TypeInfo& aType, unsigned int auiElementCount);

public:
    TypeInfo ElementType;
    Unknown142718610Lock ElementsLock;
    Unknown142718610Array ElementsA;
};

// Makes an array of auiElementCount values of the element type of aType (aType itself when it is not an array type).
// src: PC_PDB_2019 0x142718610
Array::Array(const TypeInfo& aType, unsigned int auiElementCount) : ElementType(ElementTypeOf(aType))
{
    ElementsA.Reserve(auiElementCount);
    for (unsigned int i = 0; i < auiElementCount; ++i) {
        Variable element(aType);
        ElementsA.Push(element);
    }
}

}
}   // namespace f4m_142718610

// @f4 0x1427189c0
namespace f4m_1427189c0 {
extern "C" {
    extern void* DAT_14307bef8;
    extern int DAT_1438cce00;
    extern uint64_t DAT_1438cc980;
    void FUN_141b0f450(uint64_t* heap, int* state);
    void* FUN_141b0e470(uint64_t* heap);
}

void* FUN_141b13f70(void* scrapHeap, uint32_t size, uint32_t alignment);

struct FunctorImpl_1427189c0 {
    void** vtable;                   
    uint32_t* index;                 
    void* callback;                  
};

struct ThreadScrapFunction_1427189c0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    void* impl;                      
};

struct Variable_1427189c0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    void FUN_1426f0740(void* logger, void* condFunc, ThreadScrapFunction_1427189c0& reportFunc);
};

struct TypeInfo_1427189c0 {
    uint64_t unk00;                  
    uint32_t FUN_1404de1a0() const;
};

struct ScriptArray_1427189c0 {
    uint64_t unk00;                  
    TypeInfo_1427189c0 typeInfo;     
    BSSpinLock lock;                 
    Variable_1427189c0* elements;    
    uint64_t unk20;                  
    uint32_t count;                  
    uint32_t unk2c;                  
};

void FUN_1427189c0(ScriptArray_1427189c0* array, void* logger, void* condFunc, void* reportFunc)
{
    uint32_t index = 0;
    uint32_t type = array->typeInfo.FUN_1404de1a0();
    if (type != 1 && type != 6 && type != 7)
        return;

    index = 0;
    FunctorImpl_1427189c0 lambda;
    lambda.index = &index;
    lambda.callback = reportFunc;
    BSAutoLock<BSSpinLock> autoLock(array->lock);
    for (; index < array->count; ++index)
    {
        lambda.vtable = (void**)&DAT_14307bef8;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* scrapHeap = FUN_141b0e470(&DAT_1438cc980);
        FunctorImpl_1427189c0* impl = (FunctorImpl_1427189c0*)FUN_141b13f70(scrapHeap, 0x20, 8);
        if (impl)
            *impl = lambda;
        else
            impl = 0;
        ThreadScrapFunction_1427189c0 func;
        func.impl = impl;
        array->elements[index].FUN_1426f0740(logger, condFunc, func);
        FunctorImpl_1427189c0* held = (FunctorImpl_1427189c0*)func.impl;
        if (held)
            ((void (__cdecl *)(void*, bool))held->vtable[4])(held, held != (void*)&func);
    }
}
}   // namespace f4m_1427189c0
