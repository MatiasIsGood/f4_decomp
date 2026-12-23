// src/f4staging/f4blk_141c40000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x141c451f0
namespace f4m_141c451f0 {
// src: PC_PDB_2019 NiRTTI
class NiRTTI {
public:
    const char* m_pcName;   // 0x0
    const NiRTTI* m_pkBaseRTTI;   // 0x8
};

// src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;   // src: PC_PDB_2019 0x141ba4a90 (vftable slot 2)
    bool IsKindOf(const NiRTTI* pkRTTI) const   // src: reasoned (walk the RTTI chain to the base)
    {
        const NiRTTI* pkCheck = GetRTTI();   // src: reasoned
        while (pkCheck) {
            if (pkCheck == pkRTTI)
                return true;
            pkCheck = pkCheck->m_pkBaseRTTI;
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)   // src: reasoned (null check, then the chain walk)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
};

// src: PC_PDB_2019 NiPointer<NiSequence>
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)   // src: reasoned
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()   // src: reasoned
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)   // src: reasoned (add the new reference, store, drop the old one)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;   // src: reasoned
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& spObject) { return *this = spObject.m_pObject; }   // src: reasoned
    operator T*() const { return m_pObject; }   // src: reasoned
    T* operator->() const { return m_pObject; }   // src: reasoned
    T* m_pObject;   // 0x0
};

template <class T> class NiTNewInterface;   // src: PC_PDB_2019 (template argument of NiTLargeArray)
template <class T> class NiTMallocInterface;   // src: PC_PDB_2019 (template argument of NiTLargeArray)

// src: PC_PDB_2019 NiTLargeArray<NiPointer<NiObject>,NiTNewInterface<NiPointer<NiObject> > >
template <class T, class TAlloc>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();   // src: reasoned (the PDB class layout has a vftable pointer at 0x0)
    unsigned int GetSize() const { return m_uiSize; }   // src: reasoned
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }   // src: reasoned
    T* m_pBase;   // 0x8
    unsigned int m_uiMaxSize;   // 0x10
    unsigned int m_uiSize;   // 0x14
    unsigned int m_uiESize;   // 0x18
    unsigned int m_uiGrowBy;   // 0x1c
};

// src: PC_PDB_2019 NiTLargeObjectArray<NiPointer<NiObject> >
template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> > {
};

// src: PC_PDB_2019 NiTLargePrimitiveArray<unsigned int>
template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<32> (size 0x28)
template <> class BSTSmallArrayHeapAllocator<32> {
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x28];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
};

// src: PC_PDB_2019 BSTSmallArray<NiObjectGroup *,4>
template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class NiObjectGroup;   // src: PC_PDB_2019 (NiStream::m_kGroups element)
class NiSearchPath;   // src: PC_PDB_2019 (NiStream::m_pkSearchPath)

// src: PC_PDB_2019 BSStreamHeader
struct BSStreamHeader {
    unsigned int uiVersion;   // 0x0
    char pAuthor[64];   // 0x4
    char pProcessScript[64];   // 0x44
    char pExportScript[64];   // 0x84
    char pMaxFilePath[260];   // 0xc4
};

// src: PC_PDB_2019 NiStream (fields up to m_kTopObjects)
class NiStream {
public:
    virtual ~NiStream();   // src: reasoned (the PDB class layout has a vftable pointer at 0x0)
    unsigned int GetObjectCount() const { return m_kTopObjects.GetSize(); }   // src: reasoned
    NiObject* GetObjectAt(unsigned int uiIndex) const { return m_kTopObjects.GetAt(uiIndex); }   // src: reasoned

    BSStreamHeader m_BSStreamHeader;   // 0x8
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;   // 0x1d0
    unsigned int m_uiNifFileVersion;   // 0x200
    unsigned int m_uiNifFileUserDefinedVersion;   // 0x204
    char m_acFileName[260];   // 0x208
    bool m_bSaveLittleEndian;   // 0x30c
    bool m_bSourceIsLittleEndian;   // 0x30d
    NiSearchPath* m_pkSearchPath;   // 0x310
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;   // 0x318
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;   // 0x338
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;   // 0x358
};

// src: PC_PDB_2019 NiSequence
class NiSequence : public NiObject {
public:
    static void CreateFromKFFile(const NiStream& kStream, unsigned int uiIndex, NiPointer<NiSequence>& aspSequence, const char* pcSequenceName);
protected:
    void SetName(const char* pcName);   // src: map (parameter name src: reasoned)
};

// NiSequence::ms_RTTI (the RTTI the cast walks against; no map name)
extern "C" const NiRTTI DAT_145c0bb48;

// src: PC_PDB_2019 0x141c451f0
void NiSequence::CreateFromKFFile(const NiStream& kStream, unsigned int uiIndex, NiPointer<NiSequence>& aspSequence, const char* pcSequenceName)
{
    if (uiIndex >= kStream.GetObjectCount()) {
        aspSequence = 0;
        return;
    }
    NiObject* pkObject = kStream.GetObjectAt(uiIndex);   // src: reasoned
    NiPointer<NiSequence> spSequence;   // src: reasoned; Q14: declared empty then assigned (not initialised), which gives the game's registers
    spSequence = pkObject ? (NiObject::IsKindOf(&DAT_145c0bb48, pkObject) ? static_cast<NiSequence*>(pkObject) : 0) : 0;   // Q14: a null test before the kind test sends a null object straight to the clear path, as the game's code does
    if (spSequence) {
        if (pcSequenceName)
            spSequence->SetName(pcSequenceName);
        aspSequence = spSequence;
    } else {
        aspSequence = 0;
    }
}
}   // namespace f4m_141c451f0
