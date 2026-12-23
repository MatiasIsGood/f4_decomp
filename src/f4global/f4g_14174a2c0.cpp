#include "hkPlanarPrelude.h"

class hkTypeInfoRegistry;
class hkClassNameRegistry;

class hkClass {
public:
    const hkVariant* getAttribute(const char* id) const;
};

struct hkBuiltinTypeRegistry {
    virtual ~hkBuiltinTypeRegistry();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const hkTypeInfoRegistry* getLoadedObjectRegistry() const;
    virtual const hkClassNameRegistry* getClassNameRegistry() const;
};

struct hkPackfileSectionHeader {
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    hkUint8 m_pad30[0x10];
};

extern "C" const hkPackfileSectionHeader* FUN_1417f4bf0(const void* hdr, const void* buf, int sectionIndex);

struct hkPackfileHeader {
    hkUint8 m_pad0[0x14];
    int m_numSections;
    int m_contentsSectionIndex;
    int m_contentsSectionOffset;
    hkUint8 m_pad20[0x18];
    int m_flags;

    const hkPackfileSectionHeader* getSectionHeader(const void* buf, int sectionIndex) const;
};

struct PackfileObjectEntry;

void _applyLocalFixups(const hkPackfileSectionHeader& sh, int* buf, int offset, char* base0, char* base1);
void _applyGlobalFixups(hkPackfileSectionHeader& sh0, hkPackfileSectionHeader& sh1, char* base0, char* base1, hkPackfileSectionHeader*** sections);
void _applyVirtualFixups(const hkPackfileSectionHeader& sh0, const hkPackfileSectionHeader& sh1, const char* base0, char* base1,
                         const hkArray<const hkPackfileSectionHeader*, hkContainerHeapAllocator>& sections,
                         hkArray<PackfileObjectEntry, hkContainerHeapAllocator>* objects,
                         const hkTypeInfoRegistry* typeReg,
                         const hkClassNameRegistry* classReg,
                         hkArray<hkVariant, hkContainerHeapAllocator>& postFinish);

extern "C" void FUN_14174af40(const hkPackfileSectionHeader* srcSh, hkPackfileSectionHeader* dstSh, int offset, const void* srcBuf, void* dstBuf, int srcSize, int dstSize);

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    T* m_initialBuf;
    int m_initialCapacity;

    inline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        if (capacity) {
            this->m_data = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        } else {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | (int)0x80000000;
        m_initialBuf = this->m_data;
    }
    inline ~hkLocalArray() {
        T* p = m_initialBuf;
        if (p == this->m_data) {
            this->m_size = 0;
        }
        int sz = (m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f;
        hkMemoryRouter::getInstance().stack().fastBlockFree(p, sz);
    }
};

struct OutPackfileBuf {
    hkUint32 m_magic;
    int m_contentsOffset;
    hkArray<PackfileObjectEntry> m_objects;
    hkArray<hkPackfileSectionHeader> m_sections;
    void* m_pad28;
};

extern "C" hkBuiltinTypeRegistry* DAT_145b02b90;

extern "C" void* FUN_14174a2c0(const void* packfileData, int dataSize, OutPackfileBuf* outBuf, int outBufSize, const hkTypeInfoRegistry* typeReg) {
    const hkPackfileHeader* header = (const hkPackfileHeader*)packfileData;
    outBuf->m_magic = 0xd5109142;

    new (&outBuf->m_sections) hkArray<hkPackfileSectionHeader>(
        (hkPackfileSectionHeader*)((char*)outBuf + 0x30), header->m_numSections, header->m_numSections);

    int offset = 0x30 + header->m_numSections * (int)sizeof(hkPackfileSectionHeader);
    hkLocalArray<hkPackfileSectionHeader*> sections(header->m_numSections);
    hkArray<hkPackfileSectionHeader>& secArr = outBuf->m_sections;
    for (int i = 0; i < secArr.getSize(); ++i) {
        sections.pushBack(&secArr[i]);
    }

    for (int i = 0; i < header->m_numSections; ++i) {
        const hkPackfileSectionHeader* srcSh = FUN_1417f4bf0(header, packfileData, i);
        hkPackfileSectionHeader* dstSh = &secArr[i];
        FUN_14174af40(srcSh, dstSh, offset, packfileData, outBuf, dataSize, outBufSize);
        if (i == header->m_contentsSectionIndex) {
            outBuf->m_contentsOffset = header->m_contentsSectionOffset + offset;
        }
        _applyLocalFixups(*srcSh, (int*)dstSh, offset, (char*)packfileData, (char*)outBuf);
        offset += dstSh->m_endOffset;
    }

    for (int i = 0; i < header->m_numSections; ++i) {
        const hkPackfileSectionHeader* srcSh = FUN_1417f4bf0(header, packfileData, i);
        if (srcSh->m_virtualFixupsOffset - srcSh->m_globalFixupsOffset) {
            _applyGlobalFixups(*(hkPackfileSectionHeader*)srcSh, secArr[i], (char*)packfileData, (char*)outBuf, (hkPackfileSectionHeader***)&sections);
        }
    }

    new (&outBuf->m_objects) hkArray<PackfileObjectEntry>(
        (PackfileObjectEntry*)((char*)outBuf + offset), 0, outBufSize - offset);

    if (!typeReg) {
        typeReg = DAT_145b02b90->getLoadedObjectRegistry();
    }
    const hkClassNameRegistry* classReg = DAT_145b02b90->getClassNameRegistry();
    outBuf->m_pad28 = 0;

    hkArray<hkVariant> postFinish;
    for (int i = 0; i < header->m_numSections; ++i) {
        const hkPackfileSectionHeader* srcSh = FUN_1417f4bf0(header, packfileData, i);
        if (srcSh->m_exportsOffset - srcSh->m_virtualFixupsOffset) {
            _applyVirtualFixups(*srcSh, secArr[i], (const char*)packfileData, (char*)outBuf,
                                *(const hkArray<const hkPackfileSectionHeader*>*)&sections,
                                &outBuf->m_objects, typeReg, classReg, postFinish);
        }
    }

    for (int i = 0; i < postFinish.getSize(); ++i) {
        hkVariant v = postFinish[i];
        const hkVariant* attr = v.m_class->getAttribute("hk.PostFinish");
        typedef void (*PostFinishFn)(void*);
        (*(PostFinishFn*)attr->m_object)(v.m_object);
    }

    return (char*)outBuf + outBuf->m_contentsOffset;
}
