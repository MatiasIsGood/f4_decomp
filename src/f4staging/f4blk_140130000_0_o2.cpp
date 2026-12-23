// src/f4staging/f4blk_140130000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSimpleList.h"
#include <windows.h>
#include <stdint.h>
#include <new>

// @f4 0x1401301c0
namespace f4m_1401301c0 {
struct Node_1401301c0
{
    const char* name;
    Node_1401301c0* next;
};

struct Owner_1401301c0
{
    char pad[0x338];
    Node_1401301c0 head;   // 0x338

    bool FUN_1401301c0(const char* str);
};

bool Owner_1401301c0::FUN_1401301c0(const char* str)
{
    Node_1401301c0* node = &head;
    if (node)
    {
        for (;;)
        {
            if (!node->next && !node->name)
                return false;
            if (_stricmp(node->name, str) == 0)
                return true;
            node = node->next;
            if (!node)
                return false;
        }
    }
    return false;
}
}   // namespace f4m_1401301c0

// @f4 0x140130230
namespace f4m_140130230 {
int BSsprintf(char* buffer, size_t size, const char* format, ...);

class TESFile {
public:
    unsigned char pad00[0x338];
    BSSimpleList<char*> listMasters;
    BSSimpleList<ULARGE_INTEGER*> listMastersData;
    unsigned char pad358[0x68];

    bool MastersChanged();
};

// src: PC_PDB_2019 0x140130230
bool TESFile::MastersChanged()
{
    bool changed = false;
    auto name = &listMasters;
    auto data = &listMastersData;
    while (name && name->m_item && data && data->m_item) {
        char message[MAX_PATH];
        WIN32_FIND_DATAA fdata;
        BSsprintf(message, sizeof(message), "%s", name->m_item);
        const ULARGE_INTEGER* saved = data->m_item;
        HANDLE handle = FindFirstFileA(message, &fdata);
        if (handle != INVALID_HANDLE_VALUE) {
            FindClose(handle);
            if (fdata.nFileSizeLow != saved->LowPart || fdata.nFileSizeHigh != saved->HighPart)
                changed = true;
        } else if (saved->LowPart || saved->HighPart) {
            changed = true;
        }
        name = name->m_pkNext;
        data = data->m_pkNext;
    }
    return changed;
}
}   // namespace f4m_140130230

// @f4 0x140130310
namespace f4m_140130310 {
class TESDataHandler;
class TESFile;

extern TESDataHandler* DAT_1458cf080;
TESFile* FUN_140115390(TESDataHandler* dataHandler, const char* fileName);

// src: reasoned name for a link in the list of master filenames
struct MasterFileEntry {
    const char* fileName;
    MasterFileEntry* next;
};

// src: modding community
class TESFile {
public:
    bool HasAllMasters() const;

private:
    // File state preceding the paths.
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    char fileName[260];
    char directory[260];

    // File state between the paths and the record flags.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint32_t flags;
    uint32_t : 32;
    MasterFileEntry masters;
};

// src: reasoned name for checking that each listed master can be found
bool TESFile::HasAllMasters() const
{
    const MasterFileEntry* entry = &masters;
    if (entry) {
        do {
            if (!entry->next && !entry->fileName) {
                break;
            }
            if (!FUN_140115390(DAT_1458cf080, entry->fileName)) {
                return false;
            }
            entry = entry->next;
        } while (entry);
        return true;
    }

    return true;
}
}   // namespace f4m_140130310

// @f4 0x140130380
namespace f4m_140130380 {
// src: PC_PDB_2019 0x140130380
// Shared/FileIO/TESFile.cpp
// Marks the file and its masters as having their dependencies checked.

enum TES_RETURN_CODE
{
    TES_RETURN_CODE_OK = 0
};

class TESFile;

class TESDataHandler
{
public:
    unsigned char aucUnknown0000[0xFB0]; // +0x0000
    BSSimpleList<TESFile*> listFiles;    // +0x0FB0
};

// The data handler's singleton.
extern TESDataHandler* DAT_1458cf080;
// File version at or below which the master dependencies are walked.
extern const float DAT_142c48d60;

class TESFile
{
public:
    // +0x0000
    unsigned char aucUnknown0000[0x328];
    float fileVersion;           // +0x0328
    unsigned int unk032C;        // +0x032C
    unsigned int unk0330;        // +0x0330
    unsigned int m_Flags;        // +0x0334
    BSSimpleList<char*> listMasters;                    // +0x0338
    BSSimpleList<unsigned long long*> listMastersData;  // +0x0348
    unsigned int iMasterCount;                          // +0x0358
    unsigned int unk035C;                               // +0x035C
    TESFile** m_pMasterPtrs;                            // +0x0360

