// src/f4staging/f4blk_142120000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x14212e1a0
namespace f4m_14212e1a0 {
namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SInt64;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const void* pinfo);
        virtual void VirtualSlot11();
        virtual void Free(void* pmemory);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        String();
        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            GetData()->Release();
        }

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        const char* ToCStr() const
        {
            return GetData()->Data;
        }

        UPInt HeapTypeData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    namespace GFx
    {
        class LoaderImpl;
        class StateBag;
        class MovieDefBindStates;
        class ImageCreator;

        class FileOpener
        {
        public:
            virtual ~FileOpener();
            virtual void OpenFile();
            virtual SInt64 GetFileModifyTime(const char* purl);
        };

        class MovieDefBindStates
        {
        public:
            void* pVtable;
            volatile int RefCount;
            FileOpener* pFileOpener;
        };

        class ResourceKey
        {
        public:
            class KeyInterface
            {
            public:
                virtual void AddRef(const void* hdata);
                virtual void Unused08();
                virtual void Release(const void* hdata);
            };

            ~ResourceKey()
            {
                if (pKeyInterface)
                    pKeyInterface->Release(hKey);
            }

            KeyInterface* pKeyInterface;
            const void* hKey;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceWeakLib
        {
        public:
            Resource* GetResource(const ResourceKey& key);
        };

        class MovieDataDef
        {
        public:
            static ResourceKey CreateMovieFileKey(const char* pfilename, SInt64 modifyTime,
                                                  FileOpener* pfileOpener, ImageCreator* pimageCreator);
        };

        struct URLBuilder
        {
            enum LocationUse
            {
                File_Regular = 0
            };

            struct LocationInfo
            {
                LocationUse Use;
                String FileName;
                String ParentPath;

                LocationInfo(LocationUse use, const String& filename, const String& path)
                    : Use(use), FileName(filename), ParentPath(path)
                {
                }
            };
        };

        class LoadStates : public RefCountVImpl
        {
        public:
            static void* operator new(UPInt size)
            {
                return DAT_146577eb0->Alloc(size, 0);
            }
            static void operator delete(void* pmemory)
            {
                DAT_146577eb0->Free(pmemory);
            }

            LoadStates(LoaderImpl* ploader, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            void BuildURL(String* pdest, const URLBuilder::LocationInfo& loc) const;
            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const;

            FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
            ResourceWeakLib* GetLib() const { return pWeakResourceLib; }

            MovieDefBindStates* pBindStates;
            void* pLoaderImpl;
            void* pLog;
            void* pParseControl;
            void* pProgressHandler;
            void* pTaskManager;
            void* pJpegSupport;
            void* pZlibSupport;
            void* pLzmaSupport;
            ResourceWeakLib* pWeakResourceLib;
            void* pPNGSupport;
            void* pAS2Support;
            void* pAS3Support;
            void* pImageFileHandlerRegistry;
            void* pRelativePath;
            bool ThreadedLoading;
        };

        template <class C>
        class Ptr
        {
        public:
            Ptr(C& robj) : pObject(&robj) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }
            C* operator->() const { return pObject; }

            C* pObject;
        };

        class LoaderImpl
        {
        public:
            bool IsMovieLoaded(const char* pfilename, unsigned int loadConstants);
        };

        // src: PC_PDB_2019 0x14212e1a0
        bool LoaderImpl::IsMovieLoaded(const char* pfilename, unsigned int loadConstants)
        {
            Ptr<LoadStates> pls = *new LoadStates(this);
            SInt64 modifyTime = 0;
            if (!pls->GetLib())
                return false;
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename, "");
                String fileName;
                pls->BuildURL(&fileName, loc);

                ImageCreator* pimageCreator = pls->GetLoadTimeImageCreator(loadConstants);
                FileOpener* pfileOpener = pls->GetFileOpener();
                if (pfileOpener)
                    modifyTime = pfileOpener->GetFileModifyTime(fileName.ToCStr());

                Resource* pres;
                {
                    ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName.ToCStr(), modifyTime,
                                                                               pfileOpener, pimageCreator);
                    pres = pls->GetLib()->GetResource(fileDataKey);
                }
                bool loaded = pres != 0;
                if (pres)
                    pres->Release();
                return loaded;
            }
        }
    }
}
}   // namespace f4m_14212e1a0

