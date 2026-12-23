// src/f4staging/f4blk_1420b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1420b7460
namespace f4m_1420b7460 {
// src: PC_PDB_2019 0x1420b7460 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, ToCStr, GetSize)
    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        unsigned __int64 GetSize() const { return Size; }

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (member, operator*)
    template <class T>
    class Ptr
    {
    public:
        T& operator*() const { return *pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (member, constructor)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* object) : pV(object) {}

        T* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor, Append, operator+=)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            void Append(const char* str, unsigned __int64 len);
            void Append(const char* str) { Append(str, strlen(str)); }
            void Append(const ASString& str);

            void operator+=(const char* str) { Append(str); }
            void operator+=(const ASString& str) { Append(str); }
        };

        // src: PDB 1.10.155 (CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* str, unsigned __int64 length);

            ASString CreateString(const char* str, unsigned __int64 length) { return ASString(CreateStringNode(str, length)); }
        };

        // src: PDB 1.10.155 (members, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* str, unsigned __int64 length) const { return pStringManager->CreateString(str, length); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                // src: PDB 1.10.155 (members, GetKind, GetNameURI)
                class NamespaceInfo
                {
                public:
                    NamespaceKind GetKind() const { return Kind; }
                    const StringDataPtr& GetNameURI() const { return NameURI; }

                    NamespaceKind Kind;
                    StringDataPtr NameURI;
                };

                class ConstPool;

                // src: PDB 1.10.155 (members, GetNextMultinameIndex, GetNamespace, GetNextMultiname)
                class Multiname
                {
                public:
                    long GetNextMultinameIndex() const { return NextIndex; }
                    const NamespaceInfo& GetNamespace(const ConstPool& cp) const;
                    const Multiname& GetNextMultiname(const ConstPool& cp) const;

                    long Ind;
                    long NextIndex;
                    uint8_t unknown008[0x8];
                };
            }
        }
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (members, GetAnyNamespace, GetNamespace, GetMultiname)
                class ConstPool
                {
                public:
                    const NamespaceInfo& GetAnyNamespace() const { return any_namespace; }

                    // index 0 is the "any" namespace, which the file does not store
                    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
                    {
                        if (ind == 0)
                        {
                            return GetAnyNamespace();
                        }
                        return ConstNamespace[ind];
                    }
                    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

                    uint8_t unknown000[0x58];
                    ArrayLH<NamespaceInfo, 339, ArrayDefaultPolicy> ConstNamespace;
                    uint8_t unknown070[0x18];
                    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
                    const NamespaceInfo any_namespace;
                };

                inline const NamespaceInfo& Multiname::GetNamespace(const ConstPool& cp) const
                {
                    return cp.GetNamespace(Ind);
                }

                inline const Multiname& Multiname::GetNextMultiname(const ConstPool& cp) const
                {
                    return cp.GetMultiname(GetNextMultinameIndex());
                }

                // src: PDB 1.10.155 (member, GetConstPool)
                class File
                {
                public:
                    const ConstPool& GetConstPool() const { return Const_Pool; }

                    uint8_t unknown000[0x28];
                    ConstPool Const_Pool;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (member, GetStringManager, MakeInternedNamespace)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (slot 0, member, GetVM)
            class VMFile
            {
            public:
                virtual ~VMFile();

                VM& GetVM() const { return VMRef; }

                uint8_t unknown008[0x20];
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base, member, GetAbcFile, MakeInternedNamespace)
            class VMAbcFile : public VMFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File; }

                uint8_t unknown030[0x68];
                Ptr<Abc::File> File;

            private:
                virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(const Abc::Multiname& mn) const;
            };

            Pickable<Instances::fl::Namespace> VMAbcFile::MakeInternedNamespace(const Abc::Multiname& mn) const
            {
                const Abc::ConstPool& pool = GetAbcFile().GetConstPool();
                const Abc::NamespaceInfo& nameSpace = mn.GetNamespace(pool);
                const StringDataPtr& name = nameSpace.GetNameURI();
                StringManager& strings = GetVM().GetStringManager();
                ASString URI = strings.CreateString(name.ToCStr(), name.GetSize());

                // a name with a following multiname is interned as "first$second"
                if (mn.GetNextMultinameIndex() >= 0)
                {
                    const Abc::Multiname& next = mn.GetNextMultiname(pool);
                    const Abc::NamespaceInfo& nextNameSpace = next.GetNamespace(pool);
                    const StringDataPtr& nextName = nextNameSpace.GetNameURI();

                    URI += "$";
                    URI += strings.CreateString(nextName.ToCStr(), nextName.GetSize());
                }

                return GetVM().MakeInternedNamespace(nameSpace.GetKind(), URI);
            }
        }
    }
}
}   // namespace f4m_1420b7460

