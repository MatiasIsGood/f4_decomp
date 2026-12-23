// src/f4staging/f4blk_1420c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1420c0320
namespace f4m_1420c0320 {
// src: PC_PDB_2019 0x1420c0320 (function name, parameter names, the locals data, fileLen, binaryData, fileName, loc, rootPath, buf, url, urlStrGfx, bilinearImage, stripped, icinfo, rh, ccinfo and appDomain)
// src: PDB 1.10.155 (class, struct, enumeration, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
typedef unsigned char UByte;

struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class T>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (Free, AllocInHeap)
class Memory
{
public:
    static void Free(void* block) { DAT_146577eb0->Free(block); }
    static void* AllocInHeap(MemoryHeap* from, size_t amount) { return from->Alloc(amount); }
};

// src: PDB 1.10.155 (class template, the placement of an object in a heap, the delete operators)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount, MemoryHeap* from) { return Memory::AllocInHeap(from, amount); }
    static void operator delete(void* block) { Memory::Free(block); }
    static void operator delete(void* block, MemoryHeap*) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        pObject = raw;
    }
    __forceinline Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        if (pObject)
            pObject->Release();
        pObject = raw;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem& operator*() const { return *pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (class template, members pObject and Owner, the accessors)
template <class Elem>
class AutoPtr
{
public:
    Elem* GetPtr() const { return pObject; }
    Elem* operator->() const { return pObject; }
    Elem& operator*() const { return *pObject; }

private:
    Elem* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator)
template <int StatTag>
class AllocatorBaseGH
{
public:
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the construction and destruction of plain elements)
template <class T>
class ConstructorPOD
{
public:
    static void DestructArray(T*, size_t) {}
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorGH_POD : public AllocatorBaseGH<StatTag>, public ConstructorPOD<T>
{
};

// src: PDB 1.10.155 (class template, the construction and destruction of movable elements)
template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* items, size_t n)
    {
        for (size_t i = n; i > 0; --i)
            items[i - 1].~T();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorGH : public AllocatorBaseGH<StatTag>, public ConstructorMov<T>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
template <class T, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }
    T* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class T, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<T, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data, the constructor)
template <class DataType>
class ArrayBase
{
public:
    ArrayBase() {}
    DataType Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class T, int StatTag, class Policy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, StatTag>, Policy> >
{
public:
    ArrayPOD() {}
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class T, int StatTag, class Policy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, StatTag>, Policy> >
{
public:
    Array() {}
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor; the non-thread-safe counter is released out of line)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

protected:
    int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    __forceinline void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class, base, the virtual AddRef and Release)
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void AddRef();
    virtual void Release();
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

protected:
    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, base, the delete operator)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class T>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(T)> RawOps;
    union Overlay
    {
        T typed;
        long raw;
    };

public:
    static T ExchangeAdd_NoSync(volatile T* target, T amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data descriptor and its release; the constructors, the assignments, Clear and GetLength are out of line)
class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    String();
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetLength() const;
    void Clear();
    void operator=(const char*);
    void operator=(const String&);

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

size_t SFsprintf(char*, size_t, const char*, ...);

class Log;
class AmpStats;

// the global log's accessor is out of line and has no name in the shared map
// src: PC_PDB_2019 FUN_1421afab0 (no map name; PDB 1.10.155: Log::GetGlobalLog())
Log* FUN_1421afab0();

class File;
class ImageFileHandlerRegistry;

// src: PDB 1.10.155 (class template, the atomic value)
template <class T>
class AtomicValueBase
{
public:
    volatile T Value;
};

// src: PDB 1.10.155 (class template, base)
template <class T>
class AtomicInt : public AtomicValueBase<T>
{
};

namespace Render
{
class Image;

// src: PDB 1.10.155 (class, base)
class ImageBase : public RefCountBaseV<Image, 3>
{
};

// src: PDB 1.10.155 (class, base)
class Image : public ImageBase
{
};
}

// src: PDB 1.10.155 (class, the empty base of the file constants)
class FileConstants
{
};

// src: PDB 1.10.155 (class, bases)
class File : public RefCountBase<File, 2>, public FileConstants
{
};

namespace GFx
{
class Movie;
class MovieImpl;
class MovieDefImpl;
class MovieDefBindStates;
class ASMovieRootBase;
class ASSupport;
class LoaderImpl;
class FileOpener;
class DisplayObjContainer;
class InteractiveObject;
class DisplayObjectBase;
class DisplayObject;
class Sprite;
class Resource;
class ImageResource;
class CharacterDef;
class MovieDataDef;
class AvmInteractiveObjBase;
class AvmDisplayObjContainerBase;
class ResourceBinding;

// src: PDB 1.10.155 (class template, the virtual destructor, the verbose switch and the warning log)
template <class T>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    void LogScriptWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the first five virtual slots)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases, member pLog and its accessor)
class LogState : public State, public LogBase<LogState>
{
public:
    Log* GetLog() const { return pLog ? pLog.GetPtr() : FUN_1421afab0(); }
    Ptr<Log> pLog;
};

