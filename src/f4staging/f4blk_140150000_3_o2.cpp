// src/f4staging/f4blk_140150000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x140153120
namespace f4m_140153120 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BGSSaveGameBuffer {
public:
    void SaveFormID(unsigned int auiFormID, unsigned int auiVersion);
    void SaveVariableSizedValue(unsigned int auiValue);
};

template <class Key>
struct BSTSetEntry {
    Key key;
    BSTSetEntry* pNext;
};

template <class Key>
class BSTSet {
public:
    typedef BSTSetEntry<Key> Entry;

    struct const_iterator {
        const Entry* pCur;
        const Entry* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCur != arOther.pCur;
        }
    };

    const_iterator begin() const {
        const_iterator it;
        if (pEntries) {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiSize;
            while ((it.pCur < it.pEnd) ? !it.pCur->pNext : false) {
                ++it.pCur;
            }
        }
        return it;
    }

    const_iterator end() const {
        const_iterator it;
        if (pEntries) {
            it.pCur = pEntries + uiSize;
            it.pEnd = pEntries + uiSize;
        }
        return it;
    }

    uint32_t uiReserved;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocatorContext;
    Entry* pEntries;
};

extern BSReadWriteLock DAT_1458d4140;
extern BSTSet<unsigned int> DAT_1436d7740;

struct SaveBufferArg {
    BGSSaveGameBuffer* pBuffer;
};

void FUN_140153120(SaveBufferArg aArg) {
    DAT_1458d4140.LockForRead();
    aArg.pBuffer->SaveVariableSizedValue(DAT_1436d7740.uiSize - DAT_1436d7740.uiFreeCount);
    for (BSTSet<unsigned int>::const_iterator it = DAT_1436d7740.begin(), e = DAT_1436d7740.end(); it != e; ++it)
        aArg.pBuffer->SaveFormID(it.pCur->key, 0);
    DAT_1458d4140.UnlockRead();
}
}   // namespace f4m_140153120

// @f4 0x140153200
namespace f4m_140153200 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
}

// src: symbol map (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

// src: symbol map (BGSSaveLoadGame)
class BGSSaveLoadGame
{
public:
    void ClearFormID(uint32_t auiFormID);
};

// src: symbol map (BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy>)
struct FormIDSetEntry
{
    uint32_t key;                   // 00
    FormIDSetEntry* next;           // 08
};

// src: symbol map (BSTSet<uint32_t> scatter table; layout from the code)
struct FormIDSet
{
    void FUN_1400b3e50();           // Rehash (grows the table)

