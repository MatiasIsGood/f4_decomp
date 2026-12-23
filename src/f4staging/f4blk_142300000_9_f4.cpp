// src/f4staging/f4blk_142300000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142309b20
namespace f4m_142309b20 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void ReleaseOnFree(void* ptr);
    virtual void* Alloc(size_t size, const void* info);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();

    volatile int RefCount;
};

// Owning pointer: adopts a new object's reference and releases it at scope end.
template <class C>
class Ptr
{
public:
    explicit Ptr(C* object) : pObject(object) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

namespace Render {
class Font : public RefCountVImpl
{
};
}  // namespace Render

namespace GFx {

class FontProvider : public RefCountVImpl
{
public:
    virtual Render::Font* CreateFont(const char* pname, unsigned fontFlags);
};

class ResourceLib;

class Resource
{
public:
    virtual ~Resource();
    void Release();

    volatile int RefCount;
    ResourceLib* pLib;
};

class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* hdata);
        virtual void Release(void* hdata);
    };

    ResourceKey(KeyInterface* pki, void* hk);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKey);
    }

    KeyInterface* pKeyInterface;
    void* hKey;
};

class ResourceLib
{
public:
    enum ResolveState
    {
        RS_Unbound,
        RS_Available,
        RS_WaitingResolve,
        RS_NeedsResolve,
        RS_Error
    };

    class ResourceSlot : public RefCountVImpl
    {
    public:
        void Resolve(Resource* pres);
        void CancelResolve(const char* perrorMessage);
    };

    class BindHandle
    {
    public:
        BindHandle() : State(RS_Unbound), pResource(0) {}
        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        void ResolveResource(Resource* pres) { pSlot->Resolve(pres); }
        void CancelResolve(const char* perrorMessage) { pSlot->CancelResolve(perrorMessage); }
        Resource* WaitForResolve();

        ResolveState State;
        union
        {
            Resource* pResource;
            ResourceSlot* pSlot;
        };
    };
};

class ResourceWeakLib : public ResourceLib
{
public:
    ResolveState BindResourceKey(BindHandle* phandle, const ResourceKey& k);
};

// Key data of a system font resource: the font name, its flags and the provider that creates it.
class GFxSystemFontResourceKey : public RefCountVImpl
{
public:
    GFxSystemFontResourceKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

    static ResourceKey CreateKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

    const char* pFontName;
    unsigned FontFlags;
    FontProvider* pFontProvider;
};

class FontResource : public Resource
{
public:
    FontResource(Render::Font* pfont, const ResourceKey& key);

    static FontResource* CreateFontResource(const char* pname, unsigned fontFlags, FontProvider* pprovider,
                                            ResourceWeakLib* plib);

    Render::Font* pFont;
    void* pBinding;
    ResourceKey FontKey;
    unsigned short LowerCaseTop;
    unsigned short UpperCaseTop;
    unsigned HandlerArrayFlag;
};

}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;                          // Memory::pGlobalHeap
extern Scaleform::GFx::ResourceKey::KeyInterface DAT_1438725d8;      // system font key interface

namespace Scaleform {
namespace GFx {

inline ResourceKey GFxSystemFontResourceKey::CreateKey(const char* pname, unsigned fontFlags,
                                                       FontProvider* pfontProvider)
{
    Ptr<GFxSystemFontResourceKey> pdata(
        new (DAT_146577eb0->Alloc(sizeof(GFxSystemFontResourceKey), 0))
            GFxSystemFontResourceKey(pname, fontFlags, pfontProvider));
    return ResourceKey(&DAT_1438725d8, pdata.GetPtr());
}

// src: PC_PDB_2019 0x142309b20
// Finds or creates the shared resource for a system font, creating the font through the provider when the
// library has no resolved entry for it yet.
FontResource* FontResource::CreateFontResource(const char* pname, unsigned fontFlags, FontProvider* pprovider,
                                               ResourceWeakLib* plib)
{
    ResourceKey fontKey = GFxSystemFontResourceKey::CreateKey(pname, fontFlags, pprovider);
    ResourceLib::BindHandle bh;
    FontResource* pfontRes = 0;

    if (plib->BindResourceKey(&bh, fontKey) == ResourceLib::RS_NeedsResolve) {
        Ptr<Render::Font> pfont(pprovider->CreateFont(pname, fontFlags));
        if (pfont)
            pfontRes = new (DAT_146577eb0->Alloc(sizeof(FontResource), 0)) FontResource(pfont, fontKey);
        if (pfontRes)
            bh.ResolveResource(pfontRes);
        else
            bh.CancelResolve("");
    } else {
        pfontRes = static_cast<FontResource*>(bh.WaitForResolve());
    }
    return pfontRes;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142309b20
