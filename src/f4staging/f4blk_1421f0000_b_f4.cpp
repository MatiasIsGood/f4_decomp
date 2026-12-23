// src/f4staging/f4blk_1421f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1421fb2e0
namespace f4m_1421fb2e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::GetResource
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Hash.h, SF_StringHash.h, SF_String.h, Src/GFx/GFx_ResourceHandle.h
// src: PC_PDB_2019 0x1421fb2e0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SInt64;
typedef __int64 SPInt;

class MemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern MemoryHeap* DAT_146577eb0;

class Lock {
public:
    char cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
};

class String {
public:
    struct DataDesc {
        UPInt Size;
        long  RefCount;
    };
    UPInt HeapTypeBits;

    String(const char* pdata);
    ~String()
    {
        DataDesc* d = GetData();
        if (_InterlockedDecrement(&d->RefCount) == 0)
            DAT_146577eb0->Free(d);
    }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(UPInt)3); }
    const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }
    UPInt GetSize() const { return GetData()->Size & 0x7FFFFFFFFFFFFFFFui64; }

    static UPInt BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed);

    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
    struct NoCaseHashFunctor {
        UPInt operator()(const NoCaseKey& data) const
        {
            UPInt size = data.pStr->GetSize();
            return String::BernsteinHashFunctionCIS((const char*)data.pStr->ToCStr(), size, 5381);
        }
    };
};

namespace GFx {

class Resource {
public:
    virtual void* Slot0();
    virtual void* Slot1();
};

class ResourceBinding {
public:
    char pad[0x50];
};

class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    HandleType HType;
    union {
        unsigned  BindIndex;
        Resource* pResource;
    };
    Resource* GetResource(const ResourceBinding* pbindings) const;
};

}

template<class Value, class HashF>
struct StringLH_HashNode {
    typedef String KeyType;
    typedef Value ValueType;
    struct NodeHashF {
        UPInt operator()(const KeyType& key) const { return 0; }
    };
    struct NodeAltHashF {
        template<class K>
        UPInt operator()(const K& key) const { return HashF()(key); }
    };
    String First;
    Value  Second;
};

template<class T, int Alignment>
struct AllocatorLH {
    enum { Align = Alignment };
};

template<class HashNode, class HashF>
class HashsetCachedNodeEntry {
public:
    SPInt   NextInChain;
    UPInt   HashValue;
    HashNode Value;
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    Entry& E(UPInt index) const
    {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    struct ConstIterator {
        const HashSetBase* pHash;
        SPInt Index;
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetBase* h, SPInt index) : pHash(h), Index(index) {}
        const C* operator->() const { return &pHash->E(Index).Value; }
        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
    };
    typedef ConstIterator Iterator;

    Iterator End() { return Iterator(0, 0); }

    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

private:
    template<class K>
    SInt64 findIndexCore(const K& key, UPInt hash) const;

    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hash = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hash);
    }
};

namespace GFx {

class MovieDefImpl;

typedef StringLH_HashNode<ResourceHandle, String::NoCaseHashFunctor> ExpNode;
typedef AllocatorLH<ResourceHandle, 2> ExpAlloc;
typedef HashsetCachedNodeEntry<ExpNode, ExpNode::NodeHashF> ExpEntry;
typedef HashSetBase<ExpNode, ExpNode::NodeHashF, ExpNode::NodeAltHashF, ExpAlloc, ExpEntry> ExpHashSet;

struct LoadTaskData {
    char          pad1[0xe4];
    int           LoadState;
    char          pad2[0x148 - 0xe8];
    Lock          ResourceLock;
    char          pad3[0x180 - 0x170];
    ExpHashSet    Exports;

    struct ResourceLocker {
        const LoadTaskData* pLoadData;
        ResourceLocker(const LoadTaskData* ploadData)
        {
            pLoadData = 0;
            if (ploadData->LoadState < 2)
            {
                pLoadData = ploadData;
                const_cast<LoadTaskData*>(pLoadData)->ResourceLock.DoLock();
            }
        }
        ~ResourceLocker()
        {
            if (pLoadData)
                const_cast<LoadTaskData*>(pLoadData)->ResourceLock.Unlock();
        }
    };
};

struct MovieDataDefS {
    char          pad0[0x40];
    LoadTaskData* pData;
};

struct BindTaskData {
    char                pad0[0x18];
    MovieDataDefS*      pDataDef;
    char                pad1[0x30 - 0x20];
    ResourceBinding     ResourceBinding_;
};

class MovieDefImpl : public Resource {
public:
    virtual void* Slot03();
    virtual void* Slot04(); virtual void* Slot05(); virtual void* Slot06(); virtual void* Slot07();
    virtual void* Slot08(); virtual void* Slot09(); virtual void* Slot10(); virtual void* Slot11();
    virtual void* Slot12(); virtual void* Slot13(); virtual void* Slot14(); virtual void* Slot15();
    virtual void* Slot16(); virtual void* Slot17(); virtual void* Slot18(); virtual void* Slot19();
    virtual void* Slot20(); virtual void* Slot21(); virtual void* Slot22(); virtual void* Slot23();
    virtual void* Slot24(); virtual void* Slot25();
    char          pad0[0x38 - 8];
    BindTaskData* pBindData;
    MovieDataDefS* GetDataDef() const { return pBindData->pDataDef; }

