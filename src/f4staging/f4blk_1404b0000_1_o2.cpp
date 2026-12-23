// src/f4staging/f4blk_1404b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1404b1030
namespace f4m_1404b1030 {
struct TESForm;

extern TESForm* FUN_140152c90(uint32_t formID);

template <class T>
struct SimpleArray {
    uint32_t size() const { return base.size; }
    T operator[](uint32_t index) const { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The form list the target walks: its own form array, plus a pointer to the
// array of form IDs that scripts added later.
struct FormList {
    uint8_t header[0x20];
    SimpleArray<TESForm*> forms;
    SimpleArray<uint32_t>* addedIDs;
};

TESForm* FUN_1404b1030(FormList* list, uint32_t index)
{
    TESForm* form = 0;
    uint32_t count = 0;
    if (list->addedIDs) {
        count = list->addedIDs->size();
        if (index < count) {
            form = FUN_140152c90((*list->addedIDs)[index]);
            if (form)
                return form;
        }
    }
    index -= count;
    if (index < list->forms.size())
        form = list->forms[index];
    return form;
}
}   // namespace f4m_1404b1030

// @f4 0x1404b10a0
namespace f4m_1404b10a0 {
struct SaveReader;
struct Form;

struct LoadContext
{
    SaveReader* reader;
};

union FormReference
{
    uint32_t formId;
    Form* form;
};

void* FUN_140153690(SaveReader* reader, int32_t index);
void FUN_1401549f0(uint32_t* formId, void* mapping);
Form* FUN_140152c90(uint32_t formId);

int FUN_1404b10a0(LoadContext* context, FormReference* reference, bool* missing)
{
    uint32_t formId = reference->formId;
    void* mapping = FUN_140153690(context->reader, -1);
    FUN_1401549f0(&formId, mapping);
    Form* form = FUN_140152c90(formId);
    if (form)
        reference->form = form;
    else
        *missing = true;
    return 1;
}
}   // namespace f4m_1404b10a0

// @f4 0x1404b1110
namespace f4m_1404b1110 {
extern "C" {
void* __fastcall FUN_140153690(void* form, int idx);
void __fastcall FUN_1401549f0(uint32_t* id, void* file);
void* __fastcall FUN_140152c90(uint32_t id);
}

struct CtxPair {
    void* p00;
    void* p08;
};
struct RemovableArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    __forceinline uint64_t* Data() const { return static_cast<uint64_t*>(data); }
    __forceinline uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) { count = remain; }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) { return 0; }
        return Data() + idx;
    }
    __forceinline uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) { size = 0; return 0; }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) { return 0; }
        return Data() + idx;
    }
    // src: PC_PDB_2019 0x1404b1110
    void FUN_1404b1110(CtxPair* ctx, bool fastRemove);
};

struct LocalEndIter {
    uint64_t* ptr;
    __forceinline LocalEndIter(const RemovableArr* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    __forceinline ~LocalEndIter() {}
};

void RemovableArr::FUN_1404b1110(CtxPair* ctx, bool fastRemove) {
    uint64_t* it;
    if (size == 0) { it = 0; } else { it = Data(); }
    int result = 1;
    while (it != LocalEndIter(this).ptr && result == 1) {
        uint32_t id = static_cast<uint32_t>(*it);
        void* f = FUN_140153690(ctx->p00, -1);
        FUN_1401549f0(&id, f);
        void* form = FUN_140152c90(id);
        if (form) {
            *it = reinterpret_cast<uint64_t>(form);
            ++it;
        } else {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            it = fastRemove ? RemoveFastAt(idx) : RemoveOrderedAt(idx);
        }
    }
}
}   // namespace f4m_1404b1110

// @f4 0x1404b1280
namespace f4m_1404b1280 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1404b1280(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404b1280

// @f4 0x1404b12d0
namespace f4m_1404b12d0 {
class TESForm;
class BGSListForm;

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
ConcreteFormFactory<BGSListForm, 94>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(94, this);
}
}   // namespace f4m_1404b12d0

// @f4 0x1404b1300
namespace f4m_1404b1300 {
// Constructor of the BGSListForm object factory: records the factory's name and registers it for form type 0x5E.

class BGSListForm;  // src: RTTI
class IFormFactory;

void FUN_140151bd0(uint8_t a_formType, IFormFactory* a_factory);

class IFormFactory  // src: RTTI
{
public:
	IFormFactory(const char* a_name) :
		name(a_name)
	{
	}

	virtual void* Create();

	const char* name;  // 08
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory(const char* a_name) :
		IFormFactory(a_name)
	{
		FUN_140151bd0((uint8_t)FORM_TYPE, this);
	}

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	ConcreteObjectFormFactory(const char* a_name) :
		ConcreteFormFactory<T, FORM_TYPE>(a_name)
	{
	}

