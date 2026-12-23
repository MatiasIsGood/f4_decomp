// src/f4staging/f4blk_142140000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142143800
namespace f4m_142143800 {
// src: PC_PDB_2019 0x142143800
struct ID3D11Texture2D;

namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

namespace Scaleform { namespace Render {

template <class T> class Size
{
public:
    T Width, Height;
    Size(const Size& s) : Width(s.Width), Height(s.Height) {}
};

class ImageBase;
class TextureManagerLocks;

class Texture
{
public:
    static void* operator new(size_t size, const void* paddr, unsigned int statId)
    {
        return DAT_146577eb0->AllocAutoHeap(paddr, size, AllocInfo(statId));
    }
    static void operator delete(void*, const void*, unsigned int) {}
};

class TextureManager
{
public:
    virtual ~TextureManager();
protected:
    Texture* postCreateTexture(Texture* ptexture, unsigned int use);
};

namespace D3D1x {

class Texture : public Render::Texture
{
public:
    Texture(TextureManagerLocks* pmanagerLocks, ID3D11Texture2D* ptexture, Size<unsigned long> size, ImageBase* image);
    char data[0x80];
};

class TextureManager : public Render::TextureManager
{
public:
    virtual Render::Texture* CreateTexture(ID3D11Texture2D* pd3dtexture, Size<unsigned long> imgSize, ImageBase* image);
    char pad08[0x40];
    TextureManagerLocks* pLocks; // +0x48
};

Render::Texture* TextureManager::CreateTexture(ID3D11Texture2D* pd3dtexture, Size<unsigned long> imgSize, ImageBase* image)
{
    if (!pd3dtexture)
        return 0;
    Render::Texture* ptexture = new (this, 0x48) D3D1x::Texture(pLocks, pd3dtexture, imgSize, image);
    return postCreateTexture(ptexture, 0);
}

} } }
}   // namespace f4m_142143800
