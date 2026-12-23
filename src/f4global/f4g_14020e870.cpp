#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
template<class T, class U> struct BSTTuple;
template<class T, class A> class BSTArray;

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};
template<class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Storage {};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {};
template<class Interface> class BSPointerHandleSmartPointer;
class ActorValueInfo;
class Projectile;
class BGSKeyword;
class TESBoundObject : public TESForm {};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
struct TESObjectREFRMethods {
    void* formAndReferenceMethods[181];
    const Projectile* (*IsProjectile)(const TESObjectREFR*);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char eventSinks[0x58 - 0x30];
    ActorValueOwner actorValues;
    char referenceData[0xe0 - 0x60];
    TESBoundObject* objectReference;
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    void SetLinkedRef(TESObjectREFR*, BGSKeyword*) throw();
    TESBoundObject* GetOriginalObjectReference() const throw();
    const Projectile* IsProjectile() const {
        return (*reinterpret_cast<const TESObjectREFRMethods* const*>(this))->IsProjectile(this);
    }
};
extern BGSKeyword* DAT_1458df790;
extern ActorValueInfo* DAT_1458dfd58;

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm*) throw();
};

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned) throw(); }

extern bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>&, TESObjectREFR*&) throw();

struct FormEntry {
    unsigned formID;
    FormEntry* next;
};
extern unsigned DAT_1436dbd84, DAT_1436dbdb4;
extern FormEntry *DAT_1436dbda0, *DAT_1436dbd90, *DAT_1436dbdd0, *DAT_1436dbdc0;
static inline bool ContainsForm(unsigned id, FormEntry* const& entries, const unsigned& capacity, FormEntry* const& sentinel) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    if (entries) {
        FormEntry* entry = entries + ((capacity - 1) & crc);
        if (entry && entry->next) {
            do {
                if (entry->formID == id) return true;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return false;
}
template<> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > {
public:
    TESObjectREFR* ptr;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& handle) throw() : ptr(0) { FUN_14000ac90(handle, ptr); }
    ~BSPointerHandleSmartPointer() throw() { if (ptr) ptr->DecRef(); }
};
namespace Workshop {
struct ContextData;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ChildPointer;
bool ItemHasScrapComponents(const TESObjectREFR&) throw();
void QueueDropUnsupportedItem(TESObjectREFR&) throw();
void DeleteWorkshopItem(TESObjectREFR*);
void DestroyItem(const ContextData&, ChildPointer&, bool, bool, bool) throw();
void ScrapReference(const ContextData&, ChildPointer&, BSTArray<BSTTuple<TESBoundObject*, unsigned>, BSTArrayHeapAllocator>*) throw();

// src: PC_PDB_2019 0x14020e870
void HandleUnsupportedItem(const ContextData& arContext, TESObjectREFR& arChild) {
    if (DAT_1458df790) arChild.SetLinkedRef(0, DAT_1458df790);
    bool ordinaryItem = !arChild.IsProjectile();
    if (TESContainer::ContainerCanHoldForm(arChild.objectReference) && ordinaryItem) return;
    TESObjectREFR* actor = arChild.cFormType == 0x41 ? &arChild : 0;
    unsigned id = (actor ? arChild.GetOriginalObjectReference() : arChild.objectReference)->iFormID;
    if (ContainsForm(id, DAT_1436dbda0, DAT_1436dbd84, DAT_1436dbd90)) {
        ChildPointer spchild(arChild.GetHandle());
        ScrapReference(arContext, spchild, 0);
    } else if (DAT_1458dfd58 && arChild.actorValues.GetActorValue(*DAT_1458dfd58) != 0.0f) {
        ChildPointer spchild(arChild.GetHandle());
        DestroyItem(arContext, spchild, true, false, true);
    } else if (ContainsForm(id, DAT_1436dbdd0, DAT_1436dbdb4, DAT_1436dbdc0) || ItemHasScrapComponents(arChild)) {
        QueueDropUnsupportedItem(arChild);
    } else {
        DeleteWorkshopItem(&arChild);
    }
}
}
