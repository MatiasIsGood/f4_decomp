// src/f4staging/f4blk_142490000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14249c580
namespace f4m_14249c580 {
// The current allocation context of this thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// The inline-or-heap block of a BSTSmallArray.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiBufferSize;
    uint32_t uiLocal;
    union {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    } Buffer;
};

// BSTArrayBase's constructor and destructor, not declared by the shared header yet.
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (Data()) {
            T* pItems = Data();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* Data() const { return static_cast<T*>(this->pBuffer); }
    T& operator[](uint32_t auiIndex) { return Data()[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void Unk02();
    virtual void Unk03();
    virtual void ReadUInt32(uint32_t& arValue);
    virtual void ReadInt32(int32_t& arValue);
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void ReadBool(bool& arValue);
};

class BSPathingNode {
public:
    ~BSPathingNode();
    void Read(BSPathingStreamRead& arStream);

    uint8_t data[0x48];
};

class BSVirtualPathingNode;

class BSPathingStream {
public:
    template <class T>
    class Trait;
};

template <class T, class Allocator>
class BSPathingStream::Trait<BSTArray<T, Allocator> > {
public:
    static bool Read(BSPathingStreamRead& arStream, BSTArray<T, Allocator>& arArray)
    {
        uint32_t uiCount;
        arStream.ReadUInt32(uiCount);
        arArray.SetSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            arArray[i].Read(arStream);
        }
        return true;
    }
};

template <>
class BSPathingStream::Trait<BSTArray<BSPathingNode, BSTArrayHeapAllocator> > {
public:
    static bool Read(BSPathingStreamRead& arStream, BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arArray);
};

template <>
class BSPathingStream::Trait<BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > > {
public:
    static bool Read(BSPathingStreamRead& arStream, BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >& arArray);
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    void Read(BSPathingStreamRead& arStream);

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// Sets this thread's allocation context for its lifetime.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiSaved; }

private:
    uint32_t uiSaved;
};

// src: PC_PDB_2019 0x14249c580
void BSPathingSolution::Read(BSPathingStreamRead& arStream)
{
    ScopedMemoryContext context(0x4a);
    BSPathingStream::Trait<BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > >::Read(arStream, VirtualPathingNodes);
    arStream.ReadInt32(iFirstLoadedVirtualNodeIndex);
    arStream.ReadInt32(iLastLoadedVirtualNodeIndex);
    BSPathingStream::Trait<BSTArray<BSPathingNode, BSTArrayHeapAllocator> >::Read(arStream, CurrentPathingNodes);
    arStream.ReadFloat(fGoalRadius);
    arStream.ReadBool(bIncompletePath);
    arStream.ReadBool(bRequestGoalUnused);
    // The stream also carries a node array the solution no longer keeps; read past it.
    BSTArray<BSPathingNode, BSScrapArrayAllocator> temp;
    BSPathingStream::Trait<BSTArray<BSPathingNode, BSScrapArrayAllocator> >::Read(arStream, temp);
}
}   // namespace f4m_14249c580

// @f4 0x14249c8e0
namespace f4m_14249c8e0 {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSVirtualPathingNode {
public:
    ~BSVirtualPathingNode();
    char cData[0x38];
};

class BSPathingNode {
public:
    ~BSPathingNode();
    char cData[0x48];
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    uint32_t uiCapacity;
};

template <class T>
inline void DestructItems(T* p, uint32_t n)
{
    for (uint32_t i = 0; i < n; ++i)
        p[i].~T();
}

template <uint32_t BYTES>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return (uiCapacity >> 31) ? (void*)cLocal : pHeap; }
    union {
        void* pHeap;
        char cLocal[BYTES];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* data() { return (T*)this->QBuffer(); }
    __forceinline void clear() {
        if (data()) {
            uint32_t n = size;
            DestructItems(data(), n);
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void clear() {
        if (this->data) {
            DestructItems((T*)this->data, size);
            this->Deallocate();
            size = 0;
        }
    }
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    void Clear();

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249c8e0
void BSPathingSolution::Clear()
{
    MemoryContextScope kScope(0x4a);
    VirtualPathingNodes.clear();
    CurrentPathingNodes.clear();
    iFirstLoadedVirtualNodeIndex = -1;
    iLastLoadedVirtualNodeIndex = -1;
    fGoalRadius = -1.0f;
    bIncompletePath = false;
    bRequestGoalUnused = false;
}
}   // namespace f4m_14249c8e0
