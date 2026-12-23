// src/f4staging/f4blk_140140000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140146090
namespace f4m_140146090 {
struct FilteredEntries
{
    void* owner;
    void* entries[6];
};

extern bool FUN_140145fb0(void* entry, void* filter);

void FUN_140146090(FilteredEntries* list, void* filter)
{
    if (!filter)
        return;

    if (list->entries[0] && !FUN_140145fb0(list->entries[0], filter))
        list->entries[0] = nullptr;

    if (list->entries[1] && !FUN_140145fb0(list->entries[1], filter))
        list->entries[1] = nullptr;

    if (list->entries[2] && !FUN_140145fb0(list->entries[2], filter))
        list->entries[2] = nullptr;

    if (list->entries[3] && !FUN_140145fb0(list->entries[3], filter))
        list->entries[3] = nullptr;

    if (list->entries[4] && !FUN_140145fb0(list->entries[4], filter))
        list->entries[4] = nullptr;

    if (list->entries[5] && !FUN_140145fb0(list->entries[5], filter))
        list->entries[5] = nullptr;
}
}   // namespace f4m_140146090

// @f4 0x140146160
namespace f4m_140146160 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140146160(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140146160

// @f4 0x140146190
namespace f4m_140146190 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140146190(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140146190

// @f4 0x1401461c0
namespace f4m_1401461c0 {
void FUN_140718fa0(void*, void*);

int FUN_1401461c0(void* apArg1, void* apArg2)
{
    FUN_140718fa0(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_1401461c0

// @f4 0x1401461e0
namespace f4m_1401461e0 {
void FUN_140718fa0();

int FUN_1401461e0()
{
    FUN_140718fa0();
    return 1;
}
}   // namespace f4m_1401461e0

// @f4 0x140146210
namespace f4m_140146210 {
struct ArrayElement_140146210;
struct Visitor_140146210;

int FUN_1401462d0(Visitor_140146210* a_visitor, ArrayElement_140146210* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_140146210
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_140146210** begin() { if (!m_size) return 0; return static_cast<ArrayElement_140146210**>(m_block.data); }
	ArrayElement_140146210** end() { if (!m_size) return 0; return static_cast<ArrayElement_140146210**>(m_block.data) + m_size; }
};

struct ArrayOwner_140146210
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_140146210 m_elements;   // 20

	void FUN_140146210(Visitor_140146210* a_visitor);
};

// Offers every element to the visitor (FUN_1401462d0) in order, stopping at the first one it declines.
void ArrayOwner_140146210::FUN_140146210(Visitor_140146210* a_visitor)
{
	ArrayElement_140146210** it = m_elements.begin();
	ArrayElement_140146210** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!FUN_1401462d0(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_140146210

// @f4 0x140146270
namespace f4m_140146270 {
// addr: 0x1401f8300
// src: reasoned

void FUN_140718fa0(void* item);

struct Array_1401f8300
{
    void**   data;     // 0x20
    uint32_t capacity; // 0x28
    uint32_t pad2C;
    uint32_t size;     // 0x30

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct Object_1401f8300
{
    uint8_t unk00[0x20];
    Array_1401f8300 items; // 0x20

    void FUN_140146270();
};

void Object_1401f8300::FUN_140146270()
{
    for (void* item : items)
    {
        FUN_140718fa0(item);
    }
}
}   // namespace f4m_140146270

// @f4 0x1401462d0
namespace f4m_1401462d0 {
namespace BSContainer { enum ForEachResult { FOR_EACH_STOP = 0, FOR_EACH_CONTINUE = 1 }; }
class TESFile { public: char unk00[0x14]; unsigned int uiparentQuestID; };
class TESForm
{
public:
    char unk00[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char unk1b[0x70 - 0x1b];
    TESFile* pFile;
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiID, TESFile* apFile);
};
class TESQuest { public: char unk00[0x14]; unsigned int uiparentQuestID; };
namespace {
class PackListFilterFunc
{
public:
    TESQuest* pQuest;
    bool bResult;
    BSContainer::ForEachResult operator()(TESForm* apForm);
};
// src: PC_PDB_2019 0x1401462d0
BSContainer::ForEachResult PackListFilterFunc::operator()(TESForm* apForm)
{
    if (apForm && apForm->cFormType == 0x52)
    {
        TESFile* pFile = apForm->pFile;
        if (pFile)
        {
            bool bFlag = ((apForm->iFormFlags >> 3) & 1) != 0;
            if (bFlag)
            {
                if (pFile->uiparentQuestID != pQuest->uiparentQuestID)
                    bResult = false;
            }
            else
            {
                unsigned int uiparentQuestID = (unsigned int)(unsigned long long)pFile;
                TESForm::AddCompileIndex(uiparentQuestID, apForm->GetFile(-1));
                if (uiparentQuestID != pQuest->uiparentQuestID)
                    bResult = false;
            }
        }
    }
    else
        bResult = false;
    return bResult ? BSContainer::FOR_EACH_CONTINUE : BSContainer::FOR_EACH_STOP;
}
}
}   // namespace f4m_1401462d0

// @f4 0x140146370
namespace f4m_140146370 {
struct MemoryManager;
struct FormComponentVTable;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern FormComponentVTable DAT_142c4bf38;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct BGSOverridePackCollection
{
    FormComponentVTable* vtable;

    BGSOverridePackCollection* FUN_140146370(uint32_t destructionFlags);
};

BGSOverridePackCollection* BGSOverridePackCollection::FUN_140146370(uint32_t destructionFlags)
{
    vtable = &DAT_142c4bf38;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140146370

// @f4 0x1401463e0
namespace f4m_1401463e0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_142c58738[];

Object* FUN_1401463e0(Object* apThis)
{
	apThis->pVtable = DAT_142c58738;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1401463e0

// @f4 0x140146400
namespace f4m_140146400 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c58738[];
extern void* DAT_142c4bf38[];
void FUN_140146970(Object*, unsigned int);

void FUN_140146400(Object* apThis)
{
	apThis->pVtable = DAT_142c58738;
	FUN_140146970(apThis, 0);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140146400

// @f4 0x140146430
namespace f4m_140146430 {
// Does nothing (an empty override or callback).
void FUN_140146430()
{
}
}   // namespace f4m_140146430

// @f4 0x140146440
namespace f4m_140146440 {
// Forwards to FUN_140146970 with a null second argument.

struct Object140146440
{
	void FUN_140146440();
	void FUN_140146970(void* a_arg);
};

void Object140146440::FUN_140146440()
{
	FUN_140146970(0);
}
}   // namespace f4m_140146440

// @f4 0x140146450
namespace f4m_140146450 {
// src: PC_PDB_2019 0x140146450
// Shared/FormComponents/BGSPerkRankArray.cpp

class BGSPerk;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v02();
    virtual void v04();
    virtual void v06();
    virtual void v08();
};

struct PerkRankData
{
    BGSPerk* pPerk;   // 0x00
    uint8_t rank;     // 0x08
};

class BGSPerkRankArray : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

protected:
    void ClearPerks(bool abUnk);

private:
    void AllocatePerkRankArray(unsigned int auiCount);

public:
    PerkRankData* pPerksA;     // 0x08
    unsigned int uiPerkCount;  // 0x10
};

void BGSPerkRankArray::CopyComponent(BaseFormComponent* apCopyFC)
{
    ClearPerks(true);

    BGSPerkRankArray* pCopy = dynamic_cast<BGSPerkRankArray*>(apCopyFC);
    if (!pCopy)
        return;

    if (!pCopy->pPerksA)
        return;

    unsigned int uiCount = pCopy->uiPerkCount;
    if (uiCount != 0)
    {
        AllocatePerkRankArray(uiCount);

        for (unsigned int i = 0; i < uiCount; ++i)
        {
            pPerksA[i].pPerk = pCopy->pPerksA[i].pPerk;
            pPerksA[i].rank = pCopy->pPerksA[i].rank;
        }
    }
}
}   // namespace f4m_140146450

// @f4 0x140146500
namespace f4m_140146500 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiSize);
    bool NextChunk();

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void FUN_141b47f50();                                     // Allocate
        void FUN_141b47fb0();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

// src: PC_PDB_2019
struct PerkRankData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    void* pPerk;            // 00
    uint8_t cRank;          // 08
};

// src: PC_PDB_2019
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019
class BGSPerkRankArray : public BaseFormComponent
{
public:
    void Load(TESFile* apFile);

private:
    void AllocatePerkRankArray(uint32_t auiCount);

public:
    PerkRankData* pPerksA;  // 08
    uint32_t uiPerkCount;   // 10
};

// src: PC_PDB_2019 0x140146500
void BGSPerkRankArray::Load(TESFile* apFile)
{
    FormTypeScope scope(0x62);
    if (apFile) {
        uint32_t uicount = 0;
        apFile->GetChunkData(&uicount, sizeof(uicount));
        if (uicount) {
            AllocatePerkRankArray(uicount);
            for (uint32_t i = 0; i < uicount; ++i) {
                apFile->NextChunk();
                PerkRankData& rank = pPerksA[i];
                BSStreamer::ScrapStreamer stream;
                stream.m_size = apFile->m_chunkSize;
                stream.FUN_141b47f50();
                stream.Start(apFile->m_formVersion);
                if (apFile->GetChunkData(stream.m_data, stream.m_size))
                    rank.LoadFrom(stream);
                stream.FUN_141b47fb0();
            }
        }
    }
    scope.Restore();
}
}   // namespace f4m_140146500

// @f4 0x1401468f0
namespace f4m_1401468f0 {
struct VisitEntry
{
    const void* key;
    void* value;
};

struct EntryVisitor
{
    virtual int Visit(VisitEntry& entry);
};

struct EntryCollection
{
    uintptr_t collectionState;
    VisitEntry* entries;
    uint32_t count;

    void FUN_1401468f0(EntryVisitor& visitor);
};

void EntryCollection::FUN_1401468f0(EntryVisitor& visitor)
{
    if (entries)
    {
        int status = 1;
        uint32_t index = 0;
        while (index < count && status == 1)
        {
            status = visitor.Visit(entries[index]);
            ++index;
        }
    }
}
}   // namespace f4m_1401468f0

// @f4 0x140146ae0
namespace f4m_140146ae0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140146ae0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140146ae0

// @f4 0x140146b70
namespace f4m_140146b70 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140146b70(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140146b70

// @f4 0x140146b90
namespace f4m_140146b90 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140146b90(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140146b90

// @f4 0x140146bc0
namespace f4m_140146bc0 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};



unsigned int FUN_140146bc0(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}
}   // namespace f4m_140146bc0

// @f4 0x140146d10
namespace f4m_140146d10 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cfbb0[];
extern unsigned char DAT_1436cb140[];

uint32_t FUN_140146d10(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    outputValue1 = value1;
    if (value1 == 0) {
        return 1;
    }
    if (value2 == 0) {
        return 1;
    }
    const uint64_t callResult1 = FUN_140153690(value2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult3 = FUN_140152c90(value6);
    const uint64_t callResult4 = FUN_142936c62(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfbb0), 0);
    *reinterpret_cast<uint64_t*>(arg2) = callResult4;
    return 1;
}
}   // namespace f4m_140146d10

// @f4 0x140146d80
namespace f4m_140146d80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// src: RTTI
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
};

// src: RTTI
class BGSPerkRankArray : public BaseFormComponent
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~BGSPerkRankArray() throw()
    {
        FUN_140146970(0);
    }

    void FUN_140146970(uint32_t unused) throw();
    void* FUN_140146d80(uint32_t flags);
};

void* BGSPerkRankArray::FUN_140146d80(uint32_t flags)
{
    this->BGSPerkRankArray::~BGSPerkRankArray();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140146d80

// @f4 0x140146df0
namespace f4m_140146df0 {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7BGSPickupPutdownSounds@@6B@. Explicit ABI storage view.
extern const unsigned char DAT_142c58788[];
struct Fields {void* first;void* second;};
struct BGSPickupPutdownSounds {const void* vtable;Fields fields;BGSPickupPutdownSounds* FUN_140146df0();};
BGSPickupPutdownSounds* BGSPickupPutdownSounds::FUN_140146df0(){vtable=DAT_142c58788;memset(&fields,0,sizeof(fields));return this;}
}   // namespace f4m_140146df0

// @f4 0x140146e10
namespace f4m_140146e10 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140146e10(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140146e10

// @f4 0x140146e30
namespace f4m_140146e30 {
struct Object_140146e30
{
    void FUN_140146e30();

    uint8_t unk00[0x8];
    void* first; // 0x08
    void* second; // 0x10
};

// Clears both pointers.
void Object_140146e30::FUN_140146e30()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_140146e30

// @f4 0x140146e50
namespace f4m_140146e50 {
// Does nothing (an empty override or callback).
void FUN_140146e50()
{
}
}   // namespace f4m_140146e50

// @f4 0x140146e60
namespace f4m_140146e60 {
class BaseFormComponent
{
public:
    virtual void unknown000();
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unknown008;
    uint64_t unknown010;
};

struct SoundFields
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_140146e60(SoundFields* object, BaseFormComponent* source)
{
    BGSPickupPutdownSounds* sounds = dynamic_cast<BGSPickupPutdownSounds*>(source);
    if (sounds)
    {
        object->unknown008 = sounds->unknown008;
        object->unknown010 = sounds->unknown010;
    }
}
}   // namespace f4m_140146e60

// @f4 0x140146eb0
namespace f4m_140146eb0 {
class TESFile;

// src: RTTI; function names from the modding community
class TESForm {
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

TESForm* FUN_14082f6b0(uint32_t formID);

// A reference to a form: its id as read from a file, replaced by the form itself once resolved.
union FormReference {
    uint32_t formID;
    TESForm* form;
};

// Turns the id read from the owner's file into the form it names.
inline void Resolve(FormReference& reference, TESForm* owner)
{
    uint32_t formID = reference.formID;
    if (formID && owner) {
        TESForm::AddCompileIndex(formID, owner->GetFile(-1));
        reference.form = FUN_14082f6b0(formID);
    }
}

// A form component that refers to two other forms.
struct FormPairComponent {
    void FUN_140146eb0(TESForm* owner);

    uint64_t unk00;
    FormReference first;
    FormReference second;
};

// Resolves both references after the owner was loaded.
void FormPairComponent::FUN_140146eb0(TESForm* owner)
{
    Resolve(first, owner);
    Resolve(second, owner);
}
}   // namespace f4m_140146eb0

// @f4 0x140146f40
namespace f4m_140146f40 {
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* FUN_14006b2a0();
extern "C" void* DAT_1436cee18;
extern "C" void* DAT_1436cb140;

struct Cls_140146f40 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" void* FUN_140146f40(Cls_140146f40* self, uint8_t flag)
{
    void* rbx = nullptr;
    int flags = 0;
    void* cast = FUN_142936c62(self, nullptr, &DAT_1436cb140, &DAT_1436cee18, flags);
    if (cast != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(cast) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (flag == 0 || self == nullptr) {
        return rbx;
    }
    uint8_t t = self->unk1a;
    switch (t) {
    case 0x1d:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(FUN_14006b2a0()) + 0x538);
    case 0x1e:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(FUN_14006b2a0()) + 0x548);
    case 0x21:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(FUN_14006b2a0()) + 0x558);
    case 0x2b:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(FUN_14006b2a0()) + 0x528);
    default:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(FUN_14006b2a0()) + 0x518);
    }
}
}   // namespace f4m_140146f40
