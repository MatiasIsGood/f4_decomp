// src/f4staging/f4blk_1420a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420a61f0
namespace f4m_1420a61f0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;
        bool AddRef_NotZero() const
        {
            int rc = RefCount;
            if (rc == 0)
                return false;
            RefCount = rc + 1;
            return true;
        }

        mutable volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C& robj) : pObject(&robj) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    };

    class WeakPtrProxy
    {
    public:
        static void operator delete(void* p) { DAT_146577eb0->Free(p); }

        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                delete this;
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    template <class C>
    class WeakPtr
    {
    public:
        operator Ptr<C>() const
        {
            Ptr<C> ptr;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    ptr.pObject = static_cast<C*>(pProxy->GetObject());
                    int rc = ptr->RefCount;
                    if (rc == 0)
                        ptr.pObject = 0;
                    else
                        ptr->RefCount = rc + 1;
                }
                else
                    pProxy = 0;
            }
            return ptr;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        class InteractiveObject : public RefCountWeakSupportImpl
        {
        };

        struct FocusGroupDescr
        {
            void* unk00[5];
            WeakPtr<InteractiveObject> LastFocused;
            void* unk30[6];
        };

        class MovieImpl
        {
        public:
            Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx);

            char pad00[0x2950];
            FocusGroupDescr FocusGroups[16];
            unsigned FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
        };

        // src: PC_PDB_2019 0x1420a61f0
        Ptr<InteractiveObject> MovieImpl::GetFocusedCharacter(unsigned controllerIdx)
        {
            return FocusGroups[FocusGroupIndexes[controllerIdx]].LastFocused;
        }
    }
}
}   // namespace f4m_1420a61f0

// @f4 0x1420a6290
namespace f4m_1420a6290 {
// src: PC_PDB_2019 0x1420a6290

void __declspec(nothrow) FUN_14210ebf0(void* p);
void __declspec(nothrow) FUN_14210ec90(void* p);

namespace Scaleform {
namespace Render {
class Font;
namespace Text {

class FontHandle {
public:
    void __declspec(nothrow) AddRef() const { FUN_14210ebf0((void*)this); }
    void __declspec(nothrow) Release() const { FUN_14210ec90((void*)this); }
    char pad[56];
};

template<class T>
class Ptr {
public:
    T* p;
    Ptr() : p(0) {}
    Ptr(T* q) : p(q) { if (p) p->AddRef(); }
    Ptr(const Ptr& o) { if (o.p) o.p->AddRef(); p = o.p; }
    __declspec(nothrow) ~Ptr() { if (p) p->Release(); }
    Ptr& operator=(const Ptr& o) {
        T* old = p;
        p = o.p;
        if (p) p->AddRef();
        if (old) old->Release();
        return *this;
    }
    operator T*() const { return p; }
};

class StringDH { char pad[16]; };
class HTMLImageTagDesc {};

class TextFormat {
public:
    void* pAllocator;
    unsigned int RefCount;
    StringDH FontList;
    StringDH Url;
    Ptr<HTMLImageTagDesc> pImageDesc;
    Ptr<FontHandle> pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;

    FontHandle* GetFontHandle() const;
};

FontHandle* TextFormat::GetFontHandle() const
{
    unsigned char bit = (unsigned char)(PresentMask >> 11);
    return (bit & 1) ? pFontHandle : 0;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1420a6290

// @f4 0x1420a68f0
namespace f4m_1420a68f0 {
// src: PC_PDB_2019 0x1420a68f0
// Scaleform::GFx::AS3::InstanceTraits::Function& Scaleform::GFx::AS3::VMAbcFile::GetFunctionInstanceTraits(
//     Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript& gos, unsigned long method_ind)
// (Scaleform/GFx/AS3/AS3_All.cpp): returns the cached function traits for a method, creating and caching them
// on first use.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;

// src: Scaleform SDK (Pickable: a pointer handed over without AddRef)
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}

    T* GetPtr() const { return pV; }

    T* pV;
};

// src: Scaleform SDK (MemoryHeap)
class MemoryHeap {
public:
    struct AllocInfo;

    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

template <class T, int SID>
struct AllocatorLH {
};

// src: Scaleform SDK (FixedSizeHash: sdbm hash of the key bytes)
template <class C>
class FixedSizeHash {
public:
    static inline UPInt SDF_HashFunction(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDF_HashFunction(p, size);
    }
};

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF {
        UPInt operator()(const NodeRef& data) const { return HashF()(*data.pFirst); }
    };

