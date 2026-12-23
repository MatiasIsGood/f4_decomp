// src/f4staging/f4blk_140fa0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140faa010
namespace f4m_140faa010 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_140faa010 {
    explicit MemoryContextScope_140faa010(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_140faa010() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace Explosion {
class Manager {
public:
    void RemoveAll();

private:
    void RemoveAtChecked(uint32_t a_index);

public:
    uint32_t unk00;
    BSSpinLock lock;          // +0x04
    uint8_t unk0c[0x14];
    uint32_t count;           // +0x20
};
}

// Removes every explosion, first one each time, under the manager's lock, with the memory context set to 0x5d.
// src: PC_PDB_2019 0x140faa010
void Explosion::Manager::RemoveAll()
{
    MemoryContextScope_140faa010 context(0x5d);
    BSAutoLock<BSSpinLock> guard(lock);
    while (count) {
        RemoveAtChecked(0);
    }
}
}   // namespace f4m_140faa010

// @f4 0x140faa160
namespace f4m_140faa160 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern bool DAT_1438c4e44;
struct NiAVObject;
struct BSFadeNode;
struct NiAVMethods {
  void *base[6];
  BSFadeNode *(*asFadeNode)(NiAVObject *);
};
struct NiAVObject {
  NiAVMethods *methods;
  char objectState[0x100];
  struct Flags {
    unsigned __int64 value;
    bool Get(unsigned bit) const { return (value & (1ULL << bit)) != 0; }
  } m_uFlags;
  char fadeControl[0xc];
  unsigned char eMultType;
  bool testFlag(unsigned bit) const { return m_uFlags.Get(bit); }
};
struct BSFadeNode : NiAVObject {
  char fadeState[0x80];
  float fCurrentFade;
};
class TESObjectREFR;
struct RefMethods {
  void *base[136];
  void (*set3D)(TESObjectREFR *, void *, bool);
  void *sceneAccess[3];
  NiAVObject *(*get3D)(TESObjectREFR *);
  void *updateDispatch[58];
  void (*update)(TESObjectREFR *, float);
};
struct HandleObject {
  struct Methods {
    void *destructor;
    void (*deleteThis)(HandleObject *);
  } *methods;
  long count;
  void release() {
    if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
      methods->deleteThis(this);
  }
};
class TESObjectREFR {
public:
  RefMethods *methods;
  char formData[8];
  unsigned iFormFlags;
  char formInfo[12];
  HandleObject handle;
  char referenceData[0xda];
  unsigned char eModelState;
  bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};
class Explosion : public TESObjectREFR {
public:
  class Manager;
};
template <class T> struct NiPointer {
  T *ptr;
  explicit NiPointer(T *p) : ptr(p) {}

private:
  NiPointer(const NiPointer &);
  NiPointer &operator=(const NiPointer &);

public:
  ~NiPointer() {
    if (ptr)
      ptr->handle.release();
  }
};
template <class T> struct BSPointerHandle {
  unsigned id;
};
bool FUN_140c7fbc0(BSPointerHandle<Explosion> &, Explosion *&);
bool FUN_14000ab60(BSPointerHandle<TESObjectREFR> &, TESObjectREFR *&);
bool FUN_1403f4da0(TESObjectREFR *);
BSPointerHandle<TESObjectREFR> *FUN_140411410(TESObjectREFR *,
                                              BSPointerHandle<TESObjectREFR> *);
void FUN_140d241c0(const BSPointerHandle<TESObjectREFR> &);

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
  void RemoveUnordered(unsigned index) {
    unsigned tail = size - index - 1;
    unsigned count = tail < 1u ? tail : 1u;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
};
struct LockGuard {
  BSSpinLock *lock;
  LockGuard(BSSpinLock *l) : lock(l) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};
class Explosion::Manager {
public:
  struct TransientRefData {
    BSPointerHandle<TESObjectREFR> ref;
    float time;
  };
  unsigned singleton;
  BSSpinLock ManagerLock;
  BSTArray<BSPointerHandle<Explosion>> listData;
  BSTArray<TransientRefData> TransientRefA;
  void Update(float afSecondsElapsed);
};
// src: PC_PDB_2019 0x140faa160
void Explosion::Manager::Update(float afSecondsElapsed) {
  LockGuard guard(&ManagerLock);
  MemoryContext context(93);
  for (unsigned i = 0; i < listData.size; ++i) {
    Explosion *resolved = 0;
    FUN_140c7fbc0(listData[i], resolved);
    NiPointer<Explosion> spref(resolved);
    if (spref.ptr) {
      if (!spref.ptr->IsDeleted())
        spref.ptr->methods->update(spref.ptr, afSecondsElapsed);
      if (spref.ptr->IsDeleted() && !FUN_1403f4da0(spref.ptr)) {
        BSPointerHandle<TESObjectREFR> handle;
        FUN_140d241c0(*FUN_140411410(spref.ptr, &handle));
        listData.RemoveUnordered(i--);
      }
    } else {
      listData.RemoveUnordered(i--);
    }
  }
  for (unsigned i = 0; i < TransientRefA.size; ++i) {
    TESObjectREFR *resolved = 0;
    FUN_14000ab60(TransientRefA[i].ref, resolved);
    NiPointer<TESObjectREFR> spref(resolved);
    bool remove = true;
    if (spref.ptr) {
      NiAVObject *scene;
      BSFadeNode *root;
      if (spref.ptr->methods->get3D(spref.ptr) &&
          (scene = spref.ptr->methods->get3D(spref.ptr))->testFlag(14) &&
          (root = scene->methods->asFadeNode(scene))) {
        TransientRefData &record = TransientRefA[i];
        if (TransientRefA[i].time < 0.0f) {
          if (!root->testFlag(15) && DAT_1438c4e44 &&
              root->fCurrentFade < 1.0f) {
            spref.ptr->methods->set3D(spref.ptr, 0, true);
            if (!FUN_1403f4da0(spref.ptr)) {
              BSPointerHandle<TESObjectREFR> handle;
              FUN_140d241c0(*FUN_140411410(spref.ptr, &handle));
            }
          } else
            remove = false;
        } else {
          record.time -= afSecondsElapsed;
          if (TransientRefA[i].time < 0)
            root->eMultType = 9;
          remove = false;
        }
      } else if (spref.ptr->eModelState == 1)
        remove = false;
    }
    if (remove)
      TransientRefA.RemoveUnordered(i--);
  }
}
}   // namespace f4m_140faa160

