// src/f4staging/f4blk_141d70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "NiRefObject.h"

// @f4 0x141d7f260
namespace f4m_141d7f260 {
class bhkNPCollisionObject;

bhkNPCollisionObject* FUN_141d7f260(bhkNPCollisionObject* self)
{
    return self;
}
}   // namespace f4m_141d7f260

// @f4 0x141d7f270
namespace f4m_141d7f270 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_141d7f270(Obj* self) { return self->m_value; }
}   // namespace f4m_141d7f270

// @f4 0x141d7f280
namespace f4m_141d7f280 {
class bhkNPCollisionObject;
struct hknpBodyId { unsigned int value; };
class hknpThreadSafetyCheck { public: void acquireReadAccess(); void releaseReadAccess(); };
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct hknpBody {  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; bhkNPCollisionObject* userData; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.value)]; } };
class hknpBSWorld:public hknpWorld {};
class bhkNPCollisionObject { public: static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld,const hknpBodyId& aBodyId); };
// src: PC_PDB_2019 0x141d7f280
bhkNPCollisionObject* bhkNPCollisionObject::Getbhk(const hknpBSWorld* apWorld,const hknpBodyId& aBodyId) {
 if(!apWorld || aBodyId.value==0x7fffffff) return 0; return apWorld->getBody(aBodyId).userData;
}
}   // namespace f4m_141d7f280

// @f4 0x141d7f2f0
namespace f4m_141d7f2f0 {
struct EntryLock;

void FUN_1414b2500(EntryLock* lock) throw();
void FUN_1414b2640(EntryLock* lock) throw();

// Holds the lock for the lifetime of the object.
struct EntryLocker
{
    EntryLock* lock;

    explicit EntryLocker(EntryLock* held) : lock(held) { FUN_1414b2500(lock); }
    ~EntryLocker() { FUN_1414b2640(lock); }
};

// One 0x90-byte entry; only its value at 0x88 is read here.
struct Entry
{
    uint8_t pad00[0x88];
    void* value;  // 0x88
};

struct EntryLock
{
    uint8_t lockData[0x8];
};

// Entry table guarded by its lock at 0x690.
struct EntryTable
{
    uint8_t pad000[0x20];
    Entry* entries;  // 0x20
    uint8_t pad028[0x668];
    EntryLock lock;  // 0x690
};

struct TableOwner
{
    uint8_t pad00[0x60];
    EntryTable* table;  // 0x60
};

// Returns the value of the entry the handle names, or null for a missing owner, table or invalid handle.
void* FUN_141d7f2f0(TableOwner* owner, const int* handle)
{
    if (owner)
    {
        EntryTable* table = owner->table;
        if (table)
        {
            int index = *handle;
            if (index != 0x7fffffff)
            {
                Entry* entry;
                {
                    EntryLocker locker(&table->lock);
                    entry = &table->entries[index];
                }
                return entry->value;
            }
        }
    }
    return 0;
}
}   // namespace f4m_141d7f2f0

// @f4 0x141d7f370
namespace f4m_141d7f370 {
struct FUN_141d7f370_Object
{
    uint8_t unk00[0x100];
    void* unk_100;
};

struct FUN_141d7f370_Target
{
    void* vtable;
    uint8_t unk08[0xc8];
    void* func;
};

extern "C" int32_t FUN_141d7f370(FUN_141d7f370_Object* self)
{
    if (self != nullptr)
    {
        void* target = self->unk_100;
        if (target != nullptr)
        {
            FUN_141d7f370_Target* targetObj = (FUN_141d7f370_Target*)target;
            void** vtable = (void**)targetObj->vtable;
            typedef int32_t (*VFn)(void*);
            return ((VFn*)vtable)[0xc8 / 8](targetObj);
        }
    }

    return 0;
}
}   // namespace f4m_141d7f370

