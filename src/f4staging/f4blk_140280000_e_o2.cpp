// src/f4staging/f4blk_140280000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14028e030
namespace f4m_14028e030 {
class TESRegionDataManager {
public:
    virtual void dummy() {}
    uint64_t f08;
    TESRegionDataManager() : f08(0) {}
};

TESRegionDataManager* FUN_14028e030(TESRegionDataManager* self)
{
    self->TESRegionDataManager::TESRegionDataManager();
    return self;
}
}   // namespace f4m_14028e030

// @f4 0x14028e050
namespace f4m_14028e050 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESRegion;
class TESFile;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadHeader(const RegionDataHeader* header);      // slot 1  src: reasoned name
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
};

class TESRegionDataSound : public TESRegionData
{
public:
    TESRegionDataSound* FUN_14028f7d0();                         // constructor (TESRegionDataSound::TESRegionDataSound), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    TESRegionDataLandscape* FUN_14028cc70();                     // constructor, returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    TESRegionDataGrass* FUN_14028c5a0();                         // constructor (TESRegionDataGrass::TESRegionDataGrass), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    TESRegionDataWeather* FUN_140290900();                       // constructor, returns this

    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    TESRegionDataMap* FUN_14028e650();                           // constructor (TESRegionDataMap::TESRegionDataMap), returns this

    bool FUN_14028e770(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void vf01();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 2 of TESRegionDataManager; the types follow the getters in slots 4-8)
TESRegionData* TESRegionDataManager::CreateData(uint32_t type)
{
    FormTypeScope scope(0x62);
    TESRegionData* data = 0;
    switch (type) {
    case 3: {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        if (memory)
            data = static_cast<TESRegionDataWeather*>(memory)->FUN_140290900();
        break;
    }
    case 4: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataMap*>(memory)->FUN_14028e650();
        break;
    }
    case 5: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataLandscape*>(memory)->FUN_14028cc70();
        break;
    }
    case 6: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataGrass*>(memory)->FUN_14028c5a0();
        break;
    }
    case 7: {
        void* memory = GetMemoryManager().Allocate(0x30, 0, false);
        if (memory)
            data = static_cast<TESRegionDataSound*>(memory)->FUN_14028f7d0();
        break;
    }
    }
    scope.Restore();
    return data;
}
}   // namespace f4m_14028e050

// @f4 0x14028e220
namespace f4m_14028e220 {
// The region data as region objects data when its type is 2, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataObjects* FUN_14028e220(TESRegionData* data) const;
};

TESRegionDataObjects* TESRegionDataManager::FUN_14028e220(TESRegionData* data) const
{
    if (data && data->unknown018() == 2)
        return static_cast<TESRegionDataObjects*>(data);
    return 0;
}
}   // namespace f4m_14028e220

// @f4 0x14028e260
namespace f4m_14028e260 {
// The region data as region weather data when its type is 3, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataWeather)
class TESRegionDataWeather : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataWeather* FUN_14028e260(TESRegionData* data) const;
};

TESRegionDataWeather* TESRegionDataManager::FUN_14028e260(TESRegionData* data) const
{
    if (data && data->unknown018() == 3)
        return static_cast<TESRegionDataWeather*>(data);
    return 0;
}
}   // namespace f4m_14028e260

// @f4 0x14028e2a0
namespace f4m_14028e2a0 {
// The region data as region map data when its type is 4, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataMap)
class TESRegionDataMap : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataMap* FUN_14028e2a0(TESRegionData* data) const;
};

TESRegionDataMap* TESRegionDataManager::FUN_14028e2a0(TESRegionData* data) const
{
    if (data && data->unknown018() == 4)
        return static_cast<TESRegionDataMap*>(data);
    return 0;
}
}   // namespace f4m_14028e2a0

// @f4 0x14028e2e0
namespace f4m_14028e2e0 {
// The region data as region landscape data when its type is 5, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataLandscape)
class TESRegionDataLandscape : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataLandscape* FUN_14028e2e0(TESRegionData* data) const;
};

TESRegionDataLandscape* TESRegionDataManager::FUN_14028e2e0(TESRegionData* data) const
{
    if (data && data->unknown018() == 5)
        return static_cast<TESRegionDataLandscape*>(data);
    return 0;
}
}   // namespace f4m_14028e2e0

// @f4 0x14028e320
namespace f4m_14028e320 {
// The region data as region grass data when its type is 6, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataGrass)
class TESRegionDataGrass : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataGrass* FUN_14028e320(TESRegionData* data) const;
};

