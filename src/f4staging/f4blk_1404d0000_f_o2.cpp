// src/f4staging/f4blk_1404d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1404df030
namespace f4m_1404df030 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_FLTV = 0x56544C46,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class DynamicMemoryManagementPol;

// src: modding community
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PC_PDB_2019
class TESGlobal : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 20
    float fValue;                                                   // 30 FLTV
};

// src: PC_PDB_2019 (TESGlobal::Load)
bool TESGlobal::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0xb)
        return false;
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_FLTV:
            file->FUN_1401317f0(&fValue, sizeof(fValue));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    FUN_140153d70(true);
    return true;
}
}   // namespace f4m_1404df030

// @f4 0x1404df220
namespace f4m_1404df220 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();

protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
};

class DynamicMemoryManagementPol {
public:
  static void Deallocate(void *apMem) { MemoryManager::GetSingleton().Deallocate(apMem, false); }
};
extern const char DAT_142c4bb83[];
extern const char DAT_142c976a4[];
extern const char DAT_142c976ac[];
template <class CharT, int N, class Pol> class BSStringT {
public:
  CharT *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    if (pString)
      Pol::Deallocate(pString);
  }
  const CharT *c_str() const { return pString ? pString : DAT_142c4bb83; }
  unsigned int GetLength() const { return sLen == 0xffff ? (unsigned int)strlen(pString) : sLen; }
};

class BSFixedString {
public:
  const char *pData;
  bool operator==(const BSFixedString &arOther) const { return pData == arOther.pData; }
};
extern BSFixedString DAT_1459d9dd8;
extern BSFixedString DAT_1459d9de0;

int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();
extern __declspec(thread) char DAT_146a8c730[0x100];

class Calendar {
public:
  static void GetTimeDateStringForValue(const BSFixedString &arStringType, float afValue,
                                        BSStringT<char, -1, DynamicMemoryManagementPol> &arOutText) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
  char pad08[0x18];
};

class TESGlobal : public TESForm {
public:
  BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
  float fValue;
  const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
};

// src: PC_PDB_2019 0x1404df220
const char *TESGlobal::GetTextForParsedSubTag(const BSFixedString &aSubTag) const {
  const char *pText;
  if (aSubTag == DAT_1459d9dd8) {
    BSsprintf(DAT_146a8c730, sizeof(DAT_146a8c730), DAT_142c976a4, fValue);
    pText = DAT_146a8c730;
  } else if (aSubTag == DAT_1459d9de0) {
    BSsprintf(DAT_146a8c730, sizeof(DAT_146a8c730), DAT_142c976ac, (int)fValue);
    pText = DAT_146a8c730;
  } else {
    pText = TESForm::GetTextForParsedSubTag(aSubTag);
  }
  if (!pText || !*pText) {
    BSStringT<char, -1, DynamicMemoryManagementPol> temp;
    Calendar::GetTimeDateStringForValue(aSubTag, fValue, temp);
    if (temp.GetLength()) {
      strcpy_s(DAT_146a8c730, sizeof(DAT_146a8c730), temp.c_str());
      pText = DAT_146a8c730;
    }
  }
  return pText;
}
}   // namespace f4m_1404df220

// @f4 0x1404df3b0
namespace f4m_1404df3b0 {
class TESForm;
class TESGlobal;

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
ConcreteFormFactory<TESGlobal, 11>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(11, this);
}
}   // namespace f4m_1404df3b0

// @f4 0x1404df420
namespace f4m_1404df420 {
class TESForm;
class TESGlobal;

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
ConcreteFormFactory<TESGlobal, 11>::~ConcreteFormFactory()
{
    FUN_140151c30(11);
    FUN_140151af0(this);
}
}   // namespace f4m_1404df420

