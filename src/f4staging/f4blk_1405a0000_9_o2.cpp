// src/f4staging/f4blk_1405a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1405a90d0
namespace f4m_1405a90d0 {
// src: PC_PDB_2019 0x1405a90d0
// Verifies the parent-chain bookkeeping and every child idle of an idle form.

class TESForm {
public:
    virtual ~TESForm() {}
};

class NiFormArray;

class TESIdleForm : public TESForm {
public:
    bool CheckParents(NiFormArray* apParentArray);

private:
    unsigned char pad_[0x28];
    NiFormArray* pChildIdles;      // +0x30
    TESIdleForm* pParentIdle;      // +0x38
    TESIdleForm* pPrevIdle;        // +0x40
};

class NiFormArray {
public:
    int GetIndexForForm(TESForm* apForm);   // FUN_1401e21a0

    void** vptr_;
    void* data_;
    unsigned char pad_[4];
    int count_;           // +0x14
};

extern "C" void FUN_1401e2210(void* array);

inline void DebugName(void* object, char* buffer, unsigned int size)
{{
    void** table = *(void***)object;
    ((void (*)(void*, char*, unsigned int))table[0x1a])(object, buffer, size);
}}



bool TESIdleForm::CheckParents(NiFormArray* apParentArray)
{
    if (!apParentArray)
        return false;

    char tempstring[0x200];
    bool succeeded = true;

    if (pParentIdle && pParentIdle->pChildIdles != apParentArray) {
        DebugName(this, tempstring, 0x200);
        succeeded = false;
    }

    unsigned int index = apParentArray->GetIndexForForm(this);
    if (index == -1) {
        DebugName(this, tempstring, 0x200);
        succeeded = false;
    }

    if (pPrevIdle) {
        if (index != 0) {
            TESForm** forms = (TESForm**)apParentArray->data_;
            if (forms[index - 1] == pPrevIdle)
                goto afterPrev;
        }
        DebugName(this, tempstring, 0x200);
        TESForm** forms = (TESForm**)apParentArray->data_;
        pPrevIdle = (TESIdleForm*)forms[index - 1];
        succeeded = false;
    }
afterPrev:
    if (pChildIdles) {
        FUN_1401e2210(pChildIdles);
        unsigned int uiCount = pChildIdles->count_; size_t n = 0; if (uiCount) n = uiCount;
        if (uiCount) {
            int off = 0;
            do {
                TESForm* form = *(TESForm**)((unsigned char*)pChildIdles->data_ + off);
                TESIdleForm* child = dynamic_cast<TESIdleForm*>(form);
                if (child) {
                    if (!child->CheckParents(pChildIdles)) succeeded = false;
                }
                off += 8;
            } while (--n);
        }
    }
    return succeeded;
}
}   // namespace f4m_1405a90d0

// @f4 0x1405a9290
namespace f4m_1405a9290 {
extern "C" {
    int32_t FUN_141b42170(void* param_rcx);
}

extern "C" bool FUN_1405a9290(void* param_rcx)
{
    void* target = (void*)((uintptr_t)param_rcx + 0x50);
    int32_t result = FUN_141b42170(target);

    return (result != 0);
}
}   // namespace f4m_1405a9290

// @f4 0x1405a92b0
namespace f4m_1405a92b0 {
struct ConditionalNode;
struct EvaluationContext;
struct ConditionList
{
    void* first;
    uint16_t conditionFlags;
    uint8_t selectionFlags;

    bool FUN_14072afe0(const EvaluationContext& context) const;

    bool UsesSelection() const { return (selectionFlags & 8) ? true : false; }
    bool IsContainerOnly() const { return (selectionFlags & 2) ? true : false; }
};

struct NameReference
{
    uint32_t FUN_141b42170() const;
};

struct SelectedNode
{
    const ConditionalNode* node;
    const void* selection;

    bool Matches(const ConditionalNode* candidate) const
    {
        return node == candidate;
    }
};

struct SelectionIterator
{
    const SelectedNode* entry;
    explicit SelectionIterator(const SelectedNode* pointer) : entry(pointer) {}

    SelectedNode operator*() const { return *entry; }
    void operator++() { ++entry; }
    bool operator!=(const SelectionIterator& other) const { return entry != other.entry; }
};

struct SelectedNodes
{
    uint32_t capacityAndFlags;
    union
    {
        SelectedNode* allocated;
        SelectedNode inlineEntry;
    };
    uint32_t count;

