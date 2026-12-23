// src/f4staging/f4blk_140c70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"

// @f4 0x140c76270
namespace f4m_140c76270 {
// src: modding community (NiRefObject-style reference count at +8; slot 0 the scalar deleting destructor)
class ModelReferenceNode {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0 (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (an NiPointer to a node, released by hand)
struct ModelReferenceNodePointer {
    ModelReferenceNode* object;

    void Release() throw()
    {
        ModelReferenceNode* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: reasoned layout from this function: the model's interface at +0x48 (slot 4 fills the node)
class ModelReferenceInterface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual bool v04(ModelReferenceNodePointer* node);
};

// src: reasoned layout from this function: the model the effect refers to
struct ModelReferenceModel {
    uint8_t unk00[0x48];
    ModelReferenceInterface node;   // 48
};

class ModelReferenceEffectBase;
ModelReferenceModel* FUN_140c7c130(ModelReferenceEffectBase* effect) throw();               // the effect's model
void FUN_141608a80(ModelReferenceNode* node, void** first, bool flag) throw();              // applies the first value
void FUN_141608ce0(ModelReferenceNode* node, void** second) throw();                        // applies the second value

// src: RTTI (slot 13 of ModelReferenceEffect's vtable for its base at +0x48); the function's name is not known. Gets
// the model's node and applies each value that is set to it.
void FUN_140c76270(void* base, void** first, void** second)
{
    ModelReferenceNodePointer node;
    node.object = 0;
    ModelReferenceModel* model = FUN_140c7c130(reinterpret_cast<ModelReferenceEffectBase*>(reinterpret_cast<char*>(base) - 0x48));
    if (model && model->node.v04(&node)) {
        if (*first) {
            FUN_141608a80(node.object, first, true);
        }
        if (*second) {
            FUN_141608ce0(node.object, second);
        }
    }
    node.Release();
}
}   // namespace f4m_140c76270

// @f4 0x140c76440
namespace f4m_140c76440 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x24];
    unsigned char m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ac90(void*, void*);
void* FUN_1404338f0(void*, void*);

bool FUN_140c76440(Object2* apArg1, Object* apArg2)
{
    Object4* tmp;
    int tmp2;
    if (apArg2->m0 != 0)
    {
        void* value;
        if (((uint8_t*)apArg1 - 0x48) != 0)
        {
            value = &((Object2*)((uint8_t*)apArg1 - 0x10))->m28;
        }
        else
        {
            value = 0;
        }
        FUN_1404338f0(&apArg2->m0->m68, value);
        tmp2 = ((Object2*)((uint8_t*)apArg1 - 0x10))->m0;
        tmp = 0;
        FUN_14000ac90(&tmp2, &tmp);
        void* value10 = tmp;
        if (tmp != 0)
        {
            Object5* value5 = (Object5*)tmp;
            FUN_1404338f0(&apArg2->m0->m68, &tmp->m38);
            Object6* sub = (Object6*)&value5->m20;
            long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result4 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
            value10 = value5;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140c76440

// @f4 0x140c764f0
namespace f4m_140c764f0 {
struct LoadBuffer140c764f0 {
    void** vtbl;                      
    uint8_t unk08[0x20];              
};

struct SubObject140c764f0 {
    uint8_t unk00[0x28];              
};

struct StreamObject140c764f0 {
    void** vtbl;                      
    LoadBuffer140c764f0* buffer;      
};

struct Locals140c764f0 {
    StreamObject140c764f0 stream;     
    LoadBuffer140c764f0 buffer;       
    SubObject140c764f0 sub;           
};

struct Owner140c764f0 {
    uint8_t unk00[0x48];              
    void* stream;                     
    uint8_t unk50[0x60];              
    void* buffer;                     
    uint8_t unkb8[0x10];              
    void* fallback;                   
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern float DAT_142c4b1f0;
extern void* DAT_142c56c68[];
extern void* DAT_142c897f8[];
}

void FUN_141b0f450(void* allocator, void* state);
void FUN_140d069a0(LoadBuffer140c764f0* buffer);
void FUN_140d06340(SubObject140c764f0* sub);
void FUN_140d077f0(void** slot, LoadBuffer140c764f0* buffer, int flags);
bool FUN_14081d120(void* stream, StreamObject140c764f0* source);
void* FUN_141c0f840(void* handle);
void FUN_1403f2f60(void* obj, LoadBuffer140c764f0* buffer, float value);
void FUN_140f8f910(StreamObject140c764f0* stream);
void FUN_140d069d0(LoadBuffer140c764f0* buffer);

void FUN_140c764f0(Owner140c764f0* owner)
{
    void** bufferSlot = &owner->buffer;

    if (*bufferSlot != 0) {
        Locals140c764f0 locals;
        FUN_140d069a0(&locals.buffer);
        FUN_140d06340(&locals.sub);
        locals.buffer.vtbl = DAT_142c56c68;
        FUN_140d077f0(bufferSlot, &locals.buffer, 0);

        locals.stream.vtbl = DAT_142c897f8;
        locals.stream.buffer = &locals.buffer;
        if (!FUN_14081d120(&owner->stream, &locals.stream)) {
            void* obj = FUN_141c0f840(owner->fallback);
            if (obj != 0)
                FUN_1403f2f60(obj, &locals.buffer, DAT_142c4b1f0);
        }

        FUN_140f8f910(&locals.stream);
        FUN_140d069d0(&locals.buffer);
    }

    void* oldBuffer = *bufferSlot;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(oldBuffer, false);
    *bufferSlot = 0;
}
}   // namespace f4m_140c764f0

// @f4 0x140c76600
namespace f4m_140c76600 {
uint8_t FUN_140c75c20();
void FUN_140c764f0(char*);
void FUN_140821ab0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c76600(char* arg0)
{
    uint8_t result1 = FUN_140c75c20();
    if (result1 != 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) |= 0x1;
    } else {
        *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) &= 0xFFFFFFFE;
    }
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xD0));
    if ((value2 & 1) == 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[64](arg0);
    }
    FUN_140c764f0(arg0);
    FUN_140821ab0((arg0 + 0x48));
    *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) |= 0x10;
}
}   // namespace f4m_140c76600

