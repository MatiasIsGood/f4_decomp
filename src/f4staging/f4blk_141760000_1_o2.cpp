// src/f4staging/f4blk_141760000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141761270
namespace f4m_141761270 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141761270(uint32_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141761270

// @f4 0x1417612e0
namespace f4m_1417612e0 {
// src: PC_PDB_2019 0x1417612e0

struct hkpConstraintAtom;

// hknpBodyId: hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
typedef struct { unsigned int m_value; } hknpBodyId;

// hkpConstraintData::ConstraintInfo
struct hkpConstraintInfo
{
    int                      m_maxSizeOfSchema;    // 0x00
    int                      m_sizeOfSchemas;      // 0x04
    int                      m_numSolverResults;   // 0x08
    int                      m_numSolverElemTemps; // 0x0c
    const hkpConstraintAtom* m_atoms;              // 0x10
    int                      m_sizeOfAtoms;        // 0x18
    int                      m_sizeOfRuntime;      // 0x1c
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALL_AND_SOCKET = 0,
        CONSTRAINT_TYPE_WHEEL           = 1,
        CONSTRAINT_TYPE_LIMITED_HINGE   = 2,
        CONSTRAINT_TYPE_RAGDOLL         = 7,
        CONSTRAINT_TYPE_FIXED           = 8,
        CONSTRAINT_TYPE_STIFF_SPRING    = 9,
        CONSTRAINT_TYPE_POINT_TO_PLANE  = 10,
        CONSTRAINT_TYPE_HINGE           = 11,
        CONSTRAINT_TYPE_PRISMATIC       = 12,
        CONSTRAINT_TYPE_PULLEY          = 13
    };

    virtual int getType() const;                                // +0x20
    virtual void getConstraintInfo(hkpConstraintInfo& info) const; // +0x28
    virtual bool isValid() const;                               // +0x30
    virtual void setBreachImpulse(float v);                     // +0x38
    virtual void setMaximumAngularImpulse(float v);             // +0x40
    virtual void setBodyToNotify(int index);                    // +0x48
    virtual float getMaximumLinearImpulse() const;              // +0x50
    virtual float getMaximumPointImpulse() const;               // +0x58
    virtual float getBreachImpulse() const;                     // +0x60
    virtual void  setMinimumPointImpulse(float v);              // +0x68
    virtual unsigned char getNotifiedBodyIndex() const;         // +0x70
    virtual void  setSolvingMethod(int method);                 // +0x78
    virtual void  setInertiaStabilizationFactor(float v);       // +0x80
    virtual void  getInertiaStabilizationFactor(float& v) const; // +0x88
    virtual void  getRuntimeInfo(bool, void* info) const;       // +0x90
    virtual void* getSolverResults(void* runtime) const;        // +0x98
    virtual void  addInstance(void* runtime, int n) const;      // +0xa0
    virtual void  buildJacobian(void* in, void* out);           // +0xa8
    virtual bool  isBuildJacobianCallbackRequired() const;      // +0xb0
    virtual void  buildJacobianCallback(const void* in, const void* out); // +0xb8

    unsigned __int64 m_userData;                                // +0x10
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* getWrappedConstraint() const;    // +0xc0

    hkRefPtr<hkpConstraintData> m_wrappedConstraintData;        // +0x18
};

class hknpConstraint
{
private:
    void _initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId                  m_bodyIdA;              // 0x00
    hknpBodyId                  m_bodyIdB;              // 0x04
    hkRefPtr<hkpConstraintData> m_data;                 // 0x08
    unsigned int                m_id;                   // 0x10
    unsigned short              m_immediateId;          // 0x14
    unsigned char               m_flags;                // 0x16
    unsigned char               m_type;                 // 0x17
    const hkpConstraintAtom*    m_atoms;                // 0x18
    unsigned short              m_sizeOfAtoms;          // 0x20
    unsigned short              m_sizeOfSchemas;        // 0x22
    unsigned char               m_numSolverResults;     // 0x24
    unsigned char               m_numSolverElemTemps;   // 0x25
    unsigned short              m_runtimeSize;          // 0x26
    void*                       m_runtime;              // 0x28
    unsigned __int64            m_userData;             // 0x30
};

void hknpConstraint::_initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    hkpConstraintInfo constraintInfo;

    m_data = data;
    m_bodyIdA = bodyIdA;
    m_bodyIdB = bodyIdB;

    constraintInfo.m_sizeOfRuntime = 0;
    data->getConstraintInfo(constraintInfo);

    m_atoms = constraintInfo.m_atoms;

    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_PULLEY)
    {
        m_type = (unsigned char)((const hkpWrappedConstraintData*)data)->getWrappedConstraint()->getType();
    }
    else
    {
        m_type = (unsigned char)data->getType();
    }

    m_sizeOfAtoms = (unsigned short)constraintInfo.m_sizeOfAtoms;

    // m_sizeOfSchemas holds the schema size plus the runtime size
    unsigned short schemas = (unsigned short)constraintInfo.m_sizeOfRuntime;
    schemas += (unsigned short)constraintInfo.m_sizeOfSchemas;
    m_sizeOfSchemas = schemas;

    m_numSolverElemTemps = (unsigned char)constraintInfo.m_numSolverElemTemps;
}
}   // namespace f4m_1417612e0

