// src/f4staging/f4blk_1421f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <new>

// @f4 0x1421f10e0
namespace f4m_1421f10e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_142124880(void*, void*);

void* FUN_1421f10e0(Object2* apArg1, Object* apArg2)
{
    FUN_142124880(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f10e0

// @f4 0x1421f1110
namespace f4m_1421f1110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_142124880(void*, void*);

void* FUN_1421f1110(Object3* apArg1, Object* apArg2)
{
    FUN_142124880(apArg1, apArg2->m0);
    apArg1->m8 = apArg2->m8->m0;
    return apArg1;
}
}   // namespace f4m_1421f1110

// @f4 0x1421f1140
namespace f4m_1421f1140 {
extern void FUN_142124880(void);
extern void FUN_1421281b0(void);

int64_t FUN_1421f1140(int64_t argument1,int64_t argument2)
{
  int value1;
  int64_t value2;

  FUN_142124880();
  value1 = *(int *)(argument2 + 8);
  *(int *)(argument1 + 8) = value1;
  value2 = *(int64_t *)(argument2 + 0x10);
  *(int64_t *)(argument1 + 0x10) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    FUN_1421281b0();
  }
  return argument1;
}
}   // namespace f4m_1421f1140

// @f4 0x1421f1180
namespace f4m_1421f1180 {
extern void FUN_142124880(uint64_t, uint64_t);
extern void FUN_1421281b0(void);

int64_t FUN_1421f1180(int64_t argument1,uint64_t *argument2)
{
  int value1;
  int *value2;
  int64_t value3;

  FUN_142124880((uint64_t)(argument1), (uint64_t)(*argument2));
  value2 = (int *)argument2[1];
  value1 = *value2;
  *(int *)(argument1 + 8) = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(argument1 + 0x10) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    FUN_1421281b0();
  }
  return argument1;
}
}   // namespace f4m_1421f1180

// @f4 0x1421f1550
namespace f4m_1421f1550 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142319250(ConstructedObject* object);

extern const char DAT_142eca500;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1421f1550(ConstructedObject* object)
{
    FUN_142319250(object);
    object->vtable = &DAT_142eca500;
    return object;
}
}   // namespace f4m_1421f1550

// @f4 0x1421f1760
namespace f4m_1421f1760 {
// src: PC_PDB_2019 0x1421f1760
// Scaleform GFx place-object record: the unpacked placement of one character.

extern const unsigned char DAT_142eca4a0[];

namespace Scaleform {
namespace Render {

class FilterSet;

// Color transform of an unpacked character (32 bytes).
class Cxform
{
public:
    Cxform();
    ~Cxform();

    float Values[8];
};

// 2x4 component matrix.
struct Matrix2x4
{
    float M[2][4];
};

// Intrusive pointer to a reference-counted object.
template <class T>
class Ptr
{
public:
    T* pObject;
};

}

namespace GFx {

struct ResourceId
{
    unsigned int Id;
};

struct CharPosInfoFlags
{
    unsigned short Flags;
};

// src: PDB 1.10.155
class __declspec(align(16)) CharPosInfo
{
public:
    CharPosInfo()
        : ColorTransform()
    {
        Matrix_1.M[0][0] = 1.0f;
        Matrix_1.M[0][1] = 0.0f;
        Matrix_1.M[0][2] = 0.0f;
        Matrix_1.M[0][3] = 0.0f;
        Matrix_1.M[1][0] = 0.0f;
        Matrix_1.M[1][1] = 1.0f;
        Matrix_1.M[1][2] = 0.0f;
        Matrix_1.M[1][3] = 0.0f;
        pFilters.pObject = 0;
        CharacterId.Id = 0x40000;
    }

    Scaleform::Render::Cxform ColorTransform;                        // 00
    Scaleform::Render::Matrix2x4 Matrix_1;                           // 20
    Scaleform::Render::Ptr<Scaleform::Render::FilterSet> pFilters;   // 40
    float Ratio;                                                     // 48
    int Depth;                                                       // 4c
    ResourceId CharacterId;                                          // 50
    const char* ClassName;                                           // 58
    unsigned short ClipDepth;                                        // 60
    CharPosInfoFlags Flags;                                          // 62
    unsigned char BlendMode;                                         // 64
    unsigned char Visible;                                           // 65
};

// src: PDB 1.10.155
class GFxPlaceObjectBase
{
public:
    GFxPlaceObjectBase(void* apVftable)
        : pVftable(apVftable)
    {
    }

    void* pVftable;   // 00
};

class GFxPlaceObjectUnpacked : public GFxPlaceObjectBase
{
public:
    GFxPlaceObjectUnpacked();

    CharPosInfo Pos;   // 10
};

GFxPlaceObjectUnpacked::GFxPlaceObjectUnpacked()
    : GFxPlaceObjectBase((void*)DAT_142eca4a0)
    , Pos()
{
    Pos.ClipDepth = 0;
    Pos.Flags.Flags = 0;
    Pos.Ratio = 0.0f;
    Pos.Depth = 0;
    Pos.ClassName = 0;
    Pos.BlendMode = 0;
    Pos.Visible = 1;
}

}
}
}   // namespace f4m_1421f1760

// @f4 0x1421f17d0
namespace f4m_1421f17d0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
};

void FUN_142122ec0(void*, void*, int, int);