// @f4 0x140c76670
namespace f4m_140c76670 {
struct Manager_140c76670
{
    char pad000[0x200];
    char registry[0x8];         // 0x200
};

extern Manager_140c76670* DAT_1438ccfd0;

void FUN_140006a20(void* registry, void* object, uint32_t id);

// Registers the object under the id with the manager's registry; always returns false.
bool FUN_140c76670(const uint32_t* id, void** object)
{
    if (*object)
        FUN_140006a20(DAT_1438ccfd0->registry, *object, *id);
    return false;
}
}   // namespace f4m_140c76670

// @f4 0x140c766f0
namespace f4m_140c766f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c766f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c766f0

// @f4 0x140c76770
namespace f4m_140c76770 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c76770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c76770

// @f4 0x140c76800
namespace f4m_140c76800 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c76800 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c76800 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c76800* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c76800* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c76800(void* context, Entry140c76800** item)
{
    EntryManager140c76800* manager = DAT_1438ccfd0;
    Entry140c76800* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c76800

// @f4 0x140c76850
namespace f4m_140c76850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c76850(ManagedObject* const& object)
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
}   // namespace f4m_140c76850

// @f4 0x140c768d0
namespace f4m_140c768d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c768d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c768d0

// @f4 0x140c768f0
namespace f4m_140c768f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c768f0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c768f0

