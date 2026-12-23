// src/f4staging/f4blk_142120000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1421271d0
namespace f4m_1421271d0 {
// src: PDB name (Scaleform::GFx::ResourceLib::ResourceSlot::ResourceSlot), Scaleform SDK: a slot for a resource that is
// being resolved, keyed by the resource key and tied to the weak library that resolves it.

namespace Scaleform
{
    class RefCountVImpl;
}

// RefCountVImpl::AddRef / Release (not inlined in the game).
void FUN_14210ebf0(Scaleform::RefCountVImpl* object);
void FUN_14210ec90(Scaleform::RefCountVImpl* object);

extern const void* const DAT_142eb9dc0[];   // ResourceLib::ResourceSlot vtable

namespace Scaleform
{
    // src: Scaleform SDK
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK
    class __declspec(novtable) RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: Scaleform SDK
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef() { FUN_14210ebf0(this); }
        void Release() { FUN_14210ec90(this); }
    };

    // src: Scaleform SDK (RefCountBase<C, StatType>: the counted base of a class C, reduced)
    template <class C, int StatType>
    class __declspec(novtable) RefCountBase : public RefCountImpl
    {
    public:
        RefCountBase() {}
    };

    // src: Scaleform SDK (smart pointer, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    // src: Scaleform SDK
    class String
    {
    public:
        String();

        void* pData;
    };

    // src: Scaleform SDK (Event, reduced: only its constructor is used here)
    class Event
    {
    public:
        Event(bool setInitially = 0, bool multiWait = 0);

        void* pImpl[4];
    };

    namespace GFx
    {
        class Resource;

        // src: Scaleform SDK
        class ResourceKey
        {
        public:
            typedef void* KeyHandle;

            class KeyInterface
            {
            public:
                virtual ~KeyInterface() {}
                virtual void AddRef(KeyHandle hdata) = 0;
                virtual void Release(KeyHandle hdata) = 0;
            };

            ResourceKey() : pKeyInterface(0), hKeyData(0) {}

            ResourceKey& operator=(const ResourceKey& src)
            {
                if (src.pKeyInterface)
                    src.pKeyInterface->AddRef(src.hKeyData);
                if (pKeyInterface)
                    pKeyInterface->Release(hKeyData);
                pKeyInterface = src.pKeyInterface;
                hKeyData = src.hKeyData;
                return *this;
            }

            KeyInterface* pKeyInterface;   // 00
            KeyHandle hKeyData;            // 08
        };

        // src: Scaleform SDK
        class ResourceWeakLib : public RefCountVImpl
        {
        };

        // src: Scaleform SDK
        class ResourceLib
        {
        public:
            class __declspec(novtable) ResourceSlot : public RefCountBase<ResourceSlot, 2>
            {
            public:
                enum ResolveState
                {
                    Resolve_InProgress,
                    Resolve_Success,
                    Resolve_Fail
                };

                ResourceSlot(ResourceWeakLib* plib, const ResourceKey& key);
                virtual ~ResourceSlot();

                Ptr<ResourceWeakLib> pLib;   // 10
                ResolveState State;          // 18
                Resource* pResource;         // 20
                ResourceKey Key;             // 28
                String ErrorMessage;         // 38
                Event ResolveComplete;       // 40
            };
        };

    }

    // The slot's own vtable is installed by its counted base.
    template <>
    inline RefCountBase<GFx::ResourceLib::ResourceSlot, 2>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142eb9dc0;
    }

    namespace GFx
    {
        ResourceLib::ResourceSlot::ResourceSlot(ResourceWeakLib* plib, const ResourceKey& key)
        {
            pLib = plib;
            State = Resolve_InProgress;
            pResource = 0;
            Key = key;
        }
    }
}
}   // namespace f4m_1421271d0

// @f4 0x1421277b0
namespace f4m_1421277b0 {
// Scaleform::GFx::ResourceWeakLib vftable (no symbol-map name)
extern const void* const DAT_142eb9dd0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the free slot (0x60) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        ~RefCountImplCore() { FUN_14210ead0(); }

        // RefCountImplCore's destructor has no symbol-map name
        void FUN_14210ead0();

        const void* const* vfptr;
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

        ~Lock();
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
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

    namespace GFx
    {
        class ResourceLib;

        // stand-in: only the owner pointer is reached here
        class Resource
        {
        public:
            void SetOwnerResourceLib(ResourceLib* plib) { pLib = plib; }

