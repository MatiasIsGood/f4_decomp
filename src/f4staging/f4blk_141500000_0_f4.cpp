// src/f4staging/f4blk_141500000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141500810
namespace f4m_141500810 {
template<class T> class hkLocalBuffer {
public:
    explicit hkLocalBuffer(int count) : m_count(count), m_data(hkAllocateStack<T>(count)) {}
    ~hkLocalBuffer() { hkDeallocateStack(m_data, m_count); }
private:
    int m_count;
    T *m_data;
};
class hkResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const;
};
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    union {
        unsigned m_memSizeAndExternalCount;
        struct { unsigned short m_externalCount, m_memSize; };
    };
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObjectImpl : public hkDataRefCounted {};
class hkDataObject {
public:
    hkDataObjectImpl *m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataWorldDict {
public:
    virtual ~hkDataWorldDict();
    hkDataWorldDict(hkMemoryAllocator *);
    virtual hkDataObject getContents() const;
private:
    void *worldState;
    void *m_tracker;
    hkMemoryAllocator *m_allocator;
    char m_typeManager[256];
};
namespace hkDataObjectUtil {
hkResource *toResourceWithRegistry(const hkDataObject &, const hkClassNameRegistry *, unsigned);
}
namespace hkSerializeUtil {
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char *message) {
        if (!id) {
            id = code;
            defaultMessage = message;
        }
    }
};
struct LoadOptions {
    int flags;
    bool hasFlag(unsigned bit) const { return (static_cast<unsigned>(flags) >> bit) & 1; }
    const hkClassNameRegistry *m_classNameReg;
    const hkTypeInfoRegistry *m_typeInfoReg;
};
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned m_layoutRules;
    unsigned short m_maxPredicateId;
    hkArray<unsigned short> m_truePredicates;
};
extern const hkClassNameRegistry *FUN_1415007d0(const LoadOptions *);
extern const hkTypeInfoRegistry *FUN_1415007f0(const LoadOptions *);
void detectFormat(hkStreamReader *, FormatDetails &, ErrorDetails *);
extern hkResource *FUN_141502580(hkStreamReader *, const FormatDetails &, ErrorDetails *, const hkTypeInfoRegistry *, LoadOptions);
extern hkResult FUN_141502390(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);
extern hkResult FUN_1415021b0(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);

// src: PC_PDB_2019 0x141500810
hkResource *load(hkStreamReader *streamIn, ErrorDetails *errorOut, LoadOptions options) {
    if (!streamIn) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream pointer is null");
        return 0;
    }
    if (!streamIn->isOk()) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream is not ok");
        return 0;
    }
    const hkClassNameRegistry *classes = FUN_1415007d0(&options);
    const hkTypeInfoRegistry *types = FUN_1415007f0(&options);
    FormatDetails details;
    detectFormat(streamIn, details, errorOut);
    switch (details.m_formatType) {
    case 2:
    case 3:
        return FUN_141502580(streamIn, details, errorOut, types, options);
    case 4: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (FUN_1415021b0(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    case 5: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (FUN_141502390(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    default:
        if (errorOut) errorOut->setErrorIfUnset(2, "Unable to detect format from stream");
        return 0;
    }
}
}
}   // namespace f4m_141500810
