// src/f4staging/f4blk_1405a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1405a1010
namespace f4m_1405a1010 {
// Does nothing (an empty override or callback).
void FUN_1405a1010()
{
}
}   // namespace f4m_1405a1010

// @f4 0x1405a1020
namespace f4m_1405a1020 {
struct LoadBuffer;

struct SerializedReference
{
    uint8_t kind;
    uint32_t id;
};

struct FormReference
{
    uint32_t kind;
    uint32_t id;

    void FUN_1405a1020(LoadBuffer* buffer);
};

void FUN_1401317f0(LoadBuffer* buffer, void* destination, uint32_t size);
void FUN_1401549f0(uint32_t* id, LoadBuffer* buffer);
uint32_t FUN_1406195b0(uint32_t id);

void FormReference::FUN_1405a1020(LoadBuffer* buffer)
{
    SerializedReference record = {};
    FUN_1401317f0(buffer, &record, sizeof(record));
    kind = record.kind;
    if (kind == 0)
    {
        id = record.id;
        if (id)
        {
            FUN_1401549f0(&id, buffer);
        }
    }
    else
    {
        id = FUN_1406195b0(record.id);
        if (id == 0x7d)
        {
            id = 0;
        }
    }
}
}   // namespace f4m_1405a1020

// @f4 0x1405a10a0
namespace f4m_1405a10a0 {
struct InputData
{
    uint32_t kind;
    uint32_t value;
};

struct OutputData
{
    uint32_t status;
    uint32_t value;
};

struct LookupResult
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

extern LookupResult* FUN_140152c90(uint32_t value);

void FUN_1405a10a0(OutputData* output, const InputData* input)
{
    uint32_t kind = input->kind;
    if (kind == 0)
    {
        LookupResult* found = FUN_140152c90(input->value);
        output->status = 0;
        uint32_t resultValue = 0;
        if (found)
            resultValue = found->unknown014;
        output->value = resultValue;
        return;
    }
    uint32_t resultValue;
    if (kind == 1)
        resultValue = input->value;
    else
        resultValue = 0x7d;
    output->status = 1;
    output->value = resultValue;
}
}   // namespace f4m_1405a10a0

// @f4 0x1405a1100
namespace f4m_1405a1100 {
struct Referenced;

struct Handle {
    uint32_t kind;
    uint32_t id;
};

Referenced* FUN_140152c90(uint32_t id);

bool FUN_1405a1100(const Handle* a, const Handle* b)
{
    uint32_t kind = a->kind;
    bool result = kind != b->kind;
    if (!result) {
        if (kind == 0) {
            Referenced* first = FUN_140152c90(a->id);
            Referenced* second = b->kind == 0 ? FUN_140152c90(b->id) : 0;
            result = first != second;
        } else {
            result = a->id != b->id;
        }
    }
    return result;
}
}   // namespace f4m_1405a1100

// @f4 0x1405a1170
namespace f4m_1405a1170 {
uint64_t FUN_140d09eb0(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
uint64_t FUN_140d09a20(uint64_t, uint32_t, uint32_t);

uint64_t FUN_1405a1170(uint64_t arg1, uint64_t arg2)
{
    FUN_140d09eb0(arg2, arg1, 4, 4, 0);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(value2 != 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        return FUN_140d09a20(arg2, value3, 0);
    }
    const uint64_t callResult2 = FUN_140d09eb0(arg2, arg1 + 0x4, 4, 4, 0);
    return callResult2;
}
}   // namespace f4m_1405a1170

// @f4 0x1405a11f0
namespace f4m_1405a11f0 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_140d06bc0(uint64_t, uint64_t);

uint64_t FUN_1405a11f0(uint64_t arg1, uint64_t arg2)
{
    FUN_140d06e20(arg2, arg1, 4, 4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(value2 != 0)) {
        return FUN_140d06bc0(arg2, arg1 + 0x4);
    }
    return FUN_140d06e20(arg2, arg1 + 0x4, 4, 4);
}
}   // namespace f4m_1405a11f0