// @f4 0x141d7f3a0
namespace f4m_141d7f3a0 {
struct __declspec(align(16)) Transform_141d7f3a0 { __m128 r0; __m128 r1; __m128 r2; union { __m128 r3; __m128i r3i; }; };

struct Body_141d7f3a0 { char pad[0x70]; __m128 r0; __m128 r1; __m128 r2; __m128 r3; };
struct Result_141d7f3a0 { char pad[0x88]; void* owner; };

extern __declspec(align(16)) const __m128 DAT_142c49380;
extern __declspec(align(16)) const __m128 DAT_146543d60;
extern __declspec(align(16)) const __m128i DAT_142c48f50;
extern __declspec(align(16)) const __m128 DAT_143828620;
extern __declspec(align(16)) const __m128 DAT_143828630;
extern __declspec(align(16)) const __m128 DAT_143828640;

void FUN_1416a3a90(Transform_141d7f3a0* t);
bool FUN_141d83ce0(void* p);
void FUN_141d83bd0(void* p, void* arg, const Transform_141d7f3a0* t);
Result_141d7f3a0* FUN_141d7f710(void* self);

class Object_141d7f3a0
{
public:
    char pad00[0x10];
    Body_141d7f3a0* body;   // 0x10
    void* handle;           // 0x18 (unused)
    void* shape;            // 0x20
    void FUN_141d7f3a0(void* arg);
};

void Object_141d7f3a0::FUN_141d7f3a0(void* arg)
{
    if (shape) {
        if (!FUN_141d83ce0(shape)) {
            Transform_141d7f3a0 t;
            Body_141d7f3a0* b = body;
            if (b) {
                t.r0 = _mm_and_ps(b->r0, DAT_142c49380);
                t.r1 = _mm_and_ps(b->r1, DAT_142c49380);
                t.r2 = _mm_and_ps(b->r2, DAT_142c49380);
                t.r3i = _mm_or_si128(_mm_castps_si128(_mm_mul_ps(b->r3, DAT_146543d60)), DAT_142c48f50);
                FUN_1416a3a90(&t);
            } else {
                t.r0 = DAT_143828620;
                t.r1 = DAT_143828630;
                t.r2 = DAT_143828640;
                t.r3 = _mm_setzero_ps();
            }
            FUN_141d83bd0(shape, arg, &t);
        }
        FUN_141d7f710(this)->owner = this;
    }
}
}   // namespace f4m_141d7f3a0

// @f4 0x141d7f490
namespace f4m_141d7f490 {
// Does nothing (an empty override or callback).
void FUN_141d7f490()
{
}
}   // namespace f4m_141d7f490

// @f4 0x141d7f4a0
namespace f4m_141d7f4a0 {
// Does nothing (an empty override or callback).
void FUN_141d7f4a0()
{
}
}   // namespace f4m_141d7f4a0

// @f4 0x141d7f4b0
namespace f4m_141d7f4b0 {
// Does nothing (an empty override or callback).
void FUN_141d7f4b0()
{
}
}   // namespace f4m_141d7f4b0

// @f4 0x141d7f4c0
namespace f4m_141d7f4c0 {
// src: PDB 1.10.155 bhkNPCollisionObject::AddToWorld

struct bhkPhysicsSystem {
    char pad[0x18];
    void* spSystemInstance;
};

struct hknpBSWorld;

struct bhkWorld {
    char pad[0x60];
    hknpBSWorld* spWorldNP;
};

struct __declspec(align(16)) hkVector4f {
    union {
        float v[4];
        __m128 m_quad;
        __m128i m_quad_i;
    };
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct __declspec(align(16)) hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hknpBodyId {
    uint32_t m_value;
};

struct hknpBody {
    char pad[0x88];
    uint64_t m_userData;
};

struct hknpBSWorld {
    char pad0[0x20];
    hknpBody* m_bodies;
    char pad1[0x690 - 0x28];
    char m_threadSafetyCheck;
};

struct bhkNPCollisionObject {
    void** __vftable;
    char pad_08[8];
    __m128* m_pkSceneObject;
    char pad_18[8];
    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;

