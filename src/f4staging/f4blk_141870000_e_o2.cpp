// src/f4staging/f4blk_141870000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14187e160
namespace f4m_14187e160 {
struct Owner_14187e160
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

struct Inner_14187e160
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct Deep_14187e160
{
    uint8_t unk00[0xb0];
    void* unk_b0;
};

void FUN_1414b0180(void* result, void* source);
void FUN_1414b0100(void* result);

void* FUN_14187e160(Owner_14187e160* self, void* result)
{
    if ((self->unk38 & ~1ull) != 0)
    {
        FUN_1414b0180(result, &self->unk38);
        return result;
    }

    void* inner = self->unk78;
    if (inner != 0)
    {
        Inner_14187e160* innerObj = (Inner_14187e160*)inner;
        void* deep = innerObj->unk40;
        if (deep != 0)
        {
            Deep_14187e160* deepObj = (Deep_14187e160*)deep;
            if (deepObj->unk_b0 != 0)
            {
                FUN_1414b0180(result, (uint8_t*)deepObj->unk_b0 + 0xa0);
                return result;
            }
        }
    }

    FUN_1414b0100(result);
    return result;
}
}   // namespace f4m_14187e160

// @f4 0x14187e1e0
namespace f4m_14187e1e0 {
// Minimal stand-ins for the Havok types involved.
class hkaRaycastInterface {};

class hkbSpatialQueryInterface : public hkaRaycastInterface {
};

class hkbWorld {
public:
    char m_reserved[0xf8];
    void* m_spatialQueryHolder;
};

class hkbCharacter {
public:
    char m_reserved[0x98];
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    char m_tail[0x70];

    hkbSpatialQueryInterface* getSpatialQueryInterface() const;
};

// src: PC_PDB_2019 0x14187e1e0
hkbSpatialQueryInterface* hkbCharacter::getSpatialQueryInterface() const
{
    hkbSpatialQueryInterface* iface = m_spatialQueryInterface;
    if (!iface && m_world) {
        void* holder = m_world->m_spatialQueryHolder;
        if (holder) {
            iface = (hkbSpatialQueryInterface*)((char*)holder + 0x10);
            return iface;
        }
        return (hkbSpatialQueryInterface*)holder;
    }
    return iface;
}
}   // namespace f4m_14187e1e0

// @f4 0x14187e220
namespace f4m_14187e220 {
class hkbWorld;

// src: PC_PDB_2019 (hkbCharacter; only the world pointer at 0xa0 is used here)
class hkbCharacter {
public:
    void setWorld(hkbWorld* world);

    uint8_t unk00[0xa0];
    hkbWorld* m_world;   // a0
};

// Sets the behavior world the character belongs to.
// src: PC_PDB_2019 0x14187e220
void hkbCharacter::setWorld(hkbWorld* world)
{
    m_world = world;
}
}   // namespace f4m_14187e220

// @f4 0x14187e3d0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14187e3d0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern const __declspec(align(16)) int DAT_142db9ea0[4];
extern const __declspec(align(16)) int DAT_142db9eb0[4];

struct hkbTrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    int m_pad;
    unsigned char m_flags;
    char m_pad2[3];
};

class hkbGeneratorOutputTracks
{
public:
    int m_masterHeader;
    int m_numTracks;
    char m_pad[8];
    hkbTrackHeader m_headers[1];
};

class hkbGeneratorOutput
{
public:
    hkbGeneratorOutputTracks* m_tracks;
    bool m_deleteTracks;

    const hkQsTransformf& getWorldFromModel() const
    {
        return *(const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_headers[0].m_dataOffset);
    }
};

class hkbCharacter : public hkReferencedObject
{
public:
    virtual void getNearbyRigidBodies();
    virtual void getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
};

// src: PC_PDB_2019 0x14187e3d0
void hkbCharacter::getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters)
{
    const hkVector4f& myPos = m_generatorOutput->getWorldFromModel().getTranslation();
    const int numNearby = m_nearbyCharacters.getSize();
    for (int i = 0; i < numNearby; ++i)
    {
        const hkVector4f& otherPos = m_nearbyCharacters[i]->m_generatorOutput->getWorldFromModel().getTranslation();
        const float dist = otherPos.distanceTo3(myPos);
        if (dist > maxDistance)
        {
            continue;
        }
        characters.pushBack(m_nearbyCharacters[i]);
    }
}
}   // namespace f4m_14187e3d0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187e680
namespace f4m_14187e680 {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbWorld;

class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface = 0, hkbAttachmentManager* attachmentManager = 0) throw();
    ~hkbContext() throw();