// @f4 0x141761540
namespace f4m_141761540 {
// src: PC_PDB_2019 0x141761540

struct hkpConstraintRuntime;

struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;

struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hkpConstraintInfo
{
    int uiUnknown00;
    int sizeOfSchemas;
    int uiUnknown08;
    int numSolverElemTemps;
};

class hkpSolverResults;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkpConstraintAtom { enum SolvingMethod; };

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType { kTypeBreakable = 12, kTypeMalleable = 13 };  // reasoned: hknpBreakable/MalleableConstraintData wrap a constraint
    struct ConstraintInfo : hkpConstraintInfo
    {
        const hkpConstraintAtom* atoms;
        int sizeOfAtoms;
        int extraSizeOfSchemas;
    };
    struct RuntimeInfo
    {
        int runtimeSize;
        int numSolverResults;
    };

    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& info) const;
    virtual hkBool isValid() const;
    virtual void setMaximumLinearImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBreachImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult setInertiaStabilizationFactor(float);
    virtual hkResult getInertiaStabilizationFactor(float&) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& info) const;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime*) const;
    virtual void addInstance(hkpConstraintRuntime*, int) const;
    virtual void buildJacobian(const hkpConstraintQueryIn&, hkpConstraintQueryOut&);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* GetWrappedConstraintData() const;  // name inferred from SetWrappedConstraintData
};

class hknpConstraint
{
public:
    enum FlagsEnum;
private:
    void _initPermanent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpConstraintId id, hkFlags<FlagsEnum, unsigned char> flags);

    hknpBodyId                  m_bodyIdA;              // 0x00
    hknpBodyId                  m_bodyIdB;              // 0x04
    hkRefPtr<hkpConstraintData> m_data;                 // 0x08
    hknpConstraintId            m_id;                   // 0x10
    hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> m_immediateId; // 0x14
    hkFlags<FlagsEnum, unsigned char> m_flags; // 0x16
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type; // 0x17
    const hkpConstraintAtom*    m_atoms;                // 0x18
    unsigned short              m_sizeOfAtoms;          // 0x20
    unsigned short              m_sizeOfSchemas;        // 0x22
    unsigned char               m_numSolverResults;     // 0x24
    unsigned char               m_numSolverElemTemps;   // 0x25
    unsigned short              m_runtimeSize;          // 0x26
    hkpConstraintRuntime*       m_runtime;              // 0x28
};

