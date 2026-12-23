// src/f4staging/f4blk_140d60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x140d6c000
namespace f4m_140d6c000 {
// `anonymous_namespace'::ArchiveCacheEvent: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_ArchiveCacheEvent {
public:
    virtual ~Anonymous_namespace_ArchiveCacheEvent();
};

extern Anonymous_namespace_ArchiveCacheEvent* g_145ac66b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::ArchiveCacheEvent>>>
struct Anonymous_namespace_ArchiveCacheEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_ArchiveCacheEventSDMBase::KillSDM()
{
    if (g_145ac66b0) {
        g_145ac66b0->~Anonymous_namespace_ArchiveCacheEvent();
        g_145ac66b0 = nullptr;
    }
}
}   // namespace f4m_140d6c000

// @f4 0x140d6c030
namespace f4m_140d6c030 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_CacheEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_CacheEvent*));
}
}   // namespace f4m_140d6c030

// @f4 0x140d6c070
namespace f4m_140d6c070 {
enum BSEventNotifyControl
{
	kContinue = 0,
	kStop = 1
};

namespace BSResource
{
	struct CacheEvent
	{
		unsigned int eType;
		unsigned int unk04;
		BSFixedString* pName;
		float fProgress;
	};
}

template <class T> class BSTEventSource;

extern unsigned char DAT_143791d71;
extern unsigned char DAT_145ac65bb;
extern unsigned int DAT_145ac66a8;
extern BSFixedString DAT_145ac66a0;
void DAT_142bdcfa0();
void FUN_141b41d40(BSFixedString* apString, const char* apText);
int atexit(void (*)());

class ArchiveCacheEvent
{
public:
	virtual BSEventNotifyControl ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource);
};

// src: PC_PDB_2019 0x140d6c070
BSEventNotifyControl ArchiveCacheEvent::ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource)
{
	BSEventNotifyControl result = kContinue;
	switch (arEvt.eType) {
	case 1:
		if (100.0f > arEvt.fProgress)
			return result;
		if (!(DAT_145ac66a8 & 1)) {
			DAT_145ac66a8 |= 1;
			FUN_141b41d40(&DAT_145ac66a0, "DATA\\SKYRIM - TEXTURES.BSA");
			atexit(DAT_142bdcfa0);
		}
		{
			unsigned char found = DAT_145ac65bb;
			if (arEvt.pName->pData == DAT_145ac66a0.pData)
				found = 1;
			DAT_145ac65bb = found;
		}
		return result;
	case 4:
		DAT_143791d71 = (unsigned char)result;
		return result;
	default:
		return result;
	}
}
}   // namespace f4m_140d6c070

// @f4 0x140d6c100
namespace f4m_140d6c100 {
// src: RTTI (CellDetachWatcher, anonymous namespace). Virtual slot 1, the event handler: for event kind 3 about a
// reference that still has a parent cell (FUN_1403b30f0), queues the reference's form id in one of two lists
// (DAT_145ac6600, 0x18 bytes each) chosen by bit 43 of the cell's flags (+0x108). Always continues (returns 0).

struct TESObjectCELL140d6c100
{
    bool IsBit43Set() const { return (cellFlags >> 43) & 1; }

    char unk000[0x108];
    uint64_t cellFlags;   // 108
};

struct TESObjectREFR140d6c100
{
    TESObjectCELL140d6c100* FUN_1403b30f0();   // parent cell

    char unk00[0x14];
    uint32_t formID;   // 14
};

struct FormIDList140d6c100
{
    void FUN_14021ed80(const uint32_t& formID);

    char data[0x18];
};

extern FormIDList140d6c100 DAT_145ac6600[2];

struct CellDetachEvent140d6c100
{
    TESObjectREFR140d6c100* reference;   // 00
    uint32_t kind;                       // 08
};

class CellDetachWatcher140d6c100
{
public:
    virtual ~CellDetachWatcher140d6c100();
    virtual int ProcessEvent(const CellDetachEvent140d6c100& event, void* source);   // slot 1
};

int CellDetachWatcher140d6c100::ProcessEvent(const CellDetachEvent140d6c100& event, void* source)
{
    if (event.kind == 3 && event.reference->FUN_1403b30f0()) {
        uint32_t formID = event.reference->formID;
        DAT_145ac6600[!event.reference->FUN_1403b30f0()->IsBit43Set()].FUN_14021ed80(formID);
    }
    return 0;
}
}   // namespace f4m_140d6c100