private:
    char m_data[0x58];
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}
    virtual void characterAddedCallback(hkbCharacter* character) {}
    virtual void characterRemovedCallback(hkbCharacter* character) {}
    virtual void characterBehaviorChangedCallback(hkbCharacter* character, class hkbBehaviorGraph* oldBehavior) {}
    virtual void activeNodesChangedCallback(hkbCharacter* character) {}
    virtual void characterActivatedCallback(hkbCharacter* character) {}
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*>& getListeners() const throw();
    hkbPhysicsInterface* getPhysicsInterface() const { return m_physicsInterface; }
    hkbAttachmentManager* getAttachmentManager() const { return m_attachmentManager; }

private:
    char m_pad[0xf0];
    hkbAttachmentManager* m_attachmentManager;
    hkbPhysicsInterface* m_physicsInterface;
};

extern void FUN_1414b0120(void* self, const char* str) throw();

class NameRef
{
public:
    __forceinline NameRef() throw() { FUN_1414b0120(this, 0); }
private:
    const char* m_string;
};

class hkaBoneAttachment : public hkReferencedObject
{
public:
    hkaBoneAttachment() throw() : m_attachment(0), m_boneIndex(-1) {}

    NameRef m_originalSkeletonName;
    char m_pad[8];
    hkMatrix4f m_boneFromAttachment;
    void* m_attachment;
    NameRef m_name;
    hkInt16 m_boneIndex;
};

class hkbCharacterData
{
public:
    int getNumBoneAttachments() const throw();
    void getBoneAttachment(int index, hkaBoneAttachment& attachmentOut) const throw();
};

class hkbCharacterSetup
{
public:
    char m_pad[0x40];
    hkbCharacterData* m_data;
};

class hkbBehaviorGraph
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void activateVirtual(const hkbContext& context);
    __forceinline void activate(const hkbContext& context) throw() { activateVirtual(context); }

    char m_pad[0x1aa - 8];
    hkBool m_isActive;
};

class hkbCharacter
{
public:
    void activate() throw();
    void allocateOutput() throw();

    char m_pad0[0x30];
    void* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;

    __forceinline hkbPhysicsInterface* physOrNull() const { if (m_world == 0) return 0; return m_world->getPhysicsInterface(); }
    __forceinline hkbAttachmentManager* attOrNull() const { if (m_world == 0) return 0; return m_world->getAttachmentManager(); }
private:
    void activateInternal(const hkbContext* context) throw();
};

// src: PC_PDB_2019 0x14187e680
void hkbCharacter::activate() throw()
{
    if (m_behaviorGraph && !m_behaviorGraph->m_isActive)
    {
        hkbContext context(this, physOrNull(), attOrNull());
        activateInternal(&context);
        m_behaviorGraph->activate(context);

        hkbWorld* world = m_world;
        if (world)
        {
            for (int i = 0; i < world->getListeners().getSize(); ++i)
            {
                world->getListeners()[i]->characterActivatedCallback(this);
            }
        }
    }

    hkbCharacterData* characterData = m_setup->m_data;
    for (int i = 0; i < characterData->getNumBoneAttachments(); ++i)
    {
        hkaBoneAttachment* attachment = new hkaBoneAttachment();
        characterData->getBoneAttachment(i, *attachment);
        m_boneAttachments.pushBack(attachment);
    }

    if (!m_generatorOutput)
    {
        allocateOutput();
    }
}
}   // namespace f4m_14187e680

// @f4 0x14187e9c0
namespace f4m_14187e9c0 {
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbContext;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbRagdollDriver;
class hkbCharacter {
public:
    void deactivate(bool cleanupOutput);
private:
    void deactivateInternal(hkbContext const *);
};
class hkbCharacterControllerDriver {
public:
    void reset();
};
class hkbFootIkDriver {
public:
    void reset();
};
class hkbHandIkDriver {
public:
    void reset();
};
class hkbRagdollDriver {
public:
    void reset();
};

extern uint32_t DAT_145b02960;
void FUN_1414aea50(uint8_t *, uint8_t *);
void FUN_1414ba040(uint8_t * *, int, int);

uint8_t FUN_141720530(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void FUN_1417205b0(uint8_t *);

uint8_t * FUN_1418c21c0(uint8_t *);

extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

inline uint8_t *GetF0_FUN_14187e9c0(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf0);
}

inline uint8_t *GetF8_FUN_14187e9c0(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf8);
}