void hknpConstraint::_initPermanent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
    hknpConstraintId id, hkFlags<FlagsEnum, unsigned char> flags)
{
    const hknpBodyId secondBody = bodyIdB;
    const hknpBodyId firstBody = bodyIdA;
    m_data = data;

    m_bodyIdA = firstBody;
    m_bodyIdB = secondBody;

    hkpConstraintData::ConstraintInfo constraintInfo;
    constraintInfo.extraSizeOfSchemas = 0;
    data->getConstraintInfo(constraintInfo);

    m_atoms = constraintInfo.atoms;

    if (data->getType() == hkpConstraintData::kTypeBreakable ||
        data->getType() == hkpConstraintData::kTypeMalleable)
    {
        m_type = (hkpConstraintData::ConstraintType)((const hkpWrappedConstraintData*)data)->GetWrappedConstraintData()->getType();
    }
    else
    {
        m_type = (hkpConstraintData::ConstraintType)data->getType();
    }

    m_sizeOfAtoms = (unsigned short)constraintInfo.sizeOfAtoms;
    m_sizeOfSchemas = static_cast<unsigned short>(constraintInfo.sizeOfSchemas + constraintInfo.extraSizeOfSchemas);
    m_numSolverElemTemps = (unsigned char)constraintInfo.numSolverElemTemps;

    m_id = id;
    m_immediateId = hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant>(0xffff);
    m_flags = hkFlags<FlagsEnum, unsigned char>(flags.get() & 0xfd);

    if (data->getType() == hkpConstraintData::kTypeBreakable)
        m_flags.orWith(0x81);

    hkpConstraintData::RuntimeInfo runtimeInfo;
    data->getRuntimeInfo((m_flags.get() & 1) != 0, runtimeInfo);

    const unsigned int runtimeSize = runtimeInfo.runtimeSize;
    m_numSolverResults = (unsigned char)runtimeInfo.numSolverResults;
    m_runtime = 0;

    if (runtimeSize)
    {
        m_runtime = static_cast<hkpConstraintRuntime*>(hkMemoryRouter::getInstance().heap().blockAlloc(runtimeSize));
        hkString::memSet4(m_runtime, 0, runtimeSize / 4);
    }

    m_runtimeSize = (unsigned short)runtimeSize;
}
}   // namespace f4m_141761540

// @f4 0x141761710
namespace f4m_141761710 {
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hkBool
{
public:
    char m_bool;
};

class hknpWorld;

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    hkUint32 m_flags;
    hkUint32 m_type;
    hkUint32 m_runtimeSize;
    void* m_runtime;
    void* m_immediateId;
    void* m_userData;
};

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager);

        bool isValid() const { return m_constraints[m_index].m_bodyIdA.isValid(); }

        void next()
        {
            for (m_index++; m_index < m_numConstraints; m_index++)
            {
                if (isValid())
                    return;
            }
            m_index = 0x7fffffff;
        }

        const hknpConstraint* m_constraints;
        const hkUint32 m_numConstraints;
        hkUint32 m_index;
    };

    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    hkUint32 m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    hkUint32 m_numAllocatedConstraints;
    hkUint32 m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

// Starts at the first constraint in use (or at the invalid index when there is none).
// src: PC_PDB_2019 0x141761710
hknpConstraintManager::Iterator::Iterator(const hknpConstraintManager& manager)
    : m_constraints(manager.m_constraintBuffer),
      m_numConstraints(manager.m_peakConstraintId.isValid() ? manager.m_peakConstraintId.value() + 1 : 0)
{
    m_index = 0x7fffffff;
    if (manager.m_numAllocatedConstraints > 0)
    {
        m_index = 0;
        if (!isValid())
            next();
    }
}
}   // namespace f4m_141761710

// @f4 0x141761790
namespace f4m_141761790 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    __int64 m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

void FUN_1417618b0(Object*, void*);

Object* FUN_141761790(Object* apArg1, void* apArg2)
{
    __int64 tmp;
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    (&apArg1->m18)[0] = 0x7fffffff;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0x7fffffff;
    FUN_1417618b0(apArg1, &tmp);
    return apArg1;
}
}   // namespace f4m_141761790

// @f4 0x1417617e0
namespace f4m_1417617e0 {
struct hknpWorld;
struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpConstraint
{
    hknpConstraintId m_id;
    uint32_t m_pad04;
    uint64_t m_pad08;
    uint64_t m_pad10;
    uint64_t m_pad18;
    uint64_t m_pad20;
    uint64_t m_pad28;
    uint64_t m_pad30;
};

extern void FUN_1414cf4a0(hknpConstraint* constraint, unsigned int flags);

class hknpConstraintManager
{
public:
    struct Iterator
    {
        hknpConstraint* m_constraints;
        unsigned int m_capacity;
        hknpConstraintId m_currentId;

        Iterator(const hknpConstraintManager& mgr);
    };

