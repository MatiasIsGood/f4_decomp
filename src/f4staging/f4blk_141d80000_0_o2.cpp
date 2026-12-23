// src/f4staging/f4blk_141d80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiRefObject.h"

// @f4 0x141d80350
namespace f4m_141d80350 {
struct hknpBodyId { hknpBodyId() : value(0x7fffffff) {} uint32_t value; };
struct hknpActivationBehavior { enum Enum { KEEP_ACTIVATION = 0, ACTIVATE = 1 }; };
class hkTransformf { public: char pad[64]; };

class hknpBSWorld
{
public:
    void setBodyTransform(hknpBodyId id, const hkTransformf& t, hknpActivationBehavior::Enum b);
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int idx) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    char pad00[0x20];
    bhkPhysicsSystem* spSystem;   // 0x20
    unsigned int uiSystemBodyIdx; // 0x28

    bool SetTransform(const hkTransformf& arTransf);
};

// src: PC_PDB_2019 0x141d80350
bool bhkNPCollisionObject::SetTransform(const hkTransformf& arTransf)
{
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
        spSystem->accessWorld()->setBodyTransform(id, arTransf, hknpActivationBehavior::ACTIVATE);
        return true;
    }
    return false;
}
}   // namespace f4m_141d80350

// @f4 0x141d803e0
namespace f4m_141d803e0 {
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int v) : m_value(v) {}
    bool operator==(const hknpBodyId& o) const { return m_value == o.m_value; }
    unsigned int m_value;
};

class hknpThreadSafetyCheck
{
public:
    class ReadAccess
    {
    public:
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    private:
        ReadAccess& operator=(const ReadAccess&);
    };

    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    uint32_t unk2C[21];

    hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkSimdFloat32 getMass() const
    {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};

struct hknpMotionId
{
    int m_value;
};

class hknpBody
{
public:
    uint64_t unk00[13];
    hknpMotionId m_motionId;
};

class hknpBSWorld
{
public:
    const hknpMotion& getMotion(hknpMotionId id) const
    {
        hknpThreadSafetyCheck::ReadAccess check(m_threadSafetyCheck);
        return m_motions[id.m_value];
    }

    uint64_t unk00[28];
    hknpMotion* m_motions;
    uint64_t unkE8[181];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    float GetMassFromSystemData() const;
    float GetMass() const;

    const bhkPhysicsSystem* GetSystem() const { return spSystem; }

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }

    uint64_t unk00[4];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d803e0
float bhkNPCollisionObject::GetMass() const
{
    float mass = 0.0f;
    if (spSystem->getWorld())
    {
        const hknpMotion& motion = GetSystem()->getWorld()->getMotion(GetBody()->m_motionId);
        if (motion.m_firstAttachedBodyId == GetBodyId())
        {
            mass = motion.getMass().getReal();
        }
    }
    else
    {
        mass = GetMassFromSystemData();
    }
    return mass;
}
}   // namespace f4m_141d803e0

// @f4 0x141d804e0
namespace f4m_141d804e0 {
struct hknpMotionId {
    uint32_t m_value;
};

class hknpBody {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    hknpMotionId m_motionId;
};

class hknpMotion {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    hkHalf m_inverseInertiaAndMass[4];
};

class hknpBSWorld {
public:
    hknpMotion& accessMotion(hknpMotionId aId);
};

class bhkPhysicsSystem {
public:
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class bhkNPCollisionObjectBase {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    NiPointer<bhkPhysicsSystem> spSystem;
    uint32_t uiSystemBodyIdx;

    const hknpBody* GetBody() const;
    bool SetMass(float afMass);
};

// src: PC_PDB_2019 0x141d804e0
bool bhkNPCollisionObject::SetMass(float afMass) {
    if (spSystem->getWorld()) {
        float fInvMass = afMass > 0.0f ? (1.0f / afMass) : 0.0f;
        hkSimdFloat32 invMass;
        invMass.m_real = _mm_set1_ps(fInvMass);
        hknpMotion& rMotion = spSystem->accessWorld()->accessMotion(GetBody()->m_motionId);

        hkVector4f invInertia;
        invInertia.load<4>(rMotion.m_inverseInertiaAndMass);
        hkSimdFloat32 oldInvMass = invInertia.getComponent<3>();
        hkSimdFloat32 scale;
        scale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(oldInvMass);
        scale.mul(invMass);
        invInertia.mul(scale);
        invInertia.setComponent<3>(invMass);
        invInertia.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_NEAREST>(rMotion.m_inverseInertiaAndMass);
        return true;
    }
    return false;
}
}   // namespace f4m_141d804e0

// @f4 0x141d80640
namespace f4m_141d80640 {
// src: PC_PDB_2019 0x141d80640
// BSHavok/bhkNPCollisionObject.cpp: the filter comes from the live body when the system is in a world,
// otherwise from the system's body construction info.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int value() const { return m_serialAndIndex; }

