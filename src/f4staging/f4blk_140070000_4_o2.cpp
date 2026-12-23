// src/f4staging/f4blk_140070000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140074030
namespace f4m_140074030 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140074030(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140074030

// @f4 0x1400740c0
namespace f4m_1400740c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400740c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400740c0

// @f4 0x1400740e0
namespace f4m_1400740e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400740e0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400740e0

// @f4 0x140074110
namespace f4m_140074110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140074110(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140074110

// @f4 0x140074160
namespace f4m_140074160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140074160(ManagedObject* const& object)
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
}   // namespace f4m_140074160

// @f4 0x1400742e0
namespace f4m_1400742e0 {
struct Key_1400742e0
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    void* data;         // 0x10
    uint16_t id;        // 0x18
};

Key_1400742e0* FUN_141b47f50(Key_1400742e0* self) throw();
void FUN_141b47fb0(Key_1400742e0* self) throw();

struct Owner_1400742e0
{
    char pad00[0x2b0];
    uint16_t id;        // 0x2b0
    uint16_t pad2b2[3];
    uint32_t count;     // 0x2b8

    bool FUN_1401317f0(void* ptr, uint32_t count) throw();
    bool FUN_1400742e0(void* out);
};

void FUN_140073d50(void* out, Key_1400742e0* key) throw();

bool Owner_1400742e0::FUN_1400742e0(void* out)
{
    Key_1400742e0 key;
    key.count = count;
    FUN_141b47f50(&key);
    key.data = key.ptr;
    key.id = id;
    bool ok = FUN_1401317f0(key.ptr, key.count);
    if (ok)
        FUN_140073d50(out, &key);
    FUN_141b47fb0(&key);
    return ok;
}
}   // namespace f4m_1400742e0