TESRegionDataGrass* TESRegionDataManager::FUN_14028e320(TESRegionData* data) const
{
    if (data && data->unknown018() == 6)
        return static_cast<TESRegionDataGrass*>(data);
    return 0;
}
}   // namespace f4m_14028e320

// @f4 0x14028e360
namespace f4m_14028e360 {
// The region data as region sound data when its type is 7, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};

// src: RTTI (TESRegionDataSound)
class TESRegionDataSound : public TESRegionData
{
};

// src: RTTI (TESRegionDataManager)
class TESRegionDataManager
{
public:
    TESRegionDataSound* FUN_14028e360(TESRegionData* data) const;
};

TESRegionDataSound* TESRegionDataManager::FUN_14028e360(TESRegionData* data) const
{
    if (data && data->unknown018() == 7)
        return static_cast<TESRegionDataSound*>(data);
    return 0;
}
}   // namespace f4m_14028e360

// @f4 0x14028e3a0
namespace f4m_14028e3a0 {
enum ChunkID
{
    CHUNK_RDAT = 0x54414452,
    CHUNK_RDWT = 0x54574452,
    CHUNK_RDMP = 0x504D4452,
    CHUNK_RDGS = 0x53474452,
    CHUNK_RDLN = 0x4E4C4452,
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_RDSD = 0x44534452,
    CHUNK_RDMD = 0x444D4452,
    CHUNK_RDSA = 0x41534452,
    CHUNK_RDMO = 0x4F4D4452,
};

class TESFile
{
public:
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool FUN_1401317f0(void* buffer, uint32_t size);              // reads the current chunk
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESRegion;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadHeader(const RegionDataHeader* header);      // slot 1  src: reasoned name
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
};

class TESRegionDataSound : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    bool FUN_14028e770(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

// stand-in: BSSimpleList<TESRegionData*>
class TESRegionDataList
{
public:
    struct Node
    {
        Node(TESRegionData* item) : m_item(item), m_next(0) {}

        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
        void operator delete(void* memory);

        TESRegionData* m_item;
        Node* m_next;
    };

    __forceinline void PushFront(TESRegionData* const& item)
    {
        if (!item)
            return;
        if (m_head.m_item) {
            Node* node = new Node(m_head.m_item);
            node->m_next = m_head.m_next;
            m_head.m_next = node;
        }
        m_head.m_item = item;
    }

    Node m_head;            // 00
};

class TESRegion
{
public:
    uint8_t pad00[0x20];
    TESRegionDataList* m_dataList;    // 20
};

extern TESRegionData* DAT_1458e2868;                              // the region data being loaded

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void vf01();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 9 of TESRegionDataManager)
bool TESRegionDataManager::LoadData(TESFile* file, TESRegion* region)
{
    FormTypeScope scope(0x62);
    if (!file || !region) {
        scope.Restore();
        return false;
    }
    m_region = region;
    switch (file->FUN_1401316e0()) {
    case CHUNK_RDAT: {
        RegionDataHeader header = {};
        file->FUN_1401317f0(&header, sizeof(header));
        DAT_1458e2868 = CreateData(header.m_type);
        if (DAT_1458e2868) {
            DAT_1458e2868->LoadHeader(&header);
            region->m_dataList->PushFront(DAT_1458e2868);
        }
        break;
    }
    case CHUNK_RDWT: {
        TESRegionDataWeather* weather = GetWeatherData(DAT_1458e2868);
        if (weather)
            weather->Load(file, region);
        break;
    }
    case CHUNK_RDMP: {
        TESRegionDataMap* map = GetMapData(DAT_1458e2868);
        if (map)
            map->FUN_14028e770(file);
        break;
    }
    case CHUNK_RDGS: {
        TESRegionDataGrass* grass = GetGrassData(DAT_1458e2868);
        if (grass)
            grass->Load(file);
        break;
    }
    case CHUNK_RDLN:
    case CHUNK_ICON: {
        TESRegionDataLandscape* landscape = GetLandscapeData(DAT_1458e2868);
        if (landscape)
            landscape->Load(file);
        break;
    }
    case CHUNK_RDSD:
    case CHUNK_RDMD:
    case CHUNK_RDSA:
    case CHUNK_RDMO: {
        TESRegionDataSound* sound = GetSoundData(DAT_1458e2868);
        if (sound)
            sound->Load(file);
        break;
    }
    }
    scope.Restore();
    return true;
}
}   // namespace f4m_14028e3a0

// @f4 0x14028e5f0
namespace f4m_14028e5f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a1c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14028e5f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a1c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14028e5f0

