// src/f4staging/f4blk_141ba0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141ba4850
namespace f4m_141ba4850 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    void MakeIdentity();

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiBound();

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

extern NiBound DAT_145c08f50;

inline NiBound::NiBound() : m_kCenter(DAT_145c08f50.m_kCenter), m_fRadius(DAT_145c08f50.m_fRadius)
{
    m_iRadiusAsInt = DAT_145c08f50.m_iRadiusAsInt;
}

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
protected:
    NiObjectNET();

    void* m_kName;
    void* m_spControllers;
    void* m_pExtra;
};

class NiNode;
class NiCollisionObject;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : m_uFlags(0) {}

    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    bool GetBit(T uMask) const
    {
        return (m_uFlags & uMask) != 0;
    }

    bool GetBitAt(T uPos) const
    {
        return ((m_uFlags >> uPos) & 1) != 0;
    }

    T m_uFlags;
};

class NiAVObject : public NiObjectNET
{
public:
    enum
    {
        APP_CULLED_MASK = 0x1,
        SELECTIVE_UPDATE_MASK = 0x2,
        SELECTIVE_UPDATE_TRANSFORMS_MASK = 0x4,
        SELECTIVE_UPDATE_CONTROLLER_MASK = 0x8,
        SELECTIVE_UPDATE_RIGID_MASK = 0x10,
        NEEDS_UPDATE_MASK = 0x20000000
    };

protected:
    NiAVObject();

    void SetAppCulled(bool bAppCulled);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
    friend class NiAVObject;
};

inline void NiAVObject::SetAppCulled(bool bAppCulled)
{
    if (m_uFlags.GetBit(APP_CULLED_MASK) != bAppCulled)
    {
        m_uFlags.SetBit(bAppCulled, APP_CULLED_MASK);
        m_uFlags.SetBit(true, NEEDS_UPDATE_MASK);
        NiAVObject* pkParent = m_pkParent;
        while (pkParent && !pkParent->m_uFlags.GetBitAt(29))
        {
            pkParent->m_uFlags.SetBit(true, NEEDS_UPDATE_MASK);
            pkParent = pkParent->m_pkParent;
        }
    }
}

// src: PC_PDB_2019 0x141ba4850
NiAVObject::NiAVObject() : m_pkParent(0), uiUserData(0), fFadeAmount(1.0f), eMultType(0), cMeshLODFadingLevel(0), ucCurrentMeshLODLevel(0), ucPreviousMeshLODLevel(0)
{
    SetAppCulled(false);
    m_kLocal.MakeIdentity();
    m_kWorld.MakeIdentity();
    m_kPreviousWorld.MakeIdentity();
    m_uFlags.SetBit(true, SELECTIVE_UPDATE_MASK);
    m_uFlags.SetBit(true, SELECTIVE_UPDATE_TRANSFORMS_MASK);
    m_uFlags.SetBit(true, SELECTIVE_UPDATE_CONTROLLER_MASK);
    m_uFlags.SetBit(false, SELECTIVE_UPDATE_RIGID_MASK);
}
}   // namespace f4m_141ba4850

// @f4 0x141ba4b90
namespace f4m_141ba4b90 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// Thread flag at TLS offset 0xae4: texture degrading is allowed on this thread (meaning inferred from its use here).
extern __declspec(thread) bool DAT_146a8cae4;

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

namespace BSResource
{
    class Stream;
}

namespace BSGraphics
{
    class Texture;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory);

protected:
    NiObject();
};

class NiTexture;

// Abstract renderer resource interface; the game's instance is a BSShaderResourceManager. Only one slot is used here.
class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void UnknownVirtual08() = 0; virtual void UnknownVirtual10() = 0; virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0; virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0; virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0; virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0; virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0; virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0; virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0; virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0;
    // Builds the renderer texture from the texture's stream (meaning read from the BSShaderResourceManager override).
    virtual void UnknownVirtualD0(NiTexture* apTexture) = 0;
};

// The renderer resource manager; BSShaderSDM::InitSDM sets it. Real name unknown.
extern IRendererResourceManager* DAT_145c08f08;

class NiTexture : public NiObject
{
public:
    // src: PC_PDB_2019 0x141ba5670 (constructor; inlined here)
    NiTexture()
        : uiFlags(0x400), pRendererTexture(0), DesiredDegradeLevel(0), SavedDegradeLevel(0), m_bIsDDX(true), m_bIsSRGB(true)
    {
        AddTextureToList();
    }
    virtual ~NiTexture();

    static NiTexture* Create(const BSFixedString& kFileName, bool, bool aAllowDegrade);

protected:
    void AddTextureToList();

public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};

