// src/f4staging/f4blk_1421c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421c8070
namespace f4m_1421c8070 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; } } } }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421c8070
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::Object*, AllocatorGH<GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl::Object* const& val);
}
}   // namespace f4m_1421c8070

// @f4 0x1421c83d0
namespace f4m_1421c83d0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421c83d0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl::Object*, AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl::Object**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl::Object*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl::Object**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl::Object*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421c83d0

// @f4 0x1421c8470
namespace f4m_1421c8470 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; } } } }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421c8470
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::Object*, AllocatorGH<GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1421c8470

// @f4 0x1421c84f0
namespace f4m_1421c84f0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1421c83d0(ArrData* self, void* heap, uint64_t newCap);

void target_1421c84f0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1421c83d0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1421c83d0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421c84f0

// @f4 0x1421c85a0
namespace f4m_1421c85a0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1421c85a0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1421c85a0

// @f4 0x1421c8610
namespace f4m_1421c8610 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1421c8610(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1421c8610

// @f4 0x1421c8680
namespace f4m_1421c8680 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1421c8680(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1421c8680

// @f4 0x1421c8850
namespace f4m_1421c8850 {
extern const uint16_t DAT_142eb5e00[];

namespace Scaleform {

inline int SFiswspace(wchar_t ch)
{
    unsigned page = DAT_142eb5e00[ch >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    unsigned bits = DAT_142eb5e00[page + ((ch >> 4) & 15)];
    return (bits & (1u << (ch & 15))) != 0;
}

class String {
    uintptr_t heapTypeBits;
public:
    void operator=(const char*);
};

template<class T> class AutoPtr {
    T* object;
    bool ownsObject;
};

namespace GFx {
struct ASStringNode { const char* pData; };
class ASConstString {
public:
    ASStringNode* pNode;
    unsigned long GetFirstCharAt(size_t index, const char** pstr) const;
    unsigned long GetNextChar(const char** pstr) const;
};
class ASString : public ASConstString {};

namespace AS3 {
class VM;
class Traits;
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
    uintptr_t collectorAndFlags;
    RefCountBaseGC* next;
    RefCountBaseGC* prev;
    unsigned refCount;
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    SPtr<Traits> pTraits;
    class UserDataHolder;
    void* DynAttrs; // Hash table storage.
    UserDataHolder* pUserDataHolder;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    VM* vm;
    struct EventDispatcherImpl;
    AutoPtr<EventDispatcherImpl> impl;
};
}
namespace fl_net {

class SharedObject : public fl_events::EventDispatcher {
    SPtr<fl::Object> DataObj;
    String Name;
    String LocalPath;
public:
    bool SetNameAndLocalPath(const ASString& name, const ASString& localPath);
};

// src: PC_PDB_2019 0x1421c8850
bool SharedObject::SetNameAndLocalPath(const ASString& name, const ASString& localPath)
{
    const char* pstr;
    for (unsigned long ch = name.GetFirstCharAt(0, &pstr); ch; ch = name.GetNextChar(&pstr)) {
        switch (ch) {
        case '"': case '#': case '%': case '&': case '\'':
        case ',': case ':': case ';': case '<': case '>':
        case '?': case '\\': case '~':
            return false;
        }
        if (SFiswspace(static_cast<wchar_t>(ch)))
            return false;
    }
    Name = name.pNode->pData;
    LocalPath = localPath.pNode->pData;
    return true;
}

} // namespace fl_net
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c8850

// @f4 0x1421c89a0
namespace f4m_1421c89a0 {
void FUN_1420c6790(void);

uint64_t* FUN_1421c89a0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1421c89a0

// @f4 0x1421c8a20
namespace f4m_1421c8a20 {
struct RefObject_1421c8a20 {
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint32_t refCount;             
};

struct Level4_1421c8a20 {
    uint8_t unk00[0x208];          
    void* unk208;                  
};

struct Level3_1421c8a20 {
    uint8_t unk00[0x10];           
    Level4_1421c8a20* unk10;       
};

struct Level2_1421c8a20 {
    uint8_t unk00[0x80];           
    Level3_1421c8a20* unk80;       
};

struct Self_1421c8a20 {
    uint8_t unk00[0x28];           
    Level2_1421c8a20* unk28;       
    uint8_t unk30[0x30];           
    void* unk60;                   
};

struct Variant_1421c8a20 {
    int32_t bits;                  
    uint64_t value;                
    uint64_t extra;                

    inline void Release();
};

RefObject_1421c8a20* FUN_1421abf60(void* source, void* tag);
void* FUN_142065bd0(Variant_1421c8a20* variant, RefObject_1421c8a20** objectSlot);
void FUN_142080fd0(void** target, void* value);
void FUN_1420c6b30(Variant_1421c8a20* variant);
void FUN_1420c6890(Variant_1421c8a20* variant);
void FUN_1421aca00(RefObject_1421c8a20* object);

inline void Variant_1421c8a20::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

void FUN_1421c8a20(Self_1421c8a20* self, void* tag)
{
    void* chainValue = self->unk28->unk80->unk10->unk208;
    RefObject_1421c8a20* object = FUN_1421abf60(chainValue, tag);

    RefObject_1421c8a20* objectSlot = object;
    ++object->refCount;

    Variant_1421c8a20 variant;
    void* value = FUN_142065bd0(&variant, &objectSlot);
    FUN_142080fd0(&self->unk60, value);
    variant.Release();

    RefObject_1421c8a20* finalObject = objectSlot;
    if (--finalObject->refCount == 0)
        FUN_1421aca00(finalObject);
}
}   // namespace f4m_1421c8a20

// @f4 0x1421c8c30
namespace f4m_1421c8c30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void FUN_1420c6890(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    bool IsUndefined() const { return kind == 0; }
    bool IsNull() const { return (kind - 12 <= 3 || kind == 10) && pObject == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    void Assign(const Value& other) throw();

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

class VMAppDomain;
namespace Instances { namespace fl_utils { class ByteArray; } }

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the members used here)
class VM
{
public:
    bool IsException() const { return HandleException; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    void Throw(const Value& v) { HandleException = true; ExceptionObj.Assign(v); }

private:
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* gname, VMAppDomain& domain, Value& result, unsigned int argc, const Value* argv, bool extCall) throw();

public:

    char unk000[0xa8];
    bool HandleException;           // a8
    Value ExceptionObj;             // b0
    char unk0d0[0x1a0 - 0xd0];
    VMAppDomain* CurrentDomain;     // 1a0
};

// src: Scaleform SDK (Traits: the VM it belongs to)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk000[0x80];
    VM* pVM;                // 80
};

namespace Instances {

namespace fl {
// src: Scaleform SDK (Instances::fl::Object, reduced to its traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk000[0x28];
    Traits* pTraits;        // 28
};
}

namespace fl_utils {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_utils::ByteArray)
class ByteArray : public fl::Object
{
protected:
    void ThrowEOFError_1421c8c30();
};

// src: PC_PDB_2019 0x1421c8c30
void ByteArray::ThrowEOFError_1421c8c30()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_1421c8c30
