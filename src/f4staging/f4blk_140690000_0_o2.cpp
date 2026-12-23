// src/f4staging/f4blk_140690000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1406901a0
namespace f4m_1406901a0 {
namespace BSResource {
struct ID;
}

class BGSMaterialSwap;

// src: RTTI and modding community
class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

// src: RTTI and modding community
class TESModel : public BaseFormComponent {
public:
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    BSResource::ID* addons;
    uint16_t numTextures;
    uint16_t numMaterials;
    uint16_t numAddons;
    uint8_t flags;
};

// src: RTTI and modding community
class BGSModelMaterialSwap : public TESModel {
public:
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

// src: PC_PDB_2019
namespace BSContainer {
enum class ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }

    BSTArrayIterator operator++(int)
    {
        BSTArrayIterator previous = *this;
        ++item;
        return previous;
    }

private:
    T* item;
};

// src: modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    // Q14: The iterator accessors use distinct initialization forms.
    Iterator begin() const
    {
        Iterator first(nullptr);
        if (size != 0)
            first = Iterator(static_cast<T*>(this->data));
        return first;
    }

    Iterator end() const
    {
        return Iterator(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visit) const
    {
        Iterator first = begin();
        const Iterator last = end();
        for (; first != last; first++) {
            if (visit(*first) == BSContainer::ForEachResult::Stop)
                return BSContainer::ForEachResult::Stop;
        }
        return BSContainer::ForEachResult::Continue;
    }
};

// src: RTTI and modding community
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    uint8_t partFlags;
    uint32_t partType;
    BSTArray<BGSHeadPart*> extraParts;
};

// src: PC_PDB_2019 0x1405b52e0, 0x1405b5560
class TESNPC {
public:
    bool AddHeadPart(BGSHeadPart* part, bool, bool, bool);
    void RemoveHeadPart(BGSHeadPart* part, bool removeExtraParts);
};

// src: reasoned names for the extra-part visitors
struct RemoveExtraHeadPart {
    TESNPC* npc;

    BSContainer::ForEachResult operator()(BGSHeadPart* part) const
    {
        npc->RemoveHeadPart(part, false);
        return BSContainer::ForEachResult::Continue;
    }
};

struct AddExtraHeadPart {
    TESNPC* npc;