// src: PDB 1.10.155 (class, base, members pFileOpener and pImageCreator, one gap)
class ImageCreateInfo;
class ImageCreator;

// src: PDB 1.10.155 (class, bases, the members the loader reads)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    unsigned char unknown018[0x38];
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0,
        LoadWaitCompletion = 1,
        LoadWaitFrame1 = 2,
        LoadOrdered = 0x10,
        LoadOnThread = 0x40,
        LoadKeepBindData = 0x80,
        LoadImageFiles = 0x10000,
        LoadDisableSWF = 0x80000,
        LoadDisableImports = 0x100000,
        LoadQuietOpen = 0x200000,
        LoadDebugHeap = 0x10000000
    };
};

// src: PDB 1.10.155 (class, base, member pLog and the three accessors the loader uses)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1,
        File_ImageImport = 2,
        File_LoadMovie = 3,
        File_LoadVars = 4,
        File_LoadXML = 5,
        File_LoadCSS = 6,
        File_Sound = 7
    };
    // src: PDB 1.10.155 (struct, members Use, FileName and ParentPath, the constructor)
    struct LocationInfo
    {
        LocationInfo(FileUse kind, const String& name, const String& parent) : Use(kind), FileName(name), ParentPath(parent) {}
        FileUse Use;
        String FileName;
        String ParentPath;
    };
    static bool ExtractFilePath(String*);
    static bool IsProtocol(const String&);
};

// src: PDB 1.10.155 (class, base, the creation of an image for a protocol, its first slot)
class ImageCreator : public State
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo&, const String&);
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0xffff,
        IdType_Bit_TypeMask = 0xfff0000,
        IdType_Bit_SWF = 0,
        IdType_Bit_Static = 0x10000,
        IdType_Bit_Export = 0x20000,
        IdType_Bit_GenMask = 0x30000,
        IdType_Bit_TypeShift = 0x12,
        InvalidId = 0x40000
    };
    explicit ResourceId() : Id(InvalidId) {}
    explicit ResourceId(unsigned long value) : Id(value) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned long Id;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class, base, members RefCount and pLib, its virtual slots up to the resource report)
class Resource : public NewOverrideBase<2>
{
public:
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x80,
        RT_None = 0,
        RT_Image = 1,
        RT_Font = 2,
        RT_MovieDef = 3,
        RT_SoundSample = 4,
        RT_MovieDataDef = 0x80,
        RT_ButtonDef = 0x81,
        RT_TextDef = 0x82,
        RT_EditTextDef = 0x83,
        RT_SpriteDef = 0x84,
        RT_ShapeDef = 0x85,
        RT_VideoDef = 0x86,
        RT_TypeCode_Mask = 0xff00,
        RT_TypeCode_Shift = 8
    };
    enum ResourceUse
    {
        Use_None = 0,
        Use_Bitmap = 1,
        Use_Gradient = 2,
        Use_FontTexture = 3,
        Use_SoundSample = 4,
        Use_TypeCode_Mask = 0xff
    };
    virtual ~Resource();
    virtual void unknown008();
        virtual unsigned int GetResourceTypeCode() const;
    virtual void unknown018();
    void AddRef();
    void Release();
    ResourceType GetResourceType() const { return static_cast<ResourceType>((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift); }
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, the creation information of an image; the constructor and SetStates)
class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol = 0,
        Create_FileImage = 1,
        Create_ExportImage = 2,
        Create_SourceImage = 3
    };
    ImageCreateInfo(CreateType kind, MemoryHeap* from = 0, unsigned imageUse = 1, Resource::ResourceUse resUse = Resource::Use_Bitmap)
    : Type(kind), pHeap(from), Use(imageUse), RUse(resUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
    void SetStates(Log* logger, FileOpener* opener, ImageFileHandlerRegistry* handlers)
    {
        pFileOpener = opener;
        pLog = logger;
        pIFHRegistry = handlers;
    }
    CreateType Type;
    MemoryHeap* pHeap;
    unsigned int Use;
    Resource::ResourceUse RUse;
    Log* pLog;
    FileOpener* pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie* pMovie;
};

// src: PDB 1.10.155 (class, base, the constructor)
class ImageResource : public Resource
{
public:
    ImageResource(Render::Image*, ResourceUse);
    Render::ImageBase* pImage;
    unsigned char unknown020[0x40];
    ResourceUse UseType;
};

// src: PDB 1.10.155 (class, the handle of a resource, its constructor and destructor, GetResource)
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer = 0,
        RH_Index = 1
    };
    ResourceHandle() : HType(RH_Pointer), pResource(0) {}
    ~ResourceHandle()
    {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    Resource* GetResource(const ResourceBinding*) const;
    HandleType HType;
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };
};

