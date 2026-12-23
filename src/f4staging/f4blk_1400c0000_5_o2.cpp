// src/f4staging/f4blk_1400c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1400c5120
namespace f4m_1400c5120 {
// src: PC_PDB_2019 0x1400c5120

class BGSKeyword;

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

struct LockRef {
    BSReadWriteLock* p;
};

extern "C" {
    int FUN_1400c99c0(BGSKeyword const*, void const*);
}

struct KeywordOverride {
    BGSKeyword const* keyword;
    bool enabled;
};

struct KeywordOverrides {
    void* data;
    unsigned int capacity;
    unsigned int reserved;
    unsigned int size;
};

class ExtraKeywords {
    char base[24];
    KeywordOverrides Overrides;
    BSReadWriteLock KeywordLock;
public:
    void RemoveOverride(BGSKeyword const& arKeyword);
};

void ExtraKeywords::RemoveOverride(BGSKeyword const& arKeyword)
{
    LockRef lock = { &KeywordLock };
    lock.p->LockForWrite();
    unsigned int size = Overrides.size;
    int result = -1;
    bool found = false;
    if (size == 0) {
        result = 0;
    } else {
        int lower = 0;
        int upper = (int)size - 1;
        while (lower <= upper && result == -1) {
            unsigned int middle = ((upper - lower) >> 1) + lower;
            KeywordOverride const* item = (KeywordOverride const*)Overrides.data + middle;
            int comparison = FUN_1400c99c0(&arKeyword, item);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                result = middle;
                found = true;
            }
        }
        if (result == -1)
            result = lower;
    }
    unsigned int index = found ? (unsigned int)result : (unsigned int)-1;
    if (index != (unsigned int)-1) {
        if (Overrides.size == 1) {
            if (Overrides.data)
                Overrides.size = 0;
        } else {
            unsigned int count = Overrides.size - index - 1;
            BSTArrayBase* array = (BSTArrayBase*)&Overrides.size;
            array->MoveItems(Overrides.data, index, index + 1, count, 0x10);
            --Overrides.size;
        }
    }
    if (lock.p)
        lock.p->UnlockWrite();
}
}   // namespace f4m_1400c5120

// @f4 0x1400c5500
namespace f4m_1400c5500 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1400c5500
{
    explicit BSAutoWriteLock_1400c5500(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_1400c5500() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Data_1400c5500
{
    char data[8];
};

void FUN_1400cd2e0(Data_1400c5500* dest, Data_1400c5500* source) throw();

struct Owner_1400c5500
{
    char pad00[0x18];
    Data_1400c5500 data;            // 0x18
    char pad20[0x30 - 0x20];
    BSReadWriteLock lock;           // 0x30

    void FUN_1400c5500(Owner_1400c5500* other);
};

void Owner_1400c5500::FUN_1400c5500(Owner_1400c5500* other)
{
    BSAutoWriteLock_1400c5500 guard(&lock);
    FUN_1400cd2e0(&other->data, &data);
}
}   // namespace f4m_1400c5500

// @f4 0x1400c5b50
namespace f4m_1400c5b50 {
struct DataLock;
void FUN_141b10930(DataLock* lock) throw();
void FUN_141b10bf0(DataLock* lock) throw();

// The lock that guards the extra data's contents.
struct DataLock {
    uint64_t state;
};

// Holds a lock for as long as it lives.
struct LockGuard {
    LockGuard(DataLock* lock) throw() : lock(lock) { FUN_141b10930(lock); }
    ~LockGuard() throw()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    DataLock* lock;
};

// One keyword with a flag.
struct KeywordEntry {
    bool operator==(const KeywordEntry& other) const throw() { return keyword == other.keyword && flag == other.flag; }

    void* keyword;
    uint8_t flag;
};

struct KeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    const KeywordEntry& operator[](uint32_t index) const throw() { return static_cast<KeywordEntry*>(data)[index]; }

