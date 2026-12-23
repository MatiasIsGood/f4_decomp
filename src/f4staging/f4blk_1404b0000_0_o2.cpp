// src/f4staging/f4blk_1404b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1404b0130
namespace f4m_1404b0130 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_1404b0130(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1404b0130

// @f4 0x1404b01a0
namespace f4m_1404b01a0 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_1404b01a0(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1404b01a0

// @f4 0x1404b0210
namespace f4m_1404b0210 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1404b0210 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1404b0210() throw() {}
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void FUN_140152130(void* form) throw();

class BGSListForm : public TESForm_FUN_140151e30
{
public:
    BGSListForm();
    virtual ~BGSListForm();

    BSTArray_1404b0210<void*> ArrayOfForms;     // 0x20
    void* pScriptAddedTempFormA;                // 0x38
    uint32_t iScriptAddedFormCount;             // 0x40
};

// src: PC_PDB_2019 0x1404b0210
BGSListForm::BGSListForm()
{
    FUN_140152130(this);
    iScriptAddedFormCount = 0;
    pScriptAddedTempFormA = 0;
    formType = 0x5e;
}
}   // namespace f4m_1404b0210

// @f4 0x1404b02d0
namespace f4m_1404b02d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1404b02d0
{
    explicit ScopedMemoryContext_1404b02d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1404b02d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0f2e0(void* manager, void* p, bool aligned) throw();
void FUN_141b10fc0(void* base) throw();
void FUN_141b11250(void* allocator) throw();

class UIntArray_1404b02d0
{
public:
    ~UIntArray_1404b02d0() throw()
    {
        FUN_141b10fc0(&base);
        FUN_141b11250(&alloc);
    }

    void Clear() throw()
    {
        if (alloc.data)
        {
            alloc.Deallocate();
            base.size = 0;
        }
    }

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void ClearData();

    char pad08[0x20 - 8];
};

class BGSListForm : public TESForm
{
public:
    virtual void ClearData();

    UIntArray_1404b02d0 ArrayOfForms;           // 0x20
    UIntArray_1404b02d0* pScriptAddedTempFormA; // 0x38
    uint32_t iScriptAddedFormCount;             // 0x40
};

// src: PC_PDB_2019 0x1404b02d0
void BGSListForm::ClearData()
{
    ScopedMemoryContext_1404b02d0 scope(0x62);
    ArrayOfForms.Clear();
    UIntArray_1404b02d0* temp = pScriptAddedTempFormA;
    iScriptAddedFormCount = 0;
    if (temp)
    {
        temp->Clear();
        delete temp;
    }
    pScriptAddedTempFormA = 0;
}
}   // namespace f4m_1404b02d0

// @f4 0x1404b0650
namespace f4m_1404b0650 {
// src: modding community (TESForm layout)
class TESForm {
public:
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);
    void SetInitialized(bool initialized);
    bool IsInitialized() { return (formFlags >> 3) & 1; }

protected:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: PC_PDB_2019 (iterator type)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : element(0) {}
    BSTArrayIterator(T* element) : element(element) {}

    template <class Array>
    BSTArrayIterator(Array& array, unsigned int endIndex)
    {
        if (!endIndex)
            element = 0;
        else
            element = array.GetData() + endIndex;
    }

    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return element != other.element; }
    T& operator*() const { return *element; }
    void operator++() { ++element; }

    T* element;
};

// src: PC_PDB_2019 0x1404b0650 (array type and allocator)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};