// @f4 0x1420b7590
namespace f4m_1420b7590 {
// src: PC_PDB_2019 0x1420b7590
namespace Scaleform {

template <class T> class Pickable
{
public:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

struct StringManagerHolder_1420b7590
{
    char pad[0x208];
    ASStringManager* pStringManager;
};

namespace AS3 {

namespace Abc {
enum NamespaceKind { NS_Undefined = -1 };
class NamespaceInfo
{
public:
    NamespaceKind Kind;
    const char* pName;
    unsigned __int64 NameSize;
    NamespaceKind GetKind() const { return Kind; }
};
class ConstPool
{
public:
    char pad[0x80];
    NamespaceInfo* Namespaces; // +0x80
    char pad88[0x40];
    NamespaceInfo AnyNamespace; // +0xc8
    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (ind == 0)
            return AnyNamespace;
        return Namespaces[ind];
    }
};
}

namespace Instances { namespace fl { class Namespace; } }

class VM
{
public:
    char pad[0x10];
    StringManagerHolder_1420b7590* pStringHolder;
    ASStringManager& GetStringManager() const { return *pStringHolder->pStringManager; }
    Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
};

class VMAbcFile
{
public:
    char pad08[0x20];
    VM* pVM;                  // +0x28
    char pad30[0x68];
    Abc::ConstPool* pFile;    // +0x98

    virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(unsigned __int64 nsIndex) const;
};

Pickable<Instances::fl::Namespace> VMAbcFile::MakeInternedNamespace(unsigned __int64 nsIndex) const
{
    const Abc::NamespaceInfo& info = pFile->GetNamespace(nsIndex);
    VM& vm = *pVM;
    Abc::NamespaceKind kind = info.GetKind();
    return vm.MakeInternedNamespace(kind, ASString(vm.GetStringManager().CreateStringNode(info.pName, info.NameSize)));
}

}
}
}
}   // namespace f4m_1420b7590

// @f4 0x1420b7630
namespace f4m_1420b7630 {
// src: PC_PDB_2019 0x1420b7630
extern char DAT_142eaf3e8;
namespace Scaleform {
template<class T> class Pickable {
public: T* p; Pickable(T* object):p(object) {}
};
namespace GFx { namespace AS3 {
namespace Abc { template<class T> int ReadU30(const T*&); }
template<int Stat> class RefCountBaseGC {
    void ReleaseInternal() const;
public:
    void* vtable;
    void* collector;
    void* previous;
    void* next;
    unsigned refs;
    void AddRef() { refs = (refs+1)&0x8fbfffff; }
    void Release() { if ((refs & 0x3fffff)!=0) { --refs; ReleaseInternal(); } }
};
namespace Instances { namespace fl { class Namespace : public RefCountBaseGC<328> {}; } }
typedef Instances::fl::Namespace NamespaceObject;
template<class T> class SPtr {
public:
    T* ptr;
    SPtr(T* p):ptr(p) { if (p) p->AddRef(); }
    SPtr(const SPtr& other):ptr(other.ptr) { if (ptr) ptr->AddRef(); }
    ~SPtr() { if (ptr && !(reinterpret_cast<uintptr_t>(ptr)&1)) ptr->Release(); }
};
struct NamespaceArray { SPtr<NamespaceObject>* data; size_t size,capacity; };
class NamespaceSet : public RefCountBaseGC<328> {
public: NamespaceArray array;
    NamespaceSet(void* gc) { collector = gc; refs = 1; vtable = &DAT_142eaf3e8; array.data=0; array.size=0; array.capacity=0; }
};
class Heap {
public: struct Methods { void* prefix[10]; void* (*Alloc)(Heap*,size_t,void*); }* methods;
};
struct VM { void* state[3]; void* collector; void* pools[2]; Heap* heap; };
class VMFile {
public:
    char fileState[0x28];
    VM* vm;
    NamespaceObject& GetInternedNamespace(size_t);
};
struct AbcFile { char poolHeader[0x98]; const unsigned char** sets; };
class VMAbcFile : public VMFile {
public:
    char readerState[0x68];
    AbcFile* abc;
    Pickable<NamespaceSet>* MakeInternedNamespaceSet(Pickable<NamespaceSet>*,size_t);
};
}}}
using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

void FUN_1420cb640(NamespaceArray*,void*,size_t);
Pickable<NamespaceSet>* VMAbcFile::MakeInternedNamespaceSet(Pickable<NamespaceSet>* result,size_t nsSetIndex) {
    Heap* heap = vm->heap;
    NamespaceSet* set = static_cast<NamespaceSet*>(heap->methods->Alloc(heap,sizeof(NamespaceSet),0));
    result->p = new (set) NamespaceSet(vm->collector);
    const unsigned char* ptr = abc->sets[nsSetIndex];
    unsigned count = Abc::ReadU30(ptr);
    for (unsigned i = 0; i<count; ++i) {
        unsigned index = Abc::ReadU30(ptr);
        NamespaceSet* target = result->p;
        SPtr<NamespaceObject> ns(&GetInternedNamespace(index));
        NamespaceArray& a = target->array;
        FUN_1420cb640(&a,&a,a.size+1);
        new (a.data+a.size-1) SPtr<NamespaceObject>(ns);
    }
    return result;
}
}   // namespace f4m_1420b7630

