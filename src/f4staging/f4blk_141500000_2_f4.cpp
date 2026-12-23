// src/f4staging/f4blk_141500000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415021b0
namespace f4m_1415021b0 {
class hkStreamReader;
class hkDataWorld;
class hkClassNameRegistry : public hkReferencedObject {};

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkBinaryTagfileReader : public hkReferencedObject {
public:
    hkBinaryTagfileReader();
    virtual ~hkBinaryTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char DAT_142dbc880[];
extern const hkVersionPatchManager* DAT_145b07078;
extern int FUN_141501fb0(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadBinaryTagfile(hkStreamReader* sr, hkDataWorld& world, hkSerializeErrorDetails* err, const hkClassNameRegistry* reg) {
    hkBinaryTagfileReader reader;
    hkDataObject obj = reader.load(sr, world);
    if (!obj.m_impl) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = DAT_142dbc880;
        }
        return HK_FAILURE;
    }

    if (err && !FUN_141501fb0(&world, err, DAT_145b07078, reg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(reg);
    hkResult res = DAT_145b07078->applyPatches(world, &wrapper);
    if (res != HK_SUCCESS) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = DAT_142dbc880;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace f4m_1415021b0

// @f4 0x141502390
namespace f4m_141502390 {
class hkStreamReader;
class hkDataWorld;
class hkClassNameRegistry : public hkReferencedObject {};

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkXmlTagfileReader : public hkReferencedObject {
public:
    hkXmlTagfileReader() : hkReferencedObject() {}
    virtual ~hkXmlTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char DAT_142dbc880[];
extern const hkVersionPatchManager* DAT_145b07078;
extern int FUN_141501fb0(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadXmlTagfile(hkStreamReader* sr, hkDataWorld& world, hkSerializeErrorDetails* err, const hkClassNameRegistry* reg) {
    hkXmlTagfileReader reader;
    hkDataObject obj = reader.load(sr, world);
    if (!obj.m_impl) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = DAT_142dbc880;
        }
        return HK_FAILURE;
    }

    if (err && !FUN_141501fb0(&world, err, DAT_145b07078, reg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(reg);
    if (DAT_145b07078->applyPatches(world, &wrapper) != HK_SUCCESS) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = DAT_142dbc880;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace f4m_141502390

// @f4 0x141502580
namespace f4m_141502580 {
class hkResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const;
    virtual int read(void*, int);
};
class hkIstream : public hkReferencedObject {
public:
    hkIstream(const void*, int);
    virtual ~hkIstream();
    hkRefPtr<hkStreamReader> m_streamReader;
};
class hkPackfileSectionHeader {
public:
    char m_sectionTag[19], m_nullByte;
    int m_absoluteDataStart, m_localFixupsOffset, m_globalFixupsOffset;
    int m_virtualFixupsOffset, m_exportsOffset, m_importsOffset, m_endOffset;
    int m_pad[4];
};
class hkPackfileHeader {
public:
    int m_magic[2], m_userTag, m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
    int m_contentsSectionIndex, m_contentsSectionOffset;
    int m_contentsClassNameSectionIndex, m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    int m_flags;
    unsigned short m_maxpredicate, m_predicateArraySizePlusPadding;
    hkPackfileSectionHeader* getSectionHeader(void*, int) const;
};
namespace hkSerializeUtil {
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned char m_layoutRules[4];
};
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char* message) {
        if (!id) { id = code; defaultMessage = message; }
    }
};
struct LoadOptions {
    unsigned flags;
    const hkClassNameRegistry* m_classNameReg;
    const hkTypeInfoRegistry* m_typeInfoReg;
};
}
using namespace hkSerializeUtil;
class hkSerializeDeprecated : public hkReferencedObject {
public:
    virtual bool isEnabled() const;
    virtual hkResult saveXmlPackfile();
    virtual int isLoadable(const FormatDetails&);
    virtual hkResource* loadOldPackfile(hkStreamReader&, const FormatDetails&, ErrorDetails*);
};
extern hkSerializeDeprecated* DAT_145b07088;
extern const unsigned char DAT_143830bfc[4];
extern const int DAT_142dc9b40;
extern int FUN_141655100(const void*, const void*, int);
extern const char* FUN_1417f9e30();
extern const hkTypeInfoRegistry* FUN_1415007d0(LoadOptions*);
extern hkBool FUN_141501ea0(const void*, const hkTypeInfoRegistry*);
extern hkResource* FUN_14174a0e0(const void*, int, const hkTypeInfoRegistry*);

// src: PC_PDB_2019 0x141502580
hkResource* loadPackfile(hkStreamReader* streamIn, const FormatDetails& details,
                         ErrorDetails* errorOut, const hkTypeInfoRegistry* typeReg,
                         LoadOptions options) {
    hkArray<char, hkContainerTempAllocator> buffer;
    if (details.m_formatType == 2) {
        if (!FUN_141655100(details.m_layoutRules, DAT_143830bfc, 4)) {
            if (details.m_version == FUN_1417f9e30() && details.m_formatVersion == DAT_142dc9b40) {
                buffer.expandBy(sizeof(hkPackfileHeader));
                streamIn->read(buffer.begin(), sizeof(hkPackfileHeader));
                hkPackfileHeader* header = reinterpret_cast<hkPackfileHeader*>(buffer.begin());
                int numSections = header->m_numSections;
                int sectionSize = numSections * sizeof(hkPackfileSectionHeader);
                int sectionStart = static_cast<int>(reinterpret_cast<char*>(header->getSectionHeader(header, 0)) - buffer.begin());
                if (header->m_fileVersion >= 10) {
                    unsigned short predicateSize = header->m_predicateArraySizePlusPadding;
                    streamIn->read(buffer.expandBy(predicateSize), predicateSize);
                }
                int dataSize = 0;
                buffer.expandBy(sectionSize);
                hkPackfileSectionHeader* sections = reinterpret_cast<hkPackfileSectionHeader*>(buffer.begin() + sectionStart);
                streamIn->read(sections, sectionSize);
                for (int i = 0; i < numSections; ++i) dataSize += sections[i].m_endOffset;
                int dataStart = sectionStart + sectionSize;
                buffer.reserveExactly(buffer.getSize() + dataSize);
                buffer.expandBy(dataSize);
                streamIn->read(buffer.begin() + dataStart, dataSize);
                if (FUN_141501ea0(buffer.begin(), FUN_1415007d0(&options)))
                    return FUN_14174a0e0(buffer.begin(), buffer.getSize(), typeReg);
                if (options.flags & 1) {
                    if (errorOut) errorOut->setErrorIfUnset(4, "Class signatures not up to date.");
                    return 0;
                }
            }
        } else {
            if (errorOut) errorOut->setErrorIfUnset(3, "Wrong platform for packfile");
            return 0;
        }
        if (buffer.getSize()) {
            hkIstream bufferStream(buffer.begin(), buffer.getSize());
            return DAT_145b07088->loadOldPackfile(*bufferStream.m_streamReader, details, errorOut);
        }
    }
    return DAT_145b07088->loadOldPackfile(*streamIn, details, errorOut);
}
}   // namespace f4m_141502580

// @f4 0x141502a60
namespace f4m_141502a60 {
class Dummy;
struct hkStringMapOperations {};
template <class Ops, class Allocator> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops);
  ~hkCachedHashMap();
  bool valid(Dummy *it) const {
    hkBool result = isValid(it);
    return result;
  }
  Dummy *getIterator() const;
  Dummy *getNext(Dummy *) const;
  hkBool isValid(Dummy *) const;
  hkUlong getValue(Dummy *) const;
  hkUlong getKey(Dummy *) const;
  void insert(hkUlong, hkUlong);
  hkUlong m_mapState[3];
};
class hkTypeInfoRegistry : public hkReferencedObject {
public:
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
      TypeMap;
  TypeMap m_map;
  int m_finishFlag, m_informMemoryTracker;
  hkTypeInfoRegistry(int finishFlag, int informMemoryTracker)
      : m_map(hkStringMapOperations()), m_finishFlag(finishFlag),
        m_informMemoryTracker(informMemoryTracker) {}
  void merge(const hkTypeInfoRegistry &other) {
    for (Dummy *it = other.m_map.getIterator(); other.m_map.valid(it);
         it = other.m_map.getNext(it))
      m_map.insert(other.m_map.getKey(it), other.m_map.getValue(it));
  }
};
class hkClassNameRegistry : public hkReferencedObject {
public:
  virtual const char *getName() const;
  virtual const hkClass *getClassByName(const char *) const;
};
class hkResource : public hkReferencedObject {
public:
  virtual const char *getName() const;
  virtual void callDestructors();
  struct Import;
  struct Export;
  virtual void getImportsExports(hkArray<Import> &, hkArray<Export> &) const;
  virtual void *getContentsPointer(const char *,
                                   const hkTypeInfoRegistry *) const;
  virtual const char *getContentsTypeName() const;
};
class hkObjectResource : public hkResource {};
class hkDataObjectImpl {
public:
  virtual ~hkDataObjectImpl();
  unsigned short m_externalCount, m_memSize;
  int m_count;
  void removeExternalReference() {
    --m_externalCount;
    if (!--m_count)
      delete this;
  }
};
class hkDataObject {
public:
  hkDataObjectImpl *m_impl;
  hkDataObject(hkDataObjectImpl *impl) : m_impl(impl) {
    if (impl) {
      ++impl->m_externalCount;
      ++impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      m_impl->removeExternalReference();
    }
  }
};
class hkDataWorldNative {
public:
  hkDataWorldNative(hkBool);
  virtual ~hkDataWorldNative();
  void setClassRegistry(const hkClassNameRegistry *);
  hkDataObjectImpl *wrapObject(void *, const hkClass &) const;
  char m_worldState[360 - sizeof(void *)];
};
namespace hkDataObjectUtil {
hkObjectResource *toObjectWithRegistry(const hkDataObject &,
                                       const hkClassNameRegistry *,
                                       const hkTypeInfoRegistry *, unsigned);
}
class hkStreamReader;
namespace hkSerializeUtil {
struct FormatDetails;
struct ErrorDetails;
struct LoadOptions {
  unsigned flags;
  const hkClassNameRegistry *m_classNameReg;
  const hkTypeInfoRegistry *m_typeInfoReg;
};
} // namespace hkSerializeUtil
extern hkResource *FUN_141502580(hkStreamReader *,
                                 const hkSerializeUtil::FormatDetails &,
                                 hkSerializeUtil::ErrorDetails *,
                                 const hkTypeInfoRegistry *,
                                 hkSerializeUtil::LoadOptions);
// src: PC_PDB_2019 0x141502a60
hkObjectResource *loadNewPackfileOnHeap(
    hkStreamReader *streamIn, const hkSerializeUtil::FormatDetails &details,
    hkSerializeUtil::ErrorDetails *errorOut,
    const hkClassNameRegistry *classReg, const hkTypeInfoRegistry *typeReg,
    hkSerializeUtil::LoadOptions options) {
  hkTypeInfoRegistry noFinish(0, 1);
  noFinish.merge(*typeReg);
  hkRefPtr<hkResource> resource;
  resource.setAndDontIncrementRefCount(
      FUN_141502580(streamIn, details, errorOut, &noFinish, options));
  if (resource) {
    hkDataWorldNative world(false);
    world.setClassRegistry(classReg);
    const hkClass *type =
        classReg->getClassByName(resource->getContentsTypeName());
    if (type) {
      hkDataObject contents(
          world.wrapObject(resource->getContentsPointer(0, typeReg), *type));
      return hkDataObjectUtil::toObjectWithRegistry(contents, classReg, typeReg,
                                                    1);
    }
  }
  return 0;
}
}   // namespace f4m_141502a60