    ~hknpConstraintManager();

    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

// src: PC_PDB_2019 0x1417617e0
hknpConstraintManager::~hknpConstraintManager()
{
    Iterator it(*this);
    hknpConstraintId id = it.m_currentId;
    if (id.isValid())
    {
        hknpConstraint* constraints = it.m_constraints;
        unsigned int capacity = it.m_capacity;
        while (id.isValid())
        {
            FUN_1414cf4a0(&m_constraintBuffer[id.value()], 0);
            unsigned int next = id.value() + 1;
            id = hknpConstraintId(next);
            if (next < capacity)
            {
                unsigned int nextId;
                do
                {
                    if (constraints[id.value()].m_id.isValid())
                    {
                        goto next_iter;
                    }
                    nextId = id.value() + 1;
                    id = hknpConstraintId(nextId);
                } while (nextId < capacity);
            }
            id = hknpConstraintId::invalid();
        next_iter:;
        }
    }
    if (!m_constraintBufferIsUserOwned)
    {
        hknpConstraint* buffer = m_constraintBuffer;
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), buffer);
        m_constraintBuffer = 0;
        m_capacity = 0;
    }
}
}   // namespace f4m_1417617e0

// @f4 0x1417618b0
namespace f4m_1417618b0 {
class hknpWorld;
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpConstraintManager;

struct hknpBodyIdDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant>
{
    typedef hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> Base;
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int id) : Base(id) {}
};

class hkpConstraintData;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;
struct hknpImmediateConstraintIdDiscriminant;
typedef hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;

// Free slots mark m_bodyIdA invalid and chain through m_bodyIdB.
class hknpConstraint
{
public:
    enum FlagsEnum : int;
    enum ConstraintType : int;
    hknpBodyId m_bodyIdA;       // 00
    hknpBodyId m_bodyIdB;       // 04
    hkRefPtr<hkpConstraintData> m_data;                 // 08
    hknpConstraintId m_id;            // 10
    hknpImmediateConstraintId m_immediateId; // 14
    hkFlags<FlagsEnum, unsigned char> m_flags;        // 16
    hkEnum<ConstraintType, unsigned char> m_type;         // 17
    const hkpConstraintAtom* m_atoms;          // 18
    unsigned short m_sizeOfAtoms;       // 20
    unsigned short m_sizeOfSchemas;     // 22
    unsigned char m_numSolverResults;   // 24
    unsigned char m_numSolverElemTemps; // 25
    unsigned short m_runtimeSize;       // 26
    hkpConstraintRuntime* m_runtime;              // 28
    unsigned __int64 m_userData;  // 30
};

static_assert(sizeof(hknpConstraint) == 56, "PDB constraint layout");

template <class T0, class T1>
class hkSignal2
{
public:
    void fire(T0 p0, T1 p1);
    hkUlong m_slots;
};

class hknpWorld
{
public:
    char m_unk0000[0x548]; // src: reasoned (layout before the signal not known)
    hkSignal2<hknpWorld*, hknpConstraintManager*> m_constraintBufferRelocatedSignal; // src: reasoned
};


class hknpConstraintManager
{
public:
    enum { INVALID_ID = 0x7fffffff };

    // src: reasoned (iterates the allocated constraints)
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager);
        Iterator(const Iterator& other) : m_buffer(other.m_buffer), m_capacity(other.m_capacity), m_id(other.m_id) {}
        bool isValid() const { return m_id.isValid(); }
        hknpConstraintId getConstraintId() const { return m_id; }
        hknpConstraintId advanceId()
        {
            hknpConstraintId nextId(m_id.value() + 1);
            m_id = nextId;
            return nextId;
        }

        void next()
        {
            for (hknpConstraintId nextId = advanceId(); nextId.value() < m_capacity.val(); nextId = advanceId())
            {
                if (m_buffer.val()[m_id.value()].m_bodyIdA.isValid())
                    return;
            }
            m_id = hknpConstraintId::invalid();
        }

        hkPadSpu<const hknpConstraint*> m_buffer; // 00
        hkPadSpu<unsigned int> m_capacity;        // 08
        hknpConstraintId m_id;          // 0C
    };

    Iterator getConstraintIterator() const { return Iterator(*this); } // src: reasoned

    int freeDestroyedConstraintIds();
    void rebuildFreeList();
    hkBool relocateConstraintBuffer(hknpConstraint* buffer, unsigned int capacity);

    hknpWorld* m_world;                          // 00
    hknpConstraint* m_constraintBuffer;          // 08
    unsigned int m_capacity;                     // 10
    hkBool m_constraintBufferIsUserOwned;        // 14
    hknpConstraintId m_firstDestroyedConstraintId;   // 18
    hknpConstraintId m_firstFreeConstraintId;        // 1C
    unsigned int m_numAllocatedConstraints;      // 20
    unsigned int m_numDestroyedConstraints;      // 24
    hknpConstraintId m_peakConstraintId;         // 28
};