    void AddToWorld(bhkWorld* arWorld);
};

extern const __m128i DAT_142c48f50;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
extern const __m128 DAT_146543d60;

bool FUN_140debcb0(bhkWorld* world, uint32_t bodyId);
void FUN_1414b2700(void* threadSafetyCheck);
void FUN_1414b28c0(void* threadSafetyCheck);
void FUN_141d83d10(bhkPhysicsSystem* system, hknpBodyId* bodyId, uint32_t bodyIdx);
void* FUN_141d83de0(bhkPhysicsSystem* system);
void FUN_141d83e30(bhkPhysicsSystem* system);
void FUN_141d83ed0(bhkPhysicsSystem* system, bhkWorld* world, hkTransformf* transform);

void bhkNPCollisionObject::AddToWorld(bhkWorld* arWorld) {
    bhkPhysicsSystem* system = this->spSystem;
    hknpBSWorld* worldNP = arWorld->spWorldNP;

    if (system != nullptr && this->uiSystemBodyIdx != 0xFFFFFFFF) {
        if (system->spSystemInstance == nullptr) {
            ((void (__fastcall *)(bhkNPCollisionObject*))this->__vftable[45])(this);
        }
        if (FUN_141d83de0(this->spSystem) != nullptr &&
            FUN_141d83de0(this->spSystem) != worldNP) {
            hkTransformf initTransf;
            __m128* sceneObj = this->m_pkSceneObject;
            if (sceneObj != nullptr) {
                initTransf.m_rotation.m_col0.m_quad = _mm_and_ps(sceneObj[7], DAT_142c49380);
                initTransf.m_rotation.m_col1.m_quad = _mm_and_ps(sceneObj[8], DAT_142c49380);
                initTransf.m_rotation.m_col2.m_quad = _mm_and_ps(sceneObj[9], DAT_142c49380);
                _mm_store_si128((__m128i*)&initTransf.m_translation, _mm_or_si128(
                    _mm_castps_si128(_mm_mul_ps(sceneObj[10], DAT_146543d60)),
                    DAT_142c48f50));
            } else {
                initTransf.m_rotation.m_col0.m_quad = DAT_143828620;
                initTransf.m_rotation.m_col1.m_quad = DAT_143828630;
                initTransf.m_rotation.m_col2.m_quad = DAT_143828640;
                initTransf.m_translation.m_quad = _mm_setzero_ps();
            }
            FUN_141d83ed0(this->spSystem, arWorld, &initTransf);
        }
        if (worldNP != nullptr) {
            hknpBodyId bodyId;
            FUN_141d83d10(this->spSystem, &bodyId, this->uiSystemBodyIdx);
            if (!FUN_140debcb0(arWorld, bodyId.m_value)) {
                FUN_141d83e30(this->spSystem);
            }
            int64_t bodyIdx = (int32_t)bodyId.m_value;
            FUN_1414b2700(&worldNP->m_threadSafetyCheck);
            hknpBody* body = &worldNP->m_bodies[bodyIdx];
            FUN_1414b28c0(&worldNP->m_threadSafetyCheck);
            body->m_userData = (uint64_t)this;
        }
    }
}
}   // namespace f4m_141d7f4c0

// @f4 0x141d7f640
namespace f4m_141d7f640 {
struct Part;
void FUN_141d83e90(Part* part);

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    void FUN_141d7f640();
};

// Hands the part on when there is one.
void Owner::FUN_141d7f640()
{
    if (part)
        FUN_141d83e90(part);
}
}   // namespace f4m_141d7f640

// @f4 0x141d7f660
namespace f4m_141d7f660 {
// src: PC_PDB_2019 0x141d7f660 (bhkNPCollisionObject::GetBody, BSHavok/bhkNPCollisionObject.cpp)
// The physics body of a collision object: its system's body id, looked up in the world's body array under the
// world's read access check; null without a world or with an invalid id.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    enum { INVALID_VALUE = 0x7fffffff };

    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != INVALID_VALUE; }

    uint32_t m_serialAndIndex;
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: PC_PDB_2019 (hknpBody, 0x90 bytes; no field is read here)
class hknpBody
{
    char m_data[0x90];
};

// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[(int)aBodyId.m_serialAndIndex];
    }

    char m_pad[0x20];
    const hknpBody* m_bodies;                           // 0x020, hkArray<hknpBody> data
    char m_pad2[0x668];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;

    char m_pad[0x20];
    bhkPhysicsSystem* spSystem;         // 0x20, NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;       // 0x28
};

const hknpBody* bhkNPCollisionObject::GetBody() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID_VALUE);
    if (spSystem->getWorld() && bodyId.isValid())
        return &spSystem->getWorld()->getBody(bodyId);
    return 0;
}
}   // namespace f4m_141d7f660

// @f4 0x141d7f710
namespace f4m_141d7f710 {
// src: PC_PDB_2019 0x141d7f660 (bhkNPCollisionObject::AccessBody, BSHavok/bhkNPCollisionObject.cpp)
// The physics body of a collision object: its system's body id, looked up in the world's body array under the
// world's read access check; null without a world or with an invalid id.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    enum { INVALID_VALUE = 0x7fffffff };

    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != INVALID_VALUE; }

    uint32_t m_serialAndIndex;
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: PC_PDB_2019 (hknpBody, 0x90 bytes; no field is read here)
class hknpBody
{
    char m_data[0x90];
};

