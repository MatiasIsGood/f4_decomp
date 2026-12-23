// src/f4staging/f4blk_142560000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14256c130
namespace f4m_14256c130 {
extern bool FUN_141b10d50(BSTArrayBase& self, const BSTArrayBase::IAllocatorFunctor& functor, unsigned int aiReserveSize, unsigned int aiItemSize);

extern const void* const DAT_142c4a948[];

struct BSTArrayAllocatorFunctor_14256c130
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    BSTArrayAllocatorFunctor_14256c130(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~BSTArrayAllocatorFunctor_14256c130()
    {
        vtable = DAT_142c4a948;
    }
};

class BSTArrayIntHeapAllocatorReserve : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool InitialReserve(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x14256c130
bool BSTArrayIntHeapAllocatorReserve::InitialReserve(unsigned int aiReserveSize)
{
    BSTArrayAllocatorFunctor_14256c130 functor(this);
    return FUN_141b10d50(*(BSTArrayBase*)((uint8_t*)this + 0x10), *(const BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 4u);
}
}   // namespace f4m_14256c130

// @f4 0x14256c180
namespace f4m_14256c180 {
// bool BSTArray<int,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x14256c180
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor_14256c180
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor_14256c180(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor_14256c180() { functor.allocator = 0; }
};

struct Array_14256c180
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool FUN_14256c180(uint32_t allocSize);
};

bool Array_14256c180::FUN_14256c180(uint32_t allocSize)
{
    Functor_14256c180 f(&allocator);
    return FUN_141b10f40(&base, f.functor, allocator.capacity, allocSize, 4);
}
}   // namespace f4m_14256c180

// @f4 0x14256c1d0
namespace f4m_14256c1d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_14256c1d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_14256c1d0(Source_14256c1d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_14256c1d0

// @f4 0x14256c1f0
namespace f4m_14256c1f0 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* FUN_14256c1f0(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_14256c1f0

// @f4 0x14256c220
namespace f4m_14256c220 {
// src: PC_PDB_2019 0x14256c220 (BSPlatform::BSLegalDocument::BSLegalDocument, BSPlatform/BSLegalDocument.cpp)
// Default legal document: no id (-1), type 5 (unset), empty name/type/URL strings and no body.

extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol: the characters live on the heap)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) { Set(DAT_142c4bb83); }
    ~BSStringT();

    bool Set(const T* apString, size_t auiLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0A
};

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BSLegalDocument)
    class BSLegalDocument
    {
    public:
        // src: PC_PDB_2019 (BSPlatform::BSLegalDocument::DocumentType); 5 is the "no type yet" value
        enum DocumentType
        {
            DT_NONE = 5
        };

        BSLegalDocument();

        int iDocumentId;                                                    // 00
        DocumentType eType;                                                 // 04
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;     // 08
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;     // 18
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;      // 28
        std::unique_ptr<char[]> upBody;                                     // 38
    };

    BSLegalDocument::BSLegalDocument() : iDocumentId(-1), eType(DT_NONE)
    {
    }
}
}   // namespace f4m_14256c220

// @f4 0x14256c2b0
namespace f4m_14256c2b0 {
namespace bnet
{
    class LegalDocument;
}

class DynamicMemoryManagementPol;

template <typename T, int Size, typename Policy>
class BSStringT
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* string, size_t length);

    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;
};

// The owning pointer of the document's body.
struct BodyPtr
{
    BodyPtr() : m_data(nullptr) {}
    ~BodyPtr();

    char* m_data;
};

namespace BSPlatform
{
    class BSLegalDocument
    {
    public:
        enum DocumentType
        {
            kDocType_Unknown = 5
        };

        BSLegalDocument(const bnet::LegalDocument& arLegalDocument);
        void SetDocument(const bnet::LegalDocument& arLegalDocument);

        int iDocumentId;
        DocumentType eType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
        BodyPtr upBody;
    };
}

extern const char DAT_142c4bb83;

template <typename T, int Size, typename Policy>
BSStringT<T, Size, Policy>::BSStringT()
{
    m_data = 0;
    *(uint32_t*)&m_dataLen = 0;
    Set(&DAT_142c4bb83, 0);
}

// src: PC_PDB_2019 0x14256c2b0
BSPlatform::BSLegalDocument::BSLegalDocument(const bnet::LegalDocument& arLegalDocument)
    : iDocumentId(-1),
      eType(kDocType_Unknown),
      sInternalName(),
      sInternalType(),
      sInternalURL(),
      upBody()
{
    SetDocument(arLegalDocument);
}
}   // namespace f4m_14256c2b0