void* FUN_1421f17d0(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    apArg1->m0 = 2;
    apArg1->m8 = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    FUN_142122ec0(&apArg1->m48, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_1421f17d0

// @f4 0x1421f1830
namespace f4m_1421f1830 {
// src: PC_PDB_2019 0x1421f1830 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class Info
{
public:
    Info(Scaleform::String const&, unsigned int, unsigned int, unsigned int, unsigned int);

    Scaleform::String FileUrl;   // 00
    unsigned int BytesLoaded;   // 08
    unsigned int TotalBytes;   // 0C
    unsigned int FrameLoading;   // 10
    unsigned int TotalFrames;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::Info::Info(Scaleform::String const& fileUrl, unsigned int bytesLoaded, unsigned int totalBytes, unsigned int frameLoading, unsigned int totalFrames)
    : FileUrl(fileUrl), BytesLoaded((unsigned int)bytesLoaded), TotalBytes((unsigned int)totalBytes), FrameLoading((unsigned int)frameLoading), TotalFrames((unsigned int)totalFrames)
{
}
}   // namespace f4m_1421f1830

// @f4 0x1421f1d70
namespace f4m_1421f1d70 {
struct Object;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    char pad11[0x27];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eca278[];
void FUN_14203e9b0(void*, unsigned char, int);
void FUN_14203ed20(void*);

void* FUN_1421f1d70(Object* apArg1)
{
    apArg1->m0 = DAT_142d274a0;
    (&apArg1->m0)[0] = DAT_142eca278;
    (&apArg1->m8)[0] = 1;
    FUN_14203e9b0(&apArg1->m10, 1, 0);
    FUN_14203ed20(&apArg1->m38);
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace f4m_1421f1d70

// @f4 0x1421f1f90
namespace f4m_1421f1f90 {
namespace Scaleform
{
struct AllocInfo;

class MemoryHeap
{
public:
    // src: CreateHeap parameter type and heap descriptor initialization.
    struct HeapDesc
    {
        unsigned Flags;
        size_t MinAlign;
        size_t Granularity;
        size_t Reserve;
        size_t Threshold;
        size_t Limit;
        size_t HeapId;
        size_t Arena;

        HeapDesc(unsigned flags, size_t minAlign, size_t granularity, size_t reserve,
                 size_t threshold, size_t limit, size_t heapId, size_t arena)
        {
            Flags = flags;
            MinAlign = minAlign;
            Limit = limit;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            HeapId = heapId;
            Arena = arena;
        }
    };

    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void GetHeapInfo(void*) const;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void AddRef();
    virtual void Release();
    virtual MemoryHeap* GetAllocHeap(const void*);
    virtual size_t GetUsableSize(const void*);
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void Free(void* memory);

    void ReleaseOnFree(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

class String
{
    // src: tagged string descriptor used by the string lifetime operations.
    struct DataDesc
    {
        size_t Size;
        std::atomic<long> RefCount;
        char Data[1];
    };

    uintptr_t HeapTypeBits;
    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

public:
    String(const char*, const char*, const char*);
    void Release()
    {
        DataDesc* data = GetData();
        if (--data->RefCount == 0)
            DAT_146577eb0->Free(data);
    }

    const char* ToCStr() const { return GetData()->Data; }
};

const char* GetShortFilename(const char* path);

class RefCountVImpl
{
public:
    void Release();
};

namespace GFx
{
class ResourceLibBase;

extern const void* const DAT_142eafc20[];
extern const void* const DAT_142eca2b0[];
extern const void* const DAT_142eca340[];

class Resource
{
protected:
    // src: resource dispatch, reference count and library initialized by the constructor.
    const void* const* ResourceVTable;
    struct AtomicValueBase
    {
        volatile long Value;

        AtomicValueBase() {}
    };

    struct AtomicRefCount : AtomicValueBase
    {
        AtomicRefCount() {}
        void SetValue(long count) { Value = count; }
    };

    AtomicRefCount RefCount;
    ResourceLibBase* pLib;

    Resource() : ResourceVTable(DAT_142eafc20)
    {
        RefCount.SetValue(1);
        pLib = 0;
    }
};

class TimelineDef : public Resource
{
protected:
    // src: the constructor uses the default internal resource ID.
    unsigned ResourceID;
    TimelineDef() : ResourceID(0x40000) {}
};

class ResourceReport
{
protected:
    const void* const* ReportVTable;

    ResourceReport(const void* const*& primaryTable, const void* const* primary,
                   const void* const* secondary)
    {
        primaryTable = primary;
        ReportVTable = secondary;
    }
};

class ResourceKey
{
    class KeyInterface;
    KeyInterface* pKeyInterface;
    void* hKeyData;

public:
    ResourceKey(const ResourceKey&);
};

template <class T>
class Ptr
{
    T* pObject;

public:
    Ptr() : pObject(0) {}
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }
    T* GetPtr() const { return pObject; }
};

// src: PC_PDB_2019 0x1421f1f90
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MovieDataType_Default
    };

    MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                 MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena);

private:
    // src: nested constructor symbol and allocation size.
    class LoadTaskData : public RefCountVImpl
    {
    public:
        LoadTaskData(MovieDataDef* movie, const char* url, MemoryHeap* heap) throw();
    };

    ResourceKey mResourceKey;
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f1f90
MovieDataDef::MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                           MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena)
    : ResourceReport(ResourceVTable, DAT_142eca2b0, DAT_142eca340),
      mResourceKey(creationKey), MovieType(mtype)
{
    MemoryHeap* heap = pargHeap;
    if (!heap)
    {
        String heapName("MovieData \"", GetShortFilename(purl), "\"");
        MemoryHeap::HeapDesc desc(4 | (debugHeap ? 0x1000 : 0), 16, 8192, 0,
                                  size_t(-1), 0, 4, memoryArena);
        heap = DAT_146577eb0->CreateHeap(heapName.ToCStr(), desc);
        heapName.Release();
    }

    void* memory = heap->Alloc(528);
    pData.Pick(memory ? new (memory) LoadTaskData(this, purl, heap) : 0);
    if (!pargHeap)
        heap->ReleaseOnFree(pData.GetPtr());
}
}
}
}   // namespace f4m_1421f1f90
