// src/f4staging/f4blk_1403f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403f9030
namespace f4m_1403f9030 {
// src: PC_PDB_2019 (NiRefObject / NiPointer / REFR_LIGHT layouts)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class NiAVObject;
class NiLight : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p) {
            long r = _InterlockedDecrement(&p->m_uiRefCount);
            if (!r)
                p->DeleteThis();
        }
    }
    NiPointer& operator=(T* p) throw()
    {
        if (m_pObject != p) {
            T* old = m_pObject;
            m_pObject = p;
            if (old) {
                long r = _InterlockedDecrement(&old->m_uiRefCount);
                if (!r)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
};

// src: PC_PDB_2019 (REFR_LIGHT)
struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<NiRefObject> spOwner;
    unsigned char pad[8];
};

// src: PC_PDB_2019 0x14008fe20 / 0x14008ae40 / 0x140094820 / 0x140094810
class ExtraDataList {
public:
    bool GetSpellEffectLight(REFR_LIGHT& arLight) const throw();
    bool GetLight(REFR_LIGHT& arLight) const throw();
    void RemoveSpellEffectLightPtr() throw();
    void RemoveLightPtr() throw();
};

// src: PC_PDB_2019 0x142809820
namespace BSPreCulledObjects {
void RemoveVisibilityCallBackForObj(NiAVObject* apObject) throw();
}
// src: PC_PDB_2019 0x1427af590
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject* apObject) throw();
};
}
// src: PC_PDB_2019 0x14280fd90
class ShadowSceneNode {
public:
    void RemoveLight(NiLight* apLight) throw();
};
// src: PC_PDB_2019 0x1404233e0
struct RemoveLightVisitor { bool bRemove; };
void FUN_1404233e0(NiAVObject* apRoot, const RemoveLightVisitor& arVisitor) throw();

extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern ShadowSceneNode* DAT_146721b70;

// src: PC_PDB_2019 (TESObjectREFR).  Virtual slots this unit does not call are placeholders.
class TESObjectREFR {
public:
    virtual void VF000(); virtual void VF008(); virtual void VF010(); virtual void VF018();
    virtual void VF020(); virtual void VF028(); virtual void VF030(); virtual void VF038();
    virtual void VF040(); virtual void VF048(); virtual void VF050(); virtual void VF058();
    virtual void VF060(); virtual void VF068(); virtual void VF070(); virtual void VF078();
    virtual void VF080(); virtual void VF088(); virtual void VF090(); virtual void VF098();
    virtual void VF0A0(); virtual void VF0A8(); virtual void VF0B0(); virtual void VF0B8();
    virtual void VF0C0(); virtual void VF0C8(); virtual void VF0D0(); virtual void VF0D8();
    virtual void VF0E0(); virtual void VF0E8(); virtual void VF0F0(); virtual void VF0F8();
    virtual void VF100(); virtual void VF108(); virtual void VF110(); virtual void VF118();
    virtual void VF120(); virtual void VF128(); virtual void VF130(); virtual void VF138();
    virtual void VF140(); virtual void VF148(); virtual void VF150(); virtual void VF158();
    virtual void VF160(); virtual void VF168(); virtual void VF170(); virtual void VF178();
    virtual void VF180(); virtual void VF188(); virtual void VF190(); virtual void VF198();
    virtual void VF1A0(); virtual void VF1A8(); virtual void VF1B0(); virtual void VF1B8();
    virtual void VF1C0(); virtual void VF1C8(); virtual void VF1D0(); virtual void VF1D8();
    virtual void VF1E0(); virtual void VF1E8(); virtual void VF1F0(); virtual void VF1F8();
    virtual void VF200(); virtual void VF208(); virtual void VF210(); virtual void VF218();
    virtual void VF220(); virtual void VF228(); virtual void VF230(); virtual void VF238();
    virtual void VF240(); virtual void VF248(); virtual void VF250(); virtual void VF258();
    virtual void VF260(); virtual void VF268(); virtual void VF270(); virtual void VF278();
    virtual void VF280(); virtual void VF288(); virtual void VF290(); virtual void VF298();
    virtual void VF2A0(); virtual void VF2A8(); virtual void VF2B0(); virtual void VF2B8();
    virtual void VF2C0(); virtual void VF2C8(); virtual void VF2D0(); virtual void VF2D8();
    virtual void VF2E0(); virtual void VF2E8(); virtual void VF2F0(); virtual void VF2F8();
    virtual void VF300(); virtual void VF308(); virtual void VF310(); virtual void VF318();
    virtual void VF320(); virtual void VF328(); virtual void VF330(); virtual void VF338();
    virtual void VF340(); virtual void VF348(); virtual void VF350(); virtual void VF358();
    virtual void VF360(); virtual void VF368(); virtual void VF370(); virtual void VF378();
    virtual void VF380(); virtual void VF388(); virtual void VF390(); virtual void VF398();
    virtual void VF3A0(); virtual void VF3A8(); virtual void VF3B0(); virtual void VF3B8();
    virtual void VF3C0(); virtual void VF3C8(); virtual void VF3D0(); virtual void VF3D8();
    virtual void VF3E0(); virtual void VF3E8(); virtual void VF3F0(); virtual void VF3F8();
    virtual void VF400(); virtual void VF408(); virtual void VF410(); virtual void VF418();
    virtual void VF420(); virtual void VF428(); virtual void VF430(); virtual void VF438();
    virtual void VF440(); virtual void VF448(); virtual void VF450(); virtual void VF458();
    virtual NiAVObject* Get3D() const throw();

