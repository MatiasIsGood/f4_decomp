// src/f4staging/f4blk_141730000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417360a0
namespace f4m_1417360a0 {
// src: PC_PDB_2019 0x1417360a0
class hkReferencedObject {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    hkReferencedObject() : m_refDword(0xffff0001) {}
    void addReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
class hkbnpPhysicsInterface : public hkReferencedObject { public: char pad[160 - 16]; };
class hknpRagdoll : public hkReferencedObject { public: char pad[88 - 16]; };
class hkbRagdollInterface : public hkReferencedObject {};
template<class T> struct hkRefPtr_t {
    T* m_pntr;
    hkRefPtr_t() : m_pntr(0) {}
    hkRefPtr_t(T* p) { if (p) p->addReference(); m_pntr = p; }
    __forceinline void set(T* p) { if (p) p->addReference(); T* o = m_pntr; if (o) o->removeReference(); m_pntr = p; }
};
struct hkArr { void* data; int size; int capAndFlags; hkArr() : data(0), size(0), capAndFlags(0x80000000) {} };
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll);
    virtual void vs0();
protected:
    void cacheRigidBodyHandles();
public:
    hkRefPtr_t<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr_t<hknpRagdoll> m_ragdoll;
    hkArr m_scaledObjects;
    hkArr m_rigidBodyHandles;
    hkArr m_bits;
    int m_numBits;
    int padBits;
    char m_addedToWorld;
};
hkbnpRagdollInterface::hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll)
    : m_physicsInterface(physicsInterface), m_numBits(0), m_addedToWorld(0)
{
    m_ragdoll.set(ragdoll);
    cacheRigidBodyHandles();
}
}   // namespace f4m_1417360a0

// @f4 0x1417363f0
namespace f4m_1417363f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};


bool FUN_1417363f0(Object* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace f4m_1417363f0

// @f4 0x141736a20
namespace f4m_141736a20 {
struct TableHolder_141736a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** table;               
};

void* FUN_141736a20(TableHolder_141736a20* holder, int index)
{
    return holder->table[index];
}
}   // namespace f4m_141736a20

// @f4 0x141736a40
namespace f4m_141736a40 {
struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpConstraintIdDiscriminant> ConstraintHandle;

template<class T>
struct hkbnpRefCountedId;

struct hkbnpPhysicsInterface {
    hkbnpRefCountedId<ConstraintHandle>* createHandle(ConstraintHandle handle) const;
};

struct Data {
    char pad0[0x30];
    uint32_t* m30;
    char pad38[0x10];
    uint32_t* m48;
};

struct Outer {
    char pad0[0x10];
    hkbnpPhysicsInterface* m10;
    Data* m18;
};

hkbnpRefCountedId<ConstraintHandle>* FUN_141736a40(Outer* self, int index)
{
    Data* data = self->m18;
    int slot = (int)data->m48[index] - 1;
    ConstraintHandle handle = (slot < 0) ? ConstraintHandle::invalid() : ConstraintHandle((int)data->m30[slot]);
    return self->m10->createHandle(handle);
}
}   // namespace f4m_141736a40

// @f4 0x141736cc0
namespace f4m_141736cc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* FUN_141736cc0(Object* apArg1)
{
    return apArg1->m18->m40;
}
}   // namespace f4m_141736cc0

// @f4 0x141736cd0
namespace f4m_141736cd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x28];
    void* m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141736cd0(Object* apArg1, void* apArg2)
{
    Object3* value3 = apArg1->m18->m10;
    if (apArg2 != 0)
    {
        void* value2 = apArg1->m18->m10;
        HkAddReference(apArg2);
        value3 = (Object3*)value2;
    }
    if (value3->m78 != 0)
    {
        HkRemoveReference(value3->m78);
    }
    value3->m78 = apArg2;
    Object2* value5 = apArg1->m18;
    if (apArg2 != 0)
    {
        void* value4 = apArg1->m18;
        HkAddReference(apArg2);
        value5 = (Object2*)value4;
    }
    if (value5->m40 != 0)
    {
        HkRemoveReference(value5->m40);
    }
    value5->m40 = apArg2;
}
}   // namespace f4m_141736cd0

