// src/f4staging/f4blk_141c20000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c2a960
namespace f4m_141c2a960 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiInterpolator {
public:
    virtual ~NiInterpolator();
protected:
    NiInterpolator();
public:
    unsigned char pad08[0x10];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer();
    T* m_pObject;
};

template <class T, class TOwner>
class NiTFlags {
public:
    NiTFlags() : m_uFlags(0) {}
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            SetField(uMask);
        else
            ClearField(uMask);
    }
    void SetField(T uMask) { m_uFlags |= uMask; }
    void ClearField(T uMask) { m_uFlags &= ~uMask; }
    T m_uFlags;
};

class NiBlendInterpolator : public NiInterpolator {
public:
    enum { MANAGER_CONTROLLED_MASK = 0x01 };
    enum { INVALID_INDEX = 0xFF };

    class InterpArrayItem {
    public:
        InterpArrayItem() : m_spInterpolator(0), m_fWeight(0.0f), m_fNormalizedWeight(0.0f), m_cPriority(0),
            m_fEaseSpinner(0.0f), m_fUpdateTime(-3.402823466e+38f) {}
        static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete[](void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual ~NiBlendInterpolator();
    void SetManagerControlled(bool bManagerControlled) { m_uFlags.SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK); }
protected:
    NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
public:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// src: PC_PDB_2019 0x141c2a960
NiBlendInterpolator::NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize)
    : m_ucArraySize(ucArraySize), m_ucInterpCount(0), m_ucSingleIdx(INVALID_INDEX), m_cHighPriority(-128),
      m_cNextHighPriority(-128), m_pkInterpArray(0), m_pkSingleInterpolator(0), m_fWeightThreshold(fWeightThreshold),
      m_fSingleTime(-3.402823466e+38f), m_fHighSumOfWeights(-3.402823466e+38f), m_fNextHighSumOfWeights(-3.402823466e+38f),
      m_fHighEaseSpinner(-3.402823466e+38f)
{
        m_uFlags.SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK);
    if (m_ucArraySize > 0)
        m_pkInterpArray = new InterpArrayItem[m_ucArraySize];
}
}   // namespace f4m_141c2a960

// @f4 0x141c2ab00
namespace f4m_141c2ab00 {
// src: Gamebryo 2.6 NiBlendInterpolator.cpp:287, NiBlendInterpolator.h:93,
//      NiBlendInterpolator.inl:15, and NiSmartPointer.h:58.
// src: PC_PDB_2019 0x141c2ab00 (Fallout 4 layout and signature).

class NiMemObject
{
public:
    static void* operator new[](size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete[](void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        T* newObject = other.m_pObject;
        if (oldObject != newObject)
        {
            if (newObject)
                newObject->IncRefCount();
            m_pObject = newObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
};

class NiInterpolator : public NiObject
{
protected:
    float m_fLastTime;
};

template <class T, class Owner>
struct NiTFlags
{
    T m_uFlags;
};

// src: PC_PDB_2019 0x141c2ab00 (array growth setting read by ReallocateArrays).
extern unsigned char DAT_14384aa08;

class NiBlendInterpolator : public NiInterpolator
{
protected:
    virtual bool ReallocateArrays();

    struct InterpArrayItem : NiMemObject
    {
        InterpArrayItem()
            : m_fWeight(0.0f), m_fNormalizedWeight(0.0f), m_cPriority(0),
              m_fEaseSpinner(0.0f), m_fUpdateTime(-FLT_MAX)
        {
        }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

bool NiBlendInterpolator::ReallocateArrays()
{
    if (DAT_14384aa08 == 0)
        return false;

    unsigned char ucNewArraySize = m_ucArraySize + DAT_14384aa08;
    if (ucNewArraySize < 4)
        ucNewArraySize = 4;

    InterpArrayItem* pkNewInterpArray = new InterpArrayItem[ucNewArraySize];
    unsigned char uc;
    for (uc = 0; uc < m_ucArraySize; uc++)
        pkNewInterpArray[uc] = m_pkInterpArray[uc];

    // Q14: Keep the explicit null check, consistent with the separate test and delete lines in the PDB.
    if (m_pkInterpArray)
        delete[] m_pkInterpArray;
    m_ucArraySize = ucNewArraySize;
    m_pkInterpArray = pkNewInterpArray;
    return true;
}
}   // namespace f4m_141c2ab00