    virtual Resource* GetResource(const char* pexportName) const;
};

// src: PC_PDB_2019 0x1421fb2e0
Resource* MovieDefImpl::GetResource(const char* pexportName) const
{
    if (!pexportName)
        return 0;

    String str(pexportName);

    LoadTaskData::ResourceLocker lock(GetDataDef()->pData);

    String::NoCaseKey ikey(str);
    ExpHashSet& exports = GetDataDef()->pData->Exports;
    ExpHashSet::ConstIterator iexport = exports.FindAlt(ikey);
    if (iexport == exports.End())
        return 0;

    Resource* pres = iexport->Second.GetResource(&pBindData->ResourceBinding_);
    return pres;
}

}}
}   // namespace f4m_1421fb2e0

// @f4 0x1421fb420
namespace f4m_1421fb420 {
namespace Scaleform { namespace GFx {
class Resource { public: void AddRef(); void Release(); };
template <class C>
class PtrR {
public:
    PtrR() : pObject(0) {}
    ~PtrR() { if (pObject) pObject->Release(); }
    PtrR& operator=(const PtrR& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
class ResourceBinding;
struct ResourceBindData {
    ResourceBindData() : pBinding(0) {}
    PtrR<Resource> pResource;
    ResourceBinding* pBinding;
};
class ResourceBinding {
public:
    void GetResourceData(ResourceBindData* pdata, unsigned index) const {
        if (Frozen && index < ResourceCount)
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;
    uint64_t unk00;
    volatile unsigned ResourceCount; // 08
    ResourceBindData* volatile pResources;   // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    volatile bool Frozen;            // 40
};
class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    Resource* GetResourceAndBinding(ResourceBinding* pbinding, ResourceBinding** presBinding) const;
    HandleType HType;
    union {
        unsigned BindIndex;
        Resource* pResource;
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421fb420
Resource* ResourceHandle::GetResourceAndBinding(ResourceBinding* pbinding, ResourceBinding** presBinding) const {
    if (HType == RH_Pointer) {
        *presBinding = pbinding;
        return pResource;
    }
    ResourceBindData rbd;
    pbinding->GetResourceData(&rbd, BindIndex);
    *presBinding = rbd.pBinding;
    return rbd.pResource.GetPtr();
}
}   // namespace f4m_1421fb420

// @f4 0x1421fb4e0
namespace f4m_1421fb4e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fb4e0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
};
}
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }
    template<class K>
    ConstIterator FindAlt(const K& key) const    { return const_cast<SelfType*>(this)->FindAlt(key); }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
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
    C   First;
    U   Second;
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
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
public:
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   End() const          { return mHash.End();   }
    ConstIterator   Find(const C& key) const    { return mHash.FindAlt(key);  }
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline ResourceId(const ResourceId &src)               ;
    class HashOp
    {
    public:
        UPInt operator () (const ResourceId& idref)
        {
            return (idref.Id ^ (idref.Id >> (16 - 8)));
        }
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
public:
    void        AddRef();
    void        Release();
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
};
}}
namespace Scaleform { namespace GFx {
bool    MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
{
    ResourceLocker lock(this);
    ResourceHash::ConstIterator ir = Resources.Find(rid);
    if (ir != Resources.End())
    {
        *phandle = ir->Second;
        return 1;
    }
    return 0;
}
}}
}   // namespace f4m_1421fb4e0

// @f4 0x1421fb780
namespace f4m_1421fb780 {
namespace Scaleform {
namespace Render {

struct ShapeMeshProviderVtbl {
    void (*unused)(void*);
    void (*addRef)(void*);
    void (*release)(void*);
};

struct MeshProvider_KeySupport {
    ShapeMeshProviderVtbl* vtbl;
};

class ShapeMeshProvider {
public:
    char header[0x10];
    MeshProvider_KeySupport refSupport;
    char trailing[0x70];
};

} // namespace Render

template<class T>
class Ptr {
    T* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->refSupport.vtbl->addRef(&p->refSupport); pObject = p; }
    Ptr(const Ptr& other) { if (other.pObject) other.pObject->refSupport.vtbl->addRef(&other.pObject->refSupport); pObject = other.pObject; }
    ~Ptr() { if (pObject) pObject->refSupport.vtbl->release(&pObject->refSupport); }
};

struct CriticalSection { char opaque[40]; };

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection*);

class ScopeLock {
    CriticalSection* section;
public:
    explicit ScopeLock(CriticalSection* p) : section(p) { EnterCriticalSection(p); }
    ~ScopeLock() { LeaveCriticalSection(section); }
};

namespace GFx {

class MovieDefImpl {
public:
    class BindTaskData {
        char beforeLock[0x98];
        CriticalSection importSourceLock;
        char betweenLockAndProviders[0xd8 - 0x98 - sizeof(CriticalSection)];
        unsigned char* nodes;
        char providerTail[0x20];

    public:
        Ptr<Render::ShapeMeshProvider> GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv);
    };
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::Render;

struct HashNode {
    char hashPrefix[8];
    ShapeMeshProvider* key;
    char nodeTail[16];
};

extern "C" long long FUN_1421ef990(unsigned char** set, ShapeMeshProvider* const& key);

// src: PC_PDB_2019 0x1421fb780
Ptr<Render::ShapeMeshProvider> GFx::MovieDefImpl::BindTaskData::GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv)
{
    ScopeLock locker(&importSourceLock);
    long long index = FUN_1421ef990(&nodes, defMeshProv);
    HashNode* node = index >= 0 ? &((HashNode*)nodes)[index + 1] : 0;
    Ptr<Render::ShapeMeshProvider>* entry = node ? (Ptr<Render::ShapeMeshProvider>*)&node->key : 0;
    Ptr<Render::ShapeMeshProvider> result = entry ? *entry : Ptr<Render::ShapeMeshProvider>();
    return result;
}
}   // namespace f4m_1421fb780
