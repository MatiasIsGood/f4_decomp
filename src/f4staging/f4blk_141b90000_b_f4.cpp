// src/f4staging/f4blk_141b90000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141b9b3c0
namespace f4m_141b9b3c0 {
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool IsValid() const;
  virtual void Seek(int);
  virtual size_t GetPosition() const;
  struct BufferInfo;
  virtual void GetBufferInfo(BufferInfo &);
  virtual size_t DoRead(void *, size_t);
  size_t m_uiAbsoluteCurrentPos;
  void Read(void *dest, size_t bytes) { m_uiAbsoluteCurrentPos += DoRead(dest, bytes); }
};
class NiStream {
public:
  virtual ~NiStream();
  unsigned uiUserVersion;
  char streamState[0x398 - 12];
  NiBinaryStream *m_pkIstr;
  template <class T> void Read(T *dest, unsigned n) { m_pkIstr->Read(dest, n * sizeof(T)); }
  template <class T> void Read(T &dest) { m_pkIstr->Read(&dest, sizeof(T)); }
};
class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
  struct PerSegmentSharedData {
    unsigned uiUserIndex, uiBoneID;
    float fValidCutOffsets[8];
  };
  BSFixedString SSFFileName;
  unsigned uiNumSegments, uiTotalNumSegments;
  unsigned *pSegmentStarts;
  PerSegmentSharedData *pPerSegmentSharedData;
  void LoadBinary(NiStream &);
};

// src: PC_PDB_2019 0x141b9b3c0
void BSGeometrySegmentSharedData::LoadBinary(NiStream &kStream) {
  PerSegmentSharedData *const &segments = pPerSegmentSharedData;
  kStream.Read(uiNumSegments);
  kStream.Read(uiTotalNumSegments);
  if (kStream.uiUserVersion >= 127) {
    kStream.Read(pSegmentStarts, uiNumSegments);
    for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
      unsigned uiuserIndex, uiBoneID;
      kStream.Read(uiuserIndex);
      kStream.Read(uiBoneID);
      segments[i].uiUserIndex = uiuserIndex;
      segments[i].uiBoneID = uiBoneID;
      unsigned numValidCutOffsets;
      kStream.Read(numValidCutOffsets);
      for (unsigned j = 0; j < numValidCutOffsets; ++j) {
        float fcutoffset;
        kStream.Read(fcutoffset);
        segments[i].fValidCutOffsets[j] = fcutoffset;
      }
    }
  } else if (kStream.uiUserVersion >= 116) {
    kStream.Read(pSegmentStarts, uiNumSegments);
    for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
      unsigned uiuserIndex, uiBoneID;
      kStream.Read(uiuserIndex);
      kStream.Read(uiBoneID);
      pPerSegmentSharedData[i].uiUserIndex = uiuserIndex;
      pPerSegmentSharedData[i].uiBoneID = uiBoneID;
      for (unsigned j = 0; j < 8; ++j)
        pPerSegmentSharedData[i].fValidCutOffsets[j] = FLT_MAX;
    }
  } else {
    for (unsigned i = 0; i < uiNumSegments; ++i) {
      float fposX, fposY, fposZ, fdirX, fdirY, fdirZ;
      kStream.Read(pSegmentStarts[i]);
      kStream.Read(fposX);
      kStream.Read(fposY);
      kStream.Read(fposZ);
      kStream.Read(fdirX);
      kStream.Read(fdirY);
      kStream.Read(fdirZ);
    }
    if (kStream.uiUserVersion >= 114) {
      for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
        unsigned uiuserIndex;
        float frangeStart, frangeEnd;
        kStream.Read(uiuserIndex);
        kStream.Read(frangeStart);
        kStream.Read(frangeEnd);
        pPerSegmentSharedData[i].uiUserIndex = uiuserIndex;
        pPerSegmentSharedData[i].uiBoneID = ~0u;
      }
    } else {
      for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
        float frangeStart, frangeEnd;
        kStream.Read(frangeStart);
        kStream.Read(frangeEnd);
      }
      for (unsigned i = 0; i < uiNumSegments; ++i) {
        const unsigned first = pSegmentStarts[i];
        unsigned start = first + 1;
        unsigned end = i < uiNumSegments - 1 ? pSegmentStarts[i + 1] : uiTotalNumSegments;
        pPerSegmentSharedData[first].uiUserIndex = i;
        pPerSegmentSharedData[first].uiBoneID = ~0u;
        for (unsigned j = start; j < end; ++j) {
          pPerSegmentSharedData[j].uiUserIndex = j - start;
          pPerSegmentSharedData[j].uiBoneID = ~0u;
        }
      }
    }
  }
  if (kStream.uiUserVersion >= 130) {
    unsigned short nameLength = 0;
    kStream.Read(nameLength);
    if (nameLength) {
      MemoryManager::AutoScrapBuffer buf(nameLength + 1, 8);
      char *name = static_cast<char *>(buf.pPtr);
      kStream.Read(name, nameLength);
      name[nameLength] = 0;
      SSFFileName << name;
    }
  }
}
}   // namespace f4m_141b9b3c0

