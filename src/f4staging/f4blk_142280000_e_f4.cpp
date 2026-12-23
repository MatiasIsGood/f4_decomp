// src/f4staging/f4blk_142280000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x14228e9c0
namespace f4m_14228e9c0 {
extern uintptr_t FUN_142124630(const void* pdata, uintptr_t size, uintptr_t seed);

struct StrDesc_14228e9c0 {
    uintptr_t size;
    uint32_t refCount;
    char data[1];
};

struct String_14228e9c0 {
    uintptr_t heapTypeBits;
    __forceinline const StrDesc_14228e9c0* GetData() const {
        return (const StrDesc_14228e9c0*)(heapTypeBits & ~(uintptr_t)3);
    }
    __forceinline uintptr_t GetSize() const {
        return GetData()->size & 0x7FFFFFFFFFFFFFFFull;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->data;
    }
    __forceinline bool operator==(const String_14228e9c0& o) const {
        return strcmp(ToCStr(), o.ToCStr()) == 0;
    }
};

struct HashNode_14228e9c0 {
    String_14228e9c0 First;
    void* Second;
};

struct Entry_14228e9c0;
extern void FUN_142291e90(Entry_14228e9c0* self);
extern void FUN_14228f1b0(Entry_14228e9c0* dst, const Entry_14228e9c0& src);

struct Entry_14228e9c0 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    HashNode_14228e9c0 Value;

    __forceinline Entry_14228e9c0(const Entry_14228e9c0& e) { FUN_14228f1b0(this, e); }
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline uintptr_t GetCachedHash(uintptr_t) const { return CachedHash; }
    __forceinline void Clear() { FUN_142291e90(this); }
};

struct TableType_14228e9c0 { uintptr_t EntryCount; uintptr_t SizeMask; };

struct HashSetBase_14228e9c0 {
    TableType_14228e9c0* pTable;
    __forceinline Entry_14228e9c0& E(uintptr_t i) { return *(((Entry_14228e9c0*)(pTable + 1)) + i); }
    void RemoveAlt(const String_14228e9c0& key);
};

