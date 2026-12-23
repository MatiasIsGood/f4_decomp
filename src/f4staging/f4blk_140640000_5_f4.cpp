// src/f4staging/f4blk_140640000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1406459c0
namespace f4m_1406459c0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;  // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSGeometry : public NiRefObject
{
};

class NiTexture : public NiRefObject
{
};

class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) : r(fR), g(fG), b(fB) {}

    float r;
    float g;
    float b;
};

namespace BSResource
{
    // Stand-in for the texture-database handle type (one entry pointer).
    class TextureHandle
    {
    public:
        TextureHandle() : pEntry(0) {}

        void* pEntry;
    };
}

class NiNode;

class SkyObject
{
public:
    SkyObject();
    virtual ~SkyObject();

    NiPointer<NiNode>* pRootStandIn;  // +0x08
};

class Clouds : public SkyObject
{
public:
    Clouds();
    virtual ~Clouds();

    void ClearTransTextures();

    NiPointer<BSGeometry> spClouds[32];                 // +0x010
    BSResource::TextureHandle hTransTexture[32];        // +0x110
    NiPointer<NiTexture> spTransTexture[32];            // +0x210
    NiColor pColors[32];                                // +0x310
    float fAlpha[32];                                   // +0x490
    uint16_t usNumLayers;                               // +0x510
    bool bForceUpdate;                                  // +0x512
};

// src: PC_PDB_2019 0x1406459c0
Clouds::Clouds()
{
    usNumLayers = 0;
    ClearTransTextures();
    for (int i = 0; i < 32; ++i)
        spClouds[i] = 0;
    bForceUpdate = false;
}
}   // namespace f4m_1406459c0

// @f4 0x140645b10
namespace f4m_140645b10 {
extern bool FUN_141b6e100(void *apEntry);
extern void FUN_1400f06c0(void *self, void *apEntry);

template<class T> class NiPointer;
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                FUN_1400f06c0(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* DAT_1458d0800;

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = DAT_1458d0800;
        TextureEntry* released = entry;
        if (FUN_141b6e100(released))
            db->releaseQueue.release(released);
    }
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (!newRefCount) DeleteThis();
    }
};
class BSGeometry : public NiRefObject {};
class NiTexture : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset() {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            old->DecRefCount();
        }
    }
};
class SkyObject {
public:
    virtual ~SkyObject();
    void* spRoot;
};
struct NiColor { float r, g, b; };
class Clouds : public SkyObject {
    NiPointer<BSGeometry> spClouds[32];
    TextureHandle hTransTexture[32];
    NiPointer<NiTexture> spTransTexture[32];
    NiColor pColors[32];
    float fAlpha[32];
    unsigned short usNumLayers;
    bool bForceUpdate;
public:
    virtual ~Clouds();
};
extern void FUN_140646520(Clouds *self);
extern void FUN_140646600(Clouds *self);

// src: PC_PDB_2019 0x140645b10
Clouds::~Clouds()
{
    FUN_140646520(this);
    FUN_140646600(this);
    for (unsigned i = 0; i < 32; ++i)
        spClouds[i].reset();
}
}   // namespace f4m_140645b10