    void RemoveLight(bool abMagic) throw();

    unsigned char unk008[0x100 - 8];
    ExtraDataList* pExtraList;
};

// src: PC_PDB_2019 0x1403f9030
void TESObjectREFR::RemoveLight(bool abMagic) throw()
{
    REFR_LIGHT lightData;
    bool ok = abMagic ? pExtraList->GetSpellEffectLight(lightData)
                      : pExtraList->GetLight(lightData);
    if (ok && lightData.spLight) {
        BSPreCulledObjects::RemoveVisibilityCallBackForObj((NiAVObject*)(NiLight*)lightData.spLight);
        DAT_1458d0aa8->UnregisterDynamicObject((NiAVObject*)(NiLight*)lightData.spLight);
        DAT_146721b70->RemoveLight(lightData.spLight);
        if (abMagic) {
            pExtraList->RemoveSpellEffectLightPtr();
        } else {
            pExtraList->RemoveLightPtr();
        }
        lightData.spLight = 0;
        lightData.spOwner = 0;
    }
    RemoveLightVisitor visitor;
    memset(&visitor, 0, sizeof(visitor));
    FUN_1404233e0(Get3D(), visitor);
}
}   // namespace f4m_1403f9030

// @f4 0x1403f9150
namespace f4m_1403f9150 {
// Callee: looks up an entry of an extra-data list and returns its flag byte.
uint8_t FUN_1400963c0(void* extraData);

// Reads the extra-data list owned by this reference and forwards to the list.
uint8_t FUN_1403f9150(void* self)
{
    void* extraData = *(void**)((uint8_t*)self + 0x100);
    return FUN_1400963c0(extraData);
}
}   // namespace f4m_1403f9150

// @f4 0x1403f9170
namespace f4m_1403f9170 {
// Callee: looks up an entry of an extra-data list and compares its flag byte with a mask.
uint8_t FUN_1400963f0(void* extraData, int mask);

// Reads the extra-data list owned by this reference and forwards the mask to it.
uint8_t FUN_1403f9170(void* self, int mask)
{
    void* extraData = *(void**)((uint8_t*)self + 0x100);
    return FUN_1400963f0(extraData, mask);
}
}   // namespace f4m_1403f9170

// @f4 0x1403f9190
namespace f4m_1403f9190 {
// Callee: looks up one extra-data entry and passes its payload to the functor.
void FUN_140096430(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
void FUN_1403f9190(void* self, void* functor)
{
    FUN_140096430(*(void**)((uint8_t*)self + 0x100), functor);
}
}   // namespace f4m_1403f9190

// @f4 0x1403f91b0
namespace f4m_1403f91b0 {
struct Sub_1403f91b0;
bool FUN_140cdcf40(void* table, void* obj, uint32_t mask);
bool FUN_1400963f0(void* p, int id);
void FUN_140096550(void* p, int id);
extern void* DAT_145a73360;

class Obj_1403f91b0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(uint32_t m);
    virtual void v14(uint32_t m);
    char pad[0x100 - 8];
    void* sub;

