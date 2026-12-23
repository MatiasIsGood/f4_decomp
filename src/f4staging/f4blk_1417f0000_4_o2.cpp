// src/f4staging/f4blk_1417f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f46c0
namespace f4m_1417f46c0 {
// src: PC_PDB_2019 hkDataObject_Handle
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

// src: RTTI
class hkDataClassImpl
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual const char* unk10() const;
};

// src: RTTI
class hkDataObjectImpl
{
public:
    virtual void unk00();
    virtual hkDataObject_Handle unk08() const;
    virtual hkDataClassImpl* unk10() const;
};

// src: PC_PDB_2019 hkDataObject
class hkDataObject
{
public:
    hkDataObjectImpl* m_impl;
};

// src: RTTI
class hkOstream;

void FUN_14174d710(void*,const char*,...);

extern const char DAT_142dc9f48[];
extern const char DAT_142dc9f70[];

struct HandleMap_1417f46c0
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

int FUN_1417f2eb0(const HandleMap_1417f46c0* map, hkDataObject_Handle key, int def);

namespace
{
    // src: PC_PDB_2019 0x1417f46c0
    struct Context
    {
        void writeObject(const hkDataObject& obj, hkOstream& os);

        const char* unk00;
        void* unk08;
        void* unk10;
        HandleMap_1417f46c0 unk18;
    };
}

void FUN_1417f4790(Context* ctx, const hkDataObject& obj, hkOstream& os);

// src: PC_PDB_2019 0x1417f46c0
void Context::writeObject(const hkDataObject& obj, hkOstream& os)
{
    hkDataObject_Handle nullHandle = { 0, 0 };
    int id = FUN_1417f2eb0(&unk18, obj.m_impl ? obj.m_impl->unk08() : nullHandle, -1);
    FUN_14174d710(&os, DAT_142dc9f48, unk00, id, obj.m_impl->unk10()->unk10());
    FUN_1417f4790(this, obj, os);
    FUN_14174d710(&os, DAT_142dc9f70, unk00);
}
}   // namespace f4m_1417f46c0

