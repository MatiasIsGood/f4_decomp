#include "f4_common.h"

// src: PC_PDB_2019 0x141bee740 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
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

// src: PDB 1.10.155 (members, the default constructor)
class NiPlane
{
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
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

protected:
    NiBoundingVolume() {}
};

// src: PDB 1.10.155 (base, members, the copy constructor and its parameter, GetPlane, GetCenter, SetPlane, the
// overrides)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    NiHalfSpaceBV(const NiHalfSpaceBV& kABV) : NiBoundingVolume()
    {
        SetPlane(kABV.GetPlane());
        m_kCenter = kABV.GetCenter();
    }

    const NiPlane& GetPlane() const { return m_kPlane; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
    void SetPlane(const NiPlane& kPlane);

    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&);
    virtual NiBoundingVolume* Create() const;
    virtual NiBoundingVolume* Clone() const;
    virtual void Copy(const NiBoundingVolume&);
    virtual bool operator==(const NiBoundingVolume&) const;

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// A copy of this half space.
NiBoundingVolume* NiHalfSpaceBV::Clone() const
{
    NiHalfSpaceBV* clone = new NiHalfSpaceBV(*this);
    return clone;
}