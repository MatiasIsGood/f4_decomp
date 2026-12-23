// src/f4staging/f4blk_140d80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d8fbb0
namespace f4m_140d8fbb0 {
class TESObjectREFR;
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR*);
};

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {};
template<class T, class Policy> class BSPointerHandle {
    unsigned handle;
public:
    BSPointerHandle(const BSPointerHandle&);
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
namespace DeferredDeleter { void Add(const RefHandle&); }

struct ReferenceVTable {
    void* precedingMethods[132];
    void (*clearState)(TESObjectREFR*, void*);
    void* intermediateMethods[3];
    void (*detach)(TESObjectREFR*, void*, bool);
};
class TESObjectREFR {
public:
    ReferenceVTable* methods;
    char referenceState[0xb0];
    TESObjectCELL* parentCell;
    RefHandle GetHandle();
    void MarkAsPickedUp();
};
class Actor {
public:
    static void RemovePickedUpObjectFromWorld(TESObjectREFR* object, bool remove);
};
// src: PC_PDB_2019 0x140d8fbb0
void Actor::RemovePickedUpObjectFromWorld(TESObjectREFR* object, bool remove) {
    if (remove) {
        object->methods->clearState(object, 0);
        object->methods->detach(object, 0, true);
        if (object->parentCell)
            object->parentCell->RemoveReference(object);
        DeferredDeleter::Add(object->GetHandle());
    } else {
        object->MarkAsPickedUp();
    }
}
}   // namespace f4m_140d8fbb0