// @f4 0x14256c360
namespace f4m_14256c360 {
// src: PC_PDB_2019 0x14256c360
extern const char DAT_142c4bb83[];

struct BSStringT;
void FUN_140044040(BSStringT* apThis, const char* apText, size_t auiLen);
void FUN_14004dead(BSStringT* apThis);

struct BSStringT {
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT(const BSStringT& arOther) : pString(0), sLen(0), sMaxLen(0) {
        FUN_140044040(this, arOther.pString ? arOther.pString : DAT_142c4bb83, 0);
    }
    ~BSStringT() { FUN_14004dead(this); }
};

// The owning pointer of the document's body.
struct BodyPtr {
    char* pText;

    BodyPtr() : pText(0) {}
    ~BodyPtr();
    void Reset(char* apNew) {
        if (apNew != pText) {
            ::operator delete[](pText);
            pText = apNew;
        }
    }
};

namespace BSPlatform {
class BSLegalDocument {
public:
    BSLegalDocument(const BSLegalDocument& rhs);
    int iDocumentId;
    int eType;
    BSStringT sInternalName;
    BSStringT sInternalType;
    BSStringT sInternalURL;
    BodyPtr upBody;
};
}

BSPlatform::BSLegalDocument::BSLegalDocument(const BSLegalDocument& rhs)
    : iDocumentId(rhs.iDocumentId), eType(rhs.eType), sInternalName(rhs.sInternalName),
      sInternalType(rhs.sInternalType), sInternalURL(rhs.sInternalURL), upBody()
{
    if (rhs.upBody.pText && rhs.upBody.pText[0]) {
        size_t uiSize = strlen(rhs.upBody.pText) + 1;
        char* pNew = (char*)::operator new[](uiSize);
        upBody.Reset(pNew);
        strcpy_s(upBody.pText, uiSize, rhs.upBody.pText);
    }
}
}   // namespace f4m_14256c360

// @f4 0x14256c470
namespace f4m_14256c470 {
// src: PC_PDB_2019 0x14256c470

extern char DAT_142c4bb83;

class DynamicMemoryManagementPol
{
};

template <typename T, int N, typename Pol>
class BSStringT
{
public:
    bool Set(const T* text, size_t length);
    const T* Get() const { return m_pData ? m_pData : &DAT_142c4bb83; }

private:
    T* m_pData;
    uint32_t m_uiLength;
    uint32_t m_uiCapacity;
};

namespace BSPlatform
{
class BSLegalDocument
{
public:
    enum DocumentType
    {
        kDocumentTypeNone = 0
    };

    BSLegalDocument& operator=(const BSLegalDocument& rhs);

private:
    int iDocumentId;
    DocumentType eType;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
    std::unique_ptr<char[]> upBody;
};

BSLegalDocument& BSLegalDocument::operator=(const BSLegalDocument& rhs)
{
    if (this != &rhs)
    {
        iDocumentId = rhs.iDocumentId;
        eType = rhs.eType;
        BSStringT<char, -1, DynamicMemoryManagementPol>* pName = &sInternalName;
        pName->Set(rhs.sInternalName.Get(), 0);
        sInternalType.Set(rhs.sInternalType.Get(), 0);
        sInternalURL.Set(rhs.sInternalURL.Get(), 0);
        if (rhs.upBody && *rhs.upBody.get())
        {
            size_t length = strlen(rhs.upBody.get()) + 1;
            upBody.reset(new char[length]);
            strcpy_s(upBody.get(), length, rhs.upBody.get());
        }
        else
        {
            upBody.reset();
        }
    }
    return *this;
}
} // namespace BSPlatform
}   // namespace f4m_14256c470

// @f4 0x14256c5a0
namespace f4m_14256c5a0 {
uint32_t * FUN_14256c5a0(uint32_t *argument1,uint32_t *argument2)



{

  uint64_t value1;

  

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  *(uint64_t *)(argument1 + 2) = 0;

  *(uint16_t *)(argument1 + 4) = *(uint16_t *)(argument2 + 4);

  *(uint16_t *)((int64_t)argument1 + 0x12) = *(uint16_t *)((int64_t)argument2 + 0x12);

  value1 = *(uint64_t *)(argument2 + 2);

  *(uint64_t *)(argument2 + 2) = 0;

  *(uint64_t *)(argument1 + 2) = value1;

  argument2[4] = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint16_t *)(argument1 + 8) = *(uint16_t *)(argument2 + 8);

