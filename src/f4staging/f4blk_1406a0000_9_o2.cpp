// src/f4staging/f4blk_1406a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x1406a9030
namespace f4m_1406a9030 {
struct DispatchView1406a9030 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView1406a9030* view, uint32_t index, uint32_t width);

void FUN_1406a9030(void* self, uint32_t index)
{
    DispatchView1406a9030 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_1406a9030

// @f4 0x1406a9070
namespace f4m_1406a9070 {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSPackageDataNameMap_NameMapDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace f4m_1406a9070

// @f4 0x1406a90a0
namespace f4m_1406a90a0 {
// Does nothing (an empty override or callback).
void FUN_1406a90a0()
{
}
}   // namespace f4m_1406a90a0

// @f4 0x1406a90b0
namespace f4m_1406a90b0 {
// src: PC_PDB_2019 0x1406a90b0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IPackageData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IPackageData;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143734e18;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143734e18), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a01750;
extern uint32_t DAT_145a02f88;
extern FactoryInstance DAT_145a01760;
void FUN_142bb8420();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a01750;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a01750, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a01750;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a02f88 & 1))
    {
        DAT_145a02f88 |= 1;
        new (&DAT_145a01760) FactoryInstance;
        atexit(FUN_142bb8420);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a01750 = 2;
    }
    return DAT_145a01760;
}
}   // namespace f4m_1406a90b0

// @f4 0x1406a91e0
namespace f4m_1406a91e0 {
// FUN_1406a91e0: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
// otherwise the run's pairs are destroyed and the pairs after them move down. The array uses include/ BSTArray.h;
// BSFixedString's destructor is bound by name; the pair and the owning struct are private stand-ins in own words.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

struct StringPair
{
    BSFixedString key;
    void* value;
};

static inline void DestroyPairs(StringPair* first, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        first[i].~StringPair();
}

struct StringPairArray
{
    void FUN_1406a91e0(uint32_t index, uint32_t count);

    StringPair* data() { return static_cast<StringPair*>(allocator.data); }

