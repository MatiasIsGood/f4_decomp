// src/f4staging/f4blk_140340000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140344000
namespace f4m_140344000 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140343e70(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140344000(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140343e70(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140344000

// @f4 0x140344340
namespace f4m_140344340 {
extern void* DAT_142c4c1b8[];
extern void* DAT_142c7df68[];
extern void* DAT_142c7e2b8[];
extern void* DAT_142c7e308[];
extern void* DAT_142c7e368[];
extern void* DAT_142c7e3c8[];
extern void* DAT_142c7e408[];
extern void* DAT_142c7e448[];
extern void* DAT_142c7e488[];
extern void* DAT_142c7e4c8[];
extern void* DAT_142c7e508[];
extern void* DAT_142c7e550[];
extern void* DAT_142c7e578[];
struct Part70{void* field00;void FUN_1401b2cf0();};
struct Part78{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void FUN_140052c50();};
struct Partb8{void* field00;void* field08;void FUN_14015aed0();};
struct Partc8{void* field00;void* field08;void FUN_140169a30();};
struct Partd8{void* field00;void* field08;void FUN_14016a1e0();};
struct Parte8{void* field00;void* field08;void FUN_140139560();};
struct Partf8{void* field00;void* field08;void* field10;void FUN_140142540();};
struct Part110{void* field00;void* field08;void* field10;void FUN_140146df0();};
struct Part128{void* field00;void* field08;void* field10;void* field18;void FUN_140140f00();};
struct Part148{void* field00;void* field08;void FUN_140049b10();};
struct Form{void* vtable;unsigned long long unk08,unk10;unsigned short unk18;unsigned char type,unk1b;unsigned unk1c;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* vt68;Part70 part70;Part78 part78;Partb8 partb8;Partc8 partc8;Partd8 partd8;Parte8 parte8;Partf8 partf8;Part110 part110;Part128 part128;Part148 part148;void* value158;void* value160;void FUN_140324310();void FUN_140153d70(bool);Form* FUN_140344340();};
Form* Form::FUN_140344340(){FUN_140324310();vt68=DAT_142c4c1b8;part70.FUN_1401b2cf0();part78.FUN_140052c50();partb8.FUN_14015aed0();partc8.FUN_140169a30();partd8.FUN_14016a1e0();parte8.FUN_140139560();partf8.FUN_140142540();part110.FUN_140146df0();part128.FUN_140140f00();part148.FUN_140049b10();vtable=DAT_142c7df68;vt68=DAT_142c7e2b8;part78.field00=DAT_142c7e308;partb8.field00=DAT_142c7e368;partc8.field00=DAT_142c7e3c8;partd8.field00=DAT_142c7e408;parte8.field00=DAT_142c7e448;partf8.field00=DAT_142c7e488;part110.field00=DAT_142c7e4c8;part128.field00=DAT_142c7e508;part128.field08=DAT_142c7e550;part148.field00=DAT_142c7e578;type=0x23;value158=0;value160=0;FUN_140153d70(true);return this;}
}   // namespace f4m_140344340

// @f4 0x140344640
namespace f4m_140344640 {
// The global spin lock and the state word consulted when releasing a key's payload.
extern BSSpinLock DAT_1438cc980;
extern int DAT_1438cce00;

extern void FUN_140152220(void* self);
extern void FUN_140155450(void* field);
extern void FUN_141b0f450(BSSpinLock* lock, int* state);
extern void FUN_141b0f2e0(BSSpinLock* lock, void* payload, int flags);

// TESKey, virtual function slot 8.  src: RTTI vtable slot (TESKey).
// Layout: the payload pointer lives at 0x160 and the sub-object at 0x158.
struct TESKey {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    uint64_t sub158;
    void* payload160;
};

void FUN_140344640(TESKey* self)
{
    FUN_140152220(self);
    FUN_140155450(&self->sub158);
    void* payload = self->payload160;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, payload, 0);
    self->payload160 = 0;
}
}   // namespace f4m_140344640

// @f4 0x1403446b0
namespace f4m_1403446b0 {
// src: RTTI (TESKey). Loads a key record from the plugin file chunk by chunk.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class KeyFormBase
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void LoadBounds(TESFile* file);
    virtual void V044();
    virtual void LoadPattern(TESFile* file);
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual bool SetFormEditorID(const char* id);
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void* GetObjectTemplate();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void LoadUnknownChunk(TESFile* file, int32_t chunk);

    uint64_t unk08[12];
};

class KeyFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class KeyModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t textureSwap;        // +0x30
    float    colorRemap;         // +0x38
    uint32_t unk3c;
};

class KeyIcon
{
public:
    virtual void Unk00();
    uint64_t path;
};

class KeyValueForm
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class KeyDestructible
{
public:
    virtual void Unk00();
    uint64_t data;
};

class KeyMessageIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class TESKey : public KeyFormBase, public KeyFullName, public KeyModel, public KeyIcon,
               public KeyValueForm, public KeyDestructible, public KeyMessageIcon
{
public:
    bool FUN_1403446b0(TESFile* file);

    uint64_t pickupSound;        // +0x118
    uint64_t putdownSound;       // +0x120
    uint64_t keywords[5];        // +0x128
    uint64_t featuredItem;       // +0x150
    void*    properties;         // +0x158
    void*    extraData;          // +0x160
};

void    FUN_140154520(TESKey* form, TESFile* file);
void    FUN_140153d70(TESKey* form, uint32_t value);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140154230(TESKey* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1401544d0(TESKey* form, TESFile* file);
void    FUN_1401523a0(TESKey* form, TESFile* file, void* a, void* b);
void    FUN_1401556a0(void** properties, TESFile* file);
uint32_t FUN_1401554f0(void* properties);
void    FUN_1401600f0(KeyModel* model, TESFile* file);
void    FUN_140159870(KeyFullName* fullName, TESFile* file);
void    FUN_140169570(KeyIcon* icon, TESFile* file);
void    FUN_140142610(KeyMessageIcon* icon, TESFile* file);
void    FUN_140139650(KeyDestructible* destructible, TESFile* file);
void    FUN_1401410d0(uint64_t* keywords, TESFile* file);
void    FUN_141b0f450(void* heap, uint32_t* state);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

bool TESKey::FUN_1403446b0(TESFile* file)
{
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 0x43444f4d:
            {
                float value = 0;
                FUN_1401317f0(file, &value, 4);
                static_cast<KeyModel*>(this)->colorRemap = value;
            }
            break;
        case 0x41544144:
            FUN_1401523a0(this, file, 0, 0);
            break;
        case 0x41505643:
            FUN_1401556a0(&properties, file);
            break;
        case 0x44444f4d: case 0x44534f4d: case 0x4c444f4d: case 0x54444f4d:
            FUN_1401600f0(static_cast<KeyModel*>(this), file);
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 0x444d4946:
            {
                uint32_t id = 0;
                if (FUN_1401317f0(file, &id, 4))
                    featuredItem = id;
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 0x4c4c5546:
            FUN_140159870(static_cast<KeyFullName*>(this), file);
            break;
        case 0x4d414e59:
            {
                uint32_t id = 0;
                FUN_1401317f0(file, &id, 4);
                pickupSound = id;
            }
            break;
        case 0x4d414e5a:
            {
                uint32_t id = 0;
                FUN_1401317f0(file, &id, 4);
                putdownSound = id;
            }
            break;
        case 0x4e4f4349:
            FUN_140169570(static_cast<KeyIcon*>(this), file);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x4f43494d:
            FUN_140142610(static_cast<KeyMessageIcon*>(this), file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        case 0x53444f4d:
            {
                uint32_t id = 0;
                FUN_1401317f0(file, &id, 4);
                static_cast<KeyModel*>(this)->textureSwap = id;
            }
            break;
        case 0x434d4144: case 0x44545344: case 0x54534544:
            FUN_140139650(static_cast<KeyDestructible*>(this), file);
            break;
        case 0x58494443:
            {
                uint32_t size = FUN_1401554f0(properties);
                if (size) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    extraData = DAT_1438cc980.Allocate(size, 0, false);
                    FUN_1401317f0(file, extraData, size);
                }
            }
            break;
        case 0x5a49534b:
            FUN_1401410d0(keywords, file);
            break;
        default:
            LoadUnknownChunk(file, chunk);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1403446b0

// @f4 0x140344c00
namespace f4m_140344c00 {
class TESKey {
public:
    virtual ~TESKey();
    void FUN_140344c00();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }
    bool UsesComponentValue() const { return (formFlags & (1u << 11)) != 0; }

private:
    void* sourceFiles;
    uint32_t formFlags;
};

class TESValueForm;
class ComponentArray;

extern void FUN_1401558d0(ComponentArray** components, TESKey* owner);
extern int32_t FUN_140344f50(TESKey* key);
extern void FUN_140169c70(TESValueForm* form, int32_t value);
extern void FUN_140153d70(TESKey* key, bool initialized);

void TESKey::FUN_140344c00()
{
    if (IsInitialized()) {
        return;
    }

    char* object = reinterpret_cast<char*>(this);
    ComponentArray** componentData = reinterpret_cast<ComponentArray**>(object + 0x158);
    FUN_1401558d0(componentData, this);
    if (UsesComponentValue()) {
        TESValueForm* valueForm = reinterpret_cast<TESValueForm*>(object + 0xC8);
        FUN_140169c70(valueForm, FUN_140344f50(this));
    }
    FUN_140153d70(this, true);
}
}   // namespace f4m_140344c00

// @f4 0x140344c60
namespace f4m_140344c60 {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESObjectMISC : public TESBoundObject {
public:
    static bool IsLockpick(TESForm* form);
};

class BSHandleRefObject : public NiRefObject {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

extern TESObjectMISC* DAT_1459d6f60;  // Lockpick base object.

// src: PC_PDB_2019 0x140344c60
bool TESObjectMISC::IsLockpick(TESForm* form)
{
    bool isLockpick = false;
    if (form) {
        if (form == DAT_1459d6f60) {
            isLockpick = true;
        } else if (TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(form)) {
            if (reference->data.objectReference == DAT_1459d6f60)
                isLockpick = true;
        }
    }
    return isLockpick;
}
}   // namespace f4m_140344c60

// @f4 0x140344ce0
namespace f4m_140344ce0 {
class BGSComponent;         // src: PDB 1.10.155
struct ComponentDataArray;  // src: PDB 1.10.155: the form's component list

// TESObjectMISC: a misc item form.  src: PDB 1.10.155
class TESObjectMISC
{
public:
    unsigned __int8 GetDisplayIndex(BGSComponent* apComponent);

    char pad_0[0x158];
    ComponentDataArray* pComponentDataA;   // +0x158: component list of the form
    unsigned __int8* pDisplayIndexA;       // +0x160: one display index per component
};

// BGSTypedFormValuePair::FindIndexForForm  src: PDB 1.10.155
unsigned int FUN_140155510(BGSComponent* apComponent, ComponentDataArray* apComponentData);

// Returns the display index stored for the component, or 0 when the form has none.
unsigned __int8 TESObjectMISC::GetDisplayIndex(BGSComponent* apComponent)
{
    if (apComponent != nullptr)
    {
        unsigned int index = FUN_140155510(apComponent, this->pComponentDataA);
        if (index != 0xFFFFFFFF)
        {
            unsigned __int8* pDisplayIndexA = this->pDisplayIndexA;
            if (pDisplayIndexA != nullptr)
            {
                return pDisplayIndexA[index];
            }
        }
    }
    return 0;
}
}   // namespace f4m_140344ce0

// @f4 0x140344d30
namespace f4m_140344d30 {
// FUN_140344d30: the pointer at +0x778 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_140344d30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    void*    value;  // 778
};

Inner_140344d30* FUN_14006b2a0();

void* FUN_140344d30()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_140344d30

// @f4 0x140344d50
namespace f4m_140344d50 {
// Saves a misc item form for a save game: the form's own state, then its value component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the bases and their offsets after CommonLibF4
// TESBoundObjects.h and FormComponents.h.
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140152a00(BGSSaveFormBuffer* buffer);   // TESForm::SaveGame (src: CommonLibF4 TESForms.h, slot 11)

    unsigned char unknown008[0x18];
};

class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

class TESFullName
{
public:
    virtual ~TESFullName();

    unsigned char unknown008[0x8];
};

class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();

    unsigned char unknown008[0x38];
};

class TESIcon
{
public:
    virtual ~TESIcon();

    unsigned char unknown008[0x8];
};

class TESValueForm
{
public:
    virtual ~TESValueForm();
    void FUN_140169cc0(BGSSaveFormBuffer* buffer);

    unsigned char unknown008[0x8];
};

// src: RTTI (TESObjectMISC)
class TESObjectMISC :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESValueForm
{
public:
    void FUN_140344d50(BGSSaveFormBuffer* buffer);
};

void TESObjectMISC::FUN_140344d50(BGSSaveFormBuffer* buffer)
{
    TESForm::FUN_140152a00(buffer);
    TESValueForm::FUN_140169cc0(buffer);
}
}   // namespace f4m_140344d50

// @f4 0x140344d90
namespace f4m_140344d90 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc8.  src: reasoned name
struct Owner {
    char unknown000[0xc8];
    Member member;

    void FUN_140344d90(Arg* arg);
};

void FUN_140152a90(Owner* owner, Arg* arg);
void FUN_140169d20(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_140344d90(Arg* arg)
{
    FUN_140152a90(this, arg);
    FUN_140169d20(&member, arg);
}
}   // namespace f4m_140344d90

// @f4 0x140344dd0
namespace f4m_140344dd0 {
// src: PC_PDB_2019 0x140344dd0
// Shared/TESForms/Objects/TESObjectMISC.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }
    bool GetFormFlag7() const { return ((uiFormFlags >> 7) & 1) != 0; }  // the flag bit 7 (meaning not known)

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESObjectMISC : public TESForm
{
public:
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

// the default mod of each loose-mod misc item, by form ID
extern BSTHashMap<unsigned int, BGSMod::Attachment::Mod*, BSTDefaultScatterTable> DAT_1436e5288;

BGSMod::Attachment::Mod* TESObjectMISC::GetDefaultMod() const
{
    BGSMod::Attachment::Mod* pMod = 0;
    if (cFormType == 0x23 && GetFormFlag7())
        DAT_1436e5288.GetValue(GetFormID(), pMod);
    return pMod;
}
}   // namespace f4m_140344dd0

// @f4 0x140344e80
namespace f4m_140344e80 {
// Global lookup table and its key.  src: reasoned name
extern "C" char DAT_1436e5290[];
extern "C" void* DAT_1436e52b0;

// Builds a lookup key from the object's id.  src: reasoned name
void FUN_141b107a0(uint32_t* out, uint32_t id, uint32_t mode);

// Looks the object up in the table.  src: reasoned name
bool FUN_1403453f0(void* table, void* key, uint32_t id, uint32_t* value,
                   void** arg, uint32_t* outB);

// Advances the table to the next entry.  src: reasoned name
void FUN_140345ea0(void* table);

// One 32-bit lookup field.  src: reasoned name
struct LookupField {
    volatile uint32_t value;
    uint32_t pad;
};

// Object that feeds ids into the lookup table.  src: reasoned name
struct IdSource {
    char pad000[0x10];
    uint32_t flags10;   // +0x10
    uint32_t id14;      // +0x14
    char pad018[2];
    uint8_t kind1a;     // +0x1a
};

// Feeds the object's id into the table until the table accepts it.  src: reasoned name
void FUN_140344e80(IdSource* self, void* arg)
{
    if (self->kind1a != 0x23)
        return;
    bool enabled = ((self->flags10 >> 7) & 1) != 0;
    if (!enabled)
        return;
    if (!arg)
        return;

    uint32_t outB;
    uint32_t id = self->id14;
    LookupField value;
    LookupField key;
    value.value = id;
    FUN_141b107a0((uint32_t*)&key.value, id, 0);
    uint32_t lookupKey = key.value;
    while (!FUN_1403453f0(DAT_1436e5290, DAT_1436e52b0, lookupKey,
                          (uint32_t*)&value.value, &arg, &outB))
        FUN_140345ea0(DAT_1436e5290);
}
}   // namespace f4m_140344e80

// @f4 0x140344f50
namespace f4m_140344f50 {
// TESForm: base form type // src: PDB 1.10.155
struct TESForm
{
    char pad_0[0x1a];
    unsigned __int8 formType;     // offset 0x1a
    char pad_1b[0x65];
    unsigned int value;           // offset 0x80
};

// BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> // src: PDB 1.10.155
// 16 bytes: 8-byte form pointer + 4-byte value + 4 bytes padding
struct ComponentTuple
{
    TESForm* pForm;       // offset 0
    int componentValue;   // offset 8
};

// BSTArray<ComponentTuple, BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ComponentArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ComponentTuple* Items() { return (ComponentTuple*)this->data; }
};

// TESObjectMISC::GetComponentsValue // src: PDB 1.10.155
// Returns the sum of component values where the form's type is 8.
unsigned int __fastcall FUN_140344f50(void* thisPtr)
{
    ComponentArray* pComponentDataA = *(ComponentArray**)((char*)thisPtr + 0x158);
    unsigned int result = 0;

    if (pComponentDataA != nullptr)
    {
        unsigned int iSize = pComponentDataA->size;
        ComponentTuple* pBuffer = (iSize == 0) ? (ComponentTuple*)nullptr : pComponentDataA->Items();
        ComponentTuple* pEnd;
        if (iSize == 0)
        {
            pEnd = (ComponentTuple*)nullptr;
        }
        else
        {
            pEnd = pComponentDataA->Items() + iSize;
        }

        for (; pBuffer != pEnd; ++pBuffer)
        {
            TESForm* pForm = pBuffer->pForm;
            if (pForm != nullptr && pForm->formType == 8)
            {
                result += pBuffer->componentValue * pForm->value;
            }
        }
    }
    return result;
}
}   // namespace f4m_140344f50

// @f4 0x140344fc0
namespace f4m_140344fc0 {
extern "C" void* FUN_140344fc0(void* self, uint32_t type)
{
    if (type == 0x4d494546)
    {
        if (self != nullptr)
        {
            return reinterpret_cast<uint8_t*>(self) + 0x148;
        }
    }
    return nullptr;
}
}   // namespace f4m_140344fc0

// @f4 0x140344fe0
namespace f4m_140344fe0 {
void* FUN_140344fe0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140344fe0

// @f4 0x140344ff0
namespace f4m_140344ff0 {
uint32_t FUN_140344ff0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 8) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = (*reinterpret_cast<const uint32_t*>(value3) + (value2 * static_cast<uint32_t>(arg3)));
    return 1;
}
}   // namespace f4m_140344ff0
