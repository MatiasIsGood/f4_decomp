// src/f4staging/f4blk_140d00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140d06080
namespace f4m_140d06080 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140d06080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140d02e60(HashMap_140d06080* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140d058a0(HashMap_140d06080* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140d06080(HashMap_140d06080* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140d02e60(map, map->entries, hash, key, value, &existed))
    {
        FUN_140d058a0(map);
    }
}
}   // namespace f4m_140d06080

// @f4 0x140d06110
namespace f4m_140d06110 {
struct HashMap_140d06110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140d03010(HashMap_140d06110* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140d05970(HashMap_140d06110* map);

void FUN_140d06110(HashMap_140d06110* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140d03010(map, map->entries, keyHash, key, value, &result))
        FUN_140d05970(map);
}
}   // namespace f4m_140d06110

// @f4 0x140d06210
namespace f4m_140d06210 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d06210(void* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = arg2;
    *reinterpret_cast<char**>((arg1 + 0x10)) = arg3;
}
}   // namespace f4m_140d06210

// @f4 0x140d06220
namespace f4m_140d06220 {
// src: reasoned name. One 0xc-byte item of the array.
struct SwappedItemC {
    char unk[0xc];
};

// src: reasoned name. The array's block of 0xc-byte items.
struct SwappedItemArrayC {
    SwappedItemC* items;  // 00
};

void FUN_141b11260(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void FUN_140d06220(SwappedItemArrayC* array, uint32_t first, uint32_t second)
{
    SwappedItemC scratch;
    FUN_141b11260(&array->items[first], &array->items[second], &scratch, sizeof(SwappedItemC));
}
}   // namespace f4m_140d06220

// @f4 0x140d06260
namespace f4m_140d06260 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_140d06260(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_140d06260

// @f4 0x140d062a0
namespace f4m_140d062a0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_140d062a0(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 12);
}
}   // namespace f4m_140d062a0

// @f4 0x140d062c0
namespace f4m_140d062c0 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_140d062c0(void* apA, void* apB)
{
	char acBuffer[24];
	FUN_141b11260(apA, apB, acBuffer, 24);
}
}   // namespace f4m_140d062c0

// @f4 0x140d06340
namespace f4m_140d06340 {
// Small record of pointers, a count and three flags, all starting cleared.
struct ClearedRecord
{
    void* first;
    uint32_t count;   // 0x08
    uint32_t pad0c;
    void* second;     // 0x10
    void* third;      // 0x18
    uint16_t flags;   // 0x20
    bool enabled;     // 0x22

    ClearedRecord* FUN_140d06340();
};

// Constructor: clears every field.
ClearedRecord* ClearedRecord::FUN_140d06340()
{
    first = 0;
    count = 0;
    second = 0;
    third = 0;
    flags = 0;
    enabled = false;
    return this;
}
}   // namespace f4m_140d06340

// @f4 0x140d06370
namespace f4m_140d06370 {
// Size encoding a save game loader passes along with a size field.  // src: reasoned
enum SIZE_TYPE
{
    SIZE_TYPE_NONE = 0,
    SIZE_TYPE_DATA = 1,
    SIZE_TYPE_UNCOMPRESSED = 2
};

struct BSFile;
struct TESForm;

// src: PDB 1.10.155
class BGSSaveLoadFile
{
public:
    char pSaveFileName[260];
    BSFile* pFile;
    unsigned int iSimulatedFileSize;
    unsigned int iSimulatedFilePosition;

    unsigned __int64 Read(void* pvData, unsigned __int64 uiSize);
};

// src: PDB 1.10.155
struct BGSNumericIDIndex
{
    unsigned __int8 cData1;
    unsigned __int8 cData2;
    unsigned __int8 cData3;