    struct NodeAltHashF {
    };

    C First;
    U Second;
};

// src: Scaleform SDK (HashsetCachedNodeEntry)
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    UPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

    template <class K>
    const C* GetAlt(const K& key) const
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    template <class K>
    SPInt findIndexAlt(const K& key) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    TableType* pTable;
};

// src: Scaleform SDK (HashSet)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key) { BaseType::Add(this, key); }
};

// src: Scaleform SDK (HashLH)
template <class C, class U, class HashF, int SID, class HashNode, class HashEntry>
class HashLH {
public:
    void Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }

    const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        if (p)
            return &p->Second;
        return 0;
    }

    HashSet<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, AllocatorLH<C, SID>, HashEntry> mHash;
};

namespace GFx {
namespace AS3 {

// src: Scaleform SDK (RefCountBaseGC: GC reference count in the low 22 bits)
template <int Stat>
class RefCountBaseGC {
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCCRaw;              // 00
    void* pNext;                // 08
    void* pPrev;                // 10
    void* pTraits;              // 18
    mutable unsigned RefCount;  // 20
};

// src: Scaleform SDK (AS3 SPtr: bit 0 of the pointer marks a tagged, unowned value)
template <class T>
class SPtr {
public:
    SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
    ~SPtr()
    {
        if (pObject && ((UPInt)pObject & 1) == 0)
            pObject->Release();
    }

    T& operator*() const { return *pObject; }

    T* pObject;
};

struct ClassInfo;
class VMAbcFile;

namespace Instances { namespace fl {
class GlobalObjectScript;
} }

namespace InstanceTraits {
class Function : public RefCountBaseGC<328> {
public:
    Function(VMAbcFile& file, const ClassInfo& ci, unsigned long method_ind, Instances::fl::GlobalObjectScript& gos);

    char unk24[0xf0 - 0x24];
    unsigned long MethodInfoInd;                    // f0
    VMAbcFile* File;                                // f8
    Instances::fl::GlobalObjectScript* GOS;         // 100
};
}

// The ClassInfo of the AS3 Function class.
extern const ClassInfo DAT_142ebde80;

class VM {
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    bool IsException() const { return HandleException; }
    InstanceTraits::Function& GetNoFunctionTraits() const { return *NoFunctionTraits; }

    char unk00[0x30];
    MemoryHeap* MHeap;                               // 30
    char unk38[0xa8 - 0x38];
    bool HandleException;                            // a8
    char unka9[0x278 - 0xa9];
    InstanceTraits::Function* NoFunctionTraits;      // 278
};

class VMAbcFile {
public:
    typedef HashNode<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long> > FunctionNode;

    VM& GetVM() const { return VMRef; }
    InstanceTraits::Function& GetFunctionInstanceTraits(Instances::fl::GlobalObjectScript& gos, unsigned long method_ind);

    char unk00[0x28];
    VM& VMRef;   // 28
    char unk30[0xc8 - 0x30];
    HashLH<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long>, 340, FunctionNode,
           HashsetCachedNodeEntry<FunctionNode, FunctionNode::NodeHashF> > FunctionTraitsCache;   // c8
};

InstanceTraits::Function& VMAbcFile::GetFunctionInstanceTraits(Instances::fl::GlobalObjectScript& gos, unsigned long method_ind)
{
    const SPtr<InstanceTraits::Function>* ptr = FunctionTraitsCache.Get(method_ind);
    if (ptr)
        return **ptr;

    VM& vm = GetVM();
    void* mem = vm.GetMemoryHeap()->Alloc(sizeof(InstanceTraits::Function));
    InstanceTraits::Function* itr = mem ? new (mem) InstanceTraits::Function(*this, DAT_142ebde80, method_ind, gos) : 0;
    if (vm.IsException())
        return vm.GetNoFunctionTraits();

    FunctionTraitsCache.Add(method_ind, Pickable<InstanceTraits::Function>(itr));
    return *itr;
}

}
}
}
}   // namespace f4m_1420a68f0
