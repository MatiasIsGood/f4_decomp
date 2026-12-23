// src/f4staging/f4blk_141fc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141fcd310
namespace f4m_141fcd310 {
// Track headers follow the aligned master header in the same allocation.
class hkbGeneratorOutput
{
public:
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader
    {
        enum { kDisabled = 0x10 };

        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSize;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
    };

    struct Tracks
    {
        __declspec(align(16)) MasterHeader m_masterHeader;

        TrackHeader* headers() { return reinterpret_cast<TrackHeader*>(this + 1); }
    };

    struct Track
    {
        TrackHeader* m_header;
        void* m_data;
    };

    Track getTrack(int trackId)
    {
        TrackHeader* header = &m_tracks->headers()[trackId];
        Track track = {header, reinterpret_cast<char*>(m_tracks) + header->m_dataOffset};
        return track;
    }

    Tracks* m_tracks;
    bool m_ownsTracks;
};

static_assert(sizeof(hkbGeneratorOutput) == 0x10, "Generator output size");
static_assert(sizeof(hkbGeneratorOutput::TrackHeader) == 0x10, "Generator track header size");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 0x10, "First track header offset");

class hkbRagdollModifierUtils
{
    static void setRealTrackData(hkbGeneratorOutput& output, int trackId, float value);
};

// src: PC_PDB_2019 0x141fcd310
void hkbRagdollModifierUtils::setRealTrackData(hkbGeneratorOutput& output, int trackId, float value)
{
    hkbGeneratorOutput::Tracks& tracks = *output.m_tracks;
    if (tracks.m_masterHeader.m_numTracks <= trackId ||
        (tracks.headers()[trackId].m_flags & hkbGeneratorOutput::TrackHeader::kDisabled))
        return;

    hkbGeneratorOutput::Track track = output.getTrack(trackId);
    if (track.m_header->m_capacity > 0)
    {
        *static_cast<float*>(track.m_data) = value;
        track.m_header->m_onFraction = 1.0f;
    }
}
}   // namespace f4m_141fcd310

// @f4 0x141fcd350
namespace f4m_141fcd350 {
int FUN_141fcd350(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141fcd350

// @f4 0x141fcd360
namespace f4m_141fcd360 {
struct Obj_141fcd360
{
    void* FUN_141fcd360();
};

void* Obj_141fcd360::FUN_141fcd360()
{
    return this;
}
}   // namespace f4m_141fcd360

// @f4 0x141fcd370
namespace f4m_141fcd370 {
struct Obj_141fcd370
{
    void* FUN_141fcd370();
};

void* Obj_141fcd370::FUN_141fcd370()
{
    return this;
}
}   // namespace f4m_141fcd370

// @f4 0x141fcd380
namespace f4m_141fcd380 {
void FUN_1416dc550(void*);

void* FUN_141fcd380(void* apArg1)
{
    FUN_1416dc550(apArg1);
    return apArg1;
}
}   // namespace f4m_141fcd380

// @f4 0x141fcd3b0
namespace f4m_141fcd3b0 {
void FUN_1416dc550(void*);

void* FUN_141fcd3b0(void* apArg1)
{
    FUN_1416dc550(apArg1);
    return apArg1;
}
}   // namespace f4m_141fcd3b0

// @f4 0x141fcd3d0
namespace f4m_141fcd3d0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141fcd3d0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141fcd3d0

// @f4 0x141fcd460
namespace f4m_141fcd460 {
// src: PC_PDB_2019 0x141fcd460
// hkbRealToIntMap::hasKey(float key)
// The bit pattern of the float key is used as the map's integer key.

class Dummy;

struct RealIntMapStorage
{
    void* m_table;
    int m_numElements;
    int m_fieldC;
};

extern "C" {
Dummy* FUN_1416dc770(const RealIntMapStorage* map, unsigned __int64 key);
}

union FloatBits
{
    float f;
    int i;
};

class hkbRealToIntMap
{
public:
    bool hasKey(float key);
    RealIntMapStorage m_map;
};

bool hkbRealToIntMap::hasKey(float key)
{
    FloatBits u;
    u.f = key;
    return (int)(__int64)FUN_1416dc770(&m_map, u.i) <= m_map.m_fieldC;
}
}   // namespace f4m_141fcd460

// @f4 0x141fcd4b0
namespace f4m_141fcd4b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
    return threadMemory->m_allocator->allocate(numBytes);
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

struct hkbLayerGenerator_LayerInternalState;

struct hkLayerInternalStates
{
    hkbLayerGenerator_LayerInternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkLayerInternalStates()
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

class hkbLayerGeneratorInternalState : public hkReferencedObject
{
public:
    hkbLayerGeneratorInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
    hkLayerInternalStates m_layerInternalStates;
    unsigned char m_padding28_30[0x30 - 0x28];
};

class hkbLayerGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcd4b0
hkReferencedObject* hkbLayerGenerator::createInternalState()
{
    hkbLayerGeneratorInternalState* state = new hkbLayerGeneratorInternalState();
    return state;
}
}   // namespace f4m_141fcd4b0

// @f4 0x141fcd510
namespace f4m_141fcd510 {
class Allocator;

class Allocator_141fcd510 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* size);
    virtual void unk20(void* block, uint32_t size);
};

struct Item_141fcd510 {
    uint32_t a; 
    uint32_t b; 
    uint32_t c; 
    uint32_t d; 
};

struct Source_141fcd510 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint32_t unk98; 
    uint32_t unk9c; 
    void* data;     
    int32_t count;  
    uint32_t unkac; 
    uint8_t flag;   
};

