// src/f4staging/f4blk_141bd0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141bd41f0
namespace f4m_141bd41f0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiParticles : public NiObject {
protected:
    // NiParticles::NiParticles  // src: PC_PDB_2019 0x141bb7200
    NiParticles();
    uint8_t pad010[0x160];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiParticleMeshes : public NiParticles {
public:
    NiParticleMeshes() : field174(1) { field170 = 0.0f; }
    static NiObject* CreateObject();

    float field170;  // src: reasoned (+0x170)
    uint8_t field174;  // src: reasoned (+0x174)
    uint8_t unk175;  // src: reasoned (not set by the constructor)
    uint8_t unk176;  // src: reasoned (not set by the constructor)
    uint8_t unk177;  // src: reasoned (not set by the constructor)
    uint64_t unk178;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd41f0
NiObject* NiParticleMeshes::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiParticleMeshes), 0x10, true);
    if (memory) {
        return new (memory) NiParticleMeshes;
    }
    return 0;
}
}   // namespace f4m_141bd41f0

// @f4 0x141bd45f0
namespace f4m_141bd45f0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

enum MEM_CONTEXT { kLightContext = 0x3B };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class NiObject : public NiRefObject {};
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiNode;
class NiCloningProcess;

template <class T> class NiPointer { T* m_pObject; };

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 entry[3]; };
struct NiTransform { NiMatrix3 rotate; NiPoint3 translate; float scale; };
struct NiBound { NiPoint3 center; float radius; };

class __declspec(align(16)) NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class NiColor { float r, g, b; };
class __declspec(align(16)) NiPoint3A { float x, y, z; };

class NiLight : public NiAVObject {
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    NiPoint3A m_kWorldPosition;
    uint64_t lightingState;
};

class NiPointLight : public NiLight {
public:
    void CopyMembers(NiPointLight* clone, NiCloningProcess& process);

private:
    float m_fConstantAttenuation;
    float m_fLinearAttenuation;
    float m_fQuadraticAttenuation;
    unsigned char pointLightData[0x14];
};

class NiSpotLight : public NiPointLight {
public:
    NiSpotLight();
    virtual NiObject* CreateClone(NiCloningProcess& process);

    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 16, true);
    }
    static void operator delete(void* storage);

private:
    void CopyMembers(NiSpotLight* clone, NiCloningProcess& process) {
        NiPointLight::CopyMembers(clone, process);
        clone->m_kWorldDirection = m_kWorldDirection;
        clone->m_fSpotAngle = m_fSpotAngle;
        clone->m_fInnerSpotAngle = m_fInnerSpotAngle;
        clone->m_fSpotExponent = m_fSpotExponent;
    }

    NiPoint3 m_kWorldDirection;
    float m_fSpotAngle;
    float m_fInnerSpotAngle;
    float m_fSpotExponent;
};

// src: PC_PDB_2019 0x141bd45f0
NiObject* NiSpotLight::CreateClone(NiCloningProcess& process) {
    static_assert(sizeof(NiPointLight) == 0x190, "NiPointLight layout");
    static_assert(sizeof(NiSpotLight) == 0x1B0, "NiSpotLight layout");
    AutoMemContext context(kLightContext);
    NiSpotLight* clone = new NiSpotLight;
    CopyMembers(clone, process);
    return clone;
}
}   // namespace f4m_141bd45f0

// @f4 0x141bd4b10
namespace f4m_141bd4b10 {
struct NiStringsExtraData;
void FUN_141b965e0(NiStringsExtraData* data);

struct NiStringsExtraData {
    void** vtable;
    void* unk08;
    void* unk10;
    unsigned int stringCount;
    char** strings;

    NiStringsExtraData* FUN_141bd4b10(void* cloneContext);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142e1aa38;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141bd4bf0(NiStringsExtraData* original, NiStringsExtraData* clone, void* cloneContext);

struct AllocationScope {
    unsigned int previous;
    AllocationScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3c; }
    ~AllocationScope() { DAT_146a8c9c0 = previous; }
};
NiStringsExtraData* NiStringsExtraData::FUN_141bd4b10(void* cloneContext)
{
    AllocationScope scope;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    NiStringsExtraData* clone = static_cast<NiStringsExtraData*>(DAT_1438cc980.Allocate(sizeof(NiStringsExtraData), 0, false));
    if (clone) {
        FUN_141b965e0(clone);
        clone->strings = 0;
        clone->vtable = &DAT_142e1aa38;
        clone->stringCount = 0;
    } else {
        clone = 0;
    }
    FUN_141bd4bf0(this, clone, cloneContext);
    return clone;
}
}   // namespace f4m_141bd4b10