// src: PC_PDB_2019 0x1417618b0
hkBool hknpConstraintManager::relocateConstraintBuffer(hknpConstraint* buffer, unsigned int capacity)
{
    freeDestroyedConstraintIds();
    const unsigned int oldCapacity = m_capacity;

    // Every allocated constraint id must fit into the new buffer.
    Iterator first(*this);
    for (Iterator it = first; it.isValid(); it.next())
    {
        if (it.getConstraintId().value() >= capacity)
            return false;
    }

    if (capacity < oldCapacity)
        rebuildFreeList();

    hknpConstraint* oldBuffer = m_constraintBuffer;
    hknpConstraint* const userBuffer = buffer;
    if (!buffer)
    {
        buffer = static_cast<hknpConstraint*>(
            hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), capacity * sizeof(hknpConstraint), 128));
    }

    if (oldBuffer)
    {
        const unsigned int numToCopy = oldCapacity < capacity ? oldCapacity : capacity;
        if (!m_constraintBufferIsUserOwned)
        {
            hkString::memCpy(buffer, oldBuffer, numToCopy * sizeof(hknpConstraint));
            hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), oldBuffer);
        }
        else if (buffer != oldBuffer)
        {
            hkString::memMove(buffer, oldBuffer, numToCopy * sizeof(hknpConstraint));
        }
    }

    m_constraintBuffer = buffer;
    m_capacity = capacity;
    m_constraintBufferIsUserOwned = userBuffer != 0;

    if (capacity > oldCapacity)
    {
        hkString::memSet(buffer + oldCapacity, 0, (capacity - oldCapacity) * sizeof(hknpConstraint));

        // Chain the new slots into a free list.
        for (unsigned int i = oldCapacity; i < capacity; i++)
        {
            m_constraintBuffer[i].m_bodyIdA = hknpBodyId(INVALID_ID);
            m_constraintBuffer[i].m_bodyIdB = hknpBodyId(i + 1);
        }
        m_constraintBuffer[capacity - 1].m_bodyIdB = hknpBodyId(INVALID_ID);

        // Append it to the existing free list.
        if (oldCapacity)
        {
            if (!m_firstFreeConstraintId.isValid())
            {
                m_firstFreeConstraintId = hknpConstraintId(oldCapacity);
            }
            else
            {
                hknpConstraint* last = &m_constraintBuffer[m_firstFreeConstraintId.value()];
                for (unsigned int next = last->m_bodyIdB.value(); next != INVALID_ID; next = last->m_bodyIdB.value())
                    last = &m_constraintBuffer[next];
                last->m_bodyIdB = hknpBodyId(oldCapacity);
            }
        }
    }
    else if (capacity < oldCapacity)
    {
        // Cut free list links that point past the new end.
        hknpConstraintId id(m_firstFreeConstraintId);
        if (id.value() >= capacity)
        {
            m_firstFreeConstraintId = hknpConstraintId::invalid();
        }
        else
        {
            while (id.value())
            {
                hknpConstraint* c = &m_constraintBuffer[id.value()];
                if (c->m_bodyIdB.value() >= capacity)
                    c->m_bodyIdB = hknpBodyId(INVALID_ID);
                id = hknpConstraintId(c->m_bodyIdB.value());
            }
        }

        m_peakConstraintId = hkMath::min2(m_peakConstraintId, hknpConstraintId(capacity - 1));
    }

    if (m_world)
        m_world->m_constraintBufferRelocatedSignal.fire(m_world, this);

    return true;
}
}   // namespace f4m_1417618b0