  *(uint16_t *)((int64_t)argument1 + 0x22) = *(uint16_t *)((int64_t)argument2 + 0x22);

  value1 = *(uint64_t *)(argument2 + 6);

  *(uint64_t *)(argument2 + 6) = 0;

  *(uint64_t *)(argument1 + 6) = value1;

  argument2[8] = 0;

  *(uint64_t *)(argument1 + 10) = 0;

  *(uint16_t *)(argument1 + 0xc) = *(uint16_t *)(argument2 + 0xc);

  *(uint16_t *)((int64_t)argument1 + 0x32) = *(uint16_t *)((int64_t)argument2 + 0x32);

  value1 = *(uint64_t *)(argument2 + 10);

  *(uint64_t *)(argument2 + 10) = 0;

  *(uint64_t *)(argument1 + 10) = value1;

  argument2[0xc] = 0;

  value1 = *(uint64_t *)(argument2 + 0xe);

  *(uint64_t *)(argument2 + 0xe) = 0;

  *(uint64_t *)(argument1 + 0xe) = value1;

  return argument1;

}
}   // namespace f4m_14256c5a0

// @f4 0x14256c630
namespace f4m_14256c630 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    uint8_t pad24[0x4];
    void* m28; // +0x28
    unsigned short m30; // +0x30
    unsigned short m32; // +0x32
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    uint8_t pad24[0x4];
    void* m28; // +0x28
    unsigned short m30; // +0x30
    unsigned short m32; // +0x32
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

void* FUN_140021bd0(void*, Object3*, void*);

void* FUN_14256c630(Object2* rhs, Object* apArg1)
{
    if ((void*)rhs != (void*)apArg1)
    {
        rhs->m0 = apArg1->m0;
        rhs->m4 = apArg1->m4;
        void* value = apArg1->m8;
        apArg1->m8 = rhs->m8;
        rhs->m8 = value;
        int value3 = (&apArg1->m10)[0];
        (&apArg1->m10)[0] = (&rhs->m10)[0];
        (&rhs->m10)[0] = value3;
        int value5 = apArg1->m12;
        apArg1->m12 = rhs->m12;
        rhs->m12 = value5;
        void* value7 = (&apArg1->m18)[0];
        (&apArg1->m18)[0] = (&rhs->m18)[0];
        (&rhs->m18)[0] = value7;
        int value9 = apArg1->m20;
        apArg1->m20 = rhs->m20;
        rhs->m20 = value9;
        int value11 = (&apArg1->m22)[0];
        (&apArg1->m22)[0] = (&rhs->m22)[0];
        (&rhs->m22)[0] = value11;
        void* value13 = apArg1->m28;
        apArg1->m28 = rhs->m28;
        rhs->m28 = value13;
        int value15 = (&apArg1->m30)[0];
        (&apArg1->m30)[0] = (&rhs->m30)[0];
        (&rhs->m30)[0] = value15;
        int value17 = apArg1->m32;
        apArg1->m32 = rhs->m32;
        rhs->m32 = value17;
        if ((void*)&rhs->m38 != (void*)&apArg1->m38)
        {
            Object3* sub = (Object3*)&apArg1->m38;
            void* value20 = sub->m0;
            sub->m0 = 0;
            Object4* sub2 = (Object4*)&rhs->m38;
            if ((void*)value20 != (void*)sub2->m0)
            {
                FUN_140021bd0(sub2->m0, sub, value);
                sub2->m0 = value20;
            }
        }
    }
    return rhs;
}
}   // namespace f4m_14256c630