// @f4 0x1405a1270
namespace f4m_1405a1270 {
extern uint8_t DAT_142cb7e18[];
void FUN_140151e30();

uint64_t * FUN_1405a1270(uint64_t *argument1)

{
  FUN_140151e30();
  *argument1 = (uint64_t)DAT_142cb7e18;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x65;
  return argument1;
}
}   // namespace f4m_1405a1270

// @f4 0x1405a12b0
namespace f4m_1405a12b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cb7e18[];
void FUN_140152220();
void FUN_141b0f450(void*, void*);
void FUN_140152030(Object*);

void FUN_1405a12b0(Object* apThis)
{
	apThis->pVtable = DAT_142cb7e18;
	FUN_140152220();
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u28 = 0;
	}
	FUN_140152030(apThis);
}
}   // namespace f4m_1405a12b0

// @f4 0x1405a1330
namespace f4m_1405a1330 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned long long map00,map08,map10,map18,map20,map28;
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};


extern __declspec(thread) int DAT_146a8c9c0;
struct AllocationContext{int previous;void Enter(int n){previous=DAT_146a8c9c0;DAT_146a8c9c0=n;}void Leave(){DAT_146a8c9c0=previous;}};
struct ScratchChunk{void* data;};void FUN_141b0ecc0(ScratchChunk*,uint64_t,uint64_t);void FUN_141b0ed40(ScratchChunk*);
struct VoiceData{void* owner;void* location;unsigned char rank,minimum,flags,maximum;};
struct Voice{void** dispatch;unsigned long long unk08,unk10,unk18;VoiceData data;bool FUN_1405a1330(PluginFile*);};
unsigned FUN_1401312a0(PluginFile*);void FUN_140154520(Voice*,PluginFile*);void FUN_140153d70(Voice*,bool);int FUN_1401316e0(PluginFile*);bool FUN_140131730(PluginFile*);bool FUN_1401317f0(PluginFile*,void*,unsigned);void FUN_140154230(Voice*,PluginFile*);void FUN_1401544d0(Voice*,PluginFile*);void FUN_1403733c0(PluginFile*,VoiceData*);void FUN_140051400(void*,PluginFile*);
// src: PC_PDB_2019 0x1405a1330
bool Voice::FUN_1405a1330(PluginFile* file){
 if(FUN_1401312a0(file)!=0x65)return false;FUN_140154520(this,file);int chunk=FUN_1401316e0(file);
 typedef void(*Read)(Voice*,PluginFile*);typedef void(*Name)(Voice*,const char*);typedef void*(*Template)(Voice*);
 while(chunk){switch(chunk){
 case 0x44414d56:FUN_140154230(this,file);break;
 case 0x444e424f:reinterpret_cast<Read>(dispatch[43])(this,file);break;
 case 0x44494445:{AllocationContext context;context.Enter(98);ScratchChunk text;FUN_141b0ecc0(&text,file->chunkSize,8);char* name=(char*)text.data;FUN_1401317f0(file,name,file->chunkSize);reinterpret_cast<Name>(dispatch[59])(this,name);FUN_141b0ed40(&text);context.Leave();break;}
 case 0x4d414e44:FUN_1401317f0(file,&data,1);break;
 case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void* t=reinterpret_cast<Template>(dispatch[68])(this);if(t)FUN_140051400(t,file);break;}
 case 0x50435453:FUN_1401544d0(this,file);break;
 case 0x4e525450:reinterpret_cast<Read>(dispatch[45])(this,file);break;
 }if(!FUN_140131730(file))break;chunk=FUN_1401316e0(file);}FUN_140153d70(this,true);return true;
}
}   // namespace f4m_1405a1330

// @f4 0x1405a1540
namespace f4m_1405a1540 {
extern "C" {
    extern void* DAT_1459dab90;
    extern void* DAT_1459dabc8;
}

extern "C" void* FUN_1405a1540(uint32_t input)
{
    void* result = DAT_1459dab90;

    if (input == 0)
    {
        result = DAT_1459dabc8;
    }

    return result;
}
}   // namespace f4m_1405a1540

