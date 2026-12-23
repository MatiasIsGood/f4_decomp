// src/f4staging/f4blk_142120000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1421283d0
namespace f4m_1421283d0 {
// src: PC_PDB_2019 0x1421283d0
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

namespace Scaleform {

class Mutex
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
    char cs[0x28];
};

class String
{
public:
    void operator=(const char* pstr);
    void* pData;
};

class Event
{
public:
    void SetEvent();
};

namespace GFx {

class ResourceKey { public: void* pKeyInterface; void* hKeyData; };

struct ResourceSet_1421283d0
{
    void FUN_1421267c0(const ResourceKey& key); // HashSetBase<ResourceNode,...>::RemoveAlt<ResourceKey>
};

class ResourceWeakLib
{
public:
    char pad[0x18];
    Mutex ResourceLock;            // 0x18
    ResourceSet_1421283d0 ResourceSet; // 0x40
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState { Resolve_InProgress, Resolve_Success, Resolve_Fail };
        void CancelResolve(const char* perrorMessage);
        char pad[0x10];
        ResourceWeakLib* pLib; // 0x10
        ResolveState State;    // 0x18
        char pad1c[0xc];
        ResourceKey Key;       // 0x28
        String ErrorMessage;   // 0x38
        Event ResolveComplete; // 0x40
    };
};

void ResourceLib::ResourceSlot::CancelResolve(const char* perrorMessage)
{
    Mutex::Locker lock(&pLib->ResourceLock);
    State = Resolve_Fail;
    ErrorMessage = perrorMessage;
    pLib->ResourceSet.FUN_1421267c0(Key);
    ResolveComplete.SetEvent();
}

} }
}   // namespace f4m_1421283d0