// @f4 0x14256c740
namespace f4m_14256c740 {
// src: PC_PDB_2019 0x14256c740
struct BSStringT {
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
void FUN_140044040(BSStringT* apThis, const char* apText, size_t auiLen);

namespace bnet {
struct FixedString70 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[70];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct FixedString32 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[32];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct FixedString40 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[40];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct LegalDocumentContent {
    unsigned __int64 unk00;
    const char* pText;
};
class LegalDocument {
public:
    int m_id;
    FixedString70 m_url;
    FixedString32 m_type;
    FixedString40 m_name;
    LegalDocumentContent* m_docContent;
    unsigned __int64 unk100;
    bool m_contentDownloaded;
};
}

namespace BSPlatform {
class BSLegalDocument {
public:
    void SetDocument(const bnet::LegalDocument& arLegalDocument);
    enum DocumentType { DOCUMENT_TYPE_NONE };
    void Clear();
    int iDocumentId;
    DocumentType eType;
    BSStringT sInternalName;
    BSStringT sInternalType;
    BSStringT sInternalURL;
    char* upBody;
private:
    DocumentType GetDocumentType(const char* apType) const;
};
}

void BSPlatform::BSLegalDocument::SetDocument(const bnet::LegalDocument& arLegalDocument)
{
    Clear();
    iDocumentId = arLegalDocument.m_id;
    eType = GetDocumentType(arLegalDocument.m_type.c_str());
    FUN_140044040(&sInternalName, arLegalDocument.m_name.c_str(), 0);
    FUN_140044040(&sInternalType, arLegalDocument.m_type.c_str(), 0);
    FUN_140044040(&sInternalURL, arLegalDocument.m_url.c_str(), 0);
    if (arLegalDocument.m_contentDownloaded) {
        const bnet::LegalDocumentContent* pContent = arLegalDocument.m_docContent;
        if (pContent && pContent->pText && pContent->pText[0]) {
            size_t uiSize = strlen(pContent->pText) + 1;
            char* pNew = (char*)::operator new[](uiSize);
            if (pNew != upBody) {
                ::operator delete[](upBody);
                upBody = pNew;
            }
            strcpy_s(upBody, uiSize, pContent->pText);
        }
    }
}
}   // namespace f4m_14256c740

// @f4 0x14256c870
namespace f4m_14256c870 {
// Two reference-counted words, the pair that forms an engine string.  src: reasoned name
struct String16 {
    uint64_t first;    // 0x00
    uint64_t second;   // 0x08
};

// The object this reset runs on.  src: reasoned name
struct ResetTarget {
    int32_t field00;   // 0x00
    int32_t field04;   // 0x04
    String16 string08; // 0x08
    String16 string18; // 0x18
    String16 string28; // 0x28
    void* pointer38;   // 0x38
};

extern "C" void FUN_140044040(void* string, const char* text, void* allocator);
extern "C" void FUN_140021bd0(void* object);

// Clears the object back to its default state.  src: reasoned name
void ResetTarget_Reset(ResetTarget* target)
{
    target->field00 = -1;
    target->field04 = 5;
    FUN_140044040(&target->string08, "", 0);
    FUN_140044040(&target->string18, "", 0);
    FUN_140044040(&target->string28, "", 0);
    if (target->pointer38 != 0) {
        FUN_140021bd0(target->pointer38);
        target->pointer38 = 0;
    }
}
}   // namespace f4m_14256c870

// @f4 0x14256c8f0
namespace f4m_14256c8f0 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" const char DAT_143036c30[];
extern "C" const char DAT_143036c34[];
extern "C" const char DAT_143036c38[];
extern "C" const char DAT_143036c3c[];
extern "C" const char DAT_143036c44[];

extern "C" int FUN_14256c8f0(const char* self, const char* name)
{
    int result = 5;
    if (name != nullptr && name[0] != '\0') {
        if (_stricmp(name, DAT_143036c30) == 0) {
            return 0;
        }
        if (_stricmp(name, DAT_143036c34) == 0) {
            return 1;
        }
        if (_stricmp(name, DAT_143036c38) == 0) {
            return 2;
        }
        if (_stricmp(name, DAT_143036c3c) == 0) {
            return 3;
        }
        if (_stricmp(name, DAT_143036c44) == 0) {
            result = 4;
        }
    }
    return result;
}
}   // namespace f4m_14256c8f0

// @f4 0x14256ca60
namespace f4m_14256ca60 {
void FUN_140021bd0(void* object);

// Moves the object the source holder owns into the target holder: the source is cleared, and the target's old object
// is released with FUN_140021bd0 unless it is the same one. Returns the target.
void** FUN_14256ca60(void** target, void** source)
{
    if (target != source) {
        void* moved = *source;
        *source = 0;
        if (moved != *target) {
            FUN_140021bd0(*target);
            *target = moved;
        }
    }
    return target;
}
}   // namespace f4m_14256ca60

// @f4 0x14256cbf0
namespace f4m_14256cbf0 {
void FUN_140021bd0(void* object);

// Releases the object the holder points to with FUN_140021bd0 and clears the holder.
void FUN_14256cbf0(void** holder)
{
    if (*holder) {
        FUN_140021bd0(*holder);
        *holder = 0;
    }
}
}   // namespace f4m_14256cbf0