    void clear()
    {
        if (allocator.data)
        {
            DestroyPairs(data(), base.size);
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void StringPairArray::FUN_1406a91e0(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + index;
        DestroyPairs(first, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(StringPair));
        base.size -= count;
    }
}
}   // namespace f4m_1406a91e0

// @f4 0x1406a92a0
namespace f4m_1406a92a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1406a92a0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1406a92a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1406a92a0

// @f4 0x1406a93d0
namespace f4m_1406a93d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a93d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a93d0

// @f4 0x1406a9420
namespace f4m_1406a9420 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406a9420(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a9420

// @f4 0x1406a9480
namespace f4m_1406a9480 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406a9480(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406a9480

// @f4 0x1406a94b0
namespace f4m_1406a94b0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406a94b0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406a94b0

// @f4 0x1406a94d0
namespace f4m_1406a94d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406a94d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406a94d0

// @f4 0x1406a94f0
namespace f4m_1406a94f0 {
// The string the caller hands in. This only passes it on; nothing here looks inside it.
struct StringBuffer;

// Writes text into target, replacing whatever it held. A length of 0 means the helper takes the
// length from the terminator itself.
extern bool FUN_140044040(StringBuffer* target, const char* text, unsigned __int64 length);

// A package data value holding a single boolean. The vpointer takes the first eight bytes, so the
// state byte below sits where this function reads it.
struct BGSPackageDataBool {
    virtual bool GetValueAsString(StringBuffer* target);

    unsigned char field_8;  // +0x08: bit 1 is the stored value
};

// Renders the stored value as the game's own "True" / "False" text.
// src: reasoned name
bool BGSPackageDataBool::GetValueAsString(StringBuffer* target)
{
    unsigned char value = field_8 >> 1;

    return FUN_140044040(target, (value & 1) ? "True" : "False", 0);
}
}   // namespace f4m_1406a94f0

// @f4 0x1406a9520
namespace f4m_1406a9520 {
// src: RTTI (BGSPackageDataBool : IPackageData). Virtual slot 3: copies the boolean (bit 1 of the data word at +8)
// from another package data object when it is also a BGSPackageDataBool.

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void CopyFrom(IPackageData* other);   // slot 3
};

// src: RTTI (BGSPackageDataBool)
class BGSPackageDataBool : public IPackageData
{
public:
    virtual void CopyFrom(IPackageData* other);

    bool GetValue() const { return value; }
    void SetValue(bool newValue) { raw = newValue ? (raw | 2) : (raw & ~(uint64_t)2); }

    union
    {
        uint64_t raw;   // 08
        struct
        {
            uint64_t unk08 : 1;
            uint64_t value : 1;
            uint64_t unk08High : 62;
        };
    };
};

void BGSPackageDataBool::CopyFrom(IPackageData* other)
{
    BGSPackageDataBool* source = dynamic_cast<BGSPackageDataBool*>(other);
    if (source)
        SetValue(source->GetValue());
}
}   // namespace f4m_1406a9520

// @f4 0x1406a9590
namespace f4m_1406a9590 {
class IPackageData {
public:
    virtual bool Compare(const IPackageData* apCompare) const = 0;
};

template <class T>
class BGSNamedPackageData : public T {
protected:
    uint64_t reserved : 1;
    uint64_t value : 1;
    uint64_t name : 62;

public:
    virtual bool Compare(const IPackageData* apCompare) const {
        const BGSNamedPackageData* other = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        // Q14: Keep the named-data result separate from the derived value comparison.
        bool different;
        if (other && other->name == name)
            different = false;
        else
            different = true;
        return different;
    }
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return value != 0; }
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 0x1406a9590
bool BGSPackageDataBool::Compare(const IPackageData* apCompare) const {
    bool different = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    if (!different) {
        const BGSPackageDataBool* other = dynamic_cast<const BGSPackageDataBool*>(apCompare);
        different = !other || other->GetValue() != GetValue();
    }
    return different;
}
}   // namespace f4m_1406a9590

// @f4 0x1406a9640
namespace f4m_1406a9640 {
enum CHUNK_ID { CHUNK_CNAM = 0x4d414e43 };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class IPackageData
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Load(TESFile* apFile);     // slot 2
    uint64_t flags;                         // 0x08
    void SetFlag(uint64_t mask, bool on) { uint64_t f = flags; if (on) f |= mask; else f &= ~mask; flags = f; }
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual void Load(TESFile* apFile);
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    // src: PC_PDB_2019 0x1406a9640
    virtual void Load(TESFile* apFile);
};

void BGSPackageDataBool::Load(TESFile* apFile)
{
    BGSNamedPackageData<IPackageData>::Load(apFile);
    if (apFile->GetTESChunk() == CHUNK_CNAM)
    {
        struct DataStruct { bool bValue; };
        DataStruct dataStruct = DataStruct();
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        SetFlag(2, dataStruct.bValue);
    }
}
}   // namespace f4m_1406a9640

// @f4 0x1406a96c0
namespace f4m_1406a96c0 {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool FUN_1406a96c0();  // vtable slot 5
    virtual void FUN_1406a97a0();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataBool::FUN_1406a96c0()
{
    return true;
}
}   // namespace f4m_1406a96c0

// @f4 0x1406a96d0
namespace f4m_1406a96d0 {
class BSFixedString;
extern BSFixedString DAT_145a02fb8;

class BGSPackageDataBool {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataBool::GetTypeName() const
{
    return DAT_145a02fb8;
}
}   // namespace f4m_1406a96d0

// @f4 0x1406a96e0
namespace f4m_1406a96e0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const unsigned char* source, unsigned int count, unsigned int elementCount = 1)
    {
        if (count != 1) {
            SaveDataEndian(source, count, 1, elementCount);
            return;
        }
        const unsigned char value = *source;
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadFormBuffer;
class TESFile;
class TESForm;
class BGSPackageDataValidationContext;

class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm* owner);
    virtual void Load(TESFile* file);
    virtual void CopyFrom(IPackageData* source);
    virtual bool Compare(const IPackageData* other) const;
    virtual bool Validate(BGSPackageDataValidationContext& context) const;
    virtual bool InitializeRuntimeData();
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

template <class Base>
class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

// src: PC_PDB_2019 0x1406a96e0
void BGSPackageDataBool::SaveGame(BGSSaveFormBuffer* buffer) const
{
    const bool value = GetValue();
    buffer->SaveData(reinterpret_cast<const unsigned char*>(&value), sizeof(value));
}
}   // namespace f4m_1406a96e0

// @f4 0x1406a9740
namespace f4m_1406a9740 {
extern "C" void FUN_140d06e20(void* self, void* out, uint32_t a, uint32_t b);

struct Obj_1406a9740 {
    uint64_t unk00;
    uint64_t flags;
};

extern "C" void FUN_1406a9740(Obj_1406a9740* self, void* arg)
{
    uint8_t v = static_cast<uint8_t>((self->flags >> 1) & 1);
    FUN_140d06e20(arg, &v, 1, 1);
    if (v != 0) {
        self->flags |= 2;
    } else {
        self->flags &= 0xFFFFFFFFFFFFFFFDULL;
    }
}
}   // namespace f4m_1406a9740

// @f4 0x1406a97a0
namespace f4m_1406a97a0 {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool FUN_1406a96c0();  // vtable slot 5
    virtual void FUN_1406a97a0();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataBool::FUN_1406a97a0()
{
}
}   // namespace f4m_1406a97a0

// @f4 0x1406a97b0
namespace f4m_1406a97b0 {
// name: vtable BGSPackageDataFloat slot 10, format "%f"

class BSString;

extern const char DAT_142c4c190[];

int FormatBSString(BSString* str, const char* format, ...);

// src: reasoned name (forwards a float field to the string formatter with a fixed format)
int BGSPackageDataFloat_GetDataAsString(void* obj, BSString* str)
{
    float value = *(float*)((char*)obj + 0x10);
    return FormatBSString(str, DAT_142c4c190, (double)value);
}
}   // namespace f4m_1406a97b0

// @f4 0x1406a97e0
namespace f4m_1406a97e0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Container_1406a97e0 {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1406a97e0(void* src, Container_1406a97e0* dst)
{
    uint32_t newSize = dst->size + 4;
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(src) + 0x10);
    if (newSize > dst->capacity) {
        FUN_140d0a110(dst, newSize);
    }
    uint32_t idx = dst->size;
    uint8_t* data = static_cast<uint8_t*>(dst->data);
    *reinterpret_cast<float*>(data + idx) = value;
    dst->size = newSize;
}
}   // namespace f4m_1406a97e0

