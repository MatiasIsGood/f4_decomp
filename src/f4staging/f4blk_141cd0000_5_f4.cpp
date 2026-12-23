// src/f4staging/f4blk_141cd0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"

// @f4 0x141cd5090
namespace f4m_141cd5090 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class BSGeometrySegmentData : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* p = m_pObject;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

namespace BSGraphics
{
    class IndexBuffer;
    class Renderer
    {
    public:
        void DecRef(IndexBuffer* apBuffer);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;

class BSTriShape
{
public:
    virtual ~BSTriShape();
    char pad08[0x170 - 8];
};

// src: RTTI (class name)
class BSSubIndexTriShape : public BSTriShape
{
public:
    virtual ~BSSubIndexTriShape();

    NiPointer<BSGeometrySegmentData> spSegmentData;     // 0x170
    BSGraphics::IndexBuffer* pCustomIndexBuffer;        // 0x178
    unsigned int uiNumCustomIndices;                    // 0x180
};

// src: PC_PDB_2019 0x141cd5090
BSSubIndexTriShape::~BSSubIndexTriShape()
{
    if (pCustomIndexBuffer)
    {
        DAT_1461e0900.DecRef(pCustomIndexBuffer);
        pCustomIndexBuffer = 0;
        uiNumCustomIndices = 0;
    }
}
}   // namespace f4m_141cd5090

// @f4 0x141cd53a0
namespace f4m_141cd53a0 {
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(char* apBuffer, uint32_t* apInitFence);

extern "C" BSFixedString DAT_14609be70;

class BSSegmentData : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* m_pObject;
};

class NiExtraData : public NiRefObject
{
public:
    NiExtraData(const BSFixedString& arName);

    BSFixedString m_kName;
};

class BSSegmentDataStorage : public NiExtraData
{
public:
    static void* operator new(size_t aSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(aSize, 0, false);
    }

    BSSegmentDataStorage(BSSegmentData* apSegmentData)
        : NiExtraData(DAT_14609be70)
        , m_spSegmentData(apSegmentData)
    {
    }

    virtual ~BSSegmentDataStorage();

    NiPointer<BSSegmentData> m_spSegmentData;
};

class BSSubIndexTriShape
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0; uint64_t m_kFieldC8; uint64_t m_kFieldD0; uint64_t m_kFieldD8;
    uint64_t m_kFieldE0; uint64_t m_kFieldE8; uint64_t m_kFieldF0; uint64_t m_kFieldF8;
    uint64_t m_kField100; uint64_t m_kField108; uint64_t m_kField110; uint64_t m_kField118;
    uint64_t m_kField120; uint64_t m_kField128; uint64_t m_kField130; uint64_t m_kField138;
    uint64_t m_kField140; uint64_t m_kField148; uint64_t m_kField150; uint64_t m_kField158;
    uint64_t m_kField160; uint64_t m_kField168;
    BSSegmentData* m_pSegmentData;
};

struct SegmentStorageCreator
{
    BSSubIndexTriShape* m_pShape;

    BSSegmentDataStorage* FUN_141cd53a0() const;
};

// src: PC_PDB_2019 0x141cd53a0
BSSegmentDataStorage* SegmentStorageCreator::FUN_141cd53a0() const
{
    return new BSSegmentDataStorage(m_pShape->m_pSegmentData);
}
}   // namespace f4m_141cd53a0

// @f4 0x141cd5450
namespace f4m_141cd5450 {
class BSReadWriteLock
{
public:
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock);

class BSAutoWriteLock_141cd5450
{
public:
    explicit BSAutoWriteLock_141cd5450(BSReadWriteLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock_141cd5450()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct SortedEntryList_141cd5450
{
    void** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
    uint32_t unk14;
    BSReadWriteLock lock;
};

int FUN_141b969f0(SortedEntryList_141cd5450* list, void* key);
void FUN_1401cd450(SortedEntryList_141cd5450* list, void* entry);
void FUN_141b96e80(SortedEntryList_141cd5450* list);
void* FUN_141cd53a0(void* data);

void* FUN_141cd5450(SortedEntryList_141cd5450* list, void* key, void* data)
{
    BSAutoWriteLock_141cd5450 guard(&list->lock);
    void* entry;
    int index = FUN_141b969f0(list, key);
    if (index >= 0)
    {
        entry = list->entries[(uint32_t)index];
    }
    else
    {
        entry = FUN_141cd53a0(data);
        if (entry)
        {
            FUN_1401cd450(list, entry);
            FUN_141b96e80(list);
        }
    }
    return entry;
}
}   // namespace f4m_141cd5450

// @f4 0x141cd5a70
namespace f4m_141cd5a70 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A scene graph node with children.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiNode {
public:
    NiNode(uint32_t childCount);
    virtual ~NiNode();

    uint8_t unknown08[0x138];
};

// Keeps the particle systems drawn together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSParticleSystemManager : public NiNode {
public:
    BSParticleSystemManager();

    ~BSParticleSystemManager();
    BSTArray systems;
};

// src: modding community (Buffout 4 PDB)
BSParticleSystemManager::BSParticleSystemManager() : NiNode(0)
{
}
}   // namespace f4m_141cd5a70