// @f4 0x1420b7f90
namespace f4m_1420b7f90 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

    unsigned int StatId;
};

// src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
    virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    static void* Realloc(void* memory, size_t newSize) { return DAT_146577eb0->Realloc(memory, newSize); }

    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

    static void Destruct(ElemT* p) { p->~ElemT(); }

    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;

    ArrayDataBase() : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    size_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t step = Policy.GetGranularity();
            newCapacity = (newCapacity + step - 1) / step * step;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* moved = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, kept;
                    kept = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < kept; ++i)
                    {
                        AllocT::Construct(&moved[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = kept; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = moved;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t before = Size;

        if (newSize < before)
        {
            AllocT::DestructArray(Data + newSize, before - newSize);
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

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    ArrayBase(MemoryHeap* heap) : Data(heap) {}

    size_t GetSize() const { return Data.Size; }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }

    ArrayDataT Data;
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
};

template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };

};

template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};



namespace Alg
{
// src: PDB 1.10.155 (function template Max; it takes its two arguments by value, as the library's does)
template <typename T>
__forceinline const T Max(const T a, const T b)
{
    return (b < a) ? a : b;
}
}

// src: PDB 1.10.155 (struct template, members pPrev and pNext with their untyped views)
template <class T>
struct ListNode
{
    union
    {
        T* pPrev;
        void* pVoidPrev;
    };

    union
    {
        T* pNext;
        void* pVoidNext;
    };
};

// src: PDB 1.10.155 (class template, members pData and BitsCount, Set, Clear and IsSet)
template <class AllocT>
class FixedBitSetBase
{
public:
    void Set(unsigned bitIndex) { pData[bitIndex >> 3] |= (1 << (bitIndex & 7)); }

    void Set(unsigned bitIndex, bool s) { (s) ? Set(bitIndex) : Clear(bitIndex); }

    void Clear(unsigned bitIndex) { pData[bitIndex >> 3] &= ~(1 << (bitIndex & 7)); }

    bool IsSet(unsigned bitIndex) const { return (pData[bitIndex >> 3] & (1 << (bitIndex & 7))) != 0; }

protected:
    unsigned char* pData;
    unsigned BitsCount;
};

// src: PDB 1.10.155 (class template, base)
template <int Tag>
class FixedBitSetDH : public FixedBitSetBase<AllocatorDH<unsigned char, Tag> >
{
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

// src: PDB 1.10.155 (class, base, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

namespace AS3
{
template <int Id>
class RefCountCollector;

class Object;
class Class;
class Traits;
class SlotInfo;
class VM;
class VMAppDomain;

namespace InstanceTraits
{
class Traits;
class Thunk;
class ThunkFunction;
class MethodInd;
class VTableInd;
}

namespace ClassTraits
{
class Traits;
class Function;
class ClassClass;

namespace fl
{
class Boolean;
class Number;
class int_;
class uint;
}
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned long Decrement() const { return (--RefCount) & 0x3fffffu; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class template, member pObject, GetPtr)
template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits();

    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, member Index)
class AbsoluteIndex
{
private:
    __int64 Index;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };

    Value() : Flags(0), Bonus() {}

    // the library declares the copy constructor, the tracer constructors, AddRef and Release
    // force-inlined
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }

    ~Value() { Release(); }

    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }

    // a copy of another value over this one
    void Assign(const Value& other);

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.VITraits; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.VCTraits; }
    Class& AsClass() { return *value.VS._1.VClass; }

    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

    bool IsUndefined() const { return GetKind() == kUndefined; }

    // a null object or string value
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* VITraits;
        ClassTraits::Traits* VCTraits;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(InstanceTraits::Traits& tr) { VS._1.VITraits = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.VCTraits = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }
public:
    bool GetWith() const { return (Flags & 0x100) != 0; }
private:

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }

    void ReleaseInternal();

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef();

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

//BEGIN 1420c6890
// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an
// object pointer with its low bit set holds no reference: only the bit is cleared)
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* held = value.VS._1.VNs;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        {
            Object* held = value.VS._1.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* held = value.VS._2.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    default:
        break;
    }
}
//END 1420c6890

//BEGIN 1420c6b30
// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak reference let go: the proxy's count drops and the value becomes undefined
// written after the Scaleform GFx 4.3 source
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}
//END 1420c6b30

