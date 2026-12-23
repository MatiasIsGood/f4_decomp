// src/f4staging/f4blk_142060000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14206b480
namespace f4m_14206b480 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};

class RefCountVImpl {
public:
    void Release();
};

class RefCountNTSImpl {
public:
    void Release() const;
};

template<typename T>
struct Ptr {
    T* pObject;
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

template<int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template<typename T>
struct SPtr {
    T* pObject;

    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    void* VObj1;
    void* VObj2;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                VObj1 = 0;
                VObj2 = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }
};

struct Holder169 {
    char pad00[0x10];
    Ptr<RefCountNTSImpl> A;
    SPtr<RefCountBaseGC<328> > B;
    char pad20[0x18];
    Value Val;
    char pad58[8];
    Ptr<RefCountVImpl> C;

    ~Holder169();
};

Holder169::~Holder169() {
}

}
}
}
}   // namespace f4m_14206b480

// @f4 0x14206bfe0
namespace f4m_14206bfe0 {
// AS3::GASRefCountBase vftable
extern const void* const DAT_142eaf3c8[];
// AS3::RefCountBaseGC<328> vftable
extern const void* const DAT_142eaf388[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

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
    template <class C>
    class FixedSizeHash
    {
    public:
        UPInt operator()(const C& data) const
        {
            const UByte* p = (const UByte*)&data;
            UPInt size = sizeof(C);
            UPInt h = 5381;
            while (size > 0)
            {
                size--;
                h = (h * 65599) + p[size];
            }
            return h;
        }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;

        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
        };

        struct NodeAltHashF
        {
            template <class K>
            UPInt operator()(const K& data) const { return HashF()(data); }
        };

        template <class K>
        bool operator==(const K& key) const { return First == key; }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt) const { return HashValue; }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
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

        Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;
                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }

        template <class K>
        SPInt findIndexAlt(const K& key) const
        {
            if (!pTable)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        C* GetAlt(const K& key)
        {
            SPInt index = findIndexAlt(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        template <class K>
        void RemoveAlt(const K& key);

        TableType* pTable;
    };

    template <class C, class U, class HashF = FixedSizeHash<C>, int SID = 2>
    class HashGH
    {
    public:
        typedef HashNode<C, U, HashF> NodeType;
        typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, AllocatorGH<C, SID>,
                            HashsetCachedNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

        U* Get(const C& key)
        {
            NodeType* p = mHash.GetAlt(key);
            if (p)
                return &p->Second;
            return 0;
        }
        bool Get(const C& key, U* pvalue)
        {
            NodeType* p = mHash.GetAlt(key);
            if (p)
            {
                if (pvalue)
                    *pvalue = p->Second;
                return true;
            }
            return false;
        }
        void Remove(const C& key) { mHash.RemoveAlt(key); }

        ContainerType mHash;
    };

    namespace GFx
    {
        namespace AS3
        {
            class GASRefCountBase;

            class WeakProxy
            {
            public:
                void NotifyObjectDied() { pObject = 0; }
                void Release()
                {
                    if (--RefCount == 0)
                        DAT_146577eb0->Free(this);
                }

                int RefCount;
                GASRefCountBase* pObject;
            };

            class ASRefCountCollector
            {
            public:
                char unk00[0x88];
                HashGH<GASRefCountBase*, WeakProxy*> WeakProxyHash;
            };

            // stand-ins without virtuals: the game's GC vftables have no symbol-map names,
            // so the dtors store them by hand.
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Flag_HasWeakRef = 0x4000000
                };

                ~RefCountBaseGC() { vfptr = DAT_142eaf388; }

                bool HasWeakRef() const { return (RefCount & Flag_HasWeakRef) != 0; }

                const void* const* vfptr;
                UPInt pRCCRaw;
                void* pNext;
                void* pPrev;
                unsigned RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                ~GASRefCountBase();

                ASRefCountCollector* GetCollector() const { return (ASRefCountCollector*)(pRCCRaw & ~(UPInt)3); }
            };

            // src: PC_PDB_2019 0x14206bfe0
            GASRefCountBase::~GASRefCountBase()
            {
                vfptr = DAT_142eaf3c8;
                if (HasWeakRef())
                {
                    ASRefCountCollector* prcc = GetCollector();
                    WeakProxy* pwp = 0;
                    if (prcc->WeakProxyHash.Get(this, &pwp) && pwp)
                    {
                        pwp->NotifyObjectDied();
                        pwp->Release();
                        prcc->WeakProxyHash.Remove(this);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14206bfe0
