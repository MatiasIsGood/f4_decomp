// src/f4staging/f4blk_140c70000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x140c7e320
namespace f4m_140c7e320 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

struct LookupResult {
    __forceinline ~LookupResult() {
        RefCounted* current = owner;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    uint64_t value;
    RefCounted* owner;
};

struct Process;
struct ActorHandle;
Process* FUN_140e11710(ActorHandle* actor);
uint32_t* FUN_1403fe540(ActorHandle* actor, uint32_t* handle, Process* process);
LookupResult* FUN_140dffd00(ActorHandle* actor, LookupResult* result, uint32_t id);

// Looks up the actor's current target value.
uint64_t FUN_140c7e320(ActorHandle* actor, void* unused) {
    uint32_t handle;
    uint32_t id = *FUN_1403fe540(actor, &handle, FUN_140e11710(actor));
    LookupResult result;
    return FUN_140dffd00(actor, &result, id)->value;
}
}   // namespace f4m_140c7e320

// @f4 0x140c7ec80
namespace f4m_140c7ec80 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142d31bd8[];struct EffectItem{void* FUN_14006d350();};
struct Base_FUN_140c4e360{void** vtable;char fields[0x90];Base_FUN_140c4e360(void*,void*,EffectItem*);};
struct Object:Base_FUN_140c4e360{void* item;void* extra;Object(void* a,void*b,EffectItem*c):Base_FUN_140c4e360(a,b,c){vtable=DAT_142d31bd8;item=c->FUN_14006d350();extra=0;}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}};
Object* FUN_140c7ec80(void*a,void*b,EffectItem*c){Context context(0x5c);return new Object(a,b,c);}
}   // namespace f4m_140c7ec80