// src: PC_PDB_2019 0x14228e9c0
void HashSetBase_14228e9c0::RemoveAlt(const String_14228e9c0& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = FUN_142124630(key.ToCStr(), key.GetSize(), 5381);
    intptr_t index = (intptr_t)(hashValue & pTable->SizeMask);
    Entry_14228e9c0* e = &E((uintptr_t)index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (uintptr_t)index) {
        return;
    }
    intptr_t naturalIndex = index;
    intptr_t prevIndex = -1;
    while (e->GetCachedHash(pTable->SizeMask) != (uintptr_t)naturalIndex || !(e->Value.First == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1) return;
        e = &E((uintptr_t)index);
    }
    if (naturalIndex == index) {
        intptr_t nextIndex = e->NextInChain;
        if (nextIndex != -1) {
            Entry_14228e9c0* nextEntry = &E((uintptr_t)nextIndex);
            e->Clear();
            new (e) Entry_14228e9c0(*nextEntry);
            e = nextEntry;
        }
    } else {
        E((uintptr_t)prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_14228e9c0

// @f4 0x14228ebe0
namespace f4m_14228ebe0 {
struct RefObj_14228ebe0 {
    uint64_t unk00;
    uint32_t refCount;
};

extern void FUN_14210ecb0(RefObj_14228ebe0* p);

struct StringLH_14228ebe0 {
    void* pData;
    __forceinline StringLH_14228ebe0() {}
};

extern void FUN_142124880(StringLH_14228ebe0* dst, const StringLH_14228ebe0& src);
extern void FUN_142123730(StringLH_14228ebe0* dst, const StringLH_14228ebe0& src);

struct Ptr_14228ebe0 {
    RefObj_14228ebe0* pObject;
    __forceinline Ptr_14228ebe0() {}
    __forceinline Ptr_14228ebe0(const Ptr_14228ebe0& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        pObject = o.pObject;
    }
    __forceinline Ptr_14228ebe0& operator=(const Ptr_14228ebe0& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        if (pObject) { FUN_14210ecb0(pObject); }
        pObject = o.pObject;
        return *this;
    }
};

struct NodeRef_14228ebe0 {
    const StringLH_14228ebe0* pFirst;
    const Ptr_14228ebe0* pSecond;
};

struct HashNode_14228ebe0 {
    StringLH_14228ebe0 First;
    Ptr_14228ebe0 Second;

    __forceinline HashNode_14228ebe0() {}
    __forceinline HashNode_14228ebe0(const HashNode_14228ebe0& o) {
        FUN_142124880(&First, o.First);
        if (o.Second.pObject) { ++o.Second.pObject->refCount; }
        Second.pObject = o.Second.pObject;
    }
    __forceinline HashNode_14228ebe0(const NodeRef_14228ebe0& o) {
        FUN_142124880(&First, *o.pFirst);
        if (o.pSecond->pObject) { ++o.pSecond->pObject->refCount; }
        Second.pObject = o.pSecond->pObject;
    }
    __forceinline HashNode_14228ebe0& operator=(const HashNode_14228ebe0& o) {
        FUN_142123730(&First, o.First);
        Second = o.Second;
        return *this;
    }
    __forceinline HashNode_14228ebe0& operator=(const NodeRef_14228ebe0& o) {
        FUN_142123730(&First, *o.pFirst);
        Second = *o.pSecond;
        return *this;
    }
};

struct Entry_14228ebe0;
extern void FUN_14228f1b0(Entry_14228ebe0* dst, const Entry_14228ebe0& src);

struct Entry_14228ebe0 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    HashNode_14228ebe0 Value;

    __forceinline Entry_14228ebe0(const Entry_14228ebe0& e) {
        FUN_14228f1b0(this, e);
    }
    template<class K>
    __forceinline Entry_14228ebe0(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetCachedHash(uintptr_t h) { CachedHash = h; }
};

struct TableType_14228ebe0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_14228ebe0 {
    TableType_14228ebe0* pTable;

    __forceinline Entry_14228ebe0& E(uintptr_t index) {
        return *(((Entry_14228ebe0*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const HashNode_14228ebe0& key, uintptr_t hashValue);
};

extern void FUN_142291d10(HashSetBase_14228ebe0* self, void* pmemAddr);

// src: PC_PDB_2019 0x14228ebe0
void HashSetBase_14228ebe0::add(void* pmemAddr, const HashNode_14228ebe0& key, uintptr_t hashValue) {
    FUN_142291d10(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_14228ebe0* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_14228ebe0(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_14228ebe0* blankEntry = &E((uintptr_t)blankIndex);
        if (naturalEntry->CachedHash == (uintptr_t)index) {
            new (blankEntry) Entry_14228ebe0(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)naturalEntry->CachedHash;
            for (;;) {
                Entry_14228ebe0* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_14228ebe0(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_14228ebe0

// @f4 0x14228ed70
namespace f4m_14228ed70 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228ed70
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj);
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    struct NoConstructor { };
    String(const NoConstructor&) { }
public:
    String(const char* data);
    void        operator =  (const String& src);
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
    void CopyConstructHelper(const String& src);
public:
    StringLH(const StringLH& src) ;
    explicit StringLH(const String& src) : String(NoConstructor()) { CopyConstructHelper(src); }
    void        operator =  (const String& src)       { String::operator = (src); }
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
    enum { HashMinSize = 8 };
public:
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key)
    {
        UPInt  hashValue = HashF()(key);
        SPInt  index     = (SPInt)-1;
        if (pTable != 0)
            index = findIndexCore(key, hashValue & pTable->SizeMask);
        if (index >= 0)
        {
            E(index).Value = key;
        }
        else
        {
            add(pmemAddr, key, hashValue);
        }
    }
    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
        {
            setRawCapacity(pmemAddr, HashMinSize);
        }
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }
private:
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    void    setRawCapacity(void* pheapAddr, UPInt newSize);
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, SPInt next)
        : NextInChain(next), Value(keyRef) { }
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
    void    SetCachedHash(UPInt hashValue)        { HashValue = hashValue; }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH   First;
    U          Second;
    struct NodeRef
    {
        const String*    pFirst;
        const U*         pSecond;
        NodeRef(const String& f, const U& s) ;
    };
    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    void operator = (const NodeRef& src)  { First  = *src.pFirst; Second = *src.pSecond; }
    struct NodeHashF
    {
        template<class K>
        UPInt  operator()(const K& data) const ;
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    inline void    Set(const String& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
}}}
namespace Scaleform {
namespace GFx {
class TextField : public InteractiveObject
{
private:
    StringHashLH<Ptr<Text::ImageDesc> >* pImageDescAssoc;
public:
    void                    AddIdImageDescAssoc(const char* idStr, Text::ImageDesc* pdesc);
};
}}
namespace Scaleform {
namespace GFx {
typedef StringHashLH<Ptr<Text::ImageDesc> >::Container::BaseType ImageDescHashBase;
typedef StringLH_HashNode<Ptr<Text::ImageDesc>, String::NoCaseHashFunctor>::NodeRef ImageDescNodeRef;
}}
template void Scaleform::GFx::ImageDescHashBase::add<Scaleform::GFx::ImageDescNodeRef>(void*, const Scaleform::GFx::ImageDescNodeRef&, Scaleform::UPInt);

}   // namespace f4m_14228ed70
