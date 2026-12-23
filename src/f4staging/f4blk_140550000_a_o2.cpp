// src/f4staging/f4blk_140550000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x14055a020
namespace f4m_14055a020 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14055a020(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14055a020

// @f4 0x14055a0b0
namespace f4m_14055a0b0 {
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

bool FUN_14055a0b0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055a0b0

// @f4 0x14055a100
namespace f4m_14055a100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14055a100(ManagedObject* const& object)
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
}   // namespace f4m_14055a100

// @f4 0x14055a180
namespace f4m_14055a180 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14055a180(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14055a180

// @f4 0x14055a1a0
namespace f4m_14055a1a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14055a1a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14055a1a0

// @f4 0x14055a1e0
namespace f4m_14055a1e0 {
namespace BSStreamer {
class ScrapAllocator {
public:
    void* data;
    uint32_t size;
protected:
    void Allocate();
    void Free();
};
}

struct ThreadSafeFileMapStandIn {
    uint64_t table[6];
};

struct FORM {
    uint32_t type;
    uint32_t size;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t unknown;
};

namespace TESSoundDefs {
struct RepeaterData {
    float MinDelay;
    float MaxDelay;
    bool Stackable;
};
}

struct StructStreamBuffer : BSStreamer::ScrapAllocator {
    void Acquire() { Allocate(); }
    void Release() { Free(); }
    const uint8_t* cursor;
    uint16_t formVersion;
    template <typename T> void Read(T& value)
    {
        uint8_t* dest = reinterpret_cast<uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); i++)
            dest[i] = *cursor++;
    }
};

class TESFile {
public:
    template <typename T> bool GetChunkDataStructStream(T& aStruct);
    bool GetChunkData(void* buffer, uint32_t size);

    int m_lastError;
    TESFile* pThreadSafeParent;
    ThreadSafeFileMapStandIn ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x14055a1e0
template <>
bool TESFile::GetChunkDataStructStream<TESSoundDefs::RepeaterData>(TESSoundDefs::RepeaterData& aStruct)
{
    StructStreamBuffer buffer;
    buffer.size = m_actualChunkSize;
    buffer.Acquire();
    buffer.cursor = static_cast<const uint8_t*>(buffer.data);
    buffer.formVersion = m_currentform.formVersion;
    bool ok = GetChunkData(buffer.data, buffer.size);
    if (ok) {
        buffer.Read(aStruct.MinDelay);
        buffer.Read(aStruct.MaxDelay);
        if (buffer.formVersion >= 0x71)
            buffer.Read(aStruct.Stackable);
    }
    buffer.Release();
    return ok;
}
}   // namespace f4m_14055a1e0

// @f4 0x14055a2f0
namespace f4m_14055a2f0 {
class TESForm;
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(18, this);
}
}   // namespace f4m_14055a2f0

// @f4 0x14055a370
namespace f4m_14055a370 {
class TESForm;
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::~ConcreteFormFactory()
{
    FUN_140151c30(18);
    FUN_140151af0(this);
}
}   // namespace f4m_14055a370

// @f4 0x14055a440
namespace f4m_14055a440 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for TESSound (form type 0x12).
struct TESSoundFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb1998; // ConcreteFormFactory<TESSound, 18> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(TESSoundFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESSound, 18, 23, 8> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESSoundFormFactory* ConcreteObjectFormFactory_TESSound_ScalarDeletingDestructor(TESSoundFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb1998;
    FUN_140151c30(0x12);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14055a440

// @f4 0x14055a4b0
namespace f4m_14055a4b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140326ca0(void* object);

// src: RTTI (TESSound, vtable slot 0 is its scalar deleting destructor)
class TESSound
{
public:
	virtual ~TESSound() { FUN_140326ca0(this); }

	void* FUN_14055a4b0(unsigned int flags);
};

void* TESSound::FUN_14055a4b0(unsigned int flags)
{
	this->TESSound::~TESSound();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14055a4b0

// @f4 0x14055a510
namespace f4m_14055a510 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x4d];
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char u78;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cb1658[];
void FUN_141b0f450(void*, void*);
void FUN_140326c70(Result1*);

