// src/f4staging/f4blk_141bf0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bf2060
namespace f4m_141bf2060 {
void* FUN_141b3d6c0(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(FUN_141b3d6c0(sizeof(T) * count)); }
};

template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned short maxSize = 0, unsigned short growBy = 1)
        : m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        if (m_usMaxSize > 0)
            m_pBase = Allocator::Allocate(m_usMaxSize);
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
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned short maxSize = 0, unsigned short growBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy)
    {
    }
    virtual ~NiTPrimitiveArray();
};

class NiBoundingVolume
{
public:
    NiBoundingVolume() {}
    virtual ~NiBoundingVolume();
};

// src: RTTI
class NiUnionBV : public NiBoundingVolume
{
public:
    NiUnionBV();
    virtual ~NiUnionBV();

    NiTPrimitiveArray<NiBoundingVolume*> m_kBoundingVolume;
    uint32_t unk20;
};

NiUnionBV::NiUnionBV() : m_kBoundingVolume(2, 1)
{
    unk20 = 0;
}
}   // namespace f4m_141bf2060

// @f4 0x141bf2370
namespace f4m_141bf2370 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

void* NiMalloc(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(NiMalloc(sizeof(T) * count)); }
};

// Array field names are reasoned guesses: pItems, usCapacity, usCount, usFilled (non-null slots), usGrowStep.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned int maxSize, unsigned int growBy)
        : usCapacity(static_cast<unsigned short>(maxSize)), usCount(0), usFilled(0), usGrowStep(static_cast<unsigned short>(growBy))
    {
        pItems = usCapacity ? Allocator::Allocate(usCapacity) : 0;
    }
    virtual ~NiTArray();

    unsigned int GetSize() const { return usCount; }
    T GetAt(unsigned int index) const { return pItems[index]; }
    void SetSize(unsigned int size);
    void SetAt(unsigned int index, const T& element)
    {
        if (index >= usCount)
        {
            usCount = static_cast<unsigned short>(index + 1);
            if (element)
                usFilled++;
        }
        else
        {
            if (element)
            {
                if (!pItems[index])
                    usFilled++;
            }
            else
            {
                if (pItems[index])
                    usFilled--;
            }
        }
        pItems[index] = element;
    }

protected:
    T* pItems;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short usFilled;
    unsigned short usGrowStep;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int maxSize = 0, unsigned int growBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy) {}
};

class NiTransform;

class NiBoundingVolume
{
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    virtual ~NiBoundingVolume();
    // Slots 0x08-0x28 are not used here: placeholders.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual NiBoundingVolume* Create() const = 0;
};

class NiUnionBV : public NiBoundingVolume
{
public:
    NiUnionBV() : m_kBoundingVolume(2, 1), m_uiWhichObjectIntersect(0) {}

    virtual NiBoundingVolume* Create() const;

    NiTPrimitiveArray<NiBoundingVolume*> m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

// src: PC_PDB_2019 0x141bf2370
NiBoundingVolume* NiUnionBV::Create() const
{
    NiUnionBV* pUnion = new NiUnionBV;
    pUnion->m_kBoundingVolume.SetSize(m_kBoundingVolume.GetSize());
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
        pUnion->m_kBoundingVolume.SetAt(i, m_kBoundingVolume.GetAt(i)->Create());
    return pUnion;
}
}   // namespace f4m_141bf2370

// @f4 0x141bf2ca0
namespace f4m_141bf2ca0 {
// src: FNV NiUnionBV sparse-copy reference; target RTTI NiUnionBV/NiTPrimitiveArray<NiBoundingVolume*>, virtual clone slot and all sparse counter semantics recovered independently.
class NiBoundingVolume{public:virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual NiBoundingVolume* Clone();};
template<class T>struct NiTPrimitiveArray{virtual ~NiTPrimitiveArray();T* data;unsigned short capacity,used,size,grow;NiTPrimitiveArray(){capacity=0;used=0;size=0;grow=1;data=0;}void FUN_141bf31a0(unsigned short);void SetAt(unsigned i,T value){if(i>=used){used=(unsigned short)(i+1);if(value)++size;}else if(value){if(!data[i])++size;}else{if(data[i])--size;}data[i]=value;}};
class NiUnionBV:public NiBoundingVolume{public:NiTPrimitiveArray<NiBoundingVolume*> array;NiUnionBV(const NiUnionBV&);};
NiUnionBV::NiUnionBV(const NiUnionBV& other){array.FUN_141bf31a0(other.array.used);for(unsigned i=0;i<other.array.used;++i)if(other.array.data[i])array.SetAt(i,other.array.data[i]->Clone());}
}   // namespace f4m_141bf2ca0