struct Dest_141fcd510 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
    void* data;       
    int32_t count;    
    int32_t capacity; 
    uint8_t flag;     
};

extern Allocator DAT_14382a4d0;

static inline Allocator_141fcd510* GlobalAllocator_141fcd510()
{
    return reinterpret_cast<Allocator_141fcd510*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

void FUN_141fcd510(Source_141fcd510* source, Dest_141fcd510* dest)
{
    dest->unk10 = source->unk9c;

    int32_t capacity = dest->capacity;
    int32_t masked = capacity & 0x3fffffff;
    if (masked < source->count) {
        if (capacity >= 0)
            GlobalAllocator_141fcd510()->unk20(dest->data, (uint32_t)masked * 16);

        int32_t bytes = source->count * 16;
        dest->data = GlobalAllocator_141fcd510()->unk18(&bytes);
        dest->capacity = bytes / 16;
    }

    int32_t count = source->count;
    dest->count = count;
    Item_141fcd510* dst = (Item_141fcd510*)dest->data;
    Item_141fcd510* src = (Item_141fcd510*)source->data;
    for (int32_t i = 0; i < count; ++i)
        dst[i] = src[i];
    dest->flag = source->flag;
}
}   // namespace f4m_141fcd510

// @f4 0x141fcd700
namespace f4m_141fcd700 {
class hkbLayerGenerator {
public:
    struct LayerInternalState {
        float m_weight;
        float m_timeElapsed;
        float m_onFraction;
        signed char m_fadingState;
        uint8_t m_useMotion;
        uint8_t m_syncNextFrame;
        uint8_t m_isActive;
    };
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;

    template <typename TYPE>
    TYPE* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x141fcd700
template <typename TYPE>
TYPE* hkMemoryAllocator::_bufAlloc(int& reqNumInOut) {
    int n = reqNumInOut * static_cast<int>(sizeof(TYPE));
    void* p = bufAlloc(n);
    reqNumInOut = n / static_cast<int>(sizeof(TYPE));
    return static_cast<TYPE*>(p);
}

template hkbLayerGenerator::LayerInternalState* hkMemoryAllocator::_bufAlloc<hkbLayerGenerator::LayerInternalState>(int& reqNumInOut);
}   // namespace f4m_141fcd700

// @f4 0x141fcd780
namespace f4m_141fcd780 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fcd780(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcd780

// @f4 0x141fcd7b0
namespace f4m_141fcd7b0 {
class Allocator;

class Allocator_141fcd7b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* block, uint32_t size);
};

struct Item_141fcd7b0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ItemList_141fcd7b0 {
    Item_141fcd7b0* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern Allocator DAT_14382a4d0;

static inline Allocator_141fcd7b0* GlobalAllocator_141fcd7b0()
{
    return reinterpret_cast<Allocator_141fcd7b0*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

ItemList_141fcd7b0* FUN_141fcd7b0(ItemList_141fcd7b0* dest, ItemList_141fcd7b0* source)
{
    uint32_t capacity = dest->capacity;
    uint32_t used = capacity & 0x3fffffff;

    if ((int)used < (int)source->size) {
        if ((int)capacity >= 0)
            GlobalAllocator_141fcd7b0()->Free(dest->data, used * 16);

        uint32_t allocSize = source->size * 16;
        dest->data = (Item_141fcd7b0*)GlobalAllocator_141fcd7b0()->Allocate(&allocSize);
        dest->capacity = (int)allocSize / 16;
    }

    int count = (int)source->size;
    dest->size = (uint32_t)count;
    Item_141fcd7b0* src = source->data;
    Item_141fcd7b0* dst = dest->data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace f4m_141fcd7b0

// @f4 0x141fcd8c0
namespace f4m_141fcd8c0 {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkbLayerGenerator { struct LayerInternalState { uint32_t a; uint32_t b; uint32_t c; uint32_t d; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_141fcd8c0(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkbLayerGenerator::LayerInternalState>& hkArrayBase<hkbLayerGenerator::LayerInternalState>::copyFromArray_141fcd8c0(hkMemoryAllocator& alloc, const hkArrayBase<hkbLayerGenerator::LayerInternalState>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState));
        m_data = static_cast<hkbLayerGenerator::LayerInternalState*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState));
    }
    int n = a.m_size;
    m_size = n;
    hkbLayerGenerator::LayerInternalState* dst = m_data;
    const hkbLayerGenerator::LayerInternalState* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141fcd8c0