    const SelectedNode* Data() const
    {
        return capacityAndFlags & 0x80000000u ? &inlineEntry : allocated;
    }

    SelectionIterator Begin() const
    {
        const SelectedNode* address;
        if (count == 0)
            address = 0;
        else
            address = Data();
        return SelectionIterator(address);
    }

    SelectionIterator End() const
    {
        const SelectedNode* address;
        if (count == 0)
            address = 0;
        else
            address = Data() + count;
        return SelectionIterator(address);
    }

};

struct ConditionalNode
{
    uint8_t header[0x10];
    uint32_t flags;
    uint32_t nodeState;
    void* parent;
    ConditionList conditions;
    void* children;
    void* childState[3];
    NameReference name;

    bool IsDisabled() const { return (flags & (1u << 5)) ? true : false; }

    ConditionalNode* FUN_1405a93b0(const EvaluationContext& context, const SelectedNodes* selected);
    ConditionalNode* FUN_1405a92b0(const EvaluationContext& context, const SelectedNodes* selected);
};

ConditionalNode* ConditionalNode::FUN_1405a92b0(const EvaluationContext& context, const SelectedNodes* selected)
{
    ConditionalNode* result = 0;
    if (!IsDisabled() && conditions.FUN_14072afe0(context))
    {
        if (name.FUN_141b42170() || conditions.UsesSelection() || conditions.IsContainerOnly())
        {
            bool contains = false;
            if (selected)
            {
                for (SelectionIterator current = selected->Begin(), end = selected->End();
                    current != end; ++current)
                {
                    SelectedNode entry = *current;
                    contains = entry.Matches(this);
                    if (contains)
                        break;
                }
            }
            if (!contains)
                result = this;
        }
        if (!conditions.IsContainerOnly())
        {
            ConditionalNode* child = FUN_1405a93b0(context, selected);
            if (child)
                result = child;
        }
    }
    return result;
}
}   // namespace f4m_1405a92b0

