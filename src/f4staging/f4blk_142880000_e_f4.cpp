// src/f4staging/f4blk_142880000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14288ed40
namespace f4m_14288ed40 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

class BSTriShape : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class ImageSpaceTexture;
class ImageSpaceEffectParam;
template <class T> class NiTMallocInterface;

template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();
    class EffectInput;

    // Member names in this base are inferred from their types and use.
    bool uiUnknown08; // meaning unknown
    bool uiUnknown09; // meaning unknown
    NiTPrimitiveArray<ImageSpaceEffect*> effects;
    NiTPrimitiveArray<ImageSpaceEffectParam*> parameters;
    NiTPrimitiveArray<ImageSpaceTexture*> textures;
    NiTPrimitiveArray<ImageSpaceTexture*> unknownTextures; // second texture array, meaning unknown
    NiTPrimitiveArray<EffectInput*> inputs;
    NiTPrimitiveArray<int*> indices;
    bool uiUnknownA0; // meaning unknown
    unsigned int uiUnknownA4; // meaning unknown
    bool uiUnknownA8; // meaning unknown
};

class ImageSpaceEffectWaterDisplacement : public ImageSpaceEffect
{
public:
    ImageSpaceEffectWaterDisplacement();
    NiPointer<BSTriShape> spPartialScreenTriShape;
    float fTime, fLastTime;
    float fTimeBetweenRipples, fTimeFromLastRipple;
    float fTimeBetweenSimulations, fTimeFromLastSimulation;
};

extern ImageSpaceEffectWaterDisplacement* DAT_146732d80;
extern float DAT_146732d60;
extern float DAT_146732de0, DAT_146732de4, DAT_146732de8, DAT_146732dec;
extern float DAT_146732df0, DAT_146732df4, DAT_146732df8, DAT_146732dfc;

// src: PC_PDB_2019 0x14288ed40
ImageSpaceEffectWaterDisplacement::ImageSpaceEffectWaterDisplacement()
{
    textures.SetSize(2);
    DAT_146732d80 = this;
    fTime = fLastTime = 0.0f;
    fTimeBetweenRipples = 0.1f;
    fTimeFromLastRipple = 0.1f;
    fTimeBetweenSimulations = 1.0f;
    fTimeFromLastSimulation = 0.0f;
    DAT_146732d60 = 0.0f;
    DAT_146732de0 = 0.1f;
    DAT_146732de4 = 0.6f;
    DAT_146732de8 = 0.985f;
    DAT_146732dec = 0.01f;
    DAT_146732df0 = 0.4f;
    DAT_146732df4 = 0.6f;
    DAT_146732df8 = 0.985f;
    DAT_146732dfc = 0.05f;
    spPartialScreenTriShape = 0;
}
}   // namespace f4m_14288ed40
