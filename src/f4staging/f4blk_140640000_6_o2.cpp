// src/f4staging/f4blk_140640000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140646600
namespace f4m_140646600 {
// addr: 0x140646600
// src: PC_PDB_2019 0x140646600
// src: reasoned layout
// Clouds::ClearTransTextures
//
// Give back the transparency texture of every active cloud layer: drop the
// texture database handle, release the layer's texture pointer and reset the
// transparency slot of the shader property of the layer's geometry.

struct EntryBase_140646600
{
    char unknown000[1];
};

// One recycle queue of the texture entry database.
struct EntryQueue_140646600
{
    void* pFirst;    // 0x00
    void* pLast;     // 0x08
    void* pEnd;      // 0x10
};

// The texture entry database: its ring of recycle queues and the index of the
// current queue.
struct EntryDB_140646600
{
    uint8_t aucUnk00[0x22700];
    EntryQueue_140646600 aQueues[64];   // 0x22700
    uint32_t uiQueueIndex;              // 0x22d00
};

bool FUN_141b6e100(EntryBase_140646600* apEntry);
void FUN_1400f06c0(EntryQueue_140646600* apQueue, EntryBase_140646600* apEntry);

extern EntryDB_140646600* DAT_1458d0800;

// A reference-counted engine object.
class NiRefObject_140646600
{
public:
    virtual void Unused00();     // 0x00
    virtual void DeleteThis();   // 0x08

    void DecRef()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;           // 0x08
};

// A counted texture pointer.
struct TexturePointer_140646600
{
    void SetNull()
    {
        if (m_pObject != 0)
        {
            NiRefObject_140646600* pObject = m_pObject;
            m_pObject = 0;
            pObject->DecRef();
        }
    }

    NiRefObject_140646600* m_pObject;
};

// A texture database handle: the entry it holds and the release path that
// hands the entry back to the previous recycle queue of the database.
struct TransTextureHandle_140646600
{
    void Release()
    {
        EntryBase_140646600* pEntry = m_pEntry;
        if (pEntry != 0)
        {
            m_pEntry = 0;
            EntryDB_140646600* pDB = DAT_1458d0800;
            if (FUN_141b6e100(pEntry))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 63;
                uiPrev = ((uiPrev & 63) ? uiPrev : uiPrev) & 63;
                FUN_1400f06c0(&pDB->aQueues[uiPrev], pEntry);
            }
        }
    }

    EntryBase_140646600* m_pEntry;    // 0x00
};

// The shader property of a cloud layer: the transparency texture it shows and
// the slot that texture was bound to.
struct ShaderProperty_140646600
{
    uint8_t aucUnk00[0x88];
    TexturePointer_140646600 spTexture;     // 0x88
    uint8_t aucUnk90[0x10];
    uint32_t uiTextureSlot;                 // 0xa0
};

// A cloud layer's geometry.
struct Geometry_140646600
{
    uint8_t aucUnk00[0x138];
    ShaderProperty_140646600* pShaderProperty;  // 0x138
};

class Clouds_140646600
{
public:
    void FUN_140646600();

    uint8_t aucUnk00[0x10];                             // 0x000
    Geometry_140646600* spClouds[32];                   // 0x010
    TransTextureHandle_140646600 hTransTexture[32];     // 0x110
    TexturePointer_140646600 spTransTexture[32];        // 0x210
    float pColors[32][3];                               // 0x310
    float fAlpha[32];                                   // 0x490
    uint16_t usNumLayers;                               // 0x510
    bool bForceUpdate;                                  // 0x512
};

void Clouds_140646600::FUN_140646600()
{
    for (int i = 0; i < usNumLayers; i++)
    {
        hTransTexture[i].Release();
        spTransTexture[i].SetNull();

        Geometry_140646600* pGeometry = spClouds[i];
        if (pGeometry != 0)
        {
            ShaderProperty_140646600* pShaderProperty = pGeometry->pShaderProperty;
            pShaderProperty->spTexture.SetNull();
            pShaderProperty->uiTextureSlot = 0;
        }
    }
}
}   // namespace f4m_140646600

// @f4 0x140646950
namespace f4m_140646950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140646950(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140646950

// @f4 0x1406469d0
namespace f4m_1406469d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1406469d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406469d0

// @f4 0x140646a60
namespace f4m_140646a60 {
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

bool FUN_140646a60(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140646a60

// @f4 0x140646ab0
namespace f4m_140646ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140646ab0(ManagedObject* const& object)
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
}   // namespace f4m_140646ab0

// @f4 0x140646b30
namespace f4m_140646b30 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140646b30(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140646b30

// @f4 0x140646b50
namespace f4m_140646b50 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140646b50(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140646b50

// @f4 0x140646bc0
namespace f4m_140646bc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140645b10(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140646bc0(void* object, uint32_t flags)
{
    FUN_140645b10(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140646bc0

// @f4 0x140646db0
namespace f4m_140646db0 {
extern "C" void FUN_140646db0(void* self, uint32_t index, void* value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void** slot = reinterpret_cast<void**>(base + 0x80 + static_cast<uint64_t>(index) * 8);
    void* old = *slot;
    if (old == value) {
        return;
    }
    if (value != nullptr) {
        _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(value) + 8));
    }
    *slot = value;
    if (old != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(old) + 8)) == 0) {
            void** vtable = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*)>(vtable[1])(old);
        }
    }
}
}   // namespace f4m_140646db0

// @f4 0x140646df0
namespace f4m_140646df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141b41ed0(void*);

void FUN_140646df0(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m98);
}
}   // namespace f4m_140646df0