// src: PC_PDB_2019 0x1404b0650
class BGSListForm : public TESForm {
public:
    virtual void InitItemImpl();

private:
    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

// src: PC_PDB_2019 (scoped memory context)
class AutoMemContext {
public:
    explicit AutoMemContext(unsigned int context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    void Restore()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x1404b0650
void BGSListForm::InitItemImpl()
{
    unsigned int formID;
    AutoMemContext memoryContext(98);

    if (!IsInitialized()) {
        typedef BSTArrayIterator<TESForm*> FormIterator;
        FormIterator form(ArrayOfForms.size == 0 ? 0 : ArrayOfForms.GetData());
        FormIterator* current = &form;
        while (current && *current != FormIterator(ArrayOfForms, ArrayOfForms.size)) {
            formID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(*form));
            AddCompileIndex(formID, GetFile(-1));
            TESForm* resolvedForm = GetFormByNumericID(formID);
            if (resolvedForm) {
                *form = resolvedForm;
                ++form;
            } else {
                TESForm** items = ArrayOfForms.GetData();
                const unsigned int count = ArrayOfForms.size;
                const unsigned int index = static_cast<unsigned int>(form.element - items);
                if (count == 1) {
                    if (items) {
                        ArrayOfForms.size = 0;
                        form.element = 0;
                        continue;
                    }
                } else {
                    ArrayOfForms.MoveItems(items, index, index + 1, count - index - 1, sizeof(TESForm*));
                    --ArrayOfForms.size;
                }
                if (!ArrayOfForms.size) {
                    form.element = 0;
                    continue;
                }
                form.element = ArrayOfForms.GetData() + index;
            }
        }
        SetInitialized(true);
    }
    memoryContext.Restore();
}
}   // namespace f4m_1404b0650

// @f4 0x1404b07c0
namespace f4m_1404b07c0 {
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    int Find(const T& item, unsigned int start = 0) const {
        int found = -1;
        for (unsigned int index = start; index < this->size && found == -1; ++index) {
            if (static_cast<T*>(this->data)[index] == item) {
                found = index;
            }
        }
        return found;
    }
};

class BGSListForm : public TESForm {
public:
    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<unsigned int>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;

    int GetItemIndex(const TESForm* apForm) const;
};

// src: PC_PDB_2019 0x1404b07c0
int BGSListForm::GetItemIndex(const TESForm* apForm) const {
    unsigned int scriptCount = 0;
    int found = -1;
    int ret = -1;
    if (pScriptAddedTempFormA && apForm) {
        scriptCount = pScriptAddedTempFormA->size;
        const unsigned int formID = apForm->iFormID;
        found = pScriptAddedTempFormA->Find(formID);
    }
    if (found != -1) {
        ret = found;
    } else {
        TESForm* form = const_cast<TESForm*>(apForm);
        found = ArrayOfForms.Find(form);
        if (found != -1) {
            ret = found + scriptCount;
        }
    }
    return ret;
}
}   // namespace f4m_1404b07c0

// @f4 0x1404b0880
namespace f4m_1404b0880 {
struct TESForm;

extern TESForm* FUN_140152c90(uint32_t formID);

template <class T>
struct SimpleArray {
    uint32_t size() const { return base.size; }
    T operator[](uint32_t index) const { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The form list the target walks: its own form array, plus a pointer to the
// array of form IDs that scripts added later.
struct FormList {
    uint8_t header[0x20];
    SimpleArray<TESForm*> forms;
    SimpleArray<uint32_t>* addedIDs;
};

TESForm* FUN_1404b0880(FormList* list, uint32_t index)
{
    TESForm* form = 0;
    uint32_t count = 0;
    if (list->addedIDs) {
        count = list->addedIDs->size();
        if (index < count) {
            form = FUN_140152c90((*list->addedIDs)[index]);
            if (form)
                return form;
        }
    }
    index -= count;
    if (index < list->forms.size())
        form = list->forms[index];
    return form;
}
}   // namespace f4m_1404b0880

// @f4 0x1404b08e0
namespace f4m_1404b08e0 {
struct TESForm;

extern TESForm* FUN_140152c90(uint32_t formID);

template <class T>
struct SimpleArray {
    uint32_t size() const { return base.size; }
    T operator[](uint32_t index) const { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The form list the target walks: its own form array, plus a pointer to the
// array of form IDs that scripts added later.
struct FormList {
    uint8_t header[0x20];
    SimpleArray<TESForm*> forms;
    SimpleArray<uint32_t>* addedIDs;
};

TESForm* FUN_1404b08e0(FormList* list, uint32_t index)
{
    TESForm* form = 0;
    uint32_t count = 0;
    if (list->addedIDs) {
        count = list->addedIDs->size();
        if (index < count) {
            form = FUN_140152c90((*list->addedIDs)[index]);
            if (form)
                return form;
        }
    }
    index -= count;
    if (index < list->forms.size())
        form = list->forms[index];
    return form;
}
}   // namespace f4m_1404b08e0

// @f4 0x1404b0940
namespace f4m_1404b0940 {
// FUN_1404b0940: entry a_index of the pointer array at +0x20, or null when a_index is not below the count at +0x30.
// src: reasoned (name unknown)
struct Object_1404b0940 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void**   data;  // 20
    uint32_t capacity;  // 28
    uint32_t unk2C;  // 2C
    uint32_t count;  // 30