    bool operator==(const KeywordArray& other) const throw()
    {
        bool equal = false;
        if (other.size == size) {
            equal = true;
            for (uint32_t i = 0; i < size && equal; ++i) {
                equal = (*this)[i] == other[i];
            }
        }
        return equal;
    }
};

// src: RTTI
class ExtraKeywords {
public:
    bool FUN_1400c5b50(const ExtraKeywords* other) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    KeywordArray keywords;
    DataLock lock;
};

// Whether the two sets of keywords differ.
bool ExtraKeywords::FUN_1400c5b50(const ExtraKeywords* other) throw()
{
    LockGuard guard(&lock);
    return !(keywords == other->keywords);
}
}   // namespace f4m_1400c5b50

// @f4 0x1400c5bf0
namespace f4m_1400c5bf0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraInstanceData : BSExtraData { void* m18; W<void*> m20; ExtraInstanceData(); virtual ~ExtraInstanceData(); };
ExtraInstanceData::ExtraInstanceData() : BSExtraData(0xba), m18(0), m20(0) {}
}   // namespace f4m_1400c5bf0

// @f4 0x1400c5c20
namespace f4m_1400c5c20 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c53c10[];

uint64_t FUN_1400c5c20(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0xba;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53c10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg3;
    if (arg3 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
    return arg1;
}
}   // namespace f4m_1400c5c20

// @f4 0x1400c5c60
namespace f4m_1400c5c60 {
// src: reasoned name
void AssignReferenceCountedMember(void* destination, const void* source)
{
    uint64_t* dest = static_cast<uint64_t*>(destination);
    const uint64_t* src = static_cast<const uint64_t*>(source);

    dest[3] = src[3];
    uint64_t incoming = src[4];
    uint64_t outgoing = dest[4];

    if (incoming != outgoing) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(incoming + 8));

        dest[4] = incoming;

        if (outgoing && _InterlockedDecrement(reinterpret_cast<long*>(outgoing + 8)) == 0) {
            typedef void (*DeletingDestructor)(void*, unsigned int);
            void* object = reinterpret_cast<void*>(outgoing);
            DeletingDestructor* vtable = *static_cast<DeletingDestructor**>(object);
            vtable[0](object, 1);
        }
    }
}
}   // namespace f4m_1400c5c60

// @f4 0x1400c5cb0
namespace f4m_1400c5cb0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400c5cb0(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400c5cb0(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400c5cb0

// @f4 0x1400c5cd0
namespace f4m_1400c5cd0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t DAT_1438cce04;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(DAT_1438cce04) {}

    uint32_t handle;
};

// The power armor frame a reference belongs to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraPowerArmor : public BSExtraData {
public:
    ExtraPowerArmor();
    ~ExtraPowerArmor();

    ObjectRefHandle frame;
    int32_t index;
    void* data;
    bool loaded;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
ExtraPowerArmor::ExtraPowerArmor() : BSExtraData(0xbb), index(-1), data(0), loaded(false), enabled(true)
{
}
}   // namespace f4m_1400c5cd0

// @f4 0x1400c5dc0
namespace f4m_1400c5dc0 {
struct Actor;
struct SavedFormState
{
    uint32_t formId;
};

struct SaveReader
{
    virtual void Close();
    virtual uint8_t GetVersion();

    const void* data;
    uint64_t unknown10;
    uint64_t unknown18;
    uint32_t formatFlags;
    uint32_t position;
    SavedFormState formState;
};

struct ReferenceState
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t referenceHandle;
    uint64_t unknown20;
    uint8_t mode;
    bool loaded;
};

Actor* FUN_140d064c0(SavedFormState* state);
bool FUN_140009f10(SaveReader* reader, uint32_t* handle);
void FUN_140d06e20(SaveReader* reader, void* destination, uint32_t length, uint32_t count);
void FUN_1409cfe60(Actor* actor);

