// src/f4staging/f4blk_140ca0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140ca1170
namespace f4m_140ca1170 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140ca1170: notify the optional object, then report success.
int FUN_140ca1170(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ca1170

// @f4 0x140ca11a0
namespace f4m_140ca11a0 {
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
int FUN_140ca11a0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ca11a0

// @f4 0x140ca11e0
namespace f4m_140ca11e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca11e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca11e0

// @f4 0x140ca1260
namespace f4m_140ca1260 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140ca1260(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140ca1260

// @f4 0x140ca12f0
namespace f4m_140ca12f0 {
// The global registering table used by the update path.  src: modding community
extern "C" void* DAT_1438ccfd0;

// Registers an object with a table.  src: reasoned name
extern "C" void FUN_1400041b0(void* table, void* object);

struct FlagsObject {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;
};

struct ObjectHolder {
    FlagsObject* object;
};

// Registers the object with the global table when its category bits are one of
// the two handled values, then reports the shared flags word was consulted.
bool FUN_140ca12f0(void* arg1, ObjectHolder* holder)
{
    FlagsObject* object = holder->object;
    void* table = DAT_1438ccfd0;
    unsigned int flags = object->flags;
    unsigned int category = flags & 0x70000000u;
    if (category == 0x10000000u || category == 0x20000000u) {
        FUN_1400041b0((char*)table + 0x100, object);
        return object->flags || true;
    }
    return true;
}
}   // namespace f4m_140ca12f0

// @f4 0x140ca1340
namespace f4m_140ca1340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca1340(ManagedObject* const& object)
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
}   // namespace f4m_140ca1340

// @f4 0x140ca13c0
namespace f4m_140ca13c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ca13c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca13c0

// @f4 0x140ca13e0
namespace f4m_140ca13e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ca13e0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca13e0

// @f4 0x140ca1460
namespace f4m_140ca1460 {
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct QueuedEntry {
    void FUN_141b427e0();

    uint8_t unk00[0x18];
    BSFixedString name;
};

struct QueuedEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline QueuedEntry** begin() {
        return size == 0 ? 0 : static_cast<QueuedEntry**>(data);
    }
    __forceinline QueuedEntry** end() {
        return size == 0 ? 0 : static_cast<QueuedEntry**>(data) + size;
    }

    void FUN_140ca1460(bool freeMemory);
};

// Deletes every entry and empties the array.
void QueuedEntryArray::FUN_140ca1460(bool freeMemory) {
    QueuedEntry** it = begin();
    QueuedEntry** last = end();
    for (; it != last; ++it) {
        QueuedEntry* entry = *it;
        if (entry) {
            entry->name.~BSFixedString();
            entry->FUN_141b427e0();
            GetMemoryManager()->Deallocate(entry, false);
        }
    }
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ca1460

// @f4 0x140ca1530
namespace f4m_140ca1530 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ca1530(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ca1530

// @f4 0x140ca1580
namespace f4m_140ca1580 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ca1580(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ca1580

// @f4 0x140ca16a0
namespace f4m_140ca16a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ca16a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ca16a0

// @f4 0x140ca16e0
namespace f4m_140ca16e0 {
struct DialogueResponse;  // DialogueResponse
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<DialogueResponse*, BSTArrayHeapAllocator>
struct DialogueResponsePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ca16e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DialogueResponsePtrArray::FUN_140ca16e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ca16e0

// @f4 0x140ca1740
namespace f4m_140ca1740 {
extern "C" {
    void FUN_141b41e60(void* param);
    void FUN_141b427e0(void* param);
}

void FUN_140ca1740(void* param) {
    FUN_141b41e60((uint8_t*)param + 0x18);
    FUN_141b427e0(param);
}
}   // namespace f4m_140ca1740

// @f4 0x140ca17b0
namespace f4m_140ca17b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b41e60(char*);
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140ca17b0(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        FUN_141b41e60((arg1 + 0x18));
        FUN_141b427e0(arg1);
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg1, false);
    }
    return 1;
}
}   // namespace f4m_140ca17b0

// @f4 0x140ca1820
namespace f4m_140ca1820 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b427e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ca1820(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 24);
    FUN_141b427e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ca1820

// @f4 0x140ca1890
namespace f4m_140ca1890 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ca1890(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ca1890

// @f4 0x140ca18f0
namespace f4m_140ca18f0 {
struct DialogueResponse;  // DialogueResponse

// BSTArray<DialogueResponse*, BSTArrayHeapAllocator>
struct DialogueResponsePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DialogueResponsePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DialogueResponse*));
}
}   // namespace f4m_140ca18f0

// @f4 0x140ca1930
namespace f4m_140ca1930 {
struct DialogueResponse;  // DialogueResponse

// BSTArray<DialogueResponse*, BSTArrayHeapAllocator>
struct DialogueResponsePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DialogueResponsePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ca1930

// @f4 0x140ca1980
namespace f4m_140ca1980 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140ca1980 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140ca1980(PointerArray_140ca1980* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140ca1980

// @f4 0x140ca1b00
namespace f4m_140ca1b00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca1b00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca1b00

// @f4 0x140ca1b50
namespace f4m_140ca1b50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ca1b50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ca1b50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ca1b50* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140ca1b50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ca1b50(void* context, Entry140ca1b50** item)
{
    EntryManager140ca1b50* manager = DAT_1458cd0a0;
    Entry140ca1b50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ca1b50

// @f4 0x140ca1ba0
namespace f4m_140ca1ba0 {
extern "C" void FUN_141b426a0(void* self);
extern "C" void FUN_141b41ca0(void* self);

struct Cls_140ca1ba0 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    uint8_t unk39;
};

extern "C" Cls_140ca1ba0* FUN_140ca1ba0(Cls_140ca1ba0* self)
{
    FUN_141b426a0(self);
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b41ca0(&self->unk18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk39 = 0;
    return self;
}
}   // namespace f4m_140ca1ba0

// @f4 0x140ca1e80
namespace f4m_140ca1e80 {
// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSSoundDescriptorForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveString(const char* apString, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    void* pString;
};

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    const char* QString() const;

    void* pString;
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1e80
void DialogueResponse::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveString(cText.QString(), 0);
    apSaveGameBuffer->SaveString(strVoice.QString(), 0);
    apSaveGameBuffer->Write(bUseEmotion);
    apSaveGameBuffer->SaveFormID(pSpeakerIdle, 0);
    apSaveGameBuffer->SaveFormID(pListenIdle, 0);
    apSaveGameBuffer->SaveFormID(pVoiceSound, 0);
    apSaveGameBuffer->Write(bSoundLip);
    apSaveGameBuffer->Write(uiPercent);
    apSaveGameBuffer->SaveFormID(pAnimFaceArchType, 0);
    apSaveGameBuffer->Write(bEndonSceneEnd);
}
}   // namespace f4m_140ca1e80

// @f4 0x140ca1fc0
namespace f4m_140ca1fc0 {
// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSSoundDescriptorForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    char* LoadStringA(char* apString);
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: symbol map (AssignStringHandle)
void** AssignStringHandle(void** apHandle, const char* apString);

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pString;
};

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pString, apString);
        return *this;
    }

    void* pString;
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1fc0
void DialogueResponse::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    char pstring[1000];
    apLoadGameBuffer->LoadStringA(pstring);
    cText = pstring;
    apLoadGameBuffer->LoadStringA(pstring);
    strVoice = pstring;
    apLoadGameBuffer->LoadDataEndian(&bUseEmotion, sizeof(bool), sizeof(bool));
    uint32_t uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pSpeakerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pListenIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pVoiceSound = dynamic_cast<BGSSoundDescriptorForm*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bSoundLip, sizeof(bool), sizeof(bool));
    apLoadGameBuffer->LoadDataEndian(&uiPercent, sizeof(uint16_t), sizeof(uint16_t));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pAnimFaceArchType = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bEndonSceneEnd, sizeof(bool), sizeof(bool));
}
}   // namespace f4m_140ca1fc0