    bool GetChecked() const { return ((m_Flags >> 2) & 1) != 0; }

    TES_RETURN_CODE LoadTESInfo(TESFile* apParent);
    bool GenIndexTable(BSSimpleList<TESFile*>* apList, bool abFlag);

    TESFile* GetIndexFile(unsigned int auiIndex)
    {
        if (auiIndex > iMasterCount)
            return nullptr;
        if (auiIndex == 0)
            return this;
        if (!m_pMasterPtrs)
            return nullptr;
        return m_pMasterPtrs[auiIndex - 1];
    }

    bool SetDependenciesChecked();
};

bool TESFile::SetDependenciesChecked()
{
    bool bResult = true;
    LoadTESInfo(nullptr);
    GenIndexTable(&DAT_1458cf080->listFiles, bResult);

    float fVersion = DAT_142c48d60;
    if (fileVersion <= fVersion)
    {
        unsigned int uiIndex = 0;
        unsigned int uiCount = iMasterCount;
        while (uiIndex < uiCount && bResult)
        {
            ++uiIndex;
            TESFile* pMaster = GetIndexFile(uiIndex);
            bResult = false;
            if (pMaster && pMaster->fileVersion <= fVersion)
            {
                if (!pMaster->GetChecked())
                {
                    pMaster->m_Flags |= 4;
                    bResult = pMaster->SetDependenciesChecked();
                }
                else
                {
                    bResult = true;
                    continue;
                }
            }

            if (!bResult)
            {
                BSSimpleList<char*>* pMasterName = &listMasters;
                if (pMasterName->m_item)
                {
                    for (unsigned int j = 1; j < uiIndex; ++j)
                    {
                        pMasterName = pMasterName->m_pkNext;
                        if (!pMasterName)
                            break;
                    }
                }
            }
        }
    }
    else
    {
        m_Flags &= 0xFFFFFFF3;
    }

    return bResult;
}
}   // namespace f4m_140130380

// @f4 0x1401304d0
namespace f4m_1401304d0 {
// movzx eax, byte ptr [rcx + 0x370]. // src: reasoned name

unsigned char FUN_1401304d0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x370);
}
}   // namespace f4m_1401304d0

// @f4 0x1401304e0
namespace f4m_1401304e0 {
extern uint64_t DAT_1458d3360;
extern void FUN_141b55bd0(uint64_t, uint64_t, uint64_t);

void FUN_1401304e0(uint64_t argument1,uint8_t argument2)
{
  *(uint32_t *)(argument1 + 0x330) = *(uint32_t *)(argument1 + 0x330) % 0x1000000u;
  *(uint8_t *)(argument1 + 0x370) = argument2;
  *(uint32_t *)(argument1 + 0x330) = *(uint32_t *)(argument1 + 0x330) | (uint32_t)argument2 << 0x18;
  if (((*(uint64_t *)(argument1 + 0x50) == 0) || (DAT_1458d3360 == 0)) || (argument2 == 0xfe)) {
    return;
  }
  FUN_141b55bd0((uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(DAT_1458d3360), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1401304e0

// @f4 0x140130530
namespace f4m_140130530 {
struct Object_140130530
{
    void FUN_140130530();

    uint8_t unk00[0x370];
    uint8_t value; // 0x370
};

// Sets the field at 0x370 to 0xff.
void Object_140130530::FUN_140130530()
{
    value = 0xff;
}
}   // namespace f4m_140130530

// @f4 0x140130540
namespace f4m_140130540 {
bool FUN_140130540(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x370) != 0xffu;
}
}   // namespace f4m_140130540

// @f4 0x140130560
namespace f4m_140130560 {
// True when none of bits 12 to 23 of the value is set.
bool FUN_140130560(unsigned int a_value)
{
	return (a_value & 0xFFF000) == 0;
}
}   // namespace f4m_140130560

// @f4 0x1401306c0
namespace f4m_1401306c0 {
extern "C" void FUN_1401307d0(void* self, void* a);
extern "C" void FUN_140132e00(void* self, void* a, uint32_t b);
extern "C" uint32_t DAT_142e0f0b8;

struct Cls_1401306c0 {
    uint8_t unk00[0x50];
    void* unk50;
    uint8_t unk58[0x2f0 - 0x58];
    void* unk2f0;
    uint8_t unk2f8[0x32c - 0x2f8];
    uint32_t unk32c;
};

extern "C" void FUN_1401306c0(Cls_1401306c0* self, void* a)
{
    if (a == nullptr) {
        return;
    }
    FUN_1401307d0(self, a);
    void* p = self->unk50;
    if (p == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(p);
    void* rdi = self->unk2f0;
    reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[7])(p, nullptr, DAT_142e0f0b8);
    void* q = self->unk50;
    int32_t c = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(q) + 0x60);
    uint64_t rax;
    if (c != -1) {
        rax = static_cast<uint64_t>(static_cast<int64_t>(c));
    } else {
        rax = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(q) + 0x180);
    }
    rax = static_cast<uint32_t>(rax);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x18) = rax;
    FUN_140132e00(self, rdi, 0x18);
    ++self->unk32c;
}
}   // namespace f4m_1401306c0