    void FUN_1403f91b0(int id);
};

void Obj_1403f91b0::FUN_1403f91b0(int id)
{
    if (id == 4) {
        bool flag = FUN_140cdcf40(DAT_145a73360, this, 0x400000);
        bool r;
        if (flag)
            r = !FUN_1400963f0(sub, id + 4);
        else
            r = FUN_1400963f0(sub, id + 4);
        if (r)
            v14(0x800000);
        else
            v13(0x800000);
    }
    FUN_140096550(sub, id);
}
}   // namespace f4m_1403f91b0

// @f4 0x1403f9230
namespace f4m_1403f9230 {
extern void* DAT_145a73360;

struct GameObject_1403f9230
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t arg);
    virtual void unk70(uint32_t arg);
    uint8_t data08[0xf8];       
    void* unk100;               
};

bool FUN_140cdcf40(void* global, GameObject_1403f9230* object, uint32_t flags);
bool FUN_1400963f0(void* field, uint32_t value);
void FUN_140096650(void* field, uint32_t value);

void FUN_1403f9230(GameObject_1403f9230* object, uint32_t arg2)
{
    if (arg2 == 4)
    {
        bool valid = FUN_140cdcf40(DAT_145a73360, object, 0x400000);
        bool apply;
        if (valid)
            apply = !FUN_1400963f0(object->unk100, arg2 + 4);
        else
            apply = FUN_1400963f0(object->unk100, arg2 + 4);

        if (apply)
            object->unk68(0x800000);
        else
            object->unk70(0x800000);
    }
    FUN_140096650(object->unk100, arg2);
}
}   // namespace f4m_1403f9230

// @f4 0x1403f92b0
namespace f4m_1403f92b0 {
// Callee: looks up one extra-data entry and passes its payload to the functor.
void FUN_1400968a0(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
void FUN_1403f92b0(void* self, void* functor)
{
    FUN_1400968a0(*(void**)((uint8_t*)self + 0x100), functor);
}
}   // namespace f4m_1403f92b0

// @f4 0x1403f92d0
namespace f4m_1403f92d0 {
// FUN_1403f92d0: value-change hook. For type 4 it recomputes flag 0x800000 from the type-8
// value, inverted when the manager reports flag 0x400000 for this object, then forwards the
// change to the object's data.

class ValueData;

bool FUN_1400963f0(ValueData* a_data, unsigned int a_type);
void FUN_1400969c0(ValueData* a_data, unsigned int a_type, void* a_value);

class FlagManager;
class HookedObject;

extern FlagManager* DAT_145a73360;

bool FUN_140cdcf40(FlagManager* a_manager, HookedObject* a_object, unsigned int a_flag);

class HookedObject
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07();
    virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0a(); virtual void Unk_0b();
    virtual void Unk_0c();
    virtual void ClearFlag(unsigned int a_flag);
    virtual void SetFlag(unsigned int a_flag);

    void FUN_1403f92d0(unsigned int a_type, void* a_value);

    unsigned char pad008[0xf8];
    ValueData* data;
};

void HookedObject::FUN_1403f92d0(unsigned int a_type, void* a_value)
{
    if (a_type == 4) {
        bool set;
        if (FUN_140cdcf40(DAT_145a73360, this, 0x400000)) {
            set = !FUN_1400963f0(data, a_type + 4);
        } else {
            set = FUN_1400963f0(data, a_type + 4);
        }
        if (set) {
            SetFlag(0x800000);
        } else {
            ClearFlag(0x800000);
        }
    }
    FUN_1400969c0(data, a_type, a_value);
}
}   // namespace f4m_1403f92d0

// @f4 0x1403f9360
namespace f4m_1403f9360 {
// Callee: looks up one extra-data entry and returns its payload pointer.
void* FUN_140096ac0(void* extraData);

// Reads one extra-data entry from the list owned by this reference.
void* FUN_1403f9360(void* self)
{
    return FUN_140096ac0(*(void**)((uint8_t*)self + 0x100));
}
}   // namespace f4m_1403f9360