// @f4 0x14028e640
namespace f4m_14028e640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14028e640(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14028e640

// @f4 0x14028e650
namespace f4m_14028e650 {
// TESRegionDataMap derives from TESRegionData.  Its constructor replaces the
// base vftable with its own and builds a name-indexed map.
// src: RTTI (vftable ??_7TESRegionDataMap@@6B@)

// Base constructor TESRegionData::TESRegionData().  src: RTTI (??_7TESRegionData@@6B@)
extern "C" void FUN_14028c480(void* self);

// Returns the printable name for a region map description.  src: modding community
extern "C" const char* FUN_141b41fe0(void* description);

// Registers the map under a name (a null name selects the default).  src: modding community
extern "C" void FUN_1401b2d50(void* map, const char* name);

// vftable of TESRegionDataMap.  src: RTTI
extern char DAT_142c6a228[];

// Region map description used to obtain the name.  src: data in the executable
extern char DAT_1458e2870[];

struct TESRegionDataMapMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

struct TESRegionDataMap {
    void* vftable;              // 0x00
    char pad08[8];              // 0x08
    TESRegionDataMapMap map;    // 0x10
    TESRegionDataMap();
};

TESRegionDataMap::TESRegionDataMap()
{
    FUN_14028c480(this);
    this->vftable = DAT_142c6a228;
    const char* name = FUN_141b41fe0(DAT_1458e2870);
    FUN_1401b2d50(&this->map, name);
}
}   // namespace f4m_14028e650

// @f4 0x14028e690
namespace f4m_14028e690 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern void* DAT_142c6a228[];
void FUN_14028c4a0();
void FUN_141b42770(void*, void*);

Object* FUN_14028e690(Object* apThis, Arg1* apArg1)
{
	FUN_14028c4a0();
	apThis->pVtable = DAT_142c6a228;
	FUN_141b42770(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_14028e690

// @f4 0x14028e6d0
namespace f4m_14028e6d0 {
// The base subobject lives at offset zero of the map and supplies its vtable.
namespace FUN_14028c4a0 {
struct Base {
    Base(const Base& other);
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int GetType() const;
    unsigned char byte8;
    unsigned char byte9;
    unsigned char byte10;
};
}

extern "C" {
void FUN_1401b2cf0(void* array);
void FUN_141b42850(void* dst, const void* src);
}

// src: RTTI (vtable of TESRegionDataMap) and the class name in that vtable's RTTI.
class TESRegionDataMap : public FUN_14028c4a0::Base {
public:
    TESRegionDataMap(const TESRegionDataMap& other);
    BSTArrayBase entries;
};

TESRegionDataMap::TESRegionDataMap(const TESRegionDataMap& other)
    : FUN_14028c4a0::Base(other)
{
    FUN_1401b2cf0(&entries);
    if (other.GetType() == 4)
        FUN_141b42850(&entries, &other.entries);
}
}   // namespace f4m_14028e6d0

// @f4 0x14028e740
namespace f4m_14028e740 {
// FUN_14028e740: TESRegionDataMap destructor body: releases the map name and runs the
// TESRegionData base teardown.

struct RegionMapName
{
    void FUN_141b427e0();

    void* data;
};

class TESRegionDataMap
{
public:
    virtual ~TESRegionDataMap() {}

    void FUN_14028e740();
    void FUN_14028c4d0();

    unsigned char pad08[0x8];
    RegionMapName mapName;
};

void TESRegionDataMap::FUN_14028e740()
{
    this->TESRegionDataMap::~TESRegionDataMap();
    mapName.FUN_141b427e0();
    FUN_14028c4d0();
}
}   // namespace f4m_14028e740

// @f4 0x14028e770
namespace f4m_14028e770 {
extern "C" uint32_t FUN_1401316e0(void* self);
extern "C" void FUN_1401b30b0(void* self, void* ptr);

struct Cls_14028e770 {
    uint8_t unk00[0x10];
    uint8_t unk10;
};

extern "C" bool FUN_14028e770(Cls_14028e770* self, void* ptr)
{
    if (ptr != nullptr) {
        if (FUN_1401316e0(ptr) == 0x504D4452U) {
            FUN_1401b30b0(&self->unk10, ptr);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14028e770

// @f4 0x14028e7c0
namespace f4m_14028e7c0 {
class TESRegionDataMap;

unsigned int FUN_14028e7c0(const TESRegionDataMap*)
{
    return 0x4u;
}
}   // namespace f4m_14028e7c0

// @f4 0x14028e7d0
namespace f4m_14028e7d0 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, int* state);

// The map's vtable.  src: RTTI (??_7TESRegionDataMap@@6B@)
extern "C" uint8_t DAT_142c6a228[];

extern "C" void* FUN_14028c4a0(void* object, void* source);
extern "C" void FUN_141b42770(void* object, void* source);

// Copies a region data record into a fresh map object.  src: reasoned name
void* FUN_14028e7d0(void* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(0x18, 0, false);
    if (memory != NULL) {
        FUN_14028c4a0(memory, source);
        *(void**)memory = DAT_142c6a228;
        FUN_141b42770((char*)memory + 0x10, (char*)source + 0x10);
        return memory;
    }
    return memory;
}
}   // namespace f4m_14028e7d0

// @f4 0x14028e860
namespace f4m_14028e860 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* FUN_14028e860(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_14028e860

// @f4 0x14028ea00
namespace f4m_14028ea00 {
class TESRegionDataMap;

bool FUN_14028ea00(const TESRegionDataMap*)
{
    return true;
}
}   // namespace f4m_14028ea00

// @f4 0x14028ea10
namespace f4m_14028ea10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c6a228[];
void FUN_141b427e0(void* ptr);
void FUN_14028c4d0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14028ea10(void** self, uint32_t flags) {
    self[0] = DAT_142c6a228;
    FUN_141b427e0(reinterpret_cast<uint8_t*>(self) + 16);
    FUN_14028c4d0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14028ea10

// @f4 0x14028eaa0
namespace f4m_14028eaa0 {
// src: RTTI (TESRegionDataObjects : TESRegionData). Constructor: base part, then a new (owning) object list and the
// flag at +0x18 cleared.

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();
};

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state) throw();

class RegionObjectList;
RegionObjectList* FUN_140295a70(RegionObjectList* list, bool ownsObjects) throw();

// src: reasoned name (list of TESRegionDataObject entries)
class RegionObjectList
{
public:
    RegionObjectList(bool ownsObjects) { FUN_140295a70(this, ownsObjects); }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk00[0x20];
};

class TESRegionData;
void FUN_14028c480(TESRegionData* data) throw();

// src: RTTI (TESRegionData)
class __declspec(novtable) TESRegionData
{
public:
    TESRegionData() { FUN_14028c480(this); }
    virtual ~TESRegionData();

    char unk08[0x10 - 0x08];
};

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
public:
    TESRegionDataObjects();
    virtual ~TESRegionDataObjects();

    RegionObjectList* objects;   // 10
    bool unk18;                  // 18
};

TESRegionDataObjects::TESRegionDataObjects()
{
    void* block = RegionObjectList::operator new(sizeof(RegionObjectList));
    objects = block ? FUN_140295a70((RegionObjectList*)block, true) : 0;
    unk18 = false;
}
}   // namespace f4m_14028eaa0

// @f4 0x14028eb30
namespace f4m_14028eb30 {
extern "C" void FUN_14028c4a0(void* self);
extern "C" void* FUN_140295fc0(void* self, uint32_t flags);
extern "C" void* DAT_142c6a288;

struct TESRegionDataObjects_14028eb30 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" TESRegionDataObjects_14028eb30* FUN_14028eb30(TESRegionDataObjects_14028eb30* self, TESRegionDataObjects_14028eb30* src)
{
    FUN_14028c4a0(self);
    self->vtable = &DAT_142c6a288;
    self->unk10 = FUN_140295fc0(src->unk10, 0);
    self->unk18 = src->unk18;
    return self;
}
}   // namespace f4m_14028eb30

// @f4 0x14028eb80
namespace f4m_14028eb80 {
struct Source {
    virtual int slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int kind();
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

class TESRegionDataObjects {
public:
    virtual ~TESRegionDataObjects() {}
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_14028c4a0(TESRegionDataObjects*);
void* FUN_140295fc0(void*, uint32_t);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, uint32_t, uint32_t, uint32_t);
void* FUN_140295a70(void*, uint8_t);

TESRegionDataObjects* FUN_14028eb80(TESRegionDataObjects* self, Source* arg)
{
    FUN_14028c4a0(self);
    self->TESRegionDataObjects::TESRegionDataObjects();
    if (arg->kind() == 2) {
        self->ptr10 = FUN_140295fc0(arg->ptr10, 0);
        self->flag18 = arg->flag18;
        return self;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* ptr = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (ptr)
        ptr = FUN_140295a70(ptr, 1);
    self->ptr10 = ptr;
    self->flag18 = 0;
    return self;
}
}   // namespace f4m_14028eb80

// @f4 0x14028ec30
namespace f4m_14028ec30 {
struct Object;
class Type1_10;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Type1_10* p10;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_142c6a288[];
void FUN_14028c4d0(Object*);

void FUN_14028ec30(Object* apThis)
{
	apThis->pVtable = DAT_142c6a288;
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	v0->V0(1);
	}
	FUN_14028c4d0(apThis);
}
}   // namespace f4m_14028ec30
