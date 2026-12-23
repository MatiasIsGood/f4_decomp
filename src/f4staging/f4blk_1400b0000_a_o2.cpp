// src/f4staging/f4blk_1400b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSimpleList.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1400ba1d0
namespace f4m_1400ba1d0 {
class TESForm;
class BGSKeyword;
class TESObjectREFR;

extern BGSKeyword* DAT_1458df790;
extern BGSKeyword* DAT_1458df6b0;

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
    void SaveVariableSizedValue(unsigned int auiValue);

    uint8_t pad00[0x18];
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint8_t Header[0x10];
    TESForm* pForm;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint8_t pad10[0x08];
};

template <class T, uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        T* pData;
        T InlineData[N];
    };

    T* Data() {
        return (uiCapacity & 0x80000000u) ? InlineData : pData;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return this->Data()[auiIndex];
    }
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        union {
            TESObjectREFR* pRef;
            uint32_t uiRefFormID;
        };
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

static inline uint32_t GetArraySize(const BSTSmallArray<ExtraLinkedRef::LinkedRef, 1>* apArray) {
    return apArray ? apArray->size : 0;
}

static inline bool IsTransientKeyword(BGSKeyword* apKeyword) {
    BGSKeyword* pKw1 = DAT_1458df790;
    BGSKeyword* pKw2 = DAT_1458df6b0;
    return (pKw1 && apKeyword == pKw1) || (pKw2 && apKeyword == pKw2);
}

// src: PC_PDB_2019 0x1400ba1d0
void ExtraLinkedRef::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    uint32_t uiCount = GetArraySize(&LinkedRefsA);
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (uint32_t i = 0; i < uiCount; ++i) {
        LinkedRef* pRef = &LinkedRefsA[i];
        apSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(pRef->pKeyword), 0);
        if (bTransientRefs || IsTransientKeyword(pRef->pKeyword)) {
            apSaveGameBuffer->SaveFormID(pRef->uiRefFormID, 0);
        } else {
            apSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(pRef->pRef), 0);
        }
    }
}
}   // namespace f4m_1400ba1d0

// @f4 0x1400ba2c0
namespace f4m_1400ba2c0 {
class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm {};
class TESObjectREFR : public TESForm {};

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& auiFormID);

    template <class T>
    bool LoadFormID(T*& arpForm) {
        unsigned int uiFormID = 0;
        bool bResult = LoadFormID(uiFormID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiFormID));
        return bResult;
    }
};

// Its fields are not used here.
class BGSLoadFormData {};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) {
        return static_cast<T*>(this->GetData())[index];
    }
    bool SetSize(unsigned int auiSize);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        TESObjectREFR* pReference;
    };

    static bool IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword);
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

// Keywords whose linked references are saved as plain form IDs (real names unknown).
extern BGSKeyword* DAT_1458df790;
extern BGSKeyword* DAT_1458df6b0;

inline bool ExtraLinkedRef::IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword) {
    const BGSKeyword* pFirst = DAT_1458df790;
    const BGSKeyword* pSecond = DAT_1458df6b0;
    return (pFirst && apKeyword == pFirst) || (pSecond && apKeyword == pSecond);
}

// src: PC_PDB_2019 0x1400ba2c0
void ExtraLinkedRef::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    LinkedRefsA.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i) {
        LinkedRef& kRef = LinkedRefsA[i];
        apLoadGameBuffer->LoadFormID(kRef.pKeyword);
        if (bTransientRefs || IsTransientLinkedRefKeyword(kRef.pKeyword)) {
            // Transient references are kept as their form ID until they are looked up.
            unsigned int uirefID = 0;
            apLoadGameBuffer->LoadFormID(uirefID);
            kRef.pReference = reinterpret_cast<TESObjectREFR*>(static_cast<uintptr_t>(uirefID));
        } else {
            apLoadGameBuffer->LoadFormID(kRef.pReference);
        }
    }
}
}   // namespace f4m_1400ba2c0

// @f4 0x1400ba410
namespace f4m_1400ba410 {
extern void* DAT_1458df790;
extern void* DAT_1458df6b0;

bool FUN_1400ba410(void* p) {
    void* a = DAT_1458df790;
    void* b = DAT_1458df6b0;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}
}   // namespace f4m_1400ba410