// @f4 0x140130740
namespace f4m_140130740 {
extern uint32_t DAT_142e0f0b8;
extern uint32_t DAT_142e0f0b0;

struct Stream
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Seek(uint64_t offset, uint32_t whence);
    uint8_t unk08[0x58];
    int32_t index;
    uint8_t unk64[0x11c];
    int64_t endPos;
};

struct Record
{
    uint8_t unk00[4];
    int32_t length;
    uint8_t unk08[0x10];
    uint64_t offset;
};

struct Loader
{
    uint8_t unk00[0x50];
    Stream* stream;
    uint8_t unk58[0x298];
    Record* record;
};

void FUN_140132e00(Loader* loader, Record* record, uint32_t size);
void FUN_140130910(Loader* loader);

void FUN_140130740(Loader* loader)
{
    Record* record = loader->record;
    if (record)
    {
        if (loader->stream)
        {
            loader->stream->Seek(0, DAT_142e0f0b8);
            int64_t position = loader->stream->index != -1 ? loader->stream->index : loader->stream->endPos;
            record->length = (int32_t)position - (int32_t)record->offset;
            loader->stream->Seek(record->offset, DAT_142e0f0b0);
            FUN_140132e00(loader, record, 0x18);
        }
        FUN_140130910(loader);
    }
}
}   // namespace f4m_140130740

// @f4 0x1401307d0
namespace f4m_1401307d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1401307d0
{
    explicit ScopedMemoryContext_1401307d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1401307d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

inline void* Allocate_1401307d0(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

struct EntryData_1401307d0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Entry_1401307d0
{
    EntryData_1401307d0 data;
    uint64_t pad18;
};

struct EntryLink_1401307d0
{
    EntryLink_1401307d0(Entry_1401307d0* e) throw() : entry(e), next(0) {}

    Entry_1401307d0* entry;
    EntryLink_1401307d0* next;
};

struct Owner_1401307d0
{
    uint8_t pad000[0x2f0];
    Entry_1401307d0* current;           // 0x2f0
    EntryLink_1401307d0* previous;      // 0x2f8
};

void FUN_1401307d0(Owner_1401307d0* owner, const EntryData_1401307d0* data)
{
    ScopedMemoryContext_1401307d0 scope(0x61);
    if (data)
    {
        Entry_1401307d0* entry = (Entry_1401307d0*)Allocate_1401307d0(sizeof(Entry_1401307d0));
        if (entry)
        {
            if (owner->current)
            {
                void* memory = Allocate_1401307d0(sizeof(EntryLink_1401307d0));
                EntryLink_1401307d0* link = memory ? new (memory) EntryLink_1401307d0(owner->current) : 0;
                link->next = owner->previous;
                owner->previous = link;
                owner->current = entry;
            }
            else
            {
                owner->current = entry;
            }
        }
        entry->data = *data;
    }
}
}   // namespace f4m_1401307d0

// @f4 0x140130910
namespace f4m_140130910 {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct ListOwner
{
    unsigned char ownerState[0x2f0];
    ListNode head;
};

struct MemoryManager;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1401365e0(ListNode* node, void (*cleanup)(ListNode*, void*), void* context);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t current)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = current;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_140130910(ListOwner* owner)
{
    AllocationContext scope;
    scope.Enter(0x61);

    void* removed = owner->head.value;
    if (removed)
    {
        ListNode* next = owner->head.next;
        if (next)
        {
            owner->head.next = next->next;
            owner->head.value = next->value;
            next->next = 0;
            FUN_1401365e0(next, 0, 0);
            ReleaseAllocation(next);
        }
        else
        {
            owner->head.value = 0;
        }
        ReleaseAllocation(removed);
    }