    void* FUN_1404b0940(uint32_t a_index);
};

void* Object_1404b0940::FUN_1404b0940(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_1404b0940

// @f4 0x1404b0960
namespace f4m_1404b0960 {
// BGSListForm::ContainsOnlyType
// src: PDB 1.10.155 0x1404b0960

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;   // +0x1a
};

// The form list's array of TESForm*: the engine's heap allocator block followed by its element count.
struct FormArray {
    bool empty() const { return base.size == 0; }
    TESForm** begin() const { return base.size == 0 ? 0 : static_cast<TESForm**>(allocator.data); }
    TESForm** end() const { return base.size == 0 ? 0 : static_cast<TESForm**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;   // data +0x00, capacity +0x08
    BSTArrayBase base;                 // size +0x10
};

class BGSListForm {
public:
    bool ContainsOnlyType(uint32_t type) const;

    uint8_t unk00[0x20];
    FormArray forms;                   // +0x20
};

bool BGSListForm::ContainsOnlyType(uint32_t type) const
{
    bool result = !forms.empty();
    for (TESForm* form : forms) {
        result = form->formType == type;
        if (!result)
            break;
    }
    return result;
}
}   // namespace f4m_1404b0960

// @f4 0x1404b09c0
namespace f4m_1404b09c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404b09c0 {
    uint8_t unknown0[48];
    int value;
};

// Reads the value through argument 1.
int FUN_1404b09c0(Owner_1404b09c0* p) { return p->value; }
}   // namespace f4m_1404b09c0

// @f4 0x1404b0c70
namespace f4m_1404b0c70 {
// src: PC_PDB_2019 0x1404b0c70 (BGSListForm::RemoveScriptAddedForm, Shared/TESForms/Gameplay/BGSListForm.cpp)

// src: RTTI / CommonLibF4 (TESForm vtable: slot 13 AddChange)
class TESForm
{
public:
	virtual ~TESForm();
	virtual void VirtualSlot01();
	virtual void VirtualSlot02();
	virtual void VirtualSlot03();
	virtual void VirtualSlot04();
	virtual void VirtualSlot05();
	virtual void VirtualSlot06();
	virtual void VirtualSlot07();
	virtual void VirtualSlot08();
	virtual void VirtualSlot09();
	virtual void VirtualSlot10();
	virtual void VirtualSlot11();
	virtual void VirtualSlot12();
	virtual bool AddChange(uint32_t auiChangeFlags);

	uint32_t GetFormID() const { return iFormID; }

	void* pSourceFiles;      // 08
	uint32_t iFormFlags;     // 10
	uint32_t iFormID;        // 14
	uint16_t sInGameFormFlags; // 18
	uint8_t cFormType;       // 1A
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t Find(const T& arItem, uint32_t auiStart = 0) const
	{
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = auiStart; i < this->size && uiIndex == (uint32_t)-1; ++i)
		{
			if (((T*)this->data)[i] == arItem)
				uiIndex = i;
		}
		return uiIndex;
	}

	void RemoveFast(uint32_t auiIndex, uint32_t auiCount);
};

class BGSListForm : public TESForm
{
public:
	enum
	{
		CHANGE_FORM_LIST_ADDED_FORM = 0x80000000,
	};