// @f4 0x1406a9840
namespace f4m_1406a9840 {
extern "C" void FUN_140d06e20(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void FUN_1406a9840(void* rcx, void* rdx) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = rdx;

    FUN_140d06e20(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace f4m_1406a9840

// @f4 0x1406a9860
namespace f4m_1406a9860 {
// src: RTTI .?AVBGSPackageDataFloat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataFloat {
public:
    virtual void FUN_1406a9860();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataFloat::FUN_1406a9860()
{
}
}   // namespace f4m_1406a9860

// @f4 0x1406a9870
namespace f4m_1406a9870 {
class BSString;
int FormatBSString(BSString* out, const char* format, ...); // src: the import's mangled name

extern const char DAT_142c4c18c[]; // the format

// Reasoned: formats the value at 0x10 into a string.
struct FUN_1406a9870_Object
{
    int FUN_1406a9870(BSString* out) const;

    uint8_t  unk00[0x10];
    uint32_t value; // 0x10
};

int FUN_1406a9870_Object::FUN_1406a9870(BSString* out) const
{
    return FormatBSString(out, DAT_142c4c18c, value);
}
}   // namespace f4m_1406a9870

// @f4 0x1406a9890
namespace f4m_1406a9890 {
struct ByteBuffer_1406a9890 {
    void* vtable;        
    char* data;          
    uint32_t size;       
    uint32_t position;   
};

struct ValueSource_1406a9890 {
    uint8_t unk00[0x10];
    uint32_t value;      
};

void FUN_140d0a110(ByteBuffer_1406a9890* buffer, uint32_t newSize);

void FUN_1406a9890(ValueSource_1406a9890* source, ByteBuffer_1406a9890* buffer)
{
    uint32_t value = source->value;
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        FUN_140d0a110(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace f4m_1406a9890

// @f4 0x1406a98e0
namespace f4m_1406a98e0 {
extern "C" void FUN_140d06e20(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void FUN_1406a98e0(void* rcx, void* rdx) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = rdx;

    FUN_140d06e20(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace f4m_1406a98e0

// @f4 0x1406a9900
namespace f4m_1406a9900 {
// src: RTTI .?AVBGSPackageDataInt@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataInt {
public:
    virtual void FUN_1406a9900();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataInt::FUN_1406a9900()
{
}
}   // namespace f4m_1406a9900

// @f4 0x1406a9910
namespace f4m_1406a9910 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void FUN_14000a8a0(void* out, void* obj);
extern "C" uint32_t DAT_1438cce04;

struct Cls_1406a9910 {
    uint8_t unk00[0x10];
    uint32_t field10;
};

extern "C" void FUN_1406a9910(Cls_1406a9910* self)
{
    void* obj = FUN_140152c90(self->field10);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void* (__fastcall *Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtable[0x198 / 8])(obj);
        if (result != nullptr) {
            if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x28) & 0x3FF) != 0) {
                uint32_t out;
                FUN_14000a8a0(&out, result);
                self->field10 = out;
                return;
            }
        }
    }
    self->field10 = DAT_1438cce04;
}
}   // namespace f4m_1406a9910

// @f4 0x1406a9a30
namespace f4m_1406a9a30 {
// FUN_1406a9a30: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406a9a30 {
    Handle_1406a9a30(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406a9a30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406a9a30 FUN_1406a9a30();
};

Handle_1406a9a30 Object_1406a9a30::FUN_1406a9a30()
{
    return Handle_1406a9a30(handle);
}
}   // namespace f4m_1406a9a30

// @f4 0x1406a9a40
namespace f4m_1406a9a40 {
struct Tag {};
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xbf];
    void* me0; // +0xe0
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    int m8; // +0x8
};

void FUN_14000ac90(void*, void*);

void* FUN_1406a9a40(Object* apArg1, Tag)
{
    int handleIndex = (&apArg1->m18)[0];
    Object2* spRef;
    spRef = 0;
    FUN_14000ac90(&handleIndex, &spRef);
    void* object = 0;
    if (spRef != 0)
    {
        Object3* sub = (Object3*)&spRef->m20;
        void* value = (&spRef->me0)[0];
        long previous = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((previous - 1) & 0x3ff) == 0)
        {
            sub->vf0();
        }
        object = value;
    }
    return object;
}
}   // namespace f4m_1406a9a40

// @f4 0x1406a9ab0
namespace f4m_1406a9ab0 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool FUN_1406adbf0();  // vtable slot 3
    virtual uint32_t FUN_1406a9ab0();  // vtable slot 6
    virtual bool FUN_1406a9b30();  // vtable slot 8
    virtual void FUN_1406a9b40();  // vtable slot 9
    virtual uint32_t FUN_1406a9b50();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::FUN_1406a9ab0()
{
    return 1;
}
}   // namespace f4m_1406a9ab0

