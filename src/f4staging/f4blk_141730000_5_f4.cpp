// src/f4staging/f4blk_141730000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1417351e0
namespace f4m_1417351e0 {
struct ScatterEntry_1417351e0 {
    int16_t key;
    int16_t value;
    ScatterEntry_1417351e0* next;

    ScatterEntry_1417351e0(const int16_t& newKey, const int16_t& newValue, ScatterEntry_1417351e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1417351e0;
extern ScatterEntry_1417351e0* FUN_141735ad0(ScatterTable_1417351e0* table, ScatterEntry_1417351e0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1417351e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1417351e0* sentinel;

    bool SetAt(ScatterEntry_1417351e0* entries, uint32_t hash, const int16_t* key, const int16_t* value);
};

// src: PC_PDB_2019 0x1417351e0
bool ScatterTable_1417351e0::SetAt(ScatterEntry_1417351e0* entries, uint32_t hash, const int16_t* key, const int16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1417351e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1417351e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1417351e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1417351e0* freeEntry = FUN_141735ad0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, (uint16_t)entry->key, 0);
                    ScatterEntry_1417351e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1417351e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1417351e0), entry, sizeof(ScatterEntry_1417351e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1417351e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1417351e0

// @f4 0x141735f50
namespace f4m_141735f50 {
// Private types: not yet in the shared headers.
class hknpRagdollData;

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode {
        DO_NOT_ADD_BODY,
        ADD_BODY_NOW,
        ADD_BODY_IN_NEXT_STEP
    };

    enum AdditionFlagsEnum {
        DEFAULT_ADDITION_FLAGS = 0
    };

    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;
};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    enum Flags {
        FLAG_NONE = 0
    };

protected:
    hkUint8 m_storage[0x40];
};

class hknpRagdoll : public hknpPhysicsSystem {
public:
    hknpRagdoll(const hknpRagdollData* ragdollData, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags,
                hknpPhysicsSystem::Flags flags);

protected:
    hkUint8 m_ragdollStorage[8];
};

class hkbPhysicsInterface : public hkReferencedObject {
protected:
    void* m_userData;
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    hkRefPtr<hknpWorld> m_world;
};

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual ~hkbRagdollInterface();
};

class hkbnpBitField {
public:
    hkbnpBitField() : m_numBits(0) {}

    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdollData* ragdollData);

protected:
    void cacheRigidBodyHandles();

    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;
    hkbnpBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

// src: PC_PDB_2019 0x141735f50
hkbnpRagdollInterface::hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdollData* ragdollData)
    : m_physicsInterface(physicsInterface), m_addedToWorld(false)
{
    m_ragdoll.setAndDontIncrementRefCount(new hknpRagdoll(ragdollData, m_physicsInterface->m_world,
                                                          hkTransformf::getIdentity(), hknpWorld::DO_NOT_ADD_BODY,
                                                          hknpWorld::DEFAULT_ADDITION_FLAGS,
                                                          (hknpPhysicsSystem::Flags)5));
    cacheRigidBodyHandles();
}
}   // namespace f4m_141735f50
