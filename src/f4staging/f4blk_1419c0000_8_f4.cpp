// src/f4staging/f4blk_1419c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419c8e00
namespace f4m_1419c8e00 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) throw()
      : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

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
class hkRelocationInfo;
class hkObjectCopier {
public:
  virtual ~hkObjectCopier();
  char m_layouts[0x14];
  hkBool m_byteSwap;
  virtual hkResult copyObject(const void *, const hkClass &, hkStreamWriter *,
                              const hkClass &, hkRelocationInfo &);

private:
  void saveBody(const void *, const hkClass &, hkOArchive &, const hkClass &,
                hkLocalArray<char> &);
  void saveExtras(const void *, const hkClass &, hkOArchive &, const hkClass &,
                  int, int, hkRelocationInfo &, hkLocalArray<char> &, int);
};
extern void FUN_1419caed0(hkStreamWriter *, int);
// src: PC_PDB_2019 0x1419c8e00
hkResult hkObjectCopier::copyObject(const void *object, const hkClass &source,
                                    hkStreamWriter *writer,
                                    const hkClass &target,
                                    hkRelocationInfo &relocations) {
  hkLocalArray<char> bytes(1024), flags(16);
  hkArrayStreamWriter stream(bytes);
  hkOArchive archive(&stream, m_byteSwap);
  int bodyStart = writer->tell();
  saveBody(object, source, archive, target, flags);
  writer->write(bytes.begin(), bytes.getSize());
  FUN_1419caed0(writer, 16);
  stream.hkArrayStreamWriter::clear();
  int extrasStart = writer->tell();
  saveExtras(object, source, archive, target, bodyStart, extrasStart,
             relocations, flags, 0);
  writer->write(bytes.begin(), bytes.getSize());
  FUN_1419caed0(writer, 16);
  stream.hkArrayStreamWriter::clear();
  return archive.isOk() ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_1419c8e00
