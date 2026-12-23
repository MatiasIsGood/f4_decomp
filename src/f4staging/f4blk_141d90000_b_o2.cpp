// src/f4staging/f4blk_141d90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141d9b5c0
namespace f4m_141d9b5c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern uint32_t DAT_1438cce00;

extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void* manager, uint32_t* state) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScopedMemoryContext_141d9b5c0
{
    explicit ScopedMemoryContext_141d9b5c0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141d9b5c0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    int refCount;   // 0x08
};

struct DamageImpactData
{
    char pad00[0x30];
    NiRefObject* spBody;    // 0x30
};

struct DamageImpactEntry
{
    void* key;                  // 0x00
    DamageImpactData* value;    // 0x08
    DamageImpactEntry* next;    // 0x10
};

struct DamageImpactMap
{
    char pad00[0xc];
    uint32_t capacity;          // 0x0c
    uint32_t freeCount;         // 0x10
    uint32_t freeIdx;           // 0x14
    char pad18[0x10];
    DamageImpactEntry* entries; // 0x28
};

class bhkCharacterController
{
public:
    void ClearHurtfulHits() throw();

    char pad00[0x3e8];
    DamageImpactMap DamageImpacts;
};

// src: PC_PDB_2019 0x141d9b5c0
void bhkCharacterController::ClearHurtfulHits() throw()
{
    ScopedMemoryContext_141d9b5c0 scope(0x35);
    DamageImpactMap& map = DamageImpacts;
    if (map.entries)
    {
        uint32_t n = map.capacity;
        if (n)
        {
            DamageImpactEntry* e = map.entries;
            do
            {
                n--;
                if (e->next)
                {
                    DamageImpactData* d = e->value;
                    if (d)
                    {
                        NiRefObject* body = d->spBody;
                        if (body && AtomicDecrement((long*)&body->refCount) == 0)
                            body->DeleteThis();
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        DAT_1438cc980.Deallocate(d, true);
                    }
                    e->next = 0;
                }
                e++;
            } while (n);
        }
    }
    else
        map.capacity = 0;
    map.freeCount = map.capacity;
    map.freeIdx = map.capacity;
}
}   // namespace f4m_141d9b5c0

// @f4 0x141d9b6c0
namespace f4m_141d9b6c0 {
struct Listener_141d9b6c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Changed();
};

// Sets or clears flag 0x20000 of the object's flags (+0x300) and tells its listener (+0x268).
void FUN_141d9b6c0(char* object, bool enable)
{
    if (enable) {
        *reinterpret_cast<uint32_t*>(object + 0x300) |= 0x20000;
        (*reinterpret_cast<Listener_141d9b6c0**>(object + 0x268))->Changed();
    } else {
        *reinterpret_cast<uint32_t*>(object + 0x300) &= ~0x20000u;
        (*reinterpret_cast<Listener_141d9b6c0**>(object + 0x268))->Changed();
    }
}
}   // namespace f4m_141d9b6c0

// @f4 0x141d9b700
namespace f4m_141d9b700 {
// Havok 2014.1 types, as far as this function needs them.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hkBitFieldStorage
{
    hkArray<hkUint32> m_words;
    int m_numBits;
};

struct hkBitField
{
    hkBitFieldStorage m_storage;

    __forceinline int getSize() const { return m_storage.m_numBits; }
    __forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }
};

class hknpBodyManager
{
public:
    // One property's values for all bodies, with a bit per body that has one.
    struct PropertyBuffer
    {
        int m_propertySize;
        int m_capacity;
        hkBitField m_occupancy;
        void** m_properties;
    };

    char pad[0x58];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap; // 0x58, by property key

    // The address of a body's value for a property, or null when the body has none.
    __forceinline void* const* getProperty(hknpBodyId id, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
            return 0;
        if ((unsigned int)buffer->m_occupancy.getSize() <= id.value() || !buffer->m_occupancy.get(id.value()))
            return 0;
        return &buffer->m_properties[id.value()];
    }
};

class hknpBSWorld
{
public:
    hknpBodyManager m_bodyManager; // 0x000
    char pad[0x690 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    const hknpBodyManager& getBodyManager() const { return m_bodyManager; }

    __forceinline void* const* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).acquireReadAccess();
        void* const* p = getBodyManager().getProperty(id, key);
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).releaseReadAccess();
        return p;
    }
};

class bhkCharacterController
{
public:
    static void* FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
};

// The game object stored on a physics body under a property key, or null.
// src: PC_PDB_2019 0x141d9b700
void* bhkCharacterController::FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId)
{
    const hknpBodyId id = arBodyId;
    if (id.isValid())
    {
        void* const* pProperty = apWorld->getBodyProperty(id, (unsigned short)aiKey);
        if (pProperty)
            return *pProperty;
    }
    return 0;
}
}   // namespace f4m_141d9b700

// @f4 0x141d9b7c0
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141d9b7c0 {
#define hkSse_floatTwo DAT_142db9e90

extern float DAT_146543df0; // Minimum mass for a dynamic body to hurt a character.

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4 };
    char transform[0x40];
    unsigned int flags;
    unsigned int collisionFilterInfo;
};

class hknpMotion {
public:
    char centerOfMassAndOrientation[0x20];
    hkHalf inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

class bhkCharacterController {
public:
    static bool IsHurtfulBody(const hknpBody& body, const hknpMotion& motion);
};

// src: PC_PDB_2019 0x141d9b7c0
bool bhkCharacterController::IsHurtfulBody(const hknpBody& body, const hknpMotion& motion)
{
    enum { LayerMask = 0x7F, ProjectileLayer = 6 };
    return (body.flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC)) &&
           (((body.flags & hknpBody::IS_DYNAMIC) && !(body.flags & hknpBody::IS_KEYFRAMED) &&
             motion.getMass() >= DAT_146543df0) ||
            (body.collisionFilterInfo & LayerMask) == ProjectileLayer);
}
}   // namespace f4m_141d9b7c0
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141d9b830
namespace f4m_141d9b830 {
// Tells whether a kind (1 to 39) is enabled by a set of four switches; kinds outside that range are always enabled.

// Four on/off switches.
struct Unknown141d9b830Flags {
    bool unk0;
    bool unk1;
    bool unk2;
    bool unk3;
};

bool FUN_141d9b830(int kind, const Unknown141d9b830Flags* flags)
{
    bool enabled = true;
    switch (kind) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 15:
    case 18:
    case 19:
    case 20:
    case 21:
    case 25:
    case 29:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
        enabled = false;
        break;
    case 12:
    case 14:
    case 16:
    case 22:
    case 23:
    case 24:
        enabled = flags->unk0;
        break;
    case 8:
    case 30:
    case 32:
    case 33:
        enabled = flags->unk1;
        break;
    case 17:
        enabled = flags->unk2;
        break;
    case 1:
    case 2:
    case 3:
    case 9:
    case 13:
    case 26:
    case 27:
    case 28:
    case 31:
        enabled = flags->unk3;
        break;
    }
    return enabled;
}
}   // namespace f4m_141d9b830
