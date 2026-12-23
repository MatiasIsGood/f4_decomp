// src/f4staging/f4blk_140130000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>
#include <algorithm>
#include <type_traits>
#include <windows.h>
#include "Setting.h"
#include <string.h>

// @f4 0x140132000
namespace f4m_140132000 {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool FUN_140132000(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140132000

// @f4 0x140132020
namespace f4m_140132020 {
// TESFile: plugin file state. Only the members needed here are named; the rest of the object is padding.
// src: PDB 1.10.155
struct TESFile
{
    char pad[0x334];
    unsigned int m_Flags; // src: PDB 1.10.155
    void SetChecked(bool abChecked);
};

void TESFile::SetChecked(bool abChecked)
{
    if (abChecked)
        m_Flags |= 4u;
    else
        m_Flags &= 0xFFFFFFF3u;
}
}   // namespace f4m_140132020

// @f4 0x140132040
namespace f4m_140132040 {
uint32_t FUN_140132040(const void* file)
{
    const char* record = static_cast<const char*>(file);
    const uint32_t flags = *reinterpret_cast<const uint32_t*>(record + 0x334);
    const unsigned int checkedBit = 2;
    return (flags >> checkedBit) & 1u;
}
}   // namespace f4m_140132040

// @f4 0x140132060
namespace f4m_140132060 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x2;
    } else {
        fields[205] &= ~0x2;
    }
}
}   // namespace f4m_140132060

// @f4 0x140132080
namespace f4m_140132080 {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_140132080(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140132080

// @f4 0x1401320a0
namespace f4m_1401320a0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x8;
    } else {
        fields[205] &= ~0x8;
    }
}
}   // namespace f4m_1401320a0

// @f4 0x1401320c0
namespace f4m_1401320c0 {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool FUN_1401320c0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1401320c0

// @f4 0x1401320e0
namespace f4m_1401320e0 {
// FUN_1401320e0: sets or clears flag 0x80 of the flags at +0x334.
// src: reasoned (name unknown)
struct Object_1401320e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint32_t unk330;  // 330
    uint32_t flags;  // 334

    void FUN_1401320e0(bool a_set);
};

void Object_1401320e0::FUN_1401320e0(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80u;
    }
}
}   // namespace f4m_1401320e0

// @f4 0x140132100
namespace f4m_140132100 {
uint32_t FUN_140132100(const void* file)
{
    const char* record = static_cast<const char*>(file);
    const uint32_t flags = *reinterpret_cast<const uint32_t*>(record + 0x334);
    const unsigned int delocalizedBit = 7;
    return (flags >> delocalizedBit) & 1u;
}
}   // namespace f4m_140132100

// @f4 0x140132120
namespace f4m_140132120 {
struct Object;
struct Type1_50;

struct Object
{
	char pad00[0x50];
	Type1_50* p50;
	char pad58[0x264];
	unsigned int u2bc;
};

struct Type1_50
{
	char pad00[0x60];
	unsigned int u60;
	char pad64[0x11c];
	unsigned int u180;
};



float FUN_140132120(Object* apThis)
{
	Type1_50* v0 = apThis->p50;
	if (!v0)
	{
	return 0.0f;
	}
	unsigned int v1;
	v1 = v0->u60;
	if (v0->u60 == 0xffffffff)
	{
	v1 = v0->u180;
	}
	return (float)((__int64)((unsigned __int64)v1)) / (float)((__int64)((unsigned __int64)apThis->u2bc));
}
}   // namespace f4m_140132120

// @f4 0x140132170
namespace f4m_140132170 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};

class TESFile {
public:
    ~TESFile() throw();
    static void* operator new(size_t size) throw();
    static void operator delete(void* p) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
};
bool FUN_1401297b0(const BSSimpleList<TESFile*>* list);
void FUN_140124470(BSSimpleList<TESFile*>* list);
struct ListNodeDel {
    static void operator delete(void* p) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
};

// src: PC_PDB_2019 0x140132170
void FUN_140132170(BSSimpleList<TESFile*>* apFileList)
{
    MemoryContextScope scope(0x56);
    if (!FUN_1401297b0(apFileList)) do {
        TESFile* f = apFileList->m_item;
        MemoryContextScope inner(0x61);
        if (f) {
            f->~TESFile();
            TESFile::operator delete(f);
        }
        inner.Restore();
        BSSimpleList<TESFile*>* n = apFileList->m_pkNext;
        if (n) {
            apFileList->m_pkNext = n->m_pkNext;
            apFileList->m_item = n->m_item;
            n->m_pkNext = 0;
            FUN_140124470(n);
            ListNodeDel::operator delete(n);
        } else {
            apFileList->m_item = 0;
        }
    } while (!FUN_1401297b0(apFileList));
    scope.Restore();
}
}   // namespace f4m_140132170