// src: Havok (scoped read access on a thread safety check)
class hknpWriteAccessScope
{
public:
    hknpWriteAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccessScope() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    hknpBody& getBody(hknpBodyId aBodyId)
    {
        hknpWriteAccessScope scope(m_threadSafetyCheck);
        return const_cast<hknpBody&>(m_bodies[(int)aBodyId.m_serialAndIndex]);
    }

    char m_pad[0x20];
    const hknpBody* m_bodies;                           // 0x020, hkArray<hknpBody> data
    char m_pad2[0x668];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    hknpBody* AccessBody() const;

    char m_pad[0x20];
    bhkPhysicsSystem* spSystem;         // 0x20, NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;       // 0x28
};

hknpBody* bhkNPCollisionObject::AccessBody() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID_VALUE);
    if (spSystem->getWorld() && bodyId.isValid())
        return &spSystem->accessWorld()->getBody(bodyId);
    return 0;
}
}   // namespace f4m_141d7f710

// @f4 0x141d7f7c0
namespace f4m_141d7f7c0 {
struct IndexedSource_141d7f7c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* source;
    uint32_t sourceKey;
};

uint32_t* FUN_141d83d10(void* source, uint32_t* outValue, uint32_t key);

uint32_t* FUN_141d7f7c0(IndexedSource_141d7f7c0* self, uint32_t* result)
{
    uint32_t localValue;
    uint32_t* found;

    if (self->source != 0)
    {
        found = FUN_141d83d10(self->source, &localValue, self->sourceKey);
    }
    else
    {
        localValue = 0x7fffffff;
        found = &localValue;
    }

    *result = *found;
    return result;
}
}   // namespace f4m_141d7f7c0

// @f4 0x141d7f810
namespace f4m_141d7f810 {
extern "C" void* FUN_141d83de0(void* self);
extern "C" void* FUN_141d7f660(void* self);
extern "C" void* FUN_141d83fb0(void* self, uint32_t index);

struct Cls_141d7f810 {
    uint8_t unk00[0x20];
    void* ptr20;
    uint32_t unk28;
};

extern "C" void* FUN_141d7f810(Cls_141d7f810* self)
{
    void* result = FUN_141d83de0(self->ptr20);
    if (result != nullptr) {
        void* p = FUN_141d7f660(self);
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x48);
    }
    void* p = FUN_141d83fb0(self->ptr20, self->unk28);
    return *reinterpret_cast<void**>(p);
}
}   // namespace f4m_141d7f810

// @f4 0x141d7f860
namespace f4m_141d7f860 {
struct Part;
int FUN_141d83de0(Part* part);

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    int FUN_141d7f860();
};

// Hands the part on when there is one.
int Owner::FUN_141d7f860()
{
    if (part)
        return FUN_141d83de0(part);
    return 0;
}
}   // namespace f4m_141d7f860

// @f4 0x141d7f880
namespace f4m_141d7f880 {
struct Part;
int FUN_141d83d90(Part* part);

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    int FUN_141d7f880();
};

// Hands the part on when there is one.
int Owner::FUN_141d7f880()
{
    if (part)
        return FUN_141d83d90(part);
    return 0;
}
}   // namespace f4m_141d7f880

// @f4 0x141d7f8a0
namespace f4m_141d7f8a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
};

struct Object2
{
    int m0;
};

struct Object3
{
    __m128 m0;
};

struct Object4
{
    __m128 m0;
};

Object3* FUN_1414b3570(void*, int);
Object2* FUN_141d83d10(void*, void*, int);
void* FUN_141d83de0(void*);

bool FUN_141d7f8a0(Object* apArg1, Object4* apArg2)
{
    int tmp;
    void* result = FUN_141d83de0(apArg1->m20);
    if (result != 0)
    {
        Object2* value4;
        if (apArg1->m20 != 0)
        {
            Object2* result2 = (Object2*)(FUN_141d83d10(apArg1->m20, &tmp, apArg1->m28));
            value4 = result2;
        }
        else
        {
            tmp = 0x7fffffff;
            value4 = (Object2*)&tmp;
        }
        int value5 = value4->m0;
        void* result3 = FUN_141d83de0(apArg1->m20);
        Object3* result4 = (Object3*)(FUN_1414b3570(result3, value5));
        apArg2->m0 = result4->m0;
        return true;
    }
    return false;
}
}   // namespace f4m_141d7f8a0

