// src/f4staging/f4blk_1404a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "TESForm.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1404a0100
namespace f4m_1404a0100 {
class TESForm {
public:
    virtual ~TESForm();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void GetDebugName(char *text, unsigned size);
    char formState[0x18];
};
class NiFormArray {
public:
    virtual ~NiFormArray();
    TESForm **data;
    unsigned capacity, size, count;
    TESForm * GetAt(unsigned i) const { return data[i]; }
};
class BGSCameraPath : public TESForm {
public:
    char pathState[0x20];
    NiFormArray *pChildPaths;
    BGSCameraPath *pParentPath;
    BGSCameraPath *pPrevPath;
    bool CheckParents(NiFormArray *apParentArray);
};
extern unsigned FUN_1401e21a0(NiFormArray const *self, TESForm *apForm);
extern void FUN_1401e2210(void *self);

// src: PC_PDB_2019 0x1404a0100
bool BGSCameraPath::CheckParents(NiFormArray *apParentArray) {
  if (!apParentArray)
    return false;
  bool bOK = true;
  char tempstring[512];
  if (pParentPath && pParentPath->pChildPaths != apParentArray) {
    GetDebugName(tempstring, sizeof(tempstring));
    bOK = false;
  }
  unsigned index = FUN_1401e21a0(apParentArray, this);
  if (index == ~0u) {
    GetDebugName(tempstring, sizeof(tempstring));
    bOK = false;
  }
  if (pPrevPath && (index == 0 || apParentArray->GetAt(index - 1) != pPrevPath)) {
    GetDebugName(tempstring, sizeof(tempstring));
    pPrevPath = index == 0 ? 0 : static_cast<BGSCameraPath *>(apParentArray->GetAt(index - 1));
    bOK = false;
  }
  if (pChildPaths) {
    FUN_1401e2210(pChildPaths);
    const unsigned size = pChildPaths->size;
    for (unsigned i = 0; i < size; ++i) {
      BGSCameraPath *child = dynamic_cast<BGSCameraPath *>(pChildPaths->GetAt(i));
      if (child && !child->CheckParents(pChildPaths))
        bOK = false;
    }
  }
  return bOK;
}
}   // namespace f4m_1404a0100

// @f4 0x1404a0280
namespace f4m_1404a0280 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void FUN_141b0f450(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct FormArrayStorage
{
	FormArrayStorage()
	{
		unk08 = 0;
		size = 0;
		data = 0;
		growBy = 1;
	}

	void*    data;    // 00
	void*    unk08;   // 08
	uint32_t size;    // 10
	uint32_t growBy;  // 14
};

class NiFormArray : public FormArrayStorage  // src: RTTI
{
public:

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		return DAT_1438cc980.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);
};

class FormArrayOwner
{
public:
	NiFormArray* FUN_1404a0280();

	uint8_t      unk00[0x40];
	NiFormArray* forms;  // 40
};

NiFormArray* FormArrayOwner::FUN_1404a0280()
{
	AllocContext context(7);
	NiFormArray* result = forms;
	if (!result) {
		result = new NiFormArray();
		forms = result;
	}
	context.Restore();
	return result;
}
}   // namespace f4m_1404a0280

// @f4 0x1404a0340
namespace f4m_1404a0340 {
struct RecordFlags
{
    bool : 7;
    bool highFlag : 1;
};

bool FUN_1404a0340(const void* record)
{
    const char* data = static_cast<const char*>(record);
    const RecordFlags* flags = reinterpret_cast<const RecordFlags*>(data + 0x38);
    return flags->highFlag;
}
}   // namespace f4m_1404a0340

// @f4 0x1404a0350
namespace f4m_1404a0350 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt38Mask80(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[56] |= 0x80;
    } else {
        fields[56] &= ~0x80;
    }
}
}   // namespace f4m_1404a0350