namespace Abc
{
// src: PDB 1.10.155 (struct, member kind, GetType, the Type enumerators)
struct TraitInfo
{
    enum Type
    {
        tSlot = 0,
        tMethod = 1,
        tGetter = 2,
        tSetter = 3,
        tClass = 4,
        tFunction = 5,
        tConst = 6
    };

    unsigned char kind;
    unsigned char unknown001[0x2f];
};
}

// src: PDB 1.10.155 (class, the bit fields and members, the binding-type enumerators, IsClass, GetDataType)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray = 1
    };

    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x18];
    const Abc::TraitInfo* TI;
};

// src: PDB 1.10.155 (class template, member pObject)
template <class T>
class Ptr
{
private:
    T* pObject;
};

// src: PDB 1.10.155 (the array of the global heap with a statistics id; operator[], GetSize)
template <class T, int Id, class Sizing>
class ArrayLH
{
public:

    ArrayDataBase<T, AllocatorLH<T, Id>, Sizing> Storage;
};

// src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent and VArray, the nested Pair with Key, Prev and
// Value, GetSlotInfoNum, GetSlotInfo)
class Slots
{
public:
    struct Pair
    {
        Ptr<GFx::ASStringNode> Key;
        __int64 Prev;
        SlotInfo Value;
    };

private:
    unsigned __int64 FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd and pVM and pParent, GetFirstOwnSlotIndex, GetVM,
// GetSlotInfo, GetParent)
class Traits : public GASRefCountBase, public Slots
{
public:
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }
    bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
    bool IsTmpBit() const { return (Flags & 0x80) != 0; }
    void SetTmpBit(bool flag = true) const { Flags = (Flags & ~0x80) | (-static_cast<__int64>(flag) & 0x80); }
    const Traits* GetParent() const { return pParent.GetPtr(); }

private:
    AbsoluteIndex FirstOwnSlotInd;
    unsigned char unknown060[0x10];
    mutable __int64 Flags;
    unsigned char unknown078[8];
    VM* pVM;
    unsigned char unknown088[8];
    SPtr<const Traits> pParent;
    unsigned char unknown098[0x30];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (classes, base)
class Traits : public AS3::Traits
{
};

class CTraits : public Traits
{
};

class Thunk : public CTraits
{
};

class ThunkFunction : public CTraits
{
};

class MethodInd : public CTraits
{
};

class VTableInd : public CTraits
{
};
}

// the traits of an object
inline Traits& Object::GetTraits() { return *pTraits.GetPtr(); }

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits, MethodIndTraits and
// VTableTraits, the accessors)
class Function : public Traits
{
public:
    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Thunk> ThunkTraits;
    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
    SPtr<InstanceTraits::VTableInd> VTableTraits;
};

// src: PDB 1.10.155 (classes, base)
class ClassClass : public Traits
{
};

namespace fl
{
class Object : public Traits
{
};

class Namespace : public Traits
{
};

class String : public Traits
{
};

class Boolean : public Object
{
};

class Number : public Object
{
};

class int_ : public Object
{
};

class uint : public Object
{
};
}
}

// src: PDB 1.10.155 (class, members VMRef and AppDomain, GetAppDomain, GetVM)
class VMFile : public GASRefCountBase
{
public:
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x60];
};

// src: PDB 1.10.155 (class, base)
class VMAbcFile : public VMFile
{
public:
    unsigned char unknown098[0x50];
};

// src: PDB 1.10.155 (class, members pFile and OriginationTraits, GetFile, GetOriginationTraits)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Traits& GetOriginationTraits() const { return *OriginationTraits; }

    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    unsigned char unknown030[0x10];
    const Traits* OriginationTraits;
    unsigned char unknown048[0x40];
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, the conversion and
// the negation)
class CheckResult
{
public:
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}
    operator bool() const { return Result; }
    bool operator!() const { return !Result; }

private:
    bool Result;
};

struct TypeInfo;
class Tracer;

extern const TypeInfo DAT_142ebe2d0;   // the verify error's type info (src: PDB 1.10.155)

// src: PDB 1.10.155 (typedef ValueArrayDH of the array of values with a heap pointer)
typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