    unsigned int GetNumericID();
};

// src: PDB 1.10.155
struct BGSChangeFlags
{
    int iFlags;
};

// src: PDB 1.10.155
struct BGSSaveLoadFormInfo
{
    unsigned __int8 cData;
};

// src: PDB 1.10.155
#pragma pack(push, 1)
struct BGSSaveLoadFormHeader
{
    BGSNumericIDIndex FormIDIndex;
    BGSChangeFlags iChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned __int8 cVersion;
};
#pragma pack(pop)

// src: PDB 1.10.155
struct BGSLoadFormData
{
    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned __int16 usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned __int8 cVersion;

    void LoadHeader(BGSSaveLoadFile* apFile);  // src: PC_PDB_2019 0x140d06370
};

// src: PDB 1.10.155
unsigned int LoadGameSizeFromFile(BGSSaveLoadFile* apFile, unsigned int& auiSize, SIZE_TYPE aeSizeType);

void BGSLoadFormData::LoadHeader(BGSSaveLoadFile* apFile)
{
    BGSSaveLoadFormHeader header;
    header.FormIDIndex.cData1 = 0;
    header.FormIDIndex.cData2 = 0;
    header.FormIDIndex.cData3 = 0;
    header.iChangeFlags.iFlags = 0;
    header.FormInfo.cData = 0;
    header.cVersion = 0;

    apFile->Read(&header, sizeof(header));

    unsigned int numericID = header.FormIDIndex.GetNumericID();
    unsigned __int8 ucVersion = header.cVersion;
    cVersion = ucVersion;
    iFormID = numericID;
    iChangeFlags = header.iChangeFlags;
    FormInfo = header.FormInfo;
    unsigned int cData = header.FormInfo.cData;

    SIZE_TYPE sizeType = (SIZE_TYPE)(cData >> 6);
    LoadGameSizeFromFile(apFile, uiDataSize, sizeType);
    LoadGameSizeFromFile(apFile, uiUncompressedSize, sizeType);
}
}   // namespace f4m_140d06370

// @f4 0x140d06410
namespace f4m_140d06410 {
void FUN_140cda570(void* target, int32_t delta);

// Reasoned: applies the difference between the current value (0x04) and a reference value, when there is one.
struct FUN_140d06410_Object
{
    void FUN_140d06410(void* target, int32_t reference) const;

    uint32_t unk00;
    int32_t  value; // 0x04
};

void FUN_140d06410_Object::FUN_140d06410(void* target, int32_t reference) const
{
    int32_t delta = value - reference;
    if (delta)
        FUN_140cda570(target, delta);
}
}   // namespace f4m_140d06410

// @f4 0x140d06430
namespace f4m_140d06430 {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned char m_pad_0000[32];           // +0x00
};

class BGSLoadFormData
{
public:
    TESForm* GetForm();

    unsigned int iFormID;                   // +0x00
    unsigned int uiDataSize;                // +0x04
    unsigned int uiUncompressedSize;        // +0x08
    unsigned char m_pad_000c[4];            // +0x0c
    TESForm* pForm;                         // +0x10
    unsigned char m_pad_0018[8];            // +0x18
    unsigned short usFlags;                 // +0x20
    unsigned char m_pad_0022[6];            // +0x22
};

// src: PC_PDB_2019 0x140d06430
TESForm* BGSLoadFormData::GetForm()
{
    if (!pForm)
    {
        const bool bResolveByID = ((usFlags >> 1) & 1) != 0;
        if (bResolveByID)
            pForm = TESForm::GetFormByNumericID(iFormID);
    }

    return pForm;
}
}   // namespace f4m_140d06430

// @f4 0x140d06470
namespace f4m_140d06470 {
class TESObjectREFR;

class TESForm {
public:
    virtual ~TESForm();
    // vtable slot 0x198 / 8 = 51
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50();
    virtual TESObjectREFR* AsReference();  // 198

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

struct BGSChangeFlags {
    unsigned int iFlags;
};

struct BGSSaveLoadFormInfo {
    unsigned char ucInfo;
};

// src: PC_PDB_2019 (class and member names, layout)
class BGSLoadFormData {
public:
    enum Flags { FLAG_FORM_CREATED = 1 << 0, FLAG_FORM_LOADED = 1 << 1 };

