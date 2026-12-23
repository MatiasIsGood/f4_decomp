// src/f4staging/f4blk_141bf0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bf1e90
namespace f4m_141bf1e90 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t stSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char* pInstance, unsigned int* puiState);
};

void* NiMalloc(size_t stSize);

class NiStream;

class NiMemObject {
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);
};

template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(unsigned int uiNumElements) { return (T*)NiMalloc(sizeof(T) * uiNumElements); }
};

template <class T, class TAlloc>
class NiTArray : public NiMemObject {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy) {}
    virtual ~NiTPrimitiveArray();
};

class NiBoundingVolume : public NiMemObject {
public:
    NiBoundingVolume() {}
    virtual void LoadBinary(NiStream& stream);
};

class NiUnionBV : public NiBoundingVolume {
public:
    NiUnionBV() : m_kBoundingVolume(2), m_uiWhichObjectIntersect(0) {}
    virtual void LoadBinary(NiStream& stream);
    static NiBoundingVolume* CreateFromStream(NiStream& stream);

    NiTPrimitiveArray<NiBoundingVolume*> m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

// src: PC_PDB_2019 0x141bf1e90
NiBoundingVolume* NiUnionBV::CreateFromStream(NiStream& stream)
{
    NiUnionBV* pkUnionBV = new NiUnionBV;
    pkUnionBV->LoadBinary(stream);
    return pkUnionBV;
}
}   // namespace f4m_141bf1e90
