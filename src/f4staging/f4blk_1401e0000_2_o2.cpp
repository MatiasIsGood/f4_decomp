// src/f4staging/f4blk_1401e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401e20f0
namespace f4m_1401e20f0 {
// src: PC_PDB_2019 0x1401e20f0
// NiFormArray::InsertArrayAt

extern "C" __declspec(dllimport) void* __stdcall memmove(void* destination, const void* source, size_t count);

class TESForm;

template <class T>
class NiTMallocInterface {
};

template <class T, class Allocator>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;

    void Compact();
    void SetSize(unsigned int uiMaxSize);
};

class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> > {
public:
    void InsertArrayAt(unsigned int aiIndex, NiFormArray* apArray);
};

void NiFormArray::InsertArrayAt(unsigned int aiIndex, NiFormArray* apArray)
{
    Compact();
    apArray->Compact();
    unsigned int uiNewSize = m_uiSize + apArray->m_uiSize;
    if (m_uiMaxSize < uiNewSize)
        SetSize(m_uiGrowBy + uiNewSize);
    memmove(m_pBase + (aiIndex + apArray->m_uiSize), m_pBase + aiIndex, (size_t)(m_uiSize - aiIndex) * sizeof(TESForm*));
    m_uiSize += apArray->m_uiSize;
    m_uiESize = m_uiSize;
    memcpy(m_pBase + aiIndex, apArray->m_pBase, (size_t)apArray->m_uiSize * sizeof(TESForm*));
}
}   // namespace f4m_1401e20f0

// @f4 0x1401e21a0
namespace f4m_1401e21a0 {
class TESForm;

// A list of forms.  src: modding community (Buffout 4 PDB)
class NiFormArray {
public:
    int32_t GetIndexForForm(TESForm* form);

    void* vtable;  // src: reasoned
    TESForm** forms;  // src: reasoned
    uint32_t capacity;  // src: reasoned
    uint32_t count;  // src: reasoned
};

// The form's index, or -1.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int32_t NiFormArray::GetIndexForForm(TESForm* form)
{
    if (form && count) {
        for (uint32_t i = 0; i < count; ++i) {
            if (forms[i] == form) {
                return i;
            }
        }
    }
    return -1;
}
}   // namespace f4m_1401e21a0

// @f4 0x1401e21e0
namespace f4m_1401e21e0 {
struct Array
{
    uint8_t unknown000[8];
    uint64_t* items;
    uint32_t unknown010;
    uint32_t count;
};

uint64_t FUN_1401e21e0(Array* array, uint32_t index)
{
    if (index < array->count)
        return array->items[index];
    return 0;
}
}   // namespace f4m_1401e21e0

// @f4 0x1401e2200
namespace f4m_1401e2200 {
extern void* FUN_141b3d6c0(unsigned __int64 size);

// src: reasoned - allocates storage for a count of eight-byte elements.
void* AllocateEightByteElements(unsigned int count)
{
    return FUN_141b3d6c0(static_cast<unsigned __int64>(count) * 8);
}
}   // namespace f4m_1401e2200

// @f4 0x1401e2210
namespace f4m_1401e2210 {
// Gamebryo large array Compact: moves the non-null pointers to the front, then reallocates the storage to exactly
// the number of filled slots (or frees it when there are none).

void* FUN_141b3d6c0(size_t a_size);
void FUN_141b3d920(void* a_memory);

struct LargePtrArray1401e2210
{
	virtual void Unk00();

	void FUN_1401e2210();

	void** base;        // 08
	uint32_t maxSize;   // 10
	uint32_t size;      // 14
	uint32_t usedSize;  // 18
	uint32_t growBy;    // 1C
};

void LargePtrArray1401e2210::FUN_1401e2210()
{
	if (usedSize == size)
		return;

	if (usedSize) {
		for (uint32_t i = 0, j = 0; i < size; i++) {
			if (base[i] != 0) {
				if (base[j] != base[i])
					base[j] = base[i];
				j++;
			}
		}
	}

	void** saveBase = base;
	size = usedSize;
	maxSize = size;
	if (maxSize > 0) {
		base = static_cast<void**>(FUN_141b3d6c0(sizeof(void*) * maxSize));
		for (uint32_t i = 0; i < size; i++)
			base[i] = saveBase[i];
	} else {
		base = 0;
	}

	FUN_141b3d920(saveBase);
}
}   // namespace f4m_1401e2210

