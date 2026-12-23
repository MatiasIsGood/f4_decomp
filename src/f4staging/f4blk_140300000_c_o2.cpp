// src/f4staging/f4blk_140300000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14030c030
namespace f4m_14030c030 {
class TESFile
{
public:
    bool IsCompiledFile() const;
    void AdjustFormIDFileIndex(uint32_t& aiFormID) const;
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);
};

// Array of file pointers as laid out in TESFileCollection.
struct TESFileArray
{
    TESFile** pData;      // +0x00
    uint32_t uiCapacity;  // +0x08
    uint32_t uiPad0c;     // +0x0c
    uint32_t uiSize;      // +0x10
};

struct TESFileCollection
{
    TESFileArray Files;       // +0x00
    TESFileArray SmallFiles;  // +0x18
};

namespace BSStreamer
{
    class ScrapStreamer
    {
    public:
        template <class T>
        void Read(T& arValue) const
        {
            for (uint32_t i = 0; i < sizeof(T); ++i)
                ((uint8_t*)&arValue)[i] = *pCurrent++;
        }

        void* pBuffer;               // +0x00
        uint64_t uiSize;             // +0x08
        mutable uint8_t* pCurrent;   // +0x10
        uint64_t uiUnk18;            // +0x18
    };

    class BGSFormStreamer
    {
    public:
        void ReadForm(TESForm*& arpForm) const;

        ScrapStreamer Streamer;   // +0x00
        TESFileCollection Files;  // +0x20
        bool bMissingFiles;       // +0x50
    };
}

// src: PC_PDB_2019 0x14030c030
void BSStreamer::BGSFormStreamer::ReadForm(TESForm*& arpForm) const
{
    TESForm* pForm = 0;
    uint32_t id = 0;
    Streamer.Read(id);
    if (id) {
        TESFile* pFile = 0;
        uint32_t uiIndex = id >> 24;
        if (uiIndex == 0xFE) {
            uiIndex = (id >> 12) & 0xFFF;
            if (uiIndex < Files.SmallFiles.uiSize)
                pFile = Files.SmallFiles.pData[uiIndex];
        } else if (uiIndex < Files.Files.uiSize) {
            pFile = Files.Files.pData[uiIndex];
        }
        if (pFile && pFile->IsCompiledFile()) {
            pFile->AdjustFormIDFileIndex(id);
            pForm = TESForm::GetFormByNumericID(id);
        }
    }
    arpForm = pForm;
}
}   // namespace f4m_14030c030

// @f4 0x14030c140
namespace f4m_14030c140 {
extern "C" {
    void FUN_14030c4e0(void* param_rcx, void* param_rdx);
}

int32_t FUN_14030c140(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rdx_adj = (void*)((uint8_t*)param_rdx + 0x70);

    FUN_14030c4e0(param_rcx_deref, param_rdx_adj);

    return 1;
}
}   // namespace f4m_14030c140

// @f4 0x14030c170
namespace f4m_14030c170 {
extern "C" {
    void FUN_14030c4e0(void* param_rcx, void* param_rdx);
}

int32_t FUN_14030c170(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rdx_adj = (void*)((uint8_t*)param_rdx + 0x70);

    FUN_14030c4e0(param_rcx_deref, param_rdx_adj);

    return 1;
}
}   // namespace f4m_14030c170

// @f4 0x14030c1a0
namespace f4m_14030c1a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030c1a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030c1a0

