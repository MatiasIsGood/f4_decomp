// src/f4staging/f4blk_1404b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1404b3020
namespace f4m_1404b3020 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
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

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)
    BSFixedString* FUN_141b41d40(const char* string);             // constructor
    BSFixedString& FUN_141b41fc0(BSFixedString& other);           // move assignment
    void FUN_141b41e60();                                         // destructor

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: reasoned name (named member at 0x20, virtual setter at slot 8)
class MaterialTypeName
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void SetName(const char* name);                       // slot 8

    uint8_t pad08[0x30 - 0x08];
};

class BGSImpactDataSet;

// src: RTTI (BGSMaterialType)
class BGSMaterialType : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    void FUN_1404b36f0();                                         // CalcMaterialID

    MaterialTypeName m_name;                // 20 ANAM
    BGSMaterialType* m_parent;              // 50 PNAM
    BGSImpactDataSet* m_havokImpactDataSet; // 58 HNAM
    BSFixedString m_breakableFXModel;       // 60 MNAM
    uint8_t pad68[0x6c - 0x68];
    float m_color[3];                       // 6c CNAM
    float m_buoyancy;                       // 78 BNAM
    uint32_t m_flags;                       // 7c FNAM
};

// src: symbol map (BGSMaterialType::Load)
bool BGSMaterialType::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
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
        case CHUNK_ANAM: {
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* name = buffer.m_data;
            file->FUN_140131a50(name);
            m_name.SetName(name);
            buffer.FUN_141b0ed40();
            break;
        }
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_parent = (BGSMaterialType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_MNAM: {
            char buffer[0x104];
            file->FUN_1401317f0(buffer, sizeof(buffer));
            BSFixedString model;
            m_breakableFXModel.FUN_141b41fc0(*model.FUN_141b41d40(buffer));
            model.FUN_141b41e60();
            FUN_1404b36f0();
            break;
        }
        case CHUNK_CNAM:
            file->FUN_1401317f0(m_color, sizeof(m_color));
            break;
        case CHUNK_BNAM:
            file->FUN_1401317f0(&m_buoyancy, sizeof(m_buoyancy));
            break;
        case CHUNK_FNAM:
            file->FUN_1401317f0(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_HNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_havokImpactDataSet = (BGSImpactDataSet*)(uintptr_t)formID;
            break;
        }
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
    outer.Restore();
    return true;
}
}   // namespace f4m_1404b3020

// @f4 0x1404b33a0
namespace f4m_1404b33a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    // src: symbol map (TESForm::SetInitialized)
    void FUN_140153d70(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: PC_PDB_2019
class BGSImpactDataSet : public TESForm
{
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, typename Traits::ValueType arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BGSMaterialType;

typedef BSTScatterTableTraits<uint32_t, BGSMaterialType*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSMaterialType*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MaterialTypeTraits;

extern BSTScatterTable<MaterialTypeTraits> DAT_1436ef340;    // the material ID -> material type map

// src: PC_PDB_2019
class BGSMaterialType : public TESForm
{
public:
    virtual void InitItemImpl();

    uint8_t BreakableFXModel[0x50 - 0x20];  // 20 (TESModel)
    BGSMaterialType* pParentType;           // 50
    BGSImpactDataSet* pHavokImpactDataSet;  // 58
    const char* MaterialName;               // 60 (BSFixedString)
    uint32_t uiMaterialID;                  // 68
    float MaterialColor[3];                 // 6c (NiColor)
    float fBuoyancy;                        // 78
    uint32_t uiFlags;                       // 7c
};

// src: PC_PDB_2019 0x1404b33a0
void BGSMaterialType::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        {
            uint32_t uitempint;
            if (pParentType) {
                uitempint = (uint32_t)(uintptr_t)pParentType;
                AddCompileIndex(uitempint, GetFile(-1));
                TESForm* pform = GetFormByNumericID(uitempint);
                if (pform && pform->cFormType == 0x66)
                    pParentType = static_cast<BGSMaterialType*>(pform);
                else
                    pParentType = 0;
            }
            if (pHavokImpactDataSet) {
                uitempint = (uint32_t)(uintptr_t)pHavokImpactDataSet;
                AddCompileIndex(uitempint, GetFile(-1));
                TESForm* pform = GetFormByNumericID(uitempint);
                if (pform && pform->cFormType == 0x68)
                    pHavokImpactDataSet = static_cast<BGSImpactDataSet*>(pform);
                else
                    pHavokImpactDataSet = 0;
            }
        }
        DAT_1436ef340.SetAt(uiMaterialID, this);
        FUN_140153d70(true);
    }
    scope.Restore();
}
}   // namespace f4m_1404b33a0

