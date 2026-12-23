// src/f4staging/f4blk_140820000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <utility>

// @f4 0x1408263f0
namespace f4m_1408263f0 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1408263f0(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1408263f0

// @f4 0x140826420
namespace f4m_140826420 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140826420(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_140826420

// @f4 0x140826440
namespace f4m_140826440 {
struct Handle_140826440 {
    uint32_t value;                  
};

struct RefCounter_140826440 {
    virtual void unk00();
    virtual void Release();
    long refCount;                   
};

struct Reference_140826440 {
    uint8_t unk00[0x1a];             
    uint8_t kind;                    
    uint8_t unk1b[5];                
    RefCounter_140826440 counter;    
    uint8_t unk30[0xa0];             
    uint32_t x;                      
    uint32_t y;                      
    uint32_t z;                      
};

struct AVObject_140826440 {
    uint8_t unk00[0xb8];  
    uint32_t z;           
    float distance;       
    uint8_t unkc0[0x48];  
    uint8_t flag108;      
};

struct Vector3_140826440 {
    uint32_t x;  
    uint32_t y;  
    uint32_t z;  
};

struct ShapeCastResult_140826440 {
    uint8_t unk00[0x4c];  
    int32_t flags;        
};

struct World_140826440 {};
struct Camera_140826440 {};
struct Global_140826440 {
    uint8_t unk00[0x40];  
    uint32_t flag;        
};

extern Reference_140826440* DAT_1459d6fd0;
extern Global_140826440* DAT_1458e2a30;
extern Camera_140826440* DAT_1458ceb28;
extern float DAT_14374c578;

Reference_140826440* FUN_140408580(AVObject_140826440* av);
bool FUN_14124e7f0(Camera_140826440* camera, uint32_t value);
Handle_140826440* FUN_140411410(Reference_140826440* ref, Handle_140826440* out);
void FUN_140243ab0(Vector3_140826440* point, ShapeCastResult_140826440* result);
bool FUN_141d8d5e0(ShapeCastResult_140826440* result, World_140826440* world);

static inline void AddRef_140826440(Reference_140826440* ref)
{
    if (ref)
        _InterlockedIncrement(&ref->counter.refCount);
}

static inline void ReleaseRef_140826440(Reference_140826440* ref)
{
    RefCounter_140826440* counter = &ref->counter;
    if ((_InterlockedDecrement(&counter->refCount) & 0x3ff) == 0)
        counter->Release();
}

// src: PC_PDB_2019 0x140826440 (anonymous namespace)::IsValidCollision
bool IsValidCollision(ShapeCastResult_140826440* arShapeCastResult,
                   World_140826440* apWorld,
                   AVObject_140826440* apAv,
                   Handle_140826440* ahCameraTarget,
                   Handle_140826440* ahCameraTargetFurniture,
                   Reference_140826440** apClosestActor,
                   AVObject_140826440** apClosestActorAV,
                   Vector3_140826440* aClosestActorCollisionPt)
{
    int32_t type = arShapeCastResult->flags & 0x7f;
    bool valid = true;

    if (type != 0x11 && (!apAv || (apAv->flag108 & 1)))
        valid = false;
    else
    {
        switch (type)
        {
        case 5: case 8: case 0x13: case 0x14: case 0x19: case 0x1e:
        case 0x20: case 0x21: case 0x23:
            if (apAv)
            {
                Reference_140826440* ref = FUN_140408580(apAv);
                if (ref)
                {
                    AddRef_140826440(ref);
                    Reference_140826440* checkRef = (ref->kind == 0x41) ? ref : 0;
                    if (checkRef)
                    {
                        if (ref == DAT_1459d6fd0)
                        {
                            valid = false;
                        }
                        else
                        {
                            if (DAT_1458e2a30->flag == 1 || FUN_14124e7f0(DAT_1458ceb28, 12))
                            {
                                Handle_140826440 handle1;
                                Handle_140826440* found = FUN_140411410(ref, &handle1);
                                if (found->value == ahCameraTarget->value)
                                    valid = false;
                            }
                            if (type != 0x20)
                            {
                                if (*apClosestActor == 0)
                                {
                                    *apClosestActor = ref;
                                    *apClosestActorAV = apAv;
                                    if (!(DAT_14374c578 >= apAv->distance))
                                    {
                                        aClosestActorCollisionPt->x = ref->x;
                                        aClosestActorCollisionPt->y = ref->y;
                                        aClosestActorCollisionPt->z = ref->z;
                                        aClosestActorCollisionPt->z = apAv->z;
                                    }
                                    else
                                    {
                                        FUN_140243ab0(aClosestActorCollisionPt, arShapeCastResult);
                                    }
                                }
                                valid = false;
                            }
                        }
                    }
                    ReleaseRef_140826440(ref);
                }
            }
            break;

        case 1:
            if (apAv)
            {
                Reference_140826440* ref = FUN_140408580(apAv);
                if (ref)
                    AddRef_140826440(ref);
                if (FUN_14124e7f0(DAT_1458ceb28, 12))
                {
                    if (ref)
                    {
                        Handle_140826440 handle1;
                        Handle_140826440* found = FUN_140411410(ref, &handle1);
                        if (found->value == ahCameraTarget->value)
                            valid = false;
                    }
                }
                if (ref)
                {
                    Handle_140826440 handle2;
                    Handle_140826440* found = FUN_140411410(ref, &handle2);
                    if (found->value == ahCameraTargetFurniture->value)
                        valid = false;
                    ReleaseRef_140826440(ref);
                }
            }
            if (FUN_141d8d5e0(arShapeCastResult, apWorld))
                valid = false;
            break;

        default:
            break;
        }
    }

    return valid;
}
}   // namespace f4m_140826440

// @f4 0x1408266d0
namespace f4m_1408266d0 {
struct HandleRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;             // 0x08
};

struct Reference
{
    char unk00[0x20];
    HandleRefObject handleRef; // 0x20
};

extern uint32_t DAT_1438cce04;

struct ObjectHandle;
void FUN_14000a8a0(ObjectHandle* handle, Reference* reference);

// A handle to a reference: the invalid handle when the reference has no handle count yet.
struct ObjectHandle
{
    uint32_t value;

    ObjectHandle(Reference* reference)
    {
        if (reference && !(reference->handleRef.refCount & 0x3ff))
            value = DAT_1438cce04;
        else
            FUN_14000a8a0(this, reference);
    }
};

// Owning pointer to a reference: Release drops the handle count it holds.
struct ReferencePtr
{
    Reference* pointer;

    void Release()
    {
        if (pointer) {
            HandleRefObject* object = &pointer->handleRef;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
};

struct RefCounted
{
    virtual ~RefCounted();

    char unk08[0x08];
    long refCount;             // 0x10
    char unk14[0x0c];
    int type;                  // 0x20
    char unk24[0x15c];
    Reference* target;         // 0x180
};

struct Owner
{
    char unk00[0x28];
    RefCounted* current;       // 0x28
};

struct Controller
{
    char unk00[0x40];
    int mode;                  // 0x40
    char unk44[0x4c];
    Reference* fallback;       // 0x90
};

struct Selection
{
    char unk00[0x08];
    uint32_t handle;           // 0x08
};

extern Controller* DAT_1458e2a30;
extern Owner* DAT_1458ceb28;
extern Reference* DAT_145aa4388;

bool FUN_14124e7f0(Owner* owner, uint32_t kind);
void FUN_14124d2e0(Owner* owner, ReferencePtr* reference);
bool FUN_140fe2290(Controller* controller, Selection** selection);
void FUN_1402bfcd0(Selection* selection);
uint32_t* FUN_140e0f990(Reference* reference, uint32_t* handle);

// src: PC_PDB_2019 0x1408266d0
void FUN_1408266d0(ObjectHandle* targetHandle, uint32_t* playerHandle)
{
    bool controlled = DAT_1458e2a30->mode == 1;
    bool hasKind = FUN_14124e7f0(DAT_1458ceb28, 0xc);
    ReferencePtr reference;
    reference.pointer = 0;
    FUN_14124d2e0(DAT_1458ceb28, &reference);
    *targetHandle = ObjectHandle(reference.pointer);

    if (controlled) {
        Selection* selection = 0;
        if (FUN_140fe2290(DAT_1458e2a30, &selection))
            targetHandle->value = selection->handle;
        else
            *targetHandle = ObjectHandle(DAT_1458e2a30->fallback);
        if (!targetHandle->value)
            *targetHandle = ObjectHandle(DAT_145aa4388);
        FUN_1402bfcd0(selection);
    } else if (hasKind) {
        // Take a count on the current object, then build the handle from it.
        RefCounted* current = DAT_1458ceb28->current;
        RefCounted* object = DAT_1458ceb28->current;
        if (current)
            _InterlockedIncrement(&current->refCount);
        if (object) {
            if (object->type == 0xc)
                *targetHandle = ObjectHandle(object->target);
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    } else {
        uint32_t handle;
        *playerHandle = *FUN_140e0f990(DAT_145aa4388, &handle);
    }
    reference.Release();
}
}   // namespace f4m_1408266d0

// @f4 0x1408268f0
namespace f4m_1408268f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408268f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408268f0

// @f4 0x140826970
namespace f4m_140826970 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140826970(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140826970

// @f4 0x140826a00
namespace f4m_140826a00 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140826a00(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140826a00

// @f4 0x140826a20
namespace f4m_140826a20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140826a20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140826a20

// @f4 0x140826a70
namespace f4m_140826a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140826a70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140826a70

// @f4 0x140826ac0
namespace f4m_140826ac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140826ac0(ManagedObject* const& object)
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
}   // namespace f4m_140826ac0

// @f4 0x140826b60
namespace f4m_140826b60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140826b60(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140826b60

// @f4 0x140826ba0
namespace f4m_140826ba0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_140826ba0(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_140826ba0

// @f4 0x140826be0
namespace f4m_140826be0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140826be0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140826be0

// @f4 0x140826c10
namespace f4m_140826c10 {
struct EventKey
{
    uint16_t type;
    uint32_t id;
    void* source;
};

struct EventData
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

struct EventInfo
{
    EventKey key;
    EventData data;
    void* target;

    EventInfo(const EventKey& eventKey, const EventData& eventData, void* eventTarget)
    {
        key.type = eventKey.type;
        key.id = eventKey.id;
        key.source = eventKey.source;
        data.unk00 = eventData.unk00;
        data.unk08 = eventData.unk08;
        data.unk10 = eventData.unk10;
        data.unk18 = eventData.unk18;
        target = eventTarget;
    }
};

struct EventHandler
{
    virtual ~EventHandler();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool Handle(uint32_t kind, bool enabled, const EventInfo& current, const EventInfo& previous);
};

struct EventSender
{
    EventHandler* handler;
    EventKey key;
    void* unk18;
    void* target;

    bool FUN_140826c10(const EventData& data, void* otherTarget, const EventKey& otherKey, const EventData& otherData, bool disabled);
};

// Passes both event records to the handler; with no handler the event counts as handled.
bool EventSender::FUN_140826c10(const EventData& data, void* otherTarget, const EventKey& otherKey, const EventData& otherData, bool disabled)
{
    if (handler)
    {
        EventInfo current(key, data, target);
        EventInfo previous(otherKey, otherData, otherTarget);
        if (!handler->Handle(2, !disabled, current, previous))
            return false;
    }
    return true;
}
}   // namespace f4m_140826c10

// @f4 0x140826cf0
namespace f4m_140826cf0 {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class Type5_0;

struct Object
{
	Type5_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type5_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};



unsigned char FUN_140826cf0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned char auiArg5)
{
	Localm78 kLocalm78;
	Type5_0* v0 = apThis->p0;
	if (v0)
	{
	kLocalm78.u38 = (unsigned short)apThis->u8;
	kLocalm78.u3c = apThis->uc;
	kLocalm78.u40 = apThis->u10;
	kLocalm78.u48 = apArg1->u0;
	kLocalm78.u50 = apArg1->u8;
	kLocalm78.u58 = apArg1->u10;
	kLocalm78.u60 = apArg1->u18;
	kLocalm78.u68 = apThis->u20;
	kLocalm78.u0 = (unsigned short)apArg3->u0;
	kLocalm78.u4 = apArg3->u4;
	kLocalm78.u8 = apArg3->u8;
	kLocalm78.u10 = apArg4->u0;
	kLocalm78.u18 = apArg4->u8;
	kLocalm78.u20 = apArg4->u10;
	kLocalm78.u28 = apArg4->u18;
	kLocalm78.u30 = auiArg2;
	unsigned char r0 = v0->V5(4, !(unsigned char)auiArg5, &kLocalm78.u38, &kLocalm78);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_140826cf0

// @f4 0x140826dd0
namespace f4m_140826dd0 {
void FUN_14157cfe0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void FUN_140826dd0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    FUN_14157cfe0(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace f4m_140826dd0

// @f4 0x140826e20
namespace f4m_140826e20 {
void FUN_141522cc0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void FUN_140826e20(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    FUN_141522cc0(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace f4m_140826e20

// @f4 0x140826e70
namespace f4m_140826e70 {
void FUN_14165e570(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void FUN_140826e70(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    FUN_14165e570(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace f4m_140826e70

// @f4 0x140826ec0
namespace f4m_140826ec0 {
void FUN_1414e6ac0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void FUN_140826ec0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    FUN_1414e6ac0(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace f4m_140826ec0

// @f4 0x140826f10
namespace f4m_140826f10 {
void FUN_141542e30(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void FUN_140826f10(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    FUN_141542e30(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace f4m_140826f10

// @f4 0x140826f60
namespace f4m_140826f60 {
struct hkVector4_140826f60
{
    __m128 m_quad;
};

struct hkTransform_140826f60
{
    hkVector4_140826f60 m_col0;
    hkVector4_140826f60 m_col1;
    hkVector4_140826f60 m_col2;
    hkVector4_140826f60 m_translation;
};

struct QueryFilterData_140826f60
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140826f60 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140826f60 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140826f60 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_140825460(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140826f60* queryFilterData, void* targetShape, hkTransform_140826f60* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_140826f60(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140826f60* targetFilterData, void* queryInfo, const hkTransform_140826f60* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140826f60 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_140825460(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140826f60
