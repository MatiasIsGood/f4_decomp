// src/f4staging/f4blk_142130000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14213b770
namespace f4m_14213b770 {
struct CriticalSectionData
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSectionData* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSectionData* section);

namespace Scaleform
{
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CriticalSectionData cs;
    };

    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class ListNode
    {
    public:
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = pNext = reinterpret_cast<T*>(~static_cast<uintptr_t>(0));
        }

        T* pPrev;  // +0x10 in the texture
        T* pNext;  // +0x18 in the texture
    };

    namespace Render
    {
        class TextureManager;
        class MappedTextureBase;
        class TextureFormat;

        class TextureManagerLocks
        {
        public:
            virtual ~TextureManagerLocks();

            volatile int RefCount;           // +0x08
            TextureManager* pManager;        // +0x10
            Lock TextureMutex;               // +0x18
        };

        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual void VSlot11();
            virtual void VSlot12();
            virtual void VSlot13();
            virtual void VSlot14();
            virtual void VSlot15();
            virtual void VSlot16();
            virtual void VSlot17();
            virtual void VSlot18();
            virtual void VSlot19();
            virtual void VSlot20();
            virtual void VSlot21();
            virtual void VSlot22();
            virtual void VSlot23();
            virtual void TextureLost(unsigned int reason);
        };

        class TextureRefCount
        {
        public:
            virtual ~TextureRefCount();

            volatile int RefCount;  // +0x08
        };

        class Texture : public TextureRefCount, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending,
                State_InitFailed,
                State_Valid,
                State_Dead,
                State_Lost
            };

            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual void ReleaseHWTextures(bool staging);
            virtual void LoseManager();

            Ptr<TextureManagerLocks> pManagerLocks;  // +0x20
            ImageBase* pImage;                       // +0x28
            uint32_t ImgWidth;                       // +0x30
            uint32_t ImgHeight;                      // +0x34
            CreateState State;                       // +0x38
            uint8_t MipLevels;                       // +0x3c
            uint8_t TextureCount;                    // +0x3d
            uint16_t Use;                            // +0x3e
            uint8_t TextureFlags;                    // +0x40
            MappedTextureBase* pMap;                 // +0x48
            const TextureFormat* pFormat;            // +0x50
            unsigned long textureID;                 // +0x58
        };

        // src: PC_PDB_2019 0x14213b770
        void Texture::LoseManager()
        {
            Lock::Locker lock(&pManagerLocks->TextureMutex);
            RemoveNode();
            pPrev = 0;
            pNext = 0;
            ReleaseHWTextures(true);
            State = State_Lost;
            pFormat = 0;
            ImageBase* image = pImage;
            if (image)
            {
                pImage = 0;
                image->TextureLost(0);
            }
        }
    }
}
}   // namespace f4m_14213b770

// @f4 0x14213b810
namespace f4m_14213b810 {
namespace Scaleform {

class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }

        Lock* pLock;
    };

    CRITICAL_SECTION cs;
};

template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render {

class TextureManager;

class TextureManagerLocks {
public:
    virtual ~TextureManagerLocks();

    int RefCount;
    TextureManager* pManager;
    Lock TextureMutex;
};

class ImageBase {
public:
    // Image type 6 is the drawable image (the only type whose texture data is unmapped here).
    enum ImageType {
        Type_DrawableImage = 6,
    };
    enum TextureLossReason {
        TLR_ManagerDestroyed = 0,
        TLR_DeviceLost = 1,
    };

    virtual ~ImageBase();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual ImageType GetImageType() const;
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void TextureLost(TextureLossReason reason);
};

class DrawableImage : public ImageBase {
protected:
    void unmapTextureRT();

    friend class Texture;
};

class MappedTextureBase;

class Texture {
public:
    enum CreateState {
        State_Lost = 3,
    };

    virtual ~Texture();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void ReleaseHWTextures(bool staging);
    virtual void LoseTextureData();

    int RefCount;
    Texture* pPrev;
    Texture* pNext;
    Ptr<TextureManagerLocks> pManagerLocks;
    ImageBase* pImage;
    unsigned long ImgSizeWidth;
    unsigned long ImgSizeHeight;
    CreateState State;
    unsigned char MipLevels;
    unsigned char TextureCount;
    unsigned short Use;
    unsigned char TextureFlags;
    MappedTextureBase* pMap;
};

// src: PC_PDB_2019 0x14213b810
void Texture::LoseTextureData() {
    if (pImage && pImage->GetImageType() == ImageBase::Type_DrawableImage) {
        static_cast<DrawableImage*>(pImage)->unmapTextureRT();
    }

    Lock::Locker lock(&pManagerLocks->TextureMutex);
    ReleaseHWTextures(false);
    State = State_Lost;
    if (pImage) {
        pImage->TextureLost(ImageBase::TLR_DeviceLost);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213b810