// @f4 0x1401e2380
namespace f4m_1401e2380 {
// FUN_1401e2380: NiTArray<T*>::SetAtGrow: grows the array (by the grow-by amount) when the
// index is beyond its capacity, then stores the element, keeping the highest-used size and
// the count of non-null elements up to date. Returns the index.

class PointerNiTArray
{
public:
    virtual void Unk_00();

    unsigned int FUN_1401e2380(unsigned int a_index, void* const& a_element);
    void FUN_1401e2400(unsigned int a_maxSize);

    void SetAt(unsigned int a_index, void* const& a_element)
    {
        if (a_index >= size) {
            size = a_index + 1;
            if (a_element) {
                ++used;
            }
        } else {
            if (a_element) {
                if (!base[a_index]) {
                    ++used;
                }
            } else {
                if (base[a_index]) {
                    --used;
                }
            }
        }
        base[a_index] = a_element;
    }

    void** base;
    unsigned int maxSize;
    unsigned int size;
    unsigned int used;
    unsigned int growBy;
};

unsigned int PointerNiTArray::FUN_1401e2380(unsigned int a_index, void* const& a_element)
{
    if (a_index >= maxSize) {
        FUN_1401e2400(a_index + growBy);
    }
    SetAt(a_index, a_element);
    return a_index;
}
}   // namespace f4m_1401e2380

// @f4 0x1401e2400
namespace f4m_1401e2400 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned int m10;
    unsigned int m14;
    int m18;
};

void* FUN_141b3d6c0(unsigned __int64, int);
void FUN_141b3d920(void*);

void FUN_1401e2400(Object* uiMaxSize, int apArg1)
{
    int cur;
    void* value2;
    void* value3;
    int cur2;
    int value5;
    int cur3;
    if (apArg1 != uiMaxSize->m10)
    {
        if ((unsigned int)apArg1 < uiMaxSize->m14)
        {
            cur = apArg1;
            do
            {
                if (((void**)uiMaxSize->m8)[(unsigned int)cur] != 0)
                {
                    value2 = uiMaxSize->m8;
                    ((void**)uiMaxSize->m8)[(unsigned int)cur] = 0;
                    --uiMaxSize->m18;
                }
                cur = cur + 1;
            } while (((unsigned int)(cur)) < uiMaxSize->m14);
            uiMaxSize->m14 = apArg1;
        }
        value3 = uiMaxSize->m8;
        uiMaxSize->m10 = apArg1;
        if (apArg1 != 0)
        {
            uiMaxSize->m8 = (FUN_141b3d6c0(((unsigned __int64)(unsigned int)apArg1) << 3, apArg1));
            cur2 = 0;
            if (uiMaxSize->m14 > 0)
            {
                do
                {
                    (*(void**)((uint8_t*)uiMaxSize->m8 + (((unsigned __int64)(unsigned int)cur2) * 8))) = (*(void**)((uint8_t*)value3 + (((unsigned __int64)(unsigned int)cur2) * 8)));
                    cur2 = cur2 + 1;
                } while (((unsigned int)(cur2)) < uiMaxSize->m14);
            }
            if (uiMaxSize->m14 >= uiMaxSize->m10)
            {
                goto L_b7;
            }
            value5 = uiMaxSize->m14;
            cur3 = value5;
            do
            {
                ((void**)uiMaxSize->m8)[(unsigned int)cur3] = 0;
                cur3 = cur3 + 1;
            } while (((unsigned int)(cur3)) < uiMaxSize->m10);
        }
        else
        {
            uiMaxSize->m8 = 0;
        }
        L_b7: ;
        FUN_141b3d920(value3);
    }
}
}   // namespace f4m_1401e2400

