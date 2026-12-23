#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class BGSProjectile : public TESBoundObject {
public:
    ENUM_FORM_ID GetProjectileRefFormType();
};
class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned handle;
};
template<class T, class Handle = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) { handle = rhs.handle; }
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->ReleaseHandleRef(); }
    NiPointer& operator=(T* other) {
        if (ptr != other) {
            T* old = ptr;
            if (other) other->IncRefCount();
            ptr = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
};
class ExtraDataList {
public:
    TESActorBase* GetLevCreaOriginalBase() const;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceComponents[0x90];
    OBJ_REFR data;
    char loadedData[0x10];
    ExtraDataList* spExtraList;
    const TESObjectREFR* AsActor() const { return cFormType == 0x41 ? this : 0; }
    void SetRefPersists(bool);
    void SetObjectReference(TESBoundObject* object) {
        struct VTable {
            void* formAndReferenceMethods[170];
            void (*SetObjectReference)(TESObjectREFR*, TESBoundObject*);
        };
        (*reinterpret_cast<VTable**>(this))->SetObjectReference(this, object);
    }
    static void* operator new(size_t) throw();
    static BSPointerHandle<TESObjectREFR> CreateReference(unsigned char, bool);
};
class Explosion : public TESObjectREFR {
public:
    char explosionData[0x600-sizeof(TESObjectREFR)];
    Explosion();
};
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
extern TESForm* FUN_140152c90(unsigned);
extern const char DAT_142d37a60[]; // Missing bound object warning.
extern const char DAT_142d37ab0[]; // Invalid reference type warning.
extern void SaveGameWarning(const char*, ...);
class BGSSaveLoadGame {
public:
    void ClearForm(TESForm*);
};
extern BGSSaveLoadGame* DAT_145a73360;
extern void FUN_1401547a0(TESForm*, unsigned short, bool);
struct ReferenceInitialData {
    unsigned locationID;
    unsigned baseID;
    char placement[0x24];
    unsigned char flags;
};
class BGSSaveLoadInitialData {
public:
    static TESForm* CreateReference(unsigned aiFormID, ReferenceInitialData* apReferenceInitialData, TESForm* apPreExistingForm) throw();
};

// src: PC_PDB_2019 0x140cebd20
TESForm* BGSSaveLoadInitialData::CreateReference(unsigned aiFormID, ReferenceInitialData* apReferenceInitialData, TESForm* apPreExistingForm) throw()
{
    TESForm* form = apPreExistingForm ? apPreExistingForm : FUN_140152c90(aiFormID);
    TESBoundObject* bound = dynamic_cast<TESBoundObject*>(FUN_140152c90(apReferenceInitialData->baseID));
    if (!bound) {
        SaveGameWarning(DAT_142d37a60, apReferenceInitialData->baseID, aiFormID);
        return 0;
    }
    if (form) {
        const TESObjectREFR* ref = form->IsReference();
        if (!ref || (ref->data.pObjectReference != bound &&
            (!ref->AsActor() || ref->spExtraList->GetLevCreaOriginalBase() != bound))) {
            DAT_145a73360->ClearForm(form);
            form = 0;
        }
    }
    unsigned char flags = apReferenceInitialData->flags;
    if (!form) {
        NiPointer<TESObjectREFR> spref;
        unsigned refType = 0x40;
        switch (bound->cFormType) {
        case 0x2d: refType = 0x41; break;
        case 0x33: refType = static_cast<BGSProjectile*>(bound)->GetProjectileRefFormType(); break;
        case 0x34: refType = 0x49; break;
        case 0x5a:
            spref = new Explosion;
            ReferenceHandles::CreateHandle(spref.ptr);
            break;
        }
        if (flags & 4) refType = 0x1c;
        if (flags & 3) {
            if (!spref.ptr) {
                BSPointerHandle<TESObjectREFR> href = TESObjectREFR::CreateReference(static_cast<unsigned char>(refType), true);
                ReferenceHandles::GetSmartPointer(href, spref);
            }
            spref.ptr->SetObjectReference(bound);
            spref.ptr->SetFormID(aiFormID, true);
            form = spref.ptr;
        } else {
            SaveGameWarning(DAT_142d37ab0,
                            flags, aiFormID, apReferenceInitialData->baseID, apReferenceInitialData->locationID);
        }
    }
    if (form && (flags & 2)) {
        static_cast<TESObjectREFR*>(form)->SetRefPersists(true);
        FUN_1401547a0(form, 0x40, (flags & 8) != 0);
    }
    if (form) form->iFormFlags |= 0x200000;
    return form;
}