// @f4 0x1401322b0
namespace f4m_1401322b0 {
struct ThreadData_1401322b0 {
    unsigned char m_unk00[0x40];
    unsigned int m_uiThreadID;
};

struct TESFile_1401322b0 {
    int m_lastError;
    TESFile_1401322b0* pThreadSafeParent;
    unsigned char m_threadSafeFileMap[0x30];
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
};

extern ThreadData_1401322b0* DAT_145aa4278;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// TESFile::OpenTES(apPath, apName, aeMode, abUnused)
bool FUN_14012e4a0(TESFile_1401322b0* apFile, const char* apPath, const char* apName, int aeMode, bool abUnused);

// TESFile::GetThreadSafeFileForThread(auiThreadID, auiBufferSize)
TESFile_1401322b0* FUN_140132b60(TESFile_1401322b0* apFile, unsigned int auiThreadID, unsigned int auiBufferSize);

// addr: 0x1401322b0
// src: reasoned from PC_PDB_2019 0x1401322b0, TESFile::GetThreadSafeFile(auiBufferSize)
TESFile_1401322b0* FUN_1401322b0(TESFile_1401322b0* apThis, unsigned int auiBufferSize)
{
    if (!apThis->m_pFile)
        FUN_14012e4a0(apThis, apThis->m_Path, apThis->m_Filename, 0, false);

    TESFile_1401322b0* pFile = apThis;
    for (;;)
    {
        TESFile_1401322b0* pParent = pFile->pThreadSafeParent;
        TESFile_1401322b0* pEnd = pParent;
        while (pEnd)
            pEnd = pEnd->pThreadSafeParent;
        if (!pParent)
            break;
        pFile = pFile->pThreadSafeParent;
        while (pFile && pFile->pThreadSafeParent)
            pFile = pFile->pThreadSafeParent;
    }

    if (GetCurrentThreadId() == DAT_145aa4278->m_uiThreadID)
        return pFile;

    return FUN_140132b60(pFile, GetCurrentThreadId(), auiBufferSize);
}
}   // namespace f4m_1401322b0

// @f4 0x140132360
namespace f4m_140132360 {
struct Node140132360 {
    void* item;
    Node140132360* next;
};

struct List140132360 {
    void* unk00;
    Node140132360* first;
};

// The last node of the list, or nothing when it is empty.
Node140132360* FUN_140132360(List140132360* list)
{
    Node140132360* node = list->first;
    while (node && node->next)
        node = node->next;
    return node;
}
}   // namespace f4m_140132360

// @f4 0x140132390
namespace f4m_140132390 {
// Does nothing (an empty override or callback).
void FUN_140132390()
{
}
}   // namespace f4m_140132390

// @f4 0x1401323a0
namespace f4m_1401323a0 {
// Does nothing (an empty override or callback).
void FUN_1401323a0()
{
}
}   // namespace f4m_1401323a0

// @f4 0x1401323b0
namespace f4m_1401323b0 {
struct InputValue
{
    void** vtable;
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
    int32_t type60;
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
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    void* unk180;
};

struct OutputState
{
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
    InputValue* input50;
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
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
};

// src: reasoned; records an input value and caches its status.
void FUN_1401323b0(OutputState* state, InputValue* input)
{
    state->input50 = input;
    if (input != 0)
    {
        int32_t inputType = input->type60;
        int64_t typeValue = inputType;
        if (inputType == -1)
            typeValue = reinterpret_cast<intptr_t>(input->unk180);
        state->unk2C0 = static_cast<uint32_t>(typeValue);
        state->unk2BC = reinterpret_cast<uint32_t (*)(InputValue*)>(input->vtable[11])(input);
    }
}
}   // namespace f4m_1401323b0