// @f4 0x140646e00
namespace f4m_140646e00 {
struct RefCountedObject
{
    virtual void Unk00();
    virtual void Release();

    long refCount;
};

struct SlotTable
{
    uint8_t unk00[0x10];
    RefCountedObject* slots[0x20];
};

void FUN_140646e00(SlotTable* table)
{
    for (int i = 0; i < 0x20; ++i)
    {
        RefCountedObject* object = table->slots[i];
        if (object != 0)
        {
            table->slots[i] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->Release();
        }
    }
}
}   // namespace f4m_140646e00

// @f4 0x140646eb0
namespace f4m_140646eb0 {
extern "C" uint32_t FUN_140d1db00(void* self);
extern "C" void* DAT_1458d0ac0;
extern "C" uint32_t DAT_1459db8f8;

struct Cls_140646eb0 {
    uint8_t unk00[0x40];
    uint8_t* ptr40;
};

extern "C" bool FUN_140646eb0(Cls_140646eb0* self)
{
    uint8_t* rax = self->ptr40;
    if (rax != nullptr) {
        uint8_t cl = rax[0x85];
        if ((cl & 0x3f) != 0) {
            uint32_t ebx = cl & 0x3f;
            uint32_t v = FUN_140d1db00(DAT_1458d0ac0);
            uint32_t q = v / (ebx * 8);
            uint32_t r = v % (ebx * 8);
            uint32_t res = r / ebx;
            if (res != DAT_1459db8f8) {
                DAT_1459db8f8 = res;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140646eb0

// @f4 0x140646f20
namespace f4m_140646f20 {
struct MoonRef {
    virtual void destroy() = 0;
    virtual void deleteThis() throw() = 0;
    long references;
};
struct MoonSurface {
    MoonRef* ref;
    MoonSurface() : ref(0) {}
    void reset() {
        MoonRef* previous = ref;
        if (previous) {
            ref = 0;
            if (_InterlockedDecrement(&previous->references) == 0)
                previous->deleteThis();
        }
    }
};
enum MoonPhase { Full, ThreeWaning, HalfWaning, OneWaning, NewMoon, OneWaxing, HalfWaxing, ThreeWaxing };

struct PhasePath {
    void FUN_14006e490(const char*, ...) throw();
    PhasePath() : text(0), length(0), capacity(0) {}
    char* text;
    unsigned short length, capacity;
};
extern const char DAT_142cbf650;
struct SkyObject;
extern void FUN_140658b80(SkyObject*) throw();
struct SkyObject {
    const void* dispatch;
    SkyObject(const void* derivedDispatch) {
        FUN_140658b80(this);
        dispatch = derivedDispatch;
    }
    void* skyNode;
};
// src: RTTI Moon
struct Moon : SkyObject {
    Moon(const char* name,
    float angleFadeStart, float angleFadeEnd, float shadowEarlyFade, float speed, float zOffset, unsigned size) throw();

    MoonSurface moonNode;
    MoonSurface surfaces[4];
    PhasePath phases[8];
    float angleFadeStart, angleFadeEnd, shadowEarlyFade, speed, zOffset;
    unsigned size, currentPhase;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MoonMemoryScope {
    unsigned previous;
    MoonMemoryScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 90; }
    ~MoonMemoryScope() { DAT_146a8c9c0 = previous; }
};

Moon::Moon(const char* name,
    float angleFadeStart, float angleFadeEnd, float shadowEarlyFade, float speed, float zOffset, unsigned size) throw()
    : SkyObject(&DAT_142cbf650)
{
    MoonMemoryScope scope;
    phases[NewMoon].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "new");
    phases[OneWaning].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "one_wan");
    phases[OneWaxing].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "one_wax");
    phases[HalfWaning].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "half_wan");
    phases[HalfWaxing].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "half_wax");
    phases[ThreeWaning].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "three_wan");
    phases[ThreeWaxing].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "three_wax");
    phases[Full].FUN_14006e490("Data/Textures/Sky/%s_%s.dds", name, "full");
    this->angleFadeStart = angleFadeStart;
    this->angleFadeEnd = angleFadeEnd;
    this->shadowEarlyFade = shadowEarlyFade;
    this->speed = speed;
    this->zOffset = zOffset;
    this->size = size;
    surfaces[0].reset();
    surfaces[1].reset();
    surfaces[2].reset();
    surfaces[3].reset();
    currentPhase = 0;
}
}   // namespace f4m_140646f20
