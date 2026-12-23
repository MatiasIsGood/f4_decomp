// src/f4staging/f4blk_141a90000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a9b6a0
namespace f4m_141a9b6a0 {
class hkStructureLayout {
public:
  struct LayoutRules {
    hkUint8 m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization, m_emptyBaseClassOptimization;
  } m_rules;
};
class hkObjectCopier {
public:
  enum ObjectCopierFlagBits { FLAG_NONE = 0 };
};
typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned> CopierFlags;
class hkRelocationInfo {
public:
  struct Local {
    int fromOffset, toOffset;
  };
  struct Global {
    int m_fromOffset;
    void *m_toAddress;
    const hkClass *m_toClass;
    unsigned m_related;
  };
  struct Finish {
    int fromOffset;
    const char *name;
  };
  struct Import {
    int fromOffset;
    const char *name;
  };
  hkArray<Local> m_local;
  hkArray<Global> m_global;
  hkArray<Finish> m_finish;
  hkArray<Import> m_imports;
  void *m_pool;
  hkRelocationInfo() : m_pool(0) {}
  ~hkRelocationInfo();
};
class hkPlatformObjectWriter : public hkReferencedObject {
public:
  class Cache;
  hkObjectCopier *m_copier;
  Cache *m_cache;
  hkPlatformObjectWriter(const hkStructureLayout &, Cache *, CopierFlags);
  virtual ~hkPlatformObjectWriter();
  virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &);
};
class hkArrayStreamWriter : public hkStreamWriter {
public:
  hkArrayBase<char> *m_arr;
  hkMemoryAllocator &m_allocator;
  int m_offset, m_ownerShip;
  hkArrayStreamWriter(hkArray<char> &arr)
      : m_arr(&arr), m_allocator(hkContainerHeapAllocator::s_alloc), m_offset(0), m_ownerShip(1) {
    m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
    m_arr->begin()[m_arr->getSize()] = 0;
  }
  ~hkArrayStreamWriter() {
    if (!m_ownerShip) {
      hkArrayBase<char> *owned = m_arr;
      if (owned) hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));
    }
  }
  virtual hkBool isOk() const;
  virtual int write(const void *, int);
};
extern unsigned char DAT_143830bfd;
extern int FUN_141a9c7a0(hkStreamWriter *, hkUint64, const hkClass *, const char *, int,
                         const hkRelocationInfo &, int);
class hkObjectSerialize {
public:
  struct GlobalFixup {
    int fromOffset;
    hkUint64 toID, toClassID;
  };
  static int writeObject(hkStreamWriter *, const hkStructureLayout &, hkUint64, const void *, const hkClass &,
                         hkArray<GlobalFixup> &, hkPlatformObjectWriter::Cache *, CopierFlags);
};
// src: PC_PDB_2019 0x141a9b6a0
int hkObjectSerialize::writeObject(hkStreamWriter *s, const hkStructureLayout &destLayout, hkUint64 dataID,
                                   const void *data, const hkClass &klass, hkArray<GlobalFixup> &globalFixups,
                                   hkPlatformObjectWriter::Cache *cache, CopierFlags flags) {
  hkPlatformObjectWriter pw(destLayout, cache, flags);
  hkArray<char> buffer;
  hkArrayStreamWriter asw(buffer);
  hkRelocationInfo reloc;
  pw.writeObject(&asw, data, klass, reloc);
  globalFixups.reserve(globalFixups.getSize() + reloc.m_global.getSize());
  for (int i = 0; i < reloc.m_global.getSize(); ++i) {
    GlobalFixup &fix = globalFixups.expandOne();
    fix.fromOffset = reloc.m_global[i].m_fromOffset;
    fix.toID = reinterpret_cast<hkUint64>(reloc.m_global[i].m_toAddress);
    fix.toClassID = reinterpret_cast<hkUint64>(reloc.m_global[i].m_toClass);
  }
  return FUN_141a9c7a0(s, dataID, &klass, buffer.begin(), buffer.getSize(), reloc,
                       destLayout.m_rules.m_littleEndian != DAT_143830bfd);
}
}   // namespace f4m_141a9b6a0

// @f4 0x141a9b960
namespace f4m_141a9b960 {
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void *buf, int nbytes) = 0;
};

class hkObjectSerialize {
public:
    struct LocalFixup { int fromOffset, toOffset; };
    struct GlobalFixup { int fromOffset; hkUint64 toID, toClassID; };
    static hkUint64 readObject(hkStreamReader *, void *&, unsigned &, hkArray<GlobalFixup> &, hkUint64 &);
};