	void RemoveScriptAddedForm(TESForm* apAddedForm);

	BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;            // 20
	BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;  // 38
	uint32_t iScriptAddedFormCount;                                    // 40
};

void BGSListForm::RemoveScriptAddedForm(TESForm* apAddedForm)
{
	if (apAddedForm && iScriptAddedFormCount > 0)
	{
		uint32_t uiIndex;
		if (pScriptAddedTempFormA && (uiIndex = pScriptAddedTempFormA->Find(apAddedForm->GetFormID())) != (uint32_t)-1)
		{
			pScriptAddedTempFormA->RemoveFast(uiIndex, 1);
		}
		else
		{
			uiIndex = ArrayOfForms.Find(apAddedForm, ArrayOfForms.size - iScriptAddedFormCount);
			if (uiIndex == (uint32_t)-1)
				return;
			ArrayOfForms.RemoveFast(uiIndex, 1);
		}
		--iScriptAddedFormCount;
		AddChange(CHANGE_FORM_LIST_ADDED_FORM);
	}
}
}   // namespace f4m_1404b0c70

// @f4 0x1404b0d50
namespace f4m_1404b0d50 {
// addr: 0x1404b0d50
// src: public symbol (BGSListForm::SaveGame), PC_PDB_2019 0x1404b0d50

struct TESForm_1404b0d50;

#pragma pack(push, 1)
struct BGSSaveFormBuffer_1404b0d50
{
    void* vtbl;                     // 0x00
    uint8_t* Buffer;                // 0x08
    uint32_t iBufferSize;           // 0x10
    uint32_t iBufferPosition;       // 0x14
    char pad18[3];
    uint32_t flags;                 // 0x1b
};
#pragma pack(pop)

template <class T>
struct BSTArray_1404b0d50 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSListForm_1404b0d50
{
    char pad00[0x20];
    BSTArray_1404b0d50<TESForm_1404b0d50*> ArrayOfForms;        // 0x20
    BSTArray_1404b0d50<uint32_t>* pScriptAddedTempFormA;        // 0x38
    uint32_t iScriptAddedFormCount;                             // 0x40
};

void FUN_140152a00(BGSListForm_1404b0d50* form, BGSSaveFormBuffer_1404b0d50* apSaveGameBuffer);
void FUN_140d0a110(BGSSaveFormBuffer_1404b0d50* buffer, uint32_t aiNewSize);
void FUN_140d09a20(BGSSaveFormBuffer_1404b0d50* buffer, uint32_t aiFormID, uint32_t aiMetaData);
void FUN_140d09aa0(BGSSaveFormBuffer_1404b0d50* buffer, const TESForm_1404b0d50* apForm, uint32_t aiMetaData);

void FUN_1404b0d50(BGSListForm_1404b0d50* form, BGSSaveFormBuffer_1404b0d50* apSaveGameBuffer)
{
    FUN_140152a00(form, apSaveGameBuffer);
    if (apSaveGameBuffer->flags & 0x80000000)
    {
        uint32_t value = form->iScriptAddedFormCount;
        uint32_t newPosition = apSaveGameBuffer->iBufferPosition + sizeof(uint32_t);
        if (newPosition > apSaveGameBuffer->iBufferSize)
            FUN_140d0a110(apSaveGameBuffer, newPosition);
        memcpy(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition, &value, sizeof(uint32_t));
        apSaveGameBuffer->iBufferPosition = newPosition;
        uint32_t remaining = form->iScriptAddedFormCount;
        if (form->pScriptAddedTempFormA)
        {
            BSTArray_1404b0d50<uint32_t>* temp = form->pScriptAddedTempFormA;
            BSTArrayBase* base = temp;
            uint32_t count = base->size;
            uint32_t* it = 0;
            if (temp->size)
                it = (uint32_t*)temp->data;
            uint32_t* end = 0;
            uint32_t n = temp->size;
            if (n)
                end = &((uint32_t*)temp->data)[n];
            for (; it != end; ++it)
                FUN_140d09a20(apSaveGameBuffer, *it, 0);
            remaining -= count;
        }
        for (uint32_t i = form->ArrayOfForms.size - remaining; i < form->ArrayOfForms.size; ++i)
            FUN_140d09aa0(apSaveGameBuffer, ((TESForm_1404b0d50**)form->ArrayOfForms.data)[i], 0);
    }
}
}   // namespace f4m_1404b0d50

// @f4 0x1404b0e40
namespace f4m_1404b0e40 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

// The change flags of a saved form.  src: PC_PDB_2019 BGSChangeFlags
struct BGSChangeFlags {
    uint32_t iFlags;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer, f4decomp_symbols.json (BGSLoadGameBuffer methods)
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();

