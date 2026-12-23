// src/f4staging/f4blk_1406a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"

// @f4 0x1406a7120
namespace f4m_1406a7120 {
struct Object
{
    void** values;
    uint8_t* keys;
    uint16_t count;
};

void* FUN_1406a7120(Object* object, uint8_t key)
{
    void* result = nullptr;
    uint16_t count = object->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (object->keys[i] == key)
        {
            result = object->values[i];
            i = count;
        }
    }
    return result;
}
}   // namespace f4m_1406a7120

// @f4 0x1406a7160
namespace f4m_1406a7160 {
struct PackageData
{
    virtual ~PackageData();
};

struct PackageDataList
{
    PackageData** entries;
    uint8_t* entryFlags;
    uint16_t count;
};

void FUN_1406a7160(PackageDataList* list, PackageData* entry)
{
    const uint32_t count = list->count;
    uint32_t index = 0;
    if (count)
    {
        PackageData** entries = list->entries;
        do
        {
            if (entries[index] == entry)
                goto removeEntry;
        } while (++index < count);
        return;

    removeEntry:
        for (uint32_t next = index + 1; next < list->count; ++next)
        {
            list->entries[next - 1] = list->entries[next];
            list->entryFlags[next - 1] = list->entryFlags[next];
        }
        delete entry;
        --list->count;
    }
}
}   // namespace f4m_1406a7160

// @f4 0x1406a71f0
namespace f4m_1406a71f0 {
class IPackageData
{
public:
    virtual ~IPackageData();
};

class BGSPackageDataList
{
public:
    void RemoveByUID(unsigned char aiUid);

    IPackageData** pDataA;          // 0x00
    unsigned char* pUIDsA;          // 0x08
    uint16_t uiDataSize;            // 0x10
    unsigned char ucNextUID;        // 0x12
};

// src: PC_PDB_2019 0x1406a71f0
void BGSPackageDataList::RemoveByUID(unsigned char aiUid)
{
    uint32_t index = 0;
    while (index < uiDataSize)
    {
        if (pUIDsA[index] == aiUid)
        {
            IPackageData* data = pDataA[index];
            for (uint32_t i = index + 1; i < uiDataSize; ++i)
            {
                pDataA[i - 1] = pDataA[i];
                pUIDsA[i - 1] = pUIDsA[i];
            }
            if (data)
                delete data;
            --uiDataSize;
            return;
        }
        ++index;
    }
}
}   // namespace f4m_1406a71f0

// @f4 0x1406a7290
namespace f4m_1406a7290 {
// addr: 0x1406a7290
// src: reasoned from list setter shape
struct Data_1406a7290 { virtual void* Destroy(unsigned int flags); };
struct List_1406a7290 {
    Data_1406a7290** items;
    uint8_t* uids;
    uint16_t count;
};
bool FUN_1406a7290(List_1406a7290* self, uint8_t uid, Data_1406a7290* value)
{
    bool found = false;
    for (unsigned int i = 0; i < self->count; ++i) {
        if (self->uids[i] == uid) {
            if (self->items[i])
                self->items[i]->Destroy(1);
            self->items[i] = value;
            found = true;
            i = self->count;
        }
    }
    return found;
}
}   // namespace f4m_1406a7290

// @f4 0x1406a74d0
namespace f4m_1406a74d0 {
template <class T>
struct Arr_1406a74d0 {
    void* data;
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

struct Table_1406a74d0 {
    Arr_1406a74d0<uint64_t> keys;
    Arr_1406a74d0<uint8_t> values;
    uint16_t size;

    uint8_t FUN_1406a74d0(uint64_t key);
};
uint8_t Table_1406a74d0::FUN_1406a74d0(uint64_t key) {
    uint32_t n = size;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n; ++i) {
        if (keys[i] == key) {
            found = i;
            i = n;
        }
    }
    return found < n ? values[found] : 0xff;
}
}   // namespace f4m_1406a74d0