// src: PC_PDB_2019 0x141a9b960
hkUint64 hkObjectSerialize::readObject(hkStreamReader *s, void *&data, unsigned &dataSize,
                                       hkArray<GlobalFixup> &globalFixups, hkUint64 &klassID) {
    hkUint64 id;
    s->read(&id, sizeof(id));
    if (!s->isOk()) return 0;
    s->read(&klassID, sizeof(klassID));
    if (!s->isOk()) return 0;
    hkArray<LocalFixup> localFixups;
    unsigned numLocal, numGlobal;
    s->read(&numLocal, sizeof(numLocal));
    if (!s->isOk()) return 0;
    localFixups.setSize(numLocal);
    for (unsigned i = 0; i < numLocal; ++i) {
        LocalFixup &f = localFixups[i];
        s->read(&f.fromOffset, 4);
        s->read(&f.toOffset, 4);
        if (!s->isOk()) return 0;
    }
    s->read(&numGlobal, 4);
    if (!s->isOk()) return 0;
    globalFixups.setSize(numGlobal);
    for (unsigned i = 0; i < numGlobal; ++i) {
        GlobalFixup &f = globalFixups[i];
        s->read(&f.fromOffset, 4);
        s->read(&f.toID, 8);
        s->read(&f.toClassID, 8);
        if (!s->isOk()) return 0;
    }
    s->read(&dataSize, 4);
    if (!s->isOk()) return 0;
    char *bytes = hkAllocate<char>(dataSize, HK_MEMORY_CLASS_BASE);
    s->read(bytes, dataSize);
    if (!s->isOk()) {
        hkDeallocate(bytes);
        return 0;
    }
    for (unsigned i = 0; i < numLocal; ++i) {
        const LocalFixup &f = localFixups[i];
        if (f.fromOffset >= 0)
            *reinterpret_cast<void **>(bytes + f.fromOffset) = bytes + f.toOffset;
    }
    data = bytes;
    return id;
}
}   // namespace f4m_141a9b960

// @f4 0x141a9bcb0
namespace f4m_141a9bcb0 {
class hkDisplaySerializeOStream;

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
	enum ObjectCopierFlagBits
	{
		FLAG_NONE = 0x0,
		FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
		FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
	};
	typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
public:
	class Cache;
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
public:
	static int writeObject(hkDisplaySerializeOStream* s,
		hkUchar preObjectToken,
		const void* data,
		const hkClass& klass,
		bool writePacketSize,
		bool recur,
		bool writeClass,
		const hkVtableClassRegistry* classRegistry, hkPlatformObjectWriter::Cache* cache,
		hkObjectCopier::ObjectCopierFlags flags);

	static int writeObject(hkDisplaySerializeOStream* s,
		hkUchar preObjectToken,
		const void* data,
		const hkClass& klass,
		hkPointerMap<const void*, const hkClass*>& writtenObjects,
		bool writePacketSize,
		bool recur,
		bool writeClass,
		const hkVtableClassRegistry* classRegistry, hkPlatformObjectWriter::Cache* cache,
		hkObjectCopier::ObjectCopierFlags flags);
};

// src: PC_PDB_2019 0x141a9bcb0
int hkObjectSerialize::writeObject(hkDisplaySerializeOStream* s,
	hkUchar preObjectToken,
	const void* data,
	const hkClass& klass,
	bool writePacketSize,
	bool recur,
	bool writeClass,
	const hkVtableClassRegistry* classRegistry, hkPlatformObjectWriter::Cache* cache,
	hkObjectCopier::ObjectCopierFlags flags)
{
	hkPointerMap<const void*, const hkClass*> writtenObjects;
	return writeObject(s, preObjectToken, data, klass, writtenObjects, writePacketSize, recur, writeClass, classRegistry, cache, flags);
}
}   // namespace f4m_141a9bcb0

