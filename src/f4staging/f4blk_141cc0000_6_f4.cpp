// src/f4staging/f4blk_141cc0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdlib>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x141cc62b0
namespace f4m_141cc62b0 {
// src: PC_PDB_2019 0x141cc62b0
// BSTIOStream::TIStream<BSIOStreamTraits>::~TIStream() (BSMain/BSIOStream.cpp): releases the traits' name string and
// then the stream reference (the stream keeps its reference count in the top 20 bits of its flags).

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::StreamBase)
    class StreamBase
    {
    public:
        virtual ~StreamBase();

        uint32_t DecRef()
        {
            uint32_t uiFlags = uiStreamFlags;
            uint32_t uiOld;
            uint32_t uiNew;
            do {
                uiOld = uiFlags;
                uiNew = uiOld - 0x1000;
                uiFlags = _InterlockedCompareExchange((long*)&uiStreamFlags, uiNew, uiOld);
            } while (uiFlags != uiOld);
            return uiNew & 0xFFFFF000;
        }

        uint32_t uiTotalSize;     // +08
        uint32_t uiStreamFlags;   // +0C
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<T>)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && pObj->DecRef() == 0) {
            delete pObj;
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (BSIOStreamTraits)
struct BSIOStreamTraits
{
    BSTSmartPointer<BSResource::StreamBase> spStream;   // +00
    uint64_t uiPosition;               // +08
    BSFixedString strFileName;         // +10
};

namespace BSTIOStream
{
    // src: PC_PDB_2019 (BSTIOStream::TIStream<Traits>)
    template <class Traits>
    class TIStream : public Traits
    {
    public:
        virtual ~TIStream();
    };

    template <class Traits>
    TIStream<Traits>::~TIStream()
    {
    }

    template TIStream<BSIOStreamTraits>::~TIStream();
}
}   // namespace f4m_141cc62b0

// @f4 0x141cc66d0
namespace f4m_141cc66d0 {
class BSFixedString
{
public:
    explicit BSFixedString(const char* text);

private:
    const void* entry;
};

enum FurnitureAnimationFilterTypes : unsigned int
{
    FirstFurnitureAnimationFilter = 1
};

extern BSFixedString DAT_1458d4170;
extern BSFixedString DAT_146098d50[];
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];

extern "C" void FUN_142b57d10();

namespace BSFurnitureMarkerUtils
{
// src: PC_PDB_2019 0x141cc66d0
const BSFixedString& GetFurnitureAnimationFilterName(FurnitureAnimationFilterTypes filterType)
{
    const unsigned int filterCount = 5;
    unsigned int index = 0;
    unsigned int filter = FirstFurnitureAnimationFilter;
    do
    {
        if (filter == filterType)
            break;
        filter = _rotl(filter, 1);
        ++index;
    } while (index < filterCount);

    if (index < filterCount)
        return DAT_146098d50[index];

    const unsigned int initialized = DAT_1458d4178;
    if (!(initialized & 1))
    {
        DAT_1458d4178 = initialized | 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        std::atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}
}   // namespace f4m_141cc66d0

// @f4 0x141cc6bf0
namespace f4m_141cc6bf0 {
class BSFixedString {
public:
    BSFixedString(const char*);
    const char* data;
};
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern char DAT_1438cc980[];
extern BSFixedString DAT_146098d88, DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void DAT_142b57d10();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiObject { public: virtual ~NiObject(); uint64_t refCount; };
class NiExtraData : public NiObject {
public:
    NiExtraData();
    const char* name;
};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
class BSFurnitureMarkerNode;
void FUN_141b966c0(BSFurnitureMarkerNode*, const BSFixedString&);
struct MarkerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline MarkerArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
class BSFurnitureMarkerNode : public NiExtraData {
public:
    MarkerArray markers;
    __forceinline BSFurnitureMarkerNode() { FUN_141b966c0(this, DAT_146098d88); }
    static NiObject* CreateObject();
};
// src: PC_PDB_2019 0x141cc6bf0
NiObject* BSFurnitureMarkerNode::CreateObject() {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(BSFurnitureMarkerNode), 0, false);
    BSFurnitureMarkerNode* node = storage ? new(storage) BSFurnitureMarkerNode : 0;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new(&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    FUN_141b966c0(node, DAT_1458d4170);
    return node;
}




}   // namespace f4m_141cc6bf0

// @f4 0x141cc6f50
namespace f4m_141cc6f50 {
// src: PC_PDB_2019 0x141cc6f50

void FUN_141b10d00(void* arrayBase);
void FUN_141b10fd0(void* allocator);
void FUN_141b966c0(void* extraData, const void* name);

extern const char DAT_146098d88;

class NiObject
{
public:
    virtual ~NiObject();

private:
    uint32_t m_uiRefCount;  // 0x08
    uint32_t m_uiPad;
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    virtual ~NiExtraData();

private:
    void* m_name;  // 0x10
};

class BSFurnitureMarker;

// The dynamic array a furniture marker node keeps its markers in.
struct BSFurnitureMarkerArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10

    BSFurnitureMarkerArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

class BSFurnitureMarkerNode : public NiExtraData
{
public:
    BSFurnitureMarkerNode();
    virtual ~BSFurnitureMarkerNode();

    BSFurnitureMarkerArray MarkersA;  // 0x18
};

BSFurnitureMarkerNode::BSFurnitureMarkerNode()
    : MarkersA()
{
    FUN_141b966c0(this, &DAT_146098d88);
}
}   // namespace f4m_141cc6f50

// @f4 0x141cc6fa0
namespace f4m_141cc6fa0 {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// src: PC_PDB_2019 (class name; destructor bound)
class NiExtraData {
public:
    virtual ~NiExtraData();
    uint8_t pad08[0x10];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class BSFurnitureMarkerNode : public NiExtraData {
public:
    ~BSFurnitureMarkerNode();
    HeapArray unk18;  // BSTArray  src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141cc6fa0
BSFurnitureMarkerNode::~BSFurnitureMarkerNode()
{
}
}   // namespace f4m_141cc6fa0
