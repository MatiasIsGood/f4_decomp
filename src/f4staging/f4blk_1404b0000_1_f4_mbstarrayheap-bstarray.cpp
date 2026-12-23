// src/f4staging/f4blk_1404b0000_1_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x1404b1d50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1404b1d50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The thread's memory context (the shared Setting.h declares it too).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations made in its scope under one memory context.  src: reasoned name (TLS +0x9c0 save, set, restore)
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (NiRTTI: the class name and the base class's RTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 0x00
    const NiRTTI* m_pkBaseRTTI;    // 0x08
};

// src: PC_PDB_2019 (NiObject; slot 2 is GetRTTI)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pkRTTI = GetRTTI();
        while (pkRTTI)
        {
            if (pkRTTI == apRTTI)
                return true;
            pkRTTI = pkRTTI->GetBaseRTTI();
        }
        return false;
    }
};

class NiProperty : public NiObject
{
};

extern NiRTTI DAT_145c0a088;   // NiProperty::ms_RTTI (no map binding)

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // The engine's copy constructor (two stores; see 0x14075fae0 / 0x1407e30b0).
    // Q14: the initializer's store is repeated after the count.
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (gamebryo NiTLargeArray: vftable, m_pBase, sizes)
template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                // 0x08
    unsigned int m_uiMaxSize;  // 0x10
    unsigned int m_uiSize;     // 0x14
    unsigned int m_uiESize;    // 0x18
    unsigned int m_uiGrowBy;   // 0x1c
};

// src: PC_PDB_2019 (NiStream, 1784 bytes; only the members used here)
class NiStream
{
public:
    NiStream();                                                      // 0x141bb8f90
    virtual ~NiStream();                                             // 0x141bb91c0
    virtual bool Load(char* apcBuffer, unsigned __int64 auiBufferSize);   // 0x141bb9730

    NiObject* GetObjectAt(unsigned int uiIndex) const { return m_kTopObjects.GetAt(uiIndex); }   // src: reasoned (gamebryo)

    unsigned char unk008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;   // 0x358
    unsigned char unk378[0x6f8 - 0x378];
};

// src: PC_PDB_2019 (bscore/bstarray.h; Clear(bool) and the private DestructItems(unsigned int, unsigned int) are map
// members; the buffer is read through the heap allocator's QBuffer()/QAllocSize(), inline as in the game's code)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory = true)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(QBuffer())[uiIndex]) T(aItem);
        return uiIndex;
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

// src: PC_PDB_2019 (BGSMaterialObject, 184 bytes: FileDataA at +0xa0). The array at +0x88 is the
// BSTArray<NiPointer<NiProperty>> the map's Add<NiShadeProperty*> / Add<NiAlphaProperty*> (0x1404b2190 / 0x1404b2120)
// belong to; its name is reasoned.
class BGSMaterialObject
{
public:
    // src: map name (BGSMaterialObject::FILE_DATA, 16 bytes; it has a destructor, 0x1404b2990); field names reasoned
    struct FILE_DATA
    {
        char* pFileData;         // 0x00
        unsigned int uiSize;     // 0x08
    };

    void LoadPropertiesFromFileData();

    unsigned char unk000[0x88];
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;   // 0x88
    BSTArray<FILE_DATA, BSTArrayHeapAllocator> FileDataA;               // 0xa0
};

// src: PC_PDB_2019 0x1404b1d50
void BGSMaterialObject::LoadPropertiesFromFileData()
{
    MemoryContextScope kContext(0x5c);
    PropertyA.Clear();
    const unsigned int uiCount = FileDataA.size;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        if (FileDataA[i].pFileData)
        {
            NiStream tempstream;
            if (tempstream.Load(FileDataA[i].pFileData, FileDataA[i].uiSize))
            {
                NiObject* pObject = tempstream.GetObjectAt(0);
                if (pObject && pObject->IsKindOf(&DAT_145c0a088))
                    PropertyA.Add(NiPointer<NiProperty>(static_cast<NiProperty*>(pObject)));
            }
        }
    }
}
}   // namespace f4m_1404b1d50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
