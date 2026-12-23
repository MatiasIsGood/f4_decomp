// src/f4staging/f4blk_140da0000_a_f5_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSPointerHandle.h"

// @f4 0x140daabe0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140daabe0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

enum ACTOR_LOS_LOCATION {
    ACTOR_LOS_NONE = 0,
};

class Actor;
class HandleManager;

struct ReferenceCount {
    virtual ~ReferenceCount();
    virtual void DeleteThis();
    volatile long count;
    void Release() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->refCount.Release();
    }
};
struct Process;
struct Cell {
    char form[0x44];
    unsigned char state;
};
class Actor {
public:
    virtual void unk_000();
    virtual void unk_001();
    virtual void unk_002();
    virtual void unk_003();
    virtual void unk_004();
    virtual void unk_005();
    virtual void unk_006();
    virtual void unk_007();
    virtual void unk_008();
    virtual void unk_009();
    virtual void unk_010();
    virtual void unk_011();
    virtual void unk_012();
    virtual void unk_013();
    virtual void unk_014();
    virtual void unk_015();
    virtual void unk_016();
    virtual void unk_017();
    virtual void unk_018();
    virtual void unk_019();
    virtual void unk_020();
    virtual void unk_021();
    virtual void unk_022();
    virtual void unk_023();
    virtual void unk_024();
    virtual void unk_025();
    virtual void unk_026();
    virtual void unk_027();
    virtual void unk_028();
    virtual void unk_029();
    virtual void unk_030();
    virtual void unk_031();
    virtual void unk_032();
    virtual void unk_033();
    virtual void unk_034();
    virtual void unk_035();
    virtual void unk_036();
    virtual void unk_037();
    virtual void unk_038();
    virtual void unk_039();
    virtual void unk_040();
    virtual void unk_041();
    virtual void unk_042();
    virtual void unk_043();
    virtual void unk_044();
    virtual void unk_045();
    virtual void unk_046();
    virtual void unk_047();
    virtual void unk_048();
    virtual void unk_049();
    virtual void unk_050();
    virtual void unk_051();
    virtual void unk_052();
    virtual void unk_053();
    virtual void unk_054();
    virtual void unk_055();
    virtual void unk_056();
    virtual void unk_057();
    virtual void unk_058();
    virtual void unk_059();
    virtual void unk_060();
    virtual void unk_061();
    virtual void unk_062();
    virtual void unk_063();
    virtual void unk_064();
    virtual void unk_065();
    virtual void unk_066();
    virtual void unk_067();
    virtual void unk_068();
    virtual void unk_069();
    virtual void unk_070();
    virtual void unk_071();
    virtual void unk_072();
    virtual void unk_073();
    virtual void unk_074();
    virtual void unk_075();
    virtual void unk_076();
    virtual void unk_077();
    virtual void unk_078();
    virtual void unk_079();
    virtual void unk_080();
    virtual void unk_081();
    virtual void unk_082();
    virtual void unk_083();
    virtual void unk_084();
    virtual void unk_085();
    virtual void unk_086();
    virtual void unk_087();
    virtual void unk_088();
    virtual void unk_089();
    virtual void unk_090();
    virtual void unk_091();
    virtual void unk_092();
    virtual void unk_093();
    virtual void unk_094();
    virtual void unk_095();
    virtual void unk_096();
    virtual void unk_097();
    virtual void unk_098();
    virtual void unk_099();
    virtual void unk_100();
    virtual void unk_101();
    virtual void unk_102();
    virtual void unk_103();
    virtual void unk_104();
    virtual void unk_105();
    virtual void unk_106();
    virtual void unk_107();
    virtual void unk_108();
    virtual void unk_109();
    virtual void unk_110();
    virtual void unk_111();
    virtual void unk_112();
    virtual void unk_113();
    virtual void unk_114();
    virtual void unk_115();
    virtual void unk_116();
    virtual void unk_117();
    virtual void unk_118();
    virtual void unk_119();
    virtual void unk_120();
    virtual void unk_121();
    virtual void unk_122();
    virtual void unk_123();
    virtual void unk_124();
    virtual void unk_125();
    virtual void unk_126();
    virtual void unk_127();
    virtual void unk_128();
    virtual void unk_129();
    virtual void unk_130();
    virtual void unk_131();
    virtual void unk_132();
    virtual void unk_133();
    virtual void unk_134();
    virtual void unk_135();
    virtual void unk_136();
    virtual void unk_137();
    virtual void unk_138();
    virtual void unk_139();
    virtual void* Get3D();
    virtual void unk_141();
    virtual void unk_142();
    virtual void unk_143();
    virtual void unk_144();
    virtual void unk_145();
    virtual void unk_146();
    virtual void unk_147();
    virtual void unk_148();
    virtual void unk_149();
    virtual void unk_150();
    virtual void unk_151();
    virtual void unk_152();
    virtual void unk_153();
    virtual void unk_154();
    virtual void unk_155();
    virtual void unk_156();
    virtual void unk_157();
    virtual void unk_158();
    virtual void unk_159();
    virtual void unk_160();
    virtual void unk_161();
    virtual void unk_162();
    virtual void unk_163();
    virtual void unk_164();
    virtual void unk_165();
    virtual void unk_166();
    virtual void unk_167();
    virtual void unk_168();
    virtual void unk_169();
    virtual void unk_170();
    virtual void unk_171();
    virtual void unk_172();
    virtual void unk_173();
    virtual void unk_174();
    virtual void unk_175();
    virtual void unk_176();
    virtual void unk_177();
    virtual void unk_178();
    virtual void unk_179();
    virtual void unk_180();
    virtual void unk_181();
    virtual void unk_182();
    virtual void unk_183();
    virtual void unk_184();
    virtual void unk_185();
    virtual void unk_186();
    virtual void unk_187();
    virtual void unk_188();
    virtual void unk_189();
    virtual void unk_190();
    virtual void unk_191();
    virtual void unk_192();
    virtual void unk_193();
    virtual void unk_194();
    virtual void unk_195();
    virtual void unk_196();
    virtual void unk_197();
    virtual void unk_198();
    virtual void unk_199();
    virtual void unk_200();
    virtual void unk_201();
    virtual void unk_202();
    virtual void unk_203();
    virtual void unk_204();
    virtual void unk_205();
    virtual void unk_206();
    virtual void unk_207();
    virtual void unk_208();
    virtual void unk_209();
    virtual void unk_210();
    virtual void unk_211();
    virtual void unk_212();
    virtual void unk_213();
    virtual void unk_214();
    virtual void unk_215();
    virtual void unk_216();
    virtual void unk_217();
    virtual void unk_218();
    virtual void unk_219();
    virtual void unk_220();
    virtual void unk_221();
    virtual void unk_222();
    virtual void unk_223();
    virtual void unk_224();
    virtual void unk_225();
    virtual void unk_226();
    virtual void unk_227();
    virtual void unk_228();
    virtual float Heading();
    virtual void unk_230();
    virtual void unk_231();
    virtual void unk_232();
    virtual void unk_233();
    virtual void unk_234();
    virtual void unk_235();
    virtual void unk_236();
    virtual void unk_237();
    virtual void unk_238();
    virtual void unk_239();
    virtual void unk_240();
    virtual void unk_241();
    virtual void unk_242();
    virtual void unk_243();
    virtual void unk_244();
    virtual void unk_245();
    virtual void unk_246();
    virtual void unk_247();
    virtual void unk_248();
    virtual void unk_249();
    virtual void unk_250();
    virtual void unk_251();
    virtual void unk_252();
    virtual void unk_253();
    virtual void unk_254();
    virtual void unk_255();
    virtual void unk_256();
    virtual void unk_257();
    virtual void unk_258();
    virtual void unk_259();
    virtual void unk_260();
    virtual void unk_261();
    virtual void unk_262();
    virtual void unk_263();
    virtual void unk_264();
    virtual void unk_265();
    virtual void unk_266();
    virtual void unk_267();
    virtual void unk_268();
    virtual void unk_269();
    virtual void unk_270();
    virtual void unk_271();
    virtual void unk_272();
    virtual void unk_273();
    virtual void unk_274();
    virtual NiPoint3 GetPoint(unsigned);
    char form[0x18];
    ReferenceCount refCount;
    char referenceFields[0x88];
    Cell* cell;
    char rotation[0x10];
    NiPoint3 position;
    char actorFields[0x224];
    Process* process;
    char combatFields[0x78];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > target;
    ACTOR_LOS_LOCATION CalculateLOS(Actor* apTarget, float afFOV);
};
struct CollisionFilter { unsigned short layer, group; };
struct TargetInfo {
    char metadata[0x50];
    unsigned flags;
};
struct CombatTarget {
    char targetFields[0x28];
    TargetInfo* info;
    TargetInfo* GetDetectionState() const { return info; }
};
struct HitReference {
    virtual void Destroy();
    virtual void Visit();
    virtual void* Type();
    virtual void DeleteThis();
    union {
        volatile long count;
        struct { unsigned short references, allocated; };
    };
    void Release() {
        if (!allocated)
            return;
        long before, after;
        do {
            before = count;
            unsigned diff = static_cast<unsigned>(before) ^ static_cast<unsigned>(before - 1);
            after = before ^ static_cast<long>(diff & 0xffffu);
        } while (_InterlockedCompareExchange(&count, after, before) != before);
        if ((static_cast<unsigned>(after) & 0xffffu) == 0)
            DeleteThis();
    }
};
struct Collector : hkBaseObject {
    char closestHit[0x90];
    ~Collector();
};
extern void* DAT_142c4a7c0;
inline Collector::~Collector() {
    *reinterpret_cast<void**>(this) = &DAT_142c4a7c0;
}
struct CollectorGuard {
    __declspec(align(16)) unsigned char buf[sizeof(Collector)];
    Collector* ptr() { return reinterpret_cast<Collector*>(buf); }
    ~CollectorGuard() { ptr()->Collector::~Collector(); }
};
struct RayQuery {
    char shape[0xc];
    unsigned filter;
    char shapeData[0x10];
    __m128 start, direction, inverse;
    char hitData[0x70];
    HitReference* hit;
    void* result;
    Collector* collector;
    unsigned mode;
    unsigned options;
    ~RayQuery() {
        if (hit)
            hit->Release();
    }
    void SetSegment(__m128 origin, __m128 end);
};
extern const __m128 DAT_143828480, DAT_142db9e90;
inline void RayQuery::SetSegment(__m128 origin, __m128 end) {
    start = origin;
    __m128 zero = _mm_setzero_ps();
    __m128 delta = _mm_sub_ps(end, origin);
    __m128 high = _mm_unpackhi_ps(delta, DAT_143828480);
    __m128 lanes = _mm_shuffle_ps(delta, high, _MM_SHUFFLE(3, 0, 1, 0));
    __m128 mask = _mm_cmpeq_ps(lanes, zero);
    direction = _mm_andnot_ps(mask, lanes);
    const __m128& clean = direction;
    __m128 estimate = _mm_rcp_ps(clean);
    __m128 refined = _mm_mul_ps(_mm_sub_ps(DAT_142db9e90, _mm_mul_ps(clean, estimate)), estimate);
    __m128i sign = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(clean), 31), 31);
    __m128 large = _mm_xor_ps(_mm_castsi128_ps(sign), _mm_set1_ps(3.40282002e38f));
    __m128 zeroLanes = _mm_cmpeq_ps(clean, zero);
    __m128 inv = _mm_or_ps(_mm_andnot_ps(zeroLanes, refined), _mm_and_ps(large, zeroLanes));
    inv.m128_u32[3] = 0x3f000000 | (_mm_movemask_ps(_mm_cmple_ps(zero, clean)) & 7);
    inverse = inv;
}
extern float DAT_143719968;
extern float DAT_145ac66e0, DAT_145ac6788, DAT_145ac66f4;
extern Actor* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;
extern unsigned DAT_1436e000c;
extern void* DAT_145aa4288;
extern void FUN_14001f760(RayQuery*);
extern Collector* FUN_14063b2c0(void*, Actor*);
extern void* FUN_140e72d50(Process*);
extern CollisionFilter* FUN_141d80640(void*, CollisionFilter*);