// @f4 0x141761c10
namespace f4m_141761c10 {
struct Node_141761c10 {
    uint32_t unk00;
    uint32_t next;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
};

struct List_141761c10 {
    uint32_t unk00;
    uint32_t unk04;
    Node_141761c10* nodes;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t head;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t count;
};

uint32_t FUN_141761c10(List_141761c10* list)
{
    uint32_t result = list->count;
    uint32_t head = list->head;

    if (head != 0x7FFFFFFF) {
        Node_141761c10* nodes = list->nodes;
        Node_141761c10* node = &nodes[head];
        uint32_t next = node->next;
        while (next != 0x7FFFFFFF) {
            node = &nodes[next];
            next = node->next;
        }
        node->next = list->unk1c;
        (&list->unk1c)[0] = list->head;
        list->head = 0x7FFFFFFF;
        list->count = 0;
    }

    return result;
}
}   // namespace f4m_141761c10

// @f4 0x141761c80
namespace f4m_141761c80 {
// src: PC_PDB_2019 0x141761c80
static const unsigned int INVALID_ID = 0x7fffffff;
struct hknpConstraint { unsigned int m_id; unsigned int m_nextFreeId; char m_pad[0x30]; };
struct hknpConstraintManager {
    void* m_world; hknpConstraint* m_constraintBuffer; unsigned int m_capacity;
    unsigned int m_constraintBufferIsUserOwned; unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId; unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints; unsigned int m_peakConstraintId; char m_pad[4];
    void rebuildFreeList();
};
struct Ctx { hknpConstraintManager* p; };
void hknpConstraintManager::rebuildFreeList()
{
    unsigned int lastFree = 0;
    m_firstFreeConstraintId = INVALID_ID;
    m_peakConstraintId = INVALID_ID;
    Ctx ctx = { this };
    hknpConstraintManager* self = ctx.p;
    for (unsigned int i = lastFree; i < self->m_capacity; ++i)
    {
        hknpConstraint& c = self->m_constraintBuffer[i];
        if (c.m_id != INVALID_ID) { self->m_peakConstraintId = i; }
        else {
            if (self->m_firstFreeConstraintId != INVALID_ID) { self->m_constraintBuffer[lastFree].m_nextFreeId = i; }
            else { self->m_firstFreeConstraintId = i; }
            lastFree = i;
        }
    }
    if (lastFree != 0) { self->m_constraintBuffer[lastFree].m_nextFreeId = INVALID_ID; }
}
}   // namespace f4m_141761c80

// @f4 0x141761d00
namespace f4m_141761d00 {
class hknpConstraintManager
{
public:
    void checkConsistency() const;
};

// src: PC_PDB_2019 0x141761d00
void hknpConstraintManager::checkConsistency() const
{
}
}   // namespace f4m_141761d00

// @f4 0x141761d10
namespace f4m_141761d10 {
int FUN_141761d10(int apArg1, int apArg2)
{
    return ((unsigned int)apArg1 < (unsigned int)apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141761d10

// @f4 0x141761d20
namespace f4m_141761d20 {
struct hknpConstraintIdDiscriminant {};

template <typename TYPE, unsigned int INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;

    hkHandle() : m_value(INVALID_VALUE) {}
    explicit hkHandle(TYPE value) : m_value(value) {}

    bool operator<(TYPE other) const { return m_value < other; }
};

namespace hkMath {

template <typename T, typename U>
T max2(T x, U y);

// src: PC_PDB_2019 0x141761d20
template <>
hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>
max2<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, unsigned int>(
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> x,
    unsigned int y) {
    return (x < y) ? x : hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>(y);
}

} // namespace hkMath
}   // namespace f4m_141761d20

// @f4 0x141761d50
namespace f4m_141761d50 {
struct Handle {
    uint32_t value;
    Handle(uint32_t v) : value(v) {}
};

Handle FUN_141761d50(Handle x, uint32_t y)
{
    return x.value > y ? x : Handle(y);
}
}   // namespace f4m_141761d50

// @f4 0x141761d70
namespace f4m_141761d70 {
extern DWORD DAT_145b02960;

void FUN_1414ae960(void* threadData, int offset, int index);

void FUN_141761d70(int index, int tableIndex)
{
    void* tls = TlsGetValue(DAT_145b02960);
    void* threadData = *(void**)((char*)tls + 0x58);
    int offset = tableIndex * 0x38;
    return FUN_1414ae960(threadData, offset, index);
}
}   // namespace f4m_141761d70

// @f4 0x141761db0
namespace f4m_141761db0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_141761db0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141761db0
