// src/f4staging/f4blk_141c50000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141c58ae0
namespace f4m_141c58ae0 {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
};
class NiGeometry : public NiObject {
};
class BSTriShape : public NiObject {
};

// src: RTTI (NiTNewInterface)
template <class T>
class NiTNewInterface {
};

// src: PDB 1.10.155 (NiTArray: m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy and the methods SetSize, SetAt, AddFirstEmpty; bodies are the library's usual ones)
template <class T, class Interface>
class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiMaxSize);                 // 0x141c5c390 (BSTriShape instance)
    void SetAt(unsigned int auiIndex, const T& arElement)
    {
        static const T kNull(0);
        if (auiIndex >= m_usSize) {
            m_usSize = auiIndex + 1;
            if (arElement != kNull)
                m_usESize++;
        } else if (arElement != kNull) {
            if (m_pBase[auiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[auiIndex] != kNull)
                m_usESize--;
        }
        m_pBase[auiIndex] = arElement;
    }
    unsigned int AddFirstEmpty(const T& arElement)
    {
        if (arElement == T(0))
            return 0xffffffff;
        for (unsigned short i = 0; i < m_usSize; i++) {
            if (m_pBase[i] == T(0)) {
                m_pBase[i] = arElement;
                m_usESize++;
                return i;
            }
        }
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        SetAt(uiIndex, arElement);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (NiTObjectArray: NiTArray's derived array)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: PDB 1.10.155 (BSStreamHeader: uiVersion first; size 0x1c8)
struct BSStreamHeader {
    unsigned int uiVersion;
    unsigned char unknown004[0x1c4];
};

// src: PDB 1.10.155 (NiStream: m_BSStreamHeader at +0x8)
class NiStream {
public:
    virtual ~NiStream();
    unsigned int GetNumberOfLinkIDs();
    NiObject* GetObjectFromLinkID();

    BSStreamHeader m_BSStreamHeader;
};

// src: PDB 1.10.155 (NiPSysEmitter: size 0x70; the base's members are not needed here)
class NiPSysEmitter {
public:
    virtual ~NiPSysEmitter();
    void FUN_141c62e90(NiStream& kStream);   // NiPSysEmitter::LinkObject, no map name
    virtual void LinkObject(NiStream& kStream);
    unsigned char unknown008[0x68];
};

// src: PDB 1.10.155 (NiPSysMeshEmitter: bGeomListChanged +0xa0, the arrays +0xb0 and +0xc8)
class NiPSysMeshEmitter : public NiPSysEmitter {
public:
    virtual void LinkObject(NiStream& kStream);

    unsigned char unknown070[0x30];
    bool bGeomListChanged;
    unsigned char unknownA1[0xf];
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry> > m_kNiGeomEmitterArray;
};

// src: PC_PDB_2019 0x141c58ae0
void NiPSysMeshEmitter::LinkObject(NiStream& kStream)
{
    FUN_141c62e90(kStream);
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    if (uiSize) {
        m_kGeomEmitterArray.SetSize(uiSize);
        for (unsigned int i = 0; i < uiSize; i++) {
            if (kStream.m_BSStreamHeader.uiVersion < 0x64) {
                m_kNiGeomEmitterArray.AddFirstEmpty(NiPointer<NiGeometry>(static_cast<NiGeometry*>(kStream.GetObjectFromLinkID())));
            } else {
                BSTriShape* pkShape = static_cast<BSTriShape*>(kStream.GetObjectFromLinkID());
                if (pkShape) {
                    m_kGeomEmitterArray.AddFirstEmpty(NiPointer<BSTriShape>(pkShape));
                    bGeomListChanged = true;
                }
            }
        }
    }
}
}   // namespace f4m_141c58ae0

// @f4 0x141c58de0
namespace f4m_141c58de0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
class NiObject {
};

// src: RTTI
class NiPSysMeshEmitter : public NiObject {
public:
    // NiPSysMeshEmitter::NiPSysMeshEmitter  // src: modding community (Buffout 4 PDB)
    NiPSysMeshEmitter* FUN_141c592d0();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysMeshEmitter::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x100, 0x10, true);  // sizeof(NiPSysMeshEmitter)
    if (memory) {
        return static_cast<NiPSysMeshEmitter*>(memory)->FUN_141c592d0();
    }
    return 0;
}
}   // namespace f4m_141c58de0