// @f4 0x14256cc20
namespace f4m_14256cc20 {
void FUN_140021bd0(void* object);

// Replaces the object the holder points to: releases the old one with FUN_140021bd0 unless it is the same one.
void FUN_14256cc20(void** holder, void* object)
{
    if (object != *holder) {
        FUN_140021bd0(*holder);
        *holder = object;
    }
}
}   // namespace f4m_14256cc20

// @f4 0x14256cc50
namespace f4m_14256cc50 {
// BSPlatform::BSUserContent::ReleaseNote::SetReleaseNote  // src: PDB 1.10.155

// A string in the platform's release-note record: dynamic storage is described
// by the first/end pointers, and short content lives in the inline buffer.
struct UgcString  // src: PDB 1.10.155
{
    char* m_first;        // dynamicBuffer._Myfirst
    char* m_last;         // dynamicBuffer end of used storage
    char* m_end;          // dynamicBuffer._Myend
    char* m_capacity;     // dynamicBuffer end of allocated storage
    char m_buffer[0x10];  // inline buffer
};

struct UgcReleaseNote  // src: PDB 1.10.155
{
    UgcString m_id;           // 0x000
    int m_version;            // 0x030
    char m_pad034[4];         // 0x034
    UgcString m_versionName;  // 0x038
    char m_pad068[0x10];      // 0x068
    UgcString m_description;  // 0x078
    char m_pad0a8[0x1f8];     // 0x0a8
    UgcString m_published;    // 0x2a0
    char m_pad2d0[0x18];      // 0x2d0
    UgcString m_updated;      // 0x2e8
};

struct ReleaseNoteString
{
    char* m_data;
    char m_inline[8];
};

struct ReleaseNote  // src: PDB 1.10.155
{
    ReleaseNoteString sDescription;  // 0x00
    ReleaseNoteString sVersionName;  // 0x10
    ReleaseNoteString sPublished;    // 0x20
    ReleaseNoteString sUpdated;      // 0x30
    ReleaseNoteString sId;           // 0x40
    int iVersion;                    // 0x50
};

void FUN_140044040(void* destination, const char* source, int count);
void FUN_14256cd20(ReleaseNote* note);

void FUN_14256cc50(ReleaseNote* note, const UgcReleaseNote* releaseNote)
{
    FUN_14256cd20(note);

    const char* text = releaseNote->m_description.m_first;
    if (releaseNote->m_description.m_end == text)
        text = releaseNote->m_description.m_buffer;
    FUN_140044040(&note->sDescription, text, 0);

    text = releaseNote->m_versionName.m_first;
    if (releaseNote->m_versionName.m_end == text)
        text = releaseNote->m_versionName.m_buffer;
    FUN_140044040(&note->sVersionName, text, 0);

    text = releaseNote->m_published.m_first;
    if (releaseNote->m_published.m_end == text)
        text = releaseNote->m_published.m_buffer;
    FUN_140044040(&note->sPublished, text, 0);

    text = releaseNote->m_updated.m_first;
    if (releaseNote->m_updated.m_end == text)
        text = releaseNote->m_updated.m_buffer;
    FUN_140044040(&note->sUpdated, text, 0);

    text = releaseNote->m_id.m_first;
    if (releaseNote->m_id.m_end == text)
        text = releaseNote->m_id.m_buffer;
    FUN_140044040(&note->sId, text, 0);

    note->iVersion = releaseNote->m_version;
}
}   // namespace f4m_14256cc50