// @f4 0x1405a1560
namespace f4m_1405a1560 {
class TESForm;
class BGSVoiceType;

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
ConcreteFormFactory<BGSVoiceType, 101>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(101, this);
}
}   // namespace f4m_1405a1560

// @f4 0x1405a15d0
namespace f4m_1405a15d0 {
class TESForm;
class BGSVoiceType;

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
ConcreteFormFactory<BGSVoiceType, 101>::~ConcreteFormFactory()
{
    FUN_140151c30(101);
    FUN_140151af0(this);
}
}   // namespace f4m_1405a15d0

// @f4 0x1405a1630
namespace f4m_1405a1630 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8078[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSVoiceType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSVoiceType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8078;
    FUN_140151c30(101);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a1630

// @f4 0x1405a16a0
namespace f4m_1405a16a0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8078[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSVoiceType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSVoiceType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8078;
    FUN_140151c30(101);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a16a0

// @f4 0x1405a1710
namespace f4m_1405a1710 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405a12b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405a1710(void* object, uint32_t flags)
{
    FUN_1405a12b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a1710

// @f4 0x1405a1770
namespace f4m_1405a1770 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

template<class Char, int N> class DynamicMemoryManagementPol {};
template<class Char, int N, template<class, int> class Policy>
class BSStringT : public Policy<Char, N> {
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

class BGSVoiceType : public TESForm {
    unsigned char Data;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
public:
    BGSVoiceType() { formType = 101; Data = 0; }
    virtual ~BGSVoiceType();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1405a1770
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSVoiceType, 101>::Create();
}   // namespace f4m_1405a1770

// @f4 0x1405a17f0
namespace f4m_1405a17f0 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x28, or "" when there is none.
struct FUN_1405a17f0_Object
{
    const char* FUN_1405a17f0() const;

    uint8_t     unk00[0x28];
    const char* name; // 0x28
};

const char* FUN_1405a17f0_Object::FUN_1405a17f0() const
{
    return (uintptr_t)name >= 1 ? name : DAT_142c4bb83;
}
}   // namespace f4m_1405a17f0

// @f4 0x1405a1810
namespace f4m_1405a1810 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSVoiceType;

const ENUM_FORM_ID kVTYP = static_cast<ENUM_FORM_ID>(0x65);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSVoiceType, kVTYP>*)
{
    return kVTYP;
}
}   // namespace f4m_1405a1810

// @f4 0x1405a1820
namespace f4m_1405a1820 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a1820(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a1820

// @f4 0x1405a1830
namespace f4m_1405a1830 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSVoiceType;

const OBJECT_CATEGORY_TYPE kBGSVoiceTypeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSVoiceType, static_cast<ENUM_FORM_ID>(0x65),
    static_cast<OBJECT_TYPE>(48), kBGSVoiceTypeObjectCategory> BGSVoiceTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSVoiceTypeObjectFactory*)
{
    return kBGSVoiceTypeObjectCategory;
}
}   // namespace f4m_1405a1830

// @f4 0x1405a1840
namespace f4m_1405a1840 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a1840(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a1840

// @f4 0x1405a1850
namespace f4m_1405a1850 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSVoiceType;

const OBJECT_TYPE kBGSVoiceTypeObjectType = static_cast<OBJECT_TYPE>(48);
typedef ConcreteObjectFormFactory<
    BGSVoiceType, static_cast<ENUM_FORM_ID>(0x65),
    kBGSVoiceTypeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSVoiceTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSVoiceTypeObjectFactory*)
{
    return kBGSVoiceTypeObjectType;
}
}   // namespace f4m_1405a1850