// @f4 0x141736de0
namespace f4m_141736de0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1418dc0c0(void*);

void FUN_141736de0(Object* apArg1)
{
    FUN_1418dc0c0(apArg1->m18);
}
}   // namespace f4m_141736de0

// @f4 0x141736df0
namespace f4m_141736df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1418dc360(void*);

void FUN_141736df0(Object* apArg1)
{
    FUN_1418dc360(apArg1->m18);
}
}   // namespace f4m_141736df0

// @f4 0x141736e00
namespace f4m_141736e00 {
class hkbPhysicsInterface {
};

class hkbRagdoll {
};

class hkbnpRagdollInterface {
public:
    virtual void addToWorld(hkbPhysicsInterface* physicsInterface) const;

private:
    void* unk08;
    void* unk10;
    hkbRagdoll* m_ragdoll;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    mutable bool m_addedToWorld;
};

extern "C" void FUN_1414deb80(hkbRagdoll* ragdoll, int count, bool flag, int level);

// src: PC_PDB_2019 0x141736e00
void hkbnpRagdollInterface::addToWorld(hkbPhysicsInterface* physicsInterface) const
{
    FUN_1414deb80(m_ragdoll, 1, false, 1);
    m_addedToWorld = true;
}
}   // namespace f4m_141736e00

// @f4 0x141736e30
namespace f4m_141736e30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x38];
    unsigned char m58; // +0x58
};

void FUN_1414dee10(void*);

void FUN_141736e30(Object* apArg1)
{
    FUN_1414dee10(apArg1->m18);
    apArg1->m58 = 0;
}
}   // namespace f4m_141736e30

// @f4 0x141736e60
namespace f4m_141736e60 {
// FUN_141736e60: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_141736e60(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141736e60

// @f4 0x141736e70
namespace f4m_141736e70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_141736e70(Object* apArg1)
{
    return apArg1->m18->m10;
}
}   // namespace f4m_141736e70

// @f4 0x141736e80
namespace f4m_141736e80 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void FUN_141736ea0(void*, int);

void FUN_141736e80(void* apArg1, Object* apArg2)
{
    FUN_141736ea0(apArg1, apArg2->m10);
}
}   // namespace f4m_141736e80

// @f4 0x141736e90
namespace f4m_141736e90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void FUN_141736fa0(void*, int);

void FUN_141736e90(void* apArg1, Object* apArg2)
{
    FUN_141736fa0(apArg1, apArg2->m10);
}
}   // namespace f4m_141736e90

// @f4 0x141736fa0
namespace f4m_141736fa0 {
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(unsigned int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
};

class hknpPhysicsSystemData;
class hknpWorld;
class hkaSkeleton;
class hkbnpPhysicsInterface;

class hknpRagdoll : public hkReferencedObject
{
public:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hknpWorld* m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<hkUint32, hkContainerHeapAllocator> m_constraintIds;
    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int, hkContainerHeapAllocator> m_boneToBody;

    __forceinline int getBoneIndexOfBody(hknpBodyId bodyId) const
    {
        int bodyIdx = m_bodyIds.indexOf(bodyId);
        return (bodyIdx != -1) ? m_boneToBody.indexOf(bodyIdx) : -1;
    }
};

class hkBitField
{
public:
    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;

    __forceinline hkUint32 get(int index) const
    {
        return (m_words.begin()[index >> 5] >> (index & 0x1f)) & 1;
    }
};

class hkbnpRagdollInterface : public hkReferencedObject
{
public:
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;

private:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    hkBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

// src: PC_PDB_2019 0x141736fa0
bool hkbnpRagdollInterface::isRigidBodyDisabled(hknpBodyId bodyId) const
{
    int boneIdx = m_ragdoll ? m_ragdoll->getBoneIndexOfBody(bodyId) : -1;
    return (boneIdx != -1) ? (m_disabledRigidBodies.get(boneIdx) != 0) : false;
}
}   // namespace f4m_141736fa0
