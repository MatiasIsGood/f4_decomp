// src/f4staging/f4blk_142200000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x142202450
namespace f4m_142202450 {
// src: PC_PDB_2019 0x142202450 void Scaleform::GFx::LoadProcess::AddImportData(Scaleform::GFx::ImportData* pnode)
// (Scaleform/GFx/GFx_LoadProcess.cpp). Layouts from the PDB; only the members this function touches are spelled out.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 Scaleform::GFx::ImportData (48 bytes)
class ImportData
{
public:
    uint8_t Imports[0x18];          // ArrayLH<ImportData::Symbol>
    uint8_t* SourceUrl;             // StringLH
    unsigned int Frame;
    unsigned int ImportIndex;
    ImportData* volatile pNext;     // AtomicPtr<ImportData>
};

// The import list of MovieDataDef::LoadTaskData: the head is an AtomicPtr (read once into a register), the tail plain.
struct LoadTaskDataImports142202450
{
    uint8_t pad0[0x110];
    ImportData* volatile pImportData;   // AtomicPtr<ImportData>
    ImportData* pImportDataLast;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess (1056 bytes)
class LoadProcess
{
public:
    void AddImportData(ImportData* pnode);

    uint8_t pad0[0x38];
    LoadTaskDataImports142202450* pLoadData;    // Ptr<MovieDataDef::LoadTaskData>
    uint8_t pad40[0x36c - 0x40];
    unsigned int ImportIndex;
    uint8_t pad370[0x378 - 0x370];
    unsigned int ImportDataCount;
    uint8_t pad37c[0x390 - 0x37c];
    ImportData* pImportData;
};

void LoadProcess::AddImportData(ImportData* pnode)
{
    pnode->ImportIndex = ImportIndex++;
    if (!pImportData)
        pImportData = pnode;
    LoadTaskDataImports142202450* pdata = pLoadData;
    if (!pdata->pImportData) {
        pdata->pImportData = pnode;
        pdata->pImportDataLast = pnode;
    } else {
        pdata->pImportDataLast->pNext = pnode;
        pdata->pImportDataLast = pnode;
    }
    ImportDataCount++;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142202450

// @f4 0x1422024b0
namespace f4m_1422024b0 {
void FUN_14210ebf0(void*, void*);

void FUN_1422024b0(void* apArg1, void* apArg2)
{
    FUN_14210ebf0(apArg2, apArg2);
}
}   // namespace f4m_1422024b0

// @f4 0x1422024c0
namespace f4m_1422024c0 {
struct EventContext1422024c0_1422024c0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    void* data18;                   
    void* data20;                   
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    void* data40;                   
    uint64_t unk48;                 
};

struct ConditionObject1422024c0_1422024c0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint8_t unk50[0x280];           
};

struct TargetComponent1422024c0_1422024c0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    uint64_t unk70;                 
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t unk88;                 
    uint64_t unk90;                 
    uint64_t unk98;                 
    uint64_t unka0;                 
    uint64_t unka8;                 
    uint64_t unkb0;                 
    uint64_t unkb8;                 
    uint64_t unkc0;                 
    uint64_t unkc8;                 
    uint32_t configValue;           
};

struct Object1422024c0_1422024c0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    EventContext1422024c0_1422024c0* context; 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    TargetComponent1422024c0_1422024c0* component; 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint8_t unk50[0x280];           
    uint8_t unk2d0[0x80];           
    uint16_t sourceValue;           
};

bool FUN_14212dca0(ConditionObject1422024c0_1422024c0* condition, void* passthrough, void* data18, void* data40, void* data20, bool flag);
void FUN_1421f6b10(TargetComponent1422024c0_1422024c0* component, void* dataBuffer);

bool FUN_1422024c0(Object1422024c0_1422024c0* object, void* passthrough)
{
    EventContext1422024c0_1422024c0* context = object->context;

    void* data18 = context->data18;
    void* data20 = context->data20;
    void* data40 = context->data40;

    if (!FUN_14212dca0((ConditionObject1422024c0_1422024c0*)((char*)object + 0x50), passthrough, data18, data40, data20, true))
        return false;

    object->component->configValue = object->sourceValue;
    FUN_1421f6b10(object->component, object->unk2d0);
    return true;
}
}   // namespace f4m_1422024c0

// @f4 0x142202520
namespace f4m_142202520 {
struct Inner_142202520 {
    virtual void unk00();
    virtual void unk08(void* a, void* b);
};

struct Holder_142202520 {
    uint64_t unk00;
    uint64_t unk08;
    struct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        Inner_142202520* inner;  
    }* unk10;
};

void FUN_142041150(void* a, void* b);

