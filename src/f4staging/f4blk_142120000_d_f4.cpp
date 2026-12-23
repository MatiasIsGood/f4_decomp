// src/f4staging/f4blk_142120000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14212d410
namespace f4m_14212d410 {
namespace Scaleform
{
// src: RTTI and observed reference management.
class RefCountVImpl
{
public:
    void Release();
};

template <class T>
class Ptr
{
public:
    explicit Ptr(T* object) : pObject(object) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

// src: Reasoned declarations from the file interface.
class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual int64_t LTell();
    virtual int GetLength();
};

struct AllocInfo;
class Log;

// src: RTTI and the allocator overloads.
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
};

extern "C" Log* FUN_1421afab0();

namespace Render
{
// src: Reasoned reference operations on the image source.
class ImageSource
{
public:
    virtual ~ImageSource();
    virtual void AddRef();
    virtual void Release();
};
}

namespace GFx
{
class LoadStates;
class State;
class ImageCreator : public RefCountVImpl {};

// src: Symbols for the log lookup and its fallback.
class LogState
{
public:
    Log* GetLog() const
    {
        Log* log = pLog;
        if (!log)
            log = FUN_1421afab0();
        return log;
    }

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Log* pLog;
};

// src: Reasoned partial resource library layout.
class ResourceWeakLib
{
public:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    MemoryHeap* pImageHeap;
};

// src: Symbols for the load state and observed resource library access.
class LoadStates
{
public:
    Log* GetLog() const
    {
        return pLog ? pLog->GetLog() : nullptr;
    }

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LogState> pLog;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<ResourceWeakLib> pWeakResourceLib;
};

// src: Symbols for the image loader and resource methods.
class FileTypeConstants
{
public:
    enum FileFormatType {};
};

class Resource
{
public:
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    void Release();
};

class ImageResource : public Resource
{
public:

};

extern "C" ImageResource* FUN_14212a500(void* memory, Render::ImageSource* source,
                                       Resource::ResourceUse use);

class LoaderImpl
{
public:
    static Render::ImageSource* LoadBuiltinImage(File* file, FileTypeConstants::FileFormatType format,
                                                  Resource::ResourceUse use, LoadStates* states,
                                                  Log* log, MemoryHeap* heap);
};

// src: Symbols for StateBag::GetImageCreator and the state lookup.
class StateBag
{
public:
    enum StateType
    {
        State_ImageCreator = 14
    };

    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(StateType type, State* state);
    virtual State* GetStateAddRef(StateType type) const;

    ImageCreator* GetImageCreatorAddRef() const
    {
        return reinterpret_cast<ImageCreator*>(GetStateAddRef(State_ImageCreator));
    }
};

// src: Symbols for the movie data and binding methods.
class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        enum BindState
        {
            BindState_Error = 4,
            BindState_Finished = 0x302
        };

        void SetBindState(unsigned state);
        void UpdateBindingFrame(unsigned frame, unsigned long bytes);
    };

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    StateBag StateBagImpl;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<BindTaskData> pBindData;
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool InitImageFileMovieDef(unsigned length, ImageResource* image,
                                   ImageCreator* imageCreator, Log* log, bool bindImage);

        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned long FileLength;
    };

    virtual ~MovieDataDef();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual void UnresolvedVirtual09();
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual unsigned GetLoadingFrame() const;

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LoadTaskData> pData;
};

// src: Task layout and inherited load state.
class LoaderTask
{
public:
    virtual void Execute() = 0;

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LoadStates> pLoadStates;
};

class MovieImageLoadTask : public LoaderTask
{
public:
    virtual void Execute();

private:
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;
};

// src: PC_PDB_2019 0x14212d410
void MovieImageLoadTask::Execute()
{
    MemoryHeap* imageHeap = pLoadStates->pWeakResourceLib->pImageHeap;
    Log* log = pLoadStates->GetLog();
    Render::ImageSource* imageSource = LoaderImpl::LoadBuiltinImage(
        pImageFile, ImageFormat, Resource::Use_Bitmap, pLoadStates, log, imageHeap);
    if (imageSource)
    {
        const size_t imageResourceSize = 104;  // src: ImageResource heap allocation size.
        void* memory = imageHeap->Alloc(imageResourceSize);
        pImageRes.Pick(memory ? FUN_14212a500(memory, imageSource, Resource::Use_Bitmap) : nullptr);
    }

    if (pImageRes)
    {
        bool initialized;
        {
            File* imageFile = pImageFile;
            Log* bindLog = pLoadStates->GetLog();
            Ptr<ImageCreator> creator(pDefImpl->StateBagImpl.GetImageCreatorAddRef());
            ImageResource* resource = pImageRes;
            MovieDataDef* definition = pDef;
            unsigned length = imageFile->GetLength();
            initialized = definition->pData->InitImageFileMovieDef(length, resource, creator,
                                                                 bindLog, true);
        }

        if (initialized)
        {
            const unsigned long fileLength = pDef->pData->FileLength;
            pDefImpl->pBindData->UpdateBindingFrame(pDef->GetLoadingFrame(), fileLength);
            pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Finished);
        }
        else
        {
            pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Error);
            pImageRes.Pick(nullptr);
        }
    }
    else
    {
        pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Error);
    }

    if (imageSource)
        imageSource->Release();
}
}
}
}   // namespace f4m_14212d410

// @f4 0x14212d690
namespace f4m_14212d690 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* p);
};
}

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;
void FUN_14210ec90(void*);

namespace Scaleform {
class String
{
public:
    struct NoCaseHashFunctor;
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                DAT_146577eb0->Free(this);
            }
        }
        unsigned __int64 Size;
        long RefCount;
    };
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    unsigned __int64 HeapTypeBits;
};

class StringLH : public String
{
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            FUN_14210ec90(pObject);
        }
    }
    C* pObject;
};

namespace GFx {
class LoaderImpl
{
public:
    class HttpFileCache;
};
}

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF;
    StringLH First;
    C Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    void Free();
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<Ptr<GFx::LoaderImpl::HttpFileCache>, String::NoCaseHashFunctor> HttpFileCacheNode;

// src: PC_PDB_2019 0x14212d690
template <>
void HashsetCachedNodeEntry<HttpFileCacheNode, HttpFileCacheNode::NodeHashF>::Free()
{
    Value.~HttpFileCacheNode();
    NextInChain = -2;
}
}
}   // namespace f4m_14212d690