// @f4 0x1406a7530
namespace f4m_1406a7530 {
struct IPackageData
{
    virtual ~IPackageData();
};

class BGSPackageDataList
{
public:
    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;

    bool MoveTowardFront(IPackageData const* apData);
};

// src: PC_PDB_2019 0x1406a7530
bool BGSPackageDataList::MoveTowardFront(IPackageData const* apData)
{
    unsigned int size = uiDataSize;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;
    if (size) {
        do {
            if (pDataA[i] == apData) {
                found = i;
                i = size;
            }
            ++i;
        } while (i < size);
        if (found == 0)
            goto notFound;
    }
    if (found >= size) {
notFound:
        return false;
    }
    unsigned int prev = found - 1;
    if (prev >= size)
        return true;
    IPackageData* tmp = pDataA[prev];
    pDataA[prev] = pDataA[found];
    pDataA[found] = tmp;
    unsigned char* uids = pUIDsA;
    unsigned char* a = &uids[found];
    unsigned char* b = &uids[prev];
    unsigned char t = *a;
    *a = *b;
    *b = t;
    return true;
}
}   // namespace f4m_1406a7530

// @f4 0x1406a75d0
namespace f4m_1406a75d0 {
// addr: 0x1406a75d0
// src: public symbol BGSPackageDataList::MoveTowardEnd, PC_PDB_2019 0x1406a75d0

class IPackageData_1406a75d0;

class BGSPackageDataList_1406a75d0
{
public:
    IPackageData_1406a75d0** pDataA;   // +0x00
    unsigned char* pUIDsA;             // +0x08
    unsigned short uiDataSize;         // +0x10
    unsigned char ucNextUID;           // +0x12

    unsigned int GetIndex(const IPackageData_1406a75d0* apData) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiDataSize; ++i) {
            if (pDataA[i] == apData) {
                uiIndex = i;
                i = uiDataSize;
            }
        }
        return uiIndex;
    }

    static void SwapUID(unsigned char& a, unsigned char& b)
    {
        unsigned char ucTemp = b;
        b = a;
        a = ucTemp;
    }

    void Swap(unsigned int a, unsigned int b)
    {
        if (a < uiDataSize && b < uiDataSize) {
            IPackageData_1406a75d0* pTemp = pDataA[a];
            pDataA[a] = pDataA[b];
            pDataA[b] = pTemp;
            SwapUID(pUIDsA[a], pUIDsA[b]);
        }
    }

    bool FUN_1406a75d0(const IPackageData_1406a75d0* apData);
};

// BGSPackageDataList::MoveTowardEnd
bool BGSPackageDataList_1406a75d0::FUN_1406a75d0(const IPackageData_1406a75d0* apData)
{
    unsigned int uiIndex = GetIndex(apData);
    if (uiIndex == 0xFFFFFFFF || uiIndex + 1 >= uiDataSize) {
        return false;
    }
    Swap(uiIndex, uiIndex + 1);
    return true;
}
}   // namespace f4m_1406a75d0

// @f4 0x1406a7660
namespace f4m_1406a7660 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint8_t DAT_1438cce00[];
extern "C" uint8_t DAT_1438cc980[];

struct Cls_1406a7660 {
    void** data;
    void* unk08;
    uint16_t count;
    uint8_t unk12;
};

extern "C" void FUN_1406a7660(Cls_1406a7660* self)
{
    if (self->count != 0) {
        for (uint32_t i = 0; i < self->count; ++i) {
            void* p = self->data[i];
            if (p != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
            }
        }
        void** data = self->data;
        if (*reinterpret_cast<int*>(DAT_1438cce00) != 2) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, data, false);
        void* unk08 = self->unk08;
        if (*reinterpret_cast<int*>(DAT_1438cce00) != 2) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, unk08, false);
    }
    self->data = nullptr;
    self->unk08 = nullptr;
    self->count = 0;
    self->unk12 = 0;
}
}   // namespace f4m_1406a7660