// @f4 0x1406a9b30
namespace f4m_1406a9b30 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool FUN_1406adbf0();  // vtable slot 3
    virtual uint32_t FUN_1406a9ab0();  // vtable slot 6
    virtual bool FUN_1406a9b30();  // vtable slot 8
    virtual void FUN_1406a9b40();  // vtable slot 9
    virtual uint32_t FUN_1406a9b50();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRefOLD::FUN_1406a9b30()
{
    return false;
}
}   // namespace f4m_1406a9b30

// @f4 0x1406a9b40
namespace f4m_1406a9b40 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool FUN_1406adbf0();  // vtable slot 3
    virtual uint32_t FUN_1406a9ab0();  // vtable slot 6
    virtual bool FUN_1406a9b30();  // vtable slot 8
    virtual void FUN_1406a9b40();  // vtable slot 9
    virtual uint32_t FUN_1406a9b50();  // vtable slot 10
};

// Does nothing in this class.
void BGSPackageDataRefOLD::FUN_1406a9b40()
{
}
}   // namespace f4m_1406a9b40

// @f4 0x1406a9b50
namespace f4m_1406a9b50 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool FUN_1406adbf0();  // vtable slot 3
    virtual uint32_t FUN_1406a9ab0();  // vtable slot 6
    virtual bool FUN_1406a9b30();  // vtable slot 8
    virtual void FUN_1406a9b40();  // vtable slot 9
    virtual uint32_t FUN_1406a9b50();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::FUN_1406a9b50()
{
    return 1;
}
}   // namespace f4m_1406a9b50