    static uint32_t CalcHash(uint32_t auiKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, auiKey, 0);
        return hash;
    }

    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const FormIDSet& arSet) : m_entry(0), m_end(0)
        {
            if (arSet.m_entries) {
                m_entry = arSet.m_entries;
                m_end = arSet.m_entries + arSet.m_capacity;
            }
            while (arSet.m_entries && m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator(FormIDSetEntry* apEntry, FormIDSetEntry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        uint32_t operator*() const { return m_entry->key; }

        FormIDSetEntry* m_entry;
        FormIDSetEntry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }
    iterator end() const
    {
        FormIDSetEntry* end = 0;
        if (m_entries)
            end = m_entries + m_capacity;
        return iterator(end, end);
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    FormIDSetEntry* GetFreeEntry(FormIDSetEntry* apEntries)
    {
        FormIDSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                FormIDSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            --m_freeCount;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(const uint32_t& arKey)
    {
        const uint32_t hash = CalcHash(arKey);
        for (;;) {
            FormIDSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                FormIDSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    FormIDSetEntry* sentinel = m_sentinel;
                    entry->key = arKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                FormIDSetEntry* iter = entry;
                do {
                    if (iter->key == arKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                FormIDSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    FormIDSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        FormIDSetEntry* next = entry->next;
                        free->key = arKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        FormIDSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(FormIDSetEntry), entry, sizeof(FormIDSetEntry));
                        prev->next = free;
                        FormIDSetEntry* sentinel = m_sentinel;
                        entry->key = arKey;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            FUN_1400b3e50();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    FormIDSetEntry* m_sentinel;     // 10
    uint8_t pad18[0x20 - 0x18];
    FormIDSetEntry* m_entries;      // 20
};

extern BSReadWriteLock DAT_1458d4140;   // guards the unloaded form IDs
extern FormIDSet DAT_1436d7740;         // form IDs of unloaded forms with save data
extern BGSSaveLoadGame* DAT_145a73360;  // the save/load manager

// src: PC_PDB_2019 (layout)
class TESForm
{
public:
    static void LoadGameUnloadedFormData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140153200
void TESForm::LoadGameUnloadedFormData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    DAT_1458d4140.LockForWrite();
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t uiFormID;
        apLoadGameBuffer->LoadFormID(uiFormID);
        DAT_1436d7740.Insert(uiFormID);
    }
    DAT_1458d4140.UnlockWrite();

    DAT_1458d4140.LockForRead();
    for (FormIDSet::iterator it = DAT_1436d7740.begin(), itEnd = DAT_1436d7740.end(); it != itEnd; ++it)
        DAT_145a73360->ClearFormID(*it);
    DAT_1458d4140.UnlockRead();
}
}   // namespace f4m_140153200

// @f4 0x140153460
namespace f4m_140153460 {
// TESForm::RevertUnloadedFormData  // src: PDB 1.10.155

extern unsigned char DAT_1458d4140[];        // ReservedUnloadedFormSetLock  // src: PDB 1.10.155
extern unsigned DAT_1436d7744;               // ReservedUnloadedFormSet.uiSize  // src: PDB 1.10.155
extern unsigned DAT_1436d7748;               // ReservedUnloadedFormSet.uiFree  // src: PDB 1.10.155
extern unsigned DAT_1436d774c;               // ReservedUnloadedFormSet.uiLastFree  // src: PDB 1.10.155
extern unsigned __int64 DAT_1436d7760;       // ReservedUnloadedFormSet.pTable  // src: PDB 1.10.155

extern void FUN_141b109b0(void* lock);       // BSReadWriteLock::LockForWrite  // src: PDB 1.10.155
extern void FUN_141b10c00(void* lock);       // BSReadWriteLock::UnlockWrite  // src: reasoned
extern void FUN_1400b3790(unsigned int* a, unsigned int* b); // NoOpFunctor  // src: PDB 1.10.155

struct ReservedFormEntry                     // BSTScatterTableEntry<unsigned,unsigned,BSTSetKeyValuePolicy>  // src: PDB 1.10.155
{
    unsigned int Item;
    ReservedFormEntry* pNext;
};

void FUN_140153460(void* /*buffer*/)
{
    FUN_141b109b0(DAT_1458d4140);

    ReservedFormEntry* pTable = reinterpret_cast<ReservedFormEntry*>(DAT_1436d7760);
    if (pTable != nullptr)
    {
        unsigned int remaining = DAT_1436d7744;
        while (remaining--)
        {
            if (pTable->pNext != nullptr)
            {
                FUN_1400b3790(&pTable->Item, &pTable->Item);
                pTable->pNext = nullptr;
            }
            ++pTable;
        }
    }
    else
    {
        DAT_1436d7744 = 0;
    }

    DAT_1436d7748 = DAT_1436d7744;
    DAT_1436d774c = DAT_1436d7744;
    FUN_141b10c00(DAT_1458d4140);
}
}   // namespace f4m_140153460

// @f4 0x140153500
namespace f4m_140153500 {
class TESForm;
class TESFile;
class TESDataHandler;

// Temporary scrap-heap allocation released by hand.
struct AutoScrapBuffer
{
    void* data;
};

struct BSFixedString
{
    const char* data;
};

extern TESDataHandler* DAT_1458cf080;

AutoScrapBuffer* FUN_141b0ecc0(AutoScrapBuffer* buffer, size_t size, size_t alignment);
void FUN_141b0ed40(AutoScrapBuffer* buffer);
bool FUN_141b13cf0(const char* text, size_t* start, size_t* end);
bool FUN_141b13b80(const char* text);
BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_141b41e60(BSFixedString* string);
TESFile* FUN_140115390(TESDataHandler* handler, const char* name);
bool FUN_140130540(TESFile* file);
void FUN_140131fa0(TESFile* file, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);
TESForm* FUN_140152d40(const BSFixedString* editorID);

// Looks up a form from text: first as an editor ID, otherwise as a hexadecimal form ID, optionally preceded by a
// file name and the separator (the form ID is then adjusted for that file).
TESForm* FUN_140153500(const char* text, char separator)
{
    if (text) {
        uint32_t size = static_cast<uint32_t>(strlen(text)) + 1;
        AutoScrapBuffer buffer;
        FUN_141b0ecc0(&buffer, size, 8);
        char* copy = static_cast<char*>(buffer.data);
        strcpy_s(copy, size, text);

        char* split = strchr(copy, separator);
        char* fileName = 0;
        char* name = copy;
        if (split) {
            *split = 0;
            fileName = copy;
            name = split + 1;
        }

        size_t start;
        size_t end;
        if (FUN_141b13cf0(name, &start, &end)) {
            name[end + 1] = 0;
            name += start;
        }

        TESForm* form;
        {
            BSFixedString editorID;
            form = FUN_140152d40(FUN_141b41d40(&editorID, name));
            FUN_141b41e60(&editorID);
        }
        if (!form) {
            char* rest = 0;
            uint32_t formID = strtoul(name, &rest, 16);
            if (formID && FUN_141b13b80(rest)) {
                bool valid = true;
                if (fileName) {
                    if (FUN_141b13cf0(fileName, &start, &end)) {
                        fileName[end + 1] = 0;
                        fileName += start;
                    }
                    TESFile* file = FUN_140115390(DAT_1458cf080, fileName);
                    if (file && FUN_140130540(file)) {
                        FUN_140131fa0(file, &formID);
                    } else {
                        valid = false;
                    }
                }
                if (valid) {
                    form = FUN_140152c90(formID);
                }
            }
        }

        FUN_141b0ed40(&buffer);
        return form;
    }
    return 0;
}
}   // namespace f4m_140153500

// @f4 0x140153690
namespace f4m_140153690 {
class TESFile;

// The files a form comes from.  src: modding community (CommonLibF4 TESFileArray)
struct TESFileArray {
    TESFile*& operator[](uint32_t index) { return data[index]; }

    TESFile** data;
    uint32_t size;
};

// A form: the files it comes from at 0x8.  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    TESFile* GetFile(int32_t index);

    void* vtable;
    TESFileArray* sourceFiles;
};

// One of the files that define or change the form; an index out of range gives the last one.  src: modding community (CommonLibF4 + Address Library)
TESFile* TESForm::GetFile(int32_t index)
{
    TESFileArray* files = sourceFiles;
    if (files) {
        int32_t count = files->size;
        if (count > 0) {
            if (index < 0 || index >= count) {
                index = count - 1;
            }
            return (*files)[index];
        }
    }
    return 0;
}
}   // namespace f4m_140153690

// @f4 0x1401536c0
namespace f4m_1401536c0 {
// name: TESForm vtable slot 23 (12 form classes); last entry of the file array at +8

struct PointerArray {
    void** data;
    int32_t size;
};

struct PointerArrayHolder {
    void* unknown0;
    PointerArray* array;
};

// src: reasoned name (returns the last element of the holder's array, or null when empty)
void* TESForm_GetLastSourceFile(PointerArrayHolder* holder)
{
    PointerArray* array = holder->array;
    if (array && array->size > 0) {
        uint32_t index = static_cast<uint32_t>(array->size) - 1;
        void** data = array->data;
        return data[index];
    }
    return nullptr;
}
}   // namespace f4m_1401536c0

// @f4 0x1401536f0
namespace f4m_1401536f0 {
void FUN_140151420(unsigned __int64, unsigned int);

void FUN_1401536f0(unsigned __int64 auiArg0)
{
	FUN_140151420(auiArg0 + 8, 0);
}
}   // namespace f4m_1401536f0

// @f4 0x140153710
namespace f4m_140153710 {
class TESFile
{
public:
	TESFile* GetThreadSafeParent();
	bool GetMaster() const;
};

class TESForm;

class TESFileArray
{
	friend class TESForm;
	friend class TESFileContainer;

protected:
	const TESFileArray* Add(TESFile* apFile) const;
	const TESFileArray* Remove(TESFile* apFile) const;
	const TESFileArray* RemoveNonMasters() const;
	static const TESFileArray* AddNew(TESFile* apFile);

public:
	TESFile* GetAt(uint32_t auiIndex) const { return pData[auiIndex]; }
	uint32_t GetSize() const { return uiSize; }

	TESFile** pData;
	uint32_t uiSize;
};

class TESFileContainer
{
public:
	void RemoveNonMasters()
	{
		if (pArray)
			pArray = pArray->RemoveNonMasters();
	}

	void AddFile(TESFile* apFile)
	{
		if (pArray)
			pArray = pArray->Add(apFile);
		else
			pArray = TESFileArray::AddNew(apFile);
	}

	void RemoveLast()
	{
		if (pArray)
			pArray = pArray->Remove(pArray->GetAt(pArray->GetSize() - 1));
	}

	const TESFileArray* pArray;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
	uint32_t uiValue;
};

class BaseFormComponent
{
public:
	const void* const* vtable;
};

class TESForm : public BaseFormComponent
{
public:
	void SetFile(TESFile* apFile);

	TESFileContainer SourceFiles;
	uint32_t iFormFlags;
	uint32_t iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
};

// src: PC_PDB_2019 0x140153710
void TESForm::SetFile(TESFile* apFile)
{
	SavedContext ksaved = { DAT_146a8c9c0 };
	DAT_146a8c9c0 = 0x62;
	if (apFile)
	{
		TESFile* pparent = apFile->GetThreadSafeParent();
		if (pparent)
			apFile = pparent;
	}
	if (apFile)
	{
		bool bmaster = apFile->GetMaster();
		const TESFileArray* parray = SourceFiles.pArray;
		if (bmaster)
		{
			if (parray)
				SourceFiles.pArray = parray->RemoveNonMasters();
			parray = SourceFiles.pArray;
		}
		if (parray)
			SourceFiles.pArray = parray->Add(apFile);
		else
			SourceFiles.pArray = TESFileArray::AddNew(apFile);
	}
	else if (SourceFiles.pArray)
	{
		SourceFiles.pArray = SourceFiles.pArray->Remove(SourceFiles.pArray->GetAt(SourceFiles.pArray->GetSize() - 1));
	}
	DAT_146a8c9c0 = ksaved.uiValue;
}
}   // namespace f4m_140153710

// @f4 0x1401537f0
namespace f4m_1401537f0 {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0x14];
};

extern Entry DAT_1436d67e0[];
extern Entry DAT_1436d76c8[];
extern uint32_t DAT_1458d417c;
extern uint32_t DAT_1458d4180;

uint32_t FUN_1401537f0(uint32_t key)
{
    if (key == DAT_1458d4180)
        return DAT_1458d417c;

    uint32_t index = 0;
    Entry* entry = DAT_1436d67e0;
    int64_t end = (int64_t)DAT_1436d76c8;
    do
    {
        if (entry->value == key)
        {
            DAT_1458d417c = index;
            DAT_1458d4180 = key;
            return index;
        }
        ++entry;
        ++index;
    }
    while ((int64_t)entry < end);
    return 0;
}
}   // namespace f4m_1401537f0

// @f4 0x140153840
namespace f4m_140153840 {
struct Entry
{
    char* name;
    uint8_t unknown008[0x10];
};

extern Entry DAT_1436d67d8[];

uint32_t FUN_140153840(const char* text)
{
    uint32_t result = 0;
    if (text != 0)
    {
        uint32_t index = 0;
        Entry* entry = DAT_1436d67d8;
        while (index < 0x9f && result == 0)
        {
            if (_stricmp(text, entry->name) == 0)
                result = index;
            ++index;
            ++entry;
        }
    }
    return result;
}
}   // namespace f4m_140153840

// @f4 0x1401538c0
namespace f4m_1401538c0 {
// TESForm::ChunkIDToString  // src: PDB 1.10.155
// Writes the four bytes of a chunk id into a buffer as text, NUL terminated at [4].
void FUN_1401538c0(int aeID, char *apBuffer, unsigned int uiBufSize)
{
    if (apBuffer && uiBufSize >= 5) {
        apBuffer[0] = (char)aeID;
        apBuffer[4] = 0;
        apBuffer[1] = (char)(aeID >> 8);
        apBuffer[2] = (char)(aeID >> 16);
        apBuffer[3] = (char)((unsigned int)aeID >> 24);
    }
}
}   // namespace f4m_1401538c0

// @f4 0x1401538f0
namespace f4m_1401538f0 {
struct ShaderDescriptionEntry {
    const char* name;
    char reserved[16];
};

struct TESEffectShader {
    char base[0x14];
    unsigned int formId;
    char reserved[2];
    unsigned char descriptionIndex;
};

extern const ShaderDescriptionEntry DAT_1436d67d8[];
extern const char DAT_142c59ad8[];
extern const char DAT_142c4bb83[];

int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);

void FUN_1401538f0(const TESEffectShader* shader, char* buffer, unsigned int capacity) {
    FUN_1400431d0(buffer, capacity, DAT_142c59ad8,
        DAT_1436d67d8[shader->descriptionIndex].name, DAT_142c4bb83, shader->formId);
}
}   // namespace f4m_1401538f0