// @f4 0x1404b3520
namespace f4m_1404b3520 {
class FUN_1404b3520_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Run(); // 0x18
};

// Reasoned: forwards to the interface member at 0x20.
struct FUN_1404b3520_Owner
{
    void FUN_1404b3520();

    uint8_t                 unk00[0x20];
    FUN_1404b3520_Interface part; // 0x20
};

void FUN_1404b3520_Owner::FUN_1404b3520()
{
    part.Run();
}
}   // namespace f4m_1404b3520

// @f4 0x1404b3540
namespace f4m_1404b3540 {
struct Node
{
    uint8_t unknown000[0x50];
    Node* unknown050;
};

bool FUN_1404b3540(Node* first, Node* last)
{
    bool found = false;
    if (last != nullptr && first != nullptr) {
        do {
            if (found)
                break;
            found = (first == last);
            if (!found)
                first = first->unknown050;
        } while (first != nullptr);
    }
    return found;
}
}   // namespace f4m_1404b3540

// @f4 0x1404b3570
namespace f4m_1404b3570 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_1404b3570(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1404b3570

// @f4 0x1404b3580
namespace f4m_1404b3580 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct BGSMaterialTypeHashEntry
{
    uint32_t key;
    uint8_t pad04[4];
    void* value;
    BGSMaterialTypeHashEntry* next;
};

extern uint32_t DAT_1436ef344;
extern BGSMaterialTypeHashEntry* DAT_1436ef350;
extern BGSMaterialTypeHashEntry* DAT_1436ef360;

__forceinline BGSMaterialTypeHashEntry* find_entry(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    BGSMaterialTypeHashEntry* result = 0;
    BGSMaterialTypeHashEntry* entries = DAT_1436ef360;
    if (entries)
    {
        BGSMaterialTypeHashEntry* entry = &entries[(uint64_t)(DAT_1436ef344 - 1) & hash];
        if (entry && entry->next)
        {
            BGSMaterialTypeHashEntry* sentinel = DAT_1436ef350;
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}

// src: PC_PDB_2019 0x1404b3580
void* FUN_1404b3580(unsigned int auiID)
{
    void* value = 0;
    BGSMaterialTypeHashEntry* entry = find_entry(auiID);
    if (entry)
        value = entry->value;
    return value;
}
}   // namespace f4m_1404b3580

// @f4 0x1404b3600
namespace f4m_1404b3600 {
uint64_t FUN_1404b3580();

extern unsigned char DAT_143848c20[];

uint64_t FUN_1404b3600()
{
    const uint64_t callResult1 = FUN_1404b3580();
    if (!(callResult1 == 0)) {
        return (callResult1 + 0x6c);
    }
    return reinterpret_cast<uintptr_t>(DAT_143848c20);
}
}   // namespace f4m_1404b3600

// @f4 0x1404b3630
namespace f4m_1404b3630 {
struct FUN_1404b3630_Data
{
    uint8_t unk00[0x7c];
    uint8_t flag : 1; // 0x7c
    uint8_t unkHigh : 7;
};

struct FUN_1404b3630_Object;
FUN_1404b3630_Data* FUN_1404b3580(FUN_1404b3630_Object* object);

// Reasoned: whether the object's data has the flag set (bit 0 at 0x7c).
struct FUN_1404b3630_Object
{
    bool FUN_1404b3630();
};

bool FUN_1404b3630_Object::FUN_1404b3630()
{
    FUN_1404b3630_Data* data = FUN_1404b3580(this);
    if (data)
        return data->flag;
    return false;
}
}   // namespace f4m_1404b3630

// @f4 0x1404b3660
namespace f4m_1404b3660 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
Object* FUN_1404b3580(void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

bool FUN_1404b3660(void* apArg1, void* apArg2)
{
    Object* result = (Object*)(FUN_1404b3580(apArg1, apArg2));
    void* value4;
    if (result != 0)
    {
        value4 = &result->m60;
    }
    else
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }
        value4 = DAT_1458d4170;
    }
    FUN_141b41ed0(apArg2, value4);
    return (result != 0);
}
}   // namespace f4m_1404b3660