// @f4 0x141c58e70
namespace f4m_141c58e70 {
// NiPSysMeshEmitter constructor: emits particles from the surface of a list of meshes.

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

class BSTriShape : public NiRefObject
{
};

class NiGeometry : public NiRefObject
{
};

// Smart pointer that holds one reference on a NiRefObject.
template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        if (object != other.object)
        {
            if (other.object)
                other.object->IncRefCount();
            T* previous = object;
            object = other.object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    T* object;
};

template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int maxSize, unsigned int growBy)
    {
        this->maxSize = static_cast<uint16_t>(maxSize);
        this->growBy = static_cast<uint16_t>(growBy);
        size = 0;
        endIndex = 0;
        if (this->growBy == 0)
            this->growBy = 1;
        if (this->maxSize > 0)
            base = TAlloc::Allocate(this->maxSize);
        else
            base = 0;
    }
    virtual ~NiTArray();

    void SetSize(unsigned int newMaxSize);
    void SetAt(unsigned int index, const T& element);

    unsigned int SetAtGrow(unsigned int index, const T& element)
    {
        if (index >= maxSize)
            SetSize(index + growBy);
        SetAt(index, element);
        return index;
    }
    unsigned int Add(const T& element) { return SetAtGrow(size, element); }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t endIndex;
    uint16_t growBy;
};

template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int index, const T& element)
{
    static const T empty(0);
    if (index >= size)
    {
        size = static_cast<uint16_t>(index + 1);
        if (element != empty)
            ++endIndex;
    }
    else if (element != empty)
    {
        if (base[index] == empty)
            ++endIndex;
    }
    else if (base[index] != empty)
    {
        --endIndex;
    }
    base[index] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned int maxSize, unsigned int growBy) : NiTArray<T, NiTNewInterface<T> >(maxSize, growBy) {}
    virtual ~NiTObjectArray();
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A BSTArray whose element type is not modelled here.
struct EmitterArray
{
    EmitterArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class NiPSysEmitter
{
protected:
    NiPSysEmitter(const char* name, unsigned int order, float speed, float speedVariation, float declination,
                  float declinationVariation, float planarAngle, float planarAngleVariation, NiColorA initialColor,
                  float initialRadius, float lifeSpan, float lifeSpanVariation, float radiusVariation);

public:
    virtual ~NiPSysEmitter();

    long refCount;
    const char* name;
    uint32_t order;
    void* target;
    bool active;
    float speed;
    float speedVariation;
    float declination;
    float declinationVariation;
    float planarAngle;
    float planarAngleVariation;
    NiColorA initialColor;
    float initialRadius;
    float radiusVariation;
    float lifeSpan;
    float lifeSpanVariation;
    float rotationAngle;
    float rotationAngleVariation;
};

class NiPSysMeshEmitter : public NiPSysEmitter
{
public:
    enum MeshEmissionType
    {
        EMIT_FROM_VERTICES,
        EMIT_FROM_FACE_CENTER,
        EMIT_FROM_EDGE_CENTER,
        EMIT_FROM_FACE_SURFACE,
        EMIT_FROM_EDGE_SURFACE
    };
    enum InitialVelocityType
    {
        VELOCITY_USE_NORMALS,
        VELOCITY_USE_RANDOM,
        VELOCITY_USE_DIRECTION
    };

    NiPSysMeshEmitter(const char* name, BSTriShape* emitterMesh, MeshEmissionType emissionType,
                      InitialVelocityType velocityType, NiPoint3 emissionAxis, float speed, float speedVariation,
                      float declination, float declinationVariation, float planarAngle, float planarAngleVariation,
                      NiColorA initialColor, float initialRadius, float lifeSpan, float lifeSpanVariation,
                      float radiusVariation);
    virtual ~NiPSysMeshEmitter();


    EmitterArray emitterPositions;
    EmitterArray emitterNormals;
    bool meshesUpdated;
    uint32_t nextMeshIndex;
    bool useGeometry;
    NiTObjectArray<NiPointer<BSTriShape> > emitterMeshes;
    NiTObjectArray<NiPointer<NiGeometry> > emitterGeometries;
    InitialVelocityType initialVelocityType;
    MeshEmissionType emissionType;
    void* emitterData;
    NiPoint3 emissionAxis;
};

// src: RTTI (decorated constructor name in the symbol map) 0x141c58e70
NiPSysMeshEmitter::NiPSysMeshEmitter(const char* name, BSTriShape* emitterMesh, MeshEmissionType emissionType,
                                     InitialVelocityType velocityType, NiPoint3 emissionAxis, float speed,
                                     float speedVariation, float declination, float declinationVariation,
                                     float planarAngle, float planarAngleVariation, NiColorA initialColor,
                                     float initialRadius, float lifeSpan, float lifeSpanVariation,
                                     float radiusVariation)
    : NiPSysEmitter(name, 1000, speed, speedVariation, declination, declinationVariation, planarAngle,
                    planarAngleVariation, initialColor, initialRadius, lifeSpan, lifeSpanVariation, radiusVariation),
      meshesUpdated(false), nextMeshIndex(0), useGeometry(false), emitterMeshes(1, 2), emitterGeometries(0, 1),
      initialVelocityType(velocityType), emissionType(emissionType), emissionAxis(emissionAxis)
{
    if (emitterMesh)
        emitterMeshes.Add(emitterMesh);
}
}   // namespace f4m_141c58e70