namespace TR
{
class State;
class Block;

// src: PDB 1.10.155 (enumeration)
enum MergeSet
{
    msOpStack = 0,
    msScopeStack = 1,
    msRegisterFile = 2
};

// src: PDB 1.10.155 (class, base ListNode, members IsInitialized, Type, State, From and CurOpStackSize, the
// type enumerators and the tests)
class Block : public NewOverrideBase<341>, public ListNode<Block>
{
    enum ETypeOffset
    {
        tDeadOffset = 0,
        tExcTryOffset = 1,
        tExcCatchOffset = 2,
        tExcFinallyOffset = 3,
        tLoopBodyOffset = 4,
        tLoopConditionOffset = 5,
        tSwitchCaseOffset = 6
    };

public:
    enum EType
    {
        tUnknown = 0,
        tDead = 1 << tDeadOffset,
        tExcTry = 1 << tExcTryOffset,
        tExcCatch = 1 << tExcCatchOffset,
        tExcFinally = 1 << tExcFinallyOffset,
        tLoopBody = 1 << tLoopBodyOffset,
        tLoopCondition = 1 << tLoopConditionOffset,
        tSwitchCase = 1 << tSwitchCaseOffset
    };

    bool IsInitializedBlock() const { return IsInitialized; }
    void SetInitialized(bool flag = true) { IsInitialized = flag; }
    bool IsCatchBlock() const { return (Type & tExcCatch) != 0; }
    bool IsDeadBlock() const { return (Type & tDead) != 0; }
    TR::State& GetState() const { return *State; }

    unsigned long IsInitialized : 1;
    unsigned long Type;
    TR::State* State;
    unsigned __int64 From;
    unsigned __int64 CurOpStackSize;
};

// src: PDB 1.10.155 (class, base, members up to RegistersAlive, GetValueArray)
class State : public NewOverrideBase<2>
{
public:
    ValueArrayDH& GetValueArray(MergeSet ms);
    const ValueArrayDH& GetValueArray(MergeSet ms) const;

    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ValueArrayDH Registers;
    ValueArrayDH OpStack;
    ValueArrayDH ScopeStack;
    FixedBitSetDH<341> RegistersAlive;
};
}

// src: PDB 1.10.155 (class, the ErrorID enumerators, the nested class Error with ID and Message and its
// constructor, ThrowVerifyError, ThrowErrorInternal, GetValueTraits and the traits members); the members
// between are gaps
class VM
{
public:
    enum ErrorID
    {
        eScopeDepthUnbalancedError = 1031,
        eCannotMergeTypesError = 1068
    };

    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);

    private:
        VM::ErrorID ID;
        ASString Message;
    };

    Traits& GetValueTraits(const Value& v) const;

    // the verify error record is a global type info
    void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

    const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass.GetPtr(); }
    ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.GetPtr(); }

    const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean.GetPtr(); }
    const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber.GetPtr(); }
    const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt.GetPtr(); }
    const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint.GetPtr(); }
    const ClassTraits::fl::String& GetClassTraitsString() const { return *TraitsString.GetPtr(); }

    InstanceTraits::Traits& GetITraitsBoolean() const;
    InstanceTraits::Traits& GetITraitsNumber() const;
    InstanceTraits::Traits& GetITraitsSInt() const;
    InstanceTraits::Traits& GetITraitsUInt() const;
    InstanceTraits::Traits& GetITraitsString() const;
    InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull.GetPtr(); }
    InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid.GetPtr(); }

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    unsigned char unknown000[0x30];
    MemoryHeap* const MHeap;
    unsigned char unknown038[0x1d0 - 0x38];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    unsigned char unknown218[0x50];
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
};

// src: PDB 1.10.155 (class, members CF and the getters, the type tests, MergeValues, MergeLists, MergeBlock,
// ThrowMergeTypeError and the join helpers)
class Tracer
{
public:
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }

    const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

    void InitializeBlock(TR::Block& to, const TR::Block& from);
    CheckResult MergeBlock(TR::Block& to, const TR::Block& from);

    bool IsAnyType(const Traits* tr) const;
    bool IsNumericType(const Traits* tr) const;

    bool IsStringType(const Traits* tr) const { return tr == &GetStringType(); }
    bool IsNullType(const Traits* tr) const { return tr == &GetNullType(); }
    bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
    bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
    bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }

private:
    InstanceTraits::Traits& GetObjectType() const { return GetVM().GetClassTraitsObject().GetInstanceTraits(); }
    InstanceTraits::Traits& GetClassType() const { return GetVM().GetClassTraitsClassClass().GetInstanceTraits(); }
    InstanceTraits::Traits& GetStringType() const { return GetVM().GetITraitsString(); }
    InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
    InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
    InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
    InstanceTraits::Traits& GetNullType() const { return GetVM().GetITraitsNull(); }
    InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }
    const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }

    TR::State& GetState(const TR::Block& b) { return b.GetState(); }
    const TR::State& GetState(const TR::Block& b) const { return b.GetState(); }

    CheckResult MergeValues(unsigned __int64 ind, TR::State& to, const TR::State& from, TR::MergeSet ms);
    CheckResult MergeLists(TR::State& to, const TR::State& from, bool check_size, TR::MergeSet ms);
    void ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const;

    void JoinSNodesNoAssignment(unsigned __int64 rnum, Value& to, const Value& from, TR::MergeSet ms);
    void JoinSNodesAssign(Value& to, const Value& from) const;
    void JoinSNodesUpdateType(Value& to, const Value& from, InstanceTraits::Traits& result_type) const;
    void JoinSNodesUpdateType(Value& to, const Value& from, ClassTraits::Traits& result_type) const;

    unsigned char unknown000[0x20];
    const CallFrame& CF;
    unsigned char unknown028[0x110];
};