// @f4 0x1405a93b0
namespace f4m_1405a93b0 {
extern "C" void* FUN_1401e21e0(void* self, uint32_t index);
extern "C" void* FUN_1405a92b0(void* self, void* a, void* b);

struct Cls_1405a93b0 {
    uint8_t unk00[0x30];
    void* unk30;
};

struct Cls_1405a93b0_30 {
    uint8_t unk00[0x14];
    uint32_t count;
};

extern "C" void* FUN_1405a93b0(Cls_1405a93b0* self, void* a, void* b)
{
    void* result = nullptr;
    void* p = self->unk30;
    if (p != nullptr) {
        uint32_t count = static_cast<Cls_1405a93b0_30*>(p)->count;
        if (count != 0) {
            uint32_t i = 0;
            do {
                void* q = self->unk30;
                if (q != nullptr) {
                    void* r = FUN_1401e21e0(q, i);
                    if (r != nullptr) {
                        result = FUN_1405a92b0(r, a, b);
                        if (result != nullptr) {
                            break;
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
    return result;
}
}   // namespace f4m_1405a93b0

// @f4 0x1405a9450
namespace f4m_1405a9450 {
// src: PC_PDB_2019 0x1405a9450

class TESObjectREFR;
class NiFormArray;

class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef) const;

private:
    uint32_t m_unk00;
    uint32_t m_unk04;
};

struct IDLE_DATA
{
    uint32_t m_unk00;
    uint32_t m_unk04;
};

class TESForm
{
public:
    virtual void Unk00();

private:
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class TESIdleForm : public TESForm
{
public:
    bool CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abRecurseUp) const;

private:
    TESCondition Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
};
bool TESIdleForm::CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abRecurseUp) const
{
    if (Conditions.IsTrue(apActionRef, apTargetRef))
    {
        if (abRecurseUp && pParentIdle)
        {
            bool bResult = pParentIdle->CheckConditions(apActionRef, apTargetRef, abRecurseUp);
            return bResult;
        }

        return true;
    }

    return false;
}
}   // namespace f4m_1405a9450

// @f4 0x1405a94c0
namespace f4m_1405a94c0 {
struct Obj {
    char m_pad_0x0[0x30];
    char* m_value;
};

int FUN_1405a94c0(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x14) : 0; }
}   // namespace f4m_1405a94c0

// @f4 0x1405a94e0
namespace f4m_1405a94e0 {
struct FUN_1405a94e0_Object;
uint32_t FUN_1401e21e0(FUN_1405a94e0_Object* object);

// Reasoned: FUN_1401e21e0 of the object at 0x30, or 0.
struct FUN_1405a94e0_Owner
{
    uint32_t FUN_1405a94e0() const;

    uint8_t         unk00[0x30];
    FUN_1405a94e0_Object* object; // 0x30
};

uint32_t FUN_1405a94e0_Owner::FUN_1405a94e0() const
{
    return object ? FUN_1401e21e0(object) : 0;
}
}   // namespace f4m_1405a94e0

// @f4 0x1405a9500
namespace f4m_1405a9500 {
struct FUN_1405a9500_Object;
uint32_t FUN_1401e21e0(FUN_1405a9500_Object* object);

// Reasoned: FUN_1401e21e0 of the object at 0x30, or 0.
struct FUN_1405a9500_Owner
{
    uint32_t FUN_1405a9500() const;

    uint8_t         unk00[0x30];
    FUN_1405a9500_Object* object; // 0x30
};

uint32_t FUN_1405a9500_Owner::FUN_1405a9500() const
{
    return object ? FUN_1401e21e0(object) : 0;
}
}   // namespace f4m_1405a9500

// @f4 0x1405a9520
namespace f4m_1405a9520 {
struct FUN_1405a9520_Object;
int32_t FUN_1401e21a0(FUN_1405a9520_Object* object);

// Reasoned: FUN_1401e21a0 of the object at 0x30, or -1.
struct FUN_1405a9520_Owner
{
    int32_t FUN_1405a9520() const;

    uint8_t               unk00[0x30];
    FUN_1405a9520_Object* object; // 0x30
};

int32_t FUN_1405a9520_Owner::FUN_1405a9520() const
{
    return object ? FUN_1401e21a0(object) : -1;
}
}   // namespace f4m_1405a9520

// @f4 0x1405a9540
namespace f4m_1405a9540 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class NiFormArray {
public:
    NiFormArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) {
        m_uiMaxSize = uiMaxSize;
        m_uiGrowBy = uiGrowBy;
        m_uiSize = 0;
        m_uiESize = 0;
        m_pBase = nullptr;
    }
    virtual ~NiFormArray();

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);

    unsigned int GetSize() const { return m_uiSize; }
    TESForm* GetFormAt(unsigned int auiIndex) const;
    void InsertFormAt(unsigned int auiIndex, TESForm* apForm);

    TESForm** m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class TESIdleForm : public TESForm {
public:
    void InsertChildAtIndex(unsigned int aiIndex, TESIdleForm* apNewChild);

    TESIdleForm* GetChildIdle(unsigned int auiIndex) const {
        return pChildIdles ? static_cast<TESIdleForm*>(pChildIdles->GetFormAt(auiIndex)) : nullptr;
    }

    void* Conditions;              // +0x20, TESCondition
    void* data;                    // +0x28, IDLE_DATA
    NiFormArray* pChildIdles;      // +0x30
    TESIdleForm* pParentIdle;      // +0x38
    TESIdleForm* pPrevIdle;        // +0x40
};

// src: PC_PDB_2019 0x1405a9540
void TESIdleForm::InsertChildAtIndex(unsigned int aiIndex, TESIdleForm* apNewChild)
{
    if (apNewChild) {
        if (!pChildIdles) {
            pChildIdles = new NiFormArray;
        }
        if (aiIndex == static_cast<unsigned int>(-1)) {
            aiIndex = pChildIdles->GetSize() + 1;
        }
        apNewChild->pParentIdle = this;
        apNewChild->pPrevIdle = aiIndex ? GetChildIdle(aiIndex - 1) : nullptr;
        TESIdleForm* pNextIdle = GetChildIdle(aiIndex);
        if (pNextIdle) {
            pNextIdle->pPrevIdle = apNewChild;
        }
        pChildIdles->InsertFormAt(aiIndex, apNewChild);
    }
}
}   // namespace f4m_1405a9540

