// src/f4staging/f4blk_140330000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140334170
namespace f4m_140334170 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1403342e0(void* object, Holder** holder);

void FUN_140334170(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1403342e0(object, &holderPtr);
}
}   // namespace f4m_140334170

// @f4 0x1403341a0
namespace f4m_1403341a0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140334210(void* object, Holder** holder);

void FUN_1403341a0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140334210(object, &holderPtr);
}
}   // namespace f4m_1403341a0

// @f4 0x1403341d0
namespace f4m_1403341d0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140334210(void* owner, void* value);

void FUN_1403341d0(void* owner, void* value)
{
    void* saved = value;
    FUN_140334210(owner, &saved);
}
}   // namespace f4m_1403341d0

// @f4 0x1403341f0
namespace f4m_1403341f0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1403342e0(void* owner, void* value);

void FUN_1403341f0(void* owner, void* value)
{
    void* saved = value;
    FUN_1403342e0(owner, &saved);
}
}   // namespace f4m_1403341f0

// @f4 0x140334210
namespace f4m_140334210 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_140334210 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140334210 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140334210 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140334210* table;   
};

int FUN_140333ba0(void* context, void* record, TableEntry_140334210* entry);

void FUN_140334210(void* object, void* contextPtr)
{
    TableOwner_140334210* owner = (TableOwner_140334210*)object;
    void** context = (void**)contextPtr;
    RecordTable_140334210* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140334210* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140334210*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140334210* entry = &entries[index];
        void* record = FUN_14003ca20(entry->formId);
        if (record != 0)
        {
            if (FUN_140333ba0(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140334210

// @f4 0x1403342e0
namespace f4m_1403342e0 {
struct TESForm
{
    void* methods;
    void* sourceFiles;
    uint32_t flags;

    bool IsExcluded() const { return (static_cast<uint8_t>(flags >> 7) & 1) != 0; }
};

struct SerializedForm
{
    uint32_t id;
    uint8_t kind;
    uint8_t state;
    bool skip;
};

struct BlockHeader
{
    uint32_t length : 24;
    uint32_t kind : 8;
};

struct FormBlock
{
    const uint8_t* bytes;
    uint32_t headerOffset;

    void GetForms(const SerializedForm*& forms, uint32_t& count) const
    {
        if (bytes)
        {
            const BlockHeader* header = reinterpret_cast<const BlockHeader*>(bytes + headerOffset);
            if (header)
            {
                uint32_t dataOffset = 0;
                uint32_t index = 0;
                do
                {
                    if (header->kind == 0)
                    {
                        forms = reinterpret_cast<const SerializedForm*>(bytes + dataOffset);
                        count = header->length / sizeof(SerializedForm);
                        return;
                    }
                    if (header->kind == 0xff)
                        break;
                    dataOffset += header->length;
                    ++header;
                    ++index;
                } while (index < 1);
            }
        }
        forms = 0;
        count = 0;
    }
};

struct FormFilter
{
    const bool* excludeFlagged;
    void* result;
};

struct FormData
{
    void* owner;
    void* storage;
    void* metadata;
    FormBlock* block;
};

TESForm* FUN_14003ca20(uint32_t formId);
uint32_t FUN_1403339e0(void* result, TESForm* form, uint8_t kind);

void FUN_1403342e0(const FormData* data, FormFilter* const* filter)
{
    if (data->block)
    {
        const SerializedForm* forms;
        uint32_t count;
        data->block->GetForms(forms, count);
        for (uint32_t index = 0; index < count; ++index)
        {
            const SerializedForm& entry = forms[index];
            TESForm* form = FUN_14003ca20(entry.id);
            if (form)
            {
                FormFilter* settings = *filter;
                if (!entry.skip && (!*settings->excludeFlagged || !form->IsExcluded()))
                {
                    if (FUN_1403339e0(settings->result, form, entry.kind) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_1403342e0

// @f4 0x140334880
namespace f4m_140334880 {
struct RecordTable_140334880 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140334880 {
    uint64_t unk00;     
    uint64_t unk08;     
};

int FUN_140333910(void* context, TableEntry_140334880* entry);

int FUN_140334880(RecordTable_140334880* table, void* context)
{
    uint32_t count = 0;
    TableEntry_140334880* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_140334880*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = FUN_140333910(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace f4m_140334880

// @f4 0x140334970
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")
namespace f4m_140334970 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectARMO_DEFINED
#define F4_FORM_REFERENCE_TESObjectARMO_DEFINED
class TESObjectARMO : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140334970(FormReference<TESObjectARMO>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESObjectARMO*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140334970
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")

// @f4 0x140334a00
namespace f4m_140334a00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140334a00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140334a00

// @f4 0x140334a20
namespace f4m_140334a20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140334a20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140334a20

// @f4 0x140334a40
namespace f4m_140334a40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140334a40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140334a40

// @f4 0x140334a90
namespace f4m_140334a90 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c7c1e8[];
extern unsigned char DAT_142c7c288[];

uint64_t FUN_140334a90(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7c1e8);
    FUN_140151bd0(0x1d, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7c288);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace f4m_140334a90

// @f4 0x140334ae0
namespace f4m_140334ae0 {
class TESForm;
class TESObjectARMO;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMO, 29>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(29, this);
}
}   // namespace f4m_140334ae0

// @f4 0x140334bd0
namespace f4m_140334bd0 {
struct BGSMaterialSwap;  // BGSMaterialSwap
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140334bd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMaterialSwapPtrArray::FUN_140334bd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140334bd0

// @f4 0x140334c10
namespace f4m_140334c10 {
struct EnchantmentItem;  // EnchantmentItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140334c10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EnchantmentItemPtrArray::FUN_140334c10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140334c10

// @f4 0x140334c50
namespace f4m_140334c50 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140334c50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectARMO_ArmorAddonArray::FUN_140334c50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140334c50

// @f4 0x140334cc0
namespace f4m_140334cc0 {
class TESForm;
class TESObjectARMO;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory()
{
    FUN_140151c30(29);
    FUN_140151af0(this);
}
}   // namespace f4m_140334cc0

// @f4 0x140334d20
namespace f4m_140334d20 {
// addr: 0x140334d20
// src: reasoned name — compares a stored name with an optional name, ignoring case.

bool FUN_140334d20(const void *object, const char *name) {
  const char *stored = *reinterpret_cast<const char *const *>(
      static_cast<const uint8_t *>(object) + 0x10);
  return (stored && name) ? (_stricmp(stored, name) == 0) : false;
}
}   // namespace f4m_140334d20

// @f4 0x140334dc0
namespace f4m_140334dc0 {
// src: RTTI
class TESObjectARMO : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectARMO.
TESObjectARMO* FUN_140334dc0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESObjectARMO*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140334dc0

// @f4 0x140334df0
namespace f4m_140334df0 {
typedef void (*Callback_140334df0)(void* a, void* b, void* c, bool d);

struct Holder_140334df0 {
    Callback_140334df0 callback;
    void FUN_140334df0(void* a, void* b, void* c, bool d);
};

void Holder_140334df0::FUN_140334df0(void* a, void* b, void* c, bool d)
{
    if (callback)
        callback(a, b, c, d);
}
}   // namespace f4m_140334df0

// @f4 0x140334ef0
namespace f4m_140334ef0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140334ef0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140334ef0

// @f4 0x140334f70
namespace f4m_140334f70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140334f70(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140334f70

// @f4 0x140334ff0
namespace f4m_140334ff0 {
class TESObjectARMO;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(void* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

template <class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};

typedef ConcreteFormFactory<TESObjectARMO, 0x1d> ArmorFormFactory;

ArmorFormFactory* FUN_140334ff0(ArmorFormFactory* factory, unsigned int flags)
{
    factory->ArmorFormFactory::~ArmorFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_140334ff0
