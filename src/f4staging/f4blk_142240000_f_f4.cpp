// src/f4staging/f4blk_142240000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14224f610
namespace f4m_14224f610 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

}}}


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
class MovieClip
{
public:
    class FrameScript
    {
    public:
        struct Descr
        {
            Value Method;       // 0x00
            uint32_t Frame;     // 0x20
        };
    };
};
}}}}}

namespace Scaleform {

template <class T>
class ConstructorCPP
{
public:
    static void Construct(void* p, const T& source);
};

typedef GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr Descr_14224f610;

// src: PC_PDB_2019 0x14224f610
template <class T>
void ConstructorCPP<T>::Construct(void* p, const T& source)
{
    new (p) T(source);
}

template class ConstructorCPP<Descr_14224f610>;

}
}   // namespace f4m_14224f610

// @f4 0x14224fe60
namespace f4m_14224fe60 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* p);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    C* pObject;
};

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        long RefCount;

        void Release()
        {
            if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
                DAT_146577eb0->Free(this);
        }
    };

    String(const char* pdata);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return (DataDesc*)((unsigned __int64)pData & ~(unsigned __int64)3); }

    DataDesc* pData;
};

class RefCountVImpl
{
public:
    void Release();

    void* pVTable;
    long RefCount;
};

class Log : public RefCountVImpl
{
public:
    void LogWarning(const char* pfmt, ...);
};

namespace Render
{
class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
};
}

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class Resource
{
public:
    enum ResourceType
    {
        RT_Image = 1
    };

    virtual ~Resource();
    virtual void GetKey();
    virtual unsigned GetResourceTypeCode() const;

    void AddRef();
    void Release();
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xFF00) >> 8); }

    long RefCount;
    void* pLib;
};

class ImageResource : public Resource
{
public:
    Render::ImageBase* GetImage() const { return pImage; }

    Render::ImageBase* pImage;
};

class MovieDefImpl : public Resource
{
};

class ResourceBinding
{
public:
    MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }

    char Pad00[0x48];
    MovieDefImpl* pOwnerDefImpl;
};

struct ResourceBindData
{
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;

    ResourceBindData() : pBinding(0) {}
};

class StateBag
{
public:
    Ptr<Log> GetLog() const;

    void* pImpl;
};

class MovieImplHead
{
public:
    char Pad00[0x10];
};

class MovieImpl : public MovieImplHead, public StateBag
{
public:
    bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* presBindData, const String& symbol);
    __forceinline Log* GetLog() const { return StateBag::GetLog().GetPtr(); }
};

namespace AS3
{
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    char Pad00[0x10];
    MovieImpl* pMovieImpl;
};

namespace Instances { namespace fl { class Object; } }

class ASVM
{
public:
    MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;
    MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
    __forceinline Log* GetLog() const { return GetMovieImpl()->GetLog(); }

    char Pad00[0x2d0];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    enum QNameFormat
    {
        qnfWithColons,
        qnfWithDot
    };

    virtual ~Traits();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual ASString GetQualifiedName(QNameFormat f) const;

    bool IsUserDefined() const { return ((Flags >> 4) & 1) != 0; }
    ASVM& GetVM() const { return *pVM; }

    char Pad08[0x68];
    unsigned short Flags;
    char Pad72[0xe];
    ASVM* pVM;
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    const Traits& GetTraits() const { return *pTraits; }
    ASVM& GetVM() const { return GetTraits().GetVM(); }

    char Pad00[0x28];
    Traits* pTraits;
    char Pad30[0x10];
};
}

namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    bool CreateLibraryObject(ImageResource* imgRes, MovieDefImpl* defImpl);

    Ptr<ImageResource> pImageResource;
    Ptr<Render::ImageBase> pImage;
    Ptr<MovieDefImpl> pDefImpl;
    unsigned Width;
    unsigned Height;
    bool Transparent;
    unsigned ClearColor;
};

// src: PC_PDB_2019 0x14224fe60
bool BitmapData::CreateLibraryObject(ImageResource* imgRes, MovieDefImpl* defImpl)
{
    if (imgRes)
    {
        pImageResource = imgRes;
        pImage = imgRes->GetImage();
        pDefImpl = defImpl;
        return false;
    }

    ASVM& asvm = GetVM();
    MovieDefImpl* pdefImpl = asvm.GetResourceMovieDef(this);
    if (pdefImpl && GetTraits().IsUserDefined())
    {
        ASString className = GetTraits().GetQualifiedName(Traits::qnfWithDot);
        ResourceBindData resBindData;
        if (!asvm.GetMovieImpl()->FindExportedResource(pdefImpl, &resBindData, className.ToCStr()))
        {
            MovieRoot* proot = asvm.pMovieRoot;
            if (proot->GetMovieImpl()->GetLog())
                proot->GetMovieImpl()->GetLog()->LogWarning("Attaching a bitmap with class '%s' failed", className.ToCStr());
            return false;
        }
        else if (resBindData.pResource)
        {
            if (resBindData.pResource->GetResourceType() == Resource::RT_Image)
            {
                ImageResource* pimageRes = static_cast<ImageResource*>(resBindData.pResource.GetPtr());
                pImageResource = pimageRes;
                pImage = pimageRes->GetImage();
                if (resBindData.pBinding)
                    pDefImpl = resBindData.pBinding->GetOwnerDefImpl();
                else
                    pDefImpl = pdefImpl;
            }
        }
    }
    return false;
}
}
}
}
}
}
}   // namespace f4m_14224fe60