    uint32_t m_serialAndIndex;
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    char m_pad[0x44];
    uint32_t m_collisionFilterInfo;     // 0x44
    char m_pad2[0x48];
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char m_pad[0x20];
    hkArray<hknpBody> m_bodies;                         // 0x020
    char m_pad2[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: Havok (hknpBodyCinfo, reduced)
struct hknpBodyCinfo
{
    char m_pad[0x14];
    uint32_t m_collisionFilterInfo;     // 0x14
};

// src: PC_PDB_2019 (bhkPhysicsSystem, reduced)
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
    const hknpBodyCinfo* FUN_141d83fb0(unsigned int auiIndex) const;
};

// src: Gamebryo (NiPointer, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CFilter)
class CFilter
{
public:
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}

    unsigned int uiFilter;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;

    char m_pad[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

CFilter bhkNPCollisionObject::GetCollisionFilterInfo() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    if (spSystem)
    {
        if (bodyId.isValid() && spSystem->getWorld())
        {
            return CFilter(spSystem->getWorld()->getBody(bodyId).m_collisionFilterInfo);
        }
        return CFilter(spSystem->FUN_141d83fb0(uiSystemBodyIdx)->m_collisionFilterInfo);
    }
    return CFilter(0xffffffff);
}
}   // namespace f4m_141d80640

// @f4 0x141d80740
namespace f4m_141d80740 {
class NiAVObject;
class NiObject : public NiRefObject {};
class NiCollisionObject : public NiObject {
protected:
    NiAVObject* m_pkSceneObject;
};
template <class T, class Owner> class NiTFlags {
    T m_value;
};
class bhkNPCollisionObjectBase : public NiCollisionObject {
protected:
    NiTFlags<unsigned short, bhkNPCollisionObjectBase> flags;
};
template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() : hkHandle(InvalidValue) {}
};

class CFilter {
public:
    unsigned int uiFilter;
};
class hknpWorld {
public:
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES };
};
class hknpBSWorld : public hknpWorld {
public:
    void setBodyCollisionFilterInfo(hknpBodyId bodyId, hkUint32 info, RebuildCachesMode mode);
};
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    virtual bool SetCollisionFilterInfo(CFilter filter);
    hknpBodyId GetBodyId() const
    {
        return system ? system->GetBodyId(bodyIndex) : hknpBodyId();
    }
private:
    NiPointer<bhkPhysicsSystem> system;
    unsigned int bodyIndex;
};

// src: PC_PDB_2019 0x141d80740
bool bhkNPCollisionObject::SetCollisionFilterInfo(CFilter filter)
{
    const hknpBodyId bodyId = GetBodyId();
    if (!bodyId.isValid() || !system->getWorld())
        return false;
    system->accessWorld()->setBodyCollisionFilterInfo(bodyId, filter.uiFilter, hknpWorld::REBUILD_COLLISION_CACHES);
    return true;
}
}   // namespace f4m_141d80740