// @f4 0x140132490
namespace f4m_140132490 {
extern "C" void FUN_140132500(void* self);

struct FUN_140132490_Struct
{
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void* FUN_140132490(FUN_140132490_Struct* self)
{
    if (self->unk398 == nullptr) {
        FUN_140132500(self);
    }
    return self->unk398;
}
}   // namespace f4m_140132490

// @f4 0x140132740
namespace f4m_140132740 {
class TESFile;
class TESBitArrayFile;
class TESObjectCELL;
struct FORM_GROUP;
union _ULARGE_INTEGER;

enum TES_RETURN_CODE : int;
enum CHUNK_ID : unsigned int;

extern "C" {
extern const unsigned int DAT_1436d6810;
extern const unsigned int DAT_1436d7038;
}

// src: RTTI. Stream operations inferred from signatures and use.
class NiBinaryStream {
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual uint64_t DoRead(void* buffer, uint64_t size);

    uint64_t Read(void* buffer, uint64_t size)
    {
        const uint64_t bytesRead = DoRead(buffer, size);
        position += bytesRead;
        return bytesRead;
    }

private:
    uint64_t position;
};

// src: RTTI
class BSFile : public NiBinaryStream {
public:
    class PageCache;
};

// src: PC_PDB_2019 0x1401541f0
class TESForm {
public:
    static bool IsDefaultForm(unsigned int formID);
};

// src: PC_PDB_2019. Field names describe the serialized record header.
struct FORM {
    unsigned int type;
    unsigned int dataSize;
    unsigned int flags;
    unsigned int formID;
    unsigned int revision;
    unsigned short version;
    unsigned short versionControl;

};

// src: PC_PDB_2019. Field names describe the serialized file header.
struct FILE_HEADER {
    float version;
    unsigned int recordCount;
    unsigned int nextFormID;
};

// src: PC_PDB_2019 0x140132740
class TESFile {
public:
    // src: PC_PDB_2019 0x140131fa0
    void AdjustFormIDFileIndex(unsigned int& formID) const;

protected:
    bool ReadFormHeader();

private:
    // src: Reasoned from the one-based lookup in the file's master list.
    const TESFile* GetMasterFile(unsigned int masterNumber) const
    {
        if (masterNumber > iMasterCount) {
            return nullptr;
        }
        return masterNumber == 0 ? this : m_pMasterPtrs[masterNumber - 1];
    }

    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    std::aligned_storage<48, 8>::type ThreadSafeFileMap;
    BSFile::PageCache* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned int m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    FORM m_saveform;
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    BSSimpleList<FORM_GROUP*> m_grouplist;
    bool bHasGroups;
    std::aligned_storage<32, 8>::type m_FileInfo;
    FILE_HEADER fileHeaderInfo;
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
};

// src: PC_PDB_2019 0x140132740
bool TESFile::ReadFormHeader()
{
    if (!m_pFile) {
        return false;
    }

    if (m_pFile->Read(&m_currentform, sizeof(m_currentform)) != sizeof(m_currentform)) {
        std::fill_n(
            reinterpret_cast<unsigned char*>(&m_currentform), sizeof(m_currentform), static_cast<unsigned char>(0));
        return false;
    }

    if (m_currentform.type != DAT_1436d6810 && m_currentform.type != DAT_1436d7038) {
        const TESFile* sourceFile = nullptr;
        if (m_pMasterPtrs) {
            sourceFile = GetMasterFile((m_currentform.formID >> 24) + 1);
        }
        const unsigned int formID = m_currentform.formID;
        if (sourceFile == nullptr) {
            sourceFile = this;
        }
        if (!TESForm::IsDefaultForm(formID)) {
            sourceFile->AdjustFormIDFileIndex(m_currentform.formID);
        }
    }
    return true;
}
}   // namespace f4m_140132740

// @f4 0x140132830
namespace f4m_140132830 {
extern unsigned int DAT_1436d6810;

class BSFile {
public:
    virtual ~BSFile();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual unsigned long long Read(void* pBuffer, unsigned long long uiBytes);