// @f4 0x140153940
namespace f4m_140153940 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext {
    uint32_t context;
};

class BSReadWriteLock;
extern BSReadWriteLock DAT_1458d4130;
extern BSReadWriteLock DAT_1458d4138;
void FUN_141b109b0(BSReadWriteLock* lock);
void FUN_141b10c00(BSReadWriteLock* lock);

void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

struct TESForm;

struct FormMapEntry {
    uint32_t key;
    TESForm* value;
    FormMapEntry* next;
};

struct FormMapIterator {
    FormMapEntry* entry;
    FormMapIterator(FormMapEntry* e) : entry(e) {}
};

// Receives the value of a removed entry.
struct RemovedValue {
    TESForm** value;
};

struct FormScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    FormMapEntry* sentinel;
    uint64_t unk18;
    FormMapEntry* entries;

    bool FUN_140156210(FormMapEntry* table, uint32_t hash, const uint32_t& key, const RemovedValue& removed);

    FormMapIterator Find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(hash, key, 0);
        FormMapEntry* found = 0;
        if (entries) {
            FormMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return FormMapIterator(found);
    }

    bool Remove(const uint32_t& key, TESForm*& value)
    {
        uint32_t hash;
        FUN_141b107a0(hash, key, 0);
        RemovedValue out = { &value };
        return FUN_140156210(entries, hash, key, out);
    }
};