// @f4 0x14030c230
namespace f4m_14030c230 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14030c230(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14030c230

// @f4 0x14030c250
namespace f4m_14030c250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14030c250(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14030c250

// @f4 0x14030c280
namespace f4m_14030c280 {
// addr: 0x14030c360
// src: public symbol name, PC_PDB_2019 0x14030c360
// BSTArray<TESFile*>::ForEach with a functor that streams each file name
// as a length prefixed, null terminated string.

struct TESFile_14030c360
{
    char pad00[0x70];
    char cFileName[0x104];   // 0x70
};

struct FormStream_14030c360
{
    char pad00[0x10];
    char* pCursor;           // 0x10

    void WriteBytes(const void* apData, unsigned int auiSize)
    {
        const char* pBytes = (const char*)apData;
        for (unsigned int i = 0; i < auiSize; ++i)
        {
            *pCursor = pBytes[i];
            ++pCursor;
        }
    }
};

struct WriteFileNameFunctor_14030c360
{
    FormStream_14030c360* pStream;   // 0x00

    void operator()(TESFile_14030c360* apFile) const
    {
        FormStream_14030c360* pOut = pStream;
        const char* pName = apFile->cFileName;
        unsigned int uiLength = (unsigned int)strlen(pName) + 1;
        pOut->WriteBytes(&uiLength, sizeof(uiLength));
        pOut->WriteBytes(pName, uiLength);
    }
};

struct FileIterator_14030c360
{
    TESFile_14030c360** pCurrent;

    FileIterator_14030c360(TESFile_14030c360** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FileIterator_14030c360& arOther) const { return pCurrent != arOther.pCurrent; }
    FileIterator_14030c360& operator++() { ++pCurrent; return *this; }
    TESFile_14030c360*& operator*() const { return *pCurrent; }
};

struct FileArray_14030c360
{
    TESFile_14030c360** pData;   // 0x00
    unsigned int uiCapacity;     // 0x08
    unsigned int uiPad0C;        // 0x0c
    unsigned int uiSize;         // 0x10

    FileIterator_14030c360 begin() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData;
        return FileIterator_14030c360(pResult);
    }

    FileIterator_14030c360 end() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData + uiSize;
        return FileIterator_14030c360(pResult);
    }

    int FUN_14030c280(const WriteFileNameFunctor_14030c360& arFunctor) const;
};

int FileArray_14030c360::FUN_14030c280(const WriteFileNameFunctor_14030c360& arFunctor) const
{
    FileIterator_14030c360 kIter = begin();
    FileIterator_14030c360 kEnd = end();
    for (; kIter != kEnd; ++kIter)
        arFunctor(*kIter);
    return 1;
}
}   // namespace f4m_14030c280

// @f4 0x14030c360
namespace f4m_14030c360 {
// addr: 0x14030c360
// src: public symbol name, PC_PDB_2019 0x14030c360
// BSTArray<TESFile*>::ForEach with a functor that streams each file name
// as a length prefixed, null terminated string.

struct TESFile_14030c360
{
    char pad00[0x70];
    char cFileName[0x104];   // 0x70
};

struct FormStream_14030c360
{
    char pad00[0x10];
    char* pCursor;           // 0x10

    void WriteBytes(const void* apData, unsigned int auiSize)
    {
        const char* pBytes = (const char*)apData;
        for (unsigned int i = 0; i < auiSize; ++i)
        {
            *pCursor = pBytes[i];
            ++pCursor;
        }
    }
};

struct WriteFileNameFunctor_14030c360
{
    FormStream_14030c360* pStream;   // 0x00

    void operator()(TESFile_14030c360* apFile) const
    {
        FormStream_14030c360* pOut = pStream;
        const char* pName = apFile->cFileName;
        unsigned int uiLength = (unsigned int)strlen(pName) + 1;
        pOut->WriteBytes(&uiLength, sizeof(uiLength));
        pOut->WriteBytes(pName, uiLength);
    }
};

struct FileIterator_14030c360
{
    TESFile_14030c360** pCurrent;

    FileIterator_14030c360(TESFile_14030c360** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FileIterator_14030c360& arOther) const { return pCurrent != arOther.pCurrent; }
    FileIterator_14030c360& operator++() { ++pCurrent; return *this; }
    TESFile_14030c360*& operator*() const { return *pCurrent; }
};

struct FileArray_14030c360
{
    TESFile_14030c360** pData;   // 0x00
    unsigned int uiCapacity;     // 0x08
    unsigned int uiPad0C;        // 0x0c
    unsigned int uiSize;         // 0x10

    FileIterator_14030c360 begin() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData;
        return FileIterator_14030c360(pResult);
    }

    FileIterator_14030c360 end() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData + uiSize;
        return FileIterator_14030c360(pResult);
    }

    int FUN_14030c360(const WriteFileNameFunctor_14030c360& arFunctor) const;
};

int FileArray_14030c360::FUN_14030c360(const WriteFileNameFunctor_14030c360& arFunctor) const
{
    FileIterator_14030c360 kIter = begin();
    FileIterator_14030c360 kEnd = end();
    for (; kIter != kEnd; ++kIter)
        arFunctor(*kIter);
    return 1;
}
}   // namespace f4m_14030c360

// @f4 0x14030c460
namespace f4m_14030c460 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t destSize, const char* src);

