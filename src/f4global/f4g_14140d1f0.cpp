#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdlib.h>

namespace BSScript {
class Variable {
  public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
    Variable() {
        VarType.uData = 0;
        uiValue = 0;
        const TypeInfo::RawType none = TypeInfo::RawType(0);
        memcpy(&VarType.uData, &none, sizeof(none));
    }
};
} // namespace BSScript

extern const unsigned DAT_1438cce04;
typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
typedef BSPointerHandle<TESObjectREFR, UntypedHandle> ObjectHandle;

class ReferenceHandle : public ObjectHandle {
  public:
    ReferenceHandle() { iBits = DAT_1438cce04; }
    ReferenceHandle(const ObjectHandle &other) { iBits = other.iBits; }
};

// GetHandle uses the reference as its receiver and returns a typed handle through a second pointer.
class InventoryReference : public TESObjectREFR {
  public:
    ObjectHandle FUN_140411410();
};

namespace GameScript {
class FormOrInventoryObj {
  public:
    TESForm *pFormOrContainer;
    unsigned short usUniqueID;
    TESForm *GetForm() const;
    TESObjectREFR *GetContainer() const;
    unsigned short GetUniqueID() const;
};
} // namespace GameScript

extern BSScript::Variable DAT_145a69250;
extern unsigned DAT_145a69260;
extern void DAT_142bd23c0();
extern const char DAT_142da9138[36];
// PostErrorToLogger receives the machine first, then the message, stack ID and severity.
extern void FUN_141394560(const BSScript::IVirtualMachine *, const char (&)[36], unsigned,
                          BSScript::ErrorLogger::Severity);
class GameVM;
extern GameVM *DAT_1458d3308;

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    T *ptr;
    BSTSmartPointer(T *object) : ptr(object) {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
    }
    ~BSTSmartPointer() {
        T *const held = ptr;
        if (held) {
            long remaining = _InterlockedDecrement(reinterpret_cast<long *>(&held->uiRefCount));
            if (!remaining)
                delete held;
        }
    }
};

namespace GameScript {
class DelayFunctor : public BSIntrusiveRefCounted {
  public:
    virtual ~DelayFunctor();
    unsigned uiStackID;
    explicit DelayFunctor(unsigned stack) {
        unsigned &refs = uiRefCount;
        refs = 0;
        uiStackID = stack;
    }
};

namespace {
class RemoveItemFunctor : public DelayFunctor {
  public:
    BSTSmartPointer<BSScript::IVirtualMachine> vm;
    ObjectHandle sourceHandle;
    ObjectHandle targetHandle;
    unsigned formID;
    unsigned count;
    unsigned short uniqueID;
    bool silent;
    bool completed;
    static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
    RemoveItemFunctor(BSScript::IVirtualMachine *machine, unsigned stack, const ObjectHandle &source,
                      unsigned short unique, unsigned form, ObjectHandle target, int quantity, bool quietly)
        : DelayFunctor(stack), vm(machine) {
        sourceHandle = source;
        ObjectHandle &targetSlot = targetHandle;
        targetSlot = target;
        formID = form;
        count = quantity < 0 ? -1 : quantity;
        uniqueID = unique;
        silent = quietly;
        completed = false;
    }
};
} // namespace
} // namespace GameScript
class GameVM {
  public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor> &);
};

namespace GameScript {
namespace {
static inline unsigned FormID(const TESForm *form) {
    return form ? form->GetFormID() : 0;
}

// src: PC_PDB_2019 0x14140d1f0
bool latentMem_ObjectReference_RemoveItem(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                                          TESObjectREFR *apSelf, FormOrInventoryObj item, int count,
                                          bool silent, TESObjectREFR *destination) {
    TESForm *form = item.GetForm();
    TESObjectREFR *container = item.GetContainer();
    bool result = true;
    bool returnNone = true;
    if (!form && !container) {
        FUN_141394560(apVM, DAT_142da9138, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else if (!container || container == apSelf) {
        RemoveItemFunctor *functor = new RemoveItemFunctor(
            apVM, auiStackID, static_cast<InventoryReference *>(apSelf)->FUN_140411410(),
            item.GetUniqueID(), FormID(form),
            (destination ? ReferenceHandle(static_cast<InventoryReference *>(destination)->FUN_140411410())
                         : ReferenceHandle()),
            count, silent);
        result = DAT_1458d3308->QueuePostRenderCall(functor);
        returnNone = false;
    }
    if (returnNone) {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            new (&DAT_145a69250) BSScript::Variable;
            atexit(DAT_142bd23c0);
        }
        apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
    }
    return result;
}
} // namespace
} // namespace GameScript