    bool LoadFormID(uint32_t& auiFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);

    void* BufferData;
    void* BufferHeap;
    uint32_t BufferCapacity;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class TESForm;

// What is known about the form being read.  src: PC_PDB_2019 BGSLoadFormData
struct BGSLoadFormData {
    uint32_t iFormID;
    uint32_t uiDataSize;
    uint32_t uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    uint16_t usFlags;
    uint8_t FormInfo;
    uint8_t cVersion;
};

// The save game data of one form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

// The base of every form.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (TESForm methods)
class TESForm {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void* Unk198();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    bool IsCreated() const;

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404b0e40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<unsigned int> on the heap allocator.
struct Unknown1404b0e40IdArray {
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    Unknown1404b0e40IdArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    void Add(const uint32_t& item)
    {
        Unknown1404b0e40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<TESForm*> on the heap allocator.
struct Unknown1404b0e40FormArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void RemoveAllScriptAddedForms();
    void AddScriptAddedForm(TESForm* apForm);

    Unknown1404b0e40FormArray ArrayOfForms;
    Unknown1404b0e40IdArray* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

// Reads the forms scripts added to the list; forms that cannot be resolved yet are kept by id.
// src: PC_PDB_2019 0x1404b0e40
void BGSListForm::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->iChangeFlags.iFlags & 0x80000000) {
        if (iScriptAddedFormCount) {
            RemoveAllScriptAddedForms();
        }
        uint32_t iscriptAddedFormCount = 0;
        apLoadGameBuffer->LoadDataEndian(&iscriptAddedFormCount, 4, 4);
        for (uint32_t i = 0; i < iscriptAddedFormCount; ++i) {
            uint32_t uiformID = 0;
            apLoadGameBuffer->LoadFormID(uiformID);
            TESForm* form = TESForm::GetFormByNumericID(uiformID);
            if (form && !form->Unk198() && !form->IsCreated()) {
                AddScriptAddedForm(form);
            } else {
                if (!pScriptAddedTempFormA) {
                    pScriptAddedTempFormA = new Unknown1404b0e40IdArray;
                }
                pScriptAddedTempFormA->Add(uiformID);
                ++iScriptAddedFormCount;
            }
        }
    }
}
}   // namespace f4m_1404b0e40

// @f4 0x1404b0ff0
namespace f4m_1404b0ff0 {
// Reverts the form list as any form; when the added-form change is reverted, the forms added in game are cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140152bb0(BGSLoadFormBuffer* buffer);   // TESForm's Revert (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSListForm); the change type after CommonLibF4 TESForms.h
class BGSListForm : public TESForm
{
public:
    enum
    {
        kFormListAddedForm = 1u << 31   // CHANGE_TYPE
    };

    void FUN_1404b0ff0(BGSLoadFormBuffer* buffer);   // Revert
    void FUN_1404b09d0();   // clears the forms added in game
};

void BGSListForm::FUN_1404b0ff0(BGSLoadFormBuffer* buffer)
{
    TESForm::FUN_140152bb0(buffer);
    if (buffer->revertedChangeFlags & kFormListAddedForm)
        FUN_1404b09d0();
}
}   // namespace f4m_1404b0ff0
