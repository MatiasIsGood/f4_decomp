// src/f4staging/f4blk_1411b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1411bd800
namespace f4m_1411bd800 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern float DAT_142c4b1f4;
extern long DAT_145c08e70;

struct MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) {
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* ptr) {
        if (m_pObject != ptr) {
            T* old = m_pObject;
            m_pObject = ptr;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class CombatObjectBase : public NiRefObject {
};

class CombatCoverLocation : public CombatObjectBase {
public:
    void UnreserveCoverLocation();
};

class CombatAimController : public CombatObjectBase {
public:
    enum PRIORITY {
        kPriorityDisable = 6
    };
};

template <class T>
class CombatFlagsT {
public:
    struct Storage {
        T m_flags;
    };

    CombatFlagsT(T value = 0) {
        m_storage.m_flags = value;
    }

    Storage m_storage;
};

class CombatController;
void FUN_14089ed60(CombatController* controller);

class CombatDisableAimController : public CombatAimController {
public:
    CombatDisableAimController(CombatController* controller, CombatAimController::PRIORITY priority, CombatFlagsT<int> flags);
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
};

class CombatPathController : public CombatObjectBase {
};

class CombatEnterCoverPathController : public CombatPathController {
public:
    CombatEnterCoverPathController(CombatCoverLocation* coverLocation, float a, float b, float c, float d);
    void SetDisableAimController(CombatAimController* aimController);
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
};

class CombatPath;

class CombatFindCoverPathSpeedController : public CombatPathController {
public:
    CombatFindCoverPathSpeedController() : m_unk10(0) {}
    virtual void Update(CombatPath* path);

    void* m_unk10;
};

class CombatPath : public CombatObjectBase {
public:
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void Start();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void SetSpeed(int speed);

    void AddPathController(CombatPathController* controller);
};

class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatSuppressiveFireBehavior;

struct AITimeStamp {
    union {
        float fTimeStamp;
        struct {
            uint16_t lowWord;
            uint16_t highWord;
        };
    };

    // Invalid timestamp sentinel (-FLT_MAX, 0xff7fffff).
    AITimeStamp() {
        lowWord = 0xffffu;
        highWord = 0xff7fu;
    }
};

struct AITimer {
    float fStartTime;
    float fTimer;
};

struct CombatBehaviorContextCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    void* unk08;
    void* unk10;
    AITimeStamp invalidTimeStamp;
};

struct CombatBehaviorStackEntry {
    void* typeInfo;
    uint32_t offset;
    uint32_t pad;
};

struct CombatBehaviorStack {
    char* buffer;
    uint64_t bufferSize;
    uint32_t capacity;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* heap;
        CombatBehaviorStackEntry local[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (capacity & 0x80000000u) ? local : heap;
    }

    CombatBehaviorContextCover* GetCoverContext(uint32_t index) {
        uint32_t offset = GetEntries()[index].offset;
        return reinterpret_cast<CombatBehaviorContextCover*>(buffer + offset);
    }
};

struct CombatBehaviorController {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    CombatController* pCombatController;
};

struct CombatBehaviorThread {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
    uint32_t unk134;
    uint64_t unk138, unk140, unk148, unk150;
    CombatBehaviorController* pController;

    CombatController* GetCombatController() const {
        return pController->pCombatController;
    }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class Context>
class CombatBehaviorContextAction {
};

class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
protected:
    void StartPath();

    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CheckCoverLocationTimer;
    float fSearchRadius;
};

// src: PC_PDB_2019 0x1411bd800
void CombatBehaviorFindCover::StartPath() {
    void* enterMem = MemoryManager::GetSingleton()->Allocate(sizeof(CombatEnterCoverPathController), 0, false);
    float defaultParam = DAT_142c4b1f4;
    CombatEnterCoverPathController* enterController = enterMem
        ? ::new (enterMem) CombatEnterCoverPathController(
            spCoverLocation,
            defaultParam,
            defaultParam,
            defaultParam,
            defaultParam)
        : 0;
    spPath->AddPathController(enterController);

    CombatFindCoverPathSpeedController* speedController = new CombatFindCoverPathSpeedController();
    spPath->AddPathController(speedController);

    if (spSuppressiveFireBehavior) {
        spPath->SetSpeed(7);
        CombatDisableAimController* disableAim = new CombatDisableAimController(
            DAT_146a8c8f0->GetCombatController(),
            CombatAimController::kPriorityDisable,
            CombatFlagsT<int>(static_cast<int>(0x80000000u)));
        enterController->SetDisableAimController(disableAim);
    }

    CombatBehaviorContextCover* coverContext = DAT_146a8c8f0->pStack->GetCoverContext(DAT_146a8c8f0->uiContextIndex);
    if (coverContext->spCoverLocation) {
        coverContext->spCoverLocation->UnreserveCoverLocation();
        coverContext->spCoverLocation = 0;
    }
    coverContext->invalidTimeStamp = AITimeStamp();

    FUN_14089ed60(DAT_146a8c8f0->GetCombatController());
    spPath->Start();
}
}   // namespace f4m_1411bd800