// @f4 0x140c76920
namespace f4m_140c76920 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c76920 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c76920 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c76920* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c76920* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c76920(void* context, Entry140c76920** item)
{
    EntryManager140c76920* manager = DAT_1458cd0a0;
    Entry140c76920* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c76920

// @f4 0x140c76970
namespace f4m_140c76970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c76970(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c76970

// @f4 0x140c76a10
namespace f4m_140c76a10 {
struct Node_140c76a10;
struct Object_140c76a10;

struct Vtable_140c76a10 {
    void* unk00;                                    
    void* unk08;                                    
    void* unk10;                                    
    void* unk18;                                    
    Node_140c76a10* (*unk20)(Object_140c76a10*);   
};

struct Object_140c76a10 {
    Vtable_140c76a10* vtable;       
    uint8_t unk08[0xb4];            
    float unkbc;                    
    uint8_t unkc0[0x48];            
    uint64_t unk108;                
};

struct Node_140c76a10 {
    uint8_t unk00[0x128];           
    Object_140c76a10** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int FUN_140c76a10(Object_140c76a10* object, void* visitor)
{
    int result = 0;
    if (object) {
        object->unk108 |= 0x800;
        Vtable_140c76a10* vtable = (&object->vtable)[0];
        object->unkbc = 1.0f;
        Node_140c76a10* node = vtable->unk20(object);
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140c76a10* child = node->children[i];
                result = FUN_140c76a10(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140c76a10

// @f4 0x140c76ae0
namespace f4m_140c76ae0 {
void FUN_14072e470(uint8_t kind, void* object);
extern char DAT_142d30a20[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d30a20, then registers the object with
// FUN_14072e470 under kind 9).
void** FUN_140c76ae0(void** object)
{
    object[0] = DAT_142d30a20;
    FUN_14072e470(9, object);
    return object;
}
}   // namespace f4m_140c76ae0

// @f4 0x140c76b10
namespace f4m_140c76b10 {
uint64_t FUN_14072e4d0(uint8_t);

extern unsigned char DAT_142d30a20[];
extern unsigned char DAT_142c5afb8[];

uint64_t FUN_140c76b10(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d30a20);
    FUN_14072e4d0(9);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140c76b10

// @f4 0x140c76b68
namespace f4m_140c76b68 {
class TESObjectCELL;
class TESObjectREFR;
class ReferenceEffectController;

// src: modding community, temporary effect base layout
class BSTempEffect : public NiRefObject
{
public:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    uint32_t effectID;
};

// src: PC_PDB_2019 0x140c76b68
class ReferenceEffect : public BSTempEffect
{
public:
    ReferenceEffect();
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};

static_assert(sizeof(ReferenceEffect) == 72, "ReferenceEffect size");

// src: RTTI
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    SimpleAnimationGraphManagerHolder();
};

// src: RTTI ModelReferenceEffect
class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder
{
public:
    ModelReferenceEffect();
    virtual ~ModelReferenceEffect();
};

// Construction emits the secondary destructor thunk for the graph holder.
ModelReferenceEffect::ModelReferenceEffect()
{
}
}   // namespace f4m_140c76b68

// @f4 0x140c76b74
namespace f4m_140c76b74 {
struct ModelReferenceEffectPrimaryBase_140c76b74 {
    virtual ~ModelReferenceEffectPrimaryBase_140c76b74();
    char pad[0x58];
};

struct ModelReferenceEffectSecondaryBase_140c76b74 {
    virtual ~ModelReferenceEffectSecondaryBase_140c76b74();
};

class ModelReferenceEffect : public ModelReferenceEffectPrimaryBase_140c76b74, public ModelReferenceEffectSecondaryBase_140c76b74 {
public:
    // src: RTTI 0x140c76b74
    virtual ~ModelReferenceEffect();
};


template <class T>
void InstantiateVtable_140c76b74() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c76b74<ModelReferenceEffect>();
}   // namespace f4m_140c76b74

// @f4 0x140c76b80
namespace f4m_140c76b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d30a20[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072e4d0(unsigned char, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140c76b80(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d30a20;
    FUN_14072e4d0(9, apArg2);
    apArg1->m0 = DAT_142c5afb8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c76b80

// @f4 0x140c76bf0
namespace f4m_140c76bf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ModelReferenceEffect;

void FUN_140c74a20(ModelReferenceEffect* object);  // ModelReferenceEffect's destructor

// src: RTTI (slot 0 of ModelReferenceEffect's vtable, .?AVModelReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModelReferenceEffect* object, unsigned int flags)
{
    FUN_140c74a20(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c76bf0

// @f4 0x140c76c50
namespace f4m_140c76c50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_140c74890(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_140c76c50()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 216, 0, 0);
    if (result != 0) {
        FUN_140c74890(result);
    }
}
}   // namespace f4m_140c76c50

// @f4 0x140c76cb0
namespace f4m_140c76cb0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c76cb0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[22](value1);
    }
    return true;
}
}   // namespace f4m_140c76cb0

// @f4 0x140c76cd0
namespace f4m_140c76cd0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c76cd0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[14](value1);
    }
    return true;
}
}   // namespace f4m_140c76cd0

// @f4 0x140c76cf0
namespace f4m_140c76cf0 {
struct NiRTTI;
extern const NiRTTI DAT_145a6aab0;

class ModelReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ModelReferenceEffect::GetRTTI() const
{
    return &DAT_145a6aab0;
}
}   // namespace f4m_140c76cf0

// @f4 0x140c76d00
namespace f4m_140c76d00 {
class ModelReferenceEffect;

unsigned int FUN_140c76d00(const ModelReferenceEffect*)
{
    return 0x9u;
}
}   // namespace f4m_140c76d00

// @f4 0x140c76d10
namespace f4m_140c76d10 {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtD0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[52] & mask) != 0;
}
}   // namespace f4m_140c76d10

// @f4 0x140c76d20
namespace f4m_140c76d20 {
extern char DAT_1458d5150;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c76d20() const;
};

const void* BGSProcedureRangeExecState::FUN_140c76d20() const
{
    return &DAT_1458d5150;
}
}   // namespace f4m_140c76d20

// @f4 0x140c76d30
namespace f4m_140c76d30 {
extern char DAT_1458d5158;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c76d30() const;
};

const void* BGSProcedureRangeExecState::FUN_140c76d30() const
{
    return &DAT_1458d5158;
}
}   // namespace f4m_140c76d30

// @f4 0x140c76d40
namespace f4m_140c76d40 {
// FUN_140c76d40: returns the 32-bit handle at +0x38 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140c76d40 {
    Handle_140c76d40(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140c76d40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t handle;  // 38

    Handle_140c76d40 FUN_140c76d40();
};

Handle_140c76d40 Object_140c76d40::FUN_140c76d40()
{
    return Handle_140c76d40(handle);
}
}   // namespace f4m_140c76d40

// @f4 0x140c76d50
namespace f4m_140c76d50 {
// An object with 32-bit flags at +0xc8.  src: reasoned name
struct Flags {
    char unknown000[0xc8];
    uint32_t bits;