            const void* const* vfptr;
            volatile int RefCount;
            ResourceLib* pLib;
        };

        // stand-in: only the virtual release (slot 8) is reached here
        class ResourceBinding
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void Release();
        };

        // stand-in: a cached-entry hash of resource keys to resources
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Clear() { NextInChain = -2; }

                SPInt NextInChain;
                UPInt HashValue;
                void* Key;
                Resource* pResource;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
                Entry Entries[1];
            };

            class ConstIterator
            {
            public:
                ConstIterator() : pHash(0), Index(0) {}
                ConstIterator(const ResourceHash* phash, SPInt index) : pHash(phash), Index(index) {}

                bool IsEnd() const { return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask; }
                const Entry& operator*() const { return pHash->E(Index); }
                void operator++()
                {
                    if (Index <= (SPInt)pHash->pTable->SizeMask)
                    {
                        Index++;
                        while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                            Index++;
                    }
                }

                const ResourceHash* pHash;
                SPInt Index;
            };

            ~ResourceHash() { Clear(); }

            Entry& E(UPInt index) const { return pTable->Entries[index]; }

            ConstIterator Begin() const
            {
                if (pTable == 0)
                    return ConstIterator(0, 0);
                UPInt i = 0;
                while (i <= pTable->SizeMask && E(i).IsEmpty())
                    ++i;
                return ConstIterator(this, i);
            }

            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Clear();
                    }
                    if (pTable)
                        DAT_146577eb0->Free(pTable);
                    pTable = 0;
                }
            }

            TableType* pTable;
        };

        class ResourceWeakLib : public RefCountImplCore
        {
        public:
            ~ResourceWeakLib();

            void* pStrongLib;
            Lock ResourceLock;
            ResourceHash Resources;
            Ptr<ResourceBinding> pBinding;
        };

        // src: PC_PDB_2019 0x1421277b0
        ResourceWeakLib::~ResourceWeakLib()
        {
            vfptr = DAT_142eb9dd0;
            Lock::Locker lock(&ResourceLock);
            ResourceHash::ConstIterator it;
            it = Resources.Begin();
            for (; !it.IsEnd(); ++it)
                (*it).pResource->SetOwnerResourceLib(0);
        }
    }
}
}   // namespace f4m_1421277b0

// @f4 0x142127d50
namespace f4m_142127d50 {
// src: PC_PDB_2019 0x142127d50

namespace Scaleform {
namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* data) = 0;
        virtual void Release(void* data) = 0;
        virtual int GetKeyType(void* data) const = 0;
        virtual unsigned __int64 GetHashCode(void* data) const = 0;
        virtual bool KeyEquals(void* data, const ResourceKey& other) = 0;
    };

    class HashOp {
    public:
        unsigned __int64 operator()(const ResourceKey& key) const
        {
            return key.iface ? key.iface->GetHashCode(key.data) : 0;
        }
    };

    ResourceKey() : iface(0), data(0) {}
    ResourceKey(const ResourceKey& other)
    {
        if (other.iface) other.iface->AddRef(other.data);
        iface = other.iface;
        data = other.data;
    }
    ~ResourceKey()
    {
        if (iface) iface->Release(data);
    }

    KeyInterface* iface;
    void* data;
};

class Resource {
public:
    virtual ~Resource();
    virtual ResourceKey GetKey();
};

class ResourceSlot {
public:
    const ResourceKey& GetKey() const { return key; }

    unsigned char pad[0x28];
    ResourceKey key;
};

namespace ResourceWeakLib {

struct ResourceNode {
    enum NodeType { kResource, kResolver };
    NodeType type;
    union {
        ResourceSlot* resolver;
        Resource* resource;
    };

    struct HashOp {
        unsigned __int64 operator()(const ResourceNode& node) const;
    };
};

} // namespace ResourceWeakLib
} // namespace GFx
} // namespace Scaleform

unsigned __int64 Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp::operator()(
    const Scaleform::GFx::ResourceWeakLib::ResourceNode& node) const
{
    Scaleform::GFx::ResourceKey key =
        (node.type == Scaleform::GFx::ResourceWeakLib::ResourceNode::kResource)
            ? node.resource->GetKey()
            : node.resolver->GetKey();
    return Scaleform::GFx::ResourceKey::HashOp()(key);
}
}   // namespace f4m_142127d50