// @f4 0x1404df480
namespace f4m_1404df480 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for TESGlobal (form type 0xb).
struct TESGlobalFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c975f8; // ConcreteFormFactory<TESGlobal, 11> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(TESGlobalFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESGlobal,11> (scalar deleting destructor)
TESGlobalFormFactory* TESGlobalFormFactory_DeletingDestructor(TESGlobalFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c975f8;
    FUN_140151c30(0xb);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404df480

// @f4 0x1404df4f0
namespace f4m_1404df4f0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c975f8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESGlobal; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESGlobal(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c975f8;
    FUN_140151c30(11);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404df4f0

// @f4 0x1404df560
namespace f4m_1404df560 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404defb0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404df560(void* object, uint32_t flags)
{
    FUN_1404defb0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404df560

// @f4 0x1404df5c0
namespace f4m_1404df5c0 {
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

class TESGlobal : public TESForm {
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    float fValue;
public:
    TESGlobal() : fValue(0.0f) { formType = 11; }
    virtual ~TESGlobal();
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
// src: PC_PDB_2019 0x1404df5c0
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<TESGlobal, 11>::Create();
}   // namespace f4m_1404df5c0

// @f4 0x1404df640
namespace f4m_1404df640 {
extern const char DAT_142c4bb83[];
class TESGlobal_Stub {
public:
    virtual void v0();
    char pad[0x18];
    const char* name;
    unsigned long long raw;
};
const char* FUN_1404df640(TESGlobal_Stub* self) { return (unsigned long long)self->name >= 1 ? self->name : DAT_142c4bb83; }
}   // namespace f4m_1404df640

// @f4 0x1404df660
namespace f4m_1404df660 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESGlobalFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xb);
}
}   // namespace f4m_1404df660

// @f4 0x1404df670
namespace f4m_1404df670 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404df670(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404df670

// @f4 0x1404df680
namespace f4m_1404df680 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESGlobalFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404df680

// @f4 0x1404df690
namespace f4m_1404df690 {
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *FUN_1404df690(ObjectWithPointer8 *object) { return object->pointer8; }
}   // namespace f4m_1404df690

// @f4 0x1404df6a0
namespace f4m_1404df6a0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESGlobalFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3a);
}
}   // namespace f4m_1404df6a0

// @f4 0x1404df6b0
namespace f4m_1404df6b0 {
// Sets a global variable's editor ID: the string takes a copy of the text (its length measured).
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

// src: RTTI (TESGlobal)
class TESGlobal
{
public:
    virtual ~TESGlobal();
    bool FUN_1404df6b0(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x18];
    BSStringT<char> formEditorID;
};

bool TESGlobal::FUN_1404df6b0(const char* editorID)
{
    formEditorID.FUN_140044040(editorID, 0);
    return true;
}
}   // namespace f4m_1404df6b0