Result1* FUN_14055a510()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x80, 0, false));
	if (r1)
	{
	FUN_140326c70(r1);
	r1->u1a = 0x12;
	r1->pVtable = DAT_142cb1658;
	r1->u68 = 0;
	r1->u70 = 0;
	r1->u78 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14055a510

// @f4 0x14055a590
namespace f4m_14055a590 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESSound;

const ENUM_FORM_ID kSOUN = static_cast<ENUM_FORM_ID>(0x12);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESSound, kSOUN>*)
{
    return kSOUN;
}
}   // namespace f4m_14055a590

// @f4 0x14055a5a0
namespace f4m_14055a5a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055a5a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055a5a0

// @f4 0x14055a5b0
namespace f4m_14055a5b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_CATEGORY_TYPE kTESSoundObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(8);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    static_cast<OBJECT_TYPE>(23), kTESSoundObjectCategory> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESSoundObjectFactory*)
{
    return kTESSoundObjectCategory;
}
}   // namespace f4m_14055a5b0

// @f4 0x14055a5c0
namespace f4m_14055a5c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055a5c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055a5c0

// @f4 0x14055a5d0
namespace f4m_14055a5d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_TYPE kTESSoundObjectType = static_cast<OBJECT_TYPE>(23);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    kTESSoundObjectType, static_cast<OBJECT_CATEGORY_TYPE>(8)> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESSoundObjectFactory*)
{
    return kTESSoundObjectType;
}
}   // namespace f4m_14055a5d0

// @f4 0x14055a6c0
namespace f4m_14055a6c0 {
struct Member28
{
	char data[0x8];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	Member28 k28;
	Member30 k30;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142c4c1b8[];
void FUN_1401b2cf0(void* apThis);
extern void* DAT_142cb1a48[];
extern void* DAT_142cb1ca8[];

Object* FUN_14055a6c0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable20 = DAT_142c4c1b8;
	FUN_1401b2cf0(&apThis->k28);
	apThis->pVtable = DAT_142cb1a48;
	apThis->pVtable20 = DAT_142cb1ca8;
	FUN_1401b2cf0(&apThis->k30);
	apThis->u1a = 0x7a;
	return apThis;
}
}   // namespace f4m_14055a6c0

// @f4 0x14055a720
namespace f4m_14055a720 {
struct Member28
{
	char data[0x8];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	Member28 k28;
	Member30 k30;
};
extern void* DAT_142cb1a48[];
extern void* DAT_142cb1ca8[];
void FUN_141b427e0(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140152030(Object* apThis);

void FUN_14055a720(Object* apThis)
{
	apThis->pVtable = DAT_142cb1a48;
	apThis->pVtable20 = DAT_142cb1ca8;
	FUN_141b427e0(&apThis->k30);
	FUN_141b427e0(&apThis->k28);
	apThis->pVtable20 = DAT_142c4bf38;
	FUN_140152030(apThis);
}
}   // namespace f4m_14055a720

// @f4 0x14055a770
namespace f4m_14055a770 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_TNAM = 0x4D414E54,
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
    uint8_t FUN_1401312a0();                                      // form type of the current record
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

// src: PC_PDB_2019
class TESFullName
{
public:
    virtual ~TESFullName();
    static void LoadFullNameChunk(TESFullName* fullName, TESFile* file);

    const char* strFullName;        // 08 (a BGSLocalizedString)
};

// src: PC_PDB_2019
class BGSLocalizedString
{
public:
    void LoadChunk(TESFile& file);

    const char* m_data;
};

// src: PC_PDB_2019
class TESWordOfPower : public TESForm, public TESFullName
{
public:
    virtual bool Load(TESFile* file);

    BGSLocalizedString Translation;         // 30 TNAM
};

// src: PC_PDB_2019 (TESWordOfPower::Load)
bool TESWordOfPower::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x7a)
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
        case CHUNK_FULL:
            TESFullName::LoadFullNameChunk(static_cast<TESFullName*>(this), file);
            break;
        case CHUNK_TNAM:
            Translation.LoadChunk(*file);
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
}   // namespace f4m_14055a770