// @f4 0x1405a9640
namespace f4m_1405a9640 {
class TESForm
{
public:
    virtual void v0();
    char pad08[0x20 - 8];
};

class NiFormArray
{
public:
    int GetIndexForForm(TESForm* apForm);
};

class TESIdleForm : public TESForm
{
public:
    void InsertChildAfterIdle(TESIdleForm* apPrevIdle, TESIdleForm* apNewChild);
    int GetChildIndex(TESIdleForm* apIdle) { int r = -1; if (pChildIdles) r = pChildIdles->GetIndexForForm(apIdle); return r; }
    void InsertChildAtIndex(uint32_t auiIndex, TESIdleForm* apChild);

    char pad20[0x30 - 0x20];
    NiFormArray* pChildIdles;       // 0x30
};

// src: PC_PDB_2019 0x1405a9640
void TESIdleForm::InsertChildAfterIdle(TESIdleForm* apPrevIdle, TESIdleForm* apNewChild)
{
    if (apNewChild)
    {
        uint32_t index = 0;
        if (apPrevIdle)
        {
            int found = -1;
            if (pChildIdles)
                found = pChildIdles->GetIndexForForm(apPrevIdle);
            index = found;
            if (found != -1)
                index = found + 1;
        }
        InsertChildAtIndex(index, apNewChild);
    }
}
}   // namespace f4m_1405a9640

// @f4 0x1405a96a0
namespace f4m_1405a96a0 {
uint64_t FUN_1401e21e0(uint64_t, uint64_t);
void FUN_1401e2210(uint64_t);

void FUN_1405a96a0(int64_t argument1,uint32_t argument2)

{
  int64_t value1;
  uint32_t value2;
  int64_t value3;
  uint64_t value4;
  
  if (*(int64_t *)(argument1 + 0x30) != 0) {
    value3 = FUN_1401e21e0((uint64_t)(*(int64_t *)(argument1 + 0x30)),(uint64_t)(argument2 + 1));
    value4 = 0;
    if (*(int64_t *)(argument1 + 0x30) != 0) {
      value4 = FUN_1401e21e0((uint64_t)(*(int64_t *)(argument1 + 0x30)),(uint64_t)(argument2 - 1));
    }
    if (value3 != 0) {
      *(uint64_t *)(value3 + 0x40) = value4;
    }
    value3 = *(int64_t *)(argument1 + 0x30);
    if (argument2 < *(uint32_t *)(value3 + 0x14)) {
      value1 = *(int64_t *)(*(int64_t *)(value3 + 8) + (uint64_t)argument2 * 8);
      *(uint64_t *)(*(int64_t *)(value3 + 8) + (uint64_t)argument2 * 8) = 0;
      if (value1 != 0) {
        *(int *)(value3 + 0x18) = *(int *)(value3 + 0x18) + -1;
      }
      value2 = *(int *)(value3 + 0x14) - 1;
      if (argument2 == value2) {
        *(uint32_t *)(value3 + 0x14) = value2;
      }
    }
    FUN_1401e2210((uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  }
  return;
}
}   // namespace f4m_1405a96a0

// @f4 0x1405a9740
namespace f4m_1405a9740 {
uint64_t FUN_1401e21a0(uint64_t);
uint64_t FUN_1405a96a0(uint64_t, uint32_t);

void FUN_1405a9740(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value131 == 0)) {
            const uint64_t callResult221 = FUN_1401e21a0(value131);
            FUN_1405a96a0(arg1, static_cast<uint32_t>(callResult221));
        }
    }
}
}   // namespace f4m_1405a9740