// @f4 0x1401e24d0
namespace f4m_1401e24d0 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned char u40;
	char pad41[0x3];
	unsigned __int64 u44;
	unsigned int u4c;
	unsigned int u50;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	unsigned char u6c;
};
#pragma pack(pop)

extern unsigned __int64 DAT_145c08fd8;

Object* FUN_1401e24d0(Object* apThis)
{
	unsigned __int64 v0 = DAT_145c08fd8;
	apThis->uc = 0x3f800000;
	apThis->u10 = 0xbf800000;
	apThis->u0 = v0;
	apThis->u14 = 0x40000000;
	apThis->u8 = 0;
	apThis->u44 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u6c = 0;
	apThis->u18 = 0x3f000000;
	apThis->u1c = 0x3f000000;
	apThis->u20 = 0x40a00000;
	apThis->u24 = 0x41700000;
	apThis->u28 = 0x3dcccccd;
	apThis->u2c = 0x3f19999a;
	apThis->u30 = 0x41b00000;
	apThis->u34 = 0xbdcccccd;
	apThis->u38 = 0x3f800000;
	apThis->u3c = 0x40a00000;
	apThis->u40 = 1;
	apThis->u4c = 0xbf800000;
	apThis->u50 = 0x3f800000;
	apThis->u54 = 0x40a00000;
	return apThis;
}
}   // namespace f4m_1401e24d0

