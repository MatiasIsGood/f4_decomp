// src/f4staging/f4blk_1427e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1427e1280
namespace f4m_1427e1280 {
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    // src: reasoned name
    virtual void Shutdown();
};

// src: reasoned name
struct ImageSpaceEffectTable {
    // src: reasoned name
    void SetAt(uint32_t index, ImageSpaceEffect* effect)
    {
        if (index >= size) {
            size = (uint16_t)(index + 1);
        } else if (entries[index] != 0) {
            --used;
        }
        if (effect != 0) {
            ++used;
        }
        entries[index] = effect;
    }

    ImageSpaceEffect* operator[](uint32_t index) const { return entries[index]; }

    // src: reasoned name
    void Clear()
    {
        for (uint16_t i = 0; i < size; ++i) {
            entries[i] = 0;
        }
        size = 0;
        used = 0;
    }

    ImageSpaceEffect** entries;
    uint16_t unk08;
    uint16_t size;  // src: reasoned name
    uint16_t used;  // src: reasoned name
};

class ImageSpaceManager {
public:
    void ShutdownEffects();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ImageSpaceEffectTable effects;  // src: reasoned name
};

// src: PC_PDB_2019 0x1427e1280
void ImageSpaceManager::ShutdownEffects()
{
    for (int i = 0; i < 232; ++i) {
        ImageSpaceEffect* effect = effects[i];
        if (effect != 0) {
            effect->Shutdown();
            delete effect;
            effects.SetAt(i, 0);
        }
    }
    effects.Clear();
}
}   // namespace f4m_1427e1280

// @f4 0x1427e1360
namespace f4m_1427e1360 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1427e1360_61 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1427e1360_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1427e1360_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint8_t unknown0[40];
    uint64_t field28;
    uint8_t unknown30[8];
    uint64_t field38;
    uint64_t field40;
};

void FUN_1427e1360(ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field28;
    if (!(value131 == 0)) {
        typed1->field28 = 0;
        const uint32_t atomicValue301 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue301 != 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1427e1360_27*>(value131)->Invoke();
        }
    }
    const uint64_t value421 = typed1->field40;
    if (!(value421 == 0)) {
        typed1->field40 = 0;
        const uint32_t atomicValue591 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value));
        if (!(atomicValue591 != 0)) {
            const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value421);
            reinterpret_cast<DispatchInterface1427e1360_44*>(value421)->Invoke();
        }
    }
    const uint64_t value711 = typed1->field38;
    if (!(value711 == 0)) {
        typed1->field38 = 0;
        const uint32_t atomicValue881 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value711)->value));
        if (!(atomicValue881 != 0)) {
            const uint64_t value941 = *reinterpret_cast<const uint64_t*>(value711);
            reinterpret_cast<DispatchInterface1427e1360_61*>(value711)->Invoke();
        }
    }
}
}   // namespace f4m_1427e1360

// @f4 0x1427e13e0
namespace f4m_1427e13e0 {
class DispatchInterface1427e13e0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t DAT_1438c5204;
extern uint32_t DAT_1467220e0;

void FUN_1427e13e0(uint64_t arg1)
{
    DAT_1438c5204 = 0xffffffffu;
    DAT_1467220e0 = 0;
    uint32_t loopValue1 = 0;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(loopValue2 + value481);
        if (!(value521 == 0)) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value521);
            const uint64_t callResult641 = reinterpret_cast<DispatchInterface1427e13e0_40*>(value521)->Invoke();
            if (!(static_cast<uint8_t>(callResult641) == 0)) {
                DAT_1467220e0 = (DAT_1467220e0 + 1);
                DAT_1438c5204 = loopValue1;
            }
        }
        loopValue1 = (loopValue1 + 1);
        loopValue2 = (loopValue2 + 8);
        if (static_cast<int32_t>(loopValue1) <= static_cast<int32_t>(0x15)) {
            continue;
        } else {
            return;
        }
    }
}
}   // namespace f4m_1427e13e0

// @f4 0x1427e1460
namespace f4m_1427e1460 {
extern int32_t DAT_1438c5204;
extern int32_t DAT_1467220e0;

class Entry
{
public:
    virtual bool unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual bool unknown040();
};

struct Collection
{
    uint8_t unknown000[0x18];
    Entry** entries;
};

void FUN_1427e1460(Collection* collection, int32_t first, int32_t last)
{
    DAT_1438c5204 = -1;
    DAT_1467220e0 = 0;
    if (first <= last)
    {
        int32_t index = first;
        do
        {
            Entry* entry = collection->entries[(uint32_t)index];
            if (entry != NULL && entry->unknown040())
            {
                ++DAT_1467220e0;
                DAT_1438c5204 = index;
            }
        } while (++index <= last);
    }
}
}   // namespace f4m_1427e1460

