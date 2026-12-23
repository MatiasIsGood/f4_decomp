// src/f4staging/f4blk_1412f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1412fb240
namespace f4m_1412fb240 {
struct ScriptErrorLog;
struct ScriptErrorContext;
struct ErrorText
{
    void* buffer;
};

extern const void* DAT_142d8eb78;
struct CachedErrorMessage;
void FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b41ca0(ErrorText* text);
void FUN_141b41e60(ErrorText* text);
void FUN_14270a8f0(ScriptErrorLog* log, CachedErrorMessage* message, uint32_t severity);

struct CachedErrorMessage
{
    const void* vtable;
    const ScriptErrorContext* context;
    ErrorText text;

    __forceinline CachedErrorMessage(const ScriptErrorContext* source)
    {
        FUN_14270a120(this);
        context = source;
        vtable = &DAT_142d8eb78;
        FUN_141b41ca0(&text);
    }

    void Release()
    {
        FUN_141b41e60(&text);
        FUN_14270a140(this);
    }
};

void FUN_1412fb240(ScriptErrorLog* log, const ScriptErrorContext* context, uint32_t severity)
{
    CachedErrorMessage message(context);
    FUN_14270a8f0(log, &message, severity);
    message.Release();
}
}   // namespace f4m_1412fb240

// @f4 0x1412fb2c0
namespace f4m_1412fb2c0 {
extern char DAT_142d8ebd8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1412fb2c0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8ebd8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412fb2c0

// @f4 0x1412fb340
namespace f4m_1412fb340 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8eba8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1412fb340(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8eba8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412fb340

// @f4 0x1412fb3c0
namespace f4m_1412fb3c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8eb90;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1412fb3c0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8eb90;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412fb3c0

// @f4 0x1412fb440
namespace f4m_1412fb440 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8ebc0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1412fb440(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8ebc0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412fb440

// @f4 0x1412fb4c0
namespace f4m_1412fb4c0 {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError FUN_140466520(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs;
  unsigned char alignment[4];
  StreamBuffer *buffer;
  bool buffered;
  template <class T> __forceinline StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = FUN_140466520(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}

namespace BSScript
{
class Object;
struct IHandleReaderWriter;

// src: reasoned (only the slot SaveMap's key lambda calls: +0x40 gives an object's save ID)
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual unsigned __int64 GetSaveID(const Object* apObject) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
// Writes an empty set's size (0).  src: PC_PDB_2019 0x14135bfb0 (GameScript::SaveEmptySet)
__forceinline bool SaveEmptySet(BSStorage& arStorage)
{
    unsigned int uiSize = 0;
    return arStorage.put(uiSize) == Written;
}

namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HitFilterSet)
class HitFilterSet
{
public:
    // HitFilterSet::Save (0x1412ed110); the class sits in another unit's anonymous namespace, so the member is bound by address.
    bool FUN_1412ed110(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       BSStorage& arStorage) const;
};
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

// src: PC_PDB_2019 (GameScript::SortBySaveIDFunctor; SaveMap does not use it)
struct SortBySaveIDFunctor
{
    const BSScript::IVMSaveLoadInterface* saveLoad;
};

// The key-save lambda: writes the key object's save ID.  src: PC_PDB_2019 (<lambda_d3ac920323600563096ad98bae52a445>)
struct lambda_d3ac920323600563096ad98bae52a445
{
    BSStorage* parStorage;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;

    __forceinline bool operator()(const ObjectPtr& aspObject) const
    {
        unsigned __int64 uiSaveID = paSaveLoadInterface->GetSaveID(aspObject.pPtr);
        BSStorage* output = parStorage;
        auto reserve = [output](StorageSize count) -> StorageError {
            StorageError error = Written;
            if (output->buffer->remaining() < count) {
                error = flush(output);
                if (error == Written && output->buffer->remaining() < count)
                    error = NoSpace;
            }
            return error;
        };

        StorageError error = Written;
        if (output->buffered && output->buffer) {
            error = reserve(sizeof(uiSaveID));
            if (error == Written) {
                StreamBuffer* active = output->buffer;
                *reinterpret_cast<uint64_t*>(active->cursor) = uiSaveID;
                active->cursor += sizeof(uiSaveID);
            }
        } else {
            error = output->write(sizeof(uiSaveID), &uiSaveID);
        }
        return error == Written;
    }
};

// The closure of SaveMap's per-entry save lambda (captures by reference; inlined here).  src: reasoned
struct HitFilterSetSaveEntryFunctor
{
    bool* pbretVal;
    const lambda_d3ac920323600563096ad98bae52a445* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    __forceinline BSContainer::ForEachResult operator()(const ObjectPtr& akKey, const HitFilterSetPtr& aspValue) const
    {
        *pbretVal = *pbretVal && (*paSaveKeyFunctor)(akKey);
        bool bKeySaved = *pbretVal;
        if (aspValue.pPtr)
            *pbretVal = bKeySaved && aspValue.pPtr->FUN_1412ed110(*paSaveLoadInterface, *paHandleReaderWriter, *parStorage);
        else
            *pbretVal = bKeySaved && SaveEmptySet(*parStorage);
        return *pbretVal ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// SaveMap<BSTSmartPointer<BSScript::Object>, HitFilterSet, SortBySaveIDFunctor, <lambda_d3ac920323600563096ad98bae52a445>>:
// saves the map's size, then each key and its set (an empty set for a null value). The game's name carries the other
// unit's anonymous-namespace tag, so the instantiation is defined by its address.
// src: PC_PDB_2019 0x1412fb4c0
bool FUN_1412fb4c0(const BSTHashMap<ObjectPtr, HitFilterSetPtr, BSTDefaultScatterTable>& aMapToSave, const SortBySaveIDFunctor& aCompareFunctor,
                   const lambda_d3ac920323600563096ad98bae52a445& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.put(uiSize) == Written;
    if (bretVal) {
        typedef BSTHashMap<ObjectPtr, HitFilterSetPtr, BSTDefaultScatterTable> MapType;
        MapType::const_iterator it = aMapToSave.begin();
        MapType::Entry* pEnd = aMapToSave.end();
        HitFilterSetSaveEntryFunctor saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface, &aHandleReaderWriter, &arStorage };
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}
}
}   // namespace f4m_1412fb4c0

// @f4 0x1412fb770
namespace f4m_1412fb770 {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError FUN_140466520(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs;
  unsigned char alignment[4];
  StreamBuffer *buffer;
  bool buffered;
  template <class T> __forceinline StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = FUN_140466520(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}

namespace BSScript
{
class Object;
struct IHandleReaderWriter;

// src: reasoned (only the slot SaveMap's key lambda calls: +0x40 gives an object's save ID)
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual unsigned __int64 GetSaveID(const Object* apObject) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
// Writes an empty set's size (0).  src: PC_PDB_2019 0x14135bfb0 (GameScript::SaveEmptySet)
__forceinline bool SaveEmptySet(BSStorage& arStorage)
{
    unsigned int uiSize = 0;
    return arStorage.put(uiSize) == Written;
}

namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::MagicEffectApplyFilterSet)
class MagicEffectApplyFilterSet
{
public:
    // MagicEffectApplyFilterSet::Save (0x1412eddb0); the class sits in another unit's anonymous namespace, so the member is bound by address.
    bool FUN_1412eddb0(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       BSStorage& arStorage) const;
};
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyFilterSetPtr;

// src: PC_PDB_2019 (GameScript::SortBySaveIDFunctor; SaveMap does not use it)
struct SortBySaveIDFunctor
{
    const BSScript::IVMSaveLoadInterface* saveLoad;
};

// The key-save lambda: writes the key object's save ID.  src: PC_PDB_2019 (<lambda_a93e9d24ccf3292806f50092f1fb0717>)
struct lambda_a93e9d24ccf3292806f50092f1fb0717
{
    BSStorage* parStorage;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;

    __forceinline bool operator()(const ObjectPtr& aspObject) const
    {
        unsigned __int64 uiSaveID = paSaveLoadInterface->GetSaveID(aspObject.pPtr);
        BSStorage* output = parStorage;
        auto reserve = [output](StorageSize count) -> StorageError {
            StorageError error = Written;
            if (output->buffer->remaining() < count) {
                error = flush(output);
                if (error == Written && output->buffer->remaining() < count)
                    error = NoSpace;
            }
            return error;
        };

        StorageError error = Written;
        if (output->buffered && output->buffer) {
            error = reserve(sizeof(uiSaveID));
            if (error == Written) {
                StreamBuffer* active = output->buffer;
                *reinterpret_cast<uint64_t*>(active->cursor) = uiSaveID;
                active->cursor += sizeof(uiSaveID);
            }
        } else {
            error = output->write(sizeof(uiSaveID), &uiSaveID);
        }
        return error == Written;
    }
};

// The closure of SaveMap's per-entry save lambda (captures by reference; inlined here).  src: reasoned
struct MagicEffectApplyFilterSetSaveEntryFunctor
{
    bool* pbretVal;
    const lambda_a93e9d24ccf3292806f50092f1fb0717* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    __forceinline BSContainer::ForEachResult operator()(const ObjectPtr& akKey, const MagicEffectApplyFilterSetPtr& aspValue) const
    {
        *pbretVal = *pbretVal && (*paSaveKeyFunctor)(akKey);
        bool bKeySaved = *pbretVal;
        if (aspValue.pPtr)
            *pbretVal = bKeySaved && aspValue.pPtr->FUN_1412eddb0(*paSaveLoadInterface, *paHandleReaderWriter, *parStorage);
        else
            *pbretVal = bKeySaved && SaveEmptySet(*parStorage);
        return *pbretVal ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// SaveMap<BSTSmartPointer<BSScript::Object>, MagicEffectApplyFilterSet, SortBySaveIDFunctor, <lambda_a93e9d24ccf3292806f50092f1fb0717>>:
// saves the map's size, then each key and its set (an empty set for a null value). The game's name carries the other
// unit's anonymous-namespace tag, so the instantiation is defined by its address.
// src: PC_PDB_2019 0x1412fb770
bool FUN_1412fb770(const BSTHashMap<ObjectPtr, MagicEffectApplyFilterSetPtr, BSTDefaultScatterTable>& aMapToSave, const SortBySaveIDFunctor& aCompareFunctor,
                   const lambda_a93e9d24ccf3292806f50092f1fb0717& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.put(uiSize) == Written;
    if (bretVal) {
        typedef BSTHashMap<ObjectPtr, MagicEffectApplyFilterSetPtr, BSTDefaultScatterTable> MapType;
        MapType::const_iterator it = aMapToSave.begin();
        MapType::Entry* pEnd = aMapToSave.end();
        MagicEffectApplyFilterSetSaveEntryFunctor saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface, &aHandleReaderWriter, &arStorage };
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}
}
}   // namespace f4m_1412fb770

// @f4 0x1412fba20
namespace f4m_1412fba20 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one.
    template <class T>
    BSStorageDefs::ErrorCode Write(const T& aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

namespace BSScript
{
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
namespace Internal
{
class HitRegistrationList;
}

typedef BSTSmartPointer<Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> HitRegistrationListPtr;

// The two functors SaveMap is given (their bodies are not used here).  src: PC_PDB_2019 (<lambda_a09b...>, <lambda_dbb4...>)
struct lambda_a09b02c15e432f0d980b54733843f1ef
{
};
struct lambda_dbb40a797b8255cfdb5a0ed475f612be
{
};

// The closure of SaveMap's per-entry save lambda (captures by reference).  src: PC_PDB_2019 (<lambda_afa2e97053b4a3b8869ee8086519c9d1>)
struct lambda_afa2e97053b4a3b8869ee8086519c9d1
{
    bool* pbretVal;
    const lambda_dbb40a797b8255cfdb5a0ed475f612be* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    BSContainer::ForEachResult operator()(const unsigned __int64& akKey, const HitRegistrationListPtr& aspValue) const
    {
        return FUN_1412f1f40(akKey, aspValue);
    }
    // The lambda's operator() (0x1412f1f40); the shared map has no name for it.
    BSContainer::ForEachResult FUN_1412f1f40(const unsigned __int64& akKey, const HitRegistrationListPtr& aspValue) const;
};

// Saves the map's size, then every entry through the save lambda.
template <class Key, class Value, class CompareFunctor, class SaveKeyFunctor>
bool SaveMap(const BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& aMapToSave,
             const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor,
             const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
             BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.Write(uiSize) == BSStorageDefs::kSuccess;
    if (bretVal) {
        lambda_afa2e97053b4a3b8869ee8086519c9d1 saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface,
                                                                &aHandleReaderWriter, &arStorage };
        typedef BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MapType;
        typename MapType::const_iterator it = aMapToSave.begin();
        typename MapType::Entry* pEnd = aMapToSave.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}

// src: PC_PDB_2019 0x1412fba20
template bool SaveMap<unsigned __int64, Internal::HitRegistrationList, lambda_a09b02c15e432f0d980b54733843f1ef,
                      lambda_dbb40a797b8255cfdb5a0ed475f612be>(
    const BSTHashMap<unsigned __int64, HitRegistrationListPtr, BSTDefaultScatterTable>& aMapToSave,
    const lambda_a09b02c15e432f0d980b54733843f1ef& aCompareFunctor, const lambda_dbb40a797b8255cfdb5a0ed475f612be& aSaveKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    BSStorage& arStorage);
}
}   // namespace f4m_1412fba20

// @f4 0x1412fbb70
namespace f4m_1412fbb70 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one.
    template <class T>
    BSStorageDefs::ErrorCode Write(const T& aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

namespace BSScript
{
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
namespace Internal
{
class MagicEffectApplyRegistrationList;
}

typedef BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyRegistrationListPtr;

// The two functors SaveMap is given (their bodies are not used here).  src: PC_PDB_2019 (<lambda_a09b...>, <lambda_dbb4...>)
struct lambda_a09b02c15e432f0d980b54733843f1ef
{
};
struct lambda_dbb40a797b8255cfdb5a0ed475f612be
{
};

// The closure of SaveMap's per-entry save lambda (captures by reference).  src: PDB 1.10.155 (<lambda_8f48773a360e6f58f280288c18a1620c>)
struct lambda_8f48773a360e6f58f280288c18a1620c
{
    bool* pbretVal;
    const lambda_dbb40a797b8255cfdb5a0ed475f612be* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    BSContainer::ForEachResult operator()(const unsigned __int64& akKey, const MagicEffectApplyRegistrationListPtr& aspValue) const
    {
        return FUN_1412f2050(akKey, aspValue);
    }
    // The lambda's operator() (0x1412f2050); the shared map has no name for it.
    BSContainer::ForEachResult FUN_1412f2050(const unsigned __int64& akKey, const MagicEffectApplyRegistrationListPtr& aspValue) const;
};

// Saves the map's size, then every entry through the save lambda.
template <class Key, class Value, class CompareFunctor, class SaveKeyFunctor>
bool SaveMap(const BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& aMapToSave,
             const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor,
             const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
             BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.Write(uiSize) == BSStorageDefs::kSuccess;
    if (bretVal) {
        lambda_8f48773a360e6f58f280288c18a1620c saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface,
                                                                &aHandleReaderWriter, &arStorage };
        typedef BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MapType;
        typename MapType::const_iterator it = aMapToSave.begin();
        typename MapType::Entry* pEnd = aMapToSave.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}

// src: PC_PDB_2019 0x1412fbb70
template bool SaveMap<unsigned __int64, Internal::MagicEffectApplyRegistrationList, lambda_a09b02c15e432f0d980b54733843f1ef,
                      lambda_dbb40a797b8255cfdb5a0ed475f612be>(
    const BSTHashMap<unsigned __int64, MagicEffectApplyRegistrationListPtr, BSTDefaultScatterTable>& aMapToSave,
    const lambda_a09b02c15e432f0d980b54733843f1ef& aCompareFunctor, const lambda_dbb40a797b8255cfdb5a0ed475f612be& aSaveKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    BSStorage& arStorage);
}
}   // namespace f4m_1412fbb70

// @f4 0x1412fbcc0
namespace f4m_1412fbcc0 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNoError = 0
    };
}

struct BSStorageStreamBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    char* m_pCur;

    void WriteUInt32(uint32_t aValue)
    {
        *reinterpret_cast<uint32_t*>(m_pCur) = aValue;
        m_pCur += sizeof(uint32_t);
    }
};

class BSStorage
{
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aSize);

public:
    virtual ~BSStorage();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode Write(size_t aSize, const void* apData);

    BSStorageDefs::ErrorCode WriteUInt32(uint32_t aValue)
    {
        BSStorageDefs::ErrorCode err;
        if (m_bBuffered && m_pBuffer)
        {
            err = PrepareStreamBuffer(sizeof(uint32_t));
            if (err == BSStorageDefs::kNoError)
            {
                m_pBuffer->WriteUInt32(aValue);
            }
        }
        else
        {
            err = Write(sizeof(uint32_t), &aValue);
        }
        return err;
    }

    uint64_t unk08;
    BSStorageStreamBuffer* m_pBuffer;
    bool m_bBuffered;
};

namespace BSScript
{
    class IVMSaveLoadInterface;

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual void VFunc1();
        virtual bool SaveHandle(BSStorage& arStorage, unsigned __int64 aHandle) const;
    };
}

namespace GameScript
{
    bool SaveEmptySet(BSStorage& arStorage);

    namespace Internal
    {
        class RadiationDamageRegistrationList
        {
        public:
            bool Save(
                const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                BSStorage& arStorage) const;
        };
    }

    struct RadiationDamageEntry
    {
        unsigned __int64 key;
        Internal::RadiationDamageRegistrationList* value;
        RadiationDamageEntry* pNext;
    };

    struct RadiationDamageIterator
    {
        RadiationDamageEntry* pEntry;
        RadiationDamageEntry* pEnd;

        RadiationDamageIterator() : pEntry(0), pEnd(0) {}

        void Start(RadiationDamageEntry* apFirst, RadiationDamageEntry* apEnd)
        {
            pEntry = apFirst;
            pEnd = apEnd;
            bool bSearching = true;
            while (bSearching && pEntry < pEnd)
            {
                if (pEntry->pNext != 0)
                {
                    bSearching = false;
                }
                else
                {
                    ++pEntry;
                }
            }
        }

        void Advance()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && pEntry->pNext == 0);
        }
    };