	virtual void* Create();
};

template ConcreteObjectFormFactory<BGSListForm, 0x5E, 0x26, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404b1300

// @f4 0x1404b1340
namespace f4m_1404b1340 {
class TESForm;
class BGSListForm;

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
ConcreteFormFactory<BGSListForm, 94>::~ConcreteFormFactory()
{
    FUN_140151c30(94);
    FUN_140151af0(this);
}
}   // namespace f4m_1404b1340

// @f4 0x1404b13a0
namespace f4m_1404b13a0 {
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
void* FUN_1404b13a0(ArrayObject* object, uint32_t flags)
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
}   // namespace f4m_1404b13a0

// @f4 0x1404b1420
namespace f4m_1404b1420 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSListForm (form type 0x5e).
struct BGSListFormFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c8fdd8; // ConcreteFormFactory<BGSListForm, 94> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSListFormFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSListForm,94> (scalar deleting destructor)
BGSListFormFormFactory* BGSListFormFormFactory_DeletingDestructor(BGSListFormFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c8fdd8;
    FUN_140151c30(0x5e);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b1420

// @f4 0x1404b1490
namespace f4m_1404b1490 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c8fdd8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSListForm; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSListForm(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8fdd8;
    FUN_140151c30(94);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b1490

// @f4 0x1404b1500
namespace f4m_1404b1500 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

struct Array_1404b1500
{
    // Destructor body: frees the storage.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class TESForm
{
public:
    TESForm() {}
    virtual ~TESForm() {}

    uint8_t unk08[0x18];
};

void FUN_140152030(TESForm* form); // TESForm destructor

// src: RTTI
class BGSListForm : public TESForm
{
public:
    BGSListForm() {}
    virtual ~BGSListForm() {}

    BGSListForm* FUN_1404b1500(uint32_t flags);
    void         FUN_1404b02d0(); // empties the list

    Array_1404b1500 forms; // 0x20
};

// Deleting destructor: empties the list, frees the array, runs the form destructor and frees the list when bit 0 is set.
BGSListForm* BGSListForm::FUN_1404b1500(uint32_t flags)
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->BGSListForm::BGSListForm();
    FUN_1404b02d0();
    forms.Destroy();
    FUN_140152030(this);
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1404b1500

// @f4 0x1404b1650
namespace f4m_1404b1650 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSListForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSListFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5e);
}
}   // namespace f4m_1404b1650

// @f4 0x1404b1660
namespace f4m_1404b1660 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b1660(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b1660

// @f4 0x1404b1670
namespace f4m_1404b1670 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSListForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSListFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404b1670

// @f4 0x1404b1680
namespace f4m_1404b1680 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b1680(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b1680

// @f4 0x1404b1690
namespace f4m_1404b1690 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSListForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSListFormFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x26);
}
}   // namespace f4m_1404b1690

// @f4 0x1404b16a0
namespace f4m_1404b16a0 {
struct FormVTable;
struct ModelVTable;
struct MaterialVTable;

extern FormVTable DAT_142c8fe98;
extern ModelVTable DAT_142c900f8;
extern MaterialVTable DAT_142c90150;

struct TESForm
{
    FormVTable* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;
    uint32_t changeFlags;
};

struct TESModel
{
    ModelVTable* vtable;
    const char* path;
    void* textureSwaps;
    void* materialSwaps;
    void* modelData;
    uint32_t flags;
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void FUN_141b10fd0(ArrayStorage* storage);
void FUN_141b10d00(uint32_t* size);

struct MaterialArray
{
    ArrayStorage storage;
    uint32_t size;

    void Initialize()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&size);
    }
};

struct BSMaterialObject
{
    MaterialVTable* vtable;
    float materialParameters[12];
    MaterialArray materials;
};

void FUN_140151e30(TESForm* form);
void FUN_14015fd20(TESModel* model);
void FUN_1404b2440(BSMaterialObject* material);

struct BGSMaterialObject
{
    TESForm form;
    TESModel model;
    BSMaterialObject material;
    MaterialArray overrides;

    BGSMaterialObject* FUN_1404b16a0();
};

BGSMaterialObject* BGSMaterialObject::FUN_1404b16a0()
{
    FUN_140151e30(&form);
    FUN_14015fd20(&model);
    FUN_1404b2440(&material);
    form.vtable = &DAT_142c8fe98;
    model.vtable = &DAT_142c900f8;
    material.vtable = &DAT_142c90150;
    overrides.Initialize();
    form.type = 0x82;
    return this;
}
}   // namespace f4m_1404b16a0