// @f4 0x141b9bce0
namespace f4m_141b9bce0 {
// src: PC_PDB_2019 0x141b9bce0
class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    template<class T> void Read(T& value)
    {
        absoluteCurrentPos += DoRead(&value, sizeof(value));
    }

    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    unsigned char remaining[0x358];
};


extern "C" unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t, unsigned int, bool);
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct HeapObject
{
    static void* operator new(size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void* operator new[](size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    static void operator delete[](void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
};
class BSGeometrySegmentSharedData : public HeapObject
{
public:
    BSGeometrySegmentSharedData(unsigned int, unsigned int);
    ~BSGeometrySegmentSharedData();
    void LoadBinary(NiStream&);
    long refCount;
    unsigned char data[20];
    unsigned int* segmentMap;
    unsigned char remaining[72];
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer
{
public:
    void operator=(T* next)
    {
        T* old = ptr;
        if (next != old)
        {
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
private:
    T* ptr;
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void LoadBinary(NiStream&);
    void FUN_141b94a40(NiStream&);
    unsigned int refCount;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment : public HeapObject
    {
        unsigned int startIndex, numPrimitives, mappingIndex, childCount;
        unsigned char status;
        Segment() : startIndex(0), numPrimitives(0), mappingIndex(~0u), childCount(0), status(0) {}
    };
    struct DrawData : public HeapObject { unsigned int startIndex, numPrimitives; };
    void LoadBinary(NiStream& kStream);
    BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives, uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;
};

static_assert(sizeof(BSGeometrySegmentData) == 64, "segment data layout");
static_assert(sizeof(BSGeometrySegmentSharedData) == 104, "shared data layout");
static_assert(sizeof(BSGeometrySegmentData::Segment) == 20, "segment layout");
static_assert(sizeof(BSGeometrySegmentData::DrawData) == 8, "draw range layout");

void BSGeometrySegmentData::LoadBinary(NiStream& kStream)
{
    delete[] pSegments;
    delete[] pSegmentDrawData;
    pSegments = 0;
    pSegmentDrawData = 0;
    NiObject::FUN_141b94a40(kStream);
    if (kStream.m_BSStreamHeader.version >= 111)
    {
        kStream.m_pkIstr->Read(uiTotalNumPrimitives);
        kStream.m_pkIstr->Read(uiNumSegments);
        kStream.m_pkIstr->Read(uiTotalNumSegments);
        pSegments = new Segment[uiTotalNumSegments];
        for (unsigned int i = 0; i < uiTotalNumSegments; ++i)
        {
            Segment& segment = pSegments[i];
            kStream.m_pkIstr->Read(segment.startIndex);
            kStream.m_pkIstr->Read(segment.numPrimitives);
            kStream.m_pkIstr->Read(segment.mappingIndex);
            kStream.m_pkIstr->Read(segment.childCount);
            segment.status = 1;
        }
        if (uiNumSegments != uiTotalNumSegments)
        {
            spSharedData = new BSGeometrySegmentSharedData(uiNumSegments, uiTotalNumSegments);
            spSharedData->LoadBinary(kStream);
        }
    }
    else
    {
        kStream.m_pkIstr->Read(uiTotalNumPrimitives);
        kStream.m_pkIstr->Read(uiNumSegments);
        uiTotalNumSegments = uiNumSegments;
        pSegments = new Segment[uiNumSegments];
        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            bool bjunk;
            kStream.m_pkIstr->Read(bjunk);
            kStream.m_pkIstr->Read(pSegments[i].startIndex);
            kStream.m_pkIstr->Read(pSegments[i].numPrimitives);
            pSegments[i].status = 1;
            pSegments[i].childCount = 0;
            pSegments[i].mappingIndex = ~0u;
            if (!pSegments[i].numPrimitives)
                pSegments[i].startIndex = 0;
        }
    }
    if (uiTotalNumSegments)
    {
        pSegmentDrawData = new DrawData[uiTotalNumSegments];
        memset(pSegmentDrawData, 0, sizeof(DrawData) * uiTotalNumSegments);
        uiNumDraws = 0;
    }
    if (kStream.m_BSStreamHeader.version <= 126)
    {
        uiTotalNumPrimitives = 0;
        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            unsigned int index = spSharedData ? spSharedData->segmentMap[i] : i;
            uiTotalNumPrimitives += pSegments[index].numPrimitives;
        }
    }
    bSegmentsChanged = true;
}
}   // namespace f4m_141b9bce0