    struct RadiationDamageMap
    {
        uint64_t unk00;
        uint32_t unk08;
        uint32_t m_uiSize;
        uint32_t m_uiFreeCount;
        uint32_t m_uiLastFree;
        const RadiationDamageEntry* m_pSentinel;
        uint64_t unk20;
        RadiationDamageEntry* m_pEntries;

        template <typename Functor>
        void ForEach(Functor& arFunctor) const
        {
            RadiationDamageIterator it;
            if (m_pEntries)
            {
                it.Start(m_pEntries, m_pEntries + m_uiSize);
            }
            RadiationDamageEntry* pEnd = m_pEntries ? (m_pEntries + m_uiSize) : 0;

            int eResult = 1;
            while (it.pEntry != pEnd && eResult == 1)
            {
                eResult = arFunctor(*it.pEntry);
                it.Advance();
            }
        }
    };

    struct CompareFunctor
    {
    };

    struct SaveKeyFunctor
    {
        const BSScript::IHandleReaderWriter* m_pHandleReaderWriter;
        BSStorage* m_pStorage;

        bool operator()(unsigned __int64 aKey) const
        {
            return m_pHandleReaderWriter->SaveHandle(*m_pStorage, aKey);
        }
    };

    // src: PC_PDB_2019 0x1412fbcc0
    bool SaveMap(
        const RadiationDamageMap& aMapToSave,
        const CompareFunctor& aCompareFunctor,
        const SaveKeyFunctor& aSaveKeyFunctor,
        const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
        const BSScript::IHandleReaderWriter& aHandleReaderWriter,
        BSStorage& arStorage)
    {
        (void)aCompareFunctor;

        uint32_t uiCount = aMapToSave.m_uiSize - aMapToSave.m_uiFreeCount;
        bool bSuccess = (arStorage.WriteUInt32(uiCount) == BSStorageDefs::kNoError);
        if (bSuccess)
        {
            auto fn = [&](const RadiationDamageEntry& arEntry) -> int
            {
                bSuccess = bSuccess && aSaveKeyFunctor(arEntry.key);
                if (arEntry.value)
                {
                    bSuccess = bSuccess && arEntry.value->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
                }
                else
                {
                    bSuccess = bSuccess && SaveEmptySet(arStorage);
                }
                return bSuccess ? 1 : 0;
            };
            aMapToSave.ForEach(fn);
        }

        return bSuccess;
    }
}
}   // namespace f4m_1412fbcc0