// @f4 0x14256cd20
namespace f4m_14256cd20 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_14256cd20(uint64_t arg1)
{
    FUN_140044040(arg1, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    FUN_140044040(arg1 + 0x10, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    FUN_140044040(arg1 + 0x20, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    FUN_140044040(arg1 + 0x30, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t callResult5 = FUN_140044040(arg1 + 0x40, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    return callResult5;
}
}   // namespace f4m_14256cd20

// @f4 0x14256cda0
namespace f4m_14256cda0 {
extern const char DAT_142c4bb83[];
class DynamicMemoryManagementPol;
template<class T,int N,class P> class BSStringT {
    T* data; unsigned short size,capacity;
public:
    bool Set(const T*,size_t);
    BSStringT(const T* initial=DAT_142c4bb83):data(0),size(0),capacity(0){ Set(initial,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);
void FUN_141b10fc0(BSTArrayBase*);
struct ArrayStorage : BSTArrayHeapAllocator {
    ArrayStorage(){ FUN_141b10fd0(this); } ~ArrayStorage(){ FUN_141b11250(this); }
};
struct ArrayCount : BSTArrayBase {
    ArrayCount(){ FUN_141b10d00(this); } ~ArrayCount(){ FUN_141b10fc0(this); }
};
template<class T> class BSTArray : ArrayStorage, ArrayCount { public: ~BSTArray(); };
namespace BSPlatform {
struct BNetImage { BSString url; union { unsigned long long dims; struct { unsigned width, height; }; }; BNetImage():url(DAT_142c4bb83), dims(0) {} };
enum BNetPlatform : int;
class BSUserContent {
    bool bIsBrief;
    BSString sTitle,sDescription,sAuthorName,sAuthorId,sContentId;
    int iContentId,iEntitlementId; bool bIsPublished,bIsPublic,bIsWIP;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion; uint64_t uiFileSize; float fRating;
    int iRatingCount,iViewCount,iLikeCount,iFollowerCount,iTotalDownloadCount,iWeekDownloadCount;
    BNetImage PreviewImage;
    enum DLC : int; struct ReleaseNote;
    BSTArray<BNetImage> DetailedImages; BSTArray<BNetPlatform> Platforms;
    BSTArray<BSString> Categories,RequiredMods; BSTArray<DLC> RequiredDLC; BSTArray<ReleaseNote> ReleaseNotes;
public: BSUserContent();
};
// src: PC_PDB_2019 0x14256cda0
BSUserContent::BSUserContent():bIsBrief(false),iContentId(0),iEntitlementId(0),bIsPublished(false),bIsPublic(false),bIsWIP(false),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),fRating(0),iRatingCount(0),iViewCount(0),iLikeCount(0),iFollowerCount(0),iTotalDownloadCount(0),iWeekDownloadCount(0),PreviewImage(),sTitle(DAT_142c4bb83),sDescription(DAT_142c4bb83),sAuthorName(DAT_142c4bb83),sAuthorId(DAT_142c4bb83),sContentId(DAT_142c4bb83),sLastUpdated(DAT_142c4bb83) {}
}
}   // namespace f4m_14256cda0

// @f4 0x14256cfa0
namespace f4m_14256cfa0 {
struct Content;
struct FUN_14256cfa0;

extern const char DAT_142c4bb83[];

bool FUN_140044040(void*, const char*, uint64_t);
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_14256daf0(FUN_14256cfa0*, const Content&);

struct Text
{
    char* data;
    uint32_t sizeInfo;

    Text() : data(0), sizeInfo(0)
    {
        FUN_140044040(this, DAT_142c4bb83, 0);
    }

    ~Text();
};

struct Detail
{
    char* data;
    uint32_t sizeInfo;
    uint8_t padc[0x4];
    void* value;

    Detail() : data(0), sizeInfo(0)
    {
        FUN_140044040(this, DAT_142c4bb83, 0);
        value = 0;
    }

    ~Detail();
};

struct ContentStorage
{
    void* data;
    uint32_t capacity;

    ContentStorage()
    {
        FUN_141b10fd0(this);
    }

    ~ContentStorage();
};

struct ContentCount
{
    uint32_t size;

    ContentCount()
    {
        FUN_141b10d00(this);
    }
};

template <int kPart>
struct ContentList
{
    ContentStorage storage;
    ContentCount count;

    ContentList() : storage(), count()
    {
    }

    ~ContentList();
};

struct FUN_14256cfa0
{
    bool ready;
    Text name;
    Text title;
    Text description;
    Text author;
    Text category;
    uint64_t flags;
    uint16_t version;
    uint8_t status;
    Text tag;
    int64_t identifier;
    int32_t index;
    void* first;
    void* second;
    void* third;
    void* fourth;
    uint32_t count;
    Detail detail;
    ContentList<0> files;
    ContentList<1> images;
    ContentList<2> links;
    ContentList<3> requirements;
    ContentList<4> entries;
    ContentList<5> records;

    FUN_14256cfa0(const Content& content);
};

FUN_14256cfa0::FUN_14256cfa0(const Content& content)
    : ready(false),
      name(),
      title(),
      description(),
      author(),
      category(),
      flags(0),
      version(0),
      status(0),
      tag(),
      identifier(-1),
      index(-1),
      first(0),
      second(0),
      third(0),
      fourth(0),
      count(0),
      detail(),
      files(),
      images(),
      links(),
      requirements(),
      entries(),
      records()
{
    FUN_14256daf0(this, content);
}
}   // namespace f4m_14256cfa0