    unsigned long long uiPosition;   // advanced by every read
};

struct CHUNK_HEADER {
    unsigned int uiID;
    unsigned short usSize;
};

class TESFile {
public:
    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    void* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiCurrentFormType;   // m_currentform
    unsigned int uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned int uiCurrentFormFlags;   // m_currentform
    unsigned int uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2AC;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int m_currentchunkID;
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    unsigned int uiUnknown2CC;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D0;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D8;   // m_saveform, meaning unknown
    unsigned int uiUnknown2E0;   // m_saveform, meaning unknown
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    unsigned long long uiUnknown2F0;   // m_grouplist, meaning unknown
    unsigned long long uiUnknown2F8;   // m_grouplist, meaning unknown
    bool bHasGroups;
    unsigned long long uiUnknown308;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown310;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown318;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown320;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown328;   // fileHeaderInfo, meaning unknown
    unsigned int uiUnknown330;   // fileHeaderInfo, meaning unknown
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
    unsigned long long uiUnknown368;   // DeletedFormTime, meaning unknown
    unsigned char cCompileIndex;
    unsigned short sSmallFileCompileIndex;
    unsigned long long uiUnknown378;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown380;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown388;   // cSummary, meaning unknown
    unsigned long long uiUnknown390;   // cSummary, meaning unknown
    char* pDecompressedFormBuffer;
    unsigned int iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    unsigned int iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;

    bool NextChunk();
    bool GetChunkData(void* pData, unsigned int uiSize);

protected:
    bool ReadChunkHeader();
    void DecompressCurrentForm();
};

// src: PC_PDB_2019 0x140132830
bool TESFile::ReadChunkHeader()
{
    CHUNK_HEADER tempchunk;
    unsigned int tempint;
    bool bRead = true;

    if (uiCurrentFormType != DAT_1436d6810 && (uiCurrentFormFlags & 0x40000)) {
        unsigned int uiOffset = m_formoffset;
        if (!pDecompressedFormBuffer)
            DecompressCurrentForm();
        if (pDecompressedFormBuffer && uiOffset < iDecompressedFormBufferSize) {
            const CHUNK_HEADER* pHeader = reinterpret_cast<const CHUNK_HEADER*>(pDecompressedFormBuffer + uiOffset);
            tempchunk.uiID = pHeader->uiID;
            tempchunk.usSize = pHeader->usSize;
        } else {
            bRead = false;
        }
    } else {
        BSFile* pFile = m_pFile;
        unsigned long long uiRead = pFile->Read(&tempchunk, 6);
        pFile->uiPosition += uiRead;
        if (uiRead != 6)
            bRead = false;
    }

    if (!bRead) {
        m_currentchunkID = 0;
        m_actualChunkSize = 0;
        return false;
    }

    m_currentchunkID = tempchunk.uiID;
    m_actualChunkSize = tempchunk.usSize;
    if (tempchunk.uiID == 0x58585858) {
        tempint = 0;
        GetChunkData(&tempint, 4);
        NextChunk();
        m_actualChunkSize = tempint;
    }
    return true;
}
}   // namespace f4m_140132830

// @f4 0x140132930
namespace f4m_140132930 {
union _ULARGE_INTEGER {
    unsigned long long QuadPart;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedContext {
    explicit ScopedContext(uint32_t aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
    ~ScopedContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

extern "C" void FUN_141b0f450(char* apBuffer, uint32_t* apFence);
extern "C" void FUN_141b0f2e0(void* apManager, void* apPtr, bool aImmediately);
extern "C" void FUN_140136440(BSSimpleList<char*>* apList, void* aCallback, void* aParam);
extern "C" void FUN_140136510(BSSimpleList<_ULARGE_INTEGER*>* apList, void* aCallback, void* aParam);

class TESFile {
    unsigned char preFields[0x338];
protected:
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;

    void ClearMasterLists();
};

// src: PC_PDB_2019 0x140132930
void TESFile::ClearMasterLists()
{
    ScopedContext scope(0x61);

    while (listMasters.m_item) {
        char* masterName = listMasters.m_item;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, masterName, false);

        BSSimpleList<char*>* node = listMasters.m_pkNext;
        if (node) {
            listMasters.m_pkNext = node->m_pkNext;
            listMasters.m_item = node->m_item;
            node->m_pkNext = 0;
            FUN_140136440(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        } else {
            listMasters.m_item = 0;
        }
    }

    while (listMastersData.m_item) {
        _ULARGE_INTEGER* masterData = listMastersData.m_item;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, masterData, false);

        BSSimpleList<_ULARGE_INTEGER*>* node = listMastersData.m_pkNext;
        if (node) {
            listMastersData.m_pkNext = node->m_pkNext;
            listMastersData.m_item = node->m_item;
            node->m_pkNext = 0;
            FUN_140136510(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        } else {
            listMastersData.m_item = 0;
        }
    }

    iMasterCount = 0;
}
}   // namespace f4m_140132930

// @f4 0x140132e00
namespace f4m_140132e00 {
extern "C" __declspec(dllimport) int* __cdecl _errno(void);

class Stream_140132e00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t Write(void* buffer, uint64_t size);   // 0x30
    uint64_t position;      // 0x08
};

struct Writer_140132e00
{
    int FUN_140132e00(void* buffer, uint32_t size);

    int error;              // 0x00
    char pad[0x4c];
    Stream_140132e00* stream;   // 0x50
};

int Writer_140132e00::FUN_140132e00(void* buffer, uint32_t size)
{
    if (buffer) {
        Stream_140132e00* s = stream;
        uint64_t written = s->Write(buffer, size);
        s->position += written;
        if (written < size) {
            _errno();
            error = 10;
            return 10;
        }
    }
    error = 0;
    return 0;
}
}   // namespace f4m_140132e00

// @f4 0x140132e70
namespace f4m_140132e70 {
class BSFile
{
public:
    bool ChangeBufferSize(uint64_t aulNewSize);
};

class TESFile
{
public:
    void ChangeBufferSize(int aiNewSize);