// @f4 0x1405a9780
namespace f4m_1405a9780 {
// Tells whether an idle is this idle or one of the idles below it in the idle tree.

class TESForm;

// An array of forms.  src: RTTI (NiFormArray)
class NiFormArray {
public:
    // src: PC_PDB_2019 (NiFormArray::GetFormAt)
    TESForm* GetFormAt(uint32_t index) const;
    uint32_t GetSize() const { return size; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t size;
};

class TESForm {
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm {
public:
    bool ContainsChild(TESIdleForm* idle);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiFormArray* childIdles;
};

// src: PC_PDB_2019 0x1405a9780
bool TESIdleForm::ContainsChild(TESIdleForm* idle)
{
    if (idle) {
        if (idle == this) {
            return true;
        }
        uint32_t count = 0;
        if (childIdles) {
            count = childIdles->GetSize();
        }
        for (uint32_t i = 0; i < count; ++i) {
            if (childIdles) {
                TESIdleForm* child = static_cast<TESIdleForm*>(childIdles->GetFormAt(i));
                if (child && child->ContainsChild(idle)) {
                    return true;
                }
            }
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1405a9780

// @f4 0x1405a9820
namespace f4m_1405a9820 {
struct A9820Object;

// A table of object slots: the slots, the used length and the number of filled slots.
struct A9820Table {
    void* unk00;                  // 00
    A9820Object** slots;          // 08
    uint32_t unk10;               // 10
    uint32_t length;              // 14
    uint32_t filled;              // 18
};

// What an object is filed under: the table at +0x30.
struct A9820Holder {
    char unk00[0x30];             // 00
    A9820Table* table;            // 30
};

// An object kept in a slot table.
struct A9820Object {
    char unk00[0x2A];             // 00
    uint8_t flags;                // 2A (bit 0: filed in the manager's table)
    char unk2B[0x0D];             // 2B
    A9820Holder* holder;          // 38
    void* link;                   // 40
};

extern void* DAT_1458d0aa0;  // the object manager

A9820Table* FUN_1405aaf80(void* manager, A9820Object* object);   // the manager's table for an object
uint32_t FUN_1401e21a0(A9820Table* table, A9820Object* object);  // the object's slot, or -1
void FUN_1401e2210(A9820Table* table);                           // compacts the table
void FUN_1405aafb0(void* manager, A9820Object* object);          // drops an unfiled object

// Empties a slot (shortening the table when it is the last one) and compacts the table.
__forceinline void A9820Remove(A9820Table* table, uint32_t index)
{
    if (index < table->length) {
        A9820Object* old = table->slots[index];
        table->slots[index] = NULL;
        if (old) {
            --table->filled;
        }
        const uint32_t last = table->length - 1;
        if (index == last) {
            table->length = last;
        }
    }
    FUN_1401e2210(table);
}

// src: reasoned name (unfiles an object; the real name is not known yet).
// Takes the object out of the table it is filed in: the manager's table (clearing its flag) or its holder's table
// (handing its link to whatever then sits in the slot); an object with neither is dropped by the manager.
void FUN_1405a9820(A9820Object* object)
{
    if (object->flags & 1) {
        A9820Table* table = FUN_1405aaf80(DAT_1458d0aa0, object);
        const uint32_t index = FUN_1401e21a0(table, object);
        if (index != 0xFFFFFFFF) {
            A9820Remove(table, index);
        }
        object->flags &= ~1;
        return;
    }
    A9820Holder* holder = object->holder;
    if (holder) {
        A9820Table* table = holder->table;
        const uint32_t index = FUN_1401e21a0(table, object);
        if (index != 0xFFFFFFFF) {
            A9820Remove(table, index);
            object->holder = NULL;
            A9820Object* next = table->slots[index];
            if (next) {
                next->link = object->link;
                object->link = NULL;
            }
        }
    } else {
        FUN_1405aafb0(DAT_1458d0aa0, object);
    }
}
}   // namespace f4m_1405a9820

// @f4 0x1405a9940
namespace f4m_1405a9940 {
extern char DAT_142c4bb83[];

namespace MemoryManager {
struct AutoScrapBuffer {
	char* buffer;
	AutoScrapBuffer(size_t size, size_t align) throw();
	~AutoScrapBuffer() throw();
};
}

class DynamicMemoryManagementPol;

template <typename T, int N, typename Policy>
struct BSStringT {
	char* pString;
	unsigned short len;
	unsigned short cap;
	bool Set(const char* str, size_t n) throw();
};

struct TESIdleForm {
	char pad[0x58];
	BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
	virtual bool SetFormEditorID(const char* apEditorID);
};

// src: PC_PDB_2019 0x1405a9940
bool TESIdleForm::SetFormEditorID(const char* apEditorID)
{
	size_t size = strlen(apEditorID) + 1;
	MemoryManager::AutoScrapBuffer scrap(size, 8);
	char* pbuffer = scrap.buffer;
	strcpy_s(pbuffer, size, apEditorID);
	BSStringT<char, -1, DynamicMemoryManagementPol>* editorID = &cFormEditorID;
	const char* current = editorID->pString;
	if (!current)
		current = DAT_142c4bb83;
	if ((pbuffer && _stricmp(current, pbuffer) != 0) || (!pbuffer && editorID->pString)) {
		editorID->Set(pbuffer, 0);
		return true;
	}
	return false;
}
}   // namespace f4m_1405a9940

// @f4 0x1405a9a10
namespace f4m_1405a9a10 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405a9a10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a9a10

// @f4 0x1405a9aa0
namespace f4m_1405a9aa0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405a9aa0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a9aa0

// @f4 0x1405a9ac0
namespace f4m_1405a9ac0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405a9ac0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a9ac0

// @f4 0x1405a9b10
namespace f4m_1405a9b10 {
class TESForm;
class TESIdleForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESIdleForm, 81>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(81, this);
}
}   // namespace f4m_1405a9b10

// @f4 0x1405a9b60
namespace f4m_1405a9b60 {
class TESForm;
class TESIdleForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory()
{
    FUN_140151c30(81);
    FUN_140151af0(this);
}
}   // namespace f4m_1405a9b60

// @f4 0x1405a9bc0
namespace f4m_1405a9bc0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb9208[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESIdleForm; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESIdleForm(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb9208;
    FUN_140151c30(81);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a9bc0

// @f4 0x1405a9c30
namespace f4m_1405a9c30 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405a8410(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405a9c30(void* object, uint32_t flags)
{
    FUN_1405a8410(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a9c30

// @f4 0x1405a9c90
namespace f4m_1405a9c90 {
class MemoryManager;
class TESIdleForm;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESIdleForm* FUN_1405a83a0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESIdleForm, static_cast<ENUM_FORM_ID>(81)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESIdleForm* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESIdleForm* ConcreteFormFactory<TESIdleForm, static_cast<ENUM_FORM_ID>(81)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x70;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1405a83a0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1405a9c90

// @f4 0x1405a9ce0
namespace f4m_1405a9ce0 {
// src: PC_PDB_2019 0x1405a9ce0
// Returns the child-idle array, allocating a fresh NiFormArray when the cached pointer is null.

class MemoryManager {
public:
	void* Allocate(size_t aSize, unsigned int auiAlignment, bool abAligned);

protected:
	static void UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
	friend class NiFormArray;
};

extern MemoryManager g_1438cc980;
extern unsigned g_1438cce00;
extern void* g_142c8b600;

class NiFormArray {
public:
	void** __vftable;
	void* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;

	static void* operator new(size_t aSize) throw()
	{
		if (g_1438cce00 != 2) {
			MemoryManager::UpdateInitState(
				reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
		}
		return g_1438cc980.Allocate(aSize, 0, false);
	}

	static void operator delete(void*) throw() {}

	NiFormArray()
	{
		m_uiMaxSize = 0;
		m_uiSize = 0;
		m_uiESize = 0;
		m_pBase = 0;
		m_uiGrowBy = 1;
		__vftable = reinterpret_cast<void**>(&g_142c8b600);
	}
};

class TESForm {
public:
	char _pad[0x20];
};

class TESIdleForm : public TESForm {
public:
	char _pad20[0x10];
	NiFormArray* pChildIdles;

	NiFormArray* CreateChildArray();
};

NiFormArray* TESIdleForm::CreateChildArray()
{
	if (pChildIdles) {
		return pChildIdles;
	}
	return (pChildIdles = new NiFormArray);
}
}   // namespace f4m_1405a9ce0

// @f4 0x1405a9db0
namespace f4m_1405a9db0 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x60, or "" when there is none.
struct FUN_1405a9db0_Object
{
    const char* FUN_1405a9db0() const;

    uint8_t     unk00[0x60];
    const char* name; // 0x60
};

const char* FUN_1405a9db0_Object::FUN_1405a9db0() const
{
    return (uintptr_t)name >= 1 ? name : DAT_142c4bb83;
}
}   // namespace f4m_1405a9db0

// @f4 0x1405a9dd0
namespace f4m_1405a9dd0 {
// Reasoned: the name length (0x68), measured from the text (0x60) when not cached (0xffff).
struct FUN_1405a9dd0_Name
{
    size_t FUN_1405a9dd0() const;

    uint8_t     unk00[0x60];
    const char* text;   // 0x60
    uint16_t    length; // 0x68
};

size_t FUN_1405a9dd0_Name::FUN_1405a9dd0() const
{
    if (length == 0xffff)
        return strlen(text);
    return length;
}
}   // namespace f4m_1405a9dd0

// @f4 0x1405a9e00
namespace f4m_1405a9e00 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESIdleForm;

const ENUM_FORM_ID kIDLE = static_cast<ENUM_FORM_ID>(0x51);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESIdleForm, kIDLE>*)
{
    return kIDLE;
}
}   // namespace f4m_1405a9e00

// @f4 0x1405a9e10
namespace f4m_1405a9e10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a9e10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a9e10

// @f4 0x1405a9e20
namespace f4m_1405a9e20 {
struct Object_1405a9e20
{
    bool FUN_1405a9e20() const;

    uint8_t unk00[0x2A];
    uint8_t flags; // 0x2A
};

// Whether flag bit 0 is set.
bool Object_1405a9e20::FUN_1405a9e20() const
{
    return (flags & 1) != 0;
}
}   // namespace f4m_1405a9e20

// @f4 0x1405a9e30
namespace f4m_1405a9e30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_1405a9e30(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1405a9e30

// @f4 0x1405a9e40
namespace f4m_1405a9e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1405a9e40(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1405a9e40

// @f4 0x1405a9e50
namespace f4m_1405a9e50 {
struct Object_1405a9e50
{
    uint32_t FUN_1405a9e50() const;

    uint8_t unk00[0x2A];
    uint8_t unkBits : 1; // 0x2A
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_1405a9e50::FUN_1405a9e50() const
{
    return flag;
}
}   // namespace f4m_1405a9e50

// @f4 0x1405a9e60
namespace f4m_1405a9e60 {
// Reasoned: sets or clears flag bits in the byte at 0x2a.
struct FUN_1405a9e60_Object
{
    void FUN_1405a9e60(uint8_t mask, bool on);

    uint8_t unk00[0x2a];
    uint8_t flags; // 0x2a
};

void FUN_1405a9e60_Object::FUN_1405a9e60(uint8_t mask, bool on)
{
    if (on)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1405a9e60

// @f4 0x1405a9e70
namespace f4m_1405a9e70 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2AMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[42] |= 0x1;
    } else {
        fields[42] &= ~0x1;
    }
}
}   // namespace f4m_1405a9e70

// @f4 0x1405a9e80
namespace f4m_1405a9e80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void FUN_1405a9e80(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_1405a9e80

// @f4 0x1405a9e90
namespace f4m_1405a9e90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void FUN_1405a9e90(UnkObject* self, void* value) {
    self->unk40 = value;
}
}   // namespace f4m_1405a9e90

// @f4 0x1405a9ea0
namespace f4m_1405a9ea0 {
struct BSTSmallString_1405a9ea0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        const char* heapData;
        char inlineData[0x10];
    };
    uint32_t length;
};

const char** FUN_1405a9ea0(BSTSmallString_1405a9ea0* self, const char** out)
{
    if (self->length == 0) {
        *out = nullptr;
        return out;
    }

    if ((self->flags & 0x80000000u) != 0) {
        *out = self->inlineData;
    } else {
        *out = self->heapData;
    }
    return out;
}
}   // namespace f4m_1405a9ea0

// @f4 0x1405a9ed0
namespace f4m_1405a9ed0 {
struct Cls_1405a9ed0 {
    uint32_t flags;
    uint8_t unk04[4];
    void* data;
    uint8_t unk10[0x8];
    uint32_t size;
};

extern "C" void** FUN_1405a9ed0(Cls_1405a9ed0* self, void** result)
{
    uint32_t count = self->size;
    if (count == 0) {
        *result = nullptr;
        return result;
    }
    void* base;
    if (self->flags & 0x80000000U) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    *result = static_cast<uint8_t*>(base) + (static_cast<uint64_t>(count) << 4);
    return result;
}
}   // namespace f4m_1405a9ed0

// @f4 0x1405a9f10
namespace f4m_1405a9f10 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1405a9f10(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1405a9f10

// @f4 0x1405a9f30
namespace f4m_1405a9f30 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1405a9f30(void **item);
};

bool HolderStub::FUN_1405a9f30(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1405a9f30

// @f4 0x1405a9f70
namespace f4m_1405a9f70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1405a9f70(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1405a9f70

// @f4 0x1405a9f80
namespace f4m_1405a9f80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405a9f80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a9f80

// @f4 0x1405a9fd0
namespace f4m_1405a9fd0 {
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

bool FUN_1405a9fd0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a9fd0