// @f4 0x1400ba440
namespace f4m_1400ba440 {
extern "C" {
void FUN_1400cf6b0(void* data);
bool FUN_1400cbf20(void* lhs, void* rhs);
}

// src: reasoned name
bool DifferInValueOrData(uint8_t* lhs, uint8_t* rhs)
{
    bool different = *reinterpret_cast<const uint32_t*>(lhs + 0x30) !=
                     *reinterpret_cast<const uint32_t*>(rhs + 0x30);
    if (!different) {
        uint8_t* lhsData = lhs + 0x18;
        FUN_1400cf6b0(lhsData);
        FUN_1400cf6b0(rhs + 0x18);
        different = !FUN_1400cbf20(lhsData, rhs + 0x18);
    }
    return different;
}
}   // namespace f4m_1400ba440

// @f4 0x1400ba4a0
namespace f4m_1400ba4a0 {
class TESForm;
struct Result;

class TESForm
{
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual Result* GetResult();  // slot 51
};

extern TESForm* DAT_1458df790;
extern TESForm* DAT_1458df6b0;

TESForm* FUN_140152c90(uint32_t formID);

// Entry naming its owner form and either the resolved result or the result's form ID.
struct ResultEntry
{
    TESForm* owner;
    union
    {
        Result* result;
        uint32_t resultFormID;
    };  // 0x08
};

struct ResultSource
{
    uint8_t unk00[0x38];
    bool loadedFromSave;  // 0x38

    Result* FUN_1400ba4a0(const ResultEntry* entry);
};

// The entry's result: stored directly unless loading from a save or owned by one of the two special forms,
// in which case it is looked up by form ID.
Result* ResultSource::FUN_1400ba4a0(const ResultEntry* entry)
{
    if (!loadedFromSave)
    {
        TESForm* first = DAT_1458df790;
        TESForm* owner = entry->owner;
        TESForm* second = DAT_1458df6b0;
        if (!(first && owner == first) && !(second && owner == second))
            return entry->result;
    }
    uint32_t formID = entry->resultFormID;
    if (formID)
    {
        TESForm* form = FUN_140152c90(formID);
        if (form)
            return form->GetResult();
    }
    return 0;
}
}   // namespace f4m_1400ba4a0

// @f4 0x1400ba5c0
namespace f4m_1400ba5c0 {
// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot)
                new (pSlot) T(aItem);
        }
        return uiIndex;
    }
};

enum CHUNK_ID {
    CHUNK_XPLK = 0x4B4C5058 // 'XPLK'
};

class BSFile;
class TESBitArrayFile;
class TESObjectCELL;

// Only the fields up to the chunk size are modelled.  src: PC_PDB_2019
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    uint64_t uiUnknown10; // the file map: meaning of its parts unknown here
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260]; // fixed-size path buffers in the real class
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    // m_currentform (FORM, 24 bytes): parts unknown
    uint32_t uiUnknown29C;
    uint32_t uiUnknown2A0;
    uint32_t uiUnknown2A4;
    uint32_t uiUnknown2A8;
    uint32_t uiUnknown2AC;
    uint32_t uiUnknown2B0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint16_t uiUnknown10; // meaning unknown
    uint8_t cType;
};

class ExtraPowerLinks : public BSExtraData {
public:
    struct Element {
        Element() : uiUnknown0(0), uiUnknown4(0) {}
        Element(const Element& aRhs) : uiUnknown0(aRhs.uiUnknown0), uiUnknown4(aRhs.uiUnknown4) {}
        uint32_t uiUnknown0; // meaning unknown
        uint32_t uiUnknown4; // meaning unknown
    };

    void Load(TESFile* apFile);

    BSTArray<Element, BSTArrayHeapAllocator> PowerLinksA;
};

// src: PC_PDB_2019 0x1400ba5c0
void ExtraPowerLinks::Load(TESFile* apFile)
{
    if (apFile->GetTESChunk() == CHUNK_XPLK) {
        Element element;
        if (apFile->m_actualChunkSize != 8)
            apFile->GetChunkData(&element, 4);
        else
            apFile->GetChunkData(&element, 8);
        PowerLinksA.Add(element);
    }
}
}   // namespace f4m_1400ba5c0

// @f4 0x1400ba670
namespace f4m_1400ba670 {
struct SaveBuffer;
void FUN_140d09c70(SaveBuffer* buffer, uint32_t count);
void FUN_140d09a20(SaveBuffer* buffer, uint32_t formID, uint32_t flags);
void FUN_140d0a110(SaveBuffer* buffer, uint32_t size);

struct SaveBuffer {
    __forceinline void WriteUInt32(uint32_t value) {
        uint32_t end = position + 4;
        if (end > capacity) {
            FUN_140d0a110(this, end);
        }
        *reinterpret_cast<uint32_t*>(data + position) = value;
        position = end;
    }