// @f4 0x1404b36f0
namespace f4m_1404b36f0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_141b10470(void* self, void* ptr, uint32_t flag, uint32_t zero);

extern "C" void FUN_1404b36f0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* result = FUN_141b41fe0(p + 0x60);
    if (result != nullptr) {
        FUN_141b10470(p + 0x68, result, 1, 0);
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x68) = 0;
    }
}
}   // namespace f4m_1404b36f0

// @f4 0x1404b3730
namespace f4m_1404b3730 {
struct ScatterTableEntry1404b3730
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1404b3730* next;
};

struct ScatterTable1404b3730
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1404b3730* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1404b3730(ScatterTable1404b3730* table, ScatterTableEntry1404b3730* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1404b3730* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1404b3730* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1404b3730* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1404b3730

// @f4 0x1404b3800
namespace f4m_1404b3800 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1404b3800(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1404b3800

// @f4 0x1404b3870
namespace f4m_1404b3870 {
// Empties a scatter table: calls the given function on the key and value of every used entry and unlinks it;
// when asked, also frees the entry array. The free count and index restart at the capacity.

typedef unsigned int uint32_t;

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void* heap, int* state);                 // heap initialization
void FUN_141b0f2e0(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char key[8];
        unsigned char value[8];
        Entry* next;
    };

    typedef void (*DestroyFunction)(void* key, void* value);

    void FUN_1404b3870(DestroyFunction destroy, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void ScatterTable::FUN_1404b3870(DestroyFunction destroy, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                destroy(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release)
        {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1404b3870

// @f4 0x1404b3930
namespace f4m_1404b3930 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1404b4210(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1404b3930(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1404b4210(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1404b3930

// @f4 0x1404b3aa0
namespace f4m_1404b3aa0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1404b3930(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1404b4390(Object* object);

// Retries an operation until it succeeds.
void FUN_1404b3aa0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1404b3930(object, object->field_20, value, id, arg, extra))
        FUN_1404b4390(object);
}
}   // namespace f4m_1404b3aa0

// @f4 0x1404b3c30
namespace f4m_1404b3c30 {
class TESForm;
class BGSMaterialType;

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
ConcreteFormFactory<BGSMaterialType, 102>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(102, this);
}
}   // namespace f4m_1404b3c30

// @f4 0x1404b3ce0
namespace f4m_1404b3ce0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1404b4310(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1404b3ce0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1404b4310(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1404b3ce0

// @f4 0x1404b3dd0
namespace f4m_1404b3dd0 {
class TESForm;
class BGSMaterialType;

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
ConcreteFormFactory<BGSMaterialType, 102>::~ConcreteFormFactory()
{
    FUN_140151c30(102);
    FUN_140151af0(this);
}
}   // namespace f4m_1404b3dd0

// @f4 0x1404b3e50
namespace f4m_1404b3e50 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSMaterialTypeEntry* FUN_1404b3e50(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSMaterialTypeEntry* UintBGSMaterialTypeEntry::FUN_1404b3e50(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1404b3e50

// @f4 0x1404b3ea0
namespace f4m_1404b3ea0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSMaterialType (form type 0x66).
struct BGSMaterialTypeFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c90478; // ConcreteFormFactory<BGSMaterialType, 102> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSMaterialTypeFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMaterialType,102> (scalar deleting destructor)
BGSMaterialTypeFormFactory* BGSMaterialTypeFormFactory_DeletingDestructor(BGSMaterialTypeFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c90478;
    FUN_140151c30(0x66);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b3ea0

// @f4 0x1404b3f10
namespace f4m_1404b3f10 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c90478[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMaterialType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMaterialType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c90478;
    FUN_140151c30(102);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b3f10

// @f4 0x1404b3f80
namespace f4m_1404b3f80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404b2eb0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404b3f80(void* object, uint32_t flags)
{
    FUN_1404b2eb0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b3f80

// @f4 0x1404b3fe0
namespace f4m_1404b3fe0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSMaterialType*>>
struct UintBGSMaterialTypeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1404b3fe0(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSMaterialTypeEntryAllocator::FUN_1404b3fe0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSMaterialTypeEntry), 0, false);
}
}   // namespace f4m_1404b3fe0