struct FormMap {
    uint64_t unk00;
    FormScatterTable table;

    bool GetAt(const uint32_t& key, TESForm*& value)
    {
        FormMapIterator it = table.Find(key);
        bool found = it.entry != 0;
        if (found) {
            value = it.entry->value;
        }
        return found;
    }
};

extern FormMap* DAT_1458d36c8;

struct FormListeners {
    void FUN_140cdd070(TESForm* form);
};
extern FormListeners* DAT_145a73360;

struct FormIDListeners {
    void FUN_1401156a0(uint32_t formID);
};
extern FormIDListeners* DAT_1458cf080;

struct TESForm {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;

    bool IsFlagBit14Set() const { return (formFlags >> 14) & 1; }

    void FUN_140153940();
};

void TESForm::FUN_140153940()
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x56;
    if (!IsFlagBit14Set() && DAT_1458d36c8) {
        TESForm* removedForm = 0;
        bool removed = false;
        FUN_141b109b0(&DAT_1458d4130);
        FUN_141b109b0(&DAT_1458d4138);
        TESForm* existing = 0;
        DAT_1458d36c8->GetAt(formID, existing);
        if (!existing || existing == this) {
            DAT_1458d36c8->table.Remove(formID, removedForm);
            removed = true;
        }
        FUN_141b10c00(&DAT_1458d4138);
        FUN_141b10c00(&DAT_1458d4130);
        if (removed) {
            if (DAT_145a73360) {
                DAT_145a73360->FUN_140cdd070(this);
            }
            if (DAT_1458cf080) {
                DAT_1458cf080->FUN_1401156a0(formID);
            }
        }
    }
    DAT_146a8c9c0 = saved.context;
}
}   // namespace f4m_140153940