// @f4 0x140d6c290
namespace f4m_140d6c290 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140d6c290(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d6c290

// @f4 0x140d6c440
namespace f4m_140d6c440 {
void FUN_140d6c440(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d6c440

// @f4 0x140d6c4a0
namespace f4m_140d6c4a0 {
extern "C" void* DAT_145ac65c8;
extern "C" void FUN_141caf050(void* p);
extern "C" volatile uint32_t DAT_145ac65bc;
extern "C" uint32_t DAT_145ac65d0;
extern "C" volatile uint8_t DAT_145ac65b9;

void FUN_140d6c4a0()
{
    FUN_141caf050(DAT_145ac65c8);
    DAT_145ac65bc = 0;
    DAT_145ac65d0 = DAT_145ac65bc;
    DAT_145ac65b9 = 0;
}
}   // namespace f4m_140d6c4a0

// @f4 0x140d6c4e0
namespace f4m_140d6c4e0 {
class FUN_140d6c4e0_Player {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void* GetHand(bool left);
};

struct FUN_140d6c4e0_Object {
    char unknown0[0x10];
    void* first;
    void* second;
    uint32_t state;

    void FUN_140d6c4e0();
};

extern FUN_140d6c4e0_Player* DAT_145aa4388;

// Resets the state and caches both hand objects from the player.
void FUN_140d6c4e0_Object::FUN_140d6c4e0()
{
    state = 0;
    first = DAT_145aa4388->GetHand(false);
    second = DAT_145aa4388->GetHand(true);
}
}   // namespace f4m_140d6c4e0

// @f4 0x140d6c540
namespace f4m_140d6c540 {
extern void* DAT_145aa41d8;
void FUN_140d6d450(void*, void*);

void FUN_140d6c540(void* apArg1)
{
    FUN_140d6d450(apArg1, DAT_145aa41d8);
}
}   // namespace f4m_140d6c540

// @f4 0x140d6c550
namespace f4m_140d6c550 {
uint64_t FUN_140d6d450(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_146721b70;

uint64_t FUN_140d6c550(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_146721b70;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 8)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
            return FUN_140d6d450(arg1, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140d6c550

// @f4 0x140d6c580
namespace f4m_140d6c580 {
uint64_t FUN_140d6d450(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_146721b70;

uint64_t FUN_140d6c580(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_146721b70;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 9)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x48);
            return FUN_140d6d450(arg1, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140d6c580

// @f4 0x140d6cc50
namespace f4m_140d6cc50 {
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}
using BSVisit::BSVisitControl;

class MemoryLevelManager {
public:
    char header[0x10];
    bool bLowMemory;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance() throw();
};

namespace BSGraphics {
class Texture {
public:
    char data[0x3d];
    unsigned char ucDegradeLevel;
};
}

class NiTexture {
public:
    virtual ~NiTexture() throw();
    unsigned int uiRefCount;
    const char *name;
    unsigned int uiFlags;
    NiTexture *prev;
    NiTexture *next;
    void *stream;
    BSGraphics::Texture *rendererTexture;
    signed char desiredDegradeLevel;

    enum { kQueued = 4, kVisited = 5, kWantDegrade = 6, kLocked = 10 };
    bool TestFlag(unsigned int auiBit) const throw() { return ((uiFlags >> auiBit) & 1) != 0; }
    void SetFlag(unsigned int auiBit) throw() { uiFlags |= 1u << auiBit; }
};

namespace BSTextureStreamer {
struct TextureModifyBatch;
bool TryAddToBatch(TextureModifyBatch &arBatch, NiTexture *apTexture, volatile unsigned int *apTag,
                   unsigned int &aruiTagValue, unsigned int aPriorityOffset) throw();
bool SubmitBatch(TextureModifyBatch &arBatch) throw();
}

extern bool DAT_145ac65dc, DAT_143791d70, DAT_143791ec0, DAT_145ac65b8, DAT_145ac65ba, DAT_145ac65b9;
extern NiTexture *DAT_145c08f60;
extern BSTextureStreamer::TextureModifyBatch *DAT_145ac65c8;
extern volatile unsigned int DAT_145ac65bc;
extern unsigned int DAT_145ac65d0;

class TextureUpdateStage {
public:
    virtual ~TextureUpdateStage();
    virtual BSVisitControl Run() = 0;
};
class ProcessObjects : public TextureUpdateStage {};
class ProcessObjectsDetached : public ProcessObjects {
private:
    virtual BSVisitControl Run();
};

// src: PC_PDB_2019 0x140d6cc50
BSVisitControl ProcessObjectsDetached::Run() {
    BSVisitControl eResult = BSVisit::Continue;
    bool bLowMemory = DAT_145ac65dc || BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory;
    if (DAT_143791d70 && DAT_143791ec0 && (bLowMemory || DAT_145ac65b8)) {
        for (NiTexture *ptexture = DAT_145c08f60; ptexture; ptexture = ptexture->next) {
            BSGraphics::Texture *prenderer = ptexture->rendererTexture;
            if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != DAT_145ac65ba &&
                ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel < 3) {
                if (!BSTextureStreamer::TryAddToBatch(*DAT_145ac65c8, ptexture, &DAT_145ac65bc, DAT_145ac65d0, 3)) {
                    DAT_145ac65b9 |= BSTextureStreamer::SubmitBatch(*DAT_145ac65c8);
                    eResult = BSVisit::Stop;
                    break;
                }
                if (bLowMemory)
                    ptexture->desiredDegradeLevel = 3;
                ptexture->SetFlag(NiTexture::kQueued);
            } else if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != DAT_145ac65ba &&
                       !ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                       !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel > 0) {
                if (!BSTextureStreamer::TryAddToBatch(*DAT_145ac65c8, ptexture, &DAT_145ac65bc, DAT_145ac65d0, 0)) {
                    DAT_145ac65b9 |= BSTextureStreamer::SubmitBatch(*DAT_145ac65c8);
                    eResult = BSVisit::Stop;
                    break;
                }
                ptexture->desiredDegradeLevel = 0;
                ptexture->SetFlag(NiTexture::kQueued);
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140d6cc50

// @f4 0x140d6cdf0
namespace f4m_140d6cdf0 {
class NiAVObject;

// src: modding community (NiNode: the child array storage at +0x128 and its size at +0x132)
struct GrassRootNode {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;  // 128
    uint16_t unk130;
    uint16_t childCount;    // 132
};

// src: reasoned layout. The scene holder whose +0x60 is the grass root node.
struct GrassSceneHolder {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    GrassRootNode* root;    // 60
};

// src: reasoned layout. The settings object whose +0x58 switches the grass pass mode.
struct GrassSettings {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* override;         // 58
};

extern GrassSettings* DAT_145aa4288;
extern GrassSceneHolder* DAT_1458d0a98;

// src: RTTI (.?AVProcessObjectsGrass@@); fields from this function
class ProcessObjectsGrass {
public:
    virtual ~ProcessObjectsGrass();

    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t mode;  // 20
};

void FUN_140d6d450(ProcessObjectsGrass* process, NiAVObject* object);  // processes one object

// src: RTTI (slot 1 of ProcessObjectsGrass's vtable) and a reasoned name. Picks the pass mode, then processes every
// child of the grass root node.
uint32_t Run(ProcessObjectsGrass* process)
{
    process->mode = DAT_145aa4288->override ? 3 : 0;
    GrassRootNode* root = DAT_1458d0a98->root;
    for (uint32_t i = 0; i < root->childCount; ++i) {
        NiAVObject* child = root->children[i];
        if (child) {
            FUN_140d6d450(process, child);
        }
    }
    return 0;
}
}   // namespace f4m_140d6cdf0

// @f4 0x140d6ce70
namespace f4m_140d6ce70 {
class NiAVObject;

namespace BSVisit {
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };
}

class ProcessObjects {
protected:
    BSVisit::BSVisitControl UpdateRec(NiAVObject* obj);
public:
    __forceinline BSVisit::BSVisitControl CallUpdateRec(NiAVObject* obj) {
        return UpdateRec(obj);
    }

    uint8_t pad00[0x20];
    int32_t mode;
};

extern "C" {
extern uint8_t DAT_145a54480;
extern uint8_t DAT_145a54481;
extern NiAVObject* DAT_145aa4168;
}

extern "C" BSVisit::BSVisitControl FUN_140d6ce70(ProcessObjects* self) {
    self->mode = -1;
    BSVisit::BSVisitControl res = BSVisit::kContinue;
    if (DAT_145a54481) {
        self->mode = 2;
    }
    if (DAT_145a54480) {
        self->mode = 0;
    }
    if (self->mode != -1) {
        res = self->CallUpdateRec(DAT_145aa4168);
        if (res == BSVisit::kContinue) {
            DAT_145a54480 = 0;
            DAT_145a54481 = 0;
        }
    }
    return res;
}
}   // namespace f4m_140d6ce70

// @f4 0x140d6ced0
namespace f4m_140d6ced0 {
class NiAVObject;

extern volatile unsigned int DAT_145ac65a0;
extern unsigned int DAT_145ac65a4;

namespace BSVisit {
enum BSVisitControl {
	kContinue = 0,
	kStop = 1
};
}

namespace BSTextureStreamer {
struct TextureModifyBatch {
	void* pData;
	uint64_t unk08;
	uint64_t unk10;
};
void BeginBatch(TextureModifyBatch& arBatch);
bool SubmitBatch(TextureModifyBatch& arBatch);
}

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else
			Sleep(1);
	}
	unsigned int uiCount;
};

class ProcessObjectsLocal {
public:
	virtual BSVisit::BSVisitControl Run();
	BSVisit::BSVisitControl UpdateRec(NiAVObject* apObject);

	char unk08[0x18];
	unsigned int uiProcessed;
	unsigned int unk24;
	uint64_t unk28;
	NiAVObject* pRoot;
	BSTextureStreamer::TextureModifyBatch Batch;
	bool Undo;
	bool Wait;
};

// src: PC_PDB_2019 0x140d6ced0
BSVisit::BSVisitControl ProcessObjectsLocal::Run()
{
	if (pRoot) {
		uiProcessed = 0;
		DAT_145ac65a0 = 0;
		DAT_145ac65a4 = 0;
		BSTextureStreamer::BeginBatch(Batch);
		UpdateRec(pRoot);
		BSTextureStreamer::SubmitBatch(Batch);
		SpinWait kWait;
		while (Wait && DAT_145ac65a0 != DAT_145ac65a4)
			kWait.Wait();
	}
	return BSVisit::kContinue;
}
}   // namespace f4m_140d6ced0