// @f4 0x1404df740
namespace f4m_1404df740 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404df740(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404df740

// @f4 0x1404df790
namespace f4m_1404df790 {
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

bool FUN_1404df790(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404df790

// @f4 0x1404df7e0
namespace f4m_1404df7e0 {
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_14072aa00(void* self);
extern "C" void FUN_1401b2cf0(void* self);
extern "C" void FUN_140153d70(void* self, bool flag);
extern "C" void* DAT_142c977f8;

struct TESLoadScreen_1404df7e0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" TESLoadScreen_1404df7e0* FUN_1404df7e0(TESLoadScreen_1404df7e0* self)
{
    FUN_140151e30(self);
    self->vtable = &DAT_142c977f8;
    FUN_14072aa00(&self->unk20);
    self->unk28 = 0;
    FUN_1401b2cf0(&self->unk30);
    self->unk1a = 0x54;
    FUN_140153d70(self, true);
    return self;
}
}   // namespace f4m_1404df7e0

// @f4 0x1404df830
namespace f4m_1404df830 {
struct Member20
{
	char data[0x10];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member30 k30;
};
extern void* DAT_142c977f8[];
void FUN_1404df880(Object* apThis);
void FUN_141b427e0(void* apThis);
void FUN_14072aa20(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1404df830(Object* apThis)
{
	apThis->pVtable = DAT_142c977f8;
	FUN_1404df880(apThis);
	FUN_141b427e0(&apThis->k30);
	FUN_14072aa20(&apThis->k20);
	FUN_140152030(apThis);
}
}   // namespace f4m_1404df830

// @f4 0x1404df870
namespace f4m_1404df870 {
// Does nothing (an empty override or callback).
void FUN_1404df870()
{
}
}   // namespace f4m_1404df870

// @f4 0x1404df880
namespace f4m_1404df880 {
// Teardown: resets the member at +0x20, shuts down and frees the owned object at +0x28, then runs the base teardown.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void FUN_141b0f450(void* heap, int32_t* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Inner1404df880 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void Shutdown();
};

struct Owned1404df880 {
    uint8_t unk00[0x10];
    Inner1404df880 inner;
};

struct Owner1404df880 {
    uint8_t unk00[0x20];
    uint8_t member20[8];
    Owned1404df880* owned;
};

void FUN_14072aec0(void* member);
void FUN_14015fd60(Inner1404df880* inner);   // the inner object's destructor
void FUN_140152220(Owner1404df880* owner);   // base teardown

void FUN_1404df880(Owner1404df880* owner)
{
    FUN_14072aec0(owner->member20);
    if (owner->owned) {
        owner->owned->inner.Shutdown();
        Owned1404df880* owned = owner->owned;
        if (owned) {
            FUN_14015fd60(&owned->inner);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, owned, false);
        }
        owner->owned = 0;
    }
    FUN_140152220(owner);
}
}   // namespace f4m_1404df880

// @f4 0x1404df910
namespace f4m_1404df910 {
// Loads a form record whose optional extra block (model, ranges, limits) is
// created on first use by the chunks that fill it.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

struct ExtraModel
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void SetModel(void* model);      // +0x40
    uint64_t unk08[5];
};

struct ExtraRange
{
    int16_t minValue;
    int16_t maxValue;
};

struct FormExtra
{
    uint64_t   linkedID;         // +0x00
    ExtraRange range;            // +0x08
    uint32_t   unk0c;
    ExtraModel model;            // +0x10
    uint64_t   targetID;         // +0x40
    float      lower;            // +0x48
    float      upper;            // +0x4c
};

void FUN_14015fd20(ExtraModel* model);

class AVFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};


class ExtraForm : public AVFormPart
{
public:
    bool FUN_1404df910(TESFile* file);

    uint8_t    conditions[8];    // +0x20
    FormExtra* extra;            // +0x28
    uint8_t    keywords[0x10];   // +0x30
};

void       FUN_140154520(ExtraForm* form, TESFile* file);
void       FUN_140153d70(ExtraForm* form, uint32_t value);
int32_t    FUN_1401316e0(TESFile* file);
bool       FUN_140131730(TESFile* file);
bool       FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void       FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void       FUN_141b0ed40(ScrapBuffer* buffer);
void       FUN_1401b30b0(void* list, TESFile* file);
void       FUN_14072aa30(void* conditions, TESFile* file);
void*      AllocateDefaultAlignedBytes(uint64_t size);
FormExtra* FUN_1404e0290(void* mem);
void       FUN_140131a50(TESFile* file, void* model);
void       FUN_140154230(ExtraForm* form, TESFile* file);
void       FUN_140051400(void* objectTemplate, TESFile* file);
void       FUN_1401544d0(ExtraForm* form, TESFile* file);
void       FUN_141b0f450(void* heap, uint32_t* state);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t  DAT_1459d9e30;

bool ExtraForm::FUN_1404df910(TESFile* file)
{
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 0x43534544:
            FUN_1401b30b0(keywords, file);
            break;
        case 0x41445443:
            FUN_14072aa30(conditions, file);
            break;
        case 0x32444f4d:
            if (file->chunkSize != 0) {
                if (!extra) {
                    void* mem = AllocateDefaultAlignedBytes(0x50);
                    extra = mem ? FUN_1404e0290(mem) : 0;
                }
                FUN_140131a50(file, &DAT_1459d9e30);
                extra->model.SetModel(&DAT_1459d9e30);
            }
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 0x4d414e4e:
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                if (!extra) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    void* mem = DAT_1438cc980.Allocate(0x50, 0, false);
                    extra = mem ? FUN_1404e0290(mem) : 0;
                }
                extra->linkedID = value;
            }
            break;
        case 0x4d414e4f:
            if (!extra) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    void* mem = DAT_1438cc980.Allocate(0x50, 0, false);
                    extra = mem ? FUN_1404e0290(mem) : 0;
                }
            FUN_1401317f0(file, &extra->range, 4);
            break;
        case 0x4d414e54:
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                if (!extra) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    void* mem = DAT_1438cc980.Allocate(0x50, 0, false);
                    extra = mem ? FUN_1404e0290(mem) : 0;
                }
                extra->targetID = value;
            }
            break;
        case 0x4d414e5a:
            if (!extra) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FormExtra* created = (FormExtra*)DAT_1438cc980.Allocate(0x50, 0, false);
                if (created) {
                    created->linkedID = 0;
                    FUN_14015fd20(&created->model);
                    created->targetID = 0;
                    created->range.minValue = -180;
                    created->range.maxValue = 180;
                    created->lower = -1.0f;
                    created->upper = 1.0f;
                } else {
                    created = 0;
                }
                extra = created;
            }
            FUN_1401317f0(file, &extra->lower, 8);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1404df910