struct Cls_14030c460 {
    uint8_t unk00[0x10];
    const char* cursor;
};

extern "C" Cls_14030c460* FUN_14030c460(Cls_14030c460* self, char* dest)
{
    const char* r8 = self->cursor;
    char buf[4];
    buf[0] = *r8;
    ++r8;
    self->cursor = r8;
    ++r8;
    buf[1] = *(r8 - 1);
    self->cursor = r8;
    ++r8;
    buf[2] = *(r8 - 1);
    self->cursor = r8;
    buf[3] = *r8;
    ++r8;
    uint32_t len = *reinterpret_cast<uint32_t*>(buf);
    self->cursor = r8;
    if (len != 0) {
        strcpy_s(dest, len, self->cursor);
        self->cursor += len;
    }
    return self;
}
}   // namespace f4m_14030c460

// @f4 0x14030c4e0
namespace f4m_14030c4e0 {
// addr: 0x14030c4e0
// src: PC_PDB_2019 0x14030c4e0
// src: public symbols, BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<
struct BaseT_14030c4e0 {
    void* pad0;
    void* pad8;
    unsigned char* pLoc;
    unsigned short usVersion;
};

BaseT_14030c4e0& FUN_14030c4e0(BaseT_14030c4e0* self, const char* apValue) {
    unsigned int uilen = (unsigned int)strlen(apValue) + 1;
    const unsigned char* p = (const unsigned char*)&uilen;
    for (unsigned int i = 0; i < sizeof(uilen); ++i) {
        *self->pLoc = *p++;
        ++self->pLoc;
    }
    p = (const unsigned char*)apValue;
    for (unsigned int j = 0; j < uilen; ++j) {
        *self->pLoc = *p++;
        ++self->pLoc;
    }
    return *self;
}
}   // namespace f4m_14030c4e0

// @f4 0x14030c560
namespace f4m_14030c560 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14030c560(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030c560

// @f4 0x14030c580
namespace f4m_14030c580 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14030c580(void **item);
};

bool HolderStub::FUN_14030c580(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14030c580

// @f4 0x14030c5c0
namespace f4m_14030c5c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14030c5c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030c5c0

// @f4 0x14030c5e0
namespace f4m_14030c5e0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14030c5e0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14030c5e0

// @f4 0x14030c640
namespace f4m_14030c640 {
// FUN_14030c640: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14030c640;

class Checker_14030c640 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14030c640* a_item);  // 20
};

struct Callback_14030c640 {
    bool*              result;   // 00
    Checker_14030c640* checker;  // 08

    uint32_t FUN_14030c640(void* a_key, Item_14030c640* a_item);
};