//BEGIN 1420a70c0
// The instance traits of the Boolean class
// src: PDB 1.10.155 (function name)
// @f4-second-body 0x1420a70c0
// written after the Scaleform GFx 4.3 source
InstanceTraits::Traits& VM::GetITraitsBoolean() const
{
    return GetClassTraitsBoolean().GetInstanceTraits();
}
//END 1420a70c0

//BEGIN 1420a7120
// The instance traits of the Number class
// src: PDB 1.10.155 (function name)
// @f4-second-body 0x1420a7120
// written after the Scaleform GFx 4.3 source
InstanceTraits::Traits& VM::GetITraitsNumber() const
{
    return GetClassTraitsNumber().GetInstanceTraits();
}
//END 1420a7120

//BEGIN 1420a7140
// The instance traits of the SInt class
// src: PDB 1.10.155 (function name)
// @f4-second-body 0x1420a7140
// written after the Scaleform GFx 4.3 source
InstanceTraits::Traits& VM::GetITraitsSInt() const
{
    return GetClassTraitsSInt().GetInstanceTraits();
}
//END 1420a7140

//BEGIN 1420a7160
// The instance traits of the UInt class
// src: PDB 1.10.155 (function name)
// @f4-second-body 0x1420a7160
// written after the Scaleform GFx 4.3 source
InstanceTraits::Traits& VM::GetITraitsUInt() const
{
    return GetClassTraitsUInt().GetInstanceTraits();
}
//END 1420a7160

//BEGIN 1420a7150
// The instance traits of the String class
// src: PC_PDB_2019 0x1420a7150 (function name)
// @f4-second-body 0x1420a7150
// written after the Scaleform GFx 4.3 source
InstanceTraits::Traits& VM::GetITraitsString() const
{
    return GetClassTraitsString().GetInstanceTraits();
}
//END 1420a7150

//BEGIN 1420ae7f0
// The traits that describe a value: the instance traits of its primitive class, those of the object class
// for a null reference, the object's own traits, or the traits a traits value stands for
// src: PC_PDB_2019 0x1420ae7f0 (function name, parameter name)
// @f4-second-body 0x1420ae7f0
// written after the Scaleform GFx 4.3 source
Traits& VM::GetValueTraits(const Value& v) const
{
    switch (v.GetKind())
    {
    case Value::kBoolean:
        return GetITraitsBoolean();
    case Value::kInt:
        return GetITraitsSInt();
    case Value::kUInt:
        return GetITraitsUInt();
    case Value::kNumber:
        return GetITraitsNumber();
    case Value::kString:
        if (v.GetStringNode())
            return TraitsString->GetInstanceTraits();

        return TraitsObject->GetInstanceTraits();
    case Value::kNamespace:
        return TraitsNamespace->GetInstanceTraits();
    case Value::kObject:
    case Value::kClass:
    case Value::kFunction:
    case Value::kThunkFunction:
        if (v.IsNull())
            return TraitsObject->GetInstanceTraits();

        return v.GetObjectA()->GetTraits();
    case Value::kThunk:
    case Value::kThunkClosure:
        return TraitsFunction->GetThunkTraits();
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        return TraitsFunction->GetVTableTraits();
    case Value::kInstanceTraits:
        return v.GetInstanceTraits();
    case Value::kClassTraits:
        return v.GetClassTraits();
    default:
        break;
    }

    return GetITraitsVoid();
}
//END 1420ae7f0

//BEGIN 1420b4720
// The numeric types: int, uint and Number
// src: PC_PDB_2019 0x1420b4720 (function name, parameter name)
// @f4-second-body 0x1420b4720
// written after the Scaleform GFx 4.3 source
bool Tracer::IsNumericType(const Traits* tr) const
{
    return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr);
}
//END 1420b4720

//BEGIN 1420ae670
// The array of values a merge works on: the operand stack, the scope stack or the register file
// src: PDB 1.10.155 (function name, parameter name)
// @f4-second-body 0x1420ae670
// written after the Scaleform GFx 4.3 source
ValueArrayDH& TR::State::GetValueArray(MergeSet ms)
{
    ValueArrayDH* values = 0;

    switch (ms)
    {
    case msOpStack:
        values = &OpStack;
        break;
    case msScopeStack:
        values = &ScopeStack;
        break;
    case msRegisterFile:
        values = &Registers;
        break;
    }

    return *values;
}
//END 1420ae670

