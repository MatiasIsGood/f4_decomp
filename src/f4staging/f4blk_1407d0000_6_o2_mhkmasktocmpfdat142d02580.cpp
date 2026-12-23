// src/f4staging/f4blk_1407d0000_6_o2_mhkmasktocmpfdat142d02580.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d02580
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C" { extern const __declspec(align(16)) int DAT_142d02580[16 * 4]; }

// @f4 0x1407d6ce0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1407d6ce0 {
#define HK_MASKTOCMP_F DAT_142d02580

#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char pad44[0x90 - 0x44];
    bool isValid() const { return (m_flags & 3) != 0; }
};

class hknpBSWorld {
public:
    char pad000[0x20];
    hkArray<hknpBody> m_bodies;
    char pad030[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_check;

    struct ReadAccess {
        hknpThreadSafetyCheck* check;
        __forceinline ReadAccess(hknpThreadSafetyCheck* c) throw() : check(c) { check->acquireReadAccess(); }
        __forceinline void Release() throw() { check->releaseReadAccess(); }
    };
    __forceinline unsigned isBodyValid(hknpBodyId aId) const throw() {
        ReadAccess access(&m_check);
        unsigned valid = aId.isValid() && aId.value() < (unsigned)m_bodies.getCapacity() && m_bodies[(int)aId.value()].isValid();
        access.Release();
        return valid;
    }
    __forceinline const hknpBody& getBody(hknpBodyId aId) const throw() {
        ReadAccess access(&m_check);
        const hknpBody& body = m_bodies[(int)aId.value()];
        access.Release();
        return body;
    }
};

struct BodyIdSet {
    struct Entry {
        hknpBodyId key;
        Entry* next;
    };
    unsigned pad00;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b107a0(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
extern bool FUN_1407daa20(void* self, const hknpBodyId& arElem) throw();

extern BodyIdSet DAT_14374a1c0;
extern unsigned char DAT_14374a1e8[];
extern hkVector4f DAT_145a57a60;
extern float DAT_145a57a3c;
extern float DAT_14372b460;
extern float DAT_145a57a48;

static __forceinline bool Contains(const BodyIdSet& set, const hknpBodyId& key) throw() {
    unsigned hash;
    FUN_141b107a0(hash, key.value(), 0);
    if (set.entries) {
        const BodyIdSet::Entry* cursor = set.entries + ((set.capacity - 1) & size_t(hash));
        if (cursor && cursor->next) {
            do {
                if (cursor->key.value() == key.value())
                    return true;
                cursor = cursor->next;
            } while (cursor && cursor != set.sentinel);
        }
    }
    return false;
}

namespace BGSWaterCollisionManager {
// src: PC_PDB_2019 0x1407d6ce0
bool ShouldProcessBody(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld, float afWaterHeight) {
    if (apPhysicsWorld) {
        if (!apPhysicsWorld->isBodyValid(aBodyId))
            return false;
        if (Contains(DAT_14374a1c0, aBodyId))
            return false;
        hkVector4f position = apPhysicsWorld->getBody(aBodyId).m_transform.getTranslation();
        hkVector4f offset;
        offset.setSub(position, DAT_145a57a60);
        if (!(DAT_145a57a3c >= offset.lengthSquared<3>().getReal())) {
            FUN_1407daa20(DAT_14374a1e8, aBodyId);
            return false;
        }
        if (!(DAT_145a57a48 * DAT_14372b460 + afWaterHeight >= position.getComponent(2).getReal()))
            return FUN_1407daa20(DAT_14374a1e8, aBodyId);
        return true;
    }
    return false;
}
}
}   // namespace f4m_1407d6ce0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