    TESObjectREFR* GetReference();

    bool QFlag(unsigned short usFlag) const { return (usFlags & usFlag) != 0; }

    TESForm* GetForm()
    {
        if (!pForm && QFlag(FLAG_FORM_LOADED))
            pForm = TESForm::GetFormByNumericID(iFormID);
        return pForm;
    }

    unsigned int iFormID;               // 00
    unsigned int uiDataSize;            // 04
    unsigned int uiUncompressedSize;    // 08
    TESForm* pForm;                     // 10
    BGSChangeFlags iChangeFlags;        // 18
    BGSChangeFlags iOldChangeFlags;     // 1C
    unsigned short usFlags;             // 20
    BGSSaveLoadFormInfo FormInfo;       // 22
    unsigned char cVersion;             // 23
};

// src: PC_PDB_2019 0x140d06470
TESObjectREFR* BGSLoadFormData::GetReference()
{
    TESForm* form = GetForm();
    return form ? form->AsReference() : 0;
}
}   // namespace f4m_140d06470

// @f4 0x140d064c0
namespace f4m_140d064c0 {
class Actor;

class TESForm {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual TESForm* GetFormRef();

    unsigned char unk08[0x12];
    unsigned char formType;
};

class BGSLoadFormData {
public:
    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    unsigned int iChangeFlags;
    unsigned int iOldChangeFlags;
    unsigned short usFlags;
    bool IsDelayed() const { return ((usFlags >> 1) & 1) != 0; }
    unsigned char FormInfo;
    unsigned char cVersion;

    Actor* GetActor();
};

TESForm* FUN_140152c90(unsigned int formId);

// src: PC_PDB_2019 0x140d064c0
Actor* BGSLoadFormData::GetActor()
{
    bool bDelayed = IsDelayed();
    if (!pForm && bDelayed) {
        pForm = FUN_140152c90(iFormID);
    }
    TESForm* f = 0;
    if (pForm) {
        f = pForm->GetFormRef();
    }
    if (!f) {
        return 0;
    }
    return (f->formType == 0x41) ? reinterpret_cast<Actor*>(f) : 0;
}
}   // namespace f4m_140d064c0

// @f4 0x140d06520
namespace f4m_140d06520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
    uint8_t unk4A;
    uint8_t unk4B;
};

unsigned int FUN_140d06520(UnkObject* self) {
    return self->unk4B;
}
}   // namespace f4m_140d06520

// @f4 0x140d066e0
namespace f4m_140d066e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d066e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d066e0

// @f4 0x140d06760
namespace f4m_140d06760 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d06760(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d06760

// @f4 0x140d067f0
namespace f4m_140d067f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d067f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d067f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d067f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140d067f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d067f0(void* context, Entry140d067f0** item)
{
    EntryManager140d067f0* manager = DAT_1438ccfd0;
    Entry140d067f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d067f0

// @f4 0x140d06840
namespace f4m_140d06840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d06840(ManagedObject* const& object)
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
}   // namespace f4m_140d06840

// @f4 0x140d068c0
namespace f4m_140d068c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d068c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d068c0

// @f4 0x140d068e0
namespace f4m_140d068e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d068e0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d068e0

// @f4 0x140d069a0
namespace f4m_140d069a0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};
extern void* DAT_142d38b38[];

