// src/f4staging/f4blk_1408a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1408acc50
namespace f4m_1408acc50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern float DAT_142c4b1f4;
extern float DAT_143721890;
extern float DAT_145ac7a08;

void FUN_141b0f450(void* manager, int* state) throw();

// src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer {
public:
    T* m_pObject;
    void Release()
    {
        T* p = m_pObject;
        if (p) {
            m_pObject = 0;
            if (AtomicDecrement(&p->refCount) == 0)
                p->DeleteThis();
        }
    }
};

class CombatCoverLocation : public NiRefObject {};
class CombatPathController : public NiRefObject { public: char pad[0x30]; };

// src: RTTI
class CombatEnterCoverPathController : public CombatPathController {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax);
};

class CombatCoverSearchResult : public NiRefObject {
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arLocation);
};

class CombatPath : public NiRefObject {
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void Start();   // slot 7
    void AddPathController(CombatPathController* apController);
    char pad10[4];
    int eState;             // 0x14
    char pad18[0x40 - 0x18];
};

class CombatPathManager {
public:
    void RemovePath(const CombatPath* apPath);
};
extern CombatPathManager* DAT_145a5c770;

struct AITimer_FUN {
    float a;
    float b;
};

// src: RTTI
class CombatCoveredPath : public CombatPath {
public:
    bool StartCoveredPath();

    int eInternalState;                                 // 0x40
    char pad44[4];
    NiPointer<CombatPath> spCoveredPath;                // 0x48
    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x50
    NiPointer<CombatCoverSearchResult> spCoverSearchResult; // 0x58
    char pad60[0x10];
    AITimer_FUN CoverTimer;                             // 0x70
};

// src: PC_PDB_2019 0x1408acc50
bool CombatCoveredPath::StartCoveredPath()
{
    CombatPathController* controller = 0;
    if (spCoverSearchResult.m_pObject->GetResult(spCoverLocation))
    {
        controller = new CombatEnterCoverPathController(spCoverLocation.m_pObject, DAT_142c4b1f4, DAT_142c4b1f4, 0.0f, 0.0f);
        spCoveredPath.m_pObject->AddPathController(controller);
        spCoveredPath.m_pObject->Start();
    }
    if (spCoveredPath.m_pObject->eState != 6)
    {
        float resetTime = DAT_143721890;
        float startTime = DAT_145ac7a08;
        CoverTimer.a = startTime;
        CoverTimer.b = resetTime;
        DAT_145a5c770->RemovePath(this);
    }
    else
    {
        spCoveredPath.Release();
    }
    return spCoveredPath.m_pObject != 0;
}
}   // namespace f4m_1408acc50