// @f4 0x1405a1860
namespace f4m_1405a1860 {
// Sets a voice type's editor ID: the string takes a copy of the text (its length measured).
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

// src: RTTI (BGSVoiceType)
class BGSVoiceType
{
public:
    virtual ~BGSVoiceType();
    bool FUN_1405a1860(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x20];
    BSStringT<char> formEditorID;
};

bool BGSVoiceType::FUN_1405a1860(const char* editorID)
{
    formEditorID.FUN_140044040(editorID, 0);
    return true;
}
}   // namespace f4m_1405a1860

// @f4 0x1405a1880
namespace f4m_1405a1880 {
class TESFile;
class BGSSoundDescriptorForm;
class BGSKeyword;

extern int FUN_1401316e0(TESFile* self);
extern bool FUN_1401317f0(TESFile* self, void* apData, unsigned int auiMaxSize);
extern bool FUN_140131730(TESFile* self);
extern bool FUN_141b10f40(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize, unsigned int auiNewAllocSize, unsigned int auiElemSize);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class TESFile {
public:
    int GetTESChunk() { return FUN_1401316e0(this); }
    bool GetChunkData(void* apData, unsigned int auiMaxSize) { return FUN_1401317f0(this, apData, auiMaxSize); }
    bool NextChunk() { return FUN_140131730(this); }
};

struct CREATURE_SOUND {
    CREATURE_SOUND() : pSound(0), pKeyword(0) {}
    BGSSoundDescriptorForm* pSound;
    BGSKeyword* pKeyword;
};

struct HeapFunctor {
    const void* const* table;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void SetAllocSize(unsigned auiNewAllocSize) {
        HeapFunctor functor = {DAT_142c4a948, this};
        FUN_141b10f40(this, &functor, capacity, auiNewAllocSize, sizeof(T));
        functor.table = DAT_142c496c8;
    }
    void Add(const T& item) {
        HeapFunctor functor = {DAT_142c4a948, this};
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.table = DAT_142c496c8;
        if (index != 0xffffffff)
            new (static_cast<T*>(data) + index) T(item);
    }
};

class CreatureSounds {
public:
    bool LoadCreatureSoundV2(TESFile& arFile, bool& arbSkipChunkAdvance);

    BSTArray<CREATURE_SOUND> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};

// src: PC_PDB_2019 0x1405a1880
bool CreatureSounds::LoadCreatureSoundV2(TESFile& arFile, bool& arbSkipChunkAdvance)
{
    bool bResult = true;
    bool bUnknownChunk = false;
    int chunk = arFile.GetTESChunk();
    ConsciousLoopsA.Clear();
    unsigned uiarraySize = 0;
    arFile.GetChunkData(&uiarraySize, 4);
    ConsciousLoopsA.SetAllocSize(uiarraySize);
    arFile.NextChunk();
    unsigned uisoundID = 0;
    unsigned uikeywordID = 0;
    CREATURE_SOUND localCreatureSound;
    bool bDone = false;
    do {
        chunk = arFile.GetTESChunk();
        if (chunk == 'E2SC')
            bDone = true;
        else
        switch (chunk) {
        case 'D2SC':
            arFile.GetChunkData(&uisoundID, 4);
            localCreatureSound.pSound = reinterpret_cast<BGSSoundDescriptorForm*>(static_cast<size_t>(uisoundID));
            ConsciousLoopsA.Add(localCreatureSound);
            localCreatureSound = CREATURE_SOUND();
            break;
        case 'K2SC':
            arFile.GetChunkData(&uikeywordID, 4);
            localCreatureSound.pKeyword = reinterpret_cast<BGSKeyword*>(static_cast<size_t>(uikeywordID));
            break;
        default:
            bUnknownChunk = true;
            bResult = false;
            bDone = true;
            break;
        }
    } while (!bDone && arFile.NextChunk());
    bool bFound = false;
    if (chunk == 'E2SC' && arFile.NextChunk() && arFile.GetTESChunk() == 'F2SC') {
        bool temp = false;
        arFile.GetChunkData(&temp, 1);
        StopLoopWhenUnconscious = temp != false;
        bFound = true;
    }
    arbSkipChunkAdvance = !bFound || bUnknownChunk;
    return bResult;
}
}   // namespace f4m_1405a1880