//BEGIN 1420ae650
// The same, for a state that is not changed
// src: PC_PDB_2019 0x1420ae650 (function name, parameter name)
// @f4-second-body 0x1420ae650
// written after the Scaleform GFx 4.3 source
const ValueArrayDH& TR::State::GetValueArray(MergeSet ms) const
{
    const ValueArrayDH* values = 0;

    switch (ms)
    {
    case msOpStack:
        values = &OpStack;
        break;
    case msScopeStack:
        values = &ScopeStack;
        break;
    case msRegisterFile:
        values = &Registers;
        break;
    }

    return *values;
}
//END 1420ae650

//BEGIN 1420ae730
// The traits a traced value stands for (or its parent's when the super traits are asked for); the class
// of classes counts as the plain object class
// src: PC_PDB_2019 0x1420ae730 (function name, parameter names)
// @f4-second-body 0x1420ae730
// written after the Scaleform GFx 4.3 source
const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const
{
    const Traits* traits = 0;

    if (super_tr)
        traits = &GetOriginationTraits();

    if (traits == 0)
    {
        switch (v.GetKind())
        {
        case Value::kUndefined:
            traits = &GetVoidType();
            break;
        case Value::kInstanceTraits:
            traits = &v.GetInstanceTraits();
            break;
        case Value::kClassTraits:
            traits = &v.GetClassTraits();
            break;
        default:
            traits = &GetVM().GetValueTraits(v);
        }

        if (traits && traits == &GetVM().GetClassTraitsClassClass())
            traits = &GetVM().GetClassTraitsObject();
    }

    if (super_tr && traits)
        traits = traits->GetParent();

    return traits;
}
//END 1420ae730

//BEGIN 1420b2e50
// The "any" types: the object type and the class-of-classes type
// src: PC_PDB_2019 0x1420b2e50 (function name, parameter name)
// @f4-second-body 0x1420b2e50
// written after the Scaleform GFx 4.3 source
bool Tracer::IsAnyType(const Traits* tr) const
{
    return tr == &GetObjectType() || tr == &GetClassType();
}
//END 1420b2e50

//BEGIN 1420b6010
// src: PC_PDB_2019 0x1420b6010 (function name, parameter names)
// @f4-second-body 0x1420b6010
// written after the Scaleform GFx 4.3 source
void Tracer::JoinSNodesAssign(Value& to, const Value& from) const
{
    to = from;
}
//END 1420b6010

//BEGIN 1420b6020
// src: PC_PDB_2019 0x1420b6020 (function name, parameter names)
// @f4-second-body 0x1420b6020
// written after the Scaleform GFx 4.3 source
void Tracer::JoinSNodesNoAssignment(unsigned __int64 rnum, Value& to, const Value& from, TR::MergeSet ms)
{
}
//END 1420b6020

//BEGIN 1420d8770
// A verify error: the two types cannot be merged
// src: PC_PDB_2019 0x1420d8770 (function name, parameter names)
// @f4-second-body 0x1420d8770
// written after the Scaleform GFx 4.3 source
void Tracer::ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const
{
    VM& machine = GetVM();
    machine.ThrowVerifyError(VM::Error(VM::eCannotMergeTypesError, machine));
}
//END 1420d8770