// @f4 0x1406a9b60
namespace f4m_1406a9b60 {
class BSString;
class HandleManager;
class TESObjectREFR;

template <class T, int N> class DynamicMemoryManagementPol {};

template <class T, int N, template <class, int> class P> class BSStringT {
public:
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
	bool Set(const char* src, unsigned long long len);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSStringDyn;

int FormatBSString(BSString* buf, const char* fmt, ...);

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
	unsigned int handle;
};

template <class T, class U> class BSPointerHandle : public U {};

template <class T> class NiPointer {
public:
	T* p;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();
	long refCount;
	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESForm {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual void Slot22();
	virtual void Slot23();
	virtual void Slot24();
	virtual void Slot25();
	virtual void Slot26();
	virtual void Slot27();
	virtual void Slot28();
	virtual void Slot29();
	virtual void Slot30();
	virtual void Slot31();
	virtual void Slot32();
	virtual void Slot33();
	virtual void Slot34();
	virtual void Slot35();
	virtual void Slot36();
	virtual void Slot37();
	virtual void Slot38();
	virtual void Slot39();
	virtual void Slot40();
	virtual void Slot41();
	virtual void Slot42();
	virtual void Slot43();
	virtual void Slot44();
	virtual void Slot45();
	virtual void Slot46();
	virtual void Slot47();
	virtual void Slot48();
	virtual void Slot49();
	virtual void Slot50();
	virtual void Slot51();
	virtual void Slot52();
	virtual void Slot53();
	virtual void Slot54();
	virtual void Slot55();
	virtual void Slot56();
	virtual void Slot57();
	virtual const char* GetName() const;
	unsigned long long reserved8;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned long long reserved18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
	char reserved30[0x88];
	TESForm* pExtra;
};

class BGSPackageDataRefOLD {
public:
	unsigned long long reserved8;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void GetDescription(BSStringDyn& arBuf, TESForm*) const;
};

// src: PC_PDB_2019 0x1406a9b60
void BGSPackageDataRefOLD::GetDescription(BSStringDyn& arBuf, TESForm*) const
{
	NiPointer<TESObjectREFR> spref;
	spref.p = 0;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href(handle);
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
	TESObjectREFR* ref = spref.p;
	if (ref) {
		TESForm* extra = ref->pExtra;
		if (extra) {
			unsigned int refID = ref->iFormID;
			unsigned int extraID = extra->iFormID;
			const char* extraName = extra->GetName();
			FormatBSString((BSString*)&arBuf, "%s (%08X) in %s (%08X)", ref->GetName(), refID, extraName, extraID);
		} else {
			unsigned int refID = ref->iFormID;
			FormatBSString((BSString*)&arBuf, "%s (%08X)", ref->GetName(), refID);
		}
		ref->DecRef();
	} else {
		arBuf.Set("(none)", 0);
	}
}
}   // namespace f4m_1406a9b60

// @f4 0x1406a9c70
namespace f4m_1406a9c70 {
enum CHUNK_ID { kCNAM = 'MANC' };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* data, unsigned int size);
    bool NextChunk();
};