    scope.Leave();
}
}   // namespace f4m_140130910

// @f4 0x140130a20
namespace f4m_140130a20 {
// Reference: saved FO3 grouped-file search (read-only); target fields, slots, constants and group-exit behavior.
struct File;
struct Record {unsigned int type,offset,field8,formID,field10,field14;};
struct TypeDesc {unsigned int formID,field4;void* field8;void* field10;};extern const TypeDesc DAT_1436d67e0[];extern unsigned int DAT_1436d67f8,DAT_1436d6810;
struct Form {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual bool CheckFile(File*);
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual int GetType();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual bool CheckGroup(Record*,bool,bool);
unsigned int field8,fieldc,field10,formID;};
struct Thread {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
bool active;};
struct File {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
Thread* thread;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned int field80;
unsigned int field84;
unsigned int field88;
unsigned int field8c;
unsigned int field90;
unsigned int field94;
unsigned int field98;
unsigned int field9c;
unsigned int fielda0;
unsigned int fielda4;
unsigned int fielda8;
unsigned int fieldac;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int field138;
unsigned int field13c;
unsigned int field140;
unsigned int field144;
unsigned int field148;
unsigned int field14c;
unsigned int field150;
unsigned int field154;
unsigned int field158;
unsigned int field15c;
unsigned int field160;
unsigned int field164;
unsigned int field168;
unsigned int field16c;
unsigned int field170;
unsigned int field174;
unsigned int field178;
unsigned int field17c;
unsigned int field180;
unsigned int field184;
unsigned int field188;
unsigned int field18c;
unsigned int field190;
unsigned int field194;
unsigned int field198;
unsigned int field19c;
unsigned int field1a0;
unsigned int field1a4;
unsigned int field1a8;
unsigned int field1ac;
unsigned int field1b0;
unsigned int field1b4;
unsigned int field1b8;
unsigned int field1bc;
unsigned int field1c0;
unsigned int field1c4;
unsigned int field1c8;
unsigned int field1cc;
unsigned int field1d0;
unsigned int field1d4;
unsigned int field1d8;
unsigned int field1dc;
unsigned int field1e0;
unsigned int field1e4;
unsigned int field1e8;
unsigned int field1ec;
unsigned int field1f0;
unsigned int field1f4;
unsigned int field1f8;
unsigned int field1fc;
unsigned int field200;
unsigned int field204;
unsigned int field208;
unsigned int field20c;
unsigned int field210;
unsigned int field214;
unsigned int field218;
unsigned int field21c;
unsigned int field220;
unsigned int field224;
unsigned int field228;
unsigned int field22c;
unsigned int field230;
unsigned int field234;
unsigned int field238;
unsigned int field23c;
unsigned int field240;
unsigned int field244;
unsigned int field248;
unsigned int field24c;
unsigned int field250;
unsigned int field254;
unsigned int field258;
unsigned int field25c;
unsigned int field260;
unsigned int field264;
unsigned int field268;
unsigned int field26c;
unsigned int field270;
unsigned int field274;
unsigned int field278;
unsigned int field27c;
unsigned int field280;
unsigned int field284;
unsigned int field288;
unsigned int field28c;
unsigned int field290;
unsigned int field294;
unsigned int field298;
Record record;
unsigned int field2b4;
unsigned int field2b8;
unsigned int field2bc;
unsigned int field2c0;
unsigned int field2c4;
unsigned int field2c8;
unsigned int field2cc;
unsigned int field2d0;
unsigned int field2d4;
unsigned int field2d8;
unsigned int field2dc;
unsigned int field2e0;
unsigned int field2e4;
unsigned int field2e8;
unsigned int field2ec;
unsigned int field2f0;
unsigned int field2f4;
unsigned int field2f8;
unsigned int field2fc;
bool hasGroups;
void FUN_140130e60(bool);void FUN_140130f70(bool);void FUN_140131110();
void ExitGroup(){if(record.type==DAT_1436d6810){record.offset-=0x18;record.type=0;FUN_140131110();}}
bool FUN_140130a20(Form*);
};
bool File::FUN_140130a20(Form* form) {

    bool result = false;

    if (form && hasGroups && thread && thread->active) {

        if (form->CheckFile(this)) return true;

        FUN_140130e60(true);

        while (record.type == DAT_1436d67f8) FUN_140130f70(true);

        unsigned int type = DAT_1436d67e0[form->GetType()].formID;

        unsigned int formID = form->formID;

        bool keepLooking = true;

        while (record.type != 0 && keepLooking) {

            if (record.type == DAT_1436d6810) {

                if (form->CheckGroup(&record, true, false)) FUN_140130f70(true);

                else ExitGroup();

            } else if (record.type == type && record.formID == formID) {

                keepLooking = false;

                result = true;

            } else FUN_140130f70(true);

        }

    }

    return result;

}
}   // namespace f4m_140130a20