// @f4 0x1406a7740
namespace f4m_1406a7740 {
struct Element
{
    virtual void unknown0();
    virtual void unknown8();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void Notify(unsigned int a, unsigned int b, unsigned int* value);
};

struct ItemList
{
    Element**        items;
    unsigned __int64 unknown08;
    unsigned short   count;
};

void FUN_1406a7740(ItemList* list, unsigned int a, unsigned int b, const unsigned int* value)
{
    for (unsigned int index = 0; index < list->count; ++index)
    {
        Element* element = list->items[index];
        if (element != 0)
        {
            unsigned int argument = *value;
            element->Notify(a, b, &argument);
        }
    }
}
}   // namespace f4m_1406a7740

// @f4 0x1406a77c0
namespace f4m_1406a77c0 {
class Entry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool unknown060();
};

struct Array
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint16_t count;
};

bool FUN_1406a77c0(Array* array)
{
    uint32_t index = 0;
    bool found = false;
    while (index < array->count)
    {
        Entry* entry = array->entries[index];
        if (entry && entry->unknown060())
        {
            index = array->count;
            found = true;
        }
        ++index;
    }
    return found;
}
}   // namespace f4m_1406a77c0

// @f4 0x1406a7830
namespace f4m_1406a7830 {
// src: symbol map (BSFixedString)
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveString(const char* apString, uint32_t auiFlags);
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiOffset);

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8) {
            SaveDataEndian(&arValue, sizeof(T), sizeof(T), 0);
        } else {
            const T value = arValue;
            const uint32_t uiNewSize = uiSize + sizeof(T);
            if (uiNewSize > uiCapacity) ExpandBuffer(uiNewSize);
            *(T*)(pBuffer + uiSize) = value;
            uiSize = uiNewSize;
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint8_t Header[0x10];
    void* pForm;
};

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    // Whether this data differs from the baseline data of the same type.
    virtual bool vf04(const IPackageData* apBaseline) const;
    virtual void vf05();
    virtual void vf06();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual const BSFixedString& GetTypeName() const;
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    IPackageData* GetByUID(uint8_t aiUID) const
    {
        IPackageData* pData = 0;
        for (uint32_t i = 0; i < uiDataSize; ++i) {
            if (pUIDsA[i] == aiUID) {
                pData = pDataA[i];
                i = uiDataSize;
            }
        }
        return pData;
    }
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const BGSPackageDataList* apBaselineData);

    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a7830
void BGSPackageDataList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const BGSPackageDataList* apBaselineData)
{
    uint32_t uiSaved = 0;
    const uint32_t uiOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (uint32_t i = 0; i < uiDataSize; ++i) {
        IPackageData* pData = pDataA[i];
        uint8_t uID = pUIDsA[i];
        const BSFixedString& rTypeName = pData->GetTypeName();
        IPackageData* pBaseline = apBaselineData->GetByUID(uID);
        if (!(pBaseline->GetTypeName() == rTypeName) || pData->vf04(pBaseline)) {
            ++uiSaved;
            apSaveGameBuffer->SaveData(uID);
            apSaveGameBuffer->SaveString(rTypeName.QString(), 0);
            pData->SaveGame(apSaveGameBuffer);
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiSaved, uiOffset);
}
}   // namespace f4m_1406a7830

// @f4 0x1406a7990
namespace f4m_1406a7990 {
// src: PC_PDB_2019 0x1406a7990 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// unsigned char 0x140043f00; SaveSimpleData<unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (QString)
class BSFixedString
{
public:
    const char* QString() const;

private:
    void* pData;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 6, SaveGame in slot 7, slots 8 to 10, QType in slot 11)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual const BSFixedString& QType() const = 0;
};