// @f4 0x1403f9380
namespace f4m_1403f9380 {
// Moves a world reference into this container's inventory: unless the reference is persistent its extra
// data is copied into a fresh list, its health is carried over, persistent references record both handles,
// and the item is added; an NPC body also brings its outfit item.

struct MemoryManager;
class ExtraDataList;
struct ContainerComponent;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;  // 2 once the memory manager is initialised
extern uint32_t DAT_1438cce04; // the invalid reference handle

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void* AllocateDefaultAlignedBytes(size_t size);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Reference-counted extra data attached to a reference or an inventory stack.
class ExtraDataList
{
public:
    volatile long refCount;
    uint32_t unk04;
    void* head;  // 08: first extra data record
};

void FUN_140080790(ExtraDataList* extra);
ExtraDataList* FUN_140080750(void* memory);

// Owning pointer to extra data.
struct ExtraDataPointer
{
    ExtraDataList* list;

    ExtraDataPointer(ExtraDataList* pointer = 0) : list(pointer)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    ExtraDataPointer(const ExtraDataPointer& other) : list(other.list)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    static void Release(ExtraDataList* current)
    {
        if (current && _InterlockedDecrement(&current->refCount) == 0)
        {
            FUN_140080790(current);
            FreeMemory(current);
        }
    }
    ExtraDataPointer& operator=(const ExtraDataPointer& other)
    {
        if (other.list != list)
        {
            ExtraDataList* previous = list;
            if (other.list)
                _InterlockedIncrement(&other.list->refCount);
            list = other.list;
            Release(previous);
        }
        return *this;
    }
    ExtraDataPointer& operator=(ExtraDataList* pointer)
    {
        if (pointer != list)
        {
            ExtraDataList* previous = list;
            if (pointer)
                _InterlockedIncrement(&pointer->refCount);
            list = pointer;
            Release(previous);
        }
        return *this;
    }
    void Release() { Release(list); }
};

struct TESForm
{
    void* vtable;
    uint8_t unk08[0x08];
    uint32_t flags;      // 10
    uint8_t unk14[0x06];
    uint8_t formType;    // 1a
};

struct OutfitItem
{
    uint8_t unk00[0x68];
    TESForm* item;       // 68
};

struct TESNPC : TESForm
{
    uint8_t unk20[0x1e0];
    TESForm* defaultItem;      // 200
    uint8_t unk208[0xc7];
    uint8_t category;          // 2cf

    inline TESForm* GetItem(ExtraDataList* extra);
};

struct UIState
{
    uint8_t unk000[0xd28];
    void* selectedReference;   // d28
};

extern UIState* DAT_145aa4388;
extern float DAT_142c4b198;  // 0.01: percent to fraction
void FUN_140eb5fc0(UIState* state, bool keep);

int32_t FUN_140097490(ExtraDataList* extra);
void FUN_1400974c0(ExtraDataList* extra, int32_t count);
bool RemoveCountExtraData(ExtraDataList* extra);
void FUN_140082310(ExtraDataList* extra, ExtraDataList* source);
bool FUN_140098530(ExtraDataList* extra, uint32_t type);
void FUN_1400983b0(ExtraDataList* extra, uint32_t type, bool value);
void FUN_140082610(ExtraDataList* extra, int32_t mode);
void FUN_140087410(ExtraDataList* extra, float health);
void FUN_14008a260(ExtraDataList* extra, TESForm* base, bool value);
void FUN_140087cd0(ExtraDataList* extra, uint32_t* handle);
void FUN_140087dd0(ExtraDataList* extra, uint32_t* handle);
OutfitItem* FUN_14008a430(ExtraDataList* extra);

// The item this NPC's body contributes: the one recorded in the extra data, else the default.
inline TESForm* TESNPC::GetItem(ExtraDataList* extra)
{
    OutfitItem* outfit = FUN_14008a430(extra);
    return outfit ? outfit->item : defaultItem;
}

class ObjectReference;
void FUN_14000a8a0(uint32_t* handle, ObjectReference* reference);
ContainerComponent* FUN_140154b60(TESForm* base, uint32_t type);

class ObjectReference
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeFlags);

    uint8_t unk08[0x08];
    uint32_t flags;               // 10
    uint8_t unk14[0x14];
    uint32_t handleRefCount;      // 28 (low 10 bits)
    uint8_t unk2c[0xb4];
    TESForm* baseObject;          // e0
    uint8_t unke8[0x18];
    ExtraDataList* extraList;     // 100
    uint16_t healthPercent;       // 108

    bool IsPersistent() const { return ((flags >> 10) & 1) != 0; }

    void FUN_1403fbb00(TESForm* item, ExtraDataPointer extra, int32_t count, void* unused0, void* unused1,
                       ObjectReference* source);
    void FUN_1403f9380(ObjectReference* reference, int32_t count);
};