// @f4 0x141d80870
namespace f4m_141d80870 {
struct Item_141d80870
{
    char pad00[0x70];
    uint16_t index;             // 0x70
};

struct Row_141d80870
{
    char pad00[0x10];
    uint8_t flag;               // 0x10
    char pad11[0x3f];
};

struct Table_141d80870
{
    char pad00[0x28];
    Row_141d80870* rows;        // 0x28
};

struct Context_141d80870
{
    char pad00[0x5c8];
    Table_141d80870* table;     // 0x5c8
    char pad5d0[0xc0];
    char lock[1];               // 0x690
};

struct Info_141d80870
{
    char pad00[0x12];
    uint16_t id;                // 0x12
};

class Owner_141d80870
{
public:
    bool FUN_141d80870();

    char pad00[0x20];
    void* source;               // 0x20
    uint32_t key;               // 0x28
};

Context_141d80870* FUN_141d83de0(void* source) throw();
Info_141d80870* FUN_141d83fb0(void* source, uint32_t key) throw();
Row_141d80870* FUN_141d83ff0(void* source, uint32_t id) throw();
void FUN_1414b2500(void* lock) throw();
void FUN_1414b2640(void* lock) throw();
Item_141d80870* FUN_141d7f660(Owner_141d80870* owner) throw();

struct AutoLock_141d80870
{
    explicit AutoLock_141d80870(void* l) throw() : lock(l) { FUN_1414b2500(lock); }
    ~AutoLock_141d80870() throw() { FUN_1414b2640(lock); }
    void* lock;
};
bool Owner_141d80870::FUN_141d80870()
{
    bool result;
    if (FUN_141d83de0(source))
    {
        Context_141d80870* context = FUN_141d83de0(source);
        Table_141d80870* table;
        {
            AutoLock_141d80870 guard(context->lock);
            table = context->table;
        }
        result = table->rows[FUN_141d7f660(this)->index].flag != 0;
    }
    else
    {
        Info_141d80870* info = FUN_141d83fb0(source, key);
        result = FUN_141d83ff0(source, info->id)->flag != 0;
    }
    return result;
}
}   // namespace f4m_141d80870