class BGSPackageDataRefOLD
{
    virtual void InternalLoad(TESFile* file);

    char precedingFormID[0x18 - sizeof(void*)];
    uint32_t formID;
};

// src: PC_PDB_2019 0x1406a9c70
void BGSPackageDataRefOLD::InternalLoad(TESFile* file)
{
    if (file->GetTESChunk() == kCNAM) {
        uint32_t referenceID;
        memset(&referenceID, 0, sizeof(referenceID));
        file->GetChunkData(&referenceID, sizeof(referenceID));
        file->NextChunk();
        formID = referenceID;
    }
}
}   // namespace f4m_1406a9c70

// @f4 0x1406a9cd0
namespace f4m_1406a9cd0 {
struct Part;
void FUN_140727d70(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_1406a9cd0();
};

// Hands the part on when there is one.
void Owner::FUN_1406a9cd0()
{
    if (part)
        FUN_140727d70(part);
}
}   // namespace f4m_1406a9cd0

// @f4 0x1406a9cf0
namespace f4m_1406a9cf0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void* Get() = 0;  // vtable +0x8
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* FUN_1406a9cf0();
};

// The part's value, or null when there is no part.
void* Owner::FUN_1406a9cf0()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406a9cf0

// @f4 0x1406a9d10
namespace f4m_1406a9d10 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* FUN_1406a9d10();
};

// The part's value, or null when there is no part.
void* Owner::FUN_1406a9d10()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406a9d10

// @f4 0x1406a9d30
namespace f4m_1406a9d30 {
class Inner_1406a9d30
{
public:
    virtual bool Slot0(void* a, void* b);
    virtual bool Slot1(void* a, void* b);
    virtual bool Slot2(void* a, void* b);
    virtual bool Slot3(void* a, void* b);
};

class Provider_1406a9d30
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual Inner_1406a9d30* GetInner();
};

class Owner_1406a9d30
{
public:
    char pad[0x18];
    Provider_1406a9d30* provider; // 0x18
    bool FUN_1406a9d30(void* a, void* b);
};

bool Owner_1406a9d30::FUN_1406a9d30(void* a, void* b)
{
    bool result = false;
    if (provider)
    {
        Inner_1406a9d30* inner = provider->GetInner();
        if (inner)
            result = inner->Slot3(a, b);
    }
    return result;
}
}   // namespace f4m_1406a9d30

// @f4 0x1406a9e30
namespace f4m_1406a9e30 {
extern "C" {
    uint32_t FUN_140726610(void* param);
}

struct FUN_1406a9e30_Param {
    uint8_t unk00[0x10];
    void* target;
};

bool FUN_1406a9e30(FUN_1406a9e30_Param* self) {
    uint32_t result = FUN_140726610(self->target);
    return (result == 2);
}
}   // namespace f4m_1406a9e30

// @f4 0x1406a9e50
namespace f4m_1406a9e50 {
// FUN_1406a9e50: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406a9e50 {
    uint64_t unk00;  // 00

    void FUN_1407286c0();
};

struct Object_1406a9e50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406a9e50* inner;  // 10

    void FUN_1406a9e50();
};