// @f4 0x1405a1a60
namespace f4m_1405a1a60 {
// Hands an array of form ids to the routine that resolves them, when there is a form to resolve
// them against.  With no form there is nothing to answer for - the id of a form is only meaningful
// inside the file that defines it - so this returns without doing anything at all, and it is the
// array's own owner that carries on.  Otherwise the form's slot is what goes to the resolver: it
// reads through that slot twice - the form it holds, then the form's own data - to find the file
// each id belongs to, and never replaces what the slot holds.
// src: no name is recoverable for this function.  Its only data cross-reference is the unwind entry
// that describes this very range - a pair of four-byte relative addresses, not a table of routines,
// so it belongs to no class's table and nothing points at it by name; it reads no string and holds
// no table of its own, and it has a single caller.  The class named below is not a guess - the
// routine it calls is TESForm::GetFile and TESForm::AddCompileIndex by their own names in the
// executable, and the value carried here is the form those calls run on.

struct FormIdArray;   // owns the array of form ids; this function never looks inside it
struct TESForm;       // the form whose file those ids are resolved against; not looked inside here

// Resolves every id in the array against the file of the form the given slot holds, and answers
// whether it managed to.  It is given the slot rather than the form because it reads the form
// through it, once per entry.
bool FUN_1405a1f40(FormIdArray* owner, TESForm** const& formSlot);

void FUN_1405a1a60(FormIdArray* owner, TESForm* form)
{
    if (form)
    {
        FUN_1405a1f40(owner, &form);
    }
}
}   // namespace f4m_1405a1a60

// @f4 0x1405a1a90
namespace f4m_1405a1a90 {
extern "C" void FUN_1405a1da0(void* self, void* other);

struct Target_1405a1a90 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    uint8_t unk18;
};

extern "C" void FUN_1405a1a90(Target_1405a1a90* self, Target_1405a1a90* other)
{
    if (self->data != nullptr) {
        reinterpret_cast<BSTArrayHeapAllocator*>(self)->Deallocate();
        self->size = 0;
    }
    if (other != nullptr) {
        FUN_1405a1da0(other, self);
        self->unk18 = other->unk18;
    }
}
}   // namespace f4m_1405a1a90

// @f4 0x1405a1ae0
namespace f4m_1405a1ae0 {
class BGSKeyword;
class BGSSoundDescriptorForm;

namespace BSStringPool {
    struct Entry;
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

extern BSFixedString DAT_1459dabe0;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data);
        }
        return pResult;
    }

    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
};

struct CREATURE_SOUND {
    const BGSSoundDescriptorForm* pSound;
    const BGSKeyword* pKeyword;
};

class CreatureSounds {
public:
    const BGSSoundDescriptorForm* PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const;

    BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};

// src: PC_PDB_2019 0x1405a1ae0
const BGSSoundDescriptorForm* CreatureSounds::PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const
{
    const BGSSoundDescriptorForm* pFilteredSound = 0;
    const BGSSoundDescriptorForm* pDefaultSound = 0;

    if (arTag == DAT_1459dabe0) {
        const CREATURE_SOUND* pIter = ConsciousLoopsA.begin();
        const CREATURE_SOUND* pEnd = ConsciousLoopsA.end();

        if (pIter != pEnd) {
            do {
            const BGSKeyword* pKeyword = pIter->pKeyword;
            if (pKeyword == apFilterKeyword) {
                pFilteredSound = pIter->pSound;
                break;
            }
            if (!pDefaultSound && !pKeyword) {
                pDefaultSound = pIter->pSound;
            }
            ++pIter;
        } while (pIter != pEnd);
        }
    }

    return pFilteredSound ? pFilteredSound : pDefaultSound;
}
}   // namespace f4m_1405a1ae0