Object* FUN_140d069a0(Object* apThis)
{
	apThis->pVtable = DAT_142d38b38;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_140d069a0

// @f4 0x140d069d0
namespace f4m_140d069d0 {
extern uint8_t DAT_142d38b38[];
void FUN_141b14580(uint64_t, uint64_t);

void FUN_140d069d0(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_142d38b38;
  FUN_141b14580((uint64_t)(argument1[2]),(uint64_t)(argument1[1]));
  argument1[1] = 0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  return;
}
}   // namespace f4m_140d069d0

// @f4 0x140d06a10
namespace f4m_140d06a10 {
extern "C" void FUN_140cd9e10(void* self, void* src, uint32_t size);
extern "C" void FUN_140d06a60(void* self, void* dst, uint32_t size);

extern "C" void FUN_140d06a10(void* self, void* dst)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140cd9e10(dst, p + 0x20, 4);
    uint32_t size = *reinterpret_cast<uint32_t*>(p + 0x20);
    FUN_140d06a60(self, dst, size);
}
}   // namespace f4m_140d06a10

// @f4 0x140d06a60
namespace f4m_140d06a60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct Scope_140d06a60
{
    uint32_t saved;
    Scope_140d06a60(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~Scope_140d06a60() throw() { DAT_146a8c9c0 = saved; }
};

void FUN_140657660(void* buffer, uint32_t count) throw();
void FUN_140cda3e0(void* dst, void* src, uint32_t count) throw();

struct Obj_140d06a60
{
    uint64_t pad0;
    void* data;
    uint64_t pad10;
    uint64_t pad18;
    uint32_t count;

    void FUN_140d06a60(void* dst, uint32_t n);
};

void Obj_140d06a60::FUN_140d06a60(void* dst, uint32_t n)
{
    Scope_140d06a60 scope(0x58);
    count = n;
    FUN_140657660(&data, n);
    FUN_140cda3e0(dst, data, count);
}
}   // namespace f4m_140d06a60

// @f4 0x140d06af0
namespace f4m_140d06af0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d06af0(char* arg0, char* arg1, uint32_t arg2, uint32_t arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value2;
    char* value3 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = arg2;
    *reinterpret_cast<char**>((arg0 + 0x18)) = value3;
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = arg3;
}
}   // namespace f4m_140d06af0

// @f4 0x140d06b20
namespace f4m_140d06b20 {
class BGSSaveLoadScrapBuffer
{
public:
    void AllocateBuffer(unsigned int auiSize);

    void* data;
    void* heap;
    unsigned int capacity;
};

void FUN_141b14580(void* heap, void* pData);

class BGSLoadGameBuffer
{
public:
    virtual void Unk00();
    void SetBufferSize(unsigned int auiSize);

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d06b20
void BGSLoadGameBuffer::SetBufferSize(unsigned int auiSize)
{
    BGSSaveLoadScrapBuffer* buffer = &Buffer;
    if (buffer->capacity < auiSize)
    {
        if (buffer->data)
        {
            FUN_141b14580(buffer->heap, buffer->data);
            buffer->data = 0;
            buffer->heap = 0;
            buffer->capacity = 0;
        }

        buffer->AllocateBuffer(auiSize);
    }

    iBufferSize = auiSize;
    iBufferPosition = 0;
}
}   // namespace f4m_140d06b20

// @f4 0x140d06ba0
namespace f4m_140d06ba0 {
extern void* DAT_145a73360;
void FUN_140cde480(void*);

void FUN_140d06ba0()
{
    FUN_140cde480(DAT_145a73360);
}
}   // namespace f4m_140d06ba0

// @f4 0x140d06bc0
namespace f4m_140d06bc0 {
struct Bytes3_FUN_140d06bc0 { uint8_t a, b, c; };

uint32_t FUN_140cff490(Bytes3_FUN_140d06bc0* v);

struct Reader_FUN_140d06bc0
{
    char pad0[8];
    char* buffer;       // 0x08
    char pad10[0x14];
    uint32_t pos;       // 0x24