// @f4 0x141d80920
namespace f4m_141d80920 {
struct IdEntry {
    char pad00[8];
    uint32_t id;
    uint32_t refCount;
};

struct IdEntryList;

uint32_t FUN_141d84050(IdEntryList* list);
IdEntry* FUN_141d84010(IdEntryList* list, uint32_t index);

struct IdEntryOwner {
    char pad00[0x20];
    IdEntryList* entries;
    uint32_t id;
};

// src: reasoned name (true when the list holds an entry with this owner's id and no references)
bool IdEntryOwner_HasFreeEntry(IdEntryOwner* owner)
{
    bool found = false;
    if (owner->entries) {
        uint32_t count = FUN_141d84050(owner->entries);
        for (uint32_t i = 0; i < count && !found; ++i) {
            IdEntry* entry = FUN_141d84010(owner->entries, i);
            if (entry->refCount == 0 && entry->id == owner->id) {
                found = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_141d80920

// @f4 0x141d809c0
namespace f4m_141d809c0 {
struct Item {
    void** obj;
};

uint32_t FUN_141d84050(void* a);
uint8_t* FUN_141d84010(void* a, uint32_t i);

struct Holder {
    uint8_t pad0[0x20];
    void* list;
    uint32_t key;
};

struct Entry {
    void** obj;
    uint32_t a;
    uint32_t b;
};

bool FUN_141d809c0(Holder* h)
{
    if (h->list)
    {
        uint32_t n = FUN_141d84050(h->list);
        uint32_t i = 0;
        if (n != 0)
        {
            do
            {
                Entry* e = (Entry*)FUN_141d84010(h->list, i);
                uint32_t k = h->key;
                if (e->a == k || e->b == k)
                {
                    typedef int (*Fn)(void*);
                    void** vt = (void**)*e->obj;
                    if (((Fn)vt[4])(e->obj) != 11)
                        return true;
                }
                i++;
            } while (i < n);
        }
    }
    return false;
}
}   // namespace f4m_141d809c0

// @f4 0x141d80a50
namespace f4m_141d80a50 {
// The container that is scanned.  src: reasoned name
struct EntryContainer;

// One entry of the container; the value compared below sits at +0x08.
// src: reasoned name
struct ContainerEntry {
    char pad00[8];
    uint32_t value;  // +0x08
};

// The object holding the container and the value it looks for.  src: reasoned name
struct EntryHolder {
    char pad00[0x20];
    EntryContainer* container;  // +0x20
    uint32_t wanted;            // +0x28
};

extern "C" uint32_t FUN_141d84050(EntryContainer* container);
extern "C" ContainerEntry* FUN_141d84010(EntryContainer* container, uint32_t index);

// Tells whether the container holds an entry whose value matches the holder's.
// src: reasoned name
bool HasWantedEntry(EntryHolder* self)
{
    bool found = false;

    if (self->container != NULL) {
        uint32_t count = FUN_141d84050(self->container);

        for (uint32_t index = 0; index < count && !found; ++index) {
            ContainerEntry* entry = FUN_141d84010(self->container, index);
            if (entry->value == self->wanted)
                found = true;
        }
    }

    return found;
}
}   // namespace f4m_141d80a50

// @f4 0x141d80ae0
namespace f4m_141d80ae0 {
class hknpBSWorld;

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpBody
{
public:
    unsigned char pad00[0x60];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
};

struct hknpMotionId
{
    unsigned int m_value;
    bool isValid() const { return m_value != 0x7fffffff; }
    bool operator==(hknpMotionId r) const { return m_value == r.m_value; }
};
struct hknpBodyCinfo
{
    unsigned char pad00[0xc];
    hknpMotionId m_motionId;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    
};

const hknpBodyCinfo* FUN_141d83fb0(const bhkPhysicsSystem* apSystem, unsigned int auiIndex);
unsigned int FUN_141d84030(const bhkPhysicsSystem* apSystem);

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;

    const hknpBody* GetBody() const;
    bool IsCompoundBody() const;
};

// src: PC_PDB_2019 0x141d80ae0
bool bhkNPCollisionObject::IsCompoundBody() const
{
    bool bResult = false;
    if (spSystem)
    {
        if (spSystem->getWorld() && GetBody())
        {
            const hknpBody* pBody = GetBody();
            bResult = pBody->m_nextAttachedBodyId.m_serialAndIndex != pBody->m_id.m_serialAndIndex
                && pBody->m_nextAttachedBodyId.m_serialAndIndex != 0x7fffffff;
        }
        else
        {
            hknpMotionId motionId = FUN_141d83fb0(spSystem, uiSystemBodyIdx)->m_motionId;
            if (motionId.isValid())
            {
                unsigned int uiCount = FUN_141d84030(spSystem);
                for (unsigned int i = 0; i < uiCount && !bResult; ++i)
                {
                    if (i != uiSystemBodyIdx)
                        bResult = FUN_141d83fb0(spSystem, i)->m_motionId == motionId;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141d80ae0

// @f4 0x141d80bf0
namespace f4m_141d80bf0 {
struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    explicit hknpBodyId(uint32_t aVal) : m_serialAndIndex(aVal) {}

    bool operator==(const hknpBodyId& aOther) const
    {
        return m_serialAndIndex == aOther.m_serialAndIndex;
    }

    uint32_t m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadAccess
{
    hknpReadAccess(hknpThreadSafetyCheck& aCheck) : m_check(aCheck)
    {
        m_check.acquireReadAccess();
    }
    ~hknpReadAccess()
    {
        m_check.releaseReadAccess();
    }
    hknpThreadSafetyCheck& m_check;
};

class hknpMotion
{
public:
    uint8_t pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;
    uint8_t pad2C[0x54];
};

struct hknpMotionId
{
    int32_t m_value;
};

class hknpBody
{
public:
    uint8_t pad00[0x68];
    hknpMotionId m_motionId;
};

class hknpBSWorld
{
public:
    uint8_t pad00[0xe0];
    hknpMotion* m_motions;
    uint8_t padE8[0x5a8];
    mutable hknpThreadSafetyCheck m_safetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(uint32_t auiBodyIdx) const;
};

class bhkNPCollisionObjectBase
{
public:
    uint8_t pad00[0x20];
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    const hknpBody* GetBody() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    bool IsBodyFirstAttachedToMotion() const;

    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80bf0
bool bhkNPCollisionObject::IsBodyFirstAttachedToMotion() const
{
    bool bResult = false;
    if (spSystem && spSystem->getWorld() && GetBody())
    {
        hknpBodyId bodyId = GetBodyId();
        const bhkPhysicsSystem* pSystem = spSystem;
        hknpMotionId motionId = GetBody()->m_motionId;
        const hknpBSWorld* pWorld = pSystem->getWorld();
        const hknpMotion* pMotion;
        {
            hknpReadAccess guard(pWorld->m_safetyCheck);
            pMotion = &pWorld->m_motions[motionId.m_value];
        }
        bResult = (pMotion->m_firstAttachedBodyId == bodyId);
    }
    return bResult;
}
}   // namespace f4m_141d80bf0

// @f4 0x141d80cd0
namespace f4m_141d80cd0 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyStaticOrKeyframed() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80cd0
bool bhkNPCollisionObject::IsBodyStaticOrKeyframed() const
{
    bool bResult = true;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_flags & 5) != 0;
    }
    return bResult;
}
}   // namespace f4m_141d80cd0

// @f4 0x141d80d70
namespace f4m_141d80d70 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check
struct ReadAccessScope_141d80d70
{
    explicit ReadAccessScope_141d80d70(hknpThreadSafetyCheck& arCheck) throw() : check(arCheck) { check.acquireReadAccess(); }
    ~ReadAccessScope_141d80d70() throw() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    int value() const { return (int)m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

struct hknpBody
{
    bool isStatic() const { return m_flags & 1 ? true : false; }

    char pad00[0x40];
    unsigned int m_flags;               // 0x40
    char pad44[0x4c];
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessScope_141d80d70 scope(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    char pad00[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyStatic() const;

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

// src: PC_PDB_2019 0x141d80d70
bool bhkNPCollisionObject::IsBodyStatic() const
{
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
        return spSystem->getWorld()->getBody(id).isStatic();
    }
    return true;
}
}   // namespace f4m_141d80d70

// @f4 0x141d80e10
namespace f4m_141d80e10 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyKeyframed() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80e10
bool bhkNPCollisionObject::IsBodyKeyframed() const
{
    bool bResult = true;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_flags & 4) != 0;
    }
    return bResult;
}
}   // namespace f4m_141d80e10

// @f4 0x141d80eb0
namespace f4m_141d80eb0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check
struct ReadAccessScope_141d80d70
{
    explicit ReadAccessScope_141d80d70(hknpThreadSafetyCheck& arCheck) throw() : check(arCheck) { check.acquireReadAccess(); }
    ~ReadAccessScope_141d80d70() throw() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    int value() const { return (int)m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

struct hknpBody
{
    bool isActive() const { return (m_flags >> 3) & 1; }

    char pad00[0x40];
    unsigned int m_flags;               // 0x40
    char pad44[0x4c];
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessScope_141d80d70 scope(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    char pad00[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class bhkNPCollisionObject
{
public:
    bool IsActive() const;

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

// src: PC_PDB_2019 0x141d80eb0
bool bhkNPCollisionObject::IsActive() const
{
    bool bActive = false;
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
        bActive = spSystem->getWorld()->getBody(id).isActive();
    }
    return bActive;
}
}   // namespace f4m_141d80eb0

// @f4 0x141d80f50
namespace f4m_141d80f50 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned int unk68;
    unsigned int m_broadPhaseId;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsAddedToWorld() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80f50
bool bhkNPCollisionObject::IsAddedToWorld() const
{
    bool bResult = false;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_broadPhaseId + 1 != 0);
    }
    return bResult;
}
}   // namespace f4m_141d80f50

// @f4 0x141d80ff0
namespace f4m_141d80ff0 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsPendingAddToWorld() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80ff0
bool bhkNPCollisionObject::IsPendingAddToWorld() const
{
    if (spSystem && spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        if ((body.m_flags & 0x40000) != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_141d80ff0