// @f4 0x141d7f930
namespace f4m_141d7f930 {
// Returns the current object, or NULL when the context has none.  src: reasoned name
extern "C" void* FUN_141d83de0(void* context);

// Writes the context's current limit into the supplied slot and returns that slot.  src: reasoned name
extern "C" int* FUN_141d83d10(void* context, int* value, uint32_t flags);

// Returns the object associated with the context.  src: reasoned name
extern "C" void* FUN_141d83d90(void* context);

// Applies the limit and callback to the object.  src: reasoned name
extern "C" void FUN_141d6d0c0(void* object, int value, void* callback);

// The context: the object at 0x20 and a flag at 0x28.  src: reasoned name
struct LookupContext {
    char pad00[0x20];
    void* object;     // 0x20
    uint32_t flags;   // 0x28
};

// Applies the context's limit to its object when the context is available.  src: reasoned name
bool ApplyContextLimit(LookupContext* self, void* callback)
{
    if (FUN_141d83de0(self->object) != NULL)
    {
        int value;
        int* valuePtr;
        if (self->object != NULL)
        {
            valuePtr = FUN_141d83d10(self->object, &value, self->flags);
        }
        else
        {
            value = 0x7fffffff;
            valuePtr = &value;
        }

        int limit = *valuePtr;
        void* object = FUN_141d83d90(self->object);
        FUN_141d6d0c0(object, limit, callback);
        return true;
    }

    return false;
}
}   // namespace f4m_141d7f930

// @f4 0x141d7f9c0
namespace f4m_141d7f9c0 {
// The number of a body in a physics world; 0x7FFFFFFF means no body.
struct BodyId {
    BodyId() {}
    explicit BodyId(uint32_t number) : value(number) {}

    uint32_t value;
};

struct PhysicsWorld {
    void FUN_1414b3600(BodyId body, void* argument);
};

struct PhysicsSystem {
    PhysicsWorld* FUN_141d83de0();
    BodyId FUN_141d83d10(uint32_t index);
};

struct BodyHolder {
    bool FUN_141d7f9c0(void* argument);