    bool FUN_140d06bc0(uint32_t* out);
};

bool Reader_FUN_140d06bc0::FUN_140d06bc0(uint32_t* out)
{
    Bytes3_FUN_140d06bc0 v = {0, 0, 0};
    uint32_t p = pos;
    const Bytes3_FUN_140d06bc0* src = (const Bytes3_FUN_140d06bc0*)(p + buffer);
    v = *src;
    pos = p + 3;
    uint32_t r = FUN_140cff490(&v);
    *out = r;
    return (v.a || v.b || v.c) && r == 0;
}
}   // namespace f4m_140d06bc0

// @f4 0x140d06d40
namespace f4m_140d06d40 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
};

extern "C" void FUN_140d06c40(void* object, char* buffer);

void FUN_140d06d40(void* object, BSFixedString* result)
{
    char buffer[0x3f0];
    FUN_140d06c40(object, buffer);
    *result = buffer;
}
}   // namespace f4m_140d06d40

// @f4 0x140d06d80
namespace f4m_140d06d80 {
// The parsed description the reader fills.  src: reasoned name
struct ParsedDescription {
    char bytes[0x3F0];
};

// Reads the description from the source.  src: reasoned name
extern "C" void FUN_140d06c40(void* source, ParsedDescription* description);

// Applies the description to the target.  src: reasoned name
extern "C" void FUN_141b427f0(void* target, ParsedDescription* description);

// Reads the description and applies it to the target.  src: reasoned name
void FUN_140d06d80(void* source, void* target)
{
    ParsedDescription description;
    FUN_140d06c40(source, &description);
    FUN_141b427f0(target, &description);
}
}   // namespace f4m_140d06d80

// @f4 0x140d06dc0
namespace f4m_140d06dc0 {
// src: PC_PDB_2019 0x140d06dc0
// v18: off, then self=this, then Buffer.pData via implicit this ([rcx+8]), then add off.
// Case 0 reads through a second summed pointer so the tag peek is not reused.

class BGSSaveLoadScrapBuffer {
public:
	uint8_t* pData;
	uint8_t _pad[16];
};

class BGSLoadGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadScrapBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	unsigned int LoadVariableSizedValue();
};

unsigned int BGSLoadGameBuffer::LoadVariableSizedValue()
{
	unsigned int off = iBufferPosition;
	BGSLoadGameBuffer* self = this;
	uint8_t* p = Buffer.pData;
	p = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(p) + off);
	uint8_t* q = self->Buffer.pData;
	q = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(q) + off);
	switch (static_cast<int8_t>(*p) & 3) {
	case 0: {
		unsigned char cvalue = *q;
		unsigned int newPos = off + 1;
		self->iBufferPosition = newPos;
		return static_cast<unsigned int>(cvalue) >> 2;
	}
	case 1: {
		unsigned short svalue = *reinterpret_cast<unsigned short*>(p);
		unsigned int newPos = off + 2;
		self->iBufferPosition = newPos;
		return static_cast<unsigned int>(svalue) >> 2;
	}
	case 2: {
		unsigned int ivalue = *reinterpret_cast<unsigned int*>(p);
		self->iBufferPosition = off + 4;
		return ivalue >> 2;
	}
	}
	return 0;
}
}   // namespace f4m_140d06dc0

// @f4 0x140d06e20
namespace f4m_140d06e20 {
// Copies the next bytes of the save data into the caller's storage and moves the read position past them; the
// element size is not used here.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-in until include/ has the type (the buffer LoadGame receives, CommonLibF4 TESForms.h); the field
// names are our own words.
class BGSLoadFormBuffer
{
public:
    void FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize);

    uint8_t unknown000[0x8];
    const uint8_t* buffer;   // 08
    uint8_t unknown010[0x14];
    uint32_t position;       // 24
};

void BGSLoadFormBuffer::FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize)
{
    memcpy(data, buffer + position, size);
    position += size;
}
}   // namespace f4m_140d06e20

