// src/f4staging/f4blk_140ce0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x140ce6480
namespace f4m_140ce6480 {
// Reads a value from the object (FUN_140d09c10), asks the manager in DAT_1458cf080 for entry 0xb about the object
// (the answer comes back in a small request struct), then passes both on to FUN_140d09d80. Real names unknown.

struct Object140ce6480;
struct Manager140ce6480;

struct Request140ce6480
{
    Object140ce6480* object;   // 00
    uint32_t result;           // 08
};

extern Manager140ce6480* DAT_1458cf080;

uint32_t FUN_140d09c10(Object140ce6480* object);
void FUN_140ce7370(Manager140ce6480* manager, uint32_t kind, Request140ce6480* request);
void FUN_140d09d80(Object140ce6480* object, uint32_t result, uint32_t value);

void FUN_140ce6480(Object140ce6480* object)
{
    uint32_t value = FUN_140d09c10(object);
    uint32_t result;
    {
        Request140ce6480 request;
        request.object = object;
        request.result = 0;
        FUN_140ce7370(DAT_1458cf080, 0xb, &request);
        result = request.result;
    }
    FUN_140d09d80(object, result, value);
}
}   // namespace f4m_140ce6480

// @f4 0x140ce6800
namespace f4m_140ce6800 {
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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESForm;
class TESGlobal;

// src: PC_PDB_2019 (BGSConstructFormsInAllFilesMap::AddForm)
class BGSConstructFormsInAllFilesMap
{
public:
    void AddForm(TESForm* apForm, unsigned int auiFile) throw();
};

// src: reasoned (the save/load manager: the forms-in-all-files map at 0x1a8)
class BGSSaveLoadGame
{
public:
    char cData[0x1a8];
    BGSConstructFormsInAllFilesMap kConstructFormsInAllFilesMap;   // 0x1a8
};

// src: reasoned (the data handler: the globals at 0x170)
class TESDataHandler
{
public:
    char cData[0x170];
    BSTArray<TESGlobal*> kGlobals;   // 0x170
};

extern BGSSaveLoadGame* DAT_145a73360;   // the save/load manager
extern TESDataHandler* DAT_1458cf080;    // the data handler

class BGSSaveLoadGlobalData
{
protected:
    static void RevertGlobals();
};

// Re-registers every global with the forms-in-all-files map.
// src: PC_PDB_2019 0x140ce6800
void BGSSaveLoadGlobalData::RevertGlobals()
{
    ScopedMemoryContext kContext(0x58);
    BGSConstructFormsInAllFilesMap* pMap = &DAT_145a73360->kConstructFormsInAllFilesMap;
    if (pMap)
    {
        const BSTArray<TESGlobal*>& rGlobals = DAT_1458cf080->kGlobals;
        for (BSTArray<TESGlobal*>::const_iterator it = rGlobals.begin(), itEnd = rGlobals.end(); it != itEnd; ++it)
        {
            TESGlobal* pGlobal = *it;
            if (pGlobal)
                pMap->AddForm(reinterpret_cast<TESForm*>(pGlobal), 0);
        }
    }
}
}   // namespace f4m_140ce6800