// @f4 0x1404dfdd0
namespace f4m_1404dfdd0 {
// src: PC_PDB_2019 0x1404dfdd0
// virtual void TESLoadScreen::InitItemImpl() (Shared/TESForms/Gameplay/TESLoadScreen.cpp): resolves the loading
// screen's conditions and its NIF object and transform form IDs; a missing object drops the NIF data.

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // MemoryManager singleton init state

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESFile;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex) const;
    bool GetInitialized() const { return (iFormFlags >> 3) & 1; }   // reasoned name
    void SetInitialized(bool abInitialized);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    void* SourceFiles;                // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class TESBoundObject : public TESForm
{
};

class BGSTransform : public TESForm
{
};

// src: PC_PDB_2019 (TESCondition, reduced)
class TESCondition
{
public:
    void InitItem(TESForm* apOwner);

    void* pHead;   // 00
};

// src: PC_PDB_2019 (TESModel, reduced)
class TESModel
{
public:
    virtual ~TESModel();

    void* pModel;          // 08
    void* pTextures;       // 10
    void* pAddons;         // 18
    void* pFaceGenFlags;   // 20
    void* pModelFlags;     // 28
};

// src: PC_PDB_2019 (TESLoadScreen)
class TESLoadScreen : public TESForm
{
public:
    struct LoadNIFData
    {
        static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

        union
        {
            TESBoundObject* pObject;      // 00
            unsigned int iObjectID;       // 00, while loading
        };
        void* pCameraData;                // 08
        TESModel Model;                   // 10
        union
        {
            BGSTransform* pTransform;     // 40
            unsigned int iTransformID;    // 40, while loading
        };
    };

    virtual void InitItemImpl();

    TESCondition Conditions;      // 20
    LoadNIFData* pLoadNIFData;    // 28
};

void TESLoadScreen::InitItemImpl()
{
    if (GetInitialized())
        return;

    Conditions.InitItem(this);
    if (pLoadNIFData) {
        unsigned int uitempint = 0;
        LoadNIFData* pData = pLoadNIFData;
        uitempint = pData->iObjectID;
        if (uitempint) {
            AddCompileIndex(uitempint, GetFile(-1));
            pData->pObject = dynamic_cast<TESBoundObject*>(GetFormByNumericID(uitempint));
            if (!pData->pObject) {
                delete pLoadNIFData;
                pLoadNIFData = 0;
            }
        }
        pData = pLoadNIFData;
        if (pData) {
            uitempint = pData->iTransformID;
            if (uitempint) {
                AddCompileIndex(uitempint, GetFile(-1));
                pData->pTransform = dynamic_cast<BGSTransform*>(GetFormByNumericID(uitempint));
            }
        }
    }
    SetInitialized(true);
}
}   // namespace f4m_1404dfdd0

// @f4 0x1404dff40
namespace f4m_1404dff40 {
extern unsigned __int64 DAT_145aa4388;
void FUN_14072af80(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1404dff40(unsigned __int64 auiArg0)
{
	FUN_14072af80(auiArg0 + 0x20, DAT_145aa4388, DAT_145aa4388);
}
}   // namespace f4m_1404dff40

// @f4 0x1404dff60
namespace f4m_1404dff60 {
struct Object_1404dff60
{
    bool FUN_1404dff60() const;

    uint8_t unk00[0x20];
    void* value; // 0x20
};

// Compares the field with zero.
bool Object_1404dff60::FUN_1404dff60() const
{
    return value == NULL;
}
}   // namespace f4m_1404dff60

// @f4 0x1404dff70
namespace f4m_1404dff70 {
// src: reasoned — locates the shared component of the two supported form types.
void *GetSupportedNestedFormComponent(const void *object) {
  void **holder = *reinterpret_cast<void **const *>(
      static_cast<const uint8_t *>(object) + 0x28);
  if (holder && *holder) {
    uint8_t *form = static_cast<uint8_t *>(*holder);
    if (form[0x1A] == 36)
      return form + 0x68;
    if (form[0x1A] == 37)
      return form + 0x68;
  }
  return 0;
}
}   // namespace f4m_1404dff70

// @f4 0x1404dffa0
namespace f4m_1404dffa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1401b2e10(void*);

void FUN_1404dffa0(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m30);
}
}   // namespace f4m_1404dffa0

// @f4 0x1404dffb0
namespace f4m_1404dffb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1404dffb0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404dffb0

// @f4 0x1404dffc0
namespace f4m_1404dffc0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404dffc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404dffc0
