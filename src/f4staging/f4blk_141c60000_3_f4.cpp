// src/f4staging/f4blk_141c60000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141c638b0
namespace f4m_141c638b0 {
// src: PC_PDB_2019 0x141c638b0

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    void Deallocate(void* data, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


class NiCloningProcess;
void* NiMalloc(size_t bytes);
void NiFree(void* data);

class NiMemObject
{
public:
    static void* operator new[](size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void operator delete[](void* data) { MemoryManager::GetSingleton()->Deallocate(data, false); }
};

class NiPoint3 : public NiMemObject
{
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    float x, y, z;
};

class NiQuaternion : public NiMemObject
{
public:
    NiQuaternion() {}
    float w, x, y, z;
};

class NiColorA
{
public:
    float r, g, b, a;
};

struct NiBound
{
    NiPoint3 center;
    union { float radius; int radiusBits; };
    void Set(const NiPoint3& position, float extent)
    {
        center = position;
        radius = extent;
    }
};

class NiParticleInfo : public NiMemObject
{
public:
    NiParticleInfo();
private:
    unsigned char particleState[32];
};
class NiObject
{
public:
    void CopyMembers(NiObject*, NiCloningProcess&);
private:
    unsigned char baseState[16];
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

class NiParticlesData : public NiObject
{
public:
    void ReplaceRotations(NiQuaternion*);
    void FUN_141bd35b0(float* values); // ReplaceSizes for the array at 0x50
    void FUN_141bd3580(float* values); // ReplaceSizes for the array at 0x48
    void ReplaceRotationAngles(float*);
    void ReplaceRotationAxes(NiPoint3*);
    void ReplaceTextureIndices(unsigned char*);
    void ReplaceSubTextureOffsets(NiColorA*, unsigned int);

protected:
    unsigned short initialCount, vertexCount, activeCount;
    unsigned char beforeBound[10];
    NiBound bound;
    NiQuaternion* rotations;
    NiPoint3* vertices;
    NiColorA* colors;
    float* sizes;
    float* radii;
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiColorA* subTextureOffsets;
    unsigned char* textureIndices;
    unsigned int subTextureCount;
    float textureAspectRatio;
    float aspectParameters[3];
    NiTFlags<unsigned short, NiParticlesData> flags;
};

class __declspec(align(16)) NiPSysData : public NiParticlesData
{
public:
    void CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning);
private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

static_assert(sizeof(NiPSysData) == 176, "NiPSysData size");

void NiPSysData::CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->vertexCount = vertexCount;
    pkDest->activeCount = activeCount;
    pkDest->vertices = static_cast<NiPoint3*>(NiMalloc(vertexCount * sizeof(NiPoint3)));
    memset(pkDest->vertices, 0, vertexCount * sizeof(NiPoint3));
    if (colors)
        pkDest->colors = static_cast<NiColorA*>(NiMalloc(vertexCount * sizeof(NiColorA)));

    NiQuaternion* newRotations = 0;
    if (rotations)
    {
        newRotations = new NiQuaternion[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiQuaternion);
        memcpy_s(newRotations, bytes, rotations, bytes);
    }
    pkDest->ReplaceRotations(newRotations);

    float* newRadii = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
    unsigned int floatBytes = vertexCount * sizeof(float);
    memcpy_s(newRadii, floatBytes, radii, floatBytes);
    pkDest->FUN_141bd35b0(newRadii);

    float* newSizes = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
    memcpy_s(newSizes, floatBytes, sizes, floatBytes);
    pkDest->FUN_141bd3580(newSizes);
    pkDest->activeCount = activeCount;

    if (rotationAngles)
    {
        float* angles = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
        memcpy_s(angles, floatBytes, rotationAngles, floatBytes);
        pkDest->ReplaceRotationAngles(angles);
    }
    if (rotationAxes)
    {
        NiPoint3* axes = new NiPoint3[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiPoint3);
        memcpy_s(axes, bytes, rotationAxes, bytes);
        pkDest->ReplaceRotationAxes(axes);
    }
    if (textureIndices)
    {
        unsigned char* indices = static_cast<unsigned char*>(NiMalloc(vertexCount));
        unsigned int bytes = vertexCount;
        memcpy_s(indices, bytes, textureIndices, bytes);
        pkDest->ReplaceTextureIndices(indices);
    }
    if (subTextureOffsets)
    {
        NiColorA* offsets = static_cast<NiColorA*>(NiMalloc(subTextureCount * sizeof(NiColorA)));
        unsigned int bytes = subTextureCount * sizeof(NiColorA);
        memcpy_s(offsets, bytes, subTextureOffsets, bytes);
        pkDest->ReplaceSubTextureOffsets(offsets, subTextureCount);
    }
    pkDest->textureAspectRatio = textureAspectRatio;
    pkDest->flags.Set(0, flags.Get(0));
    pkDest->flags.Set(1, flags.Get(1));
    pkDest->flags.Set(8, flags.Get(8));
    pkDest->aspectParameters[0] = aspectParameters[0];
    pkDest->aspectParameters[1] = aspectParameters[1];
    pkDest->aspectParameters[2] = aspectParameters[2];

    NiParticleInfo* info = 0;
    if (m_pkParticleInfo)
    {
        info = new NiParticleInfo[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiParticleInfo);
        memcpy_s(info, bytes, m_pkParticleInfo, bytes);
    }
    delete[] pkDest->m_pkParticleInfo;
    pkDest->m_pkParticleInfo = info;

    float* speeds = 0;
    if (m_pfRotationSpeeds)
    {
        speeds = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
        unsigned int bytes = vertexCount * sizeof(float);
        memcpy_s(speeds, bytes, m_pfRotationSpeeds, bytes);
    }
    NiFree(pkDest->m_pfRotationSpeeds);
    pkDest->m_pfRotationSpeeds = speeds;
    pkDest->m_usNumAddedParticles = m_usNumAddedParticles;
    pkDest->m_usAddedParticlesBase = m_usAddedParticlesBase;
    pkDest->bound.Set(bound.center, bound.radius);
}
}   // namespace f4m_141c638b0

// @f4 0x141c63d40
namespace f4m_141c63d40 {
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void *FUN_141b3d6c0(size_t stSizeInBytes);
class NiMemObject {
public:
    static void *operator new[](size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};
class NiPoint3 : public NiMemObject {
public:
    float x, y, z;
};
class NiParticleInfo : public NiMemObject {
public:
    NiPoint3 velocity;
    float fAge, fLifeSpan, fLastUpdate;
    unsigned short usCode;
    unsigned char flags[6];
    NiParticleInfo();
};
class NiQuaternion { float w, x, y, z; };
extern void FUN_141ba9290(const NiQuaternion *self, float &angle, NiPoint3 &axis);
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsGood() const;
    virtual void Seek(int);
    virtual size_t GetPosition() const;
    virtual void CopyFrom(NiBinaryStream*);
    virtual size_t DoRead(void *, size_t);
    size_t m_uiAbsoluteCurrentPos;
    void Read(void *dest, size_t size) { m_uiAbsoluteCurrentPos += DoRead(dest, size); }
};
class NiStream {
public:
    char streamHeader[0x200];
    unsigned m_uiNifFileVersion;
    char streamData[0x194];
    NiBinaryStream *m_pkIstr;
};
class NiParticlesData {
public:
    virtual void LoadBinary(NiStream&);
    char objectData[0xa];
    unsigned short m_usVertices;
    char boundData[0x1c];
    NiQuaternion *m_pkRotations;
    void *pPositions, *pColors;
    float *m_pfRadii, *m_pfSizes, *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    char textureData[0x28];
};
extern void FUN_141bd2420(NiParticlesData *self, NiStream &kStream);
extern void FUN_141bd35e0(NiParticlesData *self, NiQuaternion *pkRotations);
class NiPSysData : public NiParticlesData {
public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
    virtual void LoadBinary(NiStream &kStream);
};

// src: PC_PDB_2019 0x141c63d40
void NiPSysData::LoadBinary(NiStream &kStream)
{
    FUN_141bd2420(this, kStream);
    if (kStream.m_uiNifFileVersion < 0x0a030005 && m_pkRotations) {
        m_pfRotationAngles = static_cast<float*>(FUN_141b3d6c0(m_usVertices * sizeof(float)));
        m_pkRotationAxes = new NiPoint3[m_usVertices];
        for (unsigned short i = 0; i < m_usVertices; ++i)
            FUN_141ba9290(&m_pkRotations[i], m_pfRotationAngles[i], m_pkRotationAxes[i]);
        FUN_141bd35e0(this, 0);
    }
    m_pkParticleInfo = new NiParticleInfo[m_usVertices];
    if (kStream.m_uiNifFileVersion >= 0x14000002) {
        bool bHasRotationSpeeds;
        kStream.m_pkIstr->Read(&bHasRotationSpeeds, sizeof(bHasRotationSpeeds));
        if (bHasRotationSpeeds)
            m_pfRotationSpeeds = static_cast<float*>(FUN_141b3d6c0(m_usVertices * sizeof(float)));
    } else if (m_pfRotationAngles) {
        m_pfRotationSpeeds = static_cast<float*>(FUN_141b3d6c0(m_usVertices * sizeof(float)));
        memset(m_pfRotationSpeeds, 0, m_usVertices * sizeof(float));
    }
}
}   // namespace f4m_141c63d40
