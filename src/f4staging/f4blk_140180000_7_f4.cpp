// src/f4staging/f4blk_140180000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x140187a00
namespace f4m_140187a00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class TESObjectCELL : public TESForm {};
class NiAVObject : public NiRefObject {};
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion() const;
    bool LoadFormID(unsigned &);
    void LoadDataEndian(void *, unsigned, unsigned);
    void LoadData(NiMatrix3 *, unsigned);
    void LoadData(NiPoint3A *, unsigned);
    template<class T> void Read(T &data) { LoadDataEndian(&data, sizeof(T), sizeof(T)); }
};
extern TESForm *FUN_140152c90(unsigned);
extern bool BSLoadGameAVObject(BGSLoadGameBuffer *, NiAVObject *&, bool, bool);
template<class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer(T *p = 0) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T *p) {
        T *old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
    T *operator->() const { return m_pObject; }
};

struct BSSafeSleep {
    unsigned uiCount;
    BSSafeSleep() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else
            Sleep(1);
    }
};
struct BSSimpleSpinLock {
    volatile long iLock;
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&iLock, 1, 0))
            sleeper.Wait();
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }
};
struct BSSimpleAutoLock {
    BSSimpleSpinLock *pLock;
    BSSimpleAutoLock(BSSimpleSpinLock &arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSSimpleAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
struct EntryBase { unsigned ids[3]; unsigned state; void *data; EntryBase *pNext; };
class EntryDBBaseUtil { public: static bool ReleaseEntryAction(EntryBase *); };
template<class T> class EntryDB;
template<class T, class DB> struct EntryDBTraits { struct CArgs; };
template<class T, class Args> class Entry : public EntryBase {};
typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits,TextureDB>::CArgs> TextureEntry;
struct EntryQueue {
    BSSimpleSpinLock Lock;
    EntryBase *pHead, **ppTail;
    void push(EntryBase *entry) {
        BSSimpleAutoLock guard(Lock);
        *ppTail = entry;
        ppTail = &entry->pNext;
    }
};
template<> class EntryDB<BSTextureDB::DBTraits> {
public:
    char cache[0x22700];
    EntryQueue releaseQueue[64];
    volatile unsigned step;
    void pushAbsolute(EntryBase *entry, unsigned index) { releaseQueue[index % 64].push(entry); }
    void release(EntryBase *entry) { pushAbsolute(entry, step + 63); }
};
}
extern BSResource::TextureDB *DAT_1458d0800;
namespace BSResource {
template<class T, class DB> class RHandleType {
public:
    T *pEntry;
    RHandleType() : pEntry(0) {}
    ~RHandleType() {
        T *entry = pEntry;
        if (entry) {
            DB *db = DAT_1458d0800;
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                db->release(entry);
        }
    }
};
typedef RHandleType<TextureEntry,TextureDB> TextureHandle;
struct FileID { unsigned file, ext; FileID(unsigned, unsigned); };
struct ID : FileID {
    unsigned dir;
    ID(unsigned d, unsigned f, unsigned e) : FileID(f,e), dir(d) {}
};
}
extern int FUN_141c961e0(const BSResource::ID &, BSResource::TextureHandle &, bool, unsigned, unsigned, bool, bool, bool);
namespace BSDeferredDecal {
class BSDFDecal : public NiRefObject {
public:
    BSResource::TextureHandle hTextureHandles[10];
    NiPointer<NiAVObject> spDynamicObject;
    void *pMultibound;
    NiMatrix3 kProjection;
    NiPoint3A kOrigin;
    float fDecalWidth, fDecalHeight, fDecalDepth, fParallaxOcclusionScale, fAlpha;
    unsigned short uiStencilRef;
    unsigned char ucSubTex, maxParralaxOcclusionSteps;
    bool bMultiplicative, bUseGBufferNormals, bIsFirstInstance, bIntersectFrustrum, bParallaxOcclusionShadows;
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size,16,true); }
    BSDFDecal(const NiPoint3 &, const NiMatrix3 &, float, float, float,
              BSResource::TextureHandle *const, unsigned char, unsigned short, NiAVObject *,
              float, bool, unsigned char);
};
}
class ShadowSceneNode { public: void AddDecal(BSDeferredDecal::BSDFDecal *); };
extern ShadowSceneNode *DAT_146721b70;
class BSTempEffect : public NiRefObject {
public:
    float fLifetime;
    TESObjectCELL *pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
    virtual void LoadGame(BGSLoadGameBuffer *);
};
namespace {
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
    bool bPermanent;
    NiPointer<BSDeferredDecal::BSDFDecal> spDecal;
    virtual void LoadGame(BGSLoadGameBuffer *);
};
}