// src: PDB 1.10.155 (struct, members, the constructor)
struct CharacterCreateInfo
{
    CharacterCreateInfo(CharacterDef* def, MovieDefImpl* bindDef) : pCharDef(def), pBindDefImpl(bindDef), pResource(0) {}
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown = 0,
        Shape = 1,
        MovieData = 2,
        Sprite = 3,
        TextField = 4,
        StaticText = 5,
        Button = 6,
        Video = 7,
        Bitmap = 8,
        EmptySprite = 9
    };
    enum
    {
        CharId_ImageMovieDef_ImageResource = 0
    };
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (struct, members FileLength and the rest as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (struct, the information about a movie; its members are not read here, so one gap, and the flag constants)
struct MovieInfo
{
    enum SWFFlagConstants
    {
        SWF_Compressed = 1,
        SWF_Stripped = 0x10
    };
    unsigned char unknown000[0x24];
};

// src: PDB 1.10.155 (class, bases, the constants of the file attributes)
class MovieDef : public Resource, public StateBag
{
public:
    enum FileAttrFlags
    {
        FileAttr_UseNetwork = 1,
        FileAttr_UseActionScript3 = 8,
        FileAttr_HasMetadata = 0x10
    };
        virtual unsigned int GetVersion() const = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
};

// src: PDB 1.10.155 (class, bases, members MovieType and pData; its nested load data)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MT_Empty = 0,
        MT_Flash = 1,
        MT_Image = 2
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    public:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        bool GetResourceHandle(ResourceHandle*, ResourceId) const;
        unsigned char unknown038[0x18];
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x13c];
    };
    unsigned int GetFileBytes() const { return pData->Header.FileLength; }
    int GetASVersion() const { return (pData->FileAttributes & MovieDef::FileAttr_UseActionScript3) ? 3 : 2; }
    bool GetResourceHandle(ResourceHandle* handle, ResourceId id) const { return pData->GetResourceHandle(handle, id); }
    unsigned char unknown028[0x10];
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, the resources of a movie definition, as one gap)
class ResourceBinding
{
public:
    MemoryHeap* pHeap;
    unsigned char unknown008[0x48];
};

// src: PDB 1.10.155 (class, base, the members after the resource binding)
class MovieDefImpl : public MovieDef
{
public:
    // src: PDB 1.10.155 (class, base, members pDataDef, LoadFlags and ResourceBinding)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
    public:
        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
    };
    MovieDataDef* GetDataDef() const { return pBindData->pDataDef; }
    unsigned int GetLoadFlags() const { return pBindData->LoadFlags; }
    unsigned int GetFileBytes() const { return GetDataDef()->GetFileBytes(); }
    GFx::ResourceBinding& GetResourceBinding() { return pBindData->ResourceBinding; }
    unsigned char unknown020[0x18];
    Ptr<BindTaskData> pBindData;
};

class LoadQueueEntry;

// src: PDB 1.10.155 (class, base, the members pBindStates, pLog and pImageFileHandlerRegistry and their accessors)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
    LogState* GetLogState() const { return pLog; }
    FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
    ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
    File* OpenFile(const char*, unsigned = 0);
    void BuildURL(String*, const URLBuilder::LocationInfo&) const;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    unsigned char unknown020[0x18];
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    unsigned char unknown040[0x50];
};

// the image creator's accessor is out of line and has no name in the shared map
// src: PC_PDB_2019 FUN_1422038f0 (no map name; PDB 1.10.155: LoadStates::GetImageCreator() const)
ImageCreator* FUN_1422038f0(const LoadStates* self);

// src: PDB 1.10.155 (class, bases, the loading entry points)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    struct LoadStackItem;
    static bool IsProtocolImage(const String&, bool*, bool* = 0);
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned, LoadStackItem* = 0, size_t = 0);
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const ArrayPOD<UByte, 2, ArrayDefaultPolicy>&, unsigned, LoadStackItem* = 0, size_t = 0);
    unsigned char unknown020[0x58];
};

// src: PDB 1.10.155 (class, base, the members Type, URL, QuietOpen and Canceled)
class LoadQueueEntry : public NewOverrideBase<327>
{
public:
    enum LoadType
    {
        LT_LoadMovie = 0,
        LT_UnloadMovie = 1,
        LT_LoadLevel = 2,
        LT_UnloadLevel = 3,
        LT_LoadXML = 8,
        LT_LoadCSS = 0x10,
        LT_LoadText = 4,
        LT_LoadBinary = 0x20
    };
    enum LoadTypeFlags
    {
        LTF_None = 0,
        LTF_UnloadFlag = 1,
        LTF_LevelFlag = 2,
        LTF_VarsFlag = 4,
        LTF_XMLFlag = 8,
        LTF_CSSFlag = 0x10,
        LTF_BinaryFlag = 0x20
    };
    enum LoadMethod
    {
        LM_None = 0,
        LM_Get = 1,
        LM_Post = 2
    };
    virtual ~LoadQueueEntry();
    LoadQueueEntry* pNext;
    LoadType Type;
    LoadMethod Method;
    String URL;
    unsigned long EntryTime;
    bool QuietOpen;
    bool Canceled;
};