// @f4 0x1421288e0
namespace f4m_1421288e0 {
// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* DAT_142c17538)(CRITICAL_SECTION*);
extern "C" void(__stdcall* DAT_142c17530)(CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the layout is reached here
    class RefCountImplCore
    {
    public:
        virtual void vf00();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { DAT_142c17538(&cs); }
        void Unlock() { DAT_142c17530(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index) const { return *(((Entry*)(pTable + 1)) + index); }

        template <class K>
        C* Get(const K& key)
        {
            SPInt index = findIndex(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

    private:
        template <class K>
        __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const;

    public:
        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
    {
    };

    namespace GFx
    {
        // stand-in: only the hash code (slot 4) is reached here
        class ResourceKeyInterface
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual UPInt GetHashCode(void* hdata) const;
        };

        class ResourceKey
        {
        public:
            UPInt GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

            ResourceKeyInterface* pKeyInterface;
            void* hKeyData;
        };

        class Resource
        {
        public:
            virtual ~Resource();

            bool AddRef_NotZero()
            {
                while (1)
                {
                    long refCount = RefCount;
                    if (refCount == 0)
                        return 0;
                    if (_InterlockedCompareExchange(&RefCount, refCount + 1, refCount) == refCount)
                        break;
                }
                return 1;
            }

            volatile long RefCount;
        };

        class ResourceLib;

        class ResourceWeakLib : public RefCountImplCore
        {
        public:
            struct ResourceNode
            {
                enum NodeType
                {
                    Node_Resource,
                    Node_Loading
                };

                struct HashOp
                {
                    UPInt operator()(const ResourceNode& node) const;
                    UPInt operator()(const ResourceKey& k) const { return k.GetHashCode(); }
                };

                NodeType Type;
                Resource* pResource;
            };

            Resource* GetResource(const ResourceKey& k);

            ResourceLib* pStrongLib;
            Lock ResourceLock;
            HashSet<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };

        // src: PC_PDB_2019 0x1421288e0
        Resource* ResourceWeakLib::GetResource(const ResourceKey& k)
        {
            Lock::Locker lock(&ResourceLock);

            ResourceNode* pnode = Resources.Get(k);
            if (pnode && pnode->Type == ResourceNode::Node_Resource)
            {
                if (pnode->pResource->AddRef_NotZero())
                    return pnode->pResource;
            }
            return 0;
        }
    }
}
}   // namespace f4m_1421288e0

// @f4 0x1421289a0
namespace f4m_1421289a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Resource.cpp, ResourceWeakLib::GetResourceArray
// src: PC_PDB_2019 0x1421289a0

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef int SInt32;

class Lock {
public:
    char cs[40];
    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
};

template<class T>
class AtomicInt {
public:
    T Value;
    operator T() const { return Value; }
    T ExchangeAdd_Acquire(T incr) { return (T)_InterlockedExchangeAdd((long*)&Value, incr); }
    T ExchangeAdd_NoSync(T incr)  { return (T)_InterlockedExchangeAdd((long*)&Value, incr); }
    bool CompareAndSet_NoSync(T c, T val) { return _InterlockedCompareExchange((long*)&Value, val, c) == c; }
};

namespace GFx {

class ResourceLibBase {
public:
    virtual ~ResourceLibBase() {}
    virtual void RemoveResourceOnRelease(class Resource* pres) = 0;
    int RefCount;
};

class Resource {
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase*   pLib;
public:
    void AddRef() { RefCount.ExchangeAdd_NoSync(1); }
    void Release()
    {
        if ((RefCount.ExchangeAdd_Acquire(-1) - 1) == 0)
        {
            if (pLib)
            {
                pLib->RemoveResourceOnRelease(this);
                pLib = 0;
            }
            delete this;
        }
    }
    bool AddRef_NotZero()
    {
        while (1)
        {
            SInt32 refCount = RefCount;
            if (refCount == 0)
                return 0;
            if (RefCount.CompareAndSet_NoSync(refCount, refCount+1))
                break;
        }
        return 1;
    }
    Resource() { RefCount.Value = 1; pLib = 0; }
    virtual ~Resource() {}
};

}

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    void* operator new(size_t, void* p) { return p; }
    void operator delete(void*, void*) {}
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
};

template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy {};

template<class T, class Allocator, class Policy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

template<class T, class Allocator, class Policy>
class ArrayData : public ArrayDataBase<T, Allocator, Policy>
{
    typedef ArrayDataBase<T, Allocator, Policy> BaseType;
public:
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        T* p = this->Data + this->Size - 1;
        if (p)
            new(p) T(val);
    }
};

template<class T, int SID = 2, class Policy = ArrayDefaultPolicy>
class Array
{
public:
    ArrayData<T, AllocatorGH<T, SID>, Policy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
};

template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt       NextInChain;
    UPInt       HashValue;
    C           Value;
    bool IsEmpty() const { return NextInChain == -2; }
};

template<class C, class HashF, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, Entry> SelfType;
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    Entry& E(UPInt index)
    {
        return *(((Entry*)(pTable + 1)) + index);
    }

    const Entry& E(UPInt index) const
    {
        return *(((const Entry*)(pTable + 1)) + index);
    }

    struct ConstIterator
    {
        const C* operator -> () const { return &pHash->E(Index).Value; }
        void operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator != (const ConstIterator& it) const { return ! (*this == it); }
        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }
        ConstIterator() : pHash(0), Index(0) { }
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) { }
        SelfType* pHash0() const { return const_cast<SelfType*>(pHash); }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };

    struct Iterator : public ConstIterator
    {
        C& operator * () const
        {
            return const_cast<SelfType*>(ConstIterator::pHash)->E(ConstIterator::Index).Value;
        }
        C* operator -> () const { return &(operator*()); }
        Iterator() : ConstIterator(0, 0) { }
        Iterator(SelfType* h, SPInt i) : ConstIterator(h, i) { }
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator End() { return Iterator(0, 0); }
};