// @f4 0x140153ae0
namespace f4m_140153ae0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153ae0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x20000u;
    else
        form->formFlags &= ~0x20000u;
}
}   // namespace f4m_140153ae0

// @f4 0x140153b00
namespace f4m_140153b00 {
struct Object_140153b00
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void Update(int now); // slot 13

    void FUN_140153b00(bool value); // set flag bit 6

    uint8_t  pad08[8];
    uint32_t flags; // 0x10
};

void Object_140153b00::FUN_140153b00(bool value)
{
    uint32_t f = flags;
    if (((uint8_t)(f >> 6) & 1) != value)
    {
        if (value)
        {
            flags = f | 0x40;
        }
        else
        {
            flags = f & ~0x40;
        }
        Update(1);
    }
}
}   // namespace f4m_140153b00

// @f4 0x140153b50
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace f4m_140153b50 {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
};
#endif

void FUN_140153b50(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 16;
    if (form->hasFlag(mask) != enabled) {
        if (enabled) {
            form->formFlags |= mask;
        } else {
            form->formFlags &= ~mask;
        }
        form->AddChange(1);
    }
}
}   // namespace f4m_140153b50
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x140153ba0
namespace f4m_140153ba0 {
struct Object_140153ba0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void Update(int now); // slot 13

    void FUN_140153ba0(bool value); // set flag bit 6

