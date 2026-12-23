// src/f4staging/f4blk_140fe0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140fe70a0
namespace f4m_140fe70a0 {
extern unsigned DAT_1467347b4;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;  // thread-local mode change marker // src: PDB 1.10.155

extern void* FUN_140fe72b0(void);
extern void FUN_140fed110(void* source, void* arSink);

// VATSEvents::RegisterForModeChange  // src: PDB 1.10.155
void FUN_140fe70a0(void* arSink)
{
    // Save old TLS marker value
    int saved = DAT_146a8c9c0;
    // Set new marker value
    DAT_146a8c9c0 = 0x66;
    
    void* source = FUN_140fe72b0();
    FUN_140fed110(source, arSink);
    
    // Restore old marker value
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140fe70a0

// @f4 0x140fe7230
namespace f4m_140fe7230 {
void FUN_140011500(void* target);

int32_t FUN_140fe7230(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140fe7230

// @f4 0x140fe7260
namespace f4m_140fe7260 {
struct VisitedItem140fe7260;

struct ItemVisitor140fe7260 {
    VisitedItem140fe7260* item;
};

void FUN_1400115b0(VisitedItem140fe7260* item);

// src: reasoned name (visitor callback: processes the held item and continues)
int FUN_140fe7260(ItemVisitor140fe7260* visitor)
{
    FUN_1400115b0(visitor->item);
    return 1;
}
}   // namespace f4m_140fe7260

// @f4 0x140fe72b0
namespace f4m_140fe72b0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad7188;
extern EventSource DAT_145ad7130;
void FUN_142be9b00();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140fe72b0()
{
	if (!(DAT_145ad7188 & 1))
	{
		DAT_145ad7188 |= 1;
		DAT_145ad7130.kLock.owningThread = 0;
		DAT_145ad7130.kLock.lockCount = 0;
		(void)DAT_145ad7130.kLock;
		InitArray(&DAT_145ad7130.kSinks);
		InitArray(&DAT_145ad7130.kPendingRegister);
		InitArray(&DAT_145ad7130.kPendingUnregister);
		DAT_145ad7130.ucNotifying = 0;
		FUN_142936bcc(FUN_142be9b00);
	}
	return &DAT_145ad7130;
}
}   // namespace f4m_140fe72b0

// @f4 0x140fe7350
namespace f4m_140fe7350 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad71e8;
extern EventSource DAT_145ad7190;
void FUN_142be9bf0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140fe7350()
{
	if (!(DAT_145ad71e8 & 1))
	{
		DAT_145ad71e8 |= 1;
		DAT_145ad7190.kLock.owningThread = 0;
		DAT_145ad7190.kLock.lockCount = 0;
		(void)DAT_145ad7190.kLock;
		InitArray(&DAT_145ad7190.kSinks);
		InitArray(&DAT_145ad7190.kPendingRegister);
		InitArray(&DAT_145ad7190.kPendingUnregister);
		DAT_145ad7190.ucNotifying = 0;
		FUN_142936bcc(FUN_142be9bf0);
	}
	return &DAT_145ad7190;
}
}   // namespace f4m_140fe7350

// @f4 0x140fe73f0
namespace f4m_140fe73f0 {
// src: reasoned layout from this function: the pair passed on
struct IntPairArgument {
    int32_t first;    // 00
    int32_t second;   // 04
};

class PairHandler;
PairHandler* FUN_140fe72b0();                                          // the handler
void FUN_140fec9f0(PairHandler* handler, IntPairArgument* argument);   // takes the pair

// src: the function's name is not known. Passes the two arguments, as a pair, to the handler from FUN_140fe72b0.
void FUN_140fe73f0(int32_t first, int32_t second)
{
    IntPairArgument argument = { first, second };
    FUN_140fec9f0(FUN_140fe72b0(), &argument);
}
}   // namespace f4m_140fe73f0

// @f4 0x140fe7420
namespace f4m_140fe7420 {
struct Object;
struct Owner;
Owner* FUN_140fe7350(Object* object);
void FUN_140feccf0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140fe7420(Object* object)
{
    FUN_140feccf0(FUN_140fe7350(object), object);
}
}   // namespace f4m_140fe7420

// @f4 0x140fe7b40
namespace f4m_140fe7b40 {
extern "C" void FUN_140dffd00(void* self, void* a, uint32_t b);
extern "C" void* FUN_140dffd80(void* self, void* out);
extern "C" void FUN_1402f7c20(void* self, void* a);
extern "C" uint32_t DAT_1458e2998;

struct Cls_140fe7b40 {
    void* unk00;
};

struct RefCounted_140fe7b40 {
    void* vtable;
    volatile long refCount;
};

struct Out_140fe7b40 {
    uint64_t unk00;
    void* ptr;
};

extern "C" void* FUN_140fe7b40(Cls_140fe7b40* self, void* a)
{
    FUN_140dffd00(a, self, DAT_1458e2998);
    if (self->unk00 == nullptr) {
        Out_140fe7b40 out;
        void* rax = FUN_140dffd80(a, &out);
        FUN_1402f7c20(self, rax);
        RefCounted_140fe7b40* rc = static_cast<RefCounted_140fe7b40*>(out.ptr);
        if (rc != nullptr) {
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_140fe7b40

// @f4 0x140fe7bb0
namespace f4m_140fe7bb0 {
class Actor;
class TESObjectREFR;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
class BSPathingCell;
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BGSInventoryList;
class ExtraDataList;
class NiAVObject;

// src: PC_PDB_2019 pointer layout for the two references.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

// src: modding community form type and form header.
enum FormType : uint8_t
{
    kActorReference = 0x41
};

class TESForm
{
public:
    virtual ~TESForm();

    const TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI reference interfaces.
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: modding community reference position and reference interfaces.
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner
{
public:
    BSSpinLock inventoryLock;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    TESObjectCELL* parentCell;
    NiPointer<NiAVObject> loadedRoot;
    TESObjectCELL* editorCell;
    NiAVObject* current3D;
    void* loadedData;
    NiPoint3 editorPosition;
    NiPoint3 editorRotation;
    TESBoundObject* baseObject;
    float scale;
    NiPoint3 rotation;
    NiPoint3 position;
};

// src: PC_PDB_2019 pathing request type and intrusive ownership.
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest() throw();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}

    void reset(T* object) throw()
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
        ptr = object;
    }

    explicit BSTSmartPointer(T* object) throw() : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    ~BSTSmartPointer() throw()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

private:
    T* ptr;
};

// src: RTTI and pathing location and filter members.
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() throw() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(uint8_t traversalFlags, float maxDeltaZ, float radius) throw();
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    uint8_t traversalFlags;
    float maxDeltaZ;
    float radius;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& filter) throw();

    NiPoint3 location;
    BSPathingCell* cell;
    const BSNavmeshInfo* navMeshInfo;
    uint16_t triangleIndex;
    bool hasValidTriangle;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& location, TESObjectREFR* reference) throw();
};

class Actor : public TESObjectREFR
{
public:
    uint8_t GetTraversalFlags() const throw();
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& request, BSPathingLocation& goal,
                      float radius, BSPathingAvoidNodeArray* avoidNodes, bool flag) throw();
};

class VATS
{
public:
    static bool IsValidGoalLocation(const TESObjectREFR* target, float& navmeshZ) throw();
};

class BGSDeferredPathHelper
{
public:
    bool BuildDeferredPath(Actor& actor, BSTSmartPointer<BSPathingRequest>& request, float timeout, bool defer) throw();
};

namespace VATSUtils
{
    bool SetupDeferredPath(const NiPointer<Actor>& aspVATSAttacker,
                           const NiPointer<TESObjectREFR>& aspVATSTarget, float afRadius);
}

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern Pathing* DAT_1458cd038;
extern BGSDeferredPathHelper DAT_145ad70e0;
extern bool DAT_145ad7020;
extern const float DAT_142c4b1c4;
extern const float DAT_142c54434;
extern const float DAT_142c48d60;
extern float DAT_1437b3008;
extern float DAT_1437b300c;
extern NiPoint3 DAT_145ad70f8;

void FUN_141b0f450(MemoryManager* manager, unsigned int* initFence) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
BSPathingRequest* FUN_14077b570(void* requestMemory) throw();

// src: PC_PDB_2019 0x140fe7bb0
bool VATSUtils::SetupDeferredPath(const NiPointer<Actor>& aspVATSAttacker,
                                 const NiPointer<TESObjectREFR>& aspVATSTarget, float afRadius)
{
    bool pathDeferred = false;
    float fnavmeshZ;
    if (VATS::IsValidGoalLocation(aspVATSTarget.get(), fnavmeshZ))
    {
        NiPoint3 targetPos;
        targetPos.x = aspVATSTarget->position.x;
        targetPos.y = aspVATSTarget->position.y;
        targetPos.z = fnavmeshZ;
        BSPathingLocation goalLocation = DAT_1458cd038->MakePathingLocation(targetPos, aspVATSTarget.get());

        TESObjectREFR* target = aspVATSTarget.get();
        Actor* targetActor = target->formType == kActorReference ? static_cast<Actor*>(target) : 0;
        if (targetActor)
        {
            FindTriangleForLocationTraversableFilter filter(
                targetActor->GetTraversalFlags(), DAT_142c54434, DAT_142c4b1c4);
            goalLocation.ResolveToClosestNavmeshAndTriangle(filter);
        }

        DAT_1437b3008 = afRadius;
        const NiPoint3& attackerPosition = aspVATSAttacker->position;
        DAT_145ad70f8.x = attackerPosition.x;
        DAT_145ad70f8.y = attackerPosition.y;
        DAT_145ad70f8.z = attackerPosition.z;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* requestMemory = FUN_141b0efd0(&DAT_1438cc980, 0x140, 0, false);
        BSTSmartPointer<BSPathingRequest> bsspRequest(requestMemory ? FUN_14077b570(requestMemory) : 0);
        aspVATSAttacker->BuildRequest(BSTSmartPointer<BSPathingRequest>(bsspRequest),
                                     goalLocation, DAT_1437b3008, 0, false);

        BSTSmartPointer<BSPathingRequest> deferredRequest(bsspRequest);
        if (DAT_145ad70e0.BuildDeferredPath(*aspVATSAttacker, deferredRequest, DAT_142c48d60, true))
        {
            pathDeferred = true;
            DAT_145ad7020 = pathDeferred;
            DAT_1437b300c = 0.0f;
        }
    }
    return pathDeferred;
}
}   // namespace f4m_140fe7bb0