struct HandleEntry {
    volatile unsigned iHandleEntryBits;
    unsigned pad04;
    Actor* spPointer;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spOut) {
        unsigned iBits = aHandle.iBits;
        if (iBits != 0) {
            HandleEntry& rEntry = DAT_1438cd030[iBits & 0x1fffff];
            T* pObj = rEntry.spPointer;
            if (pObj) {
                _InterlockedIncrement(&pObj->refCount.count);
            }
            if (spOut.m_pObject) {
                spOut.m_pObject->refCount.Release();
            }
            spOut.m_pObject = pObj;
            if (!(rEntry.iHandleEntryBits & 0x4000000) ||
                (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
                ((rEntry.iHandleEntryBits >> 27) & 0x1f) != ((iBits >> 26) & 0x1f)) {
                aHandle.iBits = 0;
                if (spOut.m_pObject) {
                    spOut.m_pObject->refCount.Release();
                    spOut.m_pObject = 0;
                }
            }
        } else {
            if (spOut.m_pObject) {
                spOut.m_pObject->refCount.Release();
                spOut.m_pObject = 0;
            }
        }
        return spOut.m_pObject != 0;
    }
};
extern bool FUN_140e00cb0(Actor*, unsigned);
extern CombatTarget* FUN_140e46370(Process*, Actor*);
extern void* FUN_1400fbe70(void*, RayQuery*);
extern Actor* FUN_140408580(void*);
extern float FUN_141b8f780(NiPoint3*);
extern float FUN_1406c7d90(float, float);