// @f4 0x1427e1510
namespace f4m_1427e1510 {
namespace BSResource
{
    enum ErrorCode
    {
    };
    class Stream;
}

namespace BSGraphics
{
    class Texture;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }
    long uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream> spStream;
    BSGraphics::Texture* pRendererTexture;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct ImageSpaceLUTData
{
    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};

extern BSGraphics::Texture* DAT_146542018;   // default (identity) LUT texture, real name unknown

class ImageSpaceManager
{
protected:
    static void UpdateLUTData(ImageSpaceLUTData& arDest, const ImageSpaceLUTData& arSource);
public:
    static BSResource::ErrorCode GetOrCreateLUTDataTexture(NiPointer<NiTexture>& arspTexture, const BSFixedString& arFilename);
};

// src: PC_PDB_2019 0x1427e1510
void ImageSpaceManager::UpdateLUTData(ImageSpaceLUTData& arDest, const ImageSpaceLUTData& arSource)
{
    NiTexture* pnitextures[4] = { 0, 0, 0, 0 };

    for (unsigned int i = 0; i < 4; ++i)
    {
        if (arDest.spTextureA[i])
        {
            bool bFound = false;
            for (unsigned int j = 0; j < 4 && !bFound; ++j)
            {
                bFound = arDest.pFilenameA[i] == arSource.pFilenameA[j];
                if (bFound)
                    pnitextures[j] = arDest.spTextureA[i];
            }
        }
    }

    for (unsigned int i = 0; i < 4; ++i)
    {
        arDest.fWeightA[i] = arSource.fWeightA[i];
        arDest.pFilenameA[i] = arSource.pFilenameA[i];
        if (arSource.pFilenameA[i].QLength())
        {
            if (pnitextures[i])
                arDest.spTextureA[i] = pnitextures[i];
            else
                GetOrCreateLUTDataTexture(arDest.spTextureA[i], arSource.pFilenameA[i]);
            arDest.pTextureA[i] = arDest.spTextureA[i]->pRendererTexture;
        }
        else
        {
            arDest.spTextureA[i] = 0;
            arDest.pTextureA[i] = DAT_146542018;
        }
    }
}
}   // namespace f4m_1427e1510

// @f4 0x1427e16d0
namespace f4m_1427e16d0 {
struct Object_1427e16d0 {
    const char* unk00;                   
};

struct Texture_1427e16d0 {
    virtual void unk00_1427e16d0() = 0;
    virtual void unk08_1427e16d0() = 0;
    long refCount;                       
    uint32_t unk0c;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    void* texture3D;                     
};

struct Stream_1427e16d0 {
    virtual void unk00_1427e16d0(int flags) = 0;
    uint32_t unk08;                      
    long refCountAndFlags;               

    void decRef_1427e16d0() {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            unk00_1427e16d0(1);
        }
    }
};

struct BinaryStream_1427e16d0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
};

struct Lambda_1427e16d0 {
    int* errorCode;                      
    Object_1427e16d0* textureName;  
};

extern char DAT_1461e0900;
extern void* DAT_146542018;

Texture_1427e16d0* FUN_141ba5220(Object_1427e16d0* name, bool arg2, bool arg3);
const char* FUN_141b41fe0(Object_1427e16d0* name);
int FUN_141b7d440(const char* filename, Stream_1427e16d0** stream, bool arg3, void* location);
void FUN_141b93840(BinaryStream_1427e16d0* self, Stream_1427e16d0** stream, bool arg3, bool arg4);
void* FUN_141d35c00(void* renderer, BinaryStream_1427e16d0* stream);
void FUN_141b93a00(BinaryStream_1427e16d0* self);
void FUN_141d0f4a0(void* renderer, void* texture);

// src: PC_PDB_2019 0x1427e16d0
void FUN_1427e16d0(Lambda_1427e16d0* self, Texture_1427e16d0** arspTexture)
{
    Texture_1427e16d0* incoming = FUN_141ba5220(self->textureName, false, false);

    Texture_1427e16d0* previous = *arspTexture;
    if (previous != incoming) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        *arspTexture = incoming;
        if (previous) {
            long count0 = _InterlockedDecrement(&previous->refCount);
            if (count0 == 0)
                previous->unk08_1427e16d0();
        }
    }

    Stream_1427e16d0* spstream = 0;
    const char* filename = FUN_141b41fe0(self->textureName);
    int code = FUN_141b7d440(filename, &spstream, false, 0);
    *self->errorCode = code;
    if (*self->errorCode == 0) {
        BinaryStream_1427e16d0 stream;
        FUN_141b93840(&stream, &spstream, false, false);
        Texture_1427e16d0* texture = *arspTexture;
        texture->texture3D = FUN_141d35c00(&DAT_1461e0900, &stream);
        FUN_141b93a00(&stream);
    }

    Texture_1427e16d0* texture = *arspTexture;
    if (texture->texture3D == 0) {
        FUN_141d0f4a0(&DAT_1461e0900, DAT_146542018);
        (*arspTexture)->texture3D = DAT_146542018;
    }

    if (spstream)
        spstream->decRef_1427e16d0();
}
}   // namespace f4m_1427e16d0