    // The id of the held body, or the invalid id when there is no system.
    BodyId GetBodyId() const { return system ? system->FUN_141d83d10(bodyIndex) : BodyId(0x7FFFFFFF); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PhysicsSystem* system;
    uint32_t bodyIndex;
};

// Applies the argument to the held body in its world. Returns false when the system is not in a world.
bool BodyHolder::FUN_141d7f9c0(void* argument)
{
    if (system->FUN_141d83de0()) {
        BodyId body = GetBodyId();
        system->FUN_141d83de0()->FUN_1414b3600(body, argument);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7f9c0

// @f4 0x141d7fa50
namespace f4m_141d7fa50 {
extern void* FUN_141d83de0(void* object);
extern int* FUN_141d83d10(void* object, int* result, int index);
extern void* FUN_141d83d90(void* object);
extern void FUN_141d6d120(void* world, int bodyId, const void* velocity);

struct RigidBodyOwner {
    uint8_t pad00[0x20];
    void* body;     // +0x20
    int bodyIndex;  // +0x28
};

bool FUN_141d7fa50(RigidBodyOwner* self, const void* velocity)
{
    if (FUN_141d83de0(self->body))
    {
        int fallback;
        int* id;
        if (self->body)
            id = FUN_141d83d10(self->body, &fallback, self->bodyIndex);
        else {
            fallback = 0x7fffffff;
            id = &fallback;
        }
        int bodyId = *id;

        FUN_141d6d120(FUN_141d83d90(self->body), bodyId, velocity);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fa50

// @f4 0x141d7fae0
namespace f4m_141d7fae0 {
// FUN_141d7fae0: when the node resolves to a target, dispatches to it with the node's id (or
// the invalid id 0x7FFFFFFF without a node) and the two arguments.

struct DispatchID
{
    DispatchID() {}
    explicit DispatchID(unsigned int a_value) : value(a_value) {}

    unsigned int value;
};

struct DispatchTarget
{
    void FUN_1414b3710(unsigned int a_id, void* a_arg1, void* a_arg2);
};

struct DispatchNode
{
    DispatchTarget* FUN_141d83de0();
    DispatchID FUN_141d83d10(unsigned int a_index);
};

DispatchTarget* FUN_141d83de0(DispatchNode* a_node);

struct NodeDispatcher
{
    bool FUN_141d7fae0(void* a_arg1, void* a_arg2);

    unsigned char pad00[0x20];
    DispatchNode* node;
    unsigned int index;
};

bool NodeDispatcher::FUN_141d7fae0(void* a_arg1, void* a_arg2)
{
    if (FUN_141d83de0(node)) {
        DispatchID id = node ? node->FUN_141d83d10(index) : DispatchID(0x7fffffff);
        FUN_141d83de0(node)->FUN_1414b3710(id.value, a_arg1, a_arg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fae0

// @f4 0x141d7fb80
namespace f4m_141d7fb80 {
struct ObjectID
{
    uint32_t value;

    ObjectID() : value(0x7FFFFFFF) {}
    ObjectID(const ObjectID& other) : value(other.value) {}
};

struct Inner
{
    ObjectID FUN_141d83d10(uint32_t key);
};

struct Target;

void* FUN_141d83de0(Inner* inner);
Target* FUN_141d83d90(Inner* inner);
void FUN_141d6cfd0(Target* target, uint32_t id, void* arg1, void* arg2);

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner* inner;  // 20
    uint32_t key;  // 28
};

bool FUN_141d7fb80(Owner* self, void* arg1, void* arg2)
{
    if (FUN_141d83de0(self->inner))
    {
        uint32_t id = (self->inner ? self->inner->FUN_141d83d10(self->key) : ObjectID()).value;
        FUN_141d6cfd0(FUN_141d83d90(self->inner), id, arg1, arg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fb80

// @f4 0x141d7fc20
namespace f4m_141d7fc20 {
struct hknpBodyId
{
    int m_serialAndIndex;

    hknpBodyId()
        : m_serialAndIndex(0x7fffffff)
    {
    }
};

struct hknpMotionId
{
    int m_value;
};

struct hknpThreadSafetyCheck
{
    void FUN_1414b2500() const throw();
    void FUN_1414b2640() const throw();

    uint64_t unk00;
    uint64_t unk08;
};

struct hknpReadLock
{
    hknpThreadSafetyCheck* m_check;
    hknpReadLock(const hknpThreadSafetyCheck* check) : m_check(const_cast<hknpThreadSafetyCheck*>(check))
    {
        m_check->FUN_1414b2500();
    }
    ~hknpReadLock()
    {
        m_check->FUN_1414b2640();
    }
};

struct hknpBody
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    hknpMotionId m_motionId;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct hknpMotion
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hkVector4f m_previousLinearVelocity;
    uint64_t unk70;
    uint64_t unk78;
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aId) const
    {
        hknpReadLock lock(&m_threadSafetyCheck);
        return m_bodies[aId.m_serialAndIndex];
    }

    const hknpMotion& getMotion(hknpMotionId aMotionId) const
    {
        hknpReadLock lock(&m_threadSafetyCheck);
        return m_motions[aMotionId.m_value];
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hknpBody* m_bodies;
    uint64_t unk28[23];
    hknpMotion* m_motions;
    uint64_t unke8[181];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* FUN_141d83de0() const;
    hknpBodyId FUN_141d83d10(unsigned int auiIndex) const;
};

class bhkNPCollisionObject
{
public:
    bool FUN_141d7fc20(hkVector4f& arLinVel) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

bool bhkNPCollisionObject::FUN_141d7fc20(hkVector4f& arLinVel) const
{
    if (spSystem->FUN_141d83de0())
    {
        hknpBodyId bodyId = spSystem ? spSystem->FUN_141d83d10(uiSystemBodyIdx) : hknpBodyId();
        const hknpBody& body = spSystem->FUN_141d83de0()->getBody(bodyId);
        const hknpMotion& motion = spSystem->FUN_141d83de0()->getMotion(body.m_motionId);
        arLinVel = motion.m_previousLinearVelocity;
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fc20

// @f4 0x141d7fd10
namespace f4m_141d7fd10 {
class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(int value) : m_value(value) {}

    int m_value;
};

struct hknpMotionId
{
    int m_value;
};

struct hknpBody
{
    uint8_t unk00[0x68];
    hknpMotionId m_motionId;
    uint8_t unk6C[0x24];
};

struct hknpMotion
{
    uint8_t unk00[0x70];
    hkVector4f m_previousStepAngularVelocity;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBSWorld
{
public:
    const hknpBody& GetBody(hknpBodyId id) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[id.m_value];
    }

    const hknpMotion& GetMotion(hknpMotionId id) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_motions[id.m_value];
    }

    uint8_t unk00[0x20];
    hknpBody* m_bodies;
    uint8_t unk28[0xb8];
    hknpMotion* m_motions;
    uint8_t unkE8[0x5a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class bhkNPCollisionObjectBase
{
public:
    const void* const* vtable;
    uint32_t refCount;
    void* sceneObject;
    uint64_t unk18;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const { return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff); }

    bool GetPreviousAngularVelocity(hkVector4f& arAngVel) const;

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d7fd10
bool bhkNPCollisionObject::GetPreviousAngularVelocity(hkVector4f& arAngVel) const
{
    if (spSystem->getWorld())
    {
        const hknpBody& body = spSystem->getWorld()->GetBody(GetBodyId());
        const hknpMotion& motion = spSystem->getWorld()->GetMotion(body.m_motionId);
        arAngVel = motion.m_previousStepAngularVelocity;
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fd10

// @f4 0x141d7fe00
namespace f4m_141d7fe00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
};

struct Object2
{
    int m0;
};

void FUN_141d6d180(void*, int, void*);
Object2* FUN_141d83d10(void*, void*, int);
void* FUN_141d83d90(void*);
void* FUN_141d83de0(void*);

bool FUN_141d7fe00(Object* apArg1, void* apArg2)
{
    int tmp;
    void* result = FUN_141d83de0(apArg1->m20);
    if (result != 0)
    {
        Object2* value4;
        if (apArg1->m20 != 0)
        {
            Object2* result2 = (Object2*)(FUN_141d83d10(apArg1->m20, &tmp, apArg1->m28));
            value4 = result2;
        }
        else
        {
            tmp = 0x7fffffff;
            value4 = (Object2*)&tmp;
        }
        int value5 = value4->m0;
        void* result3 = FUN_141d83d90(apArg1->m20);
        FUN_141d6d180(result3, value5, apArg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fe00

// @f4 0x141d7fe90
namespace f4m_141d7fe90 {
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

class hknpWorld {};
class hknpBSWorld : public hknpWorld {
public:
    // Applies the world's angular impulse, then defers activation for a pending body.
    void FUN_141d6d1b0(hknpBodyId bodyId, const hkVector4f& impulse);
};
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    bool ApplyAngularImpulse(const hkVector4f& impulse);
    hknpBodyId GetBodyId() const
    {
        return system ? system->GetBodyId(bodyIndex) : hknpBodyId();
    }
private:
    NiPointer<bhkPhysicsSystem> system;
    unsigned int bodyIndex;
};

// src: PC_PDB_2019 0x141d7fe90
bool bhkNPCollisionObject::ApplyAngularImpulse(const hkVector4f& impulse)
{
    if (system->getWorld()) {
        system->accessWorld()->FUN_141d6d1b0(GetBodyId(), impulse);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fe90

// @f4 0x141d7ff20
namespace f4m_141d7ff20 {
struct ObjectID_141d7ff20
{
    uint32_t value;

    ObjectID_141d7ff20() : value(0x7FFFFFFF) {}
    ObjectID_141d7ff20(const ObjectID_141d7ff20& other) : value(other.value) {}
};

struct Inner
{
    ObjectID_141d7ff20 FUN_141d83d10(uint32_t key);
};

struct Target;

void* FUN_141d83de0(Inner* inner);
Target* FUN_141d83d90(Inner* inner);
void FUN_141d6d1e0(Target* target, uint32_t id, void* arg1, void* arg2);

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner* inner;  // 20
    uint32_t key;  // 28
};

bool FUN_141d7ff20(Owner* self, void* arg1, void* arg2)
{
    if (FUN_141d83de0(self->inner))
    {
        uint32_t id = (self->inner ? self->inner->FUN_141d83d10(self->key) : ObjectID_141d7ff20()).value;
        FUN_141d6d1e0(FUN_141d83d90(self->inner), id, arg1, arg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7ff20
