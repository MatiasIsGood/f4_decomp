// src/f4staging/f4blk_140390000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x14039c020
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14039c020 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESImageSpaceModifier;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESImageSpaceModifier, 93>* FUN_14039c020(ConcreteFormFactory<TESImageSpaceModifier, 93>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14039c020
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14039c090
namespace f4m_14039c090 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141c1e810(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14039c090(void* object, uint32_t flags)
{
    FUN_141c1e810(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14039c090

// @f4 0x14039c0f0
namespace f4m_14039c0f0 {
struct NiFloatData;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141c1d550(NiFloatData* data);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeFloatDataMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

NiFloatData* FUN_14039c0f0(NiFloatData* data, uint32_t deleteFlags)
{
    FUN_141c1d550(data);
    if (deleteFlags & 1)
        FreeFloatDataMemory(data);

    return data;
}
}   // namespace f4m_14039c0f0

// @f4 0x14039c150
namespace f4m_14039c150 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14039a210(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14039c150(void* object, uint32_t flags)
{
    FUN_14039a210(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14039c150

// @f4 0x14039c1d0
namespace f4m_14039c1d0 {
class MemoryManager;
class TESImageSpaceModifier;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESImageSpaceModifier* FUN_14039a090(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESImageSpaceModifier, static_cast<ENUM_FORM_ID>(93)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESImageSpaceModifier* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESImageSpaceModifier* ConcreteFormFactory<TESImageSpaceModifier, static_cast<ENUM_FORM_ID>(93)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x2f8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14039a090(storage);
    }
    return nullptr;
}
}   // namespace f4m_14039c1d0

// @f4 0x14039c230
namespace f4m_14039c230 {
extern "C" {
    extern uint64_t DAT_142c4bb83;
}

struct TargetStruct {
    uint8_t unk00[0x2e8];
    uint64_t unk2e8;
};

uint64_t FUN_14039c230(TargetStruct* self) {
    uint64_t rdx = self->unk2e8;
    uint64_t rax = (uint64_t)&DAT_142c4bb83;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}
}   // namespace f4m_14039c230

// @f4 0x14039c250
namespace f4m_14039c250 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESImageSpaceModifierFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5d);
}
}   // namespace f4m_14039c250

// @f4 0x14039c260
namespace f4m_14039c260 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14039c260(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039c260

// @f4 0x14039c270
namespace f4m_14039c270 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESImageSpaceModifierFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_14039c270

// @f4 0x14039c280
namespace f4m_14039c280 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14039c280(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039c280

// @f4 0x14039c290
namespace f4m_14039c290 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESImageSpaceModifierFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3c);
}
}   // namespace f4m_14039c290

// @f4 0x14039c2a0
namespace f4m_14039c2a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a890;

class NiColorData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorData::GetRTTI() const
{
    return &DAT_145c0a890;
}
}   // namespace f4m_14039c2a0

// @f4 0x14039c2b0
namespace f4m_14039c2b0 {
class NiRTTI;
extern const NiRTTI DAT_145c0a870;

class NiFloatData {
public:
    virtual const NiRTTI* FUN_14039c2b0() const;
};

const NiRTTI* NiFloatData::FUN_14039c2b0() const
{
    return &DAT_145c0a870;
}
}   // namespace f4m_14039c2b0

// @f4 0x14039c2c0
namespace f4m_14039c2c0 {
struct Self14039c2c0 {
    int f000;
    float value;
};

// src: reasoned - field accessor at offset 0x4
float FUN_14039c2c0(Self14039c2c0* self)
{
    return self->value;
}
}   // namespace f4m_14039c2c0

// @f4 0x14039c2d0
namespace f4m_14039c2d0 {
// src: reasoned name

extern unsigned char DAT_1467220f0[];

void* FUN_14039c2d0()
{
    return DAT_1467220f0;
}
}   // namespace f4m_14039c2d0

// @f4 0x14039c2e0
namespace f4m_14039c2e0 {
// FUN_14039c2e0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_14039c2e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_14039c2e0 {
    uint64_t unk00;  // 00

    void FUN_14039c2e0(Inner_14039c2e0* a_object);
};

void Object_14039c2e0::FUN_14039c2e0(Inner_14039c2e0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_14039c2e0

// @f4 0x14039c300
namespace f4m_14039c300 {
// FUN_14039c300: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_14039c300 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_14039c300 {
    uint64_t unk00;  // 00

    void FUN_14039c300(Inner_14039c300* a_object);
};

void Object_14039c300::FUN_14039c300(Inner_14039c300* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_14039c300

// @f4 0x14039c320
namespace f4m_14039c320 {
// Sets an image space modifier's editor ID: the string takes a copy of the text (its length measured).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSStringT.h.
template <class CharT>
class BSStringT
{
public:
    void FUN_140044040(const CharT* string, uint32_t length);   // copies the text; a length of 0 measures it

    CharT* _data;
    uint16_t _size;
    uint16_t _capacity;
};

// src: RTTI (TESImageSpaceModifier)
class TESImageSpaceModifier
{
public:
    virtual ~TESImageSpaceModifier();
    bool FUN_14039c320(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x2E0];
    BSStringT<char> formEditorID;
};

bool TESImageSpaceModifier::FUN_14039c320(const char* editorID)
{
    formEditorID.FUN_140044040(editorID, 0);
    return true;
}
}   // namespace f4m_14039c320

// @f4 0x14039c3b0
namespace f4m_14039c3b0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14039c3b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14039c3b0

// @f4 0x14039c400
namespace f4m_14039c400 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14039c400(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14039c400

// @f4 0x14039c450
namespace f4m_14039c450 {
// src: PC_PDB_2019 0x14039c450
// Shared/Forms/TESObjectLAND.cpp

class TESFile;
class TESObjectCELL;
class QueuedFile;

template <class T>
class NiPointer_14039c450
{
public:
    NiPointer_14039c450() : m_pObject(0) {}

    T* m_pObject;
};

// TESForm, only what this constructor touches.  src: modding community (layout)
class TESForm
{
public:
    TESForm() throw();
    virtual ~TESForm();

    TESFile** pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// The land record's flags (4 bytes, cleared here).
struct OBJ_LAND
{
    unsigned int uiFlags;
};

extern bool DAT_1459d6b00;          // the LoadedLandData pool is initialised
extern unsigned int DAT_1459d6b04;  // the number of TESObjectLAND objects built

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        static void InitSDM() throw();
    };

    TESObjectLAND() throw();
    virtual ~TESObjectLAND();

    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer_14039c450<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

TESObjectLAND::TESObjectLAND() throw()
{
    if (!DAT_1459d6b00)
    {
        LoadedLandData::InitSDM();
        DAT_1459d6b00 = true;
    }
    Data = OBJ_LAND();
    pParentCell = 0;
    pLoadedData = 0;
    unsigned char& type = cFormType;
    type = 0x4b;  // FORM_TYPE LAND
    ++DAT_1459d6b04;
}
}   // namespace f4m_14039c450

// @f4 0x14039c4c0
namespace f4m_14039c4c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_1459d6b04;
extern unsigned char DAT_142c85ec0[];
extern unsigned char DAT_142c85ed8[];
extern unsigned char DAT_142c86130[];
void FUN_140152030(void*);
void FUN_140152220(void*);
void FUN_1403a1880(void*);

void FUN_14039c4c0(Object* apArg1)
{
    apArg1->m0 = DAT_142c85ed8;
    apArg1->m20 = DAT_142c86130;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x69;
    FUN_1403a1880(apArg1);
    --DAT_1459d6b04;
    FUN_140152220(apArg1);
    FUN_1403a1880(apArg1);
    DAT_146a8c9c0 = value;
    if (apArg1->m38 != 0)
    {
        Object2* value5 = apArg1->m38;
        long count0 = _InterlockedDecrement((long*)&apArg1->m38->m30);
        if (count0 == 0)
        {
            value5->vf0(1);
        }
    }
    apArg1->m20 = DAT_142c85ec0;
    FUN_140152030(apArg1);
}
}   // namespace f4m_14039c4c0

// @f4 0x14039c570
namespace f4m_14039c570 {
// Duplicates the land as any form does (never with an editor ID) and returns the copy as land.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

template <class Key, class Value> class BSTHashMap;

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESForm* FUN_140152600(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // TESForm's CreateDuplicateForm (src: CommonLibF4 TESForms.h, slot 0C)
};

// src: RTTI (TESObjectLAND)
class TESObjectLAND : public TESForm
{
public:
    TESForm* FUN_14039c570(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // CreateDuplicateForm
};

TESForm* TESObjectLAND::FUN_14039c570(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap)
{
    return dynamic_cast<TESObjectLAND*>(TESForm::FUN_140152600(false, copyMap));
}
}   // namespace f4m_14039c570

// @f4 0x14039cf00
namespace f4m_14039cf00 {
// src: PC_PDB_2019 0x14039cf00

class NiAVObject;
class NiNode;
class TESObjectCELL;

// The visibility callback the pre-culled object map keeps for a form.
void FUN_1403a9200(void* data, bool visible);

// A fixed-capacity object array of the scene graph: 16-bit capacity and count.
struct NiObjectArray {
public:
    NiAVObject** data;      // 0x00
    uint16_t capacity;      // 0x08
    uint16_t size;          // 0x0A

    NiAVObject* GetAt(uint16_t index) const
    {
        if (index >= size)
            return nullptr;
        return data[index];
    }
};

// The scene-graph node a cell's 3D is built on.
class NiNode {
public:
    uint8_t unk00[0x128];
    NiObjectArray children;  // 0x128
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t aiID, NiAVObject* apObject);
    void AddVisibilityCallBackForID(uint32_t aiID, const BSTTuple<void (*)(void*, bool), void*>& callback);
}

// The land record's own data block.
struct OBJ_LAND {
    uint32_t flags;    // 0x00
    uint32_t unk04;    // 0x04
};

class TESForm {
public:
    virtual void SetFormID(uint32_t aiID, bool abUpdateFile);
    bool IsCreated() const;

    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t unk10;    // 0x10
    uint32_t formID;   // 0x14
    uint32_t unk18;    // 0x18
    uint32_t unk1c;    // 0x1C
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class TESObjectCELL {
public:
    NiNode* Get3D() const;

    uint8_t unk00[0x30];
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    virtual void SetFormID(uint32_t aiID, bool abUpdateFile);

    OBJ_LAND Data;               // 0x28
    TESObjectCELL* pParentCell;  // 0x30
    void* spQueuedTextures;      // 0x38
    void* pLoadedData;           // 0x40
};

void TESObjectLAND::SetFormID(uint32_t aiID, bool abUpdateFile)
{
    const bool loading = (Data.flags & 0x400) != 0;
    if (pLoadedData && !loading && !IsCreated()) {
        BSPreCulledObjects::UpdateIDto3DMap(formID, nullptr);

        NiNode* pNode = pParentCell->Get3D();
        NiAVObject* pObject = pNode ? pNode->children.GetAt(2) : nullptr;
        BSPreCulledObjects::UpdateIDto3DMap(aiID, pObject);

        if (pParentCell) {
            BSTTuple<void (*)(void*, bool), void*> callback;
            callback.first = &FUN_1403a9200;
            callback.second = pParentCell;
            BSPreCulledObjects::AddVisibilityCallBackForID(formID, callback);
        }
    }
    TESForm::SetFormID(aiID, abUpdateFile);
}
}   // namespace f4m_14039cf00

// @f4 0x14039cfc0
namespace f4m_14039cfc0 {
void FUN_140152220(void*);
void FUN_1403a1880(void*);

void FUN_14039cfc0(void* apArg1)
{
    FUN_140152220(apArg1);
    FUN_1403a1880(apArg1);
}
}   // namespace f4m_14039cfc0

// @f4 0x14039cff0
namespace f4m_14039cff0 {
// Marks the land altered or not as any form does; when altered, its parent cell is marked altered too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESObjectREFR;
class TESBoundObject;
class TESWaterForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class NiAVObject;
class Actor;
struct FORM;
struct FORM_GROUP;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;
template <class CharT> class BSStringT;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: CommonLibF4 FormComponents.h
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent();                                        // 02
    virtual void ClearDataComponent();                                             // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESForm : public BaseFormComponent
{
public:
    void FUN_140153d90(bool altered);   // TESForm's SetAltered (slot 29)

    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};

// src: RTTI (TESObjectCELL)
class TESObjectCELL : public TESForm
{
};

// src: RTTI (TESChildCell)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: RTTI (TESObjectLAND; TESChildCell at +0x20); parentCell after CommonLibF4 TESForms.h
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    void FUN_14039cff0(bool altered);   // TESObjectLAND's SetAltered (slot 29)

    unsigned char unknown028[0x8];   // data
    TESObjectCELL* parentCell;       // 030
};

void TESObjectLAND::FUN_14039cff0(bool altered)
{
    TESForm::FUN_140153d90(altered);
    if (altered && parentCell)
        parentCell->SetAltered(true);
}
}   // namespace f4m_14039cff0
