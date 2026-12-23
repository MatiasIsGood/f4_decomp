// src/f4staging/f4blk_142140000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142144d50
namespace f4m_142144d50 {
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11View;
struct ID3D11SamplerState {
    virtual long QueryInterface(const struct _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

namespace Scaleform {
class Mutex {
public:
    void DoLock();
    void Unlock();
    class Locker {
        Mutex* pMutex;
    public:
        explicit Locker(Mutex* mutex) : pMutex(mutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T> struct List {
    ListNode<T> Root;
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(&Root); }
    T* GetFirst() const { return Root.pNext; }
};

namespace Render {
enum WrapMode { Wrap_Repeat, Wrap_Clamp, Wrap_Count };
enum SampleMode { Sample_Point, Sample_Linear, Sample_Count };

struct ImageFillMode {
    uint8_t Fill;
    ImageFillMode(WrapMode wrap, SampleMode sample)
        : Fill(uint8_t(wrap) | uint8_t(sample << 1)) {}
};

struct TextureManagerLocks {
    char storage[0x40];
    Mutex TextureMutex;
};

struct TextureRefCount {
    virtual ~TextureRefCount();
    unsigned RefCount;
};

class Texture : public TextureRefCount, public ListNode<Texture> {
public:
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void ImageLost();
    virtual void LoseManager();
};

class TextureManager {
protected:
    virtual ~TextureManager();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void ProcessQueues();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void processTextureKillList();

    char baseData[0x40];
    TextureManagerLocks* pLocks;
    char queueData[0x30];
    List<Texture> Textures;
    char otherLists[0x20];
};

namespace D3D1x {
class TextureManager : public Render::TextureManager {
public:
    void Reset();

private:
    ID3D11Device* pDevice;
    ID3D11DeviceContext* pDeviceContext;
    char mappedTextureAndKillLists[0x108];
    ID3D11SamplerState* SamplerStates[4];
    ID3D11SamplerState* CurrentSamplers[4];
    ID3D11View* CurrentTextures[4];
};

// src: PC_PDB_2019 0x142144d50
void TextureManager::Reset()
{
    Mutex::Locker lock(&pLocks->TextureMutex);
    while (!Textures.IsEmpty())
        Textures.GetFirst()->LoseManager();
    processTextureKillList();

    for (unsigned wrap = 0; wrap < Wrap_Count; ++wrap) {
        for (unsigned sample = 0; sample < Sample_Count; ++sample) {
            ImageFillMode mode(static_cast<WrapMode>(wrap), static_cast<SampleMode>(sample));
            if (SamplerStates[mode.Fill])
                SamplerStates[mode.Fill]->Release();
        }
    }
    memset(SamplerStates, 0, sizeof(SamplerStates));
    pDevice = nullptr;
}
}
}
}
}   // namespace f4m_142144d50