// src: PC_PDB_2019 0x14187e9c0
void hkbCharacter::deactivate(bool cleanupOutput)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint64_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t * v4;
    int v5;
    int64_t v6;
    uint8_t s68[96];

    if ((*(int64_t *)(self + 0x80) != 0) && (*(char *)(*(int64_t *)(self + 0x80) + 0x1aa) != '\0')) {
        v6 = *(int64_t *)(self + 0xa0);
        FUN_141720530(s68,self,GetF8_FUN_14187e9c0(*(uint8_t **)(self + 0xa0)),GetF0_FUN_14187e9c0(*(uint8_t **)(self + 0xa0)));
        ((hkbCharacter *)(self))->deactivateInternal((hkbContext const *)(s68));
        (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(self + 0x80) + 0x50))(*(int64_t **)(self + 0x80),s68);
        if (*(uint8_t **)(self + 0x58) != (uint8_t *)0x0) {
            ((hkbFootIkDriver *)(*(uint8_t **)(self + 0x58)))->reset();
        }
        if (*(uint8_t **)(self + 0x60) != (uint8_t *)0x0) {
            ((hkbHandIkDriver *)(*(uint8_t **)(self + 0x60)))->reset();
        }
        if (*(uint8_t **)(self + 0x50) != (uint8_t *)0x0) {
            ((hkbCharacterControllerDriver *)(*(uint8_t **)(self + 0x50)))->reset();
        }
        if (*(uint8_t **)(self + 0x40) != (uint8_t *)0x0) {
            ((hkbRagdollDriver *)(*(uint8_t **)(self + 0x40)))->reset();
        }
        this_00 = *(uint8_t **)(self + 0xa0);
        if (this_00 != (uint8_t *)0x0) {
            v5 = 0;
            v3 = FUN_1418c21c0(this_00);
            if (0 < *(int *)(v3 + 8)) {
                v6 = 0;
                do {
                    v3 = FUN_1418c21c0(this_00);
                    (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(v6 + *(int64_t *)v3) + 0x30))(*(int64_t **)(v6 + *(int64_t *)v3),self);
                    v5 = v5 + 1;
                    v6 = v6 + 8;
                    v3 = FUN_1418c21c0(this_00);
                } while (v5 < *(int *)(v3 + 8));
            }
        }
        FUN_1417205b0(s68);
    }
    FUN_1414ba040(*(uint8_t ***)(self + 0xa8),*(int *)(self + 0xb0),8);
    *(uint32_t *)(self + 0xb0) = 0;
    if ((cleanupOutput) && (v1 = *(uint64_t **)(self + 0x30), v1 != (uint64_t *)0x0)) {
        if (*(char *)(v1 + 1) != '\0') {
            v2 = (uint8_t *)*v1;
            v4 = TlsGetValue(DAT_145b02960);
            FUN_1414aea50(*(uint8_t **)((int64_t)v4 + 0x58),v2);
        }
        v4 = TlsGetValue(DAT_145b02960);
        (*(void (**)(int64_t *, uint64_t *, uint64_t))(**(int64_t **)((int64_t)v4 + 0x58) + 0x10))(*(int64_t **)((int64_t)v4 + 0x58),v1,0x10);
        *(uint64_t *)(self + 0x30) = 0;
    }
    return;
}
}   // namespace f4m_14187e9c0

// @f4 0x14187ec60
namespace f4m_14187ec60 {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14187ec60 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14382a4d0[];
void FUN_14187f5f0(uint8_t*, uint8_t*);
void FUN_14187f950(uint8_t*, uint8_t*);

void FUN_14187ec60(uint8_t* self)
{
    uint64_t l38[6];
    uint32_t t0;
    *(uint64_t*)((uint8_t*)l38) = (uint64_t)1;
    *(uint32_t*)((uint8_t*)l38 + 0x14) = 0x15;
    *(uint32_t*)((uint8_t*)l38 + 0x24) = 0x80000000u;
    *(uint64_t*)((uint8_t*)l38 + 0x8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l38 + 0x10) = 0;
    *(uint64_t*)((uint8_t*)l38 + 0x18) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l38 + 0x20) = 0;
    *(uint32_t*)((uint8_t*)l38 + 0x28) = 0;
    FUN_14187f5f0(self, ((uint8_t*)l38));
    FUN_14187f950(self, ((uint8_t*)l38));
    t0 = *(uint32_t*)((uint8_t*)l38 + 0x24);
    *(uint32_t*)((uint8_t*)l38 + 0x20) = 0;
    if (((int32_t)t0 >= 0)) {
        ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)DAT_14382a4d0 + 0x20))(DAT_14382a4d0, *(uint64_t*)((uint8_t*)l38 + 0x18), ((t0 & 0x3fffffff) * 4));
    }
}
}   // namespace f4m_14187ec60