// src: PDB 1.10.155 (members, SaveGameAllData; the size, 0x18)
class BGSPackageDataList
{
public:
    void SaveGameAllData(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;
};

// Saves every package data of the list (its unique id, its type's name and the data itself) behind a count reserved
// in front of them and filled in after them. Each item's type is read before its id is saved, as the game's code does.
// The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSPackageDataList::SaveGameAllData(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int countPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (unsigned int i = 0; i < uiDataSize; ++i)
    {
        IPackageData* data = pDataA[i];
        unsigned char uID = pUIDsA[i];
        const BSFixedString& type = data->QType();
        apSaveGameBuffer->SaveData(&uID, sizeof(uID), 0);
        apSaveGameBuffer->SaveString(type.QString(), 0);
        data->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiDataSize, countPosition);
}
}   // namespace f4m_1406a7990

// @f4 0x1406a7a80
namespace f4m_1406a7a80 {
// A loaded object: deleted through slot 0, loaded through slot 8 (vtable offset 0x40).
class LoadedObject {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Load(void* stream);          // 8
};

// A factory: slot 1 makes a new object.
class LoadedObjectFactory {
public:
    virtual void Unk00();
    virtual LoadedObject* Create();  // 1
};

// A factory table entry (24 bytes): the name, the factory and the chain link.
struct FactoryEntry {
    const char* name;               // 00
    LoadedObjectFactory* factory;   // 08
    FactoryEntry* next;             // 10 (NULL: empty)
};

// The factory registry: a scatter table with inline storage, keyed by pooled name.
struct FactoryRegistry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    FactoryEntry* sentinel;      // 0018
    char storage[0x1800];        // 0020
    FactoryEntry* entries;       // 1820
};

// The owner of the loaded objects: one object per type.
struct LoadedObjectOwner {
    LoadedObject** objects;      // 00
    uint8_t* types;              // 08
    uint16_t count;              // 10
};

// A pooled name (BSFixedString).
struct LoadedObjectName {
    const char* data;   // 00
};

uint32_t FUN_140d06dc0(void* stream) throw();                                                  // reads a count
void FUN_141b41ca0(LoadedObjectName* name) throw();                                           // BSFixedString's constructor
void FUN_140d06e20(void* stream, void* data, uint32_t size, uint32_t count) throw();          // reads raw data
void FUN_140d06d40(void* stream, LoadedObjectName* name) throw();                              // reads a name
FactoryRegistry* FUN_1406a90b0() throw();                                                      // the factory registry
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed) throw();                   // hashes a pooled name
void FUN_1406a7320(LoadedObjectOwner* owner, LoadedObject* object, uint8_t type) throw();      // adds an object
void FUN_141b41e60(LoadedObjectName* name) throw();                                            // BSFixedString's destructor

// The registry entry for a name, or NULL.
inline FactoryEntry* FactoryFind(FactoryRegistry* registry, const LoadedObjectName& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    FactoryEntry* result = NULL;
    if (registry->entries) {
        FactoryEntry* entry = &registry->entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->name == key.data) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return result;
}

// src: reasoned name (loads an owner's objects; the real name is not known yet).
// Reads the object count, then for each a type byte and a factory name: makes the object with that factory, loads
// it, and either replaces the owner's object of the same type (deleting the old one) or adds it.
void FUN_1406a7a80(LoadedObjectOwner* owner, void* stream)
{
    const uint32_t count = FUN_140d06dc0(stream);
    if (count) {
        size_t remaining = count;
        do {
            LoadedObjectName name;
            FUN_141b41ca0(&name);
            uint8_t type;
            FUN_140d06e20(stream, &type, 1, 1);
            FUN_140d06d40(stream, &name);
            LoadedObject* object = NULL;
            FactoryEntry* entry = FactoryFind(FUN_1406a90b0(), name);
            if (entry && entry->factory) {
                object = entry->factory->Create();
            }
            object->Load(stream);
            bool replaced = false;
            const uint8_t objectType = type;
            for (uint32_t i = 0; i < owner->count; ++i) {
                if (owner->types[i] == objectType) {
                    if (owner->objects[i]) {
                        owner->objects[i]->DeleteThis(1);
                    }
                    owner->objects[i] = object;
                    replaced = true;
                    i = owner->count;
                }
            }
            if (!replaced) {
                FUN_1406a7320(owner, object, type);
            }
            FUN_141b41e60(&name);
        } while (--remaining);
    }
}
}   // namespace f4m_1406a7a80

