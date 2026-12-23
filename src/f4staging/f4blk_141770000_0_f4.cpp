// src/f4staging/f4blk_141770000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141770ad0
namespace f4m_141770ad0 {
// src: PC_PDB_2019 0x141770ad0  hknpSetMaterialFrictionCommand::executeCommand (Havok 2014.1, hknpApiCommands)

struct hknpMaterialId
{
    hkUint16 m_value;
    __forceinline int value() const { return m_value; }
};

class hknpMaterial
{
public:
    hknpMaterial(const hknpMaterial& other);

    hkStringPtr m_name;
    hkUint8 m_pad8[0x12 - 0x08];
    hkHalf m_dynamicFriction;
    hkUint8 m_pad14[0x16 - 0x14];
    hkHalf m_restitution;
    hkUint8 m_pad18[0x50 - 0x18];
};

class hknpMaterialLibrary
{
public:
    __forceinline const hknpMaterial& getEntry(hknpMaterialId id) const { return m_entries[id.value()]; }
    void updateEntry(hknpMaterialId id, const hknpMaterial& material);

    hkUint8 m_pad0[0x28];
    hknpMaterial* m_entries;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteScope
{
    __forceinline hknpWriteScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld
{
public:
    __forceinline void checkNotInSimulation() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline hknpMaterialLibrary* accessMaterialLibrary()
    {
        hknpWriteScope scope(m_threadSafetyCheck);
        checkNotInSimulation();
        return m_materialLibrary;
    }

    hkUint8 m_pad0[0x5c8];
    hknpMaterialLibrary* m_materialLibrary;
    hkUint8 m_pad1[0x690 - 0x5d0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSetMaterialFrictionCommand
{
public:
    void executeCommand(hknpWorld* world) const;

    hkUint8 m_header[0xc];
    hknpMaterialId m_materialId;
    hkHalf m_dynamicFriction;
};

void hknpSetMaterialFrictionCommand::executeCommand(hknpWorld* world) const
{
    hknpMaterial material = world->getMaterialLibrary()->getEntry(m_materialId);
    material.m_dynamicFriction = m_dynamicFriction;
    world->accessMaterialLibrary()->updateEntry(m_materialId, material);
}
}   // namespace f4m_141770ad0

// @f4 0x141770b90
namespace f4m_141770b90 {
// src: PC_PDB_2019 0x141770b90  hknpSetMaterialRestitutionCommand::executeCommand (Havok 2014.1, hknpApiCommands)

struct hknpMaterialId
{
    hkUint16 m_value;
    __forceinline int value() const { return m_value; }
};

class hknpMaterial
{
public:
    hknpMaterial(const hknpMaterial& other);

    hkStringPtr m_name;
    hkUint8 m_pad8[0x12 - 0x08];
    hkHalf m_dynamicFriction;
    hkUint8 m_pad14[0x16 - 0x14];
    hkHalf m_restitution;
    hkUint8 m_pad18[0x50 - 0x18];
};

class hknpMaterialLibrary
{
public:
    __forceinline const hknpMaterial& getEntry(hknpMaterialId id) const { return m_entries[id.value()]; }
    void updateEntry(hknpMaterialId id, const hknpMaterial& material);

    hkUint8 m_pad0[0x28];
    hknpMaterial* m_entries;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteScope
{
    __forceinline hknpWriteScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld
{
public:
    __forceinline void checkNotInSimulation() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline hknpMaterialLibrary* accessMaterialLibrary()
    {
        hknpWriteScope scope(m_threadSafetyCheck);
        checkNotInSimulation();
        return m_materialLibrary;
    }

    hkUint8 m_pad0[0x5c8];
    hknpMaterialLibrary* m_materialLibrary;
    hkUint8 m_pad1[0x690 - 0x5d0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSetMaterialRestitutionCommand
{
public:
    void executeCommand(hknpWorld* world) const;

    hkUint8 m_header[0xc];
    hknpMaterialId m_materialId;
    hkHalf m_restitution;
};

void hknpSetMaterialRestitutionCommand::executeCommand(hknpWorld* world) const
{
    hknpMaterial material = world->getMaterialLibrary()->getEntry(m_materialId);
    material.m_restitution = m_restitution;
    world->accessMaterialLibrary()->updateEntry(m_materialId, material);
}
}   // namespace f4m_141770b90