// @f4 0x14187ecf0
namespace f4m_14187ecf0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
    int md4; // +0xd4
};

void FUN_14187f150(Object*, int);
void FUN_14187f6e0(Object*);

void FUN_14187ecf0(Object* apArg1, int apArg2)
{
    int value = apArg1->md4;
    apArg1->md0 = apArg2;
    apArg1->md4 = apArg2;
    FUN_14187f150(apArg1, apArg2);
    if (value != apArg1->md4)
    {
        FUN_14187f6e0(apArg1);
    }
}
}   // namespace f4m_14187ecf0

// @f4 0x14187ed40
namespace f4m_14187ed40 {
extern void FUN_14187f0a0(uint64_t, uint64_t, uint8_t);
extern void FUN_14187f6e0(uint64_t);

void FUN_14187ed40(int64_t argument1)
{
  int value1;

  value1 = *(int *)(argument1 + 0xd4);
  *(uint32_t *)(argument1 + 0xd4) = *(uint32_t *)(argument1 + 0xd0);
  FUN_14187f0a0((uint64_t)(argument1), (uint64_t)(argument1 + 0xd4), (uint8_t)(1));
  if (value1 != *(int *)(argument1 + 0xd4)) {
    FUN_14187f6e0((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_14187ed40

// @f4 0x14187eda0
namespace f4m_14187eda0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void FUN_141992ee0(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14187eda0(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->mc8 != (void*)apArg2)
    {
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
        if (apArg1->mc8 != 0)
        {
            FUN_141992ee0(apArg1->mc8, apArg1);
            HkRemoveReference(apArg1->mc8);
        }
        apArg1->mc8 = apArg2;
    }
}
}   // namespace f4m_14187eda0

// @f4 0x14187ee50
namespace f4m_14187ee50 {
struct hkbRefCounted
{
    void** methods;
    union {
        volatile long count;
        struct { unsigned short refs, allocationFlags; };
    };

    __forceinline void Release()
    {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(hkbRefCounted*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkbAnimationBindingSet() {}
    virtual ~hkbAnimationBindingSet() {}

    hkArray<void*> m_bindings;
    hkArray<void*> m_assetBundles;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x38];
    hkbAnimationBindingSet* m_animationBindingSet;
};

class hkbCharacter
{
public:
    hkbAnimationBindingSet* accessAnimationBindingSet();

    char m_pad0[0x78];
    hkbCharacterSetup* m_setup;
    char m_pad1[0x90 - 0x80];
    hkbAnimationBindingSet* m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ee50
hkbAnimationBindingSet* hkbCharacter::accessAnimationBindingSet()
{
    if (m_animationBindingSet != 0)
    {
        return m_animationBindingSet;
    }
    if (m_setup->m_animationBindingSet == 0)
    {
        hkbAnimationBindingSet* set = new hkbAnimationBindingSet();
        hkbCharacterSetup* setup = m_setup;
        hkbRefCounted* old = reinterpret_cast<hkbRefCounted*>(setup->m_animationBindingSet);
        if (old != 0 && old != reinterpret_cast<hkbRefCounted*>(set))
        {
            old->Release();
        }
        setup->m_animationBindingSet = set;
    }
    return m_setup->m_animationBindingSet;
}
}   // namespace f4m_14187ee50

// @f4 0x14187ef50
namespace f4m_14187ef50 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbAnimationBindingSet : public hkReferencedObject
{
};

class hkbCharacter : public hkReferencedObject
{
public:
    void setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ef50
void hkbCharacter::setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet)
{
    m_animationBindingSet = animationBindingSet;
}
}   // namespace f4m_14187ef50

// @f4 0x14187efe0
namespace f4m_14187efe0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
};


void FUN_1416fda90(void*, void*);
void FUN_14187f6e0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14187efe0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m48 != 0)
    {
        HkRemoveReference(apArg1->m48);
    }
    (&apArg1->m48)[0] = apArg2;
    if (apArg1->m40 != 0)
    {
        FUN_1416fda90(apArg1->m40, apArg2);
    }
    FUN_14187f6e0(apArg1);
}
}   // namespace f4m_14187efe0