    uint64_t unk00;
    char* data;
    uint32_t capacity;
    uint32_t position;
};

struct FormCount {
    uint32_t formID;
    uint32_t count;
};

struct FormCountArray {
    FormCount* data;
    uint64_t unk08;
    uint32_t size;
};

struct FormCountOwner {
    void FUN_1400ba670(SaveBuffer* buffer);

    uint8_t unk00[0x18];
    FormCountArray counts;
};

// Saves every form/count pair.
void FormCountOwner::FUN_1400ba670(SaveBuffer* buffer) {
    FormCountArray* array = &counts;
    uint32_t total = array ? counts.size : 0;
    FUN_140d09c70(buffer, total);
    for (uint32_t i = 0; i < total; ++i) {
        FormCount* items = array->data;
        FUN_140d09a20(buffer, items[i].formID, 0);
        buffer->WriteUInt32(items[i].count);
    }
}
}   // namespace f4m_1400ba670

// @f4 0x1400ba920
namespace f4m_1400ba920 {
class TESObjectREFR;

// The engine's pointer handle.  src: PC_PDB_2019
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

// The typed pointer handle.  src: PC_PDB_2019
template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

// The activate data attached to a reference.  src: PC_PDB_2019
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;   // 0x00
    float fActivateDelay;   // 0x04
};

// The reference.  src: PC_PDB_2019
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Finds the activate data for the reference's handle.
// src: PC_PDB_2019 0x1400ba920
REF_ACTIVATE_DATA* GetActivateDataFromList(TESObjectREFR* apRef, BSSimpleList<REF_ACTIVATE_DATA*>* apList)
{
    if (apRef == NULL)
        return NULL;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = apRef->GetHandle();

    if (apList == NULL)
        return NULL;

    BSSimpleList<REF_ACTIVATE_DATA*>* node = apList;
    while (node && (node->m_pkNext || node->m_item))
    {
        REF_ACTIVATE_DATA* item = node->m_item;
        if (item->hActivateRef.m_handle.m_handle == href.m_handle.m_handle)
            return item;
        node = node->m_pkNext;
    }
    return NULL;
}
}   // namespace f4m_1400ba920

// @f4 0x1400ba980
namespace f4m_1400ba980 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Node_1400ba980
{
    void* first;                // 0x00
    Node_1400ba980* next;       // 0x08
};

struct PairTest
{
    void* first;                // 0x00
    Node_1400ba980* second;     // 0x08
};

bool PairTest_IsEmpty(PairTest* pair);
void FUN_1400b49c0(Node_1400ba980* node, void* a, void* b);

static void Free_1400ba980(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

void FUN_1400ba980(PairTest* pair)
{
    if (pair)
    {
        while (!PairTest_IsEmpty(pair))
        {
            Free_1400ba980(pair->first);
            Node_1400ba980* node = pair->second;
            if (node)
            {
                pair->second = node->next;
                pair->first = node->first;
                node->next = 0;
                FUN_1400b49c0(node, 0, 0);
                Free_1400ba980(node);
            }
            else
            {
                pair->first = 0;
            }
        }
    }
}
}   // namespace f4m_1400ba980

// @f4 0x1400baa70
namespace f4m_1400baa70 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI
class ExtraActivateRef : public BSExtraData
{
public:
    ExtraActivateRef();
    virtual ~ExtraActivateRef();

    bool flag;   // 18
    Field<void*> first;   // 20
    Field<void*> second;   // 28
};

ExtraActivateRef::ExtraActivateRef() : BSExtraData(0x52)
{
    flag = false;
}
}   // namespace f4m_1400baa70