    uint64_t uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    uint64_t uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];   // real fixed-size buffer
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
};

extern SettingT<INISettingCollection> fMasterFilePreLoadMB;

// src: PC_PDB_2019 0x140132e70
void TESFile::ChangeBufferSize(int aiNewSize)
{
    switch (aiNewSize)
    {
    case -3:
        m_uiBufferAllocSize = (uint32_t)(fMasterFilePreLoadMB.uValue.f * 1024.0f * 1024.0f);
        if (m_pFile->ChangeBufferSize(m_uiBufferAllocSize))
            return;
    case -2:
        m_uiBufferAllocSize = 0x10000;
        if (m_pFile->ChangeBufferSize(0x10000))
            return;
    case -1:
        // The game tests the name and searches it for "esm" but does not use the result.
        if (m_Filename)
            strstr(m_Filename, "esm");
        m_uiBufferAllocSize = 0x10000;
        if (m_pFile->ChangeBufferSize(0x10000))
            return;
    default:
        m_uiBufferAllocSize = aiNewSize;
        m_pFile->ChangeBufferSize((uint32_t)aiNewSize);
    }
}
}   // namespace f4m_140132e70

// @f4 0x140132f40
namespace f4m_140132f40 {
// Always true (a trivial override).
bool FUN_140132f40()
{
    return true;
}
}   // namespace f4m_140132f40

// @f4 0x140132f50
namespace f4m_140132f50 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x20;
    } else {
        fields[205] &= ~0x20;
    }
}
}   // namespace f4m_140132f50

// @f4 0x140132f70
namespace f4m_140132f70 {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool FUN_140132f70(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140132f70

// @f4 0x140132f90
namespace f4m_140132f90 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct TransientFormIDEntry_140132f90 {
    uint32_t id;
    uint32_t type;
    TransientFormIDEntry_140132f90* next;
};

struct TransientFormIDTable_140132f90 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t unk10;
    uint32_t unk14;
    TransientFormIDEntry_140132f90* pSentinel;
    void* unk20;
    TransientFormIDEntry_140132f90* pEntries;

    TransientFormIDEntry_140132f90* Find(uint32_t auiKey) const {
        uint32_t uiHash;
        FUN_141b107a0(&uiHash, auiKey, 0);
        if (!pEntries)
            return 0;
        TransientFormIDEntry_140132f90* pEntry = &pEntries[uiHash & (uiSize - 1)];
        if (!pEntry || !pEntry->next)
            return 0;
        TransientFormIDEntry_140132f90* pFound = 0;
        do {
            if (pEntry->id == auiKey) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    bool FindValue(uint32_t auiKey, uint32_t* apOut) const {
        TransientFormIDEntry_140132f90* pEntry = Find(auiKey);
        if (pEntry) {
            *apOut = pEntry->type;
            return true;
        }
        return false;
    }
};

extern TransientFormIDTable_140132f90 DAT_1436d5958;

enum ENUM_FORM_ID : uint32_t {};

class TESFile {
public:
    static ENUM_FORM_ID GetTypeForTransientFormID(unsigned int auiID);
};

// src: PC_PDB_2019 0x140132f90
ENUM_FORM_ID TESFile::GetTypeForTransientFormID(unsigned int auiID)
{
    uint32_t uiType = 0;
    DAT_1436d5958.FindValue(auiID, &uiType);
    return ENUM_FORM_ID(uiType);
}
}   // namespace f4m_140132f90