    uint8_t  pad08[8];
    uint32_t flags; // 0x10
};

void Object_140153ba0::FUN_140153ba0(bool value)
{
    uint32_t f = flags;
    if (((uint8_t)(f >> 6) & 1) != value)
    {
        if (value)
        {
            flags = f | 0x40;
        }
        else
        {
            flags = f & ~0x40;
        }
        Update(1);
    }
}
}   // namespace f4m_140153ba0

// @f4 0x140153bf0
namespace f4m_140153bf0 {
struct Record {
    void* unk00;
    void* unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t type;
};

bool FUN_140153bf0(Record* record)
{
    bool result = false;
    uint32_t type = record->type;
    if (type == 0x2b || type == 0x69)
        result = (record->flags >> 30) & 1;
    return result;
}
}   // namespace f4m_140153bf0

// @f4 0x140153c10
namespace f4m_140153c10 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class AlchemyItem : public TESForm {
public:
    void FUN_140153c10(bool enabled);
};

// src: RTTI for AlchemyItem, virtual slot 38; the enabled state clears the inhibiting record flag.
void AlchemyItem::FUN_140153c10(bool enabled)
{
    if (enabled)
        formFlags &= ~0x200u;
    else
        formFlags |= 0x200u;
}
}   // namespace f4m_140153c10