//BEGIN 1420b8bb0
// Merges the value at one position of the target state with the one of the source state: equal types stay,
// an undefined value takes the source, the "any" and the numeric types widen, null fits strings and
// objects, and the rest meets in the nearest common parent type
// src: PC_PDB_2019 0x1420b8bb0 (function name, parameter names)
// @f4-second-body 0x1420b8bb0
// written after the Scaleform GFx 4.3 source
CheckResult Tracer::MergeValues(unsigned __int64 ind, TR::State& to, const TR::State& from, TR::MergeSet ms)
{
    ValueArrayDH& targetValues = to.GetValueArray(ms);
    const ValueArrayDH& sourceValues = from.GetValueArray(ms);

    Value& toValue = targetValues[ind];
    const Value& fromValue = sourceValues[ind];

    const Traits* toTraits = GetValueTraits(toValue);
    const Traits* fromTraits = GetValueTraits(fromValue);

    bool merged = false;

    if (ms == TR::msScopeStack)
    {
        if (toValue.GetWith() != fromValue.GetWith())
            goto error;
    }

    if (ms == TR::msRegisterFile)
    {
        const unsigned i = static_cast<unsigned>(ind);
        if (!from.RegistersAlive.IsSet(i))
            goto success;

        if (!to.RegistersAlive.IsSet(i))
        {
            toValue = fromValue;
            goto success;
        }
    }

    if (toTraits == fromTraits)
    {
        JoinSNodesNoAssignment(ind, toValue, fromValue, ms);
        goto success;
    }

    if (toValue.IsUndefined())
    {
        toValue = fromValue;
        goto success;
    }

    if (IsAnyType(toTraits))
    {
        JoinSNodesNoAssignment(ind, toValue, fromValue, ms);
        goto success;
    }

    if (IsAnyType(fromTraits))
    {
        JoinSNodesUpdateType(toValue, fromValue, GetObjectType());
        goto success;
    }

    if (IsNumericType(toTraits) && IsNumericType(fromTraits))
    {
        JoinSNodesUpdateType(toValue, fromValue, GetNumberType());
        goto success;
    }

    if (toValue.IsNull() || IsNullType(toTraits))
    {
        if (fromValue.IsNull() || IsNullType(fromTraits))
        {
            JoinSNodesNoAssignment(ind, toValue, fromValue, ms);
            goto success;
        }
        else if (IsStringType(fromTraits) || !IsNumericType(fromTraits))
        {
            JoinSNodesAssign(toValue, fromValue);
            goto success;
        }
        else
            goto error;
    }

    if (fromValue.IsNull() || IsNullType(fromTraits))
    {
        if (IsStringType(toTraits) || !IsNumericType(toTraits))
        {
            JoinSNodesNoAssignment(ind, toValue, fromValue, ms);
            goto success;
        }
        else
            goto error;
    }

    {
        const Traits* walk = toTraits;
        while (walk)
        {
            walk->SetTmpBit();
            walk = walk->GetParent();
        }

        walk = fromTraits;
        while (walk)
        {
            if (walk->IsTmpBit())
                break;

            walk = walk->GetParent();
        }

        if (walk)
        {
            merged = true;

            Traits* common = const_cast<Traits*>(walk);
            if (walk->IsClassTraits())
                JoinSNodesUpdateType(toValue, fromValue, *static_cast<ClassTraits::Traits*>(common));
            else
                JoinSNodesUpdateType(toValue, fromValue, *static_cast<InstanceTraits::Traits*>(common));
        }

        walk = toTraits;
        while (walk)
        {
            walk->SetTmpBit(false);
            walk = walk->GetParent();
        }
    }

    if (merged)
        goto success;
    else
        goto error;

success:
    if (ms == TR::msRegisterFile)
    {
        const unsigned i = static_cast<unsigned>(ind);
        const bool alive = from.RegistersAlive.IsSet(i) || to.RegistersAlive.IsSet(i);
        to.RegistersAlive.Set(i, alive);
    }
    return true;

error:
    ThrowMergeTypeError(*toTraits, *fromTraits);
    return false;
}
//END 1420b8bb0

//BEGIN 1420b89e0
// Merges every value of one array of the source state into the target state; values the target lacks are
// appended, and a size mismatch fails when the sizes are asked to agree
// src: PC_PDB_2019 0x1420b89e0 (function name, parameter names)
// @f4-second-body 0x1420b89e0
// written after the Scaleform GFx 4.3 source
CheckResult Tracer::MergeLists(TR::State& to, const TR::State& from, bool check_size, TR::MergeSet ms)
{
    ValueArrayDH& targetValues = to.GetValueArray(ms);
    const ValueArrayDH& sourceValues = from.GetValueArray(ms);

    if (check_size && targetValues.GetSize() != sourceValues.GetSize())
        return false;

    for (unsigned __int64 i = 0; i < sourceValues.GetSize(); ++i)
    {
        if (i >= targetValues.GetSize())
            targetValues.PushBack(sourceValues[i]);
        else if (!MergeValues(i, to, from, ms))
            return false;
    }

    return true;
}
//END 1420b89e0


//BEGIN 1420b7f90
// Merges the state at the end of one block into the state its successor starts with: the operand and the
// scope stacks unless the target is a catch or a dead block, then the register file
// src: PC_PDB_2019 0x1420b7f90 (function name, parameter names)
// written after the Scaleform GFx 4.3 source
CheckResult Tracer::MergeBlock(TR::Block& to, const TR::Block& from)
{
    const TR::State& fromState = GetState(from);
    TR::State& toState = GetState(to);

    if (!to.IsCatchBlock() && !to.IsDeadBlock())
    {
        to.CurOpStackSize = Alg::Max(to.CurOpStackSize, from.CurOpStackSize);

        MergeLists(toState, fromState, true, TR::msOpStack).DoNotCheck();

        if (!MergeLists(toState, fromState, false, TR::msScopeStack))
        {
            VM& machine = GetVM();
            machine.ThrowVerifyError(VM::Error(VM::eScopeDepthUnbalancedError, machine));

            return false;
        }
    }

    return MergeLists(toState, fromState, true, TR::msRegisterFile);
}
//END 1420b7f90
}
}
}
}   // namespace f4m_1420b7f90
