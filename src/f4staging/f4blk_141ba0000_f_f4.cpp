// src/f4staging/f4blk_141ba0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bafc20
namespace f4m_141bafc20 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class NiPoint2;
class NiColorA;
class NiRTTI;
class NiCloningProcess;
class NiStream;

extern "C" const NiPoint3 DAT_145c08da0;
extern "C" unsigned short DAT_143848dc8;

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* AsNode();
    virtual const void* AsNode() const;
    virtual void* AsSwitchNode();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual void* AsGeometry();
    virtual void* AsTriStrips();
    virtual void* AsTriShape();
    virtual void* AsDynamicTriShape();
    virtual void* AsMeshLODTriShape();
    virtual void* QueryType13();
    virtual void* AsSubIndexTriShape();
    virtual void* QueryType15();
    virtual void* QueryType16();
    virtual void* QueryType17();
    virtual void* QueryType18();
    virtual void* QueryType19();
    virtual void* QueryType20();
    virtual void* QueryType21();
    virtual void* QueryType22();
    virtual void* QueryType23();
    virtual void* QueryType24();
    virtual void* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;

protected:
    NiObject();

private:
    unsigned int references;
    unsigned int objectPadding;
};

class NiBound {
public:
    NiBound() : center(DAT_145c08da0), radius(0.0f) {}
    void ComputeFromData(int count, const NiPoint3* vertices);

private:
    NiPoint3 center;
    float radius;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    volatile uint64_t state;
};

class NiAdditionalGeometryData : public NiObject {
    unsigned char streamState[7];

public:
    bool keepDirtyFlags;
};

template <class T> class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    ~NiPointer();
    T* Get() const { return pointer; }

private:
    T* pointer;
};

class NiGeometryData : public NiObject {
public:
    enum DataFlags { kHasTextureCoordinates = 1 };

    template <class T> class TPtrAllocation {
    public:
        const T* Get() const { return pointer; }

    private:
        T* pointer;
    };

    virtual ~NiGeometryData();
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream& stream) override;
    void LinkObject(NiStream& stream) override;
    bool RegisterStreamables(NiStream& stream) override;
    void SaveBinary(NiStream& stream) override;
    bool IsEqual(NiObject* other) override;
    virtual unsigned short GetVertexCount() const;

protected:
    NiGeometryData(unsigned short count, TPtrAllocation<NiPoint3> vertices, TPtrAllocation<NiPoint3> normals,
                   TPtrAllocation<NiColorA> colors, TPtrAllocation<NiPoint2> textureCoordinates,
                   unsigned short textureSets, DataFlags flags);

private:
    unsigned short vertexCount;
    unsigned short id;
    unsigned short dirtyFlags;
    unsigned short dataFlags;
    uint64_t reserved;
    NiBound bound;
    TPtrAllocation<NiPoint3> vertices;
    TPtrAllocation<NiPoint3> normals;
    TPtrAllocation<NiColorA> colors;
    TPtrAllocation<NiPoint2> textureCoordinates;
    BSReadWriteLock dataLock;
    unsigned int changeCount;
    NiPointer<NiAdditionalGeometryData> additionalData;
    unsigned int consistency;
};

// src: PC_PDB_2019 0x141bafc20
NiGeometryData::NiGeometryData(unsigned short count, TPtrAllocation<NiPoint3> positions, TPtrAllocation<NiPoint3> normals,
                               TPtrAllocation<NiColorA> colors, TPtrAllocation<NiPoint2> textureCoordinates,
                               unsigned short textureSets, DataFlags flags)
    : vertexCount(count), id(0), dirtyFlags(0), dataFlags(0), vertices(positions), normals(normals), colors(colors),
      textureCoordinates(textureCoordinates), dataLock(BSReadWriteLock()), changeCount(0)
{
    dataFlags &= 0x0ffe;
    const unsigned short textureFlags = textureSets & kHasTextureCoordinates;
    consistency = 0x10000;
    dataFlags |= textureFlags | static_cast<unsigned short>(flags);
    if (vertexCount && vertices.Get())
        bound.ComputeFromData(vertexCount, vertices.Get());
    id = DAT_143848dc8++;
    if (!additionalData.Get() || !additionalData.Get()->keepDirtyFlags)
        dirtyFlags &= 0x8fff;
}
}   // namespace f4m_141bafc20

// @f4 0x141bafd40
namespace f4m_141bafd40 {
class NiObject
{
    unsigned int m_uiRefCount, m_flags;
protected:
    NiObject();
public:
    virtual ~NiObject();
};
struct NiPoint3 { float x,y,z; NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {} };
extern const NiPoint3 DAT_145c08da0;
struct NiBound
{
    NiPoint3 center;
    float radius;
    NiBound() : center(DAT_145c08da0), radius(0) {}
};
class BSReadWriteLock
{
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
public:
    BSReadWriteLock();
};
class NiAdditionalGeometryData : public NiObject
{
public:
    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
};
template<class T> class NiPointer { T* m_pointer; public: NiPointer(T* pointer=0) : m_pointer(pointer) {} operator T*() const {return m_pointer;} T* operator->() const {return m_pointer;} };
class NiGeometryData : public NiObject
{
    unsigned short m_usVertices, m_usID, m_usDirtyFlags, m_usDataFlags;
    __declspec(align(16)) NiBound m_kBound;
    NiPoint3* VertexA;
    NiPoint3* NormalA;
    void* ColorA;
    void* TextureA;
    BSReadWriteLock VBLock;
    unsigned int m_uiMaterialCRC;
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData;
    unsigned char m_ucKeepFlags, m_ucCompressFlags;
    bool m_bSaveVertexData, m_bIgnoreKeepFlags;
bool IsBSPacked() const { if (m_spAdditionalGeomData) return m_spAdditionalGeomData->bIsBSPackedAGD; return false; }
protected:
    NiGeometryData();
public:
    virtual ~NiGeometryData();
};
// src: PC_PDB_2019 0x141bafd40
NiGeometryData::NiGeometryData() : m_usVertices(0), m_usID(0), m_usDirtyFlags(0), m_usDataFlags(0), VertexA(0), NormalA(0), ColorA(0), TextureA(0), VBLock(BSReadWriteLock()), m_uiMaterialCRC(0), m_spAdditionalGeomData(0), m_ucKeepFlags(0), m_ucCompressFlags(0), m_bSaveVertexData(true), m_bIgnoreKeepFlags(false)
{
    if (!IsBSPacked())
        m_usDirtyFlags &= 0x8fff;
}


}   // namespace f4m_141bafd40
