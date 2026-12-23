// src/f4staging/f4blk_142310000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423111c0
namespace f4m_1423111c0 {
// Scaleform::GFx::TextureGlyphBinder::Visit  // src: PC_PDB_2019 0x1423111c0

namespace Scaleform {

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

    Ptr<C>& operator=(const Ptr<C>& aSrc) {
        if (aSrc.pObject)
            aSrc.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = aSrc.pObject;
        return *this;
    }

    __forceinline Ptr<C>& operator=(C* apObject) {
        if (apObject)
            apObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = apObject;
        return *this;
    }

    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

class Image {
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

struct TextureGlyph {
    void* pVTable;
    int RefCount;
    Ptr<Image> pImage;    // +0x10
    float UvBounds[4];    // +0x18
    float UvOrigin[2];    // +0x28
    unsigned int pad30[2];
    unsigned int BindIndex; // +0x38
};

}

namespace GFx {

class Resource {
public:
    enum ResourceType { RT_Image = 1 };

    virtual ~Resource();
    virtual void* GetKey(void* result);
    virtual unsigned int GetResourceTypeCode() const;

    void AddRef();
    void Release();

    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xFF00) >> 8); }

    int RefCount;
    void* pLib;
};

class ImageResource : public Resource {
public:
    Render::Image* GetImage() const { return pImage; }

    Render::Image* pImage; // +0x18
};

struct ResourceBindData {
    ResourceBindData() : pBinding(0) {}

    Ptr<Resource> pResource;
    struct ResourceBinding* pBinding;
};

struct ResourceBinding {
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;

    void GetResourceData(ResourceBindData* pdata, unsigned int index) const {
        if (Frozen && index < ResourceCount)
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }

    void* pHeap;
    volatile unsigned int ResourceCount;  // +0x08
    ResourceBindData* volatile pResources; // +0x10
    char ResourceLock[0x28];
    volatile bool Frozen;        // +0x40
};

class TextureGlyphVisitor {
public:
    virtual ~TextureGlyphVisitor();
    virtual void Visit(unsigned int, Render::TextureGlyph* ptextureGlyph) = 0;
};

class TextureGlyphBinder : public TextureGlyphVisitor {
public:
    virtual void Visit(unsigned int, Render::TextureGlyph* ptextureGlyph);

    ResourceBinding* ResBinding;
};

void TextureGlyphBinder::Visit(unsigned int, Render::TextureGlyph* ptextureGlyph)
{
    if (!ptextureGlyph->pImage.GetPtr() && ptextureGlyph->BindIndex != ~0u) {
        ResourceBindData rdata;
        ResBinding->GetResourceData(&rdata, ptextureGlyph->BindIndex);
        if (rdata.pResource.GetPtr()) {
            if (rdata.pResource.GetPtr()->GetResourceType() == Resource::RT_Image) {
                ImageResource* pimageRes = (ImageResource*)rdata.pResource.GetPtr();
                ptextureGlyph->pImage = pimageRes->GetImage();
                ptextureGlyph->BindIndex = ~0u;
            }
        }
    }
}

}
}
}   // namespace f4m_1423111c0