// @f4 0x1412fbe50
namespace f4m_1412fbe50 {
// The buffer a save stream writes into directly; its cursor is at +0x10.
struct SaveBuffer
{
	void* unk00;
	void* unk08;
	char* cursor;
};

// A save stream: writes go straight into the buffer when it is open, through virtual slot 5 otherwise.
struct SaveStream
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual int WriteRaw(uint32_t a_size, const void* a_data);

	void* unk08;
	SaveBuffer* buffer;
	bool direct;

	template <class T>
	int Write(const T& a_value);
};

int FUN_140466520(SaveStream* a_stream, uint32_t a_size);

template <class T>
int SaveStream::Write(const T& a_value)
{
	int result;
	if (direct && buffer)
	{
		result = FUN_140466520(this, sizeof(T));
		if (result == 0)
		{
			SaveBuffer* out = buffer;
			*reinterpret_cast<T*>(out->cursor) = a_value;
			out->cursor += sizeof(T);
		}
	}
	else
	{
		result = WriteRaw(sizeof(T), &a_value);
	}
	return result;
}

// The pool at +8: how many entries it can hold and how many are in use.
struct EntryPool
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t used;

	uint32_t FreeCount() const
	{
		return capacity - used;
	}
};

struct PoolOwner
{
	void* unk00;
	EntryPool pool;