void FUN_142202520(Holder_142202520* holder, void* a, void* b)
{
    Inner_142202520* inner = holder->unk10->inner;
    if (inner == 0) {
        FUN_142041150(a, b);
    } else {
        inner->unk08(a, b);
    }
}
}   // namespace f4m_142202520

// @f4 0x142202550
namespace f4m_142202550 {
// src: PC_PDB_2019 0x142202550 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, base classes, template arguments, enum values, helper names)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Realloc, Free)
    template <int Id>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void* heapAddr, unsigned __int64 size, const char* file, unsigned int line)
        {
            AllocInfo info(Id, file, line);
            return DAT_146577eb0->Alloc(size, &info);
        }
        static void* Realloc(void* p, unsigned __int64 newSize, const char* file, unsigned int line)
        {
            return DAT_146577eb0->Realloc(p, newSize);
        }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class T, int Id>
    class AllocatorGH : public AllocatorBaseGH<Id>
    {
    };

    // src: PDB 1.10.155 (member, accessors)
    template <int Minimum, int Grain, bool Fixed>
    struct ArrayConstPolicy
    {
        unsigned __int64 GetMinCapacity() const { return Minimum; }
        unsigned __int64 GetGranularity() const { return Grain; }
        bool NeverShrinking() const { return Fixed; }
        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 capacity) { Capacity = capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, GetCapacity, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* heapAddr, unsigned __int64 newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            {
                return;
            }
            if (newCapacity < Policy.GetMinCapacity())
            {
                newCapacity = Policy.GetMinCapacity();
            }

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocation::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                unsigned __int64 granularity = Policy.GetGranularity();
                newCapacity = (newCapacity + granularity - 1) / granularity * granularity;
                if (Data)
                {
                    Data = static_cast<T*>(Allocation::Realloc(Data, sizeof(T) * newCapacity, 0, 0));
                }
                else
                {
                    Data = static_cast<T*>(Allocation::Alloc(heapAddr, sizeof(T) * newCapacity, 0, 0));
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(heapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Clear)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (destructor)
        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
        };

        // src: PDB 1.10.155 (members, LoadStateType)
        class LoadProcess
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot = 0,
                LS_LoadingSprite = 1,
                LS_LoadState_Count = 2
            };

            void CleanupFrameTags();

            uint8_t unknown000[0x3c8];
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, false> > FrameTags[LS_LoadState_Count];
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, false> > InitActionTags;
        };

        void LoadProcess::CleanupFrameTags()
        {
            unsigned __int64 i;
            for (i = 0; i < FrameTags[LS_LoadingSprite].GetSize(); ++i)
            {
                FrameTags[LS_LoadingSprite][i]->~ExecuteTag();
            }
            for (i = 0; i < FrameTags[LS_LoadingRoot].GetSize(); ++i)
            {
                FrameTags[LS_LoadingRoot][i]->~ExecuteTag();
            }
            for (i = 0; i < InitActionTags.GetSize(); ++i)
            {
                InitActionTags[i]->~ExecuteTag();
            }

            FrameTags[LS_LoadingSprite].Clear();
            FrameTags[LS_LoadingRoot].Clear();
            InitActionTags.Clear();
        }
    }
}
}   // namespace f4m_142202550

// @f4 0x142202740
namespace f4m_142202740 {
// Scaleform array (SF_Array.h): clearing an array (resize to zero; the buffer shrinks to the policy minimum).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { class ExecuteTag; }

// src: PC_PDB_2019 0x142202740
template void ArrayBase<ArrayData<GFx::ExecuteTag*, AllocatorGH<GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, 0> > >::Clear();

}
}   // namespace f4m_142202740

// @f4 0x1422027c0
namespace f4m_1422027c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ec90(void*);

void FUN_1422027c0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1422027c0

// @f4 0x1422027f0
namespace f4m_1422027f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ec90(void*);

void FUN_1422027f0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1422027f0

// @f4 0x142202820
namespace f4m_142202820 {
struct TransferObject_142202820
{
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    void* unk48;    
    void* unk50;    
    void* unk58;    
    void* unk60;    
};

struct Factory_142202820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t kind, uint32_t param);
};

extern Factory_142202820* DAT_146577eb0;

void* FUN_142200900(void* finder, void* value);
void* FUN_142200870(void* factory);
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

static inline void AssignRefField_142202820(void*& destField, void* const& incoming)
{
    if (incoming)
        FUN_14210ebf0(incoming);
    if (destField)
        FUN_14210ec90(destField);
    destField = incoming;
}