// @f4 0x14055a970
namespace f4m_14055a970 {
class TESForm;
class TESWordOfPower;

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
ConcreteFormFactory<TESWordOfPower, 122>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(122, this);
}
}   // namespace f4m_14055a970

// @f4 0x14055a9e0
namespace f4m_14055a9e0 {
class TESForm;
class TESWordOfPower;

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
ConcreteFormFactory<TESWordOfPower, 122>::~ConcreteFormFactory()
{
    FUN_140151c30(122);
    FUN_140151af0(this);
}
}   // namespace f4m_14055a9e0

// @f4 0x14055aac0
namespace f4m_14055aac0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for TESWordOfPower (form type 0x7a).
struct TESWordOfPowerFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb1cf8; // ConcreteFormFactory<TESWordOfPower, 122> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(TESWordOfPowerFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESWordOfPowerFormFactory* ConcreteObjectFormFactory_TESWordOfPower_ScalarDeletingDestructor(TESWordOfPowerFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb1cf8;
    FUN_140151c30(0x7a);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14055aac0

// @f4 0x14055ab30
namespace f4m_14055ab30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// TESWordOfPower (src: RTTI)
struct TESWordOfPower {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    char member30[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7TESWordOfPower@@6B@
extern const void* const DAT_142cb1a48[];
// src: RTTI vtable ??_7TESWordOfPower@@6BTESFullName@@@
extern const void* const DAT_142cb1ca8[];
void FUN_141b427e0(void* object);
void FUN_140152030(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESWordOfPower vtable)
TESWordOfPower* TESWordOfPower_ScalarDeletingDestructor(TESWordOfPower* object, uint32_t flags)
{
    object->vtable = DAT_142cb1a48;
    object->vtableTESFullName = DAT_142cb1ca8;
    FUN_141b427e0(object->member30);
    FUN_141b427e0(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    FUN_140152030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14055ab30

// @f4 0x14055abc0
namespace f4m_14055abc0 {
struct Result1;

struct Member28_Result1
{
	char data[0x8];
};

struct Member30_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	Member28_Result1 k28;
	Member30_Result1 k30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c4c1b8[];
extern void* DAT_142cb1a48[];
extern void* DAT_142cb1ca8[];
void FUN_141b0f450(void*, void*);
void FUN_140151e30(Result1*);
void FUN_1401b2cf0(void*);

Result1* FUN_14055abc0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_140151e30(r1);
	r1->pVtable20 = DAT_142c4c1b8;
	FUN_1401b2cf0(&r1->k28);
	r1->pVtable = DAT_142cb1a48;
	r1->pVtable20 = DAT_142cb1ca8;
	FUN_1401b2cf0(&r1->k30);
	r1->u1a = 0x7a;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14055abc0

// @f4 0x14055ac50
namespace f4m_14055ac50 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESWordOfPower;

const ENUM_FORM_ID kWOOP = static_cast<ENUM_FORM_ID>(0x7A);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESWordOfPower, kWOOP>*)
{
    return kWOOP;
}
}   // namespace f4m_14055ac50

// @f4 0x14055ac60
namespace f4m_14055ac60 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055ac60(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055ac60

// @f4 0x14055ac70
namespace f4m_14055ac70 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESWordOfPower;

const OBJECT_CATEGORY_TYPE kTESWordOfPowerObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESWordOfPower, static_cast<ENUM_FORM_ID>(0x7A),
    static_cast<OBJECT_TYPE>(78), kTESWordOfPowerObjectCategory> TESWordOfPowerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESWordOfPowerObjectFactory*)
{
    return kTESWordOfPowerObjectCategory;
}
}   // namespace f4m_14055ac70

// @f4 0x14055ac80
namespace f4m_14055ac80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055ac80(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055ac80

// @f4 0x14055ac90
namespace f4m_14055ac90 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESWordOfPower;

const OBJECT_TYPE kTESWordOfPowerObjectType = static_cast<OBJECT_TYPE>(78);
typedef ConcreteObjectFormFactory<
    TESWordOfPower, static_cast<ENUM_FORM_ID>(0x7A),
    kTESWordOfPowerObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESWordOfPowerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESWordOfPowerObjectFactory*)
{
    return kTESWordOfPowerObjectType;
}
}   // namespace f4m_14055ac90

// @f4 0x14055aca0
namespace f4m_14055aca0 {
uint64_t FUN_140568740();
uint64_t FUN_140153d70(uint64_t, uint8_t);

extern unsigned char DAT_142cb1da8[];
extern uint32_t DAT_1459da2b0;

uint64_t FUN_14055aca0(uint64_t arg1)
{
    FUN_140568740();
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 6;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb1da8);
    FUN_140153d70(arg1, 1);
    const uint32_t value5 = DAT_1459da2b0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value5;
    DAT_1459da2b0 = (DAT_1459da2b0 + 1);
    return arg1;
}
}   // namespace f4m_14055aca0