// src: PC_PDB_2019 0x140187a00
void BSTempEffectScreenSpaceDecal::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    BSTempEffect::LoadGame(apLoadGameBuffer);
    unsigned cellID = 0;
    apLoadGameBuffer->LoadFormID(cellID);
    TESObjectCELL *cell = dynamic_cast<TESObjectCELL *>(FUN_140152c90(cellID));
    pCell = cell;
    apLoadGameBuffer->Read(bPermanent);
    BSResource::TextureHandle htextureHandles[10];
    for (unsigned i = 0; i < 10; ++i) {
        bool validTexture;
        apLoadGameBuffer->Read(validTexture);
        if (validTexture) {
            unsigned dir, file, ext, loadLevel;
            bool isSRGB, isCubeMap;
            apLoadGameBuffer->Read(dir);
            apLoadGameBuffer->Read(file);
            apLoadGameBuffer->Read(ext);
            apLoadGameBuffer->Read(loadLevel);
            apLoadGameBuffer->Read(isSRGB);
            apLoadGameBuffer->Read(isCubeMap);
            BSResource::ID resource(dir,file,ext);
            FUN_141c961e0(resource,htextureHandles[i],isCubeMap,loadLevel,0,false,isSRGB,true);
        }
    }
    NiMatrix3 projection;
    __declspec(align(16)) NiPoint3A origin;
    float decalWidth = 0, decalHeight = 0, decalDepth = 0;
    unsigned char subTex = 0;
    unsigned short stencilRef = 0;
    float alpha = 0;
    bool multiplicative = false, useGBufferNormals = true, isFirstInstance = false;
    bool intersectFrustrum = false, parralaxOcclusionShadows = true;
    float parallaxOcclusionScale = 0;
    unsigned char parallaxOcclusionMaxSteps = 72;
    bool isValidDecal;
    apLoadGameBuffer->Read(isValidDecal);
    if (isValidDecal) {
        bool hasCell = cell != 0;
        apLoadGameBuffer->LoadData(&projection,sizeof(projection));
        apLoadGameBuffer->LoadData(&origin,sizeof(origin));
        NiPointer<NiAVObject> object;
        NiAVObject *node = 0;
        BSLoadGameAVObject(apLoadGameBuffer,node,true,true);
        object = node;
        apLoadGameBuffer->Read(decalWidth);
        apLoadGameBuffer->Read(decalHeight);
        apLoadGameBuffer->Read(decalDepth);
        apLoadGameBuffer->Read(subTex);
        apLoadGameBuffer->Read(stencilRef);
        apLoadGameBuffer->Read(alpha);
        apLoadGameBuffer->Read(multiplicative);
        if (apLoadGameBuffer->GetVersion() >= 44)
            apLoadGameBuffer->Read(useGBufferNormals);
        else {
            bool dummy;
            apLoadGameBuffer->Read(dummy);
        }
        apLoadGameBuffer->Read(isFirstInstance);
        apLoadGameBuffer->Read(intersectFrustrum);
        apLoadGameBuffer->Read(parralaxOcclusionShadows);
        apLoadGameBuffer->Read(parallaxOcclusionScale);
        apLoadGameBuffer->Read(parallaxOcclusionMaxSteps);
        if (hasCell) {
            spDecal = new BSDeferredDecal::BSDFDecal(origin,projection,decalWidth,decalHeight,decalDepth,
                htextureHandles,subTex,stencilRef,object.m_pObject,parallaxOcclusionScale,
                parralaxOcclusionShadows,parallaxOcclusionMaxSteps);
            spDecal->fAlpha = alpha;
            spDecal->bMultiplicative = multiplicative;
            spDecal->bUseGBufferNormals = useGBufferNormals;
            spDecal->bIsFirstInstance = isFirstInstance;
            spDecal->bIntersectFrustrum = intersectFrustrum;
            DAT_146721b70->AddDecal(spDecal.m_pObject);
        }
    }
}
}   // namespace f4m_140187a00