// @f4 0x1400baaa0
namespace f4m_1400baaa0 {
extern "C" { void FUN_1400ba980(void* a); void FUN_1400aa700(void* a); }
class ExtraActivateRef { public: virtual void f() {} char pad[8]; };
class BSExtraData { public: virtual void g() {} char pad[8]; };
void FUN_1400baaa0(char* self)
{
    ((ExtraActivateRef*)self)->ExtraActivateRef::ExtraActivateRef();
    FUN_1400ba980(self + 0x20);
    FUN_1400aa700(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400baaa0

// @f4 0x1400bac70
namespace f4m_1400bac70 {
// 4-byte typed reference handle, a plain bit pattern until resolved.
// src: PDB 1.10.155 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
struct RefHandle {
    unsigned int iBits;
};

// One entry of a reference's activate data: the handle of the activating
// reference and how long its activation stays delayed.
// src: PDB 1.10.155 REF_ACTIVATE_DATA
struct ActivateRefData {
    RefHandle hActivateRef;
    float fActivateDelay;
};

// Intrusive singly linked list cell used by the extra-data list.
// src: PDB 1.10.155 BSSimpleList<REF_ACTIVATE_DATA *>
struct ActivateRefNode {
    ActivateRefData* m_item;
    ActivateRefNode* m_pkNext;
};

// Extra data holding the list of activating parents.
// src: PDB 1.10.155 ExtraActivateRef : BSExtraData
struct ExtraActivateRefData {
    unsigned char gap0[0x20];    // vtbl, BSExtraData::m_pkNext, cActivateFlags, padding
    ActivateRefNode ParentList;
};

struct TESObjectREFR; // src: PDB 1.10.155

void FUN_140411410(TESObjectREFR* apRef, RefHandle* ahHandleOut);

// ExtraActivateRef::GetData // src: PDB 1.10.155
ActivateRefData* FUN_1400bac70(ExtraActivateRefData* apActivateRef, TESObjectREFR* apRef)
{
    if (apRef != nullptr)
    {
        RefHandle handle;
        FUN_140411410(apRef, &handle);

        ActivateRefNode* node = &apActivateRef->ParentList;
        if (node != nullptr)
        {
            ActivateRefNode* next;
            do
            {
                next = node->m_pkNext;
                if (next == nullptr && node->m_item == nullptr)
                    break;
                ActivateRefData* item = node->m_item;
                if (item->hActivateRef.iBits == handle.iBits)
                    return item;
                node = next;
            } while (next != nullptr);
        }
    }
    return nullptr;
}
}   // namespace f4m_1400bac70

// @f4 0x1400bace0
namespace f4m_1400bace0 {
// Finds the activation data a reference has in an activate-ref extra data: the reference's handle is compared with
// the handle of each entry of the parent list. No reference, or no matching entry, gives null.
// Names from the PDB (src: PDB 1.10.155): ExtraActivateRef with GetData, cActivateFlags and ParentList,
// REF_ACTIVATE_DATA with hActivateRef and fActivateDelay, BSSimpleList with m_item, m_pkNext, GetItem, GetNext and
// IsEmpty, TESObjectREFR::GetHandle (in a comment), the pointer handle types with iBits and operator==; class names
// also from RTTI. The types are private stand-ins until include/ has them.

// src: PDB 1.10.155 (member and comparison)
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& other) const { return iBits == other.iBits; }

    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: RTTI
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140411410();   // TESObjectREFR::GetHandle (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (members)
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR> hActivateRef;
    float                          fActivateDelay;
};

// src: PDB 1.10.155 (members and methods)
template <class T>
class BSSimpleList
{
public:
    const T& GetItem() const { return m_item; }
    BSSimpleList* GetNext() const { return m_pkNext; }
    bool IsEmpty() const { return !m_pkNext && !m_item; }

    T             m_item;
    BSSimpleList* m_pkNext;
};

// src: RTTI
class BSExtraData
{
public:
    virtual ~BSExtraData();

    uint8_t unknown008[0x10];
};

// src: RTTI; members from PDB 1.10.155
class ExtraActivateRef : public BSExtraData
{
public:
    const REF_ACTIVATE_DATA* GetData(TESObjectREFR* ref) const;

    uint8_t                         cActivateFlags;   // 18
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;      // 20
};

const REF_ACTIVATE_DATA* ExtraActivateRef::GetData(TESObjectREFR* ref) const
{
    if (ref)
    {
        BSPointerHandle<TESObjectREFR> handle = ref->FUN_140411410();
        for (const BSSimpleList<REF_ACTIVATE_DATA*>* node = &ParentList; node && !node->IsEmpty(); node = node->GetNext())
        {
            REF_ACTIVATE_DATA* data = node->GetItem();
            if (data->hActivateRef == handle)
                return data;
        }
    }
    return 0;
}
}   // namespace f4m_1400bace0

// @f4 0x1400baee0
namespace f4m_1400baee0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraActivateRefChildren : BSExtraData { void* m18; void* m20; W<unsigned int> m28; ExtraActivateRefChildren(); virtual ~ExtraActivateRefChildren(); };
ExtraActivateRefChildren::ExtraActivateRefChildren() : BSExtraData(0x53), m18(0), m20(0), m28(0) {}
}   // namespace f4m_1400baee0

// @f4 0x1400baf10
namespace f4m_1400baf10 {
extern "C" { void FUN_1400ba980(void* a); void FUN_1400aa700(void* a); }
class ExtraActivateRefChildren { public: virtual void f() {} char pad[8]; };
class BSExtraData { public: virtual void g() {} char pad[8]; };
void FUN_1400baf10(char* self)
{
    ((ExtraActivateRefChildren*)self)->ExtraActivateRefChildren::ExtraActivateRefChildren();
    FUN_1400ba980(self + 0x18);
    FUN_1400aa700(self + 0x18);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400baf10
