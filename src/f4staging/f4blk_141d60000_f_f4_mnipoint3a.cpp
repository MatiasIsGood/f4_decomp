// src/f4staging/f4blk_141d60000_f_f4_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"

// @f4 0x141d6f7b0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d6f7b0 {
#define g_vectorfConstants DAT_143828450
#define NIPOINT3A_SPECIAL_MEMBERS

extern unsigned long DAT_145b02f18;
extern const char DAT_142e3d9d0[];
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    void timer(const char *name) {
        TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
        if (m_end < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};
class ReadGuard {
public:
    BSReadWriteLock *held;
    ReadGuard() : held(0) {}
    void Acquire(BSReadWriteLock *lock) { if (lock) { lock->LockForRead(); held = lock; } }
    ~ReadGuard() { if (held) held->UnlockRead(); }
};
class hclClothInstance;
class hkBitField;
namespace BSClothUtils {
class BSTransformSet {
public:
    char transforms[0x170];
    NiPoint3A SimulationOffset;
    hclClothInstance* pCloth;
    char frameState[56];
    const NiTransform &GetRootTransform() const;
    void BeginFrame(float previous, float current, float delta, float step, unsigned count);
};
void Teleport(hclClothInstance *, const hkQsTransformf &, const hkQsTransformf &,
              const hkBitField *, hkQsTransformf *);
}
class hclClothInstance : public hkReferencedObject {
public:
    char instanceState[0x30];
    hkArray<BSClothUtils::BSTransformSet *> m_transformSets;
    char actions[16];
};
class hclConstraintStiffnessModelUtil {
public:
    enum Type { STANDARD, LEGACY, SLOW_MOTION };
    static void setStiffnessModel(hclClothInstance *, Type, float, float);
};
struct hclOperatorExecutionData {
    float m_timeStep;
    class hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};
struct __declspec(align(16)) hclFullClothJob {
    char jobHeader[16];
    hclOperatorExecutionData m_executionData;
};
class hclBSWorld {
public:
    char header[0x10];
    hkArray<hclClothInstance *> m_clothInstances;
    char worldState[0x80];
    BSReadWriteLock WorldLock;
};
class WindListener {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update(float frameDelta);
};
extern hkArray<hclFullClothJob> DAT_143851fa0;
extern WindListener **DAT_146542cb8;
extern unsigned DAT_146542bec, DAT_146542c38;
extern float DAT_146542c18, DAT_146542c1c, DAT_146542c30, DAT_1438457d0;
extern const hkQsTransformf DAT_1438314c0;
extern void FUN_141dcfd70(hclBSWorld *, void *, unsigned, float, char *, hkArray<hclFullClothJob> *);
class bhkWorld {
public:
    char worldState[0x148];
    hclBSWorld *spClothWorld;
    char *pClothStepBuffer;
    char setup[0x18];
    bool bGlobalWindActivated, bAdded, bEnabled;
    char tail[13];
    void InitializeClothJobs(unsigned auiThreadCount);
protected:
    void ResizeClothBuffer(unsigned);
};
static_assert(sizeof(bhkWorld)==384 && sizeof(hclBSWorld)==168 && sizeof(hclClothInstance)==96, "world");
static_assert(sizeof(hclFullClothJob)==64 && sizeof(BSClothUtils::BSTransformSet)==448, "cloth");
static_assert(sizeof(hkMonitorStream)==40, "monitor");
// src: PC_PDB_2019 0x141d6f7b0
void bhkWorld::InitializeClothJobs(unsigned auiThreadCount) {
    hkMonitorStream &timer = hkMonitorStream::getInstance();
    timer.timer(DAT_142e3d9d0);
    {
    ReadGuard guard;
    guard.Acquire(&spClothWorld->WorldLock);
    ResizeClothBuffer(auiThreadCount);
    if (DAT_146542c1c > 0.0f) {
        float delta = DAT_146542c18;
        float accumulated = DAT_146542c30 + delta;
        if (!(accumulated >= DAT_146542c1c)) {
            delta = DAT_146542c1c - DAT_146542c30;
            accumulated = DAT_146542c1c;
        }
        if (bGlobalWindActivated) {
            for (unsigned i = 0; i < DAT_146542bec; ++i) {
                WindListener *listener = DAT_146542cb8[i];
                if (listener)
                    listener->Update(delta);
            }
        }
        float previous = DAT_146542c30;
        unsigned steps = static_cast<unsigned>(accumulated / DAT_146542c1c);
        DAT_146542c38 = steps < 6 ? steps : 6;
        DAT_146542c30 = accumulated - DAT_146542c38 * DAT_146542c1c;
        float factor = 1.0f / DAT_1438457d0;
        float slowMotion = factor;
        if (!(slowMotion >= 1.0f))
            slowMotion = 1.0f;
        float stepLength = DAT_146542c1c * factor;
        if (spClothWorld) {
            const hkArray<hclClothInstance *> &instances = spClothWorld->m_clothInstances;
            for (hclClothInstance *cloth : instances) {
                hclConstraintStiffnessModelUtil::setStiffnessModel(cloth, hclConstraintStiffnessModelUtil::SLOW_MOTION, slowMotion, 1.0f);
                if (cloth->m_transformSets.getSize() > 0) {
                    BSClothUtils::BSTransformSet *first = cloth->m_transformSets[0];
                    auto& root = first->GetRootTransform();
                    const NiPoint3& position = root.m_Translate;
                    NiPoint3 oldTranslation = {position.x - first->SimulationOffset.x,
                        position.y - first->SimulationOffset.y,
                        position.z - first->SimulationOffset.z};
                    bool teleported = false;
                    if (oldTranslation.x*oldTranslation.x + oldTranslation.y*oldTranslation.y + oldTranslation.z*oldTranslation.z > 900000000.0f) {
                        hkQsTransformf previousWorld;
                        NiPoint4 translation = {oldTranslation.x, oldTranslation.y, oldTranslation.z, 0.0f};
                        previousWorld.m_translation.m_quad = _mm_load_ps(translation.m_pt);
                        previousWorld.m_rotation.setIdentity();
                        previousWorld.m_scale.setConstant<HK_QUADREAL_1>();
                        BSClothUtils::Teleport(cloth, previousWorld, DAT_1438314c0, 0, 0);
                        teleported = true;
                    }
                    for (BSClothUtils::BSTransformSet *current : cloth->m_transformSets) {
                        if (teleported)
                            {
                            __declspec(align(16)) NiPoint3A translation(position);
                            _mm_store_ps(&current->SimulationOffset.x, _mm_load_ps(&translation.x));
                        }
                        current->BeginFrame(previous, DAT_146542c30, delta, DAT_146542c1c, DAT_146542c38);
                    }
                }
            }
            DAT_143851fa0.reserve((spClothWorld->m_clothInstances.getSize()+2)*DAT_146542c38 - 2);
            FUN_141dcfd70(spClothWorld, 0, auiThreadCount, stepLength, pClothStepBuffer, &DAT_143851fa0);
            for (int i=0; i<DAT_143851fa0.getSize(); ++i)
                DAT_143851fa0[i].m_executionData.m_clothInstance->addReference();
        }
    }
    }
    timer.timer(DAT_142c630d0);
}
}   // namespace f4m_141d6f7b0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("g_vectorfConstants")