	bool FUN_1412fbe50(void* a_unused, void* a_entry, SaveStream* a_stream);
};

struct Entry;

void FUN_1412f81f0(EntryPool* a_pool, Entry* const& a_entry);

// Saves the number of free entries of the pool and, when that went through, hands the entry on to FUN_1412f81f0.
bool PoolOwner::FUN_1412fbe50(void* a_unused, void* a_entry, SaveStream* a_stream)
{
	bool ok = a_stream->Write(pool.FreeCount()) == 0;
	if (ok)
		FUN_1412f81f0(&pool, static_cast<Entry*>(a_entry));
	return ok;
}
}   // namespace f4m_1412fbe50

// @f4 0x1412fbef0
namespace f4m_1412fbef0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    void IncRef() throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
};
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (the key-only storage policy of a scatter-table set)
struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// A set's entry holds the key only (16 bytes: key, next).
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}
    const Value& GetValue() const { return key; }
    void SetValue(const Value&) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->GetValue());
                        pCurrent->SetValue(aValue);
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_t;
typedef BSTScatterTableTraits<ObjectPtr_t, ObjectPtr_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr_t, ObjectPtr_t, BSTSetKeyValuePolicy> >, 8>
    ObjectSetTraits_t;
typedef BSTScatterTableKernel<ObjectSetTraits_t> ObjectSetKernel_t;

// src: PC_PDB_2019 0x1412fbef0
template bool ObjectSetKernel_t::SetAt<ObjectSetKernel_t::NoOpPreviousValueFunctor>(
    ObjectSetKernel_t::Entry* apTable, unsigned int auiHashValue, const ObjectSetKernel_t::Key& aKey, const ObjectSetKernel_t::Value& aValue, ObjectSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_1412fbef0