// @f4 0x1417f4bf0
namespace f4m_1417f4bf0 {
// src: PC_PDB_2019 0x1417f4bf0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1417f4bf0(uint8_t* self, uint8_t* a1, int32_t a2)
{
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    if ((*(uint32_t*)(a1 + 0x14) == 0)) {
        return (uint8_t*)0;
    } else {
        if (((int32_t)*(uint32_t*)(a1 + 0xc) > 9)) {
            if (((int32_t)*(uint32_t*)(a1 + 0xc) <= 0xb)) {
                v0 = (uint32_t)*(uint16_t*)(a1 + 0x3e);
            } else {
                v0 = 0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        if (((int32_t)*(uint32_t*)(a1 + 0xc) <= 0xa)) {
            v2 = 0x30;
        } else {
            v2 = ((*(uint32_t*)(a1 + 0xc) == 0xb) ? 0x40 : 0);
        }
        return (uint8_t*)((((uint64_t)(int64_t)((int32_t)v2 * a2) + (uint64_t)0x40) + (uint64_t)a1) + (uint64_t)(int64_t)(int32_t)v1);
    }
}
}   // namespace f4m_1417f4bf0

// @f4 0x1417f4c50
namespace f4m_1417f4c50 {
void FUN_1417f4bf0();

void FUN_1417f4c50(void)
{
    FUN_1417f4bf0();
    return;
}
}   // namespace f4m_1417f4c50

// @f4 0x1417f4c60
namespace f4m_1417f4c60 {
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
};

class hkPackfileHeader
{
public:
    int m_magic[2];
    int m_userTag;
    int m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
    int m_contentsSectionIndex;
    int m_contentsSectionOffset;
    int m_contentsClassNameSectionIndex;
    int m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    int m_flags;
    unsigned short m_maxpredicate;
    unsigned short m_predicateArraySizePlusPadding;

    hkResult readPredicates(hkStreamReader* stream, hkArray<unsigned short, hkContainerHeapAllocator>& predicates) const;
};

// src: PC_PDB_2019 0x1417f4c60
hkResult hkPackfileHeader::readPredicates(hkStreamReader* stream, hkArray<unsigned short, hkContainerHeapAllocator>& predicates) const
{
    if (m_fileVersion >= 10)
    {
        if (m_predicateArraySizePlusPadding)
        {
            int maxPredicates = m_predicateArraySizePlusPadding / 2;
            predicates.reserve(maxPredicates);
            unsigned short* buf = predicates.begin();
            stream->read(buf, m_predicateArraySizePlusPadding);

            int count = 0;
            while (count < maxPredicates && buf[count] != 0)
            {
                count++;
            }
            predicates.setSize(count);
        }
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1417f4c60

// @f4 0x1417f4d90
namespace f4m_1417f4d90 {
void FUN_1416550c0(void* dst, int value, int numBytes);  // fills numBytes bytes of dst with value

class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
};

class hkPackfileHeader
{
public:
    hkPackfileHeader()
    {
        FUN_1416550c0(this, -1, sizeof(*this));
        m_magic[0] = 0x57e0e057;
        m_magic[1] = 0x10c0c010;
        m_contentsVersion[0] = 0;
        m_flags = 0;
    }

    static hkResult readHeader(hkStreamReader* stream, hkPackfileHeader& out);

    hkInt32 m_magic[2];
    hkInt32 m_userTag;
    hkInt32 m_fileVersion;
    hkUint8 m_layoutRules[4];
    hkInt32 m_numSections;
    hkInt32 m_contentsSectionIndex;
    hkInt32 m_contentsSectionOffset;
    hkInt32 m_contentsClassNameSectionIndex;
    hkInt32 m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    hkInt32 m_flags;
    hkUint16 m_maxpredicate;
    hkUint16 m_predicateArraySizePlusPadding;
};

// Reads a packfile header and checks its magic; old 2013.2 files get their predicate fields cleared.
// src: PC_PDB_2019 0x1417f4d90
hkResult hkPackfileHeader::readHeader(hkStreamReader* stream, hkPackfileHeader& out)
{
    if (stream->read(&out, sizeof(hkPackfileHeader)) < (int)sizeof(hkPackfileHeader))
    {
        return HK_FAILURE;
    }
    hkPackfileHeader validHeader;
    if (out.m_magic[0] != validHeader.m_magic[0] || out.m_magic[1] != validHeader.m_magic[1])
    {
        return HK_FAILURE;
    }
    if (hkString::strNcmp(out.m_contentsVersion, "hk_2013.2", 9) == 0 && out.m_fileVersion == 11 &&
        out.m_predicateArraySizePlusPadding == 0xffff && out.m_maxpredicate == 0xffff)
    {
        out.m_maxpredicate = 0;
        out.m_predicateArraySizePlusPadding = 0;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417f4d90

// @f4 0x1417f4f70
namespace f4m_1417f4f70 {
struct Object2;
struct Object3;
struct Object4;

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    virtual void vf2(void*, int) throw();
};

struct Object4
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4(void*, int) throw();
};

extern int DAT_145b02960;
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dca0b8[];
extern uint8_t DAT_14382a4d0[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*) throw();
void FUN_1416dc570(void*) throw();
void FUN_1416dc710(void*, void*) throw();
void FUN_1417f6290(void*) throw();
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int) throw();

struct hkBaseObject
{
    void* vtbl;
    uint64_t baseFields;

    ~hkBaseObject() throw()
    {
        vtbl = DAT_142c4a7c0;
    }
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0)
        {
            ((Object4*)DAT_14382a4d0)->vf4(m_data, (cap & 0x3fffffff) * 8);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkMap
{
    uint8_t data[0x10];

    ~hkMap() throw()
    {
        FUN_1416dc710(this, &DAT_14382a4d0);
        FUN_1416dc570(this);
    }
};

struct hkCriticalSection
{
    uint8_t data[0x28];

    ~hkCriticalSection() throw()
    {
        DeleteCriticalSection(this);
    }
};

struct hkVersionPatchManager : public hkBaseObject
{
    void* m_uidFromClassVersion;
    hkArray m_patches;
    hkMap m_map;
    hkCriticalSection m_criticalSection;

    ~hkVersionPatchManager() throw();
};

hkVersionPatchManager::~hkVersionPatchManager() throw()
{
    vtbl = DAT_142dca0b8;
    void* value = m_uidFromClassVersion;
    if (value != 0)
    {
        FUN_1417f6290(value);
        Object2* result2 = TlsGetValue(DAT_145b02960);
        result2->m58->vf2(value, 0x40);
    }
}
}   // namespace f4m_1417f4f70