// @f4 0x1400743c0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSListForm_DEFINED")
namespace f4m_1400743c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSListForm_DEFINED
#define F4_FORM_REFERENCE_BGSListForm_DEFINED
class BGSListForm : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1400743c0(FormReference<BGSListForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSListForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400743c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSListForm_DEFINED")

// @f4 0x140074440
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")
namespace f4m_140074440 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_EnchantmentItem_DEFINED
#define F4_FORM_REFERENCE_EnchantmentItem_DEFINED
class EnchantmentItem : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140074440(FormReference<EnchantmentItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<EnchantmentItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140074440
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")

// @f4 0x1400744c0
namespace f4m_1400744c0 {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray_1402d7870 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator_1402d7870
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor_1402d7870
{
    uint8_t unk00;
};

uint32_t FUN_1400744c0(MaterialSwapArray_1402d7870& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor_1402d7870& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator_1402d7870 it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace f4m_1400744c0

// @f4 0x1400745e0
namespace f4m_1400745e0 {
class EnchantmentItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; registers the named form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::ConcreteFormFactory(const char* name) : name(name)
{
    FUN_140151bd0(24, this);
}
}   // namespace f4m_1400745e0

// @f4 0x140074610
namespace f4m_140074610 {
class EnchantmentItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { FUN_140151bd0(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EnchantmentItem object factory specialization.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EnchantmentItem, 24>(name)
{}
}   // namespace f4m_140074610

// @f4 0x1400746b0
namespace f4m_1400746b0 {
class EnchantmentItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; unregisters the form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory()
{
    FUN_140151c30(24);
    FUN_140151af0(this);
}
}   // namespace f4m_1400746b0

// @f4 0x1400746e0
namespace f4m_1400746e0 {
class EnchantmentItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        FUN_140151c30(static_cast<uint8_t>(Type));
        FUN_140151af0(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EnchantmentItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_1400746e0

// @f4 0x1400747b0
namespace f4m_1400747b0 {
class BGSListForm : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSListForm; looks up a form and checks the requested type.
BGSListForm* LookupListForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSListForm*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1400747b0

// @f4 0x1400747e0
namespace f4m_1400747e0 {
class EnchantmentItem : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and EnchantmentItem; looks up a form and checks the requested type.
EnchantmentItem* LookupEnchantmentItem(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<EnchantmentItem*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1400747e0

// @f4 0x140074840
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140074840 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class EnchantmentItem;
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

ConcreteFormFactory<EnchantmentItem, 24>* FUN_140074840(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140074840
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400748b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1400748b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class EnchantmentItem;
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

ConcreteFormFactory<EnchantmentItem, 24>* FUN_1400748b0(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400748b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140074920
namespace f4m_140074920 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// EnchantmentItem (src: RTTI)
struct EnchantmentItem {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableTESFullName;
    char unknown70[0x08];
    const void* const* vtableBGSKeywordForm;
    const void* const* vtableIKeywordFormBase;
};

// src: RTTI vtable ??_7EnchantmentItem@@6B@
extern const void* const DAT_142c4e768[];
// src: RTTI vtable ??_7EnchantmentItem@@6BTESFullName@@@
extern const void* const DAT_142c4eb98[];
// src: RTTI vtable ??_7EnchantmentItem@@6BBGSKeywordForm@@@
extern const void* const DAT_142c4ebe8[];
// src: RTTI vtable ??_7EnchantmentItem@@6BIKeywordFormBase@@@
extern const void* const DAT_142c4ec30[];
void FUN_140078cf0(void* object);
void FUN_140077740(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the EnchantmentItem vtable)
EnchantmentItem* EnchantmentItem_ScalarDeletingDestructor(EnchantmentItem* object, uint32_t flags)
{
    object->vtable = DAT_142c4e768;
    object->vtableTESFullName = DAT_142c4eb98;
    object->vtableBGSKeywordForm = DAT_142c4ebe8;
    object->vtableIKeywordFormBase = DAT_142c4ec30;
    FUN_140078cf0(object);
    FUN_140077740(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140074920

// @f4 0x1400749b0
namespace f4m_1400749b0 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1400749b0(EnchantmentItem* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t EnchantmentItemPtrArray::FUN_1400749b0(EnchantmentItem* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(EnchantmentItem*));
    if (index != (uint32_t)-1) {
        new (&static_cast<EnchantmentItem**>(data)[index]) EnchantmentItem*(item);
    }
    return index;
}
}   // namespace f4m_1400749b0

// @f4 0x140074a10
namespace f4m_140074a10 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EnchantmentItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EnchantmentItem*));
}
}   // namespace f4m_140074a10

// @f4 0x140074a50
namespace f4m_140074a50 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EnchantmentItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140074a50

// @f4 0x140074a80
namespace f4m_140074a80 {
class MemoryManager;
class EnchantmentItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EnchantmentItem* FUN_140073440(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)> {
public:
    virtual EnchantmentItem* FUN_140074a80();
};

// src: RTTI identifies the form factory specialization.
EnchantmentItem* ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)>::FUN_140074a80()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x100;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140073440(storage);
    }
    return nullptr;
}
}   // namespace f4m_140074a80

// @f4 0x140074ae0
namespace f4m_140074ae0 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t FUN_140074ae0() const;
    uint32_t FUN_140074b30() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reads the corresponding stored parameter.
uint32_t EnchantmentItem::FUN_140074ae0() const
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xd8);
}
}   // namespace f4m_140074ae0

// @f4 0x140074af0
namespace f4m_140074af0 {
class EnchantmentItem;

unsigned int FUN_140074af0(const EnchantmentItem*)
{
    return 0x54494e45u;
}
}   // namespace f4m_140074af0

// @f4 0x140074b00
namespace f4m_140074b00 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    void* GetEmbeddedData();
};

// src: RTTI for EnchantmentItem; reasoned accessor name for its embedded data.
void* EnchantmentItem::GetEmbeddedData()
{
    return reinterpret_cast<uint8_t*>(this) + 0xd0;
}
}   // namespace f4m_140074b00

// @f4 0x140074b10
namespace f4m_140074b10 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t FUN_140074ae0() const;
    uint32_t FUN_140074b30() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reasoned const accessor for its embedded data.
const void* EnchantmentItem::GetEmbeddedData() const
{
    return reinterpret_cast<const uint8_t*>(this) + 0xd0;
}
}   // namespace f4m_140074b10

// @f4 0x140074b20
namespace f4m_140074b20 {
class EnchantmentItem;

unsigned int FUN_140074b20(const EnchantmentItem*)
{
    return 0x30u;
}
}   // namespace f4m_140074b20

// @f4 0x140074b30
namespace f4m_140074b30 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t FUN_140074ae0() const;
    uint32_t FUN_140074b30() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reads the corresponding stored parameter.
uint32_t EnchantmentItem::FUN_140074b30() const
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xe0);
}
}   // namespace f4m_140074b30

// @f4 0x140074b40
namespace f4m_140074b40 {
struct LeadingPointer
{
    void* pointer;    // 0x00
};

// Returns the pointer held in the object's first field.
void* FUN_140074b40(LeadingPointer* object)
{
    return object->pointer;
}
}   // namespace f4m_140074b40

// @f4 0x140074b50
namespace f4m_140074b50 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEnchantmentItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x18);
}
}   // namespace f4m_140074b50

// @f4 0x140074b60
namespace f4m_140074b60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_140074b60();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_140074b60()
{
    return form;
}
}   // namespace f4m_140074b60

// @f4 0x140074b70
namespace f4m_140074b70 {
struct PointerIterator {
    void** position;
};

// src: reasoned name; counts pointer elements between two iterators.
int64_t DistanceBetweenPointerIterators(const PointerIterator* first, const PointerIterator* last)
{
    return last->position - first->position;
}
}   // namespace f4m_140074b70

// @f4 0x140074b80
namespace f4m_140074b80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEnchantmentItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_140074b80