// @f4 0x140faa520
namespace f4m_140faa520 {
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

class TESForm
{
public:
	virtual ~TESForm();

	char pad08[0x20 - 0x8];
};

class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}

	long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T> class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	NiPointer& operator=(NiPointer&& arOther)
	{
		if (this != &arOther)
		{
			T* pOld = m_pObject;
			m_pObject = arOther.m_pObject;
			arOther.m_pObject = 0;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle
{
public:
	uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSSaveGameBuffer
{
public:
	virtual ~BGSSaveGameBuffer();

	void SaveVariableSizedValue(unsigned int auiValue);
	void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

	void SaveData(float afValue)
	{
		const unsigned int uiNewPosition = iBufferPosition + sizeof(float);
		if (uiNewPosition > iBufferSize)
			ExpandBuffer(uiNewPosition);
		*(float*)(pBuffer + iBufferPosition) = afValue;
		iBufferPosition = uiNewPosition;
	}

protected:
	void ExpandBuffer(unsigned int auiNewSize);

public:
	char* pBuffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

class Explosion
{
public:
	class Manager
	{
	public:
		struct TransientRefData
		{
			BSPointerHandle<TESObjectREFR> hRef;
			float fTimer;
		};

		void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

		char pad00[0x4];
		BSSpinLock ManagerLock;
		BSTArray<BSPointerHandle<Explosion>, BSTArrayHeapAllocator> listData;
		BSTArray<TransientRefData, BSTArrayHeapAllocator> TransientRefA;
	};
};

// src: PC_PDB_2019 0x140faa520
void Explosion::Manager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
	BSTArray<TransientRefData, BSTArrayHeapAllocator>* pTransientRefs = &TransientRefA;
	const unsigned int uiCount = pTransientRefs ? TransientRefA.size : 0;
	apSaveGameBuffer->SaveVariableSizedValue(uiCount);
	for (unsigned int i = 0; i < uiCount; ++i)
	{
		TransientRefData& rData = (*pTransientRefs)[i];
		{
			NiPointer<TESObjectREFR> spRef;
			{
				NiPointer<TESObjectREFR> spTemp;
				BSPointerHandle<TESObjectREFR> hRef = rData.hRef;
				BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spTemp);
				spRef = static_cast<NiPointer<TESObjectREFR>&&>(spTemp);
			}
			apSaveGameBuffer->SaveFormID(spRef, 0);
		}
		apSaveGameBuffer->SaveData(rData.fTimer);
	}
}
}   // namespace f4m_140faa520

// @f4 0x140faa6f0
namespace f4m_140faa6f0 {
// addr: 0x140faa6f0
// src: public symbol Explosion::Manager::RemoveAtChecked, PC_PDB_2019 0x140faa6f0

extern __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void MoveNoThrow(BSTArrayBase* a, void* items, uint32_t d, uint32_t s, uint32_t c, uint32_t sz) throw()
{
    a->MoveItems(items, d, s, c, sz);
}

struct HandleSlot_140faa6f0 {
    uint32_t bits;
};
void FUN_140fb5e70(HandleSlot_140faa6f0* self) throw();

struct MemContext_140faa6f0 {
    uint32_t saved;
    MemContext_140faa6f0(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~MemContext_140faa6f0() throw() { DAT_146a8c9c0 = saved; }
};

struct ExplosionManager_140faa6f0 {
    void FUN_140faa6f0(uint32_t auiIndex);

    char pad00[4];
    BSSpinLock lock;
    char pad0c[4];
    HandleSlot_140faa6f0* data;
    uint32_t capacity;
    uint32_t pad1c;
    BSTArrayBase arr;
};

void ExplosionManager_140faa6f0::FUN_140faa6f0(uint32_t auiIndex)
{
    MemContext_140faa6f0 ctx(0x5d);
    BSAutoLock<BSSpinLock> guard(lock);
    FUN_140fb5e70(&data[auiIndex]);
    uint32_t size = arr.size;
    uint32_t n = 1;
    uint32_t remaining = size - auiIndex - 1;
    if (remaining < n)
        n = remaining;
    MoveNoThrow(&arr, data, auiIndex, size - n, n, 4);
    --arr.size;
}
}   // namespace f4m_140faa6f0
