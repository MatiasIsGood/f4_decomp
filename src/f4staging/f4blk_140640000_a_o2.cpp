// src/f4staging/f4blk_140640000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14064a720
namespace f4m_14064a720 {
class NiCamera;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool abAppCulled);
};

class BSGeometry : public NiAVObject {
};

class Sky {
public:
    enum {
        kFlagParticlesActive = 0x100000
    };

    static Sky* GetInstance();

    uint32_t uiUnknown000;
    uint32_t uiUnknown004;
    uint32_t uiUnknown008;
    uint32_t uiUnknown00C;
    uint32_t uiUnknown010;
    uint32_t uiUnknown014;
    uint32_t uiUnknown018;
    uint32_t uiUnknown01C;
    uint32_t uiUnknown020;
    uint32_t uiUnknown024;
    uint32_t uiUnknown028;
    uint32_t uiUnknown02C;
    uint32_t uiUnknown030;
    uint32_t uiUnknown034;
    uint32_t uiUnknown038;
    uint32_t uiUnknown03C;
    uint32_t uiUnknown040;
    uint32_t uiUnknown044;
    uint32_t uiUnknown048;
    uint32_t uiUnknown04C;
    uint32_t uiUnknown050;
    uint32_t uiUnknown054;
    uint32_t uiUnknown058;
    uint32_t uiUnknown05C;
    uint32_t uiUnknown060;
    uint32_t uiUnknown064;
    uint32_t uiUnknown068;
    uint32_t uiUnknown06C;
    uint32_t uiUnknown070;
    uint32_t uiUnknown074;
    uint32_t uiUnknown078;
    uint32_t uiUnknown07C;
    uint32_t uiUnknown080;
    uint32_t uiUnknown084;
    uint32_t uiUnknown088;
    uint32_t uiUnknown08C;
    uint32_t uiUnknown090;
    uint32_t uiUnknown094;
    uint32_t uiUnknown098;
    uint32_t uiUnknown09C;
    uint32_t uiUnknown0A0;
    uint32_t uiUnknown0A4;
    uint32_t uiUnknown0A8;
    uint32_t uiUnknown0AC;
    uint32_t uiUnknown0B0;
    uint32_t uiUnknown0B4;
    uint32_t uiUnknown0B8;
    uint32_t uiUnknown0BC;
    uint32_t uiUnknown0C0;
    uint32_t uiUnknown0C4;
    uint32_t uiUnknown0C8;
    uint32_t uiUnknown0CC;
    uint32_t uiUnknown0D0;
    uint32_t uiUnknown0D4;
    uint32_t uiUnknown0D8;
    uint32_t uiUnknown0DC;
    uint32_t uiUnknown0E0;
    uint32_t uiUnknown0E4;
    uint32_t uiUnknown0E8;
    uint32_t uiUnknown0EC;
    uint32_t uiUnknown0F0;
    uint32_t uiUnknown0F4;
    uint32_t uiUnknown0F8;
    uint32_t uiUnknown0FC;
    uint32_t uiUnknown100;
    uint32_t uiUnknown104;
    uint32_t uiUnknown108;
    uint32_t uiUnknown10C;
    uint32_t uiUnknown110;
    uint32_t uiUnknown114;
    uint32_t uiUnknown118;
    uint32_t uiUnknown11C;
    uint32_t uiUnknown120;
    uint32_t uiUnknown124;
    uint32_t uiUnknown128;
    uint32_t uiUnknown12C;
    uint32_t uiUnknown130;
    uint32_t uiUnknown134;
    uint32_t uiUnknown138;
    uint32_t uiUnknown13C;
    uint32_t uiUnknown140;
    uint32_t uiUnknown144;
    uint32_t uiUnknown148;
    uint32_t uiUnknown14C;
    uint32_t uiUnknown150;
    uint32_t uiUnknown154;
    uint32_t uiUnknown158;
    uint32_t uiUnknown15C;
    uint32_t uiUnknown160;
    uint32_t uiUnknown164;
    uint32_t uiUnknown168;
    uint32_t uiUnknown16C;
    uint32_t uiUnknown170;
    uint32_t uiUnknown174;
    uint32_t uiUnknown178;
    uint32_t uiUnknown17C;
    uint32_t uiUnknown180;
    uint32_t uiUnknown184;
    uint32_t uiUnknown188;
    uint32_t uiUnknown18C;
    uint32_t uiUnknown190;
    uint32_t uiUnknown194;
    uint32_t uiUnknown198;
    uint32_t uiUnknown19C;
    uint32_t uiUnknown1A0;
    uint32_t uiUnknown1A4;
    uint32_t uiUnknown1A8;
    uint32_t uiUnknown1AC;
    uint32_t uiUnknown1B0;
    uint32_t uiUnknown1B4;
    uint32_t uiUnknown1B8;
    uint32_t uiUnknown1BC;
    uint32_t uiUnknown1C0;
    uint32_t uiUnknown1C4;
    uint32_t uiUnknown1C8;
    uint32_t uiUnknown1CC;
    uint32_t uiUnknown1D0;
    uint32_t uiUnknown1D4;
    uint32_t uiUnknown1D8;
    uint32_t uiUnknown1DC;
    uint32_t uiUnknown1E0;
    uint32_t uiUnknown1E4;
    uint32_t uiUnknown1E8;
    uint32_t uiUnknown1EC;
    uint32_t uiUnknown1F0;
    uint32_t uiUnknown1F4;
    uint32_t uiUnknown1F8;
    uint32_t uiUnknown1FC;
    uint32_t uiUnknown200;
    uint32_t uiUnknown204;
    uint32_t uiUnknown208;
    uint32_t uiUnknown20C;
    uint32_t uiUnknown210;
    uint32_t uiUnknown214;
    uint32_t uiUnknown218;
    uint32_t uiUnknown21C;
    uint32_t uiUnknown220;
    uint32_t uiUnknown224;
    uint32_t uiUnknown228;
    uint32_t uiUnknown22C;
    uint32_t uiUnknown230;
    uint32_t uiUnknown234;
    uint32_t uiUnknown238;
    uint32_t uiUnknown23C;
    uint32_t uiUnknown240;
    uint32_t uiUnknown244;
    uint32_t uiUnknown248;
    uint32_t uiUnknown24C;
    uint32_t uiUnknown250;
    uint32_t uiUnknown254;
    uint32_t uiUnknown258;
    uint32_t uiUnknown25C;
    uint32_t uiUnknown260;
    uint32_t uiUnknown264;
    uint32_t uiUnknown268;
    uint32_t uiUnknown26C;
    uint32_t uiUnknown270;
    uint32_t uiUnknown274;
    uint32_t uiUnknown278;
    uint32_t uiUnknown27C;
    uint32_t uiUnknown280;
    uint32_t uiUnknown284;
    uint32_t uiUnknown288;
    uint32_t uiUnknown28C;
    uint32_t uiUnknown290;
    uint32_t uiUnknown294;
    uint32_t uiUnknown298;
    uint32_t uiUnknown29C;
    uint32_t uiUnknown2A0;
    uint32_t uiUnknown2A4;
    uint32_t uiUnknown2A8;
    uint32_t uiUnknown2AC;
    uint32_t uiUnknown2B0;
    uint32_t uiUnknown2B4;
    uint32_t uiUnknown2B8;
    uint32_t uiUnknown2BC;
    uint32_t uiUnknown2C0;
    uint32_t uiUnknown2C4;
    uint32_t uiUnknown2C8;
    uint32_t uiUnknown2CC;
    uint32_t uiUnknown2D0;
    uint32_t uiUnknown2D4;
    uint32_t uiUnknown2D8;
    uint32_t uiUnknown2DC;
    uint32_t uiUnknown2E0;
    uint32_t uiUnknown2E4;
    uint32_t uiUnknown2E8;
    uint32_t uiUnknown2EC;
    uint32_t uiUnknown2F0;
    uint32_t uiUnknown2F4;
    uint32_t uiUnknown2F8;
    uint32_t uiUnknown2FC;
    uint32_t uiUnknown300;
    uint32_t uiUnknown304;
    uint32_t uiUnknown308;
    uint32_t uiUnknown30C;
    uint32_t uiUnknown310;
    uint32_t uiUnknown314;
    uint32_t uiUnknown318;
    float fParticleDensity;
    float fParticleFade;
    uint32_t uiUnknown324;
    uint32_t uiUnknown328;
    uint32_t uiUnknown32C;
    uint32_t uiUnknown330;
    uint32_t uiUnknown334;
    uint32_t uiUnknown338;
    uint32_t uiUnknown33C;
    uint32_t uiUnknown340;
    uint32_t uiUnknown344;
    uint32_t uiUnknown348;
    uint32_t uiUnknown34C;
    uint32_t uiUnknown350;
    uint32_t uiUnknown354;
    uint32_t uiUnknown358;
    uint32_t uiUnknown35C;
    uint32_t uiUnknown360;
    uint32_t uiUnknown364;
    uint32_t uiUnknown368;
    uint32_t uiUnknown36C;
    uint32_t uiUnknown370;
    uint32_t uiUnknown374;
    uint32_t uiUnknown378;
    uint32_t uiUnknown37C;
    uint32_t uiUnknown380;
    uint32_t uiUnknown384;
    uint32_t uiUnknown388;
    uint32_t uiUnknown38C;
    uint32_t uiUnknown390;
    uint32_t uiFlags;
};