TransferObject_142202820* FUN_142202820(TransferObject_142202820* source)
{
    void* finder = DAT_146577eb0->unk50(0x50, 0);
    TransferObject_142202820* dest = 0;
    void* converted;
    if (finder)
        converted = FUN_142200900(finder, source->unk10);
    else
        converted = 0;

    void* maker = DAT_146577eb0->unk50(0x90, 0);
    if (maker)
    {
        dest = (TransferObject_142202820*)FUN_142200870(maker);
        if (dest)
        {
            AssignRefField_142202820(dest->unk10, converted);
            AssignRefField_142202820(dest->unk60, source->unk60);
            AssignRefField_142202820(dest->unk18, source->unk18);
            AssignRefField_142202820(dest->unk28, source->unk28);
            AssignRefField_142202820(dest->unk30, source->unk30);
            AssignRefField_142202820(dest->unk20, source->unk20);
            AssignRefField_142202820(dest->unk58, source->unk58);
            AssignRefField_142202820(dest->unk38, source->unk38);
            AssignRefField_142202820(dest->unk40, source->unk40);
            AssignRefField_142202820(dest->unk48, source->unk48);
            AssignRefField_142202820(dest->unk50, source->unk50);
        }
    }

    if (converted)
        FUN_14210ec90(converted);

    return dest;
}
}   // namespace f4m_142202820

// @f4 0x142202a40
namespace f4m_142202a40 {
extern void *FUN_1421fc420(void *, size_t);
extern void FUN_142202740(void *);
namespace Scaleform { namespace GFx {
class ExecuteTag;
class LogState;
struct LoadStates { char stateBase[24]; LogState *pLog; };
struct Frame {
    ExecuteTag **pTagPtrList;
    unsigned TagCount;
    Frame() : pTagPtrList(0), TagCount(0) {}
};
struct DataAllocator {
    unsigned char *pCurrent;
    size_t BytesLeft;
    void *Alloc(size_t bytes) {
        bytes = (bytes + 7) & ~size_t(7);
        if (bytes <= BytesLeft) {
        unsigned char *start = pCurrent;
        pCurrent += bytes;
        BytesLeft -= bytes;
        return start; } return FUN_1421fc420(this, bytes);
    }
};
struct LoadTaskData {
    virtual ~LoadTaskData();
    virtual void AddRef();
    virtual void SetLoadingPlaylistFrame(const Frame &, LogState *);
    virtual void SetLoadingInitActionFrame(const Frame &, LogState *);
    void *refState;
    DataAllocator TagMemAllocator;
};
struct TimelineIODef {
    void **vtable;
    void SetLoadingPlaylistFrame(const Frame &frame, LogState *log) {
        typedef void (*SetFrame)(TimelineIODef *, const Frame &, LogState *);
        reinterpret_cast<SetFrame>(vtable[16])(this,frame,log);
    }
};
struct TagArray {
    ExecuteTag **Data;
    size_t Size, Capacity;
};
class LoadProcess {
    char task[24];
    LoadStates *pLoadStates;
    char loadSettings[24];
    LoadTaskData *pLoadData;
    char processState[888];
    int LoadState;
    TimelineIODef *pTimelineDef;
    TagArray FrameTags[2], InitActionTags;
    Frame makeFrame(TagArray &tags, LoadTaskData *data) {
        Frame frame;
        if (tags.Size) {
            size_t bytes = tags.Size * sizeof(ExecuteTag *);
            frame.pTagPtrList = static_cast<ExecuteTag **>(data->TagMemAllocator.Alloc(bytes));
            if (frame.pTagPtrList) {
                memcpy(frame.pTagPtrList, tags.Data, bytes);
                frame.TagCount = static_cast<unsigned>(tags.Size);
            }
            FUN_142202740(&tags);
        }
        return frame;
    }
public:
    void CommitFrameTags();
};
// src: PC_PDB_2019 0x142202a40
void LoadProcess::CommitFrameTags() {
    if (LoadState == 1) {
        LogState *log = pLoadStates->pLog;
        Frame frame = makeFrame(FrameTags[LoadState], pLoadData);
        pTimelineDef->SetLoadingPlaylistFrame(frame, log);
    } else {
        {
            LoadTaskData *data = pLoadData;
            LogState *log = pLoadStates->pLog;
            Frame frame = makeFrame(FrameTags[LoadState], data);
            data->SetLoadingPlaylistFrame(frame, log);
        }
        LoadTaskData *data = pLoadData;
        LogState *log = pLoadStates->pLog;
        { Frame frame = makeFrame(InitActionTags, data);
        data->SetLoadingInitActionFrame(frame, log); }
    }
}
}}
}   // namespace f4m_142202a40

// @f4 0x142202c90
namespace f4m_142202c90 {
struct ChildObject_142202c90
{
    virtual void unk00();
    virtual void unk08();
};

struct MainObject_142202c90
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool unk58();
    void* unk08Data;
    ChildObject_142202c90* child;
};