uint32_t Callback_14030c640::FUN_14030c640(void* a_key, Item_14030c640* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14030c640

// @f4 0x14030c880
namespace f4m_14030c880 {
extern uint8_t DAT_142c4bf38[];
extern uint8_t DAT_142c74a68[];
extern uint8_t DAT_142c74da8[];
extern uint8_t DAT_142c74df8[];
extern uint8_t DAT_142c74e58[];
extern uint8_t DAT_142c74eb8[];
extern uint8_t DAT_142c74ef8[];
extern uint8_t DAT_142c74f38[];
extern uint8_t DAT_142c74f78[];
extern uint8_t DAT_142c74fb8[];
extern uint8_t DAT_142c74ff8[];
extern uint8_t DAT_142c75040[];
extern uint8_t DAT_142c75068[];
extern void FUN_140052c90(uint64_t);
extern void FUN_140139580(uint64_t);
extern void FUN_140140f30(uint64_t);
extern void FUN_140142580(uint64_t);
extern void FUN_140146e10(uint64_t);
extern void FUN_14015fd60(uint64_t);
extern void FUN_1401690c0(uint64_t);
extern void FUN_140169a50(uint64_t);
extern void FUN_14016a200(uint64_t);
extern void FUN_140324400(uint64_t);
extern void FUN_141b427e0(uint64_t);

void FUN_14030c880(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c74a68);
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c74da8);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142c74df8);
  argument1[0x17] = reinterpret_cast<uint64_t>(DAT_142c74e58);
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c74eb8);
  argument1[0x1c] = reinterpret_cast<uint64_t>(DAT_142c74ef8);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c74f38);
  argument1[0x20] = reinterpret_cast<uint64_t>(DAT_142c74f78);
  argument1[0x23] = reinterpret_cast<uint64_t>(DAT_142c74fb8);
  argument1[0x26] = reinterpret_cast<uint64_t>(DAT_142c74ff8);
  argument1[0x27] = reinterpret_cast<uint64_t>(DAT_142c75040);
  argument1[0x2a] = reinterpret_cast<uint64_t>(DAT_142c75068);
  FUN_14015fd60((uint64_t)(argument1 + 0x30));
  FUN_141b427e0((uint64_t)(argument1 + 0x2f));
  FUN_14016a200((uint64_t)(argument1 + 0x2a));
  FUN_140140f30((uint64_t)(argument1 + 0x26));
  argument1[0x23] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140146e10((uint64_t)(argument1 + 0x20));
  FUN_140139580((uint64_t)(argument1 + 0x1e));
  FUN_140169a50((uint64_t)(argument1 + 0x1c));
  FUN_140142580((uint64_t)(argument1 + 0x19));
  FUN_1401690c0((uint64_t)(argument1 + 0x17));
  FUN_140052c90((uint64_t)(argument1 + 0xf));
  FUN_141b427e0((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140324400((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14030c880

// @f4 0x14030ca10
namespace f4m_14030ca10 {
extern "C" void FUN_1401b2e60(void* p, int zero);

struct Blk14030ca10 {
    void* f00; void* f08; void* f10; void* f18;
    void* f20; void* f28; void* f30; void* f38;
};

struct Cb14030ca10 {
    virtual void s0() {}
    virtual void s1() {}
    virtual void invoke() {}
};

struct Self14030ca10 {
    Blk14030ca10 b0, b1, b2, b3, b4, b5, b6;
};

void FUN_14030ca10(Self14030ca10* self)
{
    self->b5.f20 = nullptr;
    self->b5.f28 = nullptr;
    self->b5.f30 = nullptr;
    FUN_1401b2e60(&self->b5.f38, 0);
    ((Cb14030ca10*)((char*)self + 0x180))->invoke();
}
}   // namespace f4m_14030ca10

// @f4 0x14030ca60
namespace f4m_14030ca60 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned char threadFileMap[0x30];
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

struct ScratchChunk
{
    void* data;
};

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};


struct BoundAmmo : ObjectForm { char boundData[0x48]; };
struct Icon { void** dispatch; const char* path; };
struct MessageIcon { void** dispatch; const char* path; char iconData[0x18]; };
struct Destructible { void** dispatch; void* data; void* flags; };
struct EquipSounds { uint64_t pickup, drop; };
struct AmmoData { uint64_t projectile; unsigned health; unsigned char flags; float damage; };
struct AmmoRecord { unsigned projectile; unsigned char flags; float damage; unsigned health; };
struct Ammo : BoundAmmo, FullNameComponent, ModelComponent, Icon, MessageIcon, Destructible, EquipSounds, DescriptionComponent {
    char keywordData[0x30];
    AmmoData ammo;
    uint64_t shortName;
    ModelComponent casing;
    bool FUN_14030ca60(PluginFile*);
};
extern __declspec(thread) int32_t DAT_146a8c9c0;
unsigned char FUN_1401312a0(PluginFile*);
void FUN_1401523a0(Ammo*,PluginFile*,void*,unsigned);
void FUN_1401601e0(ModelComponent*,PluginFile*);
void FUN_140131a50(PluginFile*,void*);
void FUN_1401b30b0(void*,PluginFile*);
void FUN_140169570(Icon*,PluginFile*);
void FUN_140142610(MessageIcon*,PluginFile*);
void FUN_1401410d0(void*,PluginFile*);
void FUN_140139650(Destructible*,PluginFile*);
void FUN_140154520(Ammo*, PluginFile*);
void FUN_140153d70(Ammo*, bool);
int32_t FUN_1401316e0(PluginFile*);
bool FUN_140131730(PluginFile*);
bool FUN_1401317f0(PluginFile*, void*, uint32_t);
void FUN_140154230(Ammo*, PluginFile*);
void FUN_14014fc20(DescriptionComponent*, PluginFile*);
void FUN_1401600f0(ModelComponent*, PluginFile*);
void FUN_141b0ecc0(ScratchChunk*, uint64_t, uint64_t);
void FUN_141b0ed40(ScratchChunk*);
void FUN_140159870(FullNameComponent*, PluginFile*);
void FUN_140051400(void*, PluginFile*);
void FUN_1401544d0(Ammo*, PluginFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kDESC = 0x43534544,
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kFULL = 0x4c4c5546,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kNAM2 = 0x324d414e,
    kNAM1 = 0x314d414e,
    kDAMC = 0x434d4144,
    kDSTD = 0x44545344,
    kDEST = 0x54534544,
    kICON = 0x4e4f4349,
    kMICO = 0x4f43494d,
    kKSIZ = 0x5a49534b,
    kYNAM = 0x4d414e59,
    kZNAM = 0x4d414e5a,
    kONAM = 0x4d414e4f,
    kDNAM = 0x4d414e44
};

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool Ammo::FUN_14030ca60(PluginFile* file)
{
    if(FUN_1401312a0(file)!=44) return false;
    FUN_140154520(this, file);
    FUN_140153d70(this, false);

    int32_t chunk = FUN_1401316e0(file);


    typedef void (*ReadComponent)(Ammo*, PluginFile*);
    typedef void (*SetEditorID)(Ammo*, const char*);
    typedef void* (*GetObjectTemplate)(Ammo*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            FUN_140154230(this, file);
            break;
        case kDESC:
            FUN_14014fc20(static_cast<DescriptionComponent*>(this), file);
            break;
        case kMODC: {
            float colorRemap = 0.0f;
            FUN_1401317f0(file, &colorRemap, sizeof(colorRemap));
            static_cast<ModelComponent*>(this)->colorRemapScale = colorRemap;
            break;
        }
        case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            FUN_1401600f0(static_cast<ModelComponent*>(this), file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            FUN_141b0ecc0(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            FUN_1401317f0(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            FUN_141b0ed40(&text);
            context.Leave();
            break;
        }
        case kFULL:
            FUN_140159870(static_cast<FullNameComponent*>(this), file);
            break;
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                FUN_140051400(objectTemplate, file);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            FUN_1401317f0(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            FUN_1401544d0(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kDATA:
            if(file->formVersion<62) FUN_1401523a0(this,file,&ammo,24);
            else FUN_1401523a0(this,file,0,0);
            break;
        case kNAM2:
            if(file->chunkSize) FUN_1401601e0(&casing,file);
            break;
        case kNAM1:
            if(file->chunkSize) {
                ScratchChunk buffer;
                FUN_141b0ecc0(&buffer,file->chunkSize,8);
                void* text=buffer.data;
                FUN_140131a50(file,text);
                typedef void (*SetPath)(ModelComponent*,void*);
                reinterpret_cast<SetPath>(casing.dispatch[8])(&casing,text);
                FUN_141b0ed40(&buffer);
            }
            break;
        case kDAMC: case kDSTD: case kDEST:
            FUN_140139650(static_cast<Destructible*>(this),file); break;
        case kICON: FUN_140169570(static_cast<Icon*>(this),file); break;
        case kMICO: FUN_140142610(static_cast<MessageIcon*>(this),file); break;
        case kKSIZ: FUN_1401410d0(keywordData,file); break;
        case kYNAM: { unsigned id=0; FUN_1401317f0(file,&id,4); pickup=id; break; }
        case kZNAM: { unsigned id=0; FUN_1401317f0(file,&id,4); drop=id; break; }
        case kONAM: FUN_1401b30b0(&shortName,file); break;
        case kDNAM: {
            AmmoRecord record; record.projectile=0; record.flags=0; record.damage=0.f; record.health=0;
            FUN_1401317f0(file,&record,sizeof(record));
            ammo.flags=record.flags;
            ammo.damage=record.damage;
            ammo.health=record.health;
            ammo.projectile=record.projectile;
            break;
        }
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }

    return true;
}
}   // namespace f4m_14030ca60

// @f4 0x14030cfc0
namespace f4m_14030cfc0 {
uint64_t FUN_140153d70(uint64_t, uint8_t);
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cef10[];
extern unsigned char DAT_1436cb140[];

void FUN_14030cfc0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x160);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult361 = FUN_140153690(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
            const uint32_t value541 = outputValue1;
            const uint64_t callResult581 = FUN_140152c90(value541);
            const uint64_t callResult901 = FUN_142936c62(callResult581, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cef10), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x160) = callResult901;
        }
        FUN_140153d70(arg1, 1);
    }
}
}   // namespace f4m_14030cfc0
