#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
template <>
inline void hkArray<char, hkContainerTempAllocator>::clearAndDeallocate() {
  _clearAndDeallocate(DAT_14382a4c8);
}

class hkClass {
public:
  hkBool isSuperClass(const hkClass &) const;
  const char *getName() const;
};
class hkResourceBase : public hkReferencedObject {
public:
  enum Type { RESOURCE, CONTAINER };
  virtual Type getType() const = 0;
  virtual const char *getName(hkStringBuf &) const = 0;
};
class hkResourceHandle : public hkResourceBase {
public:
  virtual void setName(const char *) = 0;
  virtual void *getObject() const = 0;
  virtual const hkClass *getClass() const = 0;
};
class hkMemoryResourceHandle : public hkResourceHandle {};
class hkResourceContainer : public hkResourceBase {
public:
  virtual hkResourceHandle *createResource(const char *, void *,
                                           const hkClass *) = 0;
  virtual void destroyResource(hkResourceHandle *) = 0;
  virtual int getNumResources() const = 0;
  virtual hkResourceHandle *
  findResourceByName(const char *, const hkClass *,
                     const hkResourceHandle *) const = 0;
};
class hkMemoryResourceContainer : public hkResourceContainer {
  hkStringPtr m_name;
  hkMemoryResourceContainer *m_parent;
  hkArray<hkRefPtr<hkMemoryResourceHandle>> m_resourceHandles;

public:
  virtual hkResourceHandle *findResourceByName(const char *, const hkClass *,
                                               const hkResourceHandle *) const;
};
extern int FUN_1416ddfb0(int, const char *, const char *, int);
// src: PC_PDB_2019 0x141ef8690
hkResourceHandle *hkMemoryResourceContainer::findResourceByName(
    const char *objectName, const hkClass *klass,
    const hkResourceHandle *prevObject) const {
  int i = 0;
  while (prevObject && i < m_resourceHandles.getSize() &&
         m_resourceHandles[i++].val() != prevObject) {
    // Resume the search just after the previous handle.
  }
  for (; i < m_resourceHandles.getSize(); ++i) {
    hkResourceHandle *handle = m_resourceHandles[i].val();
    if (objectName) {
      hkStringBuf nameBuffer;
      if (hkString::strCmp(objectName, handle->getName(nameBuffer)))
        continue;
    }
    if (!klass)
      return handle;
    const hkClass *actual = handle->getClass();
    if (klass == actual || klass->isSuperClass(*actual))
      return handle;
    if (objectName) {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      const char *actualName = actual->getName();
      const char *expectedName = klass->getName();
      ostr << "Class mismatch, cannot resolve link: " << expectedName
           << " != " << actualName;
      FUN_1416ddfb0(0xf034ed22, assertBuf,
                    "ResourceDatabase\\hkResourceHandle.cpp", 312);
      return 0;
    }
  }
  return 0;
}
