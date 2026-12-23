// src/f4staging/f4blk_140310000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140314030
namespace f4m_140314030 {
struct MemoryManager;
struct TESFlora;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_1403136e0(TESFlora* flora);

TESFlora* FUN_140314030(TESFlora* flora, uint32_t flags)
{
    FUN_1403136e0(flora);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, flora, false);
    }
    return flora;
}
}   // namespace f4m_140314030

// @f4 0x140314090
namespace f4m_140314090 {
class MemoryManager;
class TESFlora;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESFlora* FUN_140313600(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESFlora, static_cast<ENUM_FORM_ID>(41)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESFlora* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESFlora* ConcreteFormFactory<TESFlora, static_cast<ENUM_FORM_ID>(41)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x168;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140313600(storage);
    }
    return nullptr;
}
}   // namespace f4m_140314090

// @f4 0x1403140e0
namespace f4m_1403140e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESFlora factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESFloraFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x29);
}
}   // namespace f4m_1403140e0

// @f4 0x1403140f0
namespace f4m_1403140f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403140f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403140f0

// @f4 0x140314100
namespace f4m_140314100 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESFlora factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESFloraFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140314100

// @f4 0x140314110
namespace f4m_140314110 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140314110(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140314110

// @f4 0x140314120
namespace f4m_140314120 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESFlora factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_140314120(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(21);
}
}   // namespace f4m_140314120

// @f4 0x140314130
namespace f4m_140314130 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_140314130(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_140314130

// @f4 0x140314140
namespace f4m_140314140 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140314140(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140314140

// @f4 0x140314160
namespace f4m_140314160 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140314160(void **item);
};

bool HolderStub::FUN_140314160(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140314160

// @f4 0x1403141a0
namespace f4m_1403141a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1403141a0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403141a0

// @f4 0x1403141b0
namespace f4m_1403141b0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403141b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403141b0

// @f4 0x140314200
namespace f4m_140314200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140314200(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140314200

// @f4 0x1403143b0
namespace f4m_1403143b0 {
extern void* DAT_142c76678[];
extern void* DAT_142c769b8[];
extern void* DAT_142c76a08[];
extern void* DAT_142c76a68[];
extern void* DAT_142c76aa8[];
extern void* DAT_142c76ad8[];
extern void* DAT_142c76b20[];
extern void* DAT_142c76b48[];
extern void* DAT_142c76b88[];
extern void* DAT_142c76bc8[];

void FUN_140327e40(void* object);
void FUN_1403169e0(void* object);
void FUN_141b111f0(void* array);
void FUN_141b10fc0(void* arraySize);
void FUN_141b11250(void* array);
void FUN_140046df0(void* object);
void FUN_140327cd0(void* object);

struct BSTArray_1403143b0 {
    void* data;
    uint8_t pad08[8];
    uint32_t size;
};
struct Furniture_1403143b0 {
    void* vtable00;
    uint8_t pad08[0x60];
    void* vtable68;
    uint8_t pad70[8];
    void* vtable78;
    uint8_t pad80[0x38];
    void* vtableB8;
    uint8_t padC0[8];
    void* vtableC8;
    void* vtableD0;
    void* vtableD8;
    uint8_t padE0[0x10];
    void* vtableF0;
    uint8_t padF8[8];
    void* vtable100;
    uint8_t pad108[8];
    void* vtable110;
    uint8_t pad118[0x30];
    BSTArray_1403143b0 array148;
    uint8_t unk160[0x28];
    BSTArray_1403143b0 array188;
};

void FUN_1403143b0(Furniture_1403143b0* object)  // src: PC_PDB_2019 0x1403143b0
{
    object->vtable00 = DAT_142c76678;
    object->vtable68 = DAT_142c769b8;
    object->vtable78 = DAT_142c76a08;
    object->vtableB8 = DAT_142c76a68;
    object->vtableC8 = DAT_142c76aa8;
    object->vtableD0 = DAT_142c76ad8;
    object->vtableD8 = DAT_142c76b20;
    object->vtableF0 = DAT_142c76b48;
    object->vtable100 = DAT_142c76b88;
    object->vtable110 = DAT_142c76bc8;

    FUN_140327e40(object);
    BSTArray_1403143b0* first = &object->array148;
    BSTArray_1403143b0* second = &object->array188;
    if (first->data != 0) { FUN_141b111f0(first); first->size = 0; }
    FUN_1403169e0(object);
    if (second->data != 0) { FUN_141b111f0(second); second->size = 0; }
    FUN_141b10fc0(&object->array188.size);
    FUN_141b11250(&object->array188);
    FUN_140046df0(&object->unk160);
    if (first->data != 0) { FUN_141b111f0(first); first->size = 0; }
    FUN_141b10fc0(&first->size);
    FUN_141b11250(first);
    FUN_140327cd0(object);
}
}   // namespace f4m_1403143b0

// @f4 0x140314500
namespace f4m_140314500 {
// addr: 0x140314500
// src: RTTI (TESFurniture, virtual slot 7)

void FUN_140327e10(void* object);

struct EntryPointDataArray_140314500 : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory = true) {
        if (data) {
            if (freeMemory) {
                Deallocate();
            }
            size = 0;
        }
    }
};

struct TESFurniture_140314500 {
    void FUN_140314500();

    uint8_t pad000[0x17c];
    uint32_t unk17c;
    uint64_t unk180;
    EntryPointDataArray_140314500 entryPointDataArray;
};

void TESFurniture_140314500::FUN_140314500() {
    unk17c = 0;
    unk180 = 0;
    entryPointDataArray.Clear();
    FUN_140327e10(this);
}
}   // namespace f4m_140314500

// @f4 0x140314560
namespace f4m_140314560 {
// A furniture marker entry.
struct MarkerEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// An array of marker entries, laid out as the engine's dynamic array.
struct MarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Destroys the elements and frees the storage.
    void clear()
    {
        if (data) {
            MarkerEntry* entries = static_cast<MarkerEntry*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                entries[i].~MarkerEntry();
            }
            Deallocate();
            size = 0;
        }
    }
};