ChildObject_142202c90* FUN_1421395e0(MainObject_142202c90* object, void* arg);

ChildObject_142202c90* FUN_142202c90(MainObject_142202c90* object, void* arg)
{
    if (object->unk58())
    {
        object->child->unk08();
        return object->child;
    }
    return FUN_1421395e0(object, arg);
}
}   // namespace f4m_142202c90

// @f4 0x142202ce0
namespace f4m_142202ce0 {
extern uint64_t FUN_1421ffe20(uint64_t);

int64_t FUN_142202ce0(int64_t argument1)
{
  int64_t value1;

  value1 = FUN_1421ffe20((uint64_t)(*(uint64_t *)(argument1 + 0x38)));
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0xc) = *(uint32_t *)(argument1 + 0x378);
    *(uint64_t *)(value1 + 0x18) = *(uint64_t *)(argument1 + 0x390);
    *(uint32_t *)(value1 + 8) = *(uint32_t *)(argument1 + 0x380);
    *(uint64_t *)(value1 + 0x20) = *(uint64_t *)(argument1 + 0x3a8);
    *(uint32_t *)(value1 + 0x10) = *(uint32_t *)(argument1 + 0x37c);
    *(uint64_t *)(value1 + 0x28) = *(uint64_t *)(argument1 + 0x398);
    *(uint64_t *)(argument1 + 0x378) = 0;
    *(uint32_t *)(argument1 + 0x380) = 0;
    *(uint64_t *)(argument1 + 0x390) = 0;
    *(uint64_t *)(argument1 + 0x398) = 0;
    *(uint64_t *)(argument1 + 0x3a8) = 0;
  }
  return value1;
}
}   // namespace f4m_142202ce0

// @f4 0x142202d70
namespace f4m_142202d70 {
struct Result_142202d70
{
    void* unk00;
    void* unk08;
};

struct Vtbl_142202d70
{
    void* unk00;
    void (*unk08)(void* self, void* arg);
};

extern uint32_t DAT_14657eb48;
extern Vtbl_142202d70* DAT_14657eb40;
extern uint8_t DAT_142c01720;
extern uint8_t DAT_142ecaaa0;

void FUN_142936bcc(void* arg);

Result_142202d70* FUN_142202d70(Result_142202d70* result, void* arg)
{
    if ((DAT_14657eb48 & 1) == 0)
    {
        DAT_14657eb48 |= 1;
        DAT_14657eb40 = (Vtbl_142202d70*)&DAT_142ecaaa0;
        FUN_142936bcc(&DAT_142c01720);
    }

    Vtbl_142202d70* vtbl = DAT_14657eb40;
    vtbl->unk08(&DAT_14657eb40, arg);

    result->unk00 = &DAT_14657eb40;
    result->unk08 = arg;
    return result;
}
}   // namespace f4m_142202d70

// @f4 0x142202df0
namespace f4m_142202df0 {
// src: PC_PDB_2019 0x142202df0
extern "C" int atexit(void (*func)());

namespace Scaleform {
namespace Render { class ImageBase {}; class ImageSource : public ImageBase {}; }
namespace GFx {

class ResourceData
{
public:
    typedef void* DataHandle;
    class DataInterface;
    DataInterface* pInterface;
    DataHandle hData;
};

// ImageResourceCreator object (vtable pointer only)
struct Creator_142202df0
{
    struct VTable
    {
        void* dtor;
        void (*AddRef)(Creator_142202df0* self, ResourceData::DataHandle hdata);
    };
    VTable* vtbl;
};

class ImageResourceCreator
{
public:
    static ResourceData CreateImageResourceData(Render::ImageSource* pimage);
};

}
}

extern Scaleform::GFx::Creator_142202df0 DAT_14657eb50; // static inst
extern unsigned int DAT_14657eb58; // inst guard ($S5)
extern void* DAT_142ecaac0; // ImageResourceCreator vtable
void DAT_142c01730(); // inst atexit destructor

namespace Scaleform {
namespace GFx {

ResourceData ImageResourceCreator::CreateImageResourceData(Render::ImageSource* pimage)
{
    if (!(DAT_14657eb58 & 1))
    {
        DAT_14657eb58 |= 1;
        DAT_14657eb50.vtbl = (Creator_142202df0::VTable*)&DAT_142ecaac0;
        atexit(DAT_142c01730);
    }
    ResourceData rd;
    if (pimage)
    {
        DAT_14657eb50.vtbl->AddRef(&DAT_14657eb50, pimage);
        rd.pInterface = (ResourceData::DataInterface*)&DAT_14657eb50;
        rd.hData = pimage;
    }
    else
    {
        rd.pInterface = 0;
        rd.hData = 0;
    }
    return rd;
}

}
}
}   // namespace f4m_142202df0