// @f4 0x14212e3c0
namespace f4m_14212e3c0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14212e3c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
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
};
class RefCountImpl : public RefCountImplCore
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
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
inline int __cdecl SFtolower(int c)
{
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}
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
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    ~String()
    {
        GetData()->Release();
    }
    operator const char*() const        { return GetData()->Data; }
    UPInt       GetLength() const;
    String   Substring(UPInt start, UPInt end) const;
    String   ToLower() const;
    bool        operator == (const char* str) const
    {
        return SFstrcmp(GetData()->Data, str) == 0;
    }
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
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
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
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
public:
    static bool IsProtocolImage(const String& url, bool *bilinear = 0, bool* sync = 0);
};
}}
namespace Scaleform { namespace GFx {
bool LoaderImpl::IsProtocolImage(const String& url, bool *bilinear, bool* sync)
{
    if (url.GetLength() > 6)
    {
        int firstChar = SFtolower(url[0]);
        if (firstChar == 'i' || firstChar == 's')
        {
            int idx = 0;
            if (firstChar == 's')
                idx = 1;
            String urlLowerCase = url.ToLower();
            if (urlLowerCase.Substring(0+idx, 6+idx) == "img://")
            {
                if (bilinear)
                    *bilinear = true;
                if (sync)
                    *sync = (idx != 0);
                return true;
            }
            if (urlLowerCase.Substring(0+idx, 8+idx) == "imgps://")
            {
                if (bilinear)
                    *bilinear = false;
                if (sync)
                    *sync = (idx != 0);
                return true;
            }
        }
    }
    return false;
}
}}
}   // namespace f4m_14212e3c0

// @f4 0x14212e5d0
namespace f4m_14212e5d0 {
namespace Scaleform {

class MemoryHeap;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

// A reference-holding pointer.
template <class C>
class Ptr {
public:
    Ptr(const Ptr& src) : pObject(src.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
};

class Log {
public:
    void LogMessage(const char* pfmt, ...);
    void LogError(const char* pfmt, ...);
};

namespace Render {

class ImageSource;
class TextureManager;
class ImageUpdateSync;

enum ImageFileFormat { ImageFile_Unopened, ImageFile_Unknown };

// The arguments of image creation.
struct ImageCreateArgs {
    ImageCreateArgs() : Format(0), pHeap(0), pManager(0), pUpdateSync(0), Use(0) {}

    int Format;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    unsigned Use;
};

class ImageFileReader {
public:
    virtual ~ImageFileReader();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual ImageSource* ReadImageSource(File* file, const ImageCreateArgs& args);
};

class ImageFileHandlerRegistry {
public:
    ImageFileReader* GetReader(ImageFileFormat format);

    void* readers[4];
};

} // namespace Render

namespace GFx {

class State : public RefCountVImpl {
public:
    int SType;
};

class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry {};

namespace FileTypeConstants {
enum FileFormatType { File_Unopened, File_Unknown };
}

class Resource {
public:
    enum ResourceUse { Use_None };
};

class LoadStates {
public:
    void* vtable;
    int RefCount;
    void* pBindStates;
    void* pLog;
    void* pParseControl;
    void* pProgressHandler;
    void* pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
};

class LoaderImpl {
public:
    static Render::ImageFileFormat FileFormat2RenderImageFile(FileTypeConstants::FileFormatType format);
    static Render::ImageSource* LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                 LoadStates* pls, Log* plog, MemoryHeap* pimageHeap);
};

} // namespace GFx
} // namespace Scaleform

// Error messages: no reader for the file's format, and no image file handler registry installed.
extern const char DAT_142eba2a8[];
extern const char DAT_142eba260[];

namespace Scaleform {
namespace GFx {

// Loads an image file of a built-in format through the installed image file readers.  src: PC_PDB_2019 0x14212e5d0
Render::ImageSource* LoaderImpl::LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                  LoadStates* pls, Log* plog, MemoryHeap* pimageHeap)
{
    Render::ImageSource* pimageSource = 0;
    const char* pfilePath = pfile->GetFilePath();
    Render::ImageFileFormat ff = FileFormat2RenderImageFile(format);
    if (ff == Render::ImageFile_Unknown) {
        if (plog)
            plog->LogMessage("Default image loader failed to load '%s'", pfilePath);
        return 0;
    }
    Ptr<ImageFileHandlerRegistry> pregistry = pls->pImageFileHandlerRegistry;
    if (pregistry) {
        Render::ImageFileReader* preader = pregistry->GetReader(ff);
        if (!preader) {
            if (plog)
                plog->LogError(DAT_142eba2a8, pfilePath);
        } else {
            Render::ImageCreateArgs args;
            args.pHeap = pimageHeap;
            pimageSource = preader->ReadImageSource(pfile, args);
        }
    } else if (plog) {
        plog->LogError(DAT_142eba260);
    }
    return pimageSource;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14212e5d0