class BGSShaderParticleGeometryData {
public:
    static void UpdateShaderGeometry(BSGeometry* apGeom, NiCamera* apCamera, float afDelta, float afCubeSize, float afDensity,
                                     float afParam1, float afParam2);
};

// The scene holder whose camera the particles are updated against.
struct CameraHolder {
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    NiCamera* pCamera;
};

extern CameraHolder* DAT_145aa4358;
extern float DAT_143718b98;

void FUN_14064a720(BSGeometry* apGeom, float afDensity, float afDelta, float afCubeSize);

// src: PC_PDB_2019 0x14064a720 (`anonymous namespace'::UpdateParticles)
void FUN_14064a720(BSGeometry* apGeom, float afDensity, float afDelta, float afCubeSize) {
    if (apGeom) {
        if (!(afDensity > 0.0f)) {
            apGeom->SetAppCulled(true);
        } else {
            apGeom->SetAppCulled(false);
            float fParam1 = -1.0f;
            float fParam2 = -1.0f;
            if ((Sky::GetInstance()->uiFlags & Sky::kFlagParticlesActive) > 0) {
                fParam1 = DAT_143718b98 * Sky::GetInstance()->fParticleDensity;
                fParam2 = Sky::GetInstance()->fParticleFade;
            }
            BGSShaderParticleGeometryData::UpdateShaderGeometry(apGeom, DAT_145aa4358->pCamera, afDelta, afCubeSize, afDensity,
                                                                fParam1, fParam2);
        }
    }
}
}   // namespace f4m_14064a720