// src: PDB 1.10.155 (class, base, the log and message functions)
// the base of the interface to the script machine
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
        virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
        virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
};

// src: PDB 1.10.155 (class, base)
class AvmSpriteBase : public AvmDisplayObjContainerBase
{
};

// src: PDB 1.10.155 (class, bases, members and the slots up to SetFOV and OnEventLoad)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
        virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknownVirtual020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void SetFOV(double);
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void OnEventLoad();
    AvmDisplayObjBase* GetAvmObjImpl();
    unsigned char unknown020[0x4a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, base, the flags and the timeline object flag)
class DisplayObject : public DisplayObjectBase
{
public:
    enum FlagMasks
    {
        Mask_TimelineObject = 1,
        Mask_InstanceBasedName = 2,
        Mask_UsedAsMask = 4,
        Mask_AcceptAnimMoves = 8,
        Mask_ContinueAnimation = 0x10,
        Mask_ExecutionAborted = 0x20
    };
    void SetTimelineObjectFlag(bool on) { (on) ? Flags |= Mask_TimelineObject : Flags &= (~Mask_TimelineObject); }
    unsigned char unknown070[0x18];
    unsigned short Flags;
    unsigned char unknown08a[6];
};

// src: PDB 1.10.155 (class, base, the members and the play list)
class InteractiveObject : public DisplayObject
{
public:
    template <class T>
    void ModifyOptimizedPlayListLocal();
    unsigned char unknown090[0x48];
};

// the play list's insertion is out of line and has no name in the shared map
// src: PC_PDB_2019 FUN_1422040a0 (no map name; PDB 1.10.155: InteractiveObject::AddToPlayList())
void FUN_1422040a0(InteractiveObject* self);

// src: PDB 1.10.155 (class, base, the members of the display list)
class DisplayObjContainer : public InteractiveObject
{
public:
    unsigned char unknown0d8[0x38];
};

// src: PDB 1.10.155 (class, base, the members of the timeline)
class Sprite : public DisplayObjContainer
{
public:
    void SetLoadedSeparately(bool = true);
    unsigned char unknown110[0x30];
};

// src: PDB 1.10.155 (class, base, the members and the vtable slots up to the movie)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};

String GetUrlStrGfx(const String&);

// src: PDB 1.10.155 (class, base, the members up to the main movie, the heap accessor and CreateImageMovieDef)
class MovieImpl : public Movie
{
public:
    MemoryHeap* GetMovieHeap() const { return pHeap; }
    __forceinline MovieDefImpl* GetMovieDefImpl() const { return pMainMovieDef; }
    InteractiveObject* GetMainContainer() const { return pMainMovie; }
    static bool ReadTextData(String*, File*, int*, bool);
    static bool ReadBinaryData(ArrayPOD<UByte, 2, ArrayDefaultPolicy>*, File*, int*);
    MovieDefImpl* CreateImageMovieDef(ImageResource*, bool, const char*, LoadStates*);
    unsigned char unknown020[0x10];
    Ptr<AmpStats> AdvanceStats;
    unsigned char unknown038[8];
    MemoryHeap* pHeap;
    Ptr<MovieDefImpl> pMainMovieDef;
    InteractiveObject* pMainMovie;
};

// src: PDB 1.10.155 (class, base, the members pMovieImpl, pASSupport and AVMVersion, the slots up to ResolveStickyVariables)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
        virtual void SetMovie(MovieImpl*) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void DoActions() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void ProcessLoadQueueEntry(LoadQueueEntry*, LoadStates*) = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void ResolveStickyVariables(InteractiveObject*) = 0;
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    __forceinline ASSupport* GetASSupport() const { return pASSupport; }
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class, base, the creation of a character instance)
class ASSupport : public State
{
public:
    virtual ~ASSupport();
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*, ResourceId, CharacterDef::CharacterDefType) = 0;
};

class EventId;

// src: PDB 1.10.155 (class, base, the listener interface and its slots)
class KeyboardState : public RefCountBase<KeyboardState, 2>
{
public:
    class IListener
    {
    public:
        virtual ~IListener();
        virtual void OnKeyDown(InteractiveObject*, const EventId&, int) = 0;
        virtual void OnKeyUp(InteractiveObject*, const EventId&, int) = 0;
        virtual void Update(const EventId&) = 0;
    };
};