// @f4 0x1406a7c20
namespace f4m_1406a7c20 {
// src: PC_PDB_2019 0x1406a7c20
// Hands out the next package data id that no entry in the list uses yet (0xff when all are taken).

class BGSPackageDataList
{
public:
    unsigned char GetNextUID();

    void* pFirst;
    unsigned char* pUIDs;
    uint16_t usCount;
    unsigned char ucNextUID;
};

unsigned char BGSPackageDataList::GetNextUID()
{
    unsigned char ucUID = ucNextUID;
    bool bInUse = true;
    unsigned int uiTries = 0;
    while (bInUse && uiTries < 0xff)
    {
        ucUID = ucNextUID;
        unsigned int uiCount = usCount;
        ++uiTries;
        unsigned char ucNext = ucUID + 1;
        ucNextUID = ucNext;
        if (ucNextUID >= 0xff)
            ucNextUID = 0;
        bInUse = false;
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            if (pUIDs[i] == ucUID)
            {
                bInUse = true;
                i = uiCount;
            }
        }
    }
    if (bInUse)
        ucUID = 0xff;
    return ucUID;
}
}   // namespace f4m_1406a7c20

// @f4 0x1406a7d40
namespace f4m_1406a7d40 {
// Removes the entry of the given type from the owner's list; returns whether there was one.

struct TypedEntry
{
	void* data;     // 00
	uint8_t type;   // 08
	uint8_t unk09;  // 09
	uint16_t unk0A; // 0A
	uint32_t unk0C; // 0C
};

struct TypedEntryArray
{
	void FUN_1406a91e0(uint32_t a_index, uint32_t a_count);  // remove

	uint32_t IndexOf(uint8_t a_type) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
			if (data[i].type == a_type)
				found = i;
		}
		return found;
	}

	TypedEntry* data;   // 00
	uint32_t capacity;  // 08
	uint32_t unk0C;     // 0C
	uint32_t size;      // 10
};

struct TypedEntryOwner
{
	bool FUN_1406a7d40(uint8_t a_type);

	uint64_t unk00;           // 00
	TypedEntryArray entries;  // 08
};

bool TypedEntryOwner::FUN_1406a7d40(uint8_t a_type)
{
	uint32_t index = entries.IndexOf(a_type);
	bool found = index != 0xFFFFFFFF;
	if (index != 0xFFFFFFFF)
		entries.FUN_1406a91e0(index, 1);
	return found;
}
}   // namespace f4m_1406a7d40

// @f4 0x1406a7db0
namespace f4m_1406a7db0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }

    // The index of the first element equal to the item, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted, 4 bytes: the reference count)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

// The names a package gives its data, by data index.  src: PC_PDB_2019 (BGSPackageDataNameMap, 32 bytes: NameMap at 0x8)
class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    // src: PC_PDB_2019 (BGSPackageDataNameMap::NameMapData, 16 bytes; fields from the offsets this function reads)
    struct NameMapData
    {
        // Entries are matched by their data index.
        bool operator==(const NameMapData& arRhs) const { return cDataIndex == arRhs.cDataIndex; }

        BSFixedString strName;
        unsigned char cDataIndex;
        unsigned char cDataType;
    };

    bool Compare(BGSPackageDataNameMap& arOtherMap) const;

    BSTArray<NameMapData> NameMap;
};