// src: PC_PDB_2019 0x141ba4b90
NiTexture* NiTexture::Create(const BSFixedString& kFileName, bool, bool aAllowDegrade)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(42), false, 0, 0);

    NiTexture* pTexture = new NiTexture;

    if (aAllowDegrade && DAT_146a8cae4)
        pTexture->uiFlags |= 0x40;
    else
        pTexture->uiFlags &= ~0x40;

    const char* pExtension = 0;
    const char* pName = kFileName.QString();
    int iChar;
    while ((iChar = *pName++) != 0)
    {
        if (iChar == '.')
            pExtension = pName;
    }
    pTexture->m_bIsDDX = pExtension && _stricmp(pExtension, "ddx") == 0;

    pTexture->m_kName = kFileName;
    DAT_145c08f08->UnknownVirtualD0(pTexture);
    pTexture->uiFlags &= ~0x400;
    return pTexture;
}
}   // namespace f4m_141ba4b90

// @f4 0x141ba4e70
namespace f4m_141ba4e70 {
namespace BSResource {
class Stream;
}

namespace BSGraphics {
class Texture;
}

// src: PC_PDB_2019 stream pointer layout and assignment signature.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer const& operator=(BSTSmartPointer const& other);

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> ResourceStreamPtr;

// src: PC_PDB_2019 constructor, destructor and assignment signatures.
class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(char const* text);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const& other);

private:
    char const* pData; // src: reasoned name for the interned string pointer.
};

extern char DAT_1438cc980[];
extern char const DAT_142e1541c[];
extern unsigned int DAT_1438cce00;
extern __declspec(thread) bool DAT_146a8cae4;
void FUN_141b0f450(char* buffer, unsigned int* initFence);

// src: PC_PDB_2019 base layout and constructor signature.
class NiObject : public NiRefObject {
protected:
    NiObject();
};

// src: reasoned name for restoring the allocation context on scope exit.
class ScopedAllocationContext {
public:
    explicit ScopedAllocationContext(unsigned int context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedAllocationContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    unsigned int previousContext;
};

class NiTexture;

// src: RTTI. The texture initializer is in the renderer resource manager's virtual dispatch table.
class IRendererResourceManager {
public:
    typedef void (*TextureInitializer)(IRendererResourceManager*, NiTexture*);
    enum { kInitializeTexture = 26 }; // src: reasoned name for the texture initialization slot.

    TextureInitializer const* virtualFunctions; // src: reasoned name for the dispatch table.
};
extern IRendererResourceManager* DAT_145c08f08;

// src: PC_PDB_2019 class layout and member names.
class NiTexture : public NiObject {
public:
    static NiTexture* Create(ResourceStreamPtr const& arspStream, char const* apFileName,
                             bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
    }

    virtual ~NiTexture();

protected:
    void AddTextureToList();

private:
    enum {
        kAllowDegrade = 0x40, // src: reasoned name for the degradation permission flag.
        kInitializing = 0x400 // src: reasoned name for the flag cleared after renderer initialization.
    };

    NiTexture() : uiFlags(kInitializing)
    {
        m_bIsDDX = true;
        m_bIsSRGB = true;
        pRendererTexture = nullptr;
        DesiredDegradeLevel = 0;
        SavedDegradeLevel = 0;
        AddTextureToList();
    }

    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    ResourceStreamPtr spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};

// src: PC_PDB_2019 0x141ba4e70
NiTexture* NiTexture::Create(ResourceStreamPtr const& arspStream, char const* apFileName,
                             bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade)
{
    ScopedAllocationContext allocationContext(42);

    NiTexture* texture = new NiTexture;
    if (arspStream.get())
        texture->spStream = arspStream;
    texture->m_bIsSRGB = abIsSRGB;

    if (aAllowDegrade && DAT_146a8cae4)
        texture->uiFlags |= kAllowDegrade;
    else
        texture->uiFlags &= ~kAllowDegrade;

    if (apFileName) {
        BSFixedString kFileName(apFileName);
        char const* extension = nullptr; // src: reasoned name for the suffix after the last dot.
        int character = *apFileName;
        while (character) {
            ++apFileName;
            if (character == '.')
                extension = apFileName;
            character = *apFileName;
        }
        texture->m_bIsDDX = extension && _stricmp(extension, DAT_142e1541c) == 0;
        texture->m_kName = kFileName;
    } else if (abIsDDXHint) {
        texture->m_bIsDDX = abIsDDXHint;
    }

    DAT_145c08f08->virtualFunctions[IRendererResourceManager::kInitializeTexture](DAT_145c08f08, texture);
    texture->uiFlags &= ~kInitializing;
    return texture;
}
}   // namespace f4m_141ba4e70
