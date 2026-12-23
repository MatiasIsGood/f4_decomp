// src/f4staging/f4blk_1426f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1426fe730
namespace f4m_1426fe730 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ref_FUN_1426ff4c0 {long count;Ref_FUN_1426ff4c0(void*,unsigned,unsigned,void*);static void* operator new(size_t,unsigned n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0((size_t)n*32+24,0,false);}void FUN_140cf8d40(unsigned);};
struct Source {char fields[0x10];unsigned packed;char unknown[4];char entries;};
struct Owner {Ref_FUN_1426ff4c0* ref;void FUN_1426fe730(void*,unsigned,unsigned,void*);};
void Owner::FUN_1426fe730(void* arg,unsigned value,unsigned n,void* entries){Context scope(0x16);Ref_FUN_1426ff4c0* result=new(n) Ref_FUN_1426ff4c0(arg,value,n,entries);Ref_FUN_1426ff4c0* old=ref;if(result!=old){if(result)_InterlockedIncrement(&result->count);ref=result;if(old&&!_InterlockedDecrement(&old->count))old->FUN_140cf8d40(1);}}
}   // namespace f4m_1426fe730

// @f4 0x1426fe820
namespace f4m_1426fe820 {
// src: PC_PDB_2019 0x1426fe820

namespace BSStringPool { class Entry; }

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (class name)
template <class T, class R>
class BSTSmartPointer {
public:
    __forceinline BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (apObject != pOld) {
            if (apObject) apObject->IncRef();
            pPtr = apObject;
            if (pOld && pOld->DecRef() == 0) FUN_140cf8d40(pOld, 1);
        }
        return *this;
    }
    T* pPtr;
};

namespace BSScript { class BoundScript; }
void* FUN_140cf8d40(BSScript::BoundScript* p, unsigned int f);

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class TypeInfo {
public:

    unsigned __int64 uiRawType;
};

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() { uiValue = 0; VarType.uiRawType = 0; }
    Variable(int) : VarType(), uiValue(0) {}
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 (class name)
class BoundScript : public BSIntrusiveRefCounted {
public:
    enum DiffType { kNone };
    struct Property {
        __forceinline Property() : usA(0), usB(1) {}
        BSFixedString sName;
        unsigned short usA;
        unsigned short usB;
        Variable kValue;
    };

    __forceinline BoundScript(const BSFixedString& asType, DiffType aeDiffType) : sType(asType), eDiffType(aeDiffType), uiPropertyCount(0)
    {
        for (unsigned int i = 0; i < uiPropertyCount; ++i)
            new (reinterpret_cast<Property*>(this + 1) + i) Property();
    }
    ~BoundScript();
    void* operator new(size_t s) { return MemoryManager::Instance().Allocate(s, 0, false); }
    void operator delete(void* p);

    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arOutResult, const BSFixedString& asType, DiffType aeDiffType);

    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned int uiPropertyCount : 29;
};

void BoundScript::Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arOutResult, const BSFixedString& asType, DiffType aeDiffType)
{
    MemoryContextScope kScope(0x16);
    arOutResult = new BoundScript(asType, aeDiffType);
}
}
}   // namespace f4m_1426fe820

// @f4 0x1426fe960
namespace f4m_1426fe960 {
struct PropertySetting { char data[32]; };
struct BoundScript {
    int refCount;
    int pad;
    BSFixedString sType;
    unsigned int eDiffType : 3;
    unsigned int uiPropertyCount : 29;
    int pad2;
    PropertySetting properties[1];
};
struct BoundScriptPtr { BoundScript* pPtr; };

void* FUN_141b0efd0(void* mgr, size_t size, unsigned int align, bool aligned);
void FUN_141b0f450(void* mgr, unsigned int* fence);
BoundScript* FUN_1426ff4c0(void* mem, const BSFixedString& type, int diff, unsigned int count, const PropertySetting* props);
void FUN_140cf8d40(BoundScript* obj, unsigned int flags);
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x1426fe960
void BoundScript_Create(BoundScriptPtr& arOutResult, const BSFixedString& asType, int aeDiffType, const BoundScript& arCopyFrom)
{
    struct ScopedContext {
        uint32_t previous;
        ScopedContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
        ~ScopedContext() { DAT_146a8c9c0 = previous; }
    } scoped(22);
    unsigned int count = arCopyFrom.uiPropertyCount;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = FUN_141b0efd0(&DAT_1438cc980, (size_t)count * 32 + 24, 0, false);
    BoundScript* obj = mem ? FUN_1426ff4c0(mem, asType, aeDiffType, count, count ? arCopyFrom.properties : 0) : 0;
    BoundScript* old = arOutResult.pPtr;
    if (obj != old) {
        if (obj)
            _InterlockedIncrement((long*)obj);
        arOutResult.pPtr = obj;
        if (old && _InterlockedDecrement((long*)old) == 0)
            FUN_140cf8d40(old, 1);
    }
}
}   // namespace f4m_1426fe960