// @f4 0x1404a0370
namespace f4m_1404a0370 {
struct Flags
{
	char pad00[0x38];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool FUN_1404a0370(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1404a0370

// @f4 0x1404a0380
namespace f4m_1404a0380 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt38Mask40(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[56] |= 0x40;
    } else {
        fields[56] &= ~0x40;
    }
}
}   // namespace f4m_1404a0380

// @f4 0x1404a03a0
namespace f4m_1404a03a0 {
struct Object1404a03a0 {
    uint8_t unk00[0x38];
    uint8_t flags;
};

// True when neither of the two low flag bits is set.
bool FUN_1404a03a0(Object1404a03a0* object)
{
    return !(object->flags & 1) && !(object->flags & 2);
}
}   // namespace f4m_1404a03a0

// @f4 0x1404a03c0
namespace f4m_1404a03c0 {
// Clears two flag bits in a byte field. // src: reasoned name

void FUN_1404a03c0(void* self)
{
    *(unsigned char*)((char*)self + 0x38) &= 0xfc;
}
}   // namespace f4m_1404a03c0

// @f4 0x1404a03d0
namespace f4m_1404a03d0 {
struct Record_1404a03d0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    bool flag : 1;
};
bool FUN_1404a03d0(const Record_1404a03d0* record)
{
    return record->flag;
}
}   // namespace f4m_1404a03d0

// @f4 0x1404a03e0
namespace f4m_1404a03e0 {
// Reasoned: two flags in the byte at 0x38: sets bit 0, clears bit 1.
struct FUN_1404a03e0_Object
{
    void FUN_1404a03e0();

    uint8_t unk00[0x38];
    uint8_t enabled : 1; // 0x38
    uint8_t pending : 1;
    uint8_t unkHigh : 6;
};

void FUN_1404a03e0_Object::FUN_1404a03e0()
{
    enabled = 1;
    pending = 0;
}
}   // namespace f4m_1404a03e0

// @f4 0x1404a0400
namespace f4m_1404a0400 {
struct Flags
{
	char pad00[0x38];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_1404a0400(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1404a0400

// @f4 0x1404a0410
namespace f4m_1404a0410 {
struct Record_1404a0410
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    unsigned char flags;
};

// src: reasoned - clears flag bit zero and sets flag bit one.
void SetSecondAndClearFirstFlag(Record_1404a0410* record)
{
    record->flags &= 0xfe;
    record->flags |= 2;
}
}   // namespace f4m_1404a0410

// @f4 0x1404a06e0
namespace f4m_1404a06e0 {
class BGSCameraPath : public TESForm
{
};

TESForm* FUN_1401e21e0(void* p);

struct Owner_1404a06e0
{
    char pad[0x40];
    void* source;

    BGSCameraPath* FUN_1404a06e0();
};

BGSCameraPath* Owner_1404a06e0::FUN_1404a06e0()
{
    if (source)
        return dynamic_cast<BGSCameraPath*>(FUN_1401e21e0(source));
    return 0;
}
}   // namespace f4m_1404a06e0

// @f4 0x1404a0750
namespace f4m_1404a0750 {
// src: PC_PDB_2019 0x1404a0750 (Shared/TESForms/Gameplay/BGSCameraPath.cpp)
// BGSCameraPath::InsertChildAtIndex: links a child camera path into this path's child list at the given index
// (-1 appends), creating the list on first use and fixing up the parent and previous-path links.

extern char DAT_1438cc980[];          // MemoryManager storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (NiFormArray : NiTLargePrimitiveArray<TESForm*>)
class NiFormArray
{
public:
    NiFormArray(unsigned int auiMaxSize = 0, unsigned int auiGrowBy = 1)
    {
        m_uiMaxSize = auiMaxSize;
        m_uiGrowBy = auiGrowBy;
        m_uiSize = 0;
        m_uiESize = 0;
        m_pBase = 0;
    }
    virtual ~NiFormArray();

    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    unsigned int GetSize() const { return m_uiSize; }
    TESForm* GetFormAt(unsigned int auiIndex) const;
    void InsertFormAt(unsigned int auiIndex, TESForm* apForm);