// @f4 0x140130b90
namespace f4m_140130b90 {
struct Object;

struct Object
{
	char pad00[0x29c];
	unsigned int u29c;
	unsigned int u2a0;
};

extern unsigned int DAT_1436d6810;
unsigned char FUN_140131110();

unsigned char FUN_140130b90(Object* apThis)
{
	if (apThis->u29c == DAT_1436d6810)
	{
	apThis->u2a0 = apThis->u2a0 + 0xffffffe8;
	apThis->u29c = 0;
	return FUN_140131110();

	}
	return 0;
}
}   // namespace f4m_140130b90

// @f4 0x140130dd0
namespace f4m_140130dd0 {
struct Object_140130dd0;

struct Object_140130dd0
{
    uint8_t pad0[0x2f0];
    void* m2f0; // +0x2f0
};

extern __declspec(thread) unsigned char DAT_146a8c6f9;
void FUN_140130740(Object_140130dd0*);
void FUN_140130910(Object_140130dd0*);

void FUN_140130dd0(Object_140130dd0* apArg1)
{
    while (apArg1->m2f0 != 0)
    {
        if (DAT_146a8c6f9 != 0)
        {
            FUN_140130740(apArg1);
        }
        else
        {
            FUN_140130910(apArg1);
        }
    }
}
}   // namespace f4m_140130dd0

// @f4 0x140130e60
namespace f4m_140130e60 {
extern const unsigned DAT_142e0f0b0;  // seek origin  // src: reasoned

// NiFile/BSFile virtual order  // src: PDB 1.10.155
class BSFile
{
public:
    virtual ~BSFile();
    virtual operator bool() const;
    virtual void Seek(__int64 numBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void *info);
    virtual unsigned __int64 DoRead(void *buffer, unsigned __int64 bytes);
    virtual unsigned __int64 DoWrite(const void *buffer, unsigned __int64 bytes);
    virtual void Seek_2(__int64 offset, int origin);
    virtual unsigned __int64 GetFileSize();

    char pad_08[0x178];
    unsigned __int64 uiTrueFilePos;  // +0x180  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned __int16 sFormVersion;
    unsigned __int16 sVCVersion;
};

class TESFile
{
public:
    void TESRewind(bool getform);  // src: PC_PDB_2019 0x140130e60

    char pad_00[0x50];
    BSFile *m_pFile;                 // +0x50
    char pad_58[0x244];
    FORM m_currentform;              // +0x29c
    int m_currentchunkID;            // +0x2b4
    unsigned int m_actualChunkSize;  // +0x2b8
    unsigned int m_filesize;         // +0x2bc
    unsigned int m_fileoffset;       // +0x2c0
    unsigned int m_formoffset;       // +0x2c4
    unsigned int m_chunkoffset;      // +0x2c8
};

bool __fastcall FUN_140132740(TESFile *tesFile);   // TESFile::ReadFormHeader  // src: PDB 1.10.155
void __fastcall FUN_140132830(TESFile *tesFile);   // TESFile::ReadChunkHeader  // src: PDB 1.10.155
void __fastcall FUN_1401537f0(unsigned int form);  // TESForm::GetFormTypeFromFormString  // src: PDB 1.10.155

// TESFile::TESRewind  // src: PC_PDB_2019 0x140130e60
void TESFile::TESRewind(bool getform)
{
    if (m_pFile)
        m_pFile->Seek_2(0, DAT_142e0f0b0);

    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    memset(&m_currentform, 0, sizeof(m_currentform));

    if (getform)
    {
        if (m_currentform.form == 0)
        {
            if (!FUN_140132740(this))
                return;

            m_currentchunkID = 0;
            m_actualChunkSize = 0;
            FUN_140132830(this);
        }

        FUN_1401537f0(m_currentform.form);
    }
}
}   // namespace f4m_140130e60

