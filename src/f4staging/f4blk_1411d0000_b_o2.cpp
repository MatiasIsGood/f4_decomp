// src/f4staging/f4blk_1411d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1411dbe20
namespace f4m_1411dbe20 {
class Obj_1411dbe20
{
public:
    virtual ~Obj_1411dbe20();
    volatile long refCount;
    char pad0c[4];
    char sub[0x48];             // 0x10
    char key[8];                // 0x58
};

class Self_1411dbe20
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88();
    virtual Obj_1411dbe20* GetObj();
    bool FUN_1411dbe20();
};

extern void* DAT_145a5cd60;
bool FUN_142489a60(void* sub);
bool FUN_140f4da60(void* global, void* key);

bool Self_1411dbe20::FUN_1411dbe20()
{
    Obj_1411dbe20* obj = GetObj();
    if (obj)
        _InterlockedIncrement(&obj->refCount);
    bool result;
    if (FUN_142489a60(obj->sub) && !FUN_140f4da60(DAT_145a5cd60, obj->key))
        result = true;
    else
        result = false;
    if (obj && _InterlockedDecrement(&obj->refCount) == 0)
        delete obj;
    return result;
}
}   // namespace f4m_1411dbe20

// @f4 0x1411dbea0
namespace f4m_1411dbea0 {
class CombatObjectBase : public NiRefObject {};
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template <class T, class Manager, class Save, class Load> class CombatObjectT : public CombatObjectBase {};
class CombatObject
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern float DAT_145ac7a08;
extern const float DAT_142c4b1f4;
extern const float DAT_143724218;

class AITimer {
public:
    bool IsRunning() const { return startTime > DAT_142c4b1f4; }
    bool IsExpired() const { return DAT_145ac7a08 - startTime >= duration; }
    void Start() { startTime = DAT_145ac7a08; }
    void Start(float interval) {
        Start();
        duration = interval;
    }

    float startTime;
    float duration;
};

class CombatPath : public CombatObject {
    uint32_t actorHandle;
    int state;
    int lastState;
    int speed;
    AITimer retryTimer;
    AITimer retryWaitTimer;

protected:
    bool StartRetryWaitTimer();
};

// src: PC_PDB_2019 0x1411dbea0
bool CombatPath::StartRetryWaitTimer() {
    if (retryTimer.duration <= DAT_142c4b1f4 || (retryTimer.IsRunning() && retryTimer.IsExpired()))
        return false;
    if (!retryTimer.IsRunning())
        retryTimer.Start();
    retryWaitTimer.Start(DAT_143724218);
    return true;
}
}   // namespace f4m_1411dbea0