namespace GFx {

class ResourceSlot;

class ResourceWeakLib : public ResourceLibBase
{
public:
    struct ResourceNode
    {
        enum NodeType { Node_Resource, Node_Resolver };
        NodeType Type;
        union {
            ResourceSlot* pResolver;
            Resource*     pResource;
        };
        bool IsResource() const { return Type == Node_Resource; }
        struct HashOp {};
    };

    void*  pStrongLib;
    Lock   ResourceLock;
    HashSetBase<ResourceNode, ResourceNode::HashOp, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
    void*  pImageHeap;

    void GetResourceArray(Array<Ptr<Resource> >* presources);
    virtual void RemoveResourceOnRelease(Resource* pres);
};

void ResourceWeakLib::GetResourceArray(Array<Ptr<Resource> >* presources)
{
    Lock::Locker lock(&ResourceLock);

    HashSetBase<ResourceNode, ResourceNode::HashOp, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> >::Iterator ires = Resources.Begin();
    while(ires != Resources.End())
    {
        ResourceNode* pnode = &*ires;

        if (pnode->IsResource() &&
            pnode->pResource->AddRef_NotZero())
        {
            Ptr<Resource> presource = *pnode->pResource;
            presources->PushBack(presource);
        }
        ++ires;
    }
}

}}
}   // namespace f4m_1421289a0

// @f4 0x142128e70
namespace f4m_142128e70 {
// src: PC_PDB_2019 0x142128e70 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T, int Id> struct AllocatorGH;

    // src: PDB 1.10.155 (members)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, Get, Remove, findIndex, findIndexCore, RemoveAlt)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        Element& E(unsigned __int64 index) { return reinterpret_cast<Element*>(pTable + 1)[index]; }

        template <class Key>
        T* Get(const Key& key)
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        template <class Key>
        void Remove(const Key& key) { RemoveAlt(key); }

        template <class Key>
        void RemoveAlt(const Key& key);

        TableType* pTable;

    private:
        template <class Key>
        __int64 findIndex(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = Hasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 hashValue) const;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, Element>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, destructor, KeyInterface slots)
        class ResourceKey
        {
        public:
            class KeyInterface
            {
            public:
                virtual ~KeyInterface();
                virtual void AddRef(void* hdata) = 0;
                virtual void Release(void* hdata) = 0;
                virtual int GetKeyType(void* hdata) const = 0;
                virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
            };

            ~ResourceKey()
            {
                if (pKeyInterface)
                {
                    pKeyInterface->Release(hKeyData);
                }
            }

            // src: PDB 1.10.155 (HashOp)
            class HashOp
            {
            public:
                unsigned __int64 operator()(const ResourceKey& key)
                {
                    return key.pKeyInterface ? key.pKeyInterface->GetHashCode(key.hKeyData) : 0;
                }
            };

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (virtual slots)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual ResourceKey GetKey();
        };

        // src: PDB 1.10.155 (members, virtual slots, ResourceNode and its HashOp)
        class ResourceWeakLib
        {
        public:
            struct ResourceNode
            {
                enum NodeType
                {
                    Node_Resource = 0,
                    Node_Resolver = 1
                };

                struct HashOp
                {
                    unsigned __int64 operator()(const ResourceKey& key) const { return ResourceKey::HashOp()(key); }
                };

                NodeType Type;
                union
                {
                    Resource* pResource;
                    uint8_t unknown008[0x8];
                };
            };

            virtual ~ResourceWeakLib();
            virtual void RemoveResourceOnRelease(Resource* pres);

            uint8_t unknown008[0x10];
            Lock ResourceLock;
            HashSet<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>,
                    HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };
    }

    namespace GFx
    {
        void ResourceWeakLib::RemoveResourceOnRelease(Resource* pres)
        {
            Lock::Locker guard(&ResourceLock);

            // the entry may already be gone or point at a replacement by now
            ResourceNode* node = Resources.Get(pres->GetKey());
            if (node && node->Type == ResourceNode::Node_Resource && node->pResource == pres)
            {
                Resources.Remove(pres->GetKey());
            }
        }
    }
}
}   // namespace f4m_142128e70