    TESForm** m_pBase;           // 08
    unsigned int m_uiMaxSize;    // 10
    unsigned int m_uiSize;       // 14
    unsigned int m_uiESize;      // 18
    unsigned int m_uiGrowBy;     // 1C
};

class BGSCameraShot;

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    void* pHead;                 // 00
};

// src: PC_PDB_2019 (PATH_DATA)
struct PATH_DATA
{
    unsigned char cFlags;        // 00
};

// src: PC_PDB_2019 (BGSCameraPath, 88 bytes)
class BGSCameraPath : public TESForm
{
public:
    BGSCameraPath* GetChildAt(unsigned int auiIndex) const
    {
        BGSCameraPath* pChild = 0;
        if (pChildPaths)
            pChild = dynamic_cast<BGSCameraPath*>(pChildPaths->GetFormAt(auiIndex));
        return pChild;
    }

    void InsertChildAtIndex(unsigned int aiIndex, BGSCameraPath* apNewChild);

    TESCondition Conditions;                 // 20
    BSSimpleList<BGSCameraShot*> ShotList;   // 28
    PATH_DATA data;                          // 38
    NiFormArray* pChildPaths;                // 40
    BGSCameraPath* pParentPath;              // 48
    BGSCameraPath* pPrevPath;                // 50
};

void BGSCameraPath::InsertChildAtIndex(unsigned int aiIndex, BGSCameraPath* apNewChild)
{
    if (!apNewChild)
        return;

    if (!pChildPaths)
        pChildPaths = new NiFormArray;

    if (aiIndex == -1)
        aiIndex = pChildPaths->GetSize() + 1;

    apNewChild->pParentPath = this;
    if (aiIndex)
        apNewChild->pPrevPath = GetChildAt(aiIndex - 1);
    else
        apNewChild->pPrevPath = 0;

    BGSCameraPath* pNext = GetChildAt(aiIndex);
    if (pNext)
        pNext->pPrevPath = apNewChild;

    pChildPaths->InsertFormAt(aiIndex, apNewChild);
}
}   // namespace f4m_1404a0750

// @f4 0x1404a0890
namespace f4m_1404a0890 {
struct ItemList;
struct Item;
struct Entry;

int FUN_1401e21a0(ItemList* list, Item* item);

struct ItemContainer
{
    uint8_t unk00[0x40];
    ItemList* items;  // 0x40

    int IndexOf(Item* item) const
    {
        int index = -1;
        if (items)
            index = FUN_1401e21a0(items, item);
        return index;
    }

