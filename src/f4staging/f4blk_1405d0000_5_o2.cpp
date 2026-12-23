// src/f4staging/f4blk_1405d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x1405d5560
namespace f4m_1405d5560 {
// src: PC_PDB_2019 (layout)
class TESFile
{
public:
    uint8_t pad000[0x2c0];
    uint32_t m_fileoffset;          // 2c0
};

class TESQuest;

// src: PC_PDB_2019 (BSTScatterTableEntry<const TESQuest*, TESFile*, BSTScatterTableDefaultKVStorage>)
struct QuestFileEntry
{
    const TESQuest* key;            // 00
    TESFile* value;                 // 08
    QuestFileEntry* next;           // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase of a BSTHashMap<const TESQuest*, TESFile*>; layout from the code)
struct QuestFileMap
{
    void FUN_1405f6400();           // Rehash (grows the table)

    // BSTScatterTableDefaultHashPolicy for pointers.  src: reasoned name
    static uint32_t CalcHash(const TESQuest* apKey)
    {
        return (uint32_t)((uintptr_t)apKey >> 3);
    }

    QuestFileEntry* Find(const TESQuest* apKey) const
    {
        const uint32_t hash = CalcHash(apKey);
        QuestFileEntry* result = 0;
        if (m_entries) {
            QuestFileEntry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == apKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    QuestFileEntry* GetFreeEntry(QuestFileEntry* apEntries)
    {
        QuestFileEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                QuestFileEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            --m_freeCount;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(const TESQuest* apKey, TESFile* apValue)
    {
        const uint32_t hash = CalcHash(apKey);
        for (;;) {
            QuestFileEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                QuestFileEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    QuestFileEntry* sentinel = m_sentinel;
                    entry->key = apKey;
                    entry->value = apValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                QuestFileEntry* iter = entry;
                do {
                    if (iter->key == apKey) {
                        iter->value = apValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                QuestFileEntry* free = GetFreeEntry(entries);
                if (free) {
                    QuestFileEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        QuestFileEntry* next = entry->next;
                        free->key = apKey;
                        free->value = apValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        QuestFileEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(QuestFileEntry), entry, sizeof(QuestFileEntry));
                        prev->next = free;
                        entry->next = m_sentinel;
                        entry->key = apKey;
                        entry->value = apValue;
                    }
                    return;
                }
            }
            FUN_1405f6400();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    QuestFileEntry* m_sentinel;     // 10
    uint8_t pad18[0x20 - 0x18];
    QuestFileEntry* m_entries;      // 20
};

extern QuestFileMap DAT_143715ab8;  // the file each partially loaded quest came from

// src: PC_PDB_2019 (layout); virtual functions: modding community
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);

    TESFile* GetFile(int aiIndex);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
class TESQuest : public TESForm
{
public:
    virtual bool LoadPartial(TESFile* apFile);
    void SetOffsetForFile(TESFile* apFile, uint32_t auiOffset);
};

// src: PC_PDB_2019 0x1405d5560
bool TESQuest::LoadPartial(TESFile* apFile)
{
    SetOffsetForFile(apFile, apFile->m_fileoffset);
    if (!DAT_143715ab8.Find(this))
        DAT_143715ab8.Insert(this, GetFile(-1));
    return true;
}
}   // namespace f4m_1405d5560

// @f4 0x1405d5760
namespace f4m_1405d5760 {
void FUN_1405d5770();

void FUN_1405d5760(void)
{
    FUN_1405d5770();
    return;
}
}   // namespace f4m_1405d5760

// @f4 0x1405d5770
namespace f4m_1405d5770 {
// Hash map lookup (pointer key, value at +8), falls back to FUN_140153690 when not found.
struct MapEntry_1405d5770
{
	void* key;
	void* value;
	MapEntry_1405d5770* next;
};

extern unsigned int DAT_143715abc;
extern MapEntry_1405d5770* DAT_143715ac8;
extern MapEntry_1405d5770* DAT_143715ad8;

void* FUN_140153690(void* key, int arg);

static MapEntry_1405d5770* FindEntry_1405d5770(void* key)
{
	MapEntry_1405d5770* found = 0;
	if (DAT_143715ad8)
	{
		MapEntry_1405d5770* e = &DAT_143715ad8[(unsigned int)((unsigned long long)key >> 3) & (DAT_143715abc - 1)];
		if (e && e->next)
		{
			MapEntry_1405d5770* sentinel = DAT_143715ac8;
			do
			{
				if (e->key == key)
				{
					found = e;
					break;
				}
				e = e->next;
			} while (e && e != sentinel);
		}
	}
	return found;
}

static bool Lookup_1405d5770(void* key, void*& value)
{
	MapEntry_1405d5770* e = FindEntry_1405d5770(key);
	bool ok = e != 0;
	if (ok)
		value = e->value;
	return ok;
}

void* FUN_1405d5770(void* key)
{
	void* value;
	if (Lookup_1405d5770(key, value))
		return value;
	return FUN_140153690(key, -1);
}
}   // namespace f4m_1405d5770

// @f4 0x1405d5cc0
namespace f4m_1405d5cc0 {
class TESQuest;

bool FUN_1405d5cc0(const TESQuest*)
{
    return true;
}
}   // namespace f4m_1405d5cc0

// @f4 0x1405d5cd0
namespace f4m_1405d5cd0 {
// src: RTTI
//
// The executable's RTTI names the owner: the table at 0x142cbb580 is preceded by
// an object locator that reaches the type descriptor for class TESQuest, and this
// function is the entry 62 slots into that table.  The class and the slot number
// are the evidence; nothing here says what the slot is for, so it is named for
// what it does.
//
// The function never reads the object.  It reports whether its one byte argument
// is one of four byte values; the values are what the function selects, and the
// argument's meaning is not recoverable from the function itself.  The class is
// declared with only this member, and the member is virtual because the table it
// sits in is the class's own: nothing else about TESQuest is modelled.
class TESQuest
{
public:
    virtual bool IsByteInSet(unsigned char value);
};

bool TESQuest::IsByteInSet(unsigned char value)
{
    switch (value)
    {
        case 0x4e:
        case 0x4f:
        case 0x77:
        case 0x7e:
            return true;
        default:
            return false;
    }
}
}   // namespace f4m_1405d5cd0

// @f4 0x1405d5d00
namespace f4m_1405d5d00 {
// Reasoned: whether the character is one of 'N', 'O', 'w', '~'.
bool FUN_1405d5d00(uint8_t c)
{
    switch (c)
    {
    case 'N':
    case 'O':
    case 'w':
    case '~':
        return true;
    }
    return false;
}
}   // namespace f4m_1405d5d00

// @f4 0x1405d5d30
namespace f4m_1405d5d30 {
struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
};

class TESFile {
public:
    TESFile* GetThreadSafeParent();
    bool SetOffset(uint32_t auiOffset);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint32_t m_currRefOffset;
    FORM m_currentform;
};

void* ResolvePreparedReferenceHandle(void* apHandle);

template<class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* begin() { T* r = 0; if (size) r = static_cast<T*>(data); return r; }
    T* end() { T* r = 0; if (size) r = static_cast<T*>(data) + size; return r; }
};

class TESQuest {
public:
    virtual void unk00();
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BSTTuple<TESFile*, uint32_t>, BSTArrayHeapAllocator> FileOffsetA;