// @f4 0x1426fec80
namespace f4m_1426fec80 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ref_FUN_1426ff4c0 {long count;Ref_FUN_1426ff4c0(void*,unsigned,unsigned,void*);static void* operator new(size_t,unsigned n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0((size_t)n*32+24,0,false);}void FUN_140cf8d40(unsigned);};
struct Source {char fields[0x10];unsigned packed;char unknown[4];char entries;};
struct Owner {Ref_FUN_1426ff4c0* ref;void FUN_1426fec80(Source*);};
void Owner::FUN_1426fec80(Source* source){Context scope(0x16);unsigned n=source->packed>>3;Ref_FUN_1426ff4c0* result=new(n) Ref_FUN_1426ff4c0(&source->fields[8],(int)(source->packed<<29)>>29,n,n?&source->entries:0);Ref_FUN_1426ff4c0* old=ref;if(result!=old){if(result)_InterlockedIncrement(&result->count);ref=result;if(old&&!_InterlockedDecrement(&old->count))old->FUN_140cf8d40(1);}}
}   // namespace f4m_1426fec80

// @f4 0x1426fee70
namespace f4m_1426fee70 {
// The memory context of the current thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct Unknown1426fee70ContextScope {
    Unknown1426fee70ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1426fee70ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1426fee70Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1426fee70Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray on the scrap heap.
template <class T>
class Unknown1426fee70Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown1426fee70Array(uint32_t count)
    {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        FUN_141b10d00(this);
        Unknown1426fee70Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(T));
    }
    ~Unknown1426fee70Array()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            DestroyItems(items, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    uint32_t Add(const T& item)
    {
        Unknown1426fee70Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
        return index;
    }
};

struct BSTSmartPointerIntrusiveRefCount {
};

// A counted reference.  src: PC_PDB_2019 0x1426fee70 (parameter type)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSScript {

// An object's script and the values of its properties, which follow it in memory.  src: PC_PDB_2019 BSScript::BoundScript
class BoundScript {
public:
    enum DiffType {};

    // A property value.  src: PC_PDB_2019 BSScript::BoundScript::SimpleValue
    class SimpleValue {
    public:
        SimpleValue(const SimpleValue& other);
        ~SimpleValue() { DestructValue(); }

        uint32_t eType : 16;
        DiffType eDiffType : 16;
        int64_t data[2];

    private:
        void DestructValue();
    };

    // A property's name and value.  src: PC_PDB_2019 BSScript::BoundScript::PropertySetting
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };

    static void MakeDiff(BSTSmartPointer<BoundScript>& arOutDiff, const BoundScript& arChild);

    const PropertySetting* GetProperties() const { return reinterpret_cast<const PropertySetting*>(this + 1); }

    uint32_t refCount;
    BSFixedString sType;
    DiffType eDiffType : 3;
    uint32_t uiPropertyCount : 29;
};

} // namespace BSScript

// BSScript::BoundScript::Create<BSScrapArrayAllocator>.  src: f4decomp_symbols.json
void FUN_142700040(BSTSmartPointer<BSScript::BoundScript>& arOutBound, const BSFixedString& arType, BSScript::BoundScript::DiffType aeDiffType,
                   Unknown1426fee70Array<BSScript::BoundScript::PropertySetting>& arProperties);

namespace BSScript {

// Builds in arOutDiff a script of the child's type holding only the child's properties whose values are not
// inherited.  src: PC_PDB_2019 0x1426fee70
void BoundScript::MakeDiff(BSTSmartPointer<BoundScript>& arOutDiff, const BoundScript& arChild)
{
    Unknown1426fee70ContextScope context(0x16);
    Unknown1426fee70Array<PropertySetting> nonInherited(arChild.uiPropertyCount);
    const PropertySetting* properties = arChild.GetProperties();
    uint32_t count = arChild.uiPropertyCount;
    for (uint32_t i = 0; i < count; ++i) {
        const PropertySetting& property = properties[i];
        if (property.value.eDiffType != 2) {
            nonInherited.Add(property);
        }
    }
    FUN_142700040(arOutDiff, arChild.sType, arChild.eDiffType, nonInherited);
}

} // namespace BSScript
}   // namespace f4m_1426fee70
