// src/f4staging/f4blk_140390000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140396450
namespace f4m_140396450 {
class NiRefObject_140396450 {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

template <class T>
struct NiPointer_140396450 {
    ~NiPointer_140396450()
    {
        T* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            const long count = _InterlockedDecrement(&old->refCount);
            if (count == 0) {
                old->DeleteThis();
            }
        }
    }

    T* ptr;
};

class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    uint8_t unk08[0x38];
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstanceForm();

    NiPointer_140396450<NiRefObject_140396450> form;   // +0x40
};

extern BSSpinLock DAT_1459d66d8;
extern ImageSpaceModifierInstanceForm* DAT_1459d66c0;
extern ImageSpaceModifierInstanceForm* DAT_1459d66c8;

// src: RTTI (vtable ??_7ImageSpaceModifierInstanceForm@@6B@)
// Drops the form and forgets this instance in the two current-instance slots, under the instance lock.
ImageSpaceModifierInstanceForm::~ImageSpaceModifierInstanceForm()
{
    BSAutoLock<BSSpinLock> guard(DAT_1459d66d8);
    form.Reset();
    if (DAT_1459d66c0 == this) {
        DAT_1459d66c0 = 0;
    }
    if (DAT_1459d66c8 == this) {
        DAT_1459d66c8 = 0;
    }
}
}   // namespace f4m_140396450

// @f4 0x140396840
namespace f4m_140396840 {
class MemoryManager;
extern void FUN_141b0f450(char*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
static inline void* Allocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
}
class NiAVObject;
class TESImageSpaceModifier;
class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    long refCount;
    char instanceData[0x1c];
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { unsigned count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    static void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);
    TESImageSpaceModifier *pImageSpaceMod, *pLastImageSpaceMod;
    float fLastStrength;
    NiAVObject* spLastTarget;
    float fTransitionTime;
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140396840
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::Trigger(
        TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceForm* instance = 0;
    if (apMod) {
        instance = new ImageSpaceModifierInstanceForm(apMod, afStrength, apTarget);
        if (instance) {
            InstanceList entry = {instance, 0};
            InstanceList* tail = &DAT_145aa4288->modifiers;
            while (tail->m_pkNext) tail = tail->m_pkNext;
            if (tail->m_item.ptr)
                tail->m_pkNext = new InstanceNode(entry);
            else
                tail->m_item = entry.m_item;
        }
    }
    return instance;
}
}   // namespace f4m_140396840

// @f4 0x140396a70
namespace f4m_140396a70 {
class MemoryManager;
extern void FUN_141b0f450(char*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
static __forceinline void* Allocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
}
class NiAVObject;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual ImageSpaceModifierInstanceForm* GetInstanceForm();
    long refCount;
    char instanceData[0x1c];
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { unsigned count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    static __forceinline void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);
    TESImageSpaceModifier *pImageSpaceMod, *pLastImageSpaceMod;
    float fLastStrength;
    NiAVObject* spLastTarget;
    float fTransitionTime;
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier*, float, NiAVObject*);
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static __forceinline void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* DAT_145aa4288;

static __forceinline bool IsActive(TESImageSpaceModifier* apMod) {
    for (InstanceList* node = &DAT_145aa4288->modifiers; node; node = node->m_pkNext) {
        ImageSpaceModifierInstance* existing = node->m_item.ptr;
        if (existing && existing->GetInstanceForm() && existing->GetInstanceForm()->pImageSpaceMod == apMod)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 0x140396a70
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::TriggerIfNotActive(
        TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceForm* instance = 0;
    if (apMod && !IsActive(apMod)) {
        instance = new ImageSpaceModifierInstanceForm(apMod, afStrength, apTarget);
        if (instance) {
            InstanceList entry = {instance, 0};
            InstanceList* tail = &DAT_145aa4288->modifiers;
            while (tail->m_pkNext) tail = tail->m_pkNext;
            if (tail->m_item.ptr)
                tail->m_pkNext = new InstanceNode(entry);
            else
                tail->m_item = entry.m_item;
        }
    }
    return instance;
}
}   // namespace f4m_140396a70