static inline void SetPhysicsPoint(__m128& value, const NiPoint3& point) {
    value.m128_f32[0] = DAT_145ac66f4 * point.x;
    value.m128_f32[1] = DAT_145ac66f4 * point.y;
    value.m128_f32[2] = DAT_145ac66f4 * point.z;
    value.m128_f32[3] = 0;
}

// src: PC_PDB_2019 0x140daabe0
ACTOR_LOS_LOCATION Actor::CalculateLOS(Actor* apTarget, float afFOV) {
    if (!apTarget || !apTarget->Get3D() || !apTarget->process)
        return ACTOR_LOS_NONE;
    NiPoint3 targetPosition = apTarget->position;
    if (afFOV < 0.0f)
        afFOV = DAT_145ac66e0 * DAT_143719968;
    if (afFOV < DAT_145ac6788) {
        NiPoint3 delta(targetPosition.x - this->position.x, targetPosition.y - this->position.y, targetPosition.z - this->position.z);
        float angle = 0.0f;
        if (delta.x != 0.0f || delta.y != 0.0f) {
            float direction = FUN_141b8f780(&delta);
            angle = fabsf(FUN_1406c7d90(this->Heading(), direction));
        }
        if (angle >= afFOV * 0.5f)
            return ACTOR_LOS_NONE;
    }
    unsigned visiblePoint = 0;
    if (this->cell && this->cell->state == 8) {
        RayQuery ray;
        FUN_14001f760(&ray);
        CollectorGuard collectorGuard;
        Collector* collector = collectorGuard.ptr();
        FUN_14063b2c0(collector, apTarget);
        ray.collector = collector;
        ray.mode = 1;
        void* controller;
        CollisionFilter collision, empty;
        const CollisionFilter* filter;
        if (this->process && (controller = FUN_140e72d50(this->process)) != 0)
            filter = FUN_141d80640(controller, &collision);
        else {
            empty.layer = empty.group = 0;
            filter = &empty;
        }
        ray.filter = (static_cast<unsigned>(filter->group) << 16) | 41;
        __m128 start;
        SetPhysicsPoint(start, this->GetPoint(1));
        unsigned points[3] = {3, 2, 4};
        unsigned count = 3;
        NiPointer<Actor> spcurrentCombatTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(this->target, spcurrentCombatTarget);
        Actor* retained = spcurrentCombatTarget.m_pObject;
        __m128 destinations[3];
        if (apTarget != DAT_145aa4388 && apTarget != retained && this != DAT_1459d6fd0) {
            count = 1;
            points[0] = 2;
            SetPhysicsPoint(destinations[0], apTarget->GetPoint(2));
        } else {
            if (FUN_140e00cb0(this, DAT_1436e000c)) {
                CombatTarget* tracked = this->process ? FUN_140e46370(this->process, apTarget) : 0;
                TargetInfo* info = tracked ? tracked->GetDetectionState() : 0;
                if (info && (info->flags & 0x70) == 0x20) {
                    points[1] = 3;
                    points[0] = 2;
                }
            }
            for (unsigned i = 0; i < count; ++i) {
                SetPhysicsPoint(destinations[i], apTarget->GetPoint(points[i]));
            }
        }
        for (unsigned i = 0; i < count; ++i) {
            ray.SetSegment(start, destinations[i]);
            void* hit = FUN_1400fbe70(DAT_145aa4288, &ray);
            Actor* actor = hit ? FUN_140408580(hit) : 0;
            if (actor == apTarget || !hit) {
                visiblePoint = points[i];
                break;
            }
        }
    }
    return static_cast<ACTOR_LOS_LOCATION>(visiblePoint);
}
}   // namespace f4m_140daabe0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