namespace AS3
{
class ASRefCountCollector;

// src: PDB 1.10.155 (class template RefCountCollector, the collector base, as declared; class template RefCountBaseGC, base, member RefCount, the first three virtual slots, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators)
template <int Id>
class RefCountCollector : public RefCountBase<RefCountCollector<Id>, Id>
{
    unsigned char unknown010[0x98];
};

template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0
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
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignment, GetPtr, the conversion to a pointer, AddRef, Release); a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* raw = 0) : pObject(raw) { AddRef(); }
    SPtr(const SPtr<T>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};

// src: PDB 1.10.155 (class, base, the members up to the user data holder)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, base, the forced collection)
class ASRefCountCollector : public RefCountCollector<328>
{
public:
    void ForceCollect(AmpStats*, unsigned = 0);
};

// src: PDB 1.10.155 (class, base, the members up to the garbage collector's guard)
class VM : public NewOverrideBase<329>
{
public:
    // src: PDB 1.10.155 (class, member GC)
    class GCGuard
    {
    public:
        ASRefCountCollector& GC;
        ASRefCountCollector& GetGC() const { return GC; }
    };
    virtual ~VM();
    ASRefCountCollector& GetGC() const { return GC.GetGC(); }
    unsigned char unknown008[0x10];
    GCGuard GC;
};

// src: PDB 1.10.155 (class, base)
class ASVM : public VM
{
};

// src: PDB 1.10.155 (class, base, the enable switch of the application domains)
class VMAppDomain : public GASRefCountBase
{
public:
    static bool IsEnabled() { return DAT_143866608; }
    static bool DAT_143866608;   // VMAppDomain::Enabled (src: PDB 1.10.155; no map name)
};

// src: PDB 1.10.155 (class, base, the callbacks of a loading object)
class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
{
public:
        virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, the members as one gap)
class EventDispatcher : public fl::Object
{
public:
    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
class LoaderInfo;
class Loader;

// src: PDB 1.10.155 (class, base, the members pLoaderInfo, pDispObj and pReleaseProxy, SetLoaderInfo)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    void SetLoaderInfo(const Loader&);
    unsigned char unknown058[8];
    Ptr<GFx::DisplayObject> pDispObj;
    unsigned char unknown068[8];
};

// src: PDB 1.10.155 (class, base, one member)
class InteractiveObject : public DisplayObject
{
public:
    unsigned char unknown070[8];
};

// src: PDB 1.10.155 (class, base, the accessor of the container behind the object)
class DisplayObjectContainer : public InteractiveObject
{
public:
    GFx::DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<GFx::DisplayObjContainer*>(pDispObj.GetPtr()); }
};

// src: PDB 1.10.155 (class, base, the member pContentLoaderInfo and the events of the loader)
class Loader : public DisplayObjectContainer
{
public:
    LoaderInfo* GetContentLoaderInfo() const;
    void ExecuteOpenEvent();
    void ExecuteErrorEvent(const char*);
    void ExecuteProgressEvent(unsigned __int64, unsigned __int64);
    void ExecuteInitEvent(GFx::DisplayObject*);
    void ExecuteCompleteEvent();
    void QueueInitEvent(GFx::DisplayObject*, Ptr<NotifyLoadInitC>);
    void QueueCompleteEvent();
    unsigned char unknown078[8];
};
}

namespace fl_system
{
// src: PDB 1.10.155 (class, base, the member VMDomain and its accessor)
class ApplicationDomain : public fl::Object
{
public:
    VMAppDomain& GetAppDomain() const { return *VMDomain; }
    SPtr<VMAppDomain> VMDomain;
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, the accessor of the application domain)
class LoaderInfo : public fl_events::EventDispatcher
{
public:
    SPtr<fl_system::ApplicationDomain> applicationDomainGet();
};
}

namespace fl_net
{
// src: PDB 1.10.155 (class, base, the loading functions)
class URLLoader : public fl_events::EventDispatcher
{
public:
    bool IsLoadingVariables() const;
    bool IsLoadingText() const;
    void ExecuteErrorEvent(const char*);
    void SetVariablesDataString(const char*);
    void SetTextString(const char*);
    void SetBinaryData(const ArrayPOD<UByte, 2, ArrayDefaultPolicy>&);
    void ExecuteOpenEvent();
    void ExecuteProgressEvent(unsigned long, unsigned long);
    void ExecuteCompleteEvent();
};

// the binary-format test is out of line and has no name in the shared map
// src: PC_PDB_2019 FUN_1421c7660 (no map name; PDB 1.10.155: URLLoader::IsLoadingBinary() const)
bool FUN_1421c7660(const URLLoader* self);
}
}

// src: PDB 1.10.155 (class, base, the members mLoader, mURLLoader, mBytes and NotifyLoadInitCInterface)
class LoadQueueEntry : public GFx::LoadQueueEntry
{
public:
    SPtr<Instances::fl_display::Loader> mLoader;
    SPtr<Instances::fl_net::URLLoader> mURLLoader;
    unsigned char unknown038[8];
    AutoPtr<ArrayPOD<UByte, 2, ArrayDefaultPolicy> > mBytes;
    Ptr<NotifyLoadInitC> NotifyLoadInitCInterface;
    bool FirstExec;
};

