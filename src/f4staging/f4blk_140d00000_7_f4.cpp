// src/f4staging/f4blk_140d00000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <string.h>

// @f4 0x140d07330
namespace f4m_140d07330 {
class bhkCharacterController;
class AIProcess;

// Slot 0 is the virtual destructor; AsReference is slot 0x33, GetFormEditorID slot 0x3A.
class TESForm {
public:
    virtual ~TESForm();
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
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual TESObjectREFR* AsReference();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    uint32_t GetFormID() const { return iFormID; }
};

class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;

    // The actor's current AI process (+0x300).
    AIProcess* GetCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300); }
};

class BGSLoadGameBuffer {
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

class BGSLoadFormData {
public:
    BGSLoadFormData();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class AIProcess {
public:
    void LoadCharController(BGSLoadFormBuffer* apBuffer);
};

void SaveGameWarning(const char* format, ...);

class BGSSaveLoadBuffer {
public:
    void* unk00;
};

class BGSLoadGameSubBuffer {
public:
    void CreateLoadFormData(BGSLoadFormBuffer& arBuffer, TESForm* apForm);
    void LoadCharController(TESForm* apForm);

    BGSSaveLoadBuffer Buffer;
};

// src: PC_PDB_2019 0x140d07330
void BGSLoadGameSubBuffer::LoadCharController(TESForm* apForm)
{
    BGSLoadFormBuffer buffer;
    CreateLoadFormData(buffer, apForm);
    TESObjectREFR* ref = apForm->AsReference();
    if (ref) {
        Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            if (actor->GetCharController())
                actor->GetCurrentProcess()->LoadCharController(&buffer);
            else
                SaveGameWarning("Mobile Object '%s' %08X with queued char controller does not have one to load", apForm->GetFormEditorID(), apForm->GetFormID());
        } else {
            SaveGameWarning("Reference '%s' %08X with queued char controller is not a mobile object", apForm->GetFormEditorID(), apForm->GetFormID());
        }
    } else {
        SaveGameWarning("Form '%s' %08X with queued char controller is not a reference", apForm->GetFormEditorID(), apForm->GetFormID());
    }
}
}   // namespace f4m_140d07330

// @f4 0x140d07b50
namespace f4m_140d07b50 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

unsigned int GetVariableSizedValueSize(unsigned int auiValue);
void SaveVariableSizedValueToBuffer(char* apBuffer, unsigned int auiValue);

class TESForm;

class BGSSaveLoadBuffer
{
public:
    BGSSaveLoadBuffer() : pBuffer(0) {}

    void AllocateBuffer(unsigned int auiSize);

    char* pBuffer;   // name is a guess
};

class BGSLoadGameSubBuffer
{
public:
    BGSSaveLoadBuffer Buffer;
};

// A block of thread scrap memory (field names are guesses).
class BGSSaveLoadScrapBuffer
{
public:
    char* pBuffer;
    void* pScrapHeap;
    unsigned int uiSize;
};

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();   // placeholder: the virtuals are not used here

    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
    unsigned int LoadVariableSizedValue();

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSLoadFormData
{
public:
    TESForm* GetForm();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiCRC;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool SetAt(const Key& aKey, const Value& aValue) { return this->SetAtImpl(aKey, aValue); }
};

enum QUEUED_SUB_BUFFER_TYPE
{
};

class BGSSaveLoadQueuedSubBufferMap
{
public:
    void QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer* apLoadFormBuffer, TESForm* apParentForm);

    BSTHashMap<TESForm*, BGSLoadGameSubBuffer, BSTDefaultScatterTable> QueuedSubBuffers[3];
};

// src: PC_PDB_2019 0x140d07b50
void BGSSaveLoadQueuedSubBufferMap::QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer* apLoadFormBuffer,
                                                   TESForm* apParentForm)
{
    BGSLoadGameSubBuffer subBuffer;
    unsigned int uiDataSize;
    // Copy the sub-buffer: its header byte, the data size, then the data.
    {
        unsigned char ucHeader;   // first byte of the sub-buffer (meaning unknown)
        apLoadFormBuffer->LoadDataEndian(&ucHeader, 1, 1);
        uiDataSize = apLoadFormBuffer->LoadVariableSizedValue();
        if (uiDataSize)
        {
            unsigned int uiSizeBytes = GetVariableSizedValueSize(uiDataSize);
            subBuffer.Buffer.AllocateBuffer(uiDataSize + 1 + uiSizeBytes);
            char* pBuffer = subBuffer.Buffer.pBuffer;
            char* pData = pBuffer + 1;
            *pBuffer = ucHeader;
            SaveVariableSizedValueToBuffer(pData, uiDataSize);
            memcpy(pData + uiSizeBytes, apLoadFormBuffer->Buffer.pBuffer + apLoadFormBuffer->iBufferPosition, uiDataSize);
            apLoadFormBuffer->iBufferPosition += uiDataSize;
        }
    }
    if (uiDataSize)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(88), false, 0, 0);
        TESForm* pform = apParentForm ? apParentForm : apLoadFormBuffer->GetForm();
        QueuedSubBuffers[aeType].SetAt(pform, subBuffer);
    }
}
}   // namespace f4m_140d07b50
