// src/f4staging/f4blk_141bd0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bd91b0
namespace f4m_141bd91b0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiAdditionalGeometryData : public NiObject {
public:
    NiAdditionalGeometryData() { field020 = 0; field028 = 0; field030 = 0; field032 = 0; field010 = 0; field018 = 0; }
    static NiObject* CreateObject();

    void* field010;  // src: reasoned (+0x10)
    void* field018;  // src: reasoned (+0x18)
    uint32_t field020;  // src: reasoned (+0x20)
    uint32_t unk024;  // src: reasoned (not set by the constructor)
    void* field028;  // src: reasoned (+0x28)
    uint16_t field030;  // src: reasoned (+0x30)
    uint8_t field032;  // src: reasoned (+0x32)
    uint8_t unk033;  // src: reasoned (not set by the constructor)
    uint32_t unk034;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd91b0
NiObject* NiAdditionalGeometryData::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiAdditionalGeometryData), 0, false);
    if (memory) {
        return new (memory) NiAdditionalGeometryData;
    }
    return 0;
}
}   // namespace f4m_141bd91b0

// @f4 0x141bd94d0
namespace f4m_141bd94d0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
void FUN_141b0f450(char* buffer, unsigned int* initFence);

inline MemoryManager& GeometryMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();

private:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiAdditionalGeometryData : public NiObject
{
public:
    void SetDataStreamCount(unsigned int uiCount);

private:
    class NiAGDDataStream
    {
    public:
        NiAGDDataStream()
        {
            // Q14: Clear the descriptor before setting its default access value.
            m_ucStreamType = 0;
            memset(&m_ucAccess, 0, sizeof(m_ucAccess));
            m_ucComponentCount = 0;
            m_ucDataBlock = 0;
            m_uiStride = m_uiOffset = 0;
            m_ucAccess = 2;
        }

        static void* operator new[](size_t size)
        {
            return GeometryMemoryManager().Allocate(size, 0, false);
        }

        static void operator delete[](void* memory)
        {
            GeometryMemoryManager().Deallocate(memory, false);
        }

    private:
        unsigned char m_ucAccess;
        unsigned char m_ucStreamType;
        unsigned char m_ucComponentCount;
        unsigned char m_ucDataBlock;
        unsigned int m_uiStride;
        unsigned int m_uiOffset;
    };

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
};

// src: PC_PDB_2019 0x141bd94d0
void NiAdditionalGeometryData::SetDataStreamCount(unsigned int uiCount)
{
    NiAGDDataStream* oldEntries = m_pkDataStreamEntries;
    m_pkDataStreamEntries = new NiAGDDataStream[uiCount];
    if (oldEntries)
    {
        memcpy(m_pkDataStreamEntries, oldEntries, m_uiDataStreamCount * sizeof(NiAGDDataStream));
        delete[] oldEntries;
    }
    m_uiDataStreamCount = static_cast<unsigned char>(uiCount);
}
}   // namespace f4m_141bd94d0