// @f4 0x140ce68d0
namespace f4m_140ce68d0 {
class BGSSaveGameBuffer;
class TESForm;
extern unsigned int FUN_140d09c10(BGSSaveGameBuffer *self);
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void FUN_140d09d80(BGSSaveGameBuffer *self, unsigned int aiVariableValue, unsigned int aiPosition);
extern void FUN_140d09eb0(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      FUN_140d09eb0(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      FUN_140d0a110(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
};

class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
  virtual ~ImageSpaceModifierInstance();
  virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
  virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
  virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
  virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
  virtual void va8(); virtual void vb0(); virtual void vb8(); virtual void vc0(); virtual void vc8();
  virtual void vd0(); virtual void vd8(); virtual void ve0(); virtual void ve8(); virtual void vf0();
  virtual void vf8(); virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
  virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138(); virtual void v140();
  virtual void v148(); virtual void v150();
  virtual ImageSpaceModifierInstanceForm *IsForm();
  char pad08[0x10 - 0x08];
  float fStrength;   // +0x10
  char pad14[0x20 - 0x14];
  float fAge;        // +0x20
  unsigned uiFlags;  // +0x24
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
  TESForm *pImod;    // +0x28
};

class ImageSpaceManager {
public:
  char pad[0xa0];
  BSSimpleList<ImageSpaceModifierInstance *> kActiveEffects;  // +0xa0
};
extern ImageSpaceManager *DAT_145aa4288;
extern float DAT_1459d66d4;
extern float DAT_1459d66d0;

class BGSSaveLoadGlobalData {
protected:
  static void SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce68d0
void BGSSaveLoadGlobalData::SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer)
{
  unsigned count = 0;
  unsigned start = FUN_140d09c10(apSaveGameBuffer);
  for (BSSimpleList<ImageSpaceModifierInstance *> *node = &DAT_145aa4288->kActiveEffects; node; node = node->m_pkNext) {
    ImageSpaceModifierInstance *instance = node->m_item;
    if (instance && !(instance->uiFlags & 1)) {
      ImageSpaceModifierInstanceForm *form = instance->IsForm();
      if (form) {
        float fstrength = form->fStrength;
        apSaveGameBuffer->Save(&fstrength, sizeof(fstrength));
        float fimodAge = form->fAge;
        apSaveGameBuffer->Save(&fimodAge, sizeof(fimodAge));
        unsigned uiflags = form->uiFlags;
        apSaveGameBuffer->Save(&uiflags, sizeof(uiflags));
        FUN_140d09aa0(apSaveGameBuffer, form->pImod, 0);
        ++count;
      }
    }
  }
  FUN_140d09d80(apSaveGameBuffer, count, start);
  apSaveGameBuffer->Save(&DAT_1459d66d4, 4);
  apSaveGameBuffer->Save(&DAT_1459d66d0, 4);
}
}   // namespace f4m_140ce68d0

// @f4 0x140ce6a90
namespace f4m_140ce6a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    float m20; // +0x20
    int m24; // +0x24
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cfb18[];
extern unsigned char DAT_1459d66d0[];
extern unsigned char DAT_1459d66d4[];
void* FUN_140152c90(int);
Object* FUN_140396840(void*, float, int);
void* FUN_140396ea0(Object*);
void* FUN_140396f00(Object*);
void* FUN_140d06bc0(void*, void*);
int FUN_140d06dc0(void*);
void* FUN_140d06e20(void*, void*, int, int);
void* FUN_142936c62(void*, int, void*, void*, int);

void FUN_140ce6a90(void* apArg1)
{
    int result = FUN_140d06dc0(apArg1);
    {
        int tmp;
        int tmp2;
        int tmp3;
        int tmp4;
        if (result != 0)
        {
            unsigned __int64 cur = (unsigned int)result;
            do
            {
                tmp = 0;
                FUN_140d06e20(apArg1, &tmp, 4, 4);
                tmp2 = 0;
                FUN_140d06e20(apArg1, &tmp2, 4, 4);
                tmp3 = 0;
                FUN_140d06e20(apArg1, &tmp3, 4, 4);
                tmp4 = 0;
                FUN_140d06bc0(apArg1, &tmp4);
                void* result6 = FUN_140152c90(tmp4);
                void* result7 = FUN_142936c62(result6, 0, DAT_1436cb140, DAT_1436cfb18, 0);
                if (result7 != 0)
                {
                    Object* result8 = (Object*)(FUN_140396840(result7, (*(float*)&tmp), 0));
                    if (result8 != 0)
                    {
                        result8->m20 = (*(float*)&tmp2);
                        result8->m24 = tmp3;
                        if ((tmp3 & 2) != 0)
                        {
                            FUN_140396ea0(result8);
                        }
                        if ((tmp3 & 4) != 0)
                        {
                            FUN_140396f00(result8);
                        }
                    }
                }
                cur = cur - 1;
            } while ((cur) != 0);
        }
    }
    FUN_140d06e20(apArg1, DAT_1459d66d4, 4, 4);
    FUN_140d06e20(apArg1, DAT_1459d66d0, 4, 4);
}
}   // namespace f4m_140ce6a90

// @f4 0x140ce6d70
namespace f4m_140ce6d70 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140ce6d70: notify the optional object, then report success.
int FUN_140ce6d70(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ce6d70

// @f4 0x140ce6da0
namespace f4m_140ce6da0 {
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
int FUN_140ce6da0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ce6da0

// @f4 0x140ce6de0
namespace f4m_140ce6de0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce6de0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce6de0

// @f4 0x140ce6e60
namespace f4m_140ce6e60 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce6e60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce6e60

// @f4 0x140ce6ee0
namespace f4m_140ce6ee0 {
struct Manager140ce6ee0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140ce6ee0* DAT_1458cd0a0;
// Register (id, object) in the manager's handle table.
void FUN_14000eea0(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140ce6ee0 {
    uint32_t id;

    bool FUN_140ce6ee0(void* const* object);
};

bool Visitor140ce6ee0::FUN_140ce6ee0(void* const* object)
{
    if (*object != NULL)
    {
        FUN_14000eea0(DAT_1458cd0a0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140ce6ee0

// @f4 0x140ce6f70
namespace f4m_140ce6f70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ce6f70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ce6f70

// @f4 0x140ce6f90
namespace f4m_140ce6f90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ce6f90(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ce6f90

// @f4 0x140ce6fe0
namespace f4m_140ce6fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce6fe0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce6fe0
