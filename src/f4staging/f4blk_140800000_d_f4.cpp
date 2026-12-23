// src/f4staging/f4blk_140800000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x14080d000
namespace f4m_14080d000 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESObjectREFR;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14080d000Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14080d000Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(pBuffer) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void AddUnique(const T& item)
    {
        if (GetItemIndex(item) == (uint32_t)-1) {
            Add(item);
        }
    }
};

// A handle into the object handle table.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return iHandle == other.iHandle; }

    uint32_t iHandle;
};

// A typed handle.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Unknown14080d000Handle;

// A reader-writer lock.  src: PC_PDB_2019 BSReadWriteLock
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSReadLockPolicy>)
template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// One character of a synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance::CharacterData
struct Unknown14080d000CharacterData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t sEventName;
    Unknown14080d000Handle hRefr;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t AnimationName;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
};

// A position in the character array.
class Unknown14080d000Iterator {
public:
    explicit Unknown14080d000Iterator(Unknown14080d000CharacterData* item) : item(item) {}
    Unknown14080d000CharacterData& operator*() const { return *item; }
    Unknown14080d000Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14080d000Iterator& other) const { return item != other.item; }

    Unknown14080d000CharacterData* item;
};

// The characters of a scene, on the aligned heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown14080d000CharacterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14080d000Iterator begin() const
    {
        Unknown14080d000CharacterData* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown14080d000CharacterData*>(data);
        }
        return Unknown14080d000Iterator(first);
    }
    Unknown14080d000Iterator end() const
    {
        Unknown14080d000CharacterData* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown14080d000CharacterData*>(data) + size;
        }
        return Unknown14080d000Iterator(last);
    }
};

// A running synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    void GetCharacters(BSScrapArray<Unknown14080d000Handle>& arCharacterArray) const;

    uint32_t refCount;
    Unknown14080d000CharacterArray CurSceneCharactersA;
    uint64_t AllSceneCharactersA;
    uint64_t unk30;
    uint64_t unk38;
    mutable BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080d000
// Adds the handle of every character of the scene to arCharacterArray, each once.
void BGSSynchronizedAnimationInstance::GetCharacters(BSScrapArray<Unknown14080d000Handle>& arCharacterArray) const
{
    BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(CharacterALock);
    for (auto& character : CurSceneCharactersA) {
        Unknown14080d000Handle hRefr = character.hRefr;
        if (arCharacterArray.GetItemIndex(hRefr) == (uint32_t)-1) {
            arCharacterArray.Add(hRefr);
        }
    }
}
}   // namespace f4m_14080d000

// @f4 0x14080d150
namespace f4m_14080d150 {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
};
struct NiTransform {
  NiPoint4 rotation[3];
  NiPoint3 translate;
  float scale;
};
class IDebugText {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void Print(int aiColumn, int aiType, const char *apFormat, ...);
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
  const char *GetBaseFullName() const;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern int BSsprintf(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern bool FUN_14000ac90(const unsigned &aHandle, TESObjectREFR *&spSmartPointerOut);
extern const char DAT_142d05af8[];
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  char DeltaTransformSourceA[24];
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  char CharacterALock[8];
  CharacterData *pLeadCharacter;
  NiTransform LeadOffsetMS;
  float fSceneLocalTimeOffset;
  float fTotalSyncTime;
  unsigned uiFramesSinceProcessed;
  unsigned uiNumCharactersInScene;
  unsigned uiCurrentNumCharactersInScene;
  void PrintDebugText(IDebugText &arText) const;
};
// src: PC_PDB_2019 0x14080d150
void BGSSynchronizedAnimationInstance::PrintDebugText(IDebugText &arText) const {
  if (CurSceneCharactersA.size) {
    char pdebugTxtA[260];
    BSsprintf(pdebugTxtA, 260, DAT_142d05af8, uiCurrentNumCharactersInScene,
              uiNumCharactersInScene);
    arText.Print(0, 1, pdebugTxtA);
    arText.Print(0, 1, "Sync Actor Info:");
    arText.Print(0, 1, "---------------------------------------");
    for (CharacterData *it = CurSceneCharactersA.begin(),
                       *end = CurSceneCharactersA.end();
         it != end; ++it) {
      TESObjectREFR *resolved = 0;
      FUN_14000ac90(it->hRefr, resolved);
      RefPtr owner;
      owner.ref = resolved;
      TESObjectREFR *spref = owner.ref;
      if (spref) {
        char markDiffStr[260];
        BSsprintf(markDiffStr, 260, "(At Mark)");
        BSsprintf(pdebugTxtA, 260, "%s %s",
                  spref->GetBaseFullName() ? spref->GetBaseFullName()
                                               : "No Reference Name",
                  markDiffStr);
        arText.Print(0, 1, pdebugTxtA);
      }
    }
  }
}
}   // namespace f4m_14080d150