// src: PDB 1.10.155 (class, bases, the members of the script interface of a display object)
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
        virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    bool CreateASInstanceNoCtor();
    unsigned int CallCtor(bool);
    void SetAppDomain(VMAppDomain&);
    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }
    Instances::fl_display::DisplayObject* GetAS3Obj() const;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

// src: PDB 1.10.155 (class, bases, the members of the interactive script interface)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
        virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, the adding of a child and the slots up to ExecuteInitActionFrameTags)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
        virtual void unknown0d0();
    virtual void ExecuteInitActionFrameTags(unsigned int);
    virtual void unknown0e0();
    virtual void unknown0e8();
    void AddChild(DisplayObjectBase*);
};

// src: PDB 1.10.155 (class, bases)
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    unsigned char unknown058[0x10];
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, the member pDefImpl and pImage, SetImage)
class AvmBitmap : public GFx::DisplayObject, public AvmDisplayObj
{
public:
    void SetImage(ImageResource*);
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<ImageResource> pImage;
};

// the library's conversions from a display object to its script interface (null stays null); the library declares them forced inline, written as the plain keyword
__forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl());
}

__forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(obj->GetAvmObjImpl()->ToAvmDispContainerBase());
}

__forceinline AvmSprite* ToAvmSprite(InteractiveObject* obj)
{
    return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl()));
}

// src: PDB 1.10.155 (class, the slots of the user interface hooks, the state members)
class FlashUI
{
public:
    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };
    virtual ~FlashUI();
    virtual void unknown008() = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;
    StateType State;
    bool NeedToCheck;
};

// src: PDB 1.10.155 (class, bases, the members pAVM and the accessors the loader uses, the loading of a queue entry)
class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener
{
public:
    virtual ~MovieRoot();
    virtual void ProcessLoadQueueEntry(GFx::LoadQueueEntry* pentry, LoadStates* pls);
    void AddLoadedMovieDef(MovieDefImpl* pdef);
    // plain accessors
    ASVM* GetAVM() const { return pAVM.GetPtr(); }
    __forceinline MemoryHeap* GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); }
    DisplayObjContainer* GetMainContainer() const { return static_cast<DisplayObjContainer*>(pMovieImpl->GetMainContainer()); }
    __forceinline MovieDefImpl* GetMovieDefImpl() const { return pMovieImpl->GetMovieDefImpl(); }
    bool GetRootFilePath(String*) const;
    unsigned char unknown040[8];
    AutoPtr<ASVM> pAVM;
};

// @f4-second-body 0x1420ce570
// src: PC_PDB_2019 0x1420ce570 (function name, parameter name)
// written after the Scaleform GFx 4.3 source (the library defines it in the display object's source file)
void AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (VMAppDomain::IsEnabled())
        AppDomain = &appDomain;
}

// @f4-second-body 0x1420abcb0
// src: PC_PDB_2019 0x1420abcb0 (function name, parameter name)
// written after the Scaleform GFx 4.3 source (the library defines it in the interpreter root's source file)
bool MovieRoot::GetRootFilePath(String* ppath) const
{
    if (!GetMainContainer())
    {
        ppath->Clear();
        return false;
    }
    *ppath = GetMovieDefImpl()->GetFileURL();
    if (!URLBuilder::ExtractFilePath(ppath))
    {
        ppath->Clear();
        return false;
    }
    return true;
}

