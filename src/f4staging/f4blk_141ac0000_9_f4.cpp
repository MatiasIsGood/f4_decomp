// src/f4staging/f4blk_141ac0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141ac9ab0
namespace f4m_141ac9ab0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
public:
    friend class BSAudioManager;
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void FUN_141aee540();

class BSAudio {};
class BSNullImplAudio : public BSAudio {};
extern BSNullImplAudio DAT_145b0d220;

class BSAudioManager {
public:
    BSAudioManager() throw();
    static void InitSDM();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char pad[568];
};
extern BSAudioManager* DAT_145b0d208;
extern BSAudio* DAT_145b0d210;

// src: PC_PDB_2019 0x141ac9ab0
void BSAudioManager::InitSDM()
{
    MemoryContextScope scope(0x2e);
    FUN_141aee540();
    DAT_145b0d208 = new BSAudioManager();
    DAT_145b0d210 = &DAT_145b0d220;
}
}   // namespace f4m_141ac9ab0

// @f4 0x141ac9b60
namespace f4m_141ac9b60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemContext {
    explicit ScopedMemContext(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemContext() { DAT_146a8c9c0 = uiSaved; }
    uint32_t uiSaved;
};

class BSFixedString;

class BSAudio {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual const BSFixedString& vf28();
};

template <class T>
struct IBSTCreator {
    virtual void vf00();
    virtual void vf08();
    virtual void Destroy(T* apObject) const = 0;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager {
public:
    const Creator* GetFactory(const Key& arKey);
};

namespace BSAudioAPIInitializer {
void KillSDM();
}

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend class BSAudioManager;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSAudio* DAT_145b0d210;
extern BSAudio DAT_145b0d220;

class BSAudioManager {
public:
    static void KillSDM();
protected:
    ~BSAudioManager();
};

extern BSAudioManager* DAT_145b0d208;

// src: PC_PDB_2019 0x141ac9b60
void BSAudioManager::KillSDM()
{
    ScopedMemContext kContext(0x2e);

    BSAudio* pPlatform = DAT_145b0d210;
    if (pPlatform && pPlatform != &DAT_145b0d220) {
        const BSFixedString& rName = pPlatform->vf28();
        typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> FactoryMgr;
        const IBSTCreator<BSAudio>* pFactory = BSTSingletonImplicit<FactoryMgr>::QInstance().GetFactory(rName);
        if (pFactory) {
            pFactory->Destroy(pPlatform);
        }
    }

    DAT_145b0d210 = 0;
    BSAudioAPIInitializer::KillSDM();

    BSAudioManager* pManager = DAT_145b0d208;
    if (pManager) {
        pManager->~BSAudioManager();
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(pManager, false);
    }
    DAT_145b0d208 = 0;
}
}   // namespace f4m_141ac9b60