    bool FindInFileFast(TESFile* apFile);
};

// src: PC_PDB_2019 0x1405d5d30
bool TESQuest::FindInFileFast(TESFile* apFile)
{
    bool bFound = false;
    if (apFile) {
        TESFile* pParent = apFile->GetThreadSafeParent();
        BSTTuple<TESFile*, uint32_t>* it = FileOffsetA.begin();
        BSTTuple<TESFile*, uint32_t>* end = FileOffsetA.end();
        for (; it != end; ++it) {
            if (it->first == pParent) {
                if (it->second) {
                    apFile->SetOffset(it->second);
                    if ((int)(intptr_t)ResolvePreparedReferenceHandle(apFile) == 0x50)
                        if (apFile->m_currentform.formID == formID) bFound = true;
                }
                break;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_1405d5d30

// @f4 0x1405d5df0
namespace f4m_1405d5df0 {
// src: PC_PDB_2019 0x1405d5df0

class TESFile {
public:
    TESFile* GetThreadSafeParent();
};

struct FileEntry {
    TESFile* file;   // +0x00
    uint32_t index;  // +0x08
    uint32_t unk0C;  // +0x0C
};

class FileList {
public:
    uint32_t GetFileIndex(TESFile* file);

private:
    uint8_t unk00[0x58];       // +0x00
    FileEntry* entries;        // +0x58
    uint32_t entryCapacity;    // +0x60
    uint32_t unk64;            // +0x64
    uint32_t entryCount;       // +0x68
};

uint32_t FileList::GetFileIndex(TESFile* file)
{
    uint32_t result = 0;
    if (file) {
        TESFile* parent = file->GetThreadSafeParent();

        FileEntry* begin = entryCount == 0 ? 0 : entries;
        FileEntry* end = entryCount == 0 ? 0 : entries + entryCount;

        for (FileEntry* it = begin; it != end; ++it) {
            if (it->file == parent) {
                result = it->index;
                break;
            }
        }
    }

    return result;
}
}   // namespace f4m_1405d5df0

// @f4 0x1405d5e60
namespace f4m_1405d5e60 {
// src: PC_PDB_2019 0x140132360
class TESFile {
public:
    TESFile* GetThreadSafeParent();
};

// src: PC_PDB_2019 0x1405d5e60
template <class First, class Second>
struct BSTTuple {
    BSTTuple(First first, Second second) : first(first), second(second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 0x1405d5e60
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* entry = 0) : entry(entry) {}

        T* operator->() const { return entry; }
        iterator& operator++()
        {
            ++entry;
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }

    private:
        T* entry;
    };

    iterator begin()
    {
        iterator result;
        if (size) {
            result = iterator(static_cast<T*>(data));
        }
        return result;
    }

    iterator end()
    {
        iterator result;
        if (size) {
            result = iterator(static_cast<T*>(data) + size);
        }
        return result;
    }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
    }

    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }

    template <class First, class Second>
    unsigned int Add(First first, Second second)
    {
        unsigned int index = AddUninitialized();
        if (index != static_cast<unsigned int>(-1)) {
            new (&(*this)[index]) T(first, second);
        }
        return index;
    }

};

class BGSQuestInstanceText;

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

private:
    struct SourceFileList;
    SourceFileList* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: modding community
class BGSStoryManagerTreeForm : public TESForm {
    unsigned int lastVisitorID;
};

// src: PC_PDB_2019 0x1405d5e60
class TESFullName {
public:
    virtual ~TESFullName();

private:
    const char* fullName;
};

// src: PC_PDB_2019 0x1405d5e60
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    void SetOffsetForFile(TESFile* apFile, unsigned int aOffset);

private:
    typedef BSTTuple<TESFile*, unsigned int> FileOffset;
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<FileOffset, BSTArrayHeapAllocator> FileOffsetA;
};

// src: PC_PDB_2019 0x1405d5e60
void TESQuest::SetOffsetForFile(TESFile* apFile, unsigned int aOffset)
{
    if (!apFile || !aOffset) {
        return;
    }

    TESFile* parentFile = apFile->GetThreadSafeParent();
    BSTArray<FileOffset, BSTArrayHeapAllocator>& offsets = FileOffsetA;
    for (BSTArray<FileOffset, BSTArrayHeapAllocator>::iterator entry = offsets.begin(), end = offsets.end(); entry != end; ++entry) {
        if (entry->first == parentFile) {
            entry->second = aOffset;
            return;
        }
    }

    FileOffsetA.Add(parentFile, aOffset);
}
}   // namespace f4m_1405d5e60

// @f4 0x1405d5f30
namespace f4m_1405d5f30 {
// addr: 0x1405d5f30
// src: reasoned name; PC_PDB_2019 0x1405d5f30

struct TESQuestStage_1405d5f30
{
    char pad00[0x18];
    unsigned short usIndex;
};

struct StageHashTable_1405d5f30
{
    void* pPad00;
    unsigned int* pEntries;
    unsigned int uiPad10;
    unsigned int uiMask;
};

struct TESQuest_1405d5f30
{
    char pad000[0x100];
    TESQuestStage_1405d5f30** pStages;
    char pad108[0x28];
    StageHashTable_1405d5f30 kTable;
};

bool FUN_1405d5f30(TESQuest_1405d5f30* pQuest, unsigned short ausIndex)
{
    const StageHashTable_1405d5f30* pHead = &pQuest->kTable;
    unsigned int uiEntry = pHead->pEntries[pHead->uiMask & ausIndex];
    if ((uiEntry & 0xFFFF0000) != 0xFFFF0000)
    {
        unsigned int uiCur = uiEntry;
        bool bFound;
        do
        {
            bFound = pQuest->pStages[(unsigned __int64)uiEntry >> 16]->usIndex == ausIndex;
            if (bFound || (uiEntry & 0xFFFF) == 0xFFFF)
            {
                break;
            }
            const StageHashTable_1405d5f30& rTable = pQuest->kTable;
            uiEntry = rTable.pEntries[uiCur & 0xFFFF];
            uiCur = uiEntry;
        } while (true);
        return bFound;
    }
    return false;
}
}   // namespace f4m_1405d5f30

// @f4 0x1405d5fc0
namespace f4m_1405d5fc0 {
// src: PC_PDB_2019 and the quest member layout.
class TESFile;
class BGSStoryManagerBranchNode;
class BGSQuestInstanceText;
class BGSBaseAlias;
class BGSLocation;
class TESGlobal;
class TESQuestStage;
class TESQuestTarget;
class TESQuest;

class BGSStoryManagerTreeForm : public TESForm {
    BGSStoryManagerBranchNode* parent;
};

class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        BSTTuple<Key, Value> value;
        Entry* next;
    };

