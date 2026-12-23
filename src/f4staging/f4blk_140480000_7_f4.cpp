// src/f4staging/f4blk_140480000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140487670
namespace f4m_140487670 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class NiCloningProcess;
class NiAVObject;
class bhkNPCollisionObject;
class TESObjectREFR;

class NiObject : public NiRefObject {
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
};

class NiTimeController : public NiObject {
public:
    NiTimeController();
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& arCloneData);

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T>
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

struct NiMatrix3 {
    float entry[3][4];
};

struct NiTransform {
    NiTransform() : m_fScale(1.0f) {}
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace TESObjectREFRSync {
    class REFRSyncController : public NiTimeController {
    public:
        void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory);

        REFRSyncController() {}
        virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

        void CopyMembers(REFRSyncController* apDest, NiCloningProcess& arCloneData) {
            ScopedMemoryContext kScope(0x74);
            NiTimeController::CopyMembers(apDest, arCloneData);
        }

        BSPointerHandle<TESObjectREFR> hTarget;            // +0x48
        BSPointerHandle<TESObjectREFR> hSource;            // +0x4C
        NiPointer<NiAVObject> spSourceObject;              // +0x50
        NiPointer<bhkNPCollisionObject> spSource;          // +0x58
        NiTransform ExtraTrans;                            // +0x60
        bool bSyncTranslation;                             // +0xA0
        void* pUnknownA8;
    };

    // src: PC_PDB_2019 0x140487670
    NiObject* REFRSyncController::CreateClone(NiCloningProcess& arCloneData)
    {
        ScopedMemoryContext kScope(0x74);
        REFRSyncController* pClone = new REFRSyncController;
        CopyMembers(pClone, arCloneData);
        return pClone;
    }
}
}   // namespace f4m_140487670
