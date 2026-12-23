#include "f4_common.h"
#include <string.h>

// src: PC_PDB_2019 0x141bf3380 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)
class NiStream;
class NiTransform;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Allocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO, UNIT_X, UNIT_Y, UNIT_Z and UNIT_ALL (src: PDB 1.10.155), static members the shared map does not name
extern const NiPoint3 DAT_145c08da0;
extern const NiPoint3 DAT_1438487a0;
extern const NiPoint3 DAT_1438487b0;
extern const NiPoint3 DAT_1438487c0;
extern const NiPoint3 DAT_1438487d0;

// src: PDB 1.10.155 (members, the default constructor, CreateFromData and its parameters)
class NiBox
{
public:
    // the zero box at the origin. The memset destinations are untyped, as the game's code shows: each block is zeroed
    // on its own.
    NiBox() : m_kCenter(DAT_145c08da0)
    {
        memset((void*)m_akAxis, 0, sizeof(m_akAxis));
        memset((void*)m_afExtent, 0, sizeof(m_afExtent));
    }

    void CreateFromData(unsigned short usQuantity, const NiPoint3* pkVertex);

    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (virtual slots 0 to 9 and their names)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume&) = 0;
    virtual bool operator==(const NiBoundingVolume&) const = 0;
};

// src: PDB 1.10.155 (base, member, the constructor and its parameters, SetBox, the overrides); the constructor's defaults are the
// unit extents at the origin along the unit axes
class NiBoxBV : public NiBoundingVolume
{
public:
    NiBoxBV(const NiPoint3& kExtent = DAT_1438487d0, const NiPoint3& kCenter = DAT_145c08da0,
            const NiPoint3& kXAvis = DAT_1438487a0, const NiPoint3& kYAvis = DAT_1438487b0,
            const NiPoint3& kZAxis = DAT_1438487c0);

    void SetBox(const NiBox& kBox) { m_kBox = kBox; }

    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&);
    virtual NiBoundingVolume* Create() const;
    virtual NiBoundingVolume* Clone() const;
    virtual void Copy(const NiBoundingVolume&);
    virtual bool operator==(const NiBoundingVolume&) const;

private:
    NiBox m_kBox;
};

namespace NiCollisionConvert
{
    // A box bounding volume around the usQuantity points at pkVertex, or none without points.
    NiBoundingVolume* ConvertToBoxBV(unsigned short usQuantity, const NiPoint3* pkVertex)
    {
        if (usQuantity == 0 || pkVertex == 0)
        {
            return 0;
        }

        NiBox kBox;
        kBox.CreateFromData(usQuantity, pkVertex);

        NiBoxBV* boxVolume = new NiBoxBV;
        boxVolume->SetBox(kBox);

        return boxVolume;
    }
}