    void FUN_140c76d50(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_140c76d50(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_140c76d50

// @f4 0x140c76d70
namespace f4m_140c76d70 {
// An object with 32-bit flags at +0xd0.  src: reasoned name
struct Flags {
    char unknown000[0xd0];
    uint32_t bits;

    void FUN_140c76d70(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_140c76d70(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_140c76d70

// @f4 0x140c76d90
namespace f4m_140c76d90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c76d90(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c76d90

// @f4 0x140c76db0
namespace f4m_140c76db0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c76db0(void **item);
};

bool HolderStub::FUN_140c76db0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c76db0

// @f4 0x140c76df0
namespace f4m_140c76df0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140c8a820(ConstructedObject* object);

extern const char DAT_142d30a78;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140c76df0(ConstructedObject* object)
{
    FUN_140c8a820(object);
    object->vtable = &DAT_142d30a78;
    return object;
}
}   // namespace f4m_140c76df0

// @f4 0x140c76e20
namespace f4m_140c76e20 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d30a78[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c8a820(void* mem, void* a, void* b, void* c);
}

struct _140c76e20_Tls {
    uint32_t prev;
    _140c76e20_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c76e20_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c76e20_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c76e20(void* a, void* b, void* c) {
    _140c76e20_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c76e20_Obj* obj = (_140c76e20_Obj*)FUN_141b0efd0(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        FUN_140c8a820(obj, a, b, c);
        obj->vtbl = DAT_142d30a78;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c76e20

// @f4 0x140c76ef0
namespace f4m_140c76ef0 {
void FUN_140c8aee0();

void FUN_140c76ef0(void)
{
    FUN_140c8aee0();
    return;
}
}   // namespace f4m_140c76ef0

// @f4 0x140c76f00
namespace f4m_140c76f00 {
struct Target_140c76f00;

struct Provider_140c76f00
{
    virtual void unk00();
    virtual void unk01();
    virtual Target_140c76f00* GetTarget(); // slot 2
};

struct Object_140c76f00
{
    Target_140c76f00* FUN_140c76f00();
    void              FUN_140c8ade0(); // refreshes the state

    uint8_t             unk00[0x58];
    Provider_140c76f00* provider; // 0x58
    uint8_t             unk60[0x20];
    float               scale;    // 0x80
};

// Resets the scale, refreshes, and returns the provider's target.
Target_140c76f00* Object_140c76f00::FUN_140c76f00()
{
    scale = 1.0f;
    FUN_140c8ade0();
    if (provider->GetTarget())
    {
        return provider->GetTarget();
    }
    return NULL;
}
}   // namespace f4m_140c76f00

// @f4 0x140c76f50
namespace f4m_140c76f50 {
void FUN_140c8b0d0();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c76f50(char* arg0)
{
    FUN_140c8b0d0();
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
    char* value3 = *reinterpret_cast<char**>(value2);
    char* result4 = (*reinterpret_cast<char* (***)(char*)>(value2))[2](value2);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x58));
        char* value6 = *reinterpret_cast<char**>(value5);
        (*reinterpret_cast<void (***)(char*)>(value5))[2](value5);
    }
}
}   // namespace f4m_140c76f50

// @f4 0x140c76fa0
namespace f4m_140c76fa0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c76fa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c76fa0
