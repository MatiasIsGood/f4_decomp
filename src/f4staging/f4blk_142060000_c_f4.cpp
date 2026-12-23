// src/f4staging/f4blk_142060000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14206c200
namespace f4m_14206c200 {
// The virtual function tables of GFx::Resource and GFx::ImageResource; the shared symbols do not name them.
extern const void* const DAT_142eafc20[];
extern const void* const DAT_142eb02b0[];

namespace Scaleform {

// An object counted through virtual functions.
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef();
    virtual void Release();

    int RefCount;
};

// A counted pointer.
template <class T>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }

    T* pObject;
};

namespace Render {

class ImageBase : public RefCountVImpl {
};

// A renderer image.
class Image : public ImageBase {
public:
    virtual ~Image();

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

}

namespace GFx {

class ResourceLibBase;

// The base of loadable resources.  Its destructor puts its own table back, as the compiler would.
class __declspec(novtable) Resource {
public:
    virtual ~Resource() { *reinterpret_cast<const void* const**>(this) = DAT_142eafc20; }

    int RefCount;
    ResourceLibBase* pLib;
};

// What can release the key data of a resource.
class ResourceKeyInterface {
public:
    virtual void Unk00();
    virtual void AddRef(void* hdata);
    virtual void Release(void* hdata);
};

// The key a resource is found by in its library.
class ResourceKey {
public:
    ~ResourceKey()
    {
        if (pKeyInterface) {
            pKeyInterface->Release(hKeyData);
        }
    }

    ResourceKeyInterface* pKeyInterface;
    void* hKeyData;
};

// The image a resource holds inside itself, with what it was made from.
class __declspec(novtable) OwnedImage : public Render::Image {
public:
    Ptr<RefCountVImpl> pOwner;
    ResourceKey Key;
};

// An image kept as a resource; it either owns the image inside itself or refers to another one.
class __declspec(novtable) ImageResource : public Resource {
public:
    virtual ~ImageResource();

    Render::ImageBase* pImage;
    OwnedImage Delegate;
};

// src: PC_PDB_2019 0x14206c200
ImageResource::~ImageResource()
{
    *reinterpret_cast<const void* const**>(this) = DAT_142eb02b0;
    if (pImage && pImage != &Delegate) {
        pImage->Release();
    }
}

}
}
}   // namespace f4m_14206c200

// @f4 0x14206ccf0
namespace f4m_14206ccf0 {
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

class Multiname {
public:
    unsigned int Kind;
    unsigned int pad04;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;

    ~Multiname();
};

Multiname::~Multiname() {
}

}
}
}
}   // namespace f4m_14206ccf0