// @f4 0x1401e2830
namespace f4m_1401e2830 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e2830(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e2830

// @f4 0x1401e2880
namespace f4m_1401e2880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e2880(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401e2880

// @f4 0x1401e28f0
namespace f4m_1401e28f0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1401e28f0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401e28f0

// @f4 0x1401e2950
namespace f4m_1401e2950 {
// FUN_1401e2950: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401e2950;

class Checker_1401e2950 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401e2950* a_item);  // 20
};

struct Callback_1401e2950 {
    bool*              result;   // 00
    Checker_1401e2950* checker;  // 08

    uint32_t FUN_1401e2950(void* a_key, Item_1401e2950* a_item);
};

uint32_t Callback_1401e2950::FUN_1401e2950(void* a_key, Item_1401e2950* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401e2950

// @f4 0x1401e2990
namespace f4m_1401e2990 {
extern char* DAT_1458de8b0;

char* FUN_1401e2990()
{
	char* pObject = DAT_1458de8b0;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2990

// @f4 0x1401e29b0
namespace f4m_1401e29b0 {
extern char* DAT_1458de8e8;

char* FUN_1401e29b0()
{
	char* pObject = DAT_1458de8e8;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e29b0

// @f4 0x1401e29d0
namespace f4m_1401e29d0 {
extern char* DAT_1458de920;

char* FUN_1401e29d0()
{
	char* pObject = DAT_1458de920;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e29d0

// @f4 0x1401e29f0
namespace f4m_1401e29f0 {
extern char* DAT_1458de958;

char* FUN_1401e29f0()
{
	char* pObject = DAT_1458de958;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e29f0

// @f4 0x1401e2a10
namespace f4m_1401e2a10 {
extern char* DAT_1458de990;

char* FUN_1401e2a10()
{
	char* pObject = DAT_1458de990;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a10

// @f4 0x1401e2a30
namespace f4m_1401e2a30 {
extern char* DAT_1458de9c8;

char* FUN_1401e2a30()
{
	char* pObject = DAT_1458de9c8;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a30

// @f4 0x1401e2a50
namespace f4m_1401e2a50 {
extern char* DAT_1458dea00;

char* FUN_1401e2a50()
{
	char* pObject = DAT_1458dea00;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a50

// @f4 0x1401e2a70
namespace f4m_1401e2a70 {
extern char* DAT_1458dea38;

char* FUN_1401e2a70()
{
	char* pObject = DAT_1458dea38;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a70

// @f4 0x1401e2a90
namespace f4m_1401e2a90 {
struct Object1401e2a90 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

extern Object1401e2a90* DAT_1458dea70;

// Returns the global object when it is of type 4, otherwise nothing.
Object1401e2a90* FUN_1401e2a90()
{
    Object1401e2a90* object = DAT_1458dea70;
    if (object && object->type == 4)
        return object;
    return nullptr;
}
}   // namespace f4m_1401e2a90

// @f4 0x1401e2ab0
namespace f4m_1401e2ab0 {
extern char* DAT_1458deaa8;

char* FUN_1401e2ab0()
{
	char* pForm = DAT_1458deaa8;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2ab0

// @f4 0x1401e2ad0
namespace f4m_1401e2ad0 {
extern char* DAT_1458deae0;

char* FUN_1401e2ad0()
{
	char* pForm = DAT_1458deae0;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2ad0

// @f4 0x1401e2af0
namespace f4m_1401e2af0 {
extern char* DAT_1458deb18;

char* FUN_1401e2af0()
{
	char* pForm = DAT_1458deb18;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2af0

// @f4 0x1401e2b10
namespace f4m_1401e2b10 {
extern char* DAT_1458deb50;

char* FUN_1401e2b10()
{
	char* pForm = DAT_1458deb50;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b10

// @f4 0x1401e2b30
namespace f4m_1401e2b30 {
extern char* DAT_1458deb88;

char* FUN_1401e2b30()
{
	char* pForm = DAT_1458deb88;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b30

// @f4 0x1401e2b50
namespace f4m_1401e2b50 {
extern char* DAT_1458debc0;

char* FUN_1401e2b50()
{
	char* pForm = DAT_1458debc0;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b50

// @f4 0x1401e2b70
namespace f4m_1401e2b70 {
extern char* DAT_1458debf8;

char* FUN_1401e2b70()
{
	char* pForm = DAT_1458debf8;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b70

// @f4 0x1401e2b90
namespace f4m_1401e2b90 {
extern char* DAT_1458dec30;

char* FUN_1401e2b90()
{
	char* pForm = DAT_1458dec30;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b90

// @f4 0x1401e2bb0
namespace f4m_1401e2bb0 {
extern char* DAT_1458dec68;

char* FUN_1401e2bb0()
{
	char* pForm = DAT_1458dec68;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2bb0

// @f4 0x1401e2bd0
namespace f4m_1401e2bd0 {
extern char* DAT_1458deca0;

char* FUN_1401e2bd0()
{
	char* pForm = DAT_1458deca0;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2bd0

// @f4 0x1401e2bf0
namespace f4m_1401e2bf0 {
extern char* DAT_1458decd8;

char* FUN_1401e2bf0()
{
	char* pForm = DAT_1458decd8;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2bf0

// @f4 0x1401e2c10
namespace f4m_1401e2c10 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 17)
class TESRace;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458ded10;

namespace PowerArmor {

// The default object's form when it is a TESRace, else null.  src: modding community (Buffout 4 PDB)
TESRace* GetPowerArmorRace()
{
    TESForm* form = DAT_1458ded10;
    if (form && form->formType == 17) {
        return reinterpret_cast<TESRace*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c10

// @f4 0x1401e2c30
namespace f4m_1401e2c30 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 34)
class TESObjectLIGH;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dedf0;

namespace PowerArmor {

// The default object's form when it is a TESObjectLIGH, else null.  src: modding community (Buffout 4 PDB)
TESObjectLIGH* GetPipboyLightOverride()
{
    TESForm* form = DAT_1458dedf0;
    if (form && form->formType == 34) {
        return reinterpret_cast<TESObjectLIGH*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c30

// @f4 0x1401e2c50
namespace f4m_1401e2c50 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 29)
class TESObjectARMO;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458ded48;

namespace PowerArmor {

// The default object's form when it is a TESObjectARMO, else null.  src: modding community (Buffout 4 PDB)
TESObjectARMO* GetDefaultFrame()
{
    TESForm* form = DAT_1458ded48;
    if (form && form->formType == 29) {
        return reinterpret_cast<TESObjectARMO*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c50

// @f4 0x1401e2c70
namespace f4m_1401e2c70 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 42)
class TESFurniture;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458ded80;

namespace PowerArmor {

// The default object's form when it is a TESFurniture, else null.  src: modding community (Buffout 4 PDB)
TESFurniture* GetDefaultFrameFurniture()
{
    TESForm* form = DAT_1458ded80;
    if (form && form->formType == 42) {
        return reinterpret_cast<TESFurniture*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c70

// @f4 0x1401e2c90
namespace f4m_1401e2c90 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 98)
class ActorValueInfo;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dedb8;

namespace PowerArmor {

// The default object's form when it is a ActorValueInfo, else null.  src: modding community (Buffout 4 PDB)
ActorValueInfo* GetBatteryDamageRateValue()
{
    TESForm* form = DAT_1458dedb8;
    if (form && form->formType == 98) {
        return reinterpret_cast<ActorValueInfo*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c90

// @f4 0x1401e2cb0
namespace f4m_1401e2cb0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 83)
class TESCombatStyle;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dee28;

namespace PowerArmor {

// The default object's form when it is a TESCombatStyle, else null.  src: modding community (Buffout 4 PDB)
TESCombatStyle* GetCombatStyle()
{
    TESForm* form = DAT_1458dee28;
    if (form && form->formType == 83) {
        return reinterpret_cast<TESCombatStyle*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2cb0

// @f4 0x1401e2cd0
namespace f4m_1401e2cd0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 44)
class TESAmmo;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dee60;

namespace PowerArmor {

// The default object's form when it is a TESAmmo, else null.  src: modding community (Buffout 4 PDB)
TESAmmo* GetDefaultBatteryObject()
{
    TESForm* form = DAT_1458dee60;
    if (form && form->formType == 44) {
        return reinterpret_cast<TESAmmo*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2cd0

// @f4 0x1401e2cf0
namespace f4m_1401e2cf0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 152)
class BGSSoundCategorySnapshot;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dee98;

namespace PowerArmor {

// The default object's form when it is a BGSSoundCategorySnapshot, else null.  src: modding community (Buffout 4 PDB)
BGSSoundCategorySnapshot* GetInteriorSoundCategorySnapshot()
{
    TESForm* form = DAT_1458dee98;
    if (form && form->formType == 152) {
        return reinterpret_cast<BGSSoundCategorySnapshot*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2cf0

// @f4 0x1401e2d10
namespace f4m_1401e2d10 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 95)
class BGSPerk;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458deed0;

namespace PowerArmor {

// The default object's form when it is a BGSPerk, else null.  src: modding community (Buffout 4 PDB)
BGSPerk* GetFusionCoreLaunchPerk()
{
    TESForm* form = DAT_1458deed0;
    if (form && form->formType == 95) {
        return reinterpret_cast<BGSPerk*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2d10

// @f4 0x1401e2d30
namespace f4m_1401e2d30 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 43)
class TESObjectWEAP;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458def08;

namespace PowerArmor {

// The default object's form when it is a TESObjectWEAP, else null.  src: modding community (Buffout 4 PDB)
TESObjectWEAP* GetFusionCoreLaunchWeapon()
{
    TESForm* form = DAT_1458def08;
    if (form && form->formType == 43) {
        return reinterpret_cast<TESObjectWEAP*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2d30

// @f4 0x1401e2d50
namespace f4m_1401e2d50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1401e2d50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401e2d50

// @f4 0x1401e2d60
namespace f4m_1401e2d60 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e2d60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e2d60

// @f4 0x1401e2de0
namespace f4m_1401e2de0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e2de0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e2de0

// @f4 0x1401e2e70
namespace f4m_1401e2e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e2e70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e2e70

// @f4 0x1401e2ec0
namespace f4m_1401e2ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e2ec0(ManagedObject* const& object)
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
}   // namespace f4m_1401e2ec0

// @f4 0x1401e2f40
namespace f4m_1401e2f40 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401e2f40(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e2f40

// @f4 0x1401e2f60
namespace f4m_1401e2f60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401e2f60(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e2f60