// src: PC_PDB_2019 0x1420c0320 (function name, parameter names, the locals)
// written after the Scaleform GFx 4.3 source
void MovieRoot::ProcessLoadQueueEntry(GFx::LoadQueueEntry* pentry, LoadStates* pls)
{
    if (pentry->Canceled)
        return;
    LoadQueueEntry& loadEntry = static_cast<LoadQueueEntry&>(*pentry);
    if (pentry->Type & (LoadQueueEntry::LTF_VarsFlag | LoadQueueEntry::LTF_BinaryFlag))
    {
        // loading data through a URL loader
        bool failed = false;
        String data;
        ArrayPOD<UByte, 2, ArrayDefaultPolicy> binaryData;
        int fileLen = 0;
        {
            String rootPath;
            GetRootFilePath(&rootPath);
            URLBuilder::LocationInfo loc(URLBuilder::File_LoadVars, pentry->URL, rootPath);
            String fileName;
            pls->BuildURL(&fileName, loc);
            Ptr<File> openedFile;
            // the library's local for its HTTP-loading path, which this configuration leaves out
            Array<UByte, 2, ArrayDefaultPolicy> httpBytes;
            if (URLBuilder::IsProtocol(fileName))
            {
                // the build has no protocol loading
            }
            else
            {
                openedFile = *pls->OpenFile(fileName.ToCStr());
            }
            if (openedFile)
            {
                if (loadEntry.mURLLoader->IsLoadingVariables())
                    MovieImpl::ReadTextData(&data, openedFile, &fileLen, true);
                else if (loadEntry.mURLLoader->IsLoadingText())
                    MovieImpl::ReadTextData(&data, openedFile, &fileLen, false);
                else if (FUN_1421c7660(loadEntry.mURLLoader))
                    MovieImpl::ReadBinaryData(&binaryData, openedFile, &fileLen);
            }
            else
            {
                char buf[1024];
                SFsprintf(buf, sizeof(buf), "Can't open %s", fileName.ToCStr());
                loadEntry.mURLLoader->ExecuteErrorEvent(buf);
                failed = true;
            }
        }
        if (!failed)
        {
            if (loadEntry.mURLLoader->IsLoadingVariables())
                loadEntry.mURLLoader->SetVariablesDataString(data.ToCStr());
            else if (loadEntry.mURLLoader->IsLoadingText())
                loadEntry.mURLLoader->SetTextString(data.ToCStr());
            else if (FUN_1421c7660(loadEntry.mURLLoader))
                loadEntry.mURLLoader->SetBinaryData(binaryData);
            loadEntry.mURLLoader->ExecuteOpenEvent();
            loadEntry.mURLLoader->ExecuteProgressEvent(fileLen, fileLen);
            loadEntry.mURLLoader->ExecuteCompleteEvent();
        }
    }
    else
    {
        // loading a movie or a bitmap through a loader
        String url(pentry->URL), urlStrGfx;
        bool stripped = false;
        LogState* logState = pls->GetLogState();
        Ptr<MovieDefImpl> loadedDef;
        unsigned parentFlags = GetMovieDefImpl()->GetLoadFlags();
        if (GetMainContainer())
            stripped = ((GetMainContainer()->GetResourceMovieDef()->GetSWFFlags() & MovieInfo::SWF_Stripped) != 0);
        // a stripped file may have a stripped loadMovie too, so the gfx file is tried first
        if (stripped)
            urlStrGfx = GetUrlStrGfx(url);
        bool bilinearImage = 0;
        bool protocolImage = LoaderImpl::IsProtocolImage(url, &bilinearImage);
        if (protocolImage)
        {
            ImageCreator* imageMaker = FUN_1422038f0(pls);
            if (imageMaker)
            {
                ImageCreateInfo icinfo(ImageCreateInfo::Create_Protocol, GetMovieHeap());
                icinfo.SetStates(pls->GetLog(), pls->GetFileOpener(), pls->GetImageFileHandlerRegistry());
                icinfo.pMovie = GetMovieImpl();
                Ptr<Render::Image> madeImage = *imageMaker->LoadProtocolImage(icinfo, url.ToCStr());
                if (madeImage)
                {
                    Ptr<ImageResource> imageHolder = *new(GetMovieHeap()) ImageResource(madeImage, Resource::Use_Bitmap);
                    if (imageHolder)
                        loadedDef = *pMovieImpl->CreateImageMovieDef(imageHolder, bilinearImage, url.ToCStr(), pls);
                }
                else
                {
                    if (logState)
                        logState->LogScriptWarning("ImageCreator::LoadProtocolImage failed to load image \"%s\"", url.ToCStr());
                    loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                    goto loadDone;
                }
            }
            else
            {
                if (logState)
                    logState->LogScriptWarning("ImageCreator is not installed, failed to load image \"%s\"", url.ToCStr());
                loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
            }
        }
        else
        {
            unsigned flagsForLoad = parentFlags | Loader::LoadImageFiles | Loader::LoadWaitCompletion;
            if (pentry->QuietOpen)
                flagsForLoad |= Loader::LoadQuietOpen;
            if (!loadEntry.mBytes.GetPtr())
            {
                String rootPath;
                GetRootFilePath(&rootPath);
                if (urlStrGfx.GetLength() > 0)
                {
                    URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, urlStrGfx, rootPath);
                    loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, loc, flagsForLoad);
                }
                if (!loadedDef)
                {
                    URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, url, rootPath);
                    loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, loc, flagsForLoad);
                }
            }
            else
            {
                // loading from a byte array
                loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, *loadEntry.mBytes.GetPtr(), flagsForLoad);
            }
            if (loadedDef)
            {
                if (loadedDef->GetVersion() != ~0u && (loadedDef->GetVersion() < 9 || loadedDef->GetDataDef()->GetASVersion() < 3))
                {
                    if (logState && !pentry->QuietOpen)
                        logState->LogScriptWarning("Failed loading SWF \"%s\": ActionScript version mismatch", url.ToCStr());
                    loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                    if (loadEntry.NotifyLoadInitCInterface)
                        loadEntry.NotifyLoadInitCInterface->ErrorEventCallback();
                    loadedDef = NULL;
                    goto loadDone;
                }
            }
            else
            {
                if (logState && !pentry->QuietOpen)
                    logState->LogScriptWarning("Failed loading URL \"%s\"", url.ToCStr());
                loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                if (loadEntry.NotifyLoadInitCInterface)
                    loadEntry.NotifyLoadInitCInterface->ErrorEventCallback();
                goto loadDone;
            }
        }
        if (loadedDef)
            AddLoadedMovieDef(loadedDef);
        loadEntry.mLoader->ExecuteOpenEvent();
        if (loadEntry.NotifyLoadInitCInterface)
            loadEntry.NotifyLoadInitCInterface->OpenEventCallback();
        DisplayObjContainer* container = loadEntry.mLoader->GetDisplayObjContainer();
        ResourceId createId = ResourceId();
        Ptr<GFx::DisplayObject> resultChar;
        if (loadedDef && loadedDef->GetDataDef()->MovieType == MovieDataDef::MT_Image)
        {
            // a bitmap
            CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
            Ptr<AvmBitmap> bitmapChar = *static_cast<AvmBitmap*>(GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, NULL, createId, CharacterDef::Bitmap));
            ResourceHandle rh;
            if (loadedDef->GetDataDef()->GetResourceHandle(&rh, ResourceId(CharacterDef::CharId_ImageMovieDef_ImageResource)))
            {
                Resource* foundRes = rh.GetResource(&loadedDef->GetResourceBinding());
                if (foundRes)
                {
                    if (foundRes->GetResourceType() == Resource::RT_Image)
                        bitmapChar->SetImage(static_cast<ImageResource*>(foundRes));
                }
            }
            ToAvmDisplayObjContainer(container)->AddChild(bitmapChar);
            AvmDisplayObj* bitmapAvm = ToAvmDisplayObj(bitmapChar);
            if (!bitmapAvm->HasAS3Obj())
            {
                if (bitmapAvm->CreateASInstanceNoCtor())
                {
                    bitmapAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry.mLoader);
                    bitmapAvm->CallCtor(true);
                }
            }
            resultChar = bitmapChar;
        }
        else
        {
            // a movie
            Ptr<Sprite> spriteChar;
            createId = ResourceId(0);
            if (loadedDef)
            {
                // everything left over is collected before the new objects are created
                if (GetAVM())
                    GetAVM()->GetGC().ForceCollect(pMovieImpl->AdvanceStats);
                loadEntry.mLoader->ExecuteProgressEvent(loadedDef->GetFileBytes(), loadedDef->GetFileBytes());
                CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
                spriteChar = *static_cast<Sprite*>(GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, NULL, createId, CharacterDef::Sprite));
                spriteChar->SetLoadedSeparately();
                spriteChar->SetTimelineObjectFlag(true);
                spriteChar->OnEventLoad();
                FUN_1422040a0(spriteChar);
                AvmSprite* spriteAvm = ToAvmSprite(spriteChar);
                if (loadEntry.mLoader)
                {
                    Instances::fl_display::LoaderInfo* contentInfo = loadEntry.mLoader->GetContentLoaderInfo();
                    if (contentInfo != NULL)
                    {
                        SPtr<Instances::fl_system::ApplicationDomain> appDomain = contentInfo->applicationDomainGet();
                        if (appDomain)
                            spriteAvm->SetAppDomain(appDomain->GetAppDomain());
                    }
                }
                spriteAvm->ExecuteInitActionFrameTags(0);
                spriteChar->SetFOV(55.0f);
                if (!spriteAvm->HasAS3Obj())
                {
                    if (spriteAvm->CreateASInstanceNoCtor())
                    {
                        spriteAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry.mLoader);
                        spriteAvm->CallCtor(true);
                    }
                }
                ToAvmDisplayObjContainer(container)->AddChild(spriteChar);
                ResolveStickyVariables(spriteChar);
                spriteChar->ModifyOptimizedPlayListLocal<Sprite>();
            }
            bool spriteMade = (spriteChar.GetPtr() != NULL);
            if (spriteMade)
                DoActions();
            resultChar = spriteChar;
        }
        if (!protocolImage)
        {
            loadEntry.mLoader->QueueInitEvent(resultChar, loadEntry.NotifyLoadInitCInterface);
            loadEntry.mLoader->QueueCompleteEvent();
        }
        else
        {
            // a user protocol generates the events right away
            loadEntry.mLoader->ExecuteInitEvent(resultChar);
            if (loadEntry.NotifyLoadInitCInterface)
                loadEntry.NotifyLoadInitCInterface->InitEventCallback();
            loadEntry.mLoader->ExecuteCompleteEvent();
        }
    }

loadDone:;
}
}
}
}
}   // namespace f4m_1420c0320