    void FUN_1404a0750(int position, Entry* entry);
    void FUN_1404a0890(Item* after, Entry* entry);
};

// Inserts the entry just after the given item (at the front when there is none).
void ItemContainer::FUN_1404a0890(Item* after, Entry* entry)
{
    if (entry)
    {
        int position = 0;
        if (after)
        {
            position = IndexOf(after);
            if (position != -1)
                ++position;
        }
        FUN_1404a0750(position, entry);
    }
}
}   // namespace f4m_1404a0890

// @f4 0x1404a08f0
namespace f4m_1404a08f0 {
extern "C" void* FUN_1401e21e0(void* self, uint32_t index);
extern "C" void* FUN_142936c62(void* obj, void* typeInfo, void* srcType, void* targetType, int flags);
extern "C" void FUN_1401e2210(void* self);
extern "C" void* DAT_1436eb6c0;
extern "C" void* DAT_1436cb140;

struct Cls_1404a08f0 {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Array_1404a08f0 {
    uint8_t unk00[8];
    void** data;
    uint32_t capacity;
    uint32_t size;
    uint32_t unk18;
};

struct CameraPath_1404a08f0 {
    uint8_t unk00[0x50];
    void* unk50;
};

extern "C" void FUN_1404a08f0(Cls_1404a08f0* self, uint32_t index)
{
    void* arr = self->unk40;
    if (arr == nullptr) {
        return;
    }

    void* obj1 = FUN_1401e21e0(arr, index + 1);
    CameraPath_1404a08f0* path1 = static_cast<CameraPath_1404a08f0*>(
        FUN_142936c62(obj1, nullptr, &DAT_1436cb140, &DAT_1436eb6c0, 0));

    void* arr2 = self->unk40;
    void* obj2 = nullptr;
    void* path2raw = nullptr;
    if (arr2 != nullptr) {
        obj2 = FUN_1401e21e0(arr2, index - 1);
        path2raw = FUN_142936c62(obj2, nullptr, &DAT_1436cb140, &DAT_1436eb6c0, 0);
    }
    CameraPath_1404a08f0* path2 = static_cast<CameraPath_1404a08f0*>(path2raw);

    if (path1 != nullptr) {
        path1->unk50 = path2;
    }

    Array_1404a08f0* a = static_cast<Array_1404a08f0*>(self->unk40);
    if (index < a->size) {
        void* old = a->data[index];
        a->data[index] = nullptr;
        if (old != nullptr) {
            a->unk18--;
        }
        uint32_t newSize = a->size - 1;
        if (index == newSize) {
            a->size = newSize;
        }
    }

    FUN_1401e2210(self->unk40);
}
}   // namespace f4m_1404a08f0

// @f4 0x1404a09d0
namespace f4m_1404a09d0 {
uint64_t FUN_1401e21a0(uint64_t);
uint64_t FUN_1404a08f0(uint64_t, uint32_t);

void FUN_1404a09d0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
        if (!(value131 == 0)) {
            const uint64_t callResult221 = FUN_1401e21a0(value131);
            FUN_1404a08f0(arg1, static_cast<uint32_t>(callResult221));
        }
    }
}
}   // namespace f4m_1404a09d0

// @f4 0x1404a0a10
namespace f4m_1404a0a10 {
// src: reasoned name. True when the given camera path is this path or (recursively) one of the paths in its child
// list (+0x40; entries are TESForms cast to BGSCameraPath through RTTI).

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
};

class CameraPathList;
TESForm* FUN_1401e21e0(CameraPathList* list, uint32_t index);   // GetAt (null past the end)

class CameraPathList
{
public:
    char unk00[0x14];
    uint32_t count;   // 14
};

// src: RTTI (BGSCameraPath)
class BGSCameraPath : public TESForm
{
public:
    bool ContainsPath(BGSCameraPath* path);

    char unk08[0x40 - 0x08];
    CameraPathList* children;   // 40
};