    BSContainer::ForEachResult operator()(BGSHeadPart* part) const
    {
        npc->AddHeadPart(part, false, false, false);
        return BSContainer::ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 0x1406901a0
class lambda_d30e613720b24f095b83d1ada436040e {
public:
    void operator()(BGSHeadPart* apOldPart, BGSHeadPart* apNewPart) const;

private:
    TESNPC* npc;
};

// src: PC_PDB_2019 0x1406901a0
void lambda_d30e613720b24f095b83d1ada436040e::operator()(BGSHeadPart* apOldPart, BGSHeadPart* apNewPart) const
{
    if (apOldPart == apNewPart)
        return;

    if (apOldPart) {
        const RemoveExtraHeadPart removeExtraPart = { npc };
        apOldPart->extraParts.ForEach(removeExtraPart);
    }
    npc->RemoveHeadPart(apOldPart, false);

    if (apNewPart) {
        const AddExtraHeadPart addExtraPart = { npc };
        apNewPart->extraParts.ForEach(addExtraPart);
        npc->AddHeadPart(apNewPart, true, false, false);
    }
}
}   // namespace f4m_1406901a0

// @f4 0x1406902e0
namespace f4m_1406902e0 {
struct Npc_1406902e0 {
    uint8_t unk00[0x1b8];
    void* unk1b8;
};

struct Object_1406902e0 {
    uint8_t unk00[0x70];
    int8_t flag70;
    uint8_t unk71[3];
    uint32_t state;
    uint8_t unk78[0x18];
    void* unk90;
};

struct Record_1406902e0 {
    uint8_t unk00[0x90];
    void* unk90;
};

struct Context_1406902e0 {
    Npc_1406902e0* npc;
    Record_1406902e0** record;
    Object_1406902e0** slot;
};

extern "C" bool FUN_140566bf0(Object_1406902e0* object, void* value);
extern "C" int32_t FUN_1405a2560(Npc_1406902e0* npc);

// src: PC_PDB_2019 0x1406902e0 (<lambda_aa13ca36f8b140f2a04217d8eb9593e1>::operator())
bool FUN_1406902e0(Context_1406902e0* self, Object_1406902e0* object)
{
    if (object->state == 2)
    {
        void* npcData = self->npc->unk1b8;
        if (FUN_140566bf0(object, npcData))
        {
            bool ok = (FUN_1405a2560(self->npc) == 0) ? ((static_cast<uint32_t>(object->flag70) >> 2) & 1) == 0 : ((static_cast<uint32_t>(object->flag70) >> 1) & 1) == 0;
            if (ok) {
                void* recorded = (*self->record)->unk90;
                if (object->unk90 == recorded)
                    *self->slot = object;
            }
        }
    }
    return *self->slot == 0;
}
}   // namespace f4m_1406902e0

// @f4 0x1406903a0
namespace f4m_1406903a0 {
template <class T> struct BSTArrayIterator {
  T *ptr;
  BSTArrayIterator(T *value) : ptr(value) {}
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &other) const {
    return ptr != other.ptr;
  }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArrayIterator<T> begin() const {
    return !size ? 0 : static_cast<T *>(data);
  }
  BSTArrayIterator<T> end() const {
    return !size ? 0 : static_cast<T *>(data) + size;
  }
};
class BSFixedString {
public:
  const char *value;
};
namespace BGSCharacterMorph {
struct Slider {
  BSFixedString morphNames[2];
  unsigned uniqueID;
};
struct Preset {
  const char *name;
  BSFixedString morph;
  void *textureSet;
  unsigned flags, id;
};
struct Group {
  BSFixedString name;
  BSTArray<Preset> presets;
  BSTArray<unsigned> sliders;
  unsigned short presetMaskID;
};
} // namespace BGSCharacterMorph
class TESNPC;
class TESRace;
extern float FUN_1405b4470(TESNPC const *, unsigned);
extern void FUN_1405b4500(TESNPC *, unsigned, float);
extern int FUN_1405a2560(TESNPC const *);
extern BGSCharacterMorph::Group *FUN_140604520(TESRace *, int,
                                               const BSFixedString &, bool);
extern BGSCharacterMorph::Slider *FUN_140604490(TESRace const *, unsigned);
extern float DAT_1437342b8;
struct lambda_174deb3653c65a5bca6baf64c542baf8 {
  TESNPC *first, *child;
  TESRace *const &race;
  TESNPC *second;
  const int &parent;
  int operator()(BGSCharacterMorph::Group *apGroup) const;
};
// src: PC_PDB_2019 0x1406903a0
int lambda_174deb3653c65a5bca6baf64c542baf8::operator()(
    BGSCharacterMorph::Group *apGroup) const {
  using namespace BGSCharacterMorph;
  for (const Preset &preset : apGroup->presets) {
    float value = FUN_1405b4470(first, preset.id);
    if (value > 0.f) {
      FUN_1405b4500(child, preset.id, value);
      break;
    }
  }
  Group *other =
      FUN_140604520(race, FUN_1405a2560(second), apGroup->name, false);
  if (other) {
    for (unsigned id : apGroup->sliders) {
      unsigned otherID = ~0u;
      Slider *slider = FUN_140604490(race, id);
      float firstValue = FUN_1405b4470(first, id);
      float otherValue = firstValue;
      for (unsigned candidate : other->sliders) {
        Slider *otherSlider = FUN_140604490(race, candidate);
        if (slider->morphNames[0].value == otherSlider->morphNames[0].value &&
            slider->morphNames[1].value == otherSlider->morphNames[1].value) {
          otherID = candidate;
          otherValue = FUN_1405b4470(second, candidate);
          break;
        }
      }
      float value =
          firstValue * DAT_1437342b8 + otherValue * (1.f - DAT_1437342b8);
      if (parent == 1)
        FUN_1405b4500(child, id, value);
      else if (otherID < ~0u)
        FUN_1405b4500(child, otherID, value);
    }
  }
  return 1;
}
}   // namespace f4m_1406903a0

// @f4 0x140690770
namespace f4m_140690770 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_1405b5560(unsigned __int64, unsigned __int64, unsigned int);

unsigned int FUN_140690770(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1405b5560(apThis->u0, auiArg1, 0);
	return 1;
}
}   // namespace f4m_140690770

// @f4 0x1406907a0
namespace f4m_1406907a0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_1405b52e0(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int FUN_1406907a0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1405b52e0(apThis->u0, auiArg1, 0, 0, 0);
	return 1;
}
}   // namespace f4m_1406907a0

// @f4 0x1406907f0
namespace f4m_1406907f0 {
// addr: 0x1406907f0

namespace BSContainer
{
enum ForEachResult_1406907f0 { kStop = 0, kContinue = 1 };
}

class BSFixedString_1406907f0
{
public:
    const char* FUN_141b41fe0() const;   // QString
    void* pData;
};

class NiTransform_1406907f0;
class hclBSWorld_1406907f0;

class NiAVObject_1406907f0
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual NiAVObject_1406907f0* GetObjectByName(const BSFixedString_1406907f0& arName);
};

class bhkWorld_1406907f0
{
public:
    char pad000[0x148];
    hclBSWorld_1406907f0* pClothWorld;
};

class TESObjectCELL_1406907f0
{
public:
    bhkWorld_1406907f0* FUN_1403b49a0();   // GetHavokWorld
};