// @f4 0x140074b90
namespace f4m_140074b90 {
struct HolderE
{
    void* unk00;
    void* unk08;
};

void* FUN_140074b90(HolderE* self)
{
    return self->unk08;
}
}   // namespace f4m_140074b90

// @f4 0x140074ba0
namespace f4m_140074ba0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEnchantmentItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x10);
}
}   // namespace f4m_140074ba0

// @f4 0x140074bb0
namespace f4m_140074bb0 {
class EnchantmentItem
{
public:
    enum class SpellType : int32_t;
    SpellType FUN_140074bb0() const;

private:
    struct Data
    {
        int32_t costOverride;
        uint32_t flags;
        int32_t castingType;
        int32_t chargeOverride;
        int32_t delivery;
        SpellType spellType;
    };
};

EnchantmentItem::SpellType EnchantmentItem::FUN_140074bb0() const
{
    const uint8_t* record = reinterpret_cast<const uint8_t*>(this);
    const Data* data = reinterpret_cast<const Data*>(record + 0xD0);
    return data->spellType;
}
}   // namespace f4m_140074bb0

// @f4 0x140074bc0
namespace f4m_140074bc0 {
struct C {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    __int64 f20;
    __int64 f28;
};

void FUN_140074bc0(C* self) {
    self->f0 = -1;
    self->fc = -1;
    self->f14 = 6;
    self->f8 = 3;
    self->f10 = 5;
    self->f4 = 0;
    self->f18 = 0;
    self->f20 = 0;
    self->f28 = 0;
}
}   // namespace f4m_140074bc0

// @f4 0x140074c00
namespace f4m_140074c00 {
class EffectSetting;
extern uint32_t FUN_14006c410(uint32_t archetype);

// src: reasoned name; tests whether the effect archetype has a classified category.
bool HasArchetypeCategory(const EffectSetting* setting)
{
    uint32_t archetype = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xd0);
    return FUN_14006c410(archetype) != 0;
}
}   // namespace f4m_140074c00

// @f4 0x140074c30
namespace f4m_140074c30 {
// Always false (a trivial override).
bool FUN_140074c30()
{
    return false;
}
}   // namespace f4m_140074c30

// @f4 0x140074c40
namespace f4m_140074c40 {
// FUN_140074c40: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140074c40` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// The object is an EnchantmentItem (src: RTTI); only its vtable pointer is modelled,
// the shared headers do not define the class yet.
struct EnchantmentItem;

struct EnchantmentItemVTable
{
    int (*entries[104])(EnchantmentItem*);
};

struct EnchantmentItem
{
    EnchantmentItemVTable* vtable;
};

bool FUN_140074c40(EnchantmentItem* item)
{
    return item->vtable->entries[103](item) == 5;
}
}   // namespace f4m_140074c40

// @f4 0x140074c60
namespace f4m_140074c60 {
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual uint32_t GetSpellType() const = 0;
    virtual void ReservedSlot104() = 0;
    virtual uint32_t GetPrimaryMode() const = 0;
    virtual void ReservedSlot106() = 0;
    virtual uint32_t GetSecondaryMode() const = 0;
};

// src: reasoned name; requires both virtual mode queries to have the requested value.
bool HasUnitMagicItemModes(const MagicItem* item)
{
    if (item->GetPrimaryMode() == 1 && item->GetSecondaryMode() == 1)
        return true;
    return false;
}
}   // namespace f4m_140074c60

// @f4 0x140074ca0
namespace f4m_140074ca0 {
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual uint32_t GetSpellType() const = 0;
    virtual void ReservedSlot104() = 0;
    virtual uint32_t GetPrimaryMode() const = 0;
    virtual void ReservedSlot106() = 0;
    virtual uint32_t GetSecondaryMode() const = 0;
};

// src: reasoned name; requires both virtual mode queries to have the requested value.
bool HasZeroMagicItemModes(const MagicItem* item)
{
    if (item->GetPrimaryMode() == 0 && item->GetSecondaryMode() == 0)
        return true;
    return false;
}
}   // namespace f4m_140074ca0

// @f4 0x140074ce0
namespace f4m_140074ce0 {
// Does nothing (an empty override or callback).
void FUN_140074ce0()
{
}
}   // namespace f4m_140074ce0

// @f4 0x140074cf0
namespace f4m_140074cf0 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EnchantmentItemPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(EnchantmentItem*));
}
}   // namespace f4m_140074cf0

// @f4 0x140074d90
namespace f4m_140074d90 {
extern "C" void* FUN_14006b1f0();
void* FUN_140074d90() { void* p = FUN_14006b1f0(); return *(void**)((char*)p + 0xb8); }
}   // namespace f4m_140074d90

// @f4 0x140074e10
namespace f4m_140074e10 {
void FUN_140074e10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140074e10

// @f4 0x140074e70
namespace f4m_140074e70 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator Erase(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::Erase(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140074e70

// @f4 0x140074fe0
namespace f4m_140074fe0 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateFirstFormStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessFirst(object);
    return 1;
}
}   // namespace f4m_140074fe0