// @f4 0x140130f00
namespace f4m_140130f00 {
// addr: 0x140130f00
// src: public PC_PDB_2019 0x140130f00

struct ChunkHeader_140130f00
{
    uint32_t type;
    uint32_t size;
};

struct NiFile_140130f00
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void Seek(int32_t offset, int32_t whence);
};

extern uint32_t DAT_1436d6810;
extern int32_t DAT_142e0f0b0;

#pragma pack(push, 4)
class TESFile_140130f00
{
public:
    void FUN_140130f00();
protected:
    bool FUN_140132830_140130f00();

    char pad000[0x50];
    NiFile_140130f00* file;               // +0x50
    char pad058[0x29c - 0x58];
    uint32_t threadId;          // +0x29c
    char pad2a0[4];
    uint32_t flags;             // +0x2a4
    char pad2a8[0x2b4 - 0x2a8];
    ChunkHeader_140130f00 chunkData;         // +0x2b4
    char pad2bc[0x2c0 - 0x2bc];
    int32_t groupOffset;        // +0x2c0
    ChunkHeader_140130f00 chunkHeader;       // +0x2c4
};
#pragma pack(pop)

void TESFile_140130f00::FUN_140130f00()
{
    int32_t offset = groupOffset + 0x18;
    chunkHeader.type = 0;
    chunkHeader.size = 0;
    if (threadId == DAT_1436d6810 || !(flags & 0x40000))
    {
        file->Seek(offset, DAT_142e0f0b0);
    }
    chunkData.type = 0;
    chunkData.size = 0;
    FUN_140132830_140130f00();
}
}   // namespace f4m_140130f00

// @f4 0x140130f70
namespace f4m_140130f70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(
    unsigned long, const void*, unsigned long, unsigned long, char*, unsigned long, void*);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);

class BSFile;
struct FileMethods {
    void (*fileOperations[7])();
    void (*Seek)(BSFile*, __int64, int);
};
class BSFile {
public:
    FileMethods* methods;
    char streamState[0x58];
    int cachedPosition;
    char fileState[0x11c];
    __int64 filePosition;
};
class TESFile;
extern bool FUN_140131110(TESFile *self);
extern bool FUN_140132740(TESFile *self);
extern bool FUN_140132830(TESFile *self);
extern const int DAT_142e0f0b0;
extern unsigned int DAT_1436d6810;
extern unsigned int DAT_1436d7038;

class TESFile {
    char threadAndCacheState[0x50];
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char bufferAndCellState[36];
    struct FORM {
        unsigned form, size, flags, id, revision, version;
    } m_currentform;
    unsigned m_currentchunkID, m_actualChunkSize, m_filesize;
    unsigned m_fileoffset, m_formoffset, m_chunkoffset;
    char savedFormAndMasters[204];
    char* pDecompressedFormBuffer;
    unsigned iDecompressedFormBufferSize;
public:
    bool NextForm(bool abSkipIgnored);
    bool SkipToNextOffset()
    {
        m_fileoffset += m_currentform.size + 0x18;
        if (m_fileoffset >= m_filesize) {
            memset(&m_currentform, 0, sizeof(m_currentform));
            return false;
        }
        if (m_pFile->filePosition != m_fileoffset) {
            m_pFile->methods->Seek(m_pFile, m_fileoffset, DAT_142e0f0b0);
            m_fileoffset = static_cast<unsigned>(m_pFile->filePosition);
        }
        if (m_fileoffset == unsigned(-1)) {
            char* lpMsgBuf;
            FormatMessageA(0x1300, nullptr, GetLastError(), 0x400,
                           reinterpret_cast<char*>(&lpMsgBuf), 0, nullptr);
            LocalFree(lpMsgBuf);
            return false;
        }
        m_formoffset = m_chunkoffset = 0;
        memset(&m_currentform, 0, sizeof(m_currentform));
        if (!m_currentform.form && FUN_140132740(this)) {
            m_currentchunkID = m_actualChunkSize = 0;
            FUN_140132830(this);
        }
        if (!m_currentform.form)
            return false;
        return true;
    }
};

// src: PC_PDB_2019 0x140130f70
bool TESFile::NextForm(bool abSkipIgnored)
{
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = nullptr;
        iDecompressedFormBufferSize = 0;
    }
    bool bResult = FUN_140131110(this);
    while (bResult && abSkipIgnored && m_currentform.form != DAT_1436d6810 && m_currentform.form != DAT_1436d7038
           && (m_currentform.flags & 0x1000)) {
        bResult = SkipToNextOffset();
    }
    return bResult;
}
}   // namespace f4m_140130f70