// @f4 0x14064a830
namespace f4m_14064a830 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14064a830(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14064a830

// @f4 0x14064a8b0
namespace f4m_14064a8b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14064a8b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14064a8b0

// @f4 0x14064a940
namespace f4m_14064a940 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14064a940(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14064a940

// @f4 0x14064a990
namespace f4m_14064a990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14064a990(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14064a990

// @f4 0x14064aa10
namespace f4m_14064aa10 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14064aa10(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14064aa10

// @f4 0x14064aa30
namespace f4m_14064aa30 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14064aa30(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14064aa30

// @f4 0x14064ac40
namespace f4m_14064ac40 {
// Returns the object itself.
void* FUN_14064ac40(void* self) { return self; }
}   // namespace f4m_14064ac40

// @f4 0x14064ac50
namespace f4m_14064ac50 {
// Returns the object itself.
void* FUN_14064ac50(void* self) { return self; }
}   // namespace f4m_14064ac50

// @f4 0x14064ac60
namespace f4m_14064ac60 {
// Returns the object itself.
void* FUN_14064ac60(void* self) { return self; }
}   // namespace f4m_14064ac60

// @f4 0x14064ac70
namespace f4m_14064ac70 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

namespace CullingJob {
    // One group of objects a culling job tests (0x40 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SubGroup {
        // CullingJob::SubGroup::~SubGroup  // src: PC_PDB_2019
        ~SubGroup();
        uint8_t pad00[0x40];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x14064ac70
template <>
BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_14064ac70

// @f4 0x14064ad60
namespace f4m_14064ad60 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

// A culler: tests objects against the view (0x3a70 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
class BSCuller {
public:
    // BSCuller::~BSCuller  // src: PC_PDB_2019
    ~BSCuller();
    uint8_t pad0000[0x3a70];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x14064ad60
template <>
BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_14064ad60

// @f4 0x14064ae60
namespace f4m_14064ae60 {
struct TimedPart;
void FUN_14064ad60(TimedPart* part) throw();

// One of the three 64-byte parts; ended by FUN_14064ad60.
struct TimedPart {
    ~TimedPart() throw() { FUN_14064ad60(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct SharedPart;
void FUN_14064ac70(SharedPart* part) throw();

// The 56-byte part that comes before them; ended by FUN_14064ac70.
struct SharedPart {
    ~SharedPart() throw() { FUN_14064ac70(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// An object made of a shared part and three timed parts.
struct CompositeObject {
    ~CompositeObject() throw();

    void FUN_141ccd6b0(bool unk1, bool unk2) throw();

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
    SharedPart shared;
    TimedPart first;
    TimedPart second;
    TimedPart third;
};

// Shuts the object down, then ends its parts from the last to the first.
CompositeObject::~CompositeObject() throw()
{
    FUN_141ccd6b0(true, true);
}
}   // namespace f4m_14064ae60

// @f4 0x14064aeb0
namespace f4m_14064aeb0 {
class RefCounted_14064aeb0
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;              // 0x08
};

class SmartPointer_14064aeb0
{
public:
    SmartPointer_14064aeb0& FUN_14064aeb0(RefCounted_14064aeb0* const& object);

    RefCounted_14064aeb0* pointer;
};

SmartPointer_14064aeb0& SmartPointer_14064aeb0::FUN_14064aeb0(RefCounted_14064aeb0* const& object)
{
    RefCounted_14064aeb0* old = pointer;
    RefCounted_14064aeb0* incoming = object;
    if (old != incoming)
    {
        if (incoming)
            incoming->IncRef();
        pointer = incoming;
        if (old)
            old->DecRef();
    }
    return *this;
}
}   // namespace f4m_14064aeb0

// @f4 0x14064aef0
namespace f4m_14064aef0 {
struct Value
{
    float element1;
    float element2;
    float element3;
    float element4;
    float element5;
    float element6;
    float element7;
    float element8;
    float element9;
    float element10;
    float element11;
    float element12;
    float element13;
    float element14;
    float element15;
    float element16;
    float element17;
    float element18;
    float element19;
    float element20;
    float element21;
    float element22;
    float element23;
    float element24;
    float element25;
    float element26;
    float element27;
    float element28;
};

Value* FUN_14064aef0(Value* destination, const Value* source)
{
    destination->element1 = source->element1;
    destination->element2 = source->element2;
    destination->element3 = source->element3;
    destination->element4 = source->element4;
    destination->element5 = source->element5;
    destination->element6 = source->element6;
    destination->element7 = source->element7;
    destination->element8 = source->element8;
    destination->element9 = source->element9;
    destination->element10 = source->element10;
    destination->element11 = source->element11;
    destination->element12 = source->element12;
    destination->element13 = source->element13;
    destination->element14 = source->element14;
    destination->element15 = source->element15;
    destination->element16 = source->element16;
    destination->element17 = source->element17;
    destination->element18 = source->element18;
    destination->element19 = source->element19;
    destination->element20 = source->element20;
    destination->element21 = source->element21;
    destination->element22 = source->element22;
    destination->element23 = source->element23;
    destination->element24 = source->element24;
    destination->element25 = source->element25;
    destination->element26 = source->element26;
    destination->element27 = source->element27;
    destination->element28 = source->element28;
    return destination;
}
}   // namespace f4m_14064aef0

// @f4 0x14064afa0
namespace f4m_14064afa0 {
struct Vector4 { float x,y,z,w; Vector4(const Vector4& other); };
Vector4::Vector4(const Vector4& other):x(other.x),y(other.y),z(other.z),w(other.w) {}
}   // namespace f4m_14064afa0

// @f4 0x14064afc0
namespace f4m_14064afc0 {
class NiObject {
public:
    bool FUN_14064afc0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_14064afc0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_14064afc0

// @f4 0x14064afd0
namespace f4m_14064afd0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14064afd0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14064afd0(Owner_14064afd0* p) { return p->value; }
}   // namespace f4m_14064afd0

// @f4 0x14064afe0
namespace f4m_14064afe0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141ccb900(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14064afe0(void* object, uint32_t flags)
{
    FUN_141ccb900(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14064afe0