// @f4 0x14055acf0
namespace f4m_14055acf0 {
extern void* DAT_142cb1da8[];
void FUN_140568830(void* apThis);
void FUN_140568790(void* apThis);

void FUN_14055acf0(void** apThis)
{
	*apThis = DAT_142cb1da8;
	FUN_140568830(apThis);
	FUN_140568790(apThis);
}
}   // namespace f4m_14055acf0

// @f4 0x14055ad20
namespace f4m_14055ad20 {
class TESForm;
class BGSAction;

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
ConcreteFormFactory<BGSAction, 6>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(6, this);
}
}   // namespace f4m_14055ad20

// @f4 0x14055ad90
namespace f4m_14055ad90 {
class TESForm;
class BGSAction;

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
ConcreteFormFactory<BGSAction, 6>::~ConcreteFormFactory()
{
    FUN_140151c30(6);
    FUN_140151af0(this);
}
}   // namespace f4m_14055ad90

// @f4 0x14055ae60
namespace f4m_14055ae60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSAction (form type 0x6).
struct BGSActionFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb2008; // ConcreteFormFactory<BGSAction, 6> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSActionFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSAction, 6, 76, 0> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSActionFormFactory* ConcreteObjectFormFactory_BGSAction_ScalarDeletingDestructor(BGSActionFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb2008;
    FUN_140151c30(0x6);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14055ae60

// @f4 0x14055aed0
namespace f4m_14055aed0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142cb1da8[];
void FUN_140568830(Object* apThis);
void FUN_140568790(Object* apThis);

Object* FUN_14055aed0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142cb1da8;
	FUN_140568830(apThis);
	FUN_140568790(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14055aed0

// @f4 0x14055af40
namespace f4m_14055af40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class BGSKeyword;
extern void FUN_140568740(BGSKeyword*) throw();
extern void FUN_140153d70(TESForm*, bool) throw();
extern unsigned DAT_1459da2b0;

class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class __declspec(novtable) BGSKeyword : public TESForm {
    const char* formEditorID;
public:
    BGSKeyword() { FUN_140568740(this); }
};

class BGSAction : public BGSKeyword {
    unsigned index;
public:
    BGSAction() {
        formType = 6;
        FUN_140153d70(this, true);
        index = DAT_1459da2b0++;
    }
    virtual ~BGSAction();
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
// src: PC_PDB_2019 0x14055af40
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSAction, 6>::Create();
}   // namespace f4m_14055af40

// @f4 0x14055afc0
namespace f4m_14055afc0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSAction;

const ENUM_FORM_ID kAACT = static_cast<ENUM_FORM_ID>(0x06);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSAction, kAACT>*)
{
    return kAACT;
}
}   // namespace f4m_14055afc0

// @f4 0x14055afd0
namespace f4m_14055afd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055afd0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055afd0

// @f4 0x14055afe0
namespace f4m_14055afe0 {
int FUN_14055afe0(void* self)
{
    return 0;
}
}   // namespace f4m_14055afe0

// @f4 0x14055aff0
namespace f4m_14055aff0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055aff0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055aff0