// @f4 0x140153c30
namespace f4m_140153c30 {
bool FUN_140153c30(int32_t type)
{
    switch (type) {
    case 27:
    case 28:
    case 36:
    case 37:
    case 38:
    case 40:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_140153c30

// @f4 0x140153c60
namespace f4m_140153c60 {
struct Form_140153c60
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void Changed(uint32_t flags); // slot 13
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void* GetData(); // slot 51

    void FUN_140153c60(bool value);

    uint8_t  pad08[8];
    uint32_t flags; // 0x10, bit 22
};

// Sets or clears flag bit 22 and, when it changes and the form has data, reports the change.
void Form_140153c60::FUN_140153c60(bool value)
{
    uint32_t f = flags;
    if (static_cast<bool>((f >> 22) & 1) != value)
    {
        if (value)
        {
            f |= 1 << 22;
        }
        else
        {
            f &= ~(1u << 22);
        }
        flags = f;
        if (GetData())
        {
            Changed(1);
        }
    }
}
}   // namespace f4m_140153c60

// @f4 0x140153cc0
namespace f4m_140153cc0 {
struct Object
{
	char pad00[0x14];
	unsigned int uiID;
};
extern void* DAT_1458cf080;
void FUN_14011b060(void* apThis, unsigned int auiID);

void FUN_140153cc0(Object* apThis)
{
	FUN_14011b060(DAT_1458cf080, apThis->uiID);
}
}   // namespace f4m_140153cc0

// @f4 0x140153ce0
namespace f4m_140153ce0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x10;
    } else {
        fields[4] &= ~0x10;
    }
}
}   // namespace f4m_140153ce0

// @f4 0x140153d00
namespace f4m_140153d00 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x1;
    } else {
        fields[4] &= ~0x1;
    }
}
}   // namespace f4m_140153d00

// @f4 0x140153d20
namespace f4m_140153d20 {
// Marks a form deleted or not; when that changes, the form records a change of its form flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type; formFlags, the change type and the flag test after CommonLibF4
// TESForms.h, slots no allowed source names by their offset.
// src: RTTI (TESForm)
class TESForm
{
public:
    enum
    {
        kDeleted = 1u << 5,
        kFormFlagsChange = 1u << 0   // CHANGE_TYPE::kFormFlags
    };

    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual bool AddChange(uint32_t changeFlags);   // src: CommonLibF4 TESForms.h, slot 0x0D

    void FUN_140153d20(bool deleted);   // SetDelete (src: CommonLibF4 TESForms.h, slot 0x28)

    unsigned char unknown008[0x8];
    uint32_t formFlags;
};

void TESForm::FUN_140153d20(bool deleted)
{
    uint32_t flags = formFlags;
    bool wasDeleted = (flags >> 5) & 1;
    if (wasDeleted != deleted)
    {
        formFlags = deleted ? (flags | kDeleted) : (flags & ~kDeleted);
        AddChange(kFormFlagsChange);
    }
}
}   // namespace f4m_140153d20

// @f4 0x140153d70
namespace f4m_140153d70 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x8;
    } else {
        fields[4] &= ~0x8;
    }
}
}   // namespace f4m_140153d70

// @f4 0x140153d90
namespace f4m_140153d90 {
// src: RTTI (TESForm); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void SetAltered(bool altered);

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 10
};

void TESForm::SetAltered(bool altered)
{
    MemoryContextScope scope(0x56);
    if (altered)
        formFlags |= 2;
    else
        formFlags &= ~2u;
}
}   // namespace f4m_140153d90