void FUN_1400c5dc0(ReferenceState* state, SaveReader* reader)
{
    Actor* actor = FUN_140d064c0(&reader->formState);
    FUN_140009f10(reader, &state->referenceHandle);
    FUN_140d06e20(reader, &state->mode, 1, 1);
    if (reader->GetVersion() >= 0x10 && reader->GetVersion() < 0x3d)
    {
        uint8_t legacyMode;
        FUN_140d06e20(reader, &legacyMode, 1, 1);
    }
    state->loaded = true;
    if (actor && state->mode == 2)
    {
        FUN_1409cfe60(actor);
    }
}
}   // namespace f4m_1400c5dc0

// @f4 0x1400c5e70
namespace f4m_1400c5e70 {
// Does nothing (an empty override or callback).
void FUN_1400c5e70()
{
}
}   // namespace f4m_1400c5e70

// @f4 0x1400c5e80
namespace f4m_1400c5e80 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPowerArmorPreload : BSExtraData { void* m18; W<unsigned char> m20; ExtraPowerArmorPreload(); virtual ~ExtraPowerArmorPreload(); };
ExtraPowerArmorPreload::ExtraPowerArmorPreload() : BSExtraData(0xcd), m18(0), m20(0) {}
}   // namespace f4m_1400c5e80

// @f4 0x1400c5eb0
namespace f4m_1400c5eb0 {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface1400c5eb0_4f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1400c5eb0_36 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c53c50[];
extern unsigned char DAT_142c4bdf0[];

void FUN_1400c5eb0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53c50);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface1400c5eb0_36*>(value231)->Invoke(1);
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value561 == 0)) {
        const uint32_t atomicValue651 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value561)->value));
        if (!(atomicValue651 != 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value561);
            reinterpret_cast<DispatchInterface1400c5eb0_4f*>(value561)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
}
}   // namespace f4m_1400c5eb0

// @f4 0x1400c5f20
namespace f4m_1400c5f20 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraInputEnableLayer : BSExtraData { W<void*> m18; ExtraInputEnableLayer(); virtual ~ExtraInputEnableLayer(); };
ExtraInputEnableLayer::ExtraInputEnableLayer() : BSExtraData(0xbd), m18(0) {}
}   // namespace f4m_1400c5f20

// @f4 0x1400c5f50
namespace f4m_1400c5f50 {
// src: PC_PDB_2019 0x1400c5f50 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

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

// src: PDB 1.10.155 (members, QLayerID, the static uiInvalidLayerIDC; its value from the game's code)
class BSInputEnableLayer
{
public:
    static const unsigned int uiInvalidLayerIDC = 0xFFFFFFFF;

    unsigned int QLayerID() const { return uiLayerID; }

private:
    unsigned int uiLayerID;
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (member, operator!, operator->)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    bool operator!() const { return pPtr == 0; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base, member, SaveGame; the size, 0x20)
class ExtraInputEnableLayer : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pLayer;
};

// Saves the invalid id when the extra data holds no layer, else the layer's id (the game lays the empty case out
// first). The metadata argument is unused by this write and the game's code shows no value for it: written 0.
void ExtraInputEnableLayer::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int uilayerID = !pLayer ? BSInputEnableLayer::uiInvalidLayerIDC : pLayer->QLayerID();
    apSaveGameBuffer->SaveData(&uilayerID, sizeof(uilayerID), 0);
}
}   // namespace f4m_1400c5f50

// @f4 0x1400c5fb0
namespace f4m_1400c5fb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1458d0780;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_140d06e20(void* source, int* out, int unused, int size);
void FUN_141b20c40(void* manager, int id, void** slot);
int FUN_141b22460(void* block);

struct Holder_1400c5fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1400c5fb0(Holder_1400c5fb0* holder, void* source)
{
    int id = -1;
    FUN_140d06e20(source, &id, 4, 4);

    if (id != -1) {
        FUN_141b20c40(DAT_1458d0780, id, &holder->unk18);
        return;
    }

    void* block = holder->unk18;
    if (block) {
        holder->unk18 = 0;
        if (!FUN_141b22460(block)) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
        }
    }
}
}   // namespace f4m_1400c5fb0