// @f4 0x14080d310
namespace f4m_14080d310 {
class BSFixedString
{
public:
    BSFixedString(const char* a_string);
    ~BSFixedString();

    void* data;
};

struct RefHandle
{
    RefHandle();

    uint32_t handle;
};

class TESObjectREFR : public TESForm
{
public:
    virtual ~TESObjectREFR();

    RefHandle FUN_140411410();
};

struct Entry
{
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint32_t unk140;
    uint8_t unk144;
    uint8_t loaded;
    uint16_t unk146;
    uint64_t unk148;
};

void FUN_140d06e20(void* a_stream, void* a_dest, uint32_t a_size, uint32_t a_count);
bool FUN_140d06bc0(void* a_stream, uint32_t* a_formID);
void FUN_140d06c40(void* a_stream, char* a_buffer);
TESForm* FUN_140152c90(uint32_t a_formID);

struct EntryArray
{
    void FUN_140819040(bool a_free);

    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct ExtraArray
{
    void FUN_141b11be0();

    void* GetData() { return (capacity & 0x80000000) ? &data : data; }

    void Clear()
    {
        if (GetData()) {
            FUN_141b11be0();
            size = 0;
        }
    }

    uint32_t capacity;
    uint32_t unk04;
    void* data;
    uint32_t size;
    uint32_t unk14;
};

class LoadedRefList
{
public:
    void FUN_14080d310(void* a_stream);

    bool FUN_14080c450(const RefHandle& a_ref, const BSFixedString& a_name);
    void FUN_14080cbc0();
    void FUN_14080dc60();

    uint64_t unk00;
    uint64_t unk08;
    EntryArray entries;
    ExtraArray extra;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t savedCount;
    uint32_t loadedCount;
};

void LoadedRefList::FUN_14080d310(void* a_stream)
{
    FUN_140d06e20(a_stream, &unk90, 4, 4);
    FUN_140d06e20(a_stream, &loadedCount, 4, 4);
    entries.FUN_140819040(true);
    extra.Clear();

    uint32_t count;
    FUN_140d06e20(a_stream, &count, 4, 4);
    savedCount = count;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        FUN_140d06bc0(a_stream, &formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(FUN_140152c90(formID));
        char name[260];
        FUN_140d06c40(a_stream, name);
        bool added = true;
        if (ref) {
            added = FUN_14080c450(ref->FUN_140411410(), BSFixedString(name));
        }
        uint8_t loaded = 0;
        FUN_140d06e20(a_stream, &loaded, 1, 1);
        if (added && entries.size) {
            entries.data[entries.size - 1].loaded = loaded;
        }
    }

    loadedCount = entries.size;
    if (loadedCount == savedCount) {
        FUN_14080cbc0();
    } else {
        FUN_14080dc60();
    }

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t skipped;
        FUN_140d06e20(a_stream, &skipped, 4, 4);
    }
}
}   // namespace f4m_14080d310
