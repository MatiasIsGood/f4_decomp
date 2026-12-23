// src/f4staging/f4blk_142730000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142735430
namespace f4m_142735430 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a69258;
extern uint32_t DAT_145a69260;
extern uint8_t DAT_142bd23c0;

union ZeroView_142735430 {
    uint64_t all;
    uint32_t low;
};
extern ZeroView_142735430 DAT_145a69250;

void FUN_142936bcc(void*);
void FUN_1426f0fb0(void*, void*);
void* FUN_141b41fe0(void*);
int FUN_1426ed210(void*);
void FUN_1426ebfa0(void*);
void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(uint64_t*, void*, int);

struct Object_142735430 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual bool findOrCreate_142735430(void*, void*, bool, void**, bool) = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual bool register_142735430(void**, uint32_t, void*) = 0;
};

bool FUN_142735430(Object_142735430* self, void* arg2, void* arg3, uint32_t arg4, void* arg5)
{
    uint32_t flags = DAT_145a69260;
    if ((flags & 1) == 0) {
        flags |= 1;
        DAT_145a69250.all = 0;
        DAT_145a69250.low = 0;
        DAT_145a69258 = 0;
        DAT_145a69260 = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }

    FUN_1426f0fb0(arg5, &DAT_145a69250);

    void* slotRaw = 0;
    void* intermediate = FUN_141b41fe0(arg3);

    bool found = self->findOrCreate_142735430(arg2, intermediate, true, &slotRaw, false);
    void* slot = slotRaw;
    bool result = (found && slot != 0) ? self->register_142735430(&slotRaw, arg4, arg5) : false;
    slot = slotRaw;

    if (slot != 0 && FUN_1426ed210(slot) == 0) {
        FUN_1426ebfa0(slot);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, slot, 0);
    }

    return result;
}
}   // namespace f4m_142735430

// @f4 0x142735570
namespace f4m_142735570 {
// Interlocked reference counting, as used by the VM's objects.
extern "C" long _InterlockedIncrement(long volatile* value);
extern "C" long _InterlockedDecrement(long volatile* value);

// The C runtime's atexit; a one-time default value registers its destructor with it.
extern "C" int FUN_142936bcc(void (__cdecl* function)(void));

// Data and the exit callback that belong to that shared default value.
extern "C" char DAT_142bd23c0;
extern "C" uint32_t DAT_145a69260;

// Number of value slots the object's script type declares.
extern "C" uint32_t FUN_1426f4290(void* object);

// A 16-byte script value: an 8-byte type tag and an 8-byte payload holding an
// object, an array, a number or a string.  src: reasoned name (BSScript value)
struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };
    void* value;   // +0x08  the payload

    // An unset value.
    BSScriptVariable() : typeAndFlags(0), value(0) { type = 0; }
};

// The process-wide empty value the VM hands out when a lookup fails.
extern "C" BSScriptVariable DAT_145a69250;

// Copies one script value, with the reference counting its type needs.
extern "C" void FUN_1426f0fb0(BSScriptVariable* target, const BSScriptVariable* source);

// Header of a reference-counted VM object.  src: reasoned name (BSScript object)
struct BSScriptObject {
    void (__cdecl** vtable)(BSScriptObject*, int);   // +0x00  first slot deletes the object
    long refCount;                                   // +0x08
};

namespace BSScript {
namespace Internal {

// The script VM.  src: RTTI (BSScript::Internal::VirtualMachine)
class VirtualMachine {
public:
    bool FUN_142735570(BSScriptVariable** frame, uint32_t index, BSScriptVariable* result);
};

// Virtual function slot 37.  Copies the frame slot at `index` into `result`,
// or leaves `result` holding the shared empty value when the frame has no such
// slot.  The first frame slot holds the object the function runs on.  src: RTTI
bool VirtualMachine::FUN_142735570(BSScriptVariable** frame, uint32_t index, BSScriptVariable* result)
{
    // The shared empty value has a destructor, so it is built and registered
    // with the exit handler the first time any frame lookup needs it.
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.typeAndFlags = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142bd23c0));
    }

    FUN_1426f0fb0(result, &DAT_145a69250);

    bool found = false;
    BSScriptVariable* self = *frame;
    if (self != 0) {
        bool isObject = ((self->type >> 2) & 1) != 0;
        if (isObject) {
            BSScriptObject* object = static_cast<BSScriptObject*>(self->value);
            if (object != 0) {
                _InterlockedIncrement(&object->refCount);
                if (index < FUN_1426f4290(object)) {
                    // The first three frame slots are the frame's own bookkeeping.
                    uint64_t slot = static_cast<uint64_t>(index) + 3;
                    FUN_1426f0fb0(result, &(*frame)[slot]);
                    found = true;
                }
                if (_InterlockedDecrement(&object->refCount) == 0)
                    object->vtable[0](object, 1);
            }
        }
    }
    return found;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_142735570
