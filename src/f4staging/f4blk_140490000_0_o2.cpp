// src/f4staging/f4blk_140490000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1404900d0
namespace f4m_1404900d0 {
struct Record_1404900d0 { unsigned char unknown[8]; unsigned key; };

int FUN_1404900d0(const Record_1404900d0* left, const Record_1404900d0* right)
{
    if (left->key > right->key) return -1;
    return left->key < right->key;
}
}   // namespace f4m_1404900d0

// @f4 0x140490160
namespace f4m_140490160 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140490160(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140490160

// @f4 0x1404901b0
namespace f4m_1404901b0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404901b0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404901b0

// @f4 0x140490220
namespace f4m_140490220 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140490220(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140490220

// @f4 0x140490280
namespace f4m_140490280 {
// FUN_140490280: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140490280;

class Checker_140490280 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140490280* a_item);  // 20
};

struct Callback_140490280 {
    bool*              result;   // 00
    Checker_140490280* checker;  // 08

    uint32_t FUN_140490280(void* a_key, Item_140490280* a_item);
};

uint32_t Callback_140490280::FUN_140490280(void* a_key, Item_140490280* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140490280

// @f4 0x140490800
namespace f4m_140490800 {
// addr: 0x140490800

// src: PC_PDB_2019 0x140490800 (stand-in layouts; offsets from PDB)
struct PortalGraphStub_140490800 { virtual void Slot0(); virtual void DeleteThis(); long refCount; void DecRefCount() { uint32_t n = _InterlockedDecrement(&refCount); if (n == 0) DeleteThis(); } }; // src: reasoned
class FormBase_140490800 { public: virtual void Slot0(); char pad[0x18]; };
class TESForm : public FormBase_140490800 { public: bool IsDefaultForm() const; };
class TESTextureStub_140490800 { public: virtual void Slot0(); virtual void Slot1(); virtual void Clear(); char pad[8]; }; // src: reasoned

struct PortalPtr_140490800 {
    static void Reset(PortalGraphStub_140490800*& p) {
        PortalGraphStub_140490800* g = p;
        if (g) {
            p = 0;
            g->DecRefCount();
        }
    }
};
#pragma pack(push,4)
class TESWorldSpace : public TESForm {
public:
    char pad20[0x60];            // 0x20..0x80
    void* pClimate;              // 0x80
    unsigned char cFlags;        // 0x88
    unsigned short sParentUseFlags; // 0x8a
    unsigned char cWorldFlags;   // 0x8c
    char pad8d[0x160 - 0x8d];
    PortalGraphStub_140490800* spPortalGraph; // 0x160
    void* pMultiboundRefMap;     // 0x168
    void* pRefMultiboundMap;     // 0x170
    char pad178[0x188 - 0x178];
    void* pParentWorld;          // 0x188
    void* pLightingTemplate;     // 0x190
    void* pWorldWater;           // 0x198
    void* pLODWater;             // 0x1a0
    float fLODWaterHeight;       // 0x1a8
    char pad1ac[0x1bc - 0x1ac];
    unsigned long long WorldMapOffset; // 0x1bc
    unsigned long long WorldMapOffset2; // 0x1c4
    char pad1cc[4];
    void* pMusicType;            // 0x1d0
    char pad1d8[0x218 - 0x1d8];
    float fDefaultLandHeight;    // 0x218
    float fDefaultWaterHeight;   // 0x21c
    float fDistantLODMult;       // 0x220
    char pad224[4];
    void* pEncounterZone;        // 0x228
    void* pLocation;             // 0x230
    TESTextureStub_140490800 CanopyShadowTexture; // 0x238
    TESTextureStub_140490800 WaterEnvMap;  // 0x248
    char pad258[0x2b8 - 0x258];
    unsigned long long fNorthRotation; // 0x2b8 (float + level data bytes)
    void* pLvlDataCellA;         // 0x2c0

    void ClearSharableData();
    void FUN_140490800();
    
};
#pragma pack(pop)

void TESWorldSpace::FUN_140490800()
{
    pParentWorld = 0;
    pEncounterZone = 0;
    pLocation = 0;
    cFlags = 0;
    sParentUseFlags = 0;
    cWorldFlags = 0;
    if (!IsDefaultForm())
        cFlags |= 1;
    pClimate = 0;
    pWorldWater = 0;
    pLODWater = 0;
    fLODWaterHeight = 0;
    WorldMapOffset = 0x3f800000;
    WorldMapOffset2 = 0;
    ClearSharableData();
    pMusicType = 0;
    pLightingTemplate = 0;
    fDefaultLandHeight = -2048.0f;
    fDefaultWaterHeight = 0;
    PortalPtr_140490800::Reset(spPortalGraph);
    pMultiboundRefMap = 0;
    pRefMultiboundMap = 0;
    CanopyShadowTexture.Clear();
    WaterEnvMap.Clear();
    fNorthRotation = 0;
    fDistantLODMult = 1.0f;
    pLvlDataCellA = 0;
}
}   // namespace f4m_140490800

// @f4 0x140490910
namespace f4m_140490910 {
// src: PC_PDB_2019 0x140490910

extern "C" {
void FUN_140494d50(void*);
void FUN_1403d52c0(void*);
void FUN_1403d4f20(void*);
void FUN_141b0f450(void*, uint32_t*);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b111f0(void*);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
}

static inline void* GetMemMgr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct RefObj {
    virtual void Dtor() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct ScatterHolder1 {
    uint64_t pad0;
    uint64_t table;
    ~ScatterHolder1() {
        FUN_1403d52c0(&table);
    }
    void operator delete(void* p) {
        FUN_141b0f2e0(GetMemMgr(), p, false);
    }
};

struct ScatterHolder2 {
    uint64_t pad0;
    uint64_t table;
    ~ScatterHolder2() {
        FUN_1403d4f20(&table);
    }
    void operator delete(void* p) {
        FUN_141b0f2e0(GetMemMgr(), p, false);
    }
};

struct WorldSpaceLayout {
    uint8_t pad0[0x148];
    struct Arr {
        void* data;
        uint32_t cap;
        uint32_t pad;
        uint32_t size;
        void Release() {
            if (data) {
                FUN_141b111f0(&data);
                size = 0;
            }
        }
    } arr;
    RefObj* obj160;
    ScatterHolder1* map168;
    ScatterHolder2* map170;
    uint8_t pad178[0x148];
    void* buf2c0;
    void* buf2c8;
};

extern "C" void FUN_140490910(WorldSpaceLayout* self) {
    FUN_140494d50(self);

    RefObj* p = self->obj160;
    if (p) {
        self->obj160 = 0;
        uint32_t newRefCount = _InterlockedDecrement(&p->refCount);
        if (newRefCount == 0) {
            p->DeleteThis();
        }
    }

    if (self->map168) {
        delete self->map168;
        self->map168 = 0;
    }

    if (self->map170) {
        delete self->map170;
        self->map170 = 0;
    }

    void* b1 = self->buf2c0;
    FUN_141b0f2e0(GetMemMgr(), b1, false);
    self->buf2c0 = 0;

    void* b2 = self->buf2c8;
    FUN_141b0f2e0(GetMemMgr(), b2, false);
    self->buf2c8 = 0;

    self->arr.Release();
}
}   // namespace f4m_140490910

// @f4 0x140490a90
namespace f4m_140490a90 {
extern "C" {
    extern uint64_t DAT_142c4bb83;
}

struct TargetStruct {
    uint8_t unk00[0x208];
    uint64_t unk208;
};

uint64_t FUN_140490a90(TargetStruct* self) {
    uint64_t rdx = self->unk208;
    uint64_t rax = (uint64_t)&DAT_142c4bb83;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}
}   // namespace f4m_140490a90

// @f4 0x140490ab0
namespace f4m_140490ab0 {
struct BSString
{
    char* data;
    uint16_t length;
    uint16_t capacity;
};

struct TESWorldSpace
{
    unsigned char worldSpaceFields[0x208];
    BSString editorID;

    bool FUN_140490ab0(const char* name);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
bool FUN_140044040(BSString* string, const char* text, size_t limit);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

bool TESWorldSpace::FUN_140490ab0(const char* name)
{
    AllocationContextScope context;
    context.Enter(0x62);
    FUN_140044040(&editorID, name, 0);
    context.Leave();
    return true;
}
}   // namespace f4m_140490ab0