class BSClothExtraData_1406907f0
{
public:
    void FUN_141da7a40(bool abSettle);   // SetSettleOnTransitionToSim
    void FUN_141da6c30(hclBSWorld_1406907f0* apWorld);   // SetWorld
};

BSClothExtraData_1406907f0* FUN_141daae30(   // BSClothUtils::CreateClothFor3d
    NiAVObject_1406907f0& arObject, const char* apName, const NiTransform_1406907f0& arTransform, NiAVObject_1406907f0* apParent);

class TESObjectREFR_1406907f0
{
public:
    char pad000[0xb8];
    TESObjectCELL_1406907f0* parentCell;
};

extern TESObjectREFR_1406907f0* DAT_1459d6fd0;   // player

class BGSHeadPart_1406907f0
{
public:
    char pad000[0x38];
    BSFixedString_1406907f0 strName;
    char pad040[0x74 - 0x40];
    int iType;
    char pad078[0x170 - 0x78];
    BSFixedString_1406907f0 strModel;
};

struct ClothLambda_1406907f0
{
    NiAVObject_1406907f0*& rpRoot;
    const NiTransform_1406907f0& rTransform;
    NiAVObject_1406907f0*& rpParent;
    TESObjectREFR_1406907f0*& rpRef;

    BSContainer::ForEachResult_1406907f0 FUN_1406907f0(BGSHeadPart_1406907f0* apHeadPart) const;
};

// src: public symbol name, PC_PDB_2019 0x1406907f0 <lambda_70f6e012904d30d2b8e2fcb1f10c839b>::operator()
BSContainer::ForEachResult_1406907f0 ClothLambda_1406907f0::FUN_1406907f0(BGSHeadPart_1406907f0* apHeadPart) const
{
    bool found = false;
    if (apHeadPart->iType == 3)
    {
        found = true;
        NiAVObject_1406907f0* obj = rpRoot->GetObjectByName(apHeadPart->strModel);
        if (obj)
        {
            const char* name = apHeadPart->strName.FUN_141b41fe0();
            BSClothExtraData_1406907f0* cloth = FUN_141daae30(*obj, name, rTransform, rpParent);
            if (cloth && rpRef)
            {
                cloth->FUN_141da7a40(rpRef == DAT_1459d6fd0);
                TESObjectCELL_1406907f0* cell = rpRef->parentCell;
                if (cell)
                {
                    bhkWorld_1406907f0* world = cell->FUN_1403b49a0();
                    if (world)
                        cloth->FUN_141da6c30(world->pClothWorld);
                }
            }
        }
    }
    return found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1406907f0

// @f4 0x1406908e0
namespace f4m_1406908e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406908e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406908e0

// @f4 0x140690960
namespace f4m_140690960 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140690960(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140690960

// @f4 0x1406909e0
namespace f4m_1406909e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406909e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406909e0

// @f4 0x140690aa0
namespace f4m_140690aa0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_140690aa0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140690aa0

// @f4 0x140690af0
namespace f4m_140690af0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140690af0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140690af0

// @f4 0x140690bb0
namespace f4m_140690bb0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140690bb0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140690bb0

// @f4 0x140690bd0
namespace f4m_140690bd0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140690bd0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140690bd0

// @f4 0x140690c20
namespace f4m_140690c20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140690c20(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140690c20

// @f4 0x140690c70
namespace f4m_140690c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140690c70(ManagedObject* const& object)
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
}   // namespace f4m_140690c70

// @f4 0x140690d30
namespace f4m_140690d30 {
class TESForm;
class FormEntryArray;

struct FormEntry140690d30 {
    TESForm* form;
};

struct FormTypeCollector140690d30 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140690d30* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140690d30(FormTypeCollector140690d30* collector, const FormEntry140690d30& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140690d30

// @f4 0x140690d70
namespace f4m_140690d70 {
void FUN_1400115b0(void* apArg1);

int FUN_140690d70(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140690d70

// @f4 0x140690db0
namespace f4m_140690db0 {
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
int FUN_140690db0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140690db0

// @f4 0x140690de0
namespace f4m_140690de0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

class NiNode;
namespace BSModelDB { struct DBTraits {}; }

namespace anon_140690de0 {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* FUN_141b6cfb0(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void FUN_140198020(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            FUN_141b6cfb0(p, arID);
            p->pNext = 0;
            p->Data.m_pObject = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon_140690de0::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_140690de0;

extern "C" CacheTraits_140690de0::TEntry DAT_1436d4100;

namespace anon_140690de0 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_140690de0::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits_140690de0::TEntry** appTable, uint32_t auiTableSize, CacheTraits_140690de0::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits_140690de0> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x140690de0
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &DAT_1436d4100);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436d4100);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        FUN_140198020(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436d4100) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon_140690de0
}   // namespace f4m_140690de0