// A piece of furniture.  src: RTTI (the class owning this virtual function)
class TESFurniture {
public:
    void ClearData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    MarkerArray markers;
};

void FUN_140327e40(TESFurniture* furniture);
void FUN_1403169e0(TESFurniture* furniture);

// Releases what the form loaded: the base class's data, the marker array, then the remaining component data.
// src: modding community (TESForm virtual function 8, ClearData)
void TESFurniture::ClearData()
{
    FUN_140327e40(this);
    markers.clear();
    FUN_1403169e0(this);
}
}   // namespace f4m_140314560

// @f4 0x1403145b0
namespace f4m_1403145b0 {
class TESFile;

uint32_t FUN_1401316e0(TESFile* file);   // current chunk type, 0 at the end
bool FUN_140131730(TESFile* file);       // advance to the next chunk
void FUN_1402f7940(void* component, TESFile* file);

// src: RTTI (class TESFurniture; this is its vtable slot 9, the form's record loader)
class TESFurniture {
public:
    bool Load(TESFile* file);
};

void FUN_140154520(TESFurniture* form);
void FUN_140153d70(TESFurniture* form, bool flag);
void FUN_140314640(TESFurniture* form, TESFile* file);

// src: reasoned name (reads every subrecord of the furniture record)
bool TESFurniture::Load(TESFile* file)
{
    FUN_140154520(this);
    FUN_140153d70(this, false);
    while (FUN_1401316e0(file)) {
        FUN_140314640(this, file);
        FUN_1402f7940(reinterpret_cast<char*>(this) + 0x120, file);
        if (!FUN_140131730(file))
            break;
    }
    return true;
}
}   // namespace f4m_1403145b0

// @f4 0x140314fe0
namespace f4m_140314fe0 {
// src: PC_PDB_2019 0x140314fe0

class BGSKeyword;
class TESFile;
class TESFurniture;
class BSFurnitureMarker;

extern "C" BGSKeyword* FUN_1401e29d0();
extern "C" void FUN_140317a20(unsigned int* markers, void* visitor);

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager
{
public:
    unsigned char mManager[0x708];   // 0x000
    BGSKeyword*   pDefaultKeyword;   // 0x708
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();                                            // 0x00
    virtual bool HasKeyword(BGSKeyword* keyword, bool checkParents);      // 0x08
};

class TESForm
{
public:
    virtual void Initialize();       // 0x00
    TESFile* GetFile(int changeFlags);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);
    void SetInitialized(bool initialized);

    unsigned char  mForm[0x8];       // 0x008
    unsigned int   formFlags;        // 0x010, bit 3: initialized
    unsigned char  mForm2[0xc4];     // 0x014
    BGSKeywordForm keywordForm;      // 0x0d8
};

class TESObjectACTI : public TESForm
{
public:
    void InitActivatorData();

    unsigned char mActivator[0x68];  // 0x0e0
};

class TESFurniture : public TESObjectACTI
{
public:
    virtual void InitItemImpl();

    unsigned int mEntryPointData[6]; // 0x148 EntryPointDataArray
    unsigned int mAttachParents[6];  // 0x160 AttachParents
    unsigned int workbenchData;      // 0x178 WBData
    unsigned int iFurnFlags;         // 0x17c
    union
    {
        TESForm*     pAssociatedForm;    // 0x180
        unsigned int uiAssociatedFormID; // 0x180
    };
    unsigned int mMarkers[6];        // 0x188 MarkersArray
};

struct MarkerInit
{
    TESFurniture* furniture;
    unsigned int* formID;

    void operator()(BSFurnitureMarker& marker);
};

void TESFurniture::InitItemImpl()
{
    bool bInitialized = (formFlags >> 3) & 1;
    if (bInitialized)
        return;

    InitActivatorData();

    unsigned int uitempint = uiAssociatedFormID;
    if (uitempint)
    {
        TESFile* file = GetFile(-1);
        AddCompileIndex(uitempint, file);
        pAssociatedForm = GetFormByNumericID(uitempint);
    }

    MarkerInit visitor = { this, &uitempint };
    FUN_140317a20(&mMarkers[0], &visitor);

    BGSKeyword* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultKeyword;
    if (keywordForm.HasKeyword(keyword, false))
        iFurnFlags |= 0x20000000;
    else
        iFurnFlags &= 0xdfffffff;

    SetInitialized(true);

    bool bWantsPipboyLight = (iFurnFlags >> 28) & 1;
    if (bWantsPipboyLight)
        return;

    if (keywordForm.HasKeyword(FUN_1401e29d0(), false))
        iFurnFlags |= 0x10000000;
}
}   // namespace f4m_140314fe0