// @f4 0x141a9bd50
namespace f4m_141a9bd50 {
class hkArrayStreamWriter : public hkStreamWriter {
public:
  hkArrayBase<char> *m_arr;
  hkMemoryAllocator &m_allocator;
  int m_offset, m_ownerShip;
  hkArrayStreamWriter(hkArray<char> &arr)
      : m_arr(&arr), m_allocator(hkContainerHeapAllocator::s_alloc),
        m_offset(arr.getSize()), m_ownerShip(1) {
    m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
    m_arr->begin()[m_arr->getSize()] = 0;
  }
  ~hkArrayStreamWriter() {
    if (!m_ownerShip) {
      hkArrayBase<char> *owned = m_arr;
      if (owned)
        hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));
    }
  }
  virtual hkBool isOk() const;
  virtual int write(const void *, int);
  virtual void clear();
};
class hkOArchive {
public:
  hkOArchive(hkStreamWriter *, hkBool);
  virtual ~hkOArchive();
  hkBool isOk() const;
  hkStreamWriter *m_writer;
  char archiveState[32 - 16];
};
class hkStructureLayout {
public:
  struct LayoutRules {
    unsigned char pointerSize, littleEndian, reusePadding,
        emptyBaseOptimization;
  };
  hkStructureLayout(const LayoutRules &);
  LayoutRules m_rules;
};
class hkClass {
public:
  hkBool hasVtable() const;
};
class hkVtableClassRegistry {
public:
  struct Dispatch {
    void *other[6];
    const hkClass *(*getClass)(hkVtableClassRegistry const *, const void *);
  } *vtable;
};
struct GlobalFixup {
  int fromOffset;
  const void *data;
  const hkClass *klass;
};
class hkPlatformObjectWriter {
public:
  class Cache;
};
class hkObjectCopier {
public:
  enum ObjectCopierFlagBits { NoFlags = 0 };
};
typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned> CopierFlags;
class hkDisplaySerializeOStream : public hkOArchive {};
class hkObjectSerialize {
public:
  static int writeObject(hkDisplaySerializeOStream *, unsigned char,
                         const void *, const hkClass &,
                         hkPointerMap<const void *, const hkClass *> &, bool,
                         bool, bool, hkVtableClassRegistry const *,
                         hkPlatformObjectWriter::Cache *, CopierFlags);
};
extern const hkStructureLayout::LayoutRules DAT_142dca2b0;
extern hkVtableClassRegistry const *DAT_145b070a8;
extern hkClass DAT_145b07d70;
extern int FUN_141a9b6a0(hkStreamWriter *, const hkStructureLayout &, hkUlong,
                         const void *, const hkClass &, hkArray<GlobalFixup> &,
                         hkPlatformObjectWriter::Cache *, unsigned);
extern void FUN_1417c5a10(hkOArchive *, unsigned);
extern void FUN_1417c5950(hkOArchive *, unsigned char);
extern int FUN_1417c5ea0(hkOArchive *, const void *, int);

// src: PC_PDB_2019 0x141a9bd50
int hkObjectSerialize::writeObject(
    hkDisplaySerializeOStream *outStream, unsigned char preObjectToken,
    const void *data, const hkClass &klass,
    hkPointerMap<const void *, const hkClass *> &writtenObjects,
    bool writePacketSize, bool recur, bool writeClass,
    hkVtableClassRegistry const *classRegistry,
    hkPlatformObjectWriter::Cache *cache, CopierFlags flags) {
  hkStructureLayout layout(DAT_142dca2b0);
  hkArray<GlobalFixup> fixups;
  if (!classRegistry)
    classRegistry = DAT_145b070a8;
  const hkClass *actual = &klass;
  if (classRegistry && klass.hasVtable()) {
    const hkClass *derived =
        classRegistry->vtable->getClass(classRegistry, data);
    actual = derived;
    if (!actual)
      actual = &klass;
  }
  if (writeClass && !writtenObjects.hasKey(actual) && data != actual)
    writeObject(outStream, preObjectToken, actual, DAT_145b07d70,
                writtenObjects, writePacketSize, true, true, classRegistry,
                cache, flags);
  if (writtenObjects.hasKey(data))
    return 0;
  writtenObjects.insert(data, actual);
  hkArray<char> buffer;
  hkArrayStreamWriter stream(buffer);
  int bytes = FUN_141a9b6a0(&stream, layout, reinterpret_cast<hkUlong>(data),
                            data, *actual, fixups, cache, flags.get());
  if (bytes != buffer.getSize() || bytes < 1)
    return -1;
  int total = bytes + 1;
  if (writePacketSize)
    FUN_1417c5a10(outStream, total);
  FUN_1417c5950(outStream, preObjectToken);
  FUN_1417c5ea0(outStream, buffer.begin(), buffer.getSize());
  if (recur) {
    for (int i = 0; i < fixups.getSize(); ++i) {
      const hkClass *childClass = fixups[i].klass;
      const void *childObject = fixups[i].data;
      if (childClass)
        total += writeObject(outStream, preObjectToken, childObject,
                             *childClass, writtenObjects, writePacketSize, true,
                             writeClass, classRegistry, cache, flags);
    }
  }
  return total;
}
}   // namespace f4m_141a9bd50