void ObjectReference::FUN_1403f9380(ObjectReference* reference, int32_t count)
{
    if (!baseObject || !FUN_140154b60(baseObject, 0x544e4343) || !reference)
        return;

    if (reference == DAT_145aa4388->selectedReference)
        FUN_140eb5fc0(DAT_145aa4388, false);

    int32_t extraCount = FUN_140097490(reference->extraList);
    if (extraCount)
    {
        FUN_1400974c0(reference->extraList, 0);
        reference->AddChange(0x800);
    }
    extraCount *= count;
    AddChange(0x20);

    ExtraDataPointer extra;
    extra = reference->extraList;
    RemoveCountExtraData(extra.list);
    bool persistent = reference->IsPersistent();
    TESNPC* npc = reference->baseObject->formType == 0x2b ? static_cast<TESNPC*>(reference->baseObject) : 0;
    if (extra.list->head)
    {
        if (!persistent)
        {
            void* memory = AllocateDefaultAlignedBytes(0x28);
            ExtraDataPointer copy(memory ? FUN_140080750(memory) : 0);
            FUN_140082310(copy.list, extra.list);
            if (FUN_140098530(extra.list, 0x20))
                FUN_1400983b0(copy.list, 0x20, true);
            extra = copy;
            FUN_140082610(extra.list, 0);
            copy.Release();
        }
        if (reference->baseObject->formType != 0x2c && !(npc && (npc->category == 10 || npc->category == 11)))
            FUN_140087410(extra.list, reference->healthPercent * DAT_142c4b198);
        FUN_14008a260(extra.list, reference->baseObject, true);
    }
    if (persistent)
    {
        uint32_t referenceHandle;
        if (!(reference->handleRefCount & 0x3ff))
            referenceHandle = DAT_1438cce04;
        else
            FUN_14000a8a0(&referenceHandle, reference);
        FUN_140087cd0(extra.list, &referenceHandle);
        uint32_t containerHandle;
        if (!(handleRefCount & 0x3ff))
            containerHandle = DAT_1438cce04;
        else
            FUN_14000a8a0(&containerHandle, this);
        FUN_140087dd0(reference->extraList, &containerHandle);
        reference->AddChange(0x400);
    }

    FUN_1403fbb00(reference->baseObject, extra, count, 0, 0, reference);
    if (extraCount && npc)
    {
        FUN_1403fbb00(npc->GetItem(extra.list), ExtraDataPointer(), extraCount, 0, 0, 0);
    }
    extra.Release();
}
}   // namespace f4m_1403f9380

// @f4 0x1403f9750
namespace f4m_1403f9750 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock) throw();

// A reference-counted object with the count first (BSIntrusiveRefCounted) and a non-virtual destructor.
// src: reasoned name
void FUN_140080790(void* object) throw();

struct RefCountedObject {
    ~RefCountedObject() throw() { FUN_140080790(this); }

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    volatile long refCount;
};

// BSTSmartPointer<T, BSTIntrusivePolicy>.  src: modding community
struct ObjectPointer {
    ObjectPointer(const ObjectPointer& other) throw() : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~ObjectPointer() throw()
    {
        RefCountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    RefCountedObject* object;
};

void* FUN_140154b60(void* container, uint32_t type) throw();

struct Owner;
void FUN_1403fbb00(Owner* owner, void* target, ObjectPointer object, uint32_t count, void* extra, void* first,
                   void* second) throw();

// The owner's layout before +0xE0 is not known yet.
struct Owner {
    void* GetData() const { return *(void* const*)((const char*)this + 0xE0); }
};

// Hands the object on only when the owner's data has a 'CCNT' (four-character code, bytes C C N T) entry.
void FUN_1403f9750(Owner* owner, void* target, ObjectPointer object, uint32_t count, void* extra)
{
    void* data = owner->GetData();
    if (data && FUN_140154b60(data, 'TNCC'))
        FUN_1403fbb00(owner, target, object, count, extra, 0, 0);
}
}   // namespace f4m_1403f9750