    unsigned int size;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    Entry* entries;
    BSTArrayHeapAllocator allocator;
};

template <class T, unsigned int InlineCapacity>
class BSTSmallArray {
    union {
        T inlineData[InlineCapacity];
        T* heapData;
    };
    unsigned int capacity;
    unsigned int size;
};

struct BSReadWriteLock {
    unsigned int owningThread;
    unsigned int lockState;
};

struct QUEST_DATA {
    unsigned short flags;
    unsigned char priority;
    unsigned char questType;
    unsigned int resetHours;
};

class BGSQuestObjective {
public:
    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
};

// src: reasoned names for the packed indices and bucket mask.
struct SmallIndexEntry {
    unsigned int packed;

    bool IsEmpty() const { return (packed & 0xFFFF0000u) == 0xFFFF0000u; }
    bool HasNext() const { return (packed & 0xFFFFu) != 0xFFFFu; }
    size_t ItemIndex() const { return static_cast<size_t>(packed) >> 16; }
    size_t NextIndex() const { return packed & 0xFFFFu; }
};

struct BSTSmallIndexScatterTable {
    const void* source;
    SmallIndexEntry* entries;
    unsigned int freeCount;
    unsigned int bucketMask;
    unsigned int freeIndex;

    SmallIndexEntry GetBucket(size_t index) const { return entries[index & bucketMask]; }
    const SmallIndexEntry& GetNext(size_t link) const { return entries[static_cast<unsigned short>(link)]; }
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BGSQuestObjective* GetObjective(unsigned int aiIndex);

private:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int> > FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTSmallArray<unsigned int, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    const char* cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable StageTable;
    BSTSmallIndexScatterTable ObjectiveTable;
};

// src: reasoned name for testing an objective against the requested index.
inline BGSQuestObjective* MatchObjective(BGSQuestObjective* const& objective, unsigned int index)
{
    if (objective->usIndex == index) {
        return objective;
    }
    return nullptr;
}

// src: PC_PDB_2019 0x1405d5fc0
BGSQuestObjective* TESQuest::GetObjective(unsigned int aiIndex)
{
    BGSQuestObjective* result = nullptr;
    SmallIndexEntry entry = ObjectiveTable.GetBucket(aiIndex);
    if (!entry.IsEmpty()) {
        size_t nextLink = entry.packed;
        result = MatchObjective(m_listObjectives[entry.ItemIndex()], aiIndex);
        if (result) {
            return result;
        }
        do {
            if (!entry.HasNext()) {
                break;
            }
            const SmallIndexEntry& next = ObjectiveTable.GetNext(nextLink);
            nextLink = next.packed;
            BGSQuestObjective* objective = m_listObjectives[next.ItemIndex()];
            if (objective->usIndex == aiIndex) {
                result = objective;
            }
            entry = next;
        } while (!result);
    }
    return result;
}
}   // namespace f4m_1405d5fc0