void Object_1406a9e50::FUN_1406a9e50()
{
    inner->FUN_1407286c0();
}
}   // namespace f4m_1406a9e50

// @f4 0x1406a9e60
namespace f4m_1406a9e60 {
// FUN_1406a9e60: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406a9e60 {
    uint64_t unk00;  // 00

    void FUN_140728860();
};

struct Object_1406a9e60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406a9e60* inner;  // 10

    void FUN_1406a9e60();
};

void Object_1406a9e60::FUN_1406a9e60()
{
    inner->FUN_140728860();
}
}   // namespace f4m_1406a9e60

// @f4 0x1406a9e70
namespace f4m_1406a9e70 {
// src: RTTI .?AVBGSPackageDataLocation@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocation {
public:
    virtual void FUN_1406a9e70();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocation::FUN_1406a9e70()
{
}
}   // namespace f4m_1406a9e70

// @f4 0x1406a9e80
namespace f4m_1406a9e80 {
enum CHUNK_ID { CHUNK_PLDT = 0x54444c50 };
struct PACK_LOC_FILE { uint64_t a; uint64_t b; };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class PackageLocation
{
public:
    explicit PackageLocation(PACK_LOC_FILE* apData);
    virtual ~PackageLocation();

    PackageLocation& operator=(const PackageLocation& o)
    {
        type = o.type;
        radius = o.radius;
        unk10 = o.unk10;
        u.pData = o.u.pData;
        u.handle = o.u.handle;
        u.value = o.u.value;
        u.pData2 = o.u.pData2;
        u.pData3 = o.u.pData3;
        u.handle2 = o.u.handle2;
        u.value2 = o.u.value2;
        u.index = o.u.index;
        return *this;
    }

    uint8_t type;     // 08
    uint32_t radius;  // 0C
    uint32_t unk10;   // 10
    union {
        void* pData;
        uint32_t handle;
        uint32_t value;
        void* pData2;
        void* pData3;
        uint32_t handle2;
        uint32_t value2;
        uint8_t index;
    } u;              // 18
};

class IPackageDataAIWorldLocationHandle { };

class BGSPackageDataLocation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void InternalLoad(TESFile* apFile);
    uint8_t pad[0x10];
    PackageLocation* pData;  // 0x18
};

// src: PC_PDB_2019 0x1406a9e80
void BGSPackageDataLocation::InternalLoad(TESFile* apFile)
{
    if (apFile->GetTESChunk() == CHUNK_PLDT) {
        PACK_LOC_FILE PLData = { 0, 0 };
        apFile->GetChunkData(&PLData, 16);
        apFile->NextChunk();
        *pData = PackageLocation(&PLData);
    }
}
}   // namespace f4m_1406a9e80

// @f4 0x1406a9f80
namespace f4m_1406a9f80 {
struct Object;

struct Object
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
};

extern void* DAT_142ceeab8[];
extern void* DAT_142ceeae8[];

Object* FUN_1406a9f80(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142ceeab8;
	apThis->pVtable8 = DAT_142ceeae8;
	return apThis;
}
}   // namespace f4m_1406a9f80

// @f4 0x1406a9fb0
namespace f4m_1406a9fb0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t DAT_142cee048[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142ceeab8[];
extern uint8_t DAT_142ceeae8[];
uint64_t FUN_140005480();
uint64_t FUN_140004370(uint64_t, uint64_t);

void FUN_1406a9fb0(uint64_t *argument1)

{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  value1 = (int64_t *)argument1[2];
  *argument1 = (uint64_t)DAT_142ceeab8;
  argument1[1] = (uint64_t)DAT_142ceeae8;
  if (value1 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));
    value3 = FUN_140005480();
    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));
    if (value4 != (int64_t *)0x0) {
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));
    }
  }
  argument1[1] = (uint64_t)DAT_142cee048;
  *argument1 = (uint64_t)DAT_142cee0b8;
  return;
}
}   // namespace f4m_1406a9fb0