// Compares the entries of two name maps by data index. As in the game, equal sizes return true at once;
// otherwise true when an entry is missing from the other map or its type or name differs.
// src: PC_PDB_2019 0x1406a7db0
bool BGSPackageDataNameMap::Compare(BGSPackageDataNameMap& arOtherMap) const
{
    const BSTArray<NameMapData>& kOtherMap = arOtherMap.NameMap;
    bool bResult = NameMap.size == kOtherMap.size;
    if (!bResult)
    {
        for (BSTArray<NameMapData>::const_iterator it = NameMap.begin(), itEnd = NameMap.end(); it != itEnd; ++it)
        {
            const unsigned int uiIndex = kOtherMap.GetItemIndex(*it);
            bResult = uiIndex == 0xffffffff;
            if (bResult)
                break;
            const NameMapData& rOther = kOtherMap[uiIndex];
            bResult = it->cDataType != rOther.cDataType || it->strName.pData != rOther.strName.pData;
            if (bResult)
                break;
        }
    }
    return bResult;
}
}   // namespace f4m_1406a7db0

// @f4 0x1406a7e90
namespace f4m_1406a7e90 {
namespace BSStringPool
{
    class Entry;
}

// The engine's interned string handle; the shared header does not declare its destructor yet (Q5: private copy).
// src: PC_PDB_2019 (BSFixedString, 8 bytes)
class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

// A heap-allocated BSTArray (the members this file uses).
// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);

    T* begin() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data) + size;
        return p;
    }
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted, 4 bytes)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BGSPackageDataNameMap, 0x20 bytes)
class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    struct NameMapData;

    void Copy(BGSPackageDataNameMap& arOtherMap);

    BSTArray<NameMapData, BSTArrayHeapAllocator> NameMap;   // 0x08
};

// One named package data entry (0x10 bytes).
struct BGSPackageDataNameMap::NameMapData
{
    BSFixedString Name;
    void* pData;
};

// Replaces this map's entries with copies of the other map's.
// src: PC_PDB_2019 0x1406a7e90
void BGSPackageDataNameMap::Copy(BGSPackageDataNameMap& arOtherMap)
{
    BSTArray<NameMapData, BSTArrayHeapAllocator>& rNameMap = NameMap;   // Q14: array reached through a reference
    NameMapData* pEntry = static_cast<NameMapData*>(rNameMap.data);
    if (pEntry)
    {
        const uint32_t uiSize = rNameMap.size;
        for (uint32_t i = 0; i < uiSize; ++i, ++pEntry)
            pEntry->~NameMapData();
        rNameMap.size = 0;
    }

    const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&rNameMap);
    rNameMap.SetAllocSize(kFunctor, rNameMap.capacity, arOtherMap.NameMap.size, sizeof(NameMapData));

    NameMapData* pOther = arOtherMap.NameMap.begin();
    NameMapData* const pOtherEnd = arOtherMap.NameMap.end();
    for (; pOther != pOtherEnd; ++pOther)
        rNameMap.Add(*pOther);
}
}   // namespace f4m_1406a7e90

// @f4 0x1406a7fc0
namespace f4m_1406a7fc0 {
class BSFixedString {
public:
    const char* QString() const;

    const char* pData;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t aIndex) const {
        return static_cast<const T*>(data)[aIndex];
    }

    template <class TKey>
    uint32_t Find(const TKey& arKey) const {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == arKey) {
                uiFound = i;
            }
        }
        return uiFound;
    }
};

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString Name;
        unsigned char ucUID;

        bool operator==(unsigned char aucUID) const {
            return ucUID == aucUID;
        }
    };

    const char* GetName(unsigned char aucUID) const;

    uint32_t uiRefCount;
    BSTArray<NameMapData> NameMap;
};

// src: PC_PDB_2019 0x1406a7fc0
const char* BGSPackageDataNameMap::GetName(unsigned char aucUID) const {
    const char* pResult = "<unknown>";
    uint32_t uiFound = NameMap.Find(aucUID);
    if (uiFound != 0xFFFFFFFF) {
        pResult = NameMap[uiFound].Name.QString();
    }
    return pResult;
}
}   // namespace f4m_1406a7fc0