// @f4 0x1404b1720
namespace f4m_1404b1720 {
struct Membera0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x28];
	void** pVtable50;
	char pad58[0x48];
	Membera0 ka0;
};
extern void* DAT_142c8fe98[];
extern void* DAT_142c900f8[];
extern void* DAT_142c90150[];
void FUN_1404b17a0(Object* apThis);
void FUN_1404b2500(void* apThis);
void FUN_142841930(void* apThis);
void FUN_14015fd60(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1404b1720(Object* apThis)
{
	apThis->pVtable = DAT_142c8fe98;
	apThis->pVtable20 = DAT_142c900f8;
	apThis->pVtable50 = DAT_142c90150;
	FUN_1404b17a0(apThis);
	FUN_1404b2500(&apThis->ka0);
	FUN_142841930(&apThis->pVtable50);
	FUN_14015fd60(&apThis->pVtable20);
	FUN_140152030(apThis);
}
}   // namespace f4m_1404b1720

// @f4 0x1404b17a0
namespace f4m_1404b17a0 {
// addr: 0x1404b17a0
// src: public symbol name, PC_PDB_2019 0x1404b17a0
// BGSMaterialObject::ClearData -- release the file blocks and the shader references.

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryManager_1404b17a0
{
public:
    void Deallocate(void* pMemory, bool aligned);
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager_1404b17a0 DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern "C" void FUN_141b0f450(char* pBuffer, unsigned int* pFence);
extern "C" void FUN_141b111f0(void* pAllocator);
extern "C" void FUN_141b0f2e0(void* pManager, void* pMemory, bool aligned);

struct StateGuard_1404b17a0
{
    unsigned int saved;
    StateGuard_1404b17a0(unsigned int value) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~StateGuard_1404b17a0() throw() { DAT_146a8c9c0 = saved; }
};

struct FileData_1404b17a0
{
    void* pFile;
    uint64_t rest;
};

struct Shader_1404b17a0
{
    virtual void Unused() throw();
    virtual void Release() throw();

    long refCount;
};

struct Array_1404b17a0 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSMaterialObject_1404b17a0
{
    virtual void Unused();

    char pad[0x80];
    Array_1404b17a0 shaders;
    Array_1404b17a0 files;

    void FUN_1404b17a0() throw();
};

void BGSMaterialObject_1404b17a0::FUN_1404b17a0() throw()
{
    StateGuard_1404b17a0 guard(0x62);

    Array_1404b17a0* fileArray = &files;
    FileData_1404b17a0* fileData = static_cast<FileData_1404b17a0*>(fileArray->data);
    if (fileData)
    {
        if (fileArray->size)
        {
            auto release = [](FileData_1404b17a0* pFiles, uint32_t aCount) throw()
            {
                size_t left = aCount;
                do
                {
                    void* block = pFiles->pFile;
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, block, false);
                    ++pFiles;
                } while (--left);
            };
            release(fileData, fileArray->size);
        }
        FUN_141b111f0(fileArray);
        fileArray->size = 0;
    }

    Array_1404b17a0* shaderArray = &shaders;
    Shader_1404b17a0** shaderList = static_cast<Shader_1404b17a0**>(shaderArray->data);
    if (shaderList)
    {
        if (shaderArray->size)
        {
            auto release = [](Shader_1404b17a0** pShaders, uint32_t aCount) throw()
            {
                size_t left = aCount;
                do
                {
                    Shader_1404b17a0* shader = *pShaders;
                    if (shader)
                    {
                        uint32_t count = _InterlockedDecrement(&shader->refCount);
                        if (count == 0)
                            shader->Release();
                    }
                    ++pShaders;
                } while (--left);
            };
            release(shaderList, shaderArray->size);
        }
        FUN_141b111f0(shaderArray);
        shaderArray->size = 0;
    }
}
}   // namespace f4m_1404b17a0

// @f4 0x1404b1d30
namespace f4m_1404b1d30 {
struct MaterialOwner_1404b1d30;

// The part of the object this virtual function belongs to; it sits 0x50 bytes into the whole object.
struct MaterialPart_1404b1d30
{
    void FUN_1404b1d30();

    uint8_t  unk00[0x48];
    uint32_t state;   // 0x48
    uint8_t  unk4C[0x14];
    uint32_t pending; // 0x60
};

struct MaterialFront_1404b1d30
{
    uint8_t unk00[0x50];
};

struct MaterialOwner_1404b1d30 : MaterialFront_1404b1d30, MaterialPart_1404b1d30
{
    void FUN_1404b1d50();
};

// Refreshes the whole object when nothing is in progress and something is pending.
void MaterialPart_1404b1d30::FUN_1404b1d30()
{
    if (state == 0 && pending != 0)
    {
        static_cast<MaterialOwner_1404b1d30&>(*this).FUN_1404b1d50();
    }
}
}   // namespace f4m_1404b1d30