bool BGSCameraPath::ContainsPath(BGSCameraPath* path)
{
    if (path) {
        if (path == this)
            return true;
        uint32_t count = 0;
        if (children)
            count = children->count;
        for (uint32_t i = 0; i < count; i++) {
            BGSCameraPath* child = children ? dynamic_cast<BGSCameraPath*>(FUN_1401e21e0(children, i)) : 0;
            if (child && child->ContainsPath(path))
                return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1404a0a10

// @f4 0x1404a0ae0
namespace f4m_1404a0ae0 {
class TESForm;
struct Parent_1404a0ae0;

// src: symbol map (?GetIndexForForm@NiFormArray@@QEAAHPEAVTESForm@@@Z)
class NiFormArray
{
public:
    int GetIndexForForm(TESForm* form);

    void* vptr;
    TESForm** data;     // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
    uint32_t used;      // 0x18
};

struct Parent_1404a0ae0
{
    char pad00[0x40];
    NiFormArray* array; // 0x40
};

class TESForm
{
public:
    char pad00[0x48];
    Parent_1404a0ae0* parent;   // 0x48
    void* link;                 // 0x50
};

extern void* DAT_1459d9850;
NiFormArray* FUN_1404a21e0(void* owner);
void FUN_1401e2210(NiFormArray* array);

void FUN_1404a0ae0(TESForm* form)
{
    NiFormArray* array;
    if (form->parent)
        array = form->parent->array;
    else
        array = FUN_1404a21e0(DAT_1459d9850);
    if (array)
    {
        uint32_t index = array->GetIndexForForm(form);
        if (index != (uint32_t)-1)
        {
            if (index < array->size)
            {
                TESForm* old = array->data[index];
                array->data[index] = 0;
                if (old)
                    --array->used;
                if (index == array->size - 1)
                    --array->size;
            }
            FUN_1401e2210(array);
            form->parent = 0;
            TESForm* entry = array->data[index];
            if (entry)
            {
                entry->link = form->link;
                form->link = 0;
            }
        }
    }
}
}   // namespace f4m_1404a0ae0

// @f4 0x1404a0ba0
namespace f4m_1404a0ba0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool) throw();

static void ensureMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}

template <class T> struct BSSimpleList {
  T item;
  BSSimpleList *next;
  BSSimpleList(T entry = 0) : item(entry), next(0) {}

  static void *operator new(size_t n) throw() {
    return FUN_141b0efd0(&DAT_1438cc980, n, 0, false);
  }
  BSSimpleList *nextNode() { return next; }
  bool atEnd() const { return !next && !item; }
};
struct Entry;
typedef BSSimpleList<Entry *> EntryList;
struct Collection {
  char recordState[0x28];
  EntryList entries;
};
void FUN_1404a0ba0(Collection *collection, Entry *item, Entry *after) {
  if (!item)
    return;
  if (!after) {
    EntryList *head = &collection->entries;
    if (head->item) {
      ensureMemoryManager();
      EntryList *displaced = new EntryList(head->item);
      displaced->next = head->next;
      head->next = displaced;
      head->item = item;
    } else {
      head->item = item;
    }
    return;
  }
  EntryList *first = &collection->entries;
  bool found = false;
  for (EntryList *node = first; node && !node->atEnd() && !found;
       node = node->next) {
    if (node->item == after) {
      found = true;
      if (EntryList *head = node->nextNode()) {
        if (head->item) {
          ensureMemoryManager();
          EntryList *displaced = new EntryList(head->item);
          displaced->next = head->next;
          head->next = displaced;
          head->item = item;
        } else {
          head->item = item;
        }
      } else {
        EntryList *tail = node;
        while (tail->next)
          tail = tail->nextNode();
        if (tail->item) {
          ensureMemoryManager();
          tail->next = new EntryList(item);
        } else
          tail->item = item;
      }
    }
  }
  if (!found) {
    EntryList *head = first;
    if (head->item) {
      ensureMemoryManager();
      EntryList *displaced = new EntryList(head->item);
      displaced->next = head->next;
      head->next = displaced;
      head->item = item;
    } else {
      head->item = item;
    }
  }
}
}   // namespace f4m_1404a0ba0

// @f4 0x1404a0ea0
namespace f4m_1404a0ea0 {
extern "C" bool FUN_14072af80(void* self, void* a, void* b);

struct Node_1404a0ea0 {
    void* unk00;
    Node_1404a0ea0* next;
};

extern "C" bool FUN_1404a0ea0(void* a, void* b, void* c, Node_1404a0ea0* node)
{
    if (node != nullptr) {
        do {
            if (node->next == nullptr && node->unk00 == nullptr) {
                break;
            }
            void* p = node->unk00;
            if (p != nullptr) {
                if (FUN_14072af80(static_cast<uint8_t*>(p) + 0xa0, b, c)) {
                    break;
                }
            }
            node = node->next;
        } while (node != nullptr);
    }
    if (node != nullptr && (node->next != nullptr || node->unk00 != nullptr)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1404a0ea0

// @f4 0x1404a0f40
namespace f4m_1404a0f40 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404a0f40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a0f40

// @f4 0x1404a0fd0
namespace f4m_1404a0fd0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404a0fd0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404a0fd0

// @f4 0x1404a0ff0
namespace f4m_1404a0ff0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404a0ff0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404a0ff0