// @f4 0x140153de0
namespace f4m_140153de0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153de0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x1000u;
    else
        form->formFlags &= ~0x1000u;
}
}   // namespace f4m_140153de0

// @f4 0x140153e00
namespace f4m_140153e00 {
class FlaggedObject
{
public:
    virtual ~FlaggedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D(uint32_t changed);

    uint64_t unk08;
    uint32_t flags;

    bool IsEnabled() const
    {
        return ((flags >> 6) & 1) != 0;
    }

    void FUN_140153e00(bool enable);
};

// Sets or clears flag bit 6 and notifies the object when the value changes.
void FlaggedObject::FUN_140153e00(bool enable)
{
    if (IsEnabled() != enable)
    {
        if (enable)
            flags |= 0x40;
        else
            flags &= ~0x40;
        Unk0D(1);
    }
}
}   // namespace f4m_140153e00

// @f4 0x140153e50
namespace f4m_140153e50 {
// src: reasoned name. Sets or clears a bit flag and notifies through a virtual method.
struct Obj
{
    void** vtbl;          // 0x00
    uint8_t pad[0x8];     // 0x08
    uint32_t flags;       // 0x10
};

void FUN_140153e50(Obj* self, bool enable)
{
    uint32_t f = self->flags;
    bool current = (f >> 16) & 1;
    if (current == enable)
        return;
    if (enable)
        f |= (1u << 16);
    else
        f &= ~(1u << 16);
    self->flags = f;
    ((void(*)(Obj*, int))self->vtbl[13])(self, 1);
}
}   // namespace f4m_140153e50

// @f4 0x140153ea0
namespace f4m_140153ea0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153ea0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x80u;
    else
        form->formFlags &= ~0x80u;
}
}   // namespace f4m_140153ea0

// @f4 0x140153ec0
namespace f4m_140153ec0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153ec0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x10000u;
    else
        form->formFlags &= ~0x10000u;
}
}   // namespace f4m_140153ec0

// @f4 0x140153ee0
namespace f4m_140153ee0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153ee0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x80u;
    else
        form->formFlags &= ~0x80u;
}
}   // namespace f4m_140153ee0

// @f4 0x140153f00
namespace f4m_140153f00 {
class TESForm;
class TESDataHandler;

extern TESDataHandler* DAT_145a73360;

void FUN_140153940(TESForm* form);
void FUN_140cdd070(TESDataHandler* handler, TESForm* form);

// A form: its flags at 0x10 (0x4000: temporary).  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    void SetTemporary();

    char unk00[0x10];
    uint32_t formFlags;
};

// Marks the form as temporary (not saved) and tells the shared handler about it, if there is one.  src: modding community (CommonLibF4 + Address Library)
void TESForm::SetTemporary()
{
    FUN_140153940(this);
    if (DAT_145a73360) {
        FUN_140cdd070(DAT_145a73360, this);
    }
    formFlags |= 0x4000;
}
}   // namespace f4m_140153f00

// @f4 0x140153f80
namespace f4m_140153f80 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153f80(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x100000u;
    else
        form->formFlags &= ~0x100000u;
}
}   // namespace f4m_140153f80

// @f4 0x140153fa0
namespace f4m_140153fa0 {
class TESFileArray;
struct TESForm
{
    virtual ~TESForm();
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153fa0(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 25;
    if (enabled)
        form->formFlags |= mask;
    else
        form->formFlags &= ~mask;
}
}   // namespace f4m_140153fa0

// @f4 0x140153fc0
namespace f4m_140153fc0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153fc0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000000u;
    else
        form->formFlags &= ~0x2000000u;
}
}   // namespace f4m_140153fc0

// @f4 0x140153fe0
namespace f4m_140153fe0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void FUN_140153fe0(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x10000000u;
    else
        form->formFlags &= ~0x10000000u;
}
}   // namespace f4m_140153fe0
