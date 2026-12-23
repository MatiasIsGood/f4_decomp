// src/f4staging/f4blk_141bb0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141bb8f90
namespace f4m_141bb8f90 {
class NiObject;
class BSFixedString;
template<class T> class NiPointer { T* ptr; };
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union { void* heap; uint8_t local[Bytes]; };
    BSTSmallArrayHeapAllocator() : capacity(0x80000000u) {}
};
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
struct ObjectGroups : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    ObjectGroups() {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > allocator(this);
        FUN_141b10d50(this, allocator, 0, 8);
    }
};

template<class T> class LargeArray {
public:
    T* items;
    uint32_t capacity, end, size, growBy;
    LargeArray(uint32_t grow) {
        capacity = 0;
        end = 0;
        growBy = grow;
        size = 0;
        items = 0;
    }
    virtual ~LargeArray();
};
template<class T> class NiTLargeObjectArray : public LargeArray<T> {
public:
    explicit NiTLargeObjectArray(uint32_t grow) : LargeArray<T>(grow) {}
    virtual ~NiTLargeObjectArray();
};
template<class T> class NiTLargePrimitiveArray : public LargeArray<T> {
public:
    explicit NiTLargePrimitiveArray(uint32_t grow) : LargeArray<T>(grow) {}
    virtual ~NiTLargePrimitiveArray();
};

void* FUN_141b3d6c0(size_t bytes);
template<class T> class NiTPointerAllocator {};
template<class Allocator, class Key, class Value> class NiTMapBase {
public:
    uint32_t bucketCount;
    void** buckets;
    uint32_t size;
    virtual ~NiTMapBase();
    explicit NiTMapBase(uint32_t count) : bucketCount(count), size(0) {
        buckets = static_cast<void**>(FUN_141b3d6c0(count * sizeof(void*)));
        memset(buckets, 0, bucketCount * sizeof(void*));
    }
};
template<class Key, class Value> class NiTPointerMap :
    public NiTMapBase<NiTPointerAllocator<size_t>, Key, Value> {
public:
    NiTPointerMap() : NiTMapBase<NiTPointerAllocator<size_t>, Key, Value>(37) {}
    virtual ~NiTPointerMap();
};

struct BSStreamHeader {
    uint32_t version;
    char author[64], processScript[64], exportScript[64], maxFilePath[260];
    BSStreamHeader() : version(130) {
        author[0] = 0;
        processScript[0] = 0;
        exportScript[0] = 0;
    }
};
class NiBinaryStream;
extern uint32_t DAT_1438490b0, DAT_1438490b4;
extern bool DAT_145c0a218;

class NiStream {
public:
    virtual ~NiStream();
    NiStream();
    BSStreamHeader header;
    ObjectGroups groups;
    uint32_t maxVersion, maxUserVersion;
    char inputFilePath[260];
    bool littleEndian, swapAllowed;
    void* loadData;
    NiTLargeObjectArray<NiPointer<NiObject> > objects;
    NiTLargePrimitiveArray<uint32_t> objectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;
    NiTLargeObjectArray<BSFixedString> fixedStrings;
    NiBinaryStream *input, *output;
    uint32_t linkIndex, linkBlockIndex;
    NiTPointerMap<const NiObject*, uint32_t> registerMap;
    uint16_t avObjectFlags, timeControllerFlags, propertyFlags, streamFlags;
    uint32_t loadIndex, linkObjectIndex, postLinkIndex;
    char lastLoadedRTTI[260];
    uint32_t lastError;
    char lastErrorMessage[260], filePath[260];
};

// src: NiStream RTTI and member order, earlier SaveHeader reconstruction,
// CommonLibSSE-NG NiStream public member names.
NiStream::NiStream() : objects(1024), objectSizes(1), topObjects(1), fixedStrings(128),
    streamFlags(1), lastError(0)
{
    lastErrorMessage[0] = 0;
    input = 0;
    output = 0;
    maxVersion = DAT_1438490b0;
    maxUserVersion = DAT_1438490b4;
    littleEndian = true;
    swapAllowed = true;
    inputFilePath[0] = 0;
    linkIndex = linkBlockIndex = 0;
    DAT_145c0a218 = true;
    lastError = 0;
    lastErrorMessage[0] = 0;
    loadData = 0;
    avObjectFlags = 0;
    timeControllerFlags = 0;
    propertyFlags = 0;
    loadIndex = 0;
    linkObjectIndex = 0;
    postLinkIndex = 0;
    memset(lastLoadedRTTI, 0, sizeof(lastLoadedRTTI));
    memset(filePath, 0, sizeof(filePath));
}

}   // namespace f4m_141bb8f90