// @f4 0x1405a1b40
namespace f4m_1405a1b40 {
extern void* DAT_1459dabe0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459dabe0.
void* FUN_1405a1b40()
{
    return &DAT_1459dabe0;
}
}   // namespace f4m_1405a1b40

// @f4 0x1405a1b50
namespace f4m_1405a1b50 {
void* FUN_1405a1b50(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1405a1b50

// @f4 0x1405a1b60
namespace f4m_1405a1b60 {
class TESFile;

// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// src: RTTI
class BGSKeyword : public TESForm {
};

struct ActorValueInfo;
ActorValueInfo* FUN_14082f6b0(uint32_t formID);
TESForm* FUN_140152c90(uint32_t formID);

struct KeywordValue {
    ActorValueInfo* value;
    BGSKeyword* keyword;
};

struct OwnerRef {
    TESForm* form;
};

struct KeywordResolver {
    uint32_t FUN_1405a1b60(KeywordValue* entry);

    OwnerRef* owner;
};

// Resolves the entry's plugin form ids against the owner's file.
uint32_t KeywordResolver::FUN_1405a1b60(KeywordValue* entry) {
    uint32_t id = 0;
    TESForm* form = owner->form;
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry->value));
    if (id && form) {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        entry->value = FUN_14082f6b0(id);
    }
    form = owner->form;
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry->keyword));
    if (id && form) {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        entry->keyword = dynamic_cast<BGSKeyword*>(FUN_140152c90(id));
    }
    return 1;
}
}   // namespace f4m_1405a1b60

// @f4 0x1405a1c90
namespace f4m_1405a1c90 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405a1c90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a1c90

// @f4 0x1405a1d20
namespace f4m_1405a1d20 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405a1d20(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a1d20

// @f4 0x1405a1d40
namespace f4m_1405a1d40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405a1d40(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a1d40

// @f4 0x1405a1da0
namespace f4m_1405a1da0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405a1da0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1405a1da0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown1405a1da0Iterator {
public:
    explicit Unknown1405a1da0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1405a1da0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1405a1da0Iterator& other) const { return item != other.item; }

    T* item;
};

// One 16-byte item of the array.
struct Unknown1405a1da0Item {
    uint64_t unk00;
    uint64_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown1405a1da0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown1405a1da0Item T;

    Unknown1405a1da0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown1405a1da0Iterator<const T>(first);
    }
    Unknown1405a1da0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown1405a1da0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown1405a1da0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown1405a1da0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_1405a22e0(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_1405a1da0(const Unknown1405a1da0Array* source, Unknown1405a1da0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_1405a22e0(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_1405a1da0

// @f4 0x1405a1f40
namespace f4m_1405a1f40 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

class BGSKeyword : public TESForm {
};

TESForm* FUN_140152c90(uint32_t formID);
void* FUN_14082f6b0(uint32_t formID);

struct KeywordEntry {
    union {
        uint32_t formID;
        void* form;
    };
    union {
        uint32_t keywordID;
        BGSKeyword* keyword;
    };
};

struct LoadContext {
    TESForm* owner;
};

struct KeywordEntryArray {
    KeywordEntry* begin() { return size == 0 ? 0 : data; }
    KeywordEntry* end() { return size == 0 ? 0 : data + size; }

    uint32_t FUN_1405a1f40(LoadContext** context);

    KeywordEntry* data;
    uint64_t unk08;
    uint32_t size;
};

// Resolves the stored form IDs after load.
uint32_t KeywordEntryArray::FUN_1405a1f40(LoadContext** context) {
    for (KeywordEntry* it = begin(), *last = end(); it != last; ++it) {
        uint32_t id = 0;
        TESForm* owner = (*context)->owner;
        id = it->formID;
        if (id && owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            it->form = FUN_14082f6b0(id);
        }
        owner = (*context)->owner;
        id = it->keywordID;
        if (id && owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            it->keyword = dynamic_cast<BGSKeyword*>(FUN_140152c90(id));
        }
    }
    return 1;
}
}   // namespace f4m_1405a1f40