// @f4 0x1427e1810
namespace f4m_1427e1810 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1427e1810(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1427e1810

// @f4 0x1427e18d0
namespace f4m_1427e18d0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1427e18d0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427e18d0

// @f4 0x1427e18f0
namespace f4m_1427e18f0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1427e18f0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427e18f0

// @f4 0x1427e1920
namespace f4m_1427e1920 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool FUN_141b71b00(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_04bfb6497d934563e66aecccfb714ecd {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436f10c8;
ResourceEntry **FUN_140cbad60(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_140cb8a50(Cache *, const ID &);
void FUN_140cba9e0(Cache *);

// src: PC_PDB_2019 0x1427e1920
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_04bfb6497d934563e66aecccfb714ecd>(
    const ID &arID, const lambda_04bfb6497d934563e66aecccfb714ecd &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140cbad60(this, arID, &DAT_1436f10c8);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436f10c8;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_140cb8a50(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_140cba9e0(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436f10c8)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1427e1920

// @f4 0x1427e1e10
namespace f4m_1427e1e10 {
class ImageSpaceEffect;
struct EffectArrayDispatch;
extern const EffectArrayDispatch DAT_143086cb0;
void* FUN_141b3d6c0(size_t size);

struct EffectArray {
    const EffectArrayDispatch* dispatch;
    ImageSpaceEffect** elements;
    uint16_t capacity;
    uint16_t size;
    uint16_t filled;
    uint16_t growBy;

    EffectArray* FUN_1427e1e10(uint16_t initialCapacity, uint16_t growth);
};

EffectArray* EffectArray::FUN_1427e1e10(uint16_t initialCapacity, uint16_t growth)
{
    capacity = initialCapacity;
    dispatch = &DAT_143086cb0;
    size = 0;
    filled = 0;
    growBy = growth;
    if (initialCapacity) {
        elements = static_cast<ImageSpaceEffect**>(
            FUN_141b3d6c0(static_cast<size_t>(initialCapacity) * sizeof(*elements)));
        return this;
    }
    elements = 0;
    return this;
}
}   // namespace f4m_1427e1e10

// @f4 0x1427e1e60
namespace f4m_1427e1e60 {
// NiTPrimitiveArray<ImageSpaceEffect*>, a NiTArray<ImageSpaceEffect*, NiTMallocInterface<ImageSpaceEffect*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffect {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffect*, NiTMallocInterface<ImageSpaceEffect*>> base and of NiTPrimitiveArray<ImageSpaceEffect*> (src: RTTI)
extern const void* const DAT_143086cb0[];
extern const void* const DAT_143086cc0[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffect*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffect* ConstructNiTPrimitiveArray_ImageSpaceEffect(NiTPrimitiveArray_ImageSpaceEffect* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_143086cb0;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_143086cc0;
    return array;
}
}   // namespace f4m_1427e1e60

// @f4 0x1427e1ec0
namespace f4m_1427e1ec0 {
// BSImagespaceShaderAlphaBlend constructor (src: RTTI vtable and the shader name strings): builds the
// image-space shader base, installs the derived vtables, and registers the sixteen colour constants and
// sixteen tint-mask textures it binds.

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t FUN_141b10d80(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        FUN_141b10f40(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = FUN_141b10d80(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderAlphaBlend
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143086fa8[];
extern void* DAT_143087040[];
extern void* DAT_143087058[];

void FUN_1428c8150(BSImagespaceShaderAlphaBlend* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderAlphaBlend* shader);

inline void ConstructAlphaBlend(BSImagespaceShaderAlphaBlend* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143086fa8;
    shader->shaderVtable = DAT_143087040;
    shader->EffectVtable() = DAT_143087058;
    FUN_142805d00(&shader->Passes(), 17);
    shader->Bindings().entryName = name;
    shader->Bindings().typeName = typeName;
}

BSImagespaceShaderAlphaBlend* FUN_1427e1ec0(BSImagespaceShaderAlphaBlend* shader)
{
    ConstructAlphaBlend(shader, "ISAlphaBlend", "BSImagespaceShaderAlphaBlend");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Color");
    constants.Append("Color[1]");
    constants.Append("Color[2]");
    constants.Append("Color[3]");
    constants.Append("Color[4]");
    constants.Append("Color[5]");
    constants.Append("Color[6]");
    constants.Append("Color[7]");
    constants.Append("Color[8]");
    constants.Append("Color[9]");
    constants.Append("Color[10]");
    constants.Append("Color[11]");
    constants.Append("Color[12]");
    constants.Append("Color[13]");
    constants.Append("Color[14]");
    constants.Append("Color[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("TintMask0");
    textures.Append("TintMask1");
    textures.Append("TintMask2");
    textures.Append("TintMask3");
    textures.Append("TintMask4");
    textures.Append("TintMask5");
    textures.Append("TintMask6");
    textures.Append("TintMask7");
    textures.Append("TintMask8");
    textures.Append("TintMask9");
    textures.Append("TintMask10");
    textures.Append("TintMask11");
    textures.Append("TintMask12");
    textures.Append("TintMask13");
    textures.Append("TintMask14");
    textures.Append("TintMask15");

    shader->Bindings().inputCount = 1;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427e1ec0