// @f4 0x140d06e60
namespace f4m_140d06e60 {
// addr: 0x140d06e60
// src: PC_PDB_2019 0x140d06e60
// src: reasoned from the loader layout, reads packed quaternions and expands them to rotation matrices

struct NiMatrix3_140d06e60 { float m[12]; };
struct NiQuaternion_140d06e60 { unsigned long long q[2]; };

extern "C" void FUN_1401a27b0(const NiQuaternion_140d06e60* self, NiMatrix3_140d06e60* out);

struct BGSLoadGameBuffer_140d06e60
{
    char pad00[8];
    char* Buffer;
    char pad10[0x14];
    unsigned int iBufferPosition;
};

void FUN_140d06e60(BGSLoadGameBuffer_140d06e60* self, NiMatrix3_140d06e60* out, unsigned int auiSize)
{
    unsigned int n = (unsigned int)(auiSize / 0x30ULL);
    if (n)
    {
        unsigned long long i = n;
        do
        {
            unsigned int pos = self->iBufferPosition;
            char* p = self->Buffer + pos;
            NiQuaternion_140d06e60 quat = *(NiQuaternion_140d06e60*)p;
            self->iBufferPosition = pos + 0x10;
            FUN_1401a27b0(&quat, out);
            ++out;
        } while (--i);
    }
}
}   // namespace f4m_140d06e60

// @f4 0x140d06ee0
namespace f4m_140d06ee0 {
// src: PC_PDB_2019 0x140d06ee0
struct NiPoint3A { uint8_t pad[0xc]; };

struct Buffer
{
    uint8_t pad[8];
    uint8_t* data;
    uint8_t pad2[0x14];
    uint32_t offset;
};

void BGSLoadGameBuffer_LoadData(Buffer* self, NiPoint3A* apData, unsigned int auiSize)
{
    unsigned int n = auiSize >> 4;
    for (unsigned int i = 0; i < n; ++i)
    {
        uint8_t* src = self->data + self->offset;
        uint8_t* dst = (uint8_t*)apData + i * 0x10;
        *(uint64_t*)dst = *(uint64_t*)src;
        *(uint32_t*)(dst + 8) = *(uint32_t*)(src + 8);
        self->offset += 0xc;
    }
}
}   // namespace f4m_140d06ee0

// @f4 0x140d06f20
namespace f4m_140d06f20 {
namespace BSUtilities
{
float FUN_141c94520(unsigned short half); // ConvertHalfToFloat
}

class ScrapHeap;

class BGSSaveLoadScrapBuffer
{
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;
};

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    void LoadDataHalf(float* apData, unsigned int auiSize);

private:
    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.pBuffer + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d06f20
void BGSLoadGameBuffer::LoadDataHalf(float* apData, unsigned int auiSize)
{
    const unsigned int count = auiSize / sizeof(float);
    for (unsigned int index = 0; index < count; ++index) {
        unsigned short half;
        LoadData(&half, sizeof(half));
        *apData++ = BSUtilities::FUN_141c94520(half);
    }
}
}   // namespace f4m_140d06f20

// @f4 0x140d06f80
namespace f4m_140d06f80 {
class NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiQuaternion {
public:
    float x;
    float y;
    float z;
    float w;
};

class BGSSaveLoadScrapBuffer {
public:
    uint8_t* data;
};

float FUN_141c94520(uint16_t value);
void FUN_1401a27b0(const NiQuaternion* quat, NiMatrix3* matrix);

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    BGSSaveLoadScrapBuffer Buffer;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.data + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }
    void LoadDataHalf(NiMatrix3* apData, unsigned int);
};

// src: PC_PDB_2019 0x140d06f80
void BGSLoadGameBuffer::LoadDataHalf(NiMatrix3* apData, unsigned int)
{
    NiQuaternion quat;
    float* out = &quat.x;
    for (unsigned int i = 0; i < 4; ++i) {
        uint16_t half;
        LoadData(&half, sizeof(half));
        out[i] = FUN_141c94520(half);
    }
    FUN_1401a27b0(&quat, apData);
}
}   // namespace f4m_140d06f80
