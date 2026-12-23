#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// GetSmartPointer clears an invalid handle before releasing the reference.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template<class T, int MaxLen> class DynamicMemoryManagementPol {};

template<class T, int MaxLen, template<class, int> class Policy>
class BSStringT : public Policy<T, MaxLen> {
public:
  T *pString;
  unsigned short sLen, sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    if (pString)
      MemoryManager::Instance().Deallocate(pString, false);
  }
  const T *c_str() const { return pString ? pString : ""; }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The allocation call passes the policy object first and writes through the third argument.
// @f4-second-body 0x140043110
unsigned __int64 FUN_140043110(DynamicMemoryManagementPol<char, -1> *self, unsigned __int64 uiSize, char *&arpArray) {
  const size_t limit = static_cast<size_t>(-1);
  const size_t size = limit < uiSize ? limit : uiSize;
  arpArray = static_cast<char *>(MemoryManager::Instance().Allocate(size, 0, false));
  return arpArray ? size : 0;
}

// The destination string precedes the source and length limit.
// @f4-second-body 0x140044040
bool FUN_140044040(BSString *self, const char *apString, unsigned __int64 auiMaxLen) {
  size_t length = apString ? strlen(apString) : 0;
  if (!auiMaxLen)
    auiMaxLen = length + 1;
  else
    ++auiMaxLen;
  char *old = self->pString;
  if (auiMaxLen > self->sMaxLen) {
    size_t capacity = FUN_140043110(self, auiMaxLen, self->pString);
    self->sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
    if (self->sMaxLen < auiMaxLen)
      auiMaxLen = self->sMaxLen;
  }
  if (auiMaxLen <= length)
    length = auiMaxLen - 1;
  if (self->pString) {
    if (apString) {
      if (self->sMaxLen >= 1) {
        size_t copied = self->sMaxLen < length ? self->sMaxLen : length;
        if (apString + length > self->pString && self->pString + copied > apString)
          memmove_s(self->pString, copied, apString, length);
        else
          memcpy_s(self->pString, copied, apString, length);
        self->pString[length] = 0;
        self->sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
      } else {
        self->sLen = 0;
      }
    } else if (auiMaxLen) {
      *self->pString = 0;
      self->sLen = 0;
    } else {
      self->pString = 0;
      self->sLen = self->sMaxLen = 0;
    }
    if (old != self->pString && old)
      MemoryManager::Instance().Deallocate(old, false);
  }
  return length != 0;
}

// The destination string precedes the format and argument list.
// @f4-second-body 0x14006e520
int FUN_14006e520(BSString *self, const char *apFormat, va_list aList) {
  char buffer[4096];
  if (strlen(apFormat) > sizeof(buffer))
    const_cast<char *>(apFormat)[sizeof(buffer) - 1] = 0;
  int length = vsprintf_s(buffer, sizeof(buffer), apFormat, aList);
  FUN_140044040(self, buffer, 0);
  return length;
}

// The string object precedes the variable argument list.
// @f4-second-body 0x14006e490
int FUN_14006e490(BSString *self, const char *apFormat, ...) {
  va_list args;
  va_start(args, apFormat);
  int length = FUN_14006e520(self, apFormat, args);
  va_end(args);
  return length;
}

static inline RefPointer GetSmartPointer(const Handle &handle) {
  RefPointer result;
  FUN_14000ac90(handle, result);
  return result;
}

class ParentSpaceNode;
class TeleportLink;
class TeleportPath {
public:
  BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> Spaces;
  BSTArray<TeleportLink, BSTArrayHeapAllocator> Doors;
};
class TESQuestTarget {
public:
  struct REF_DATA {
    TeleportPath _TeleportPath;
    Handle GetReference(bool abAllowPickUpActor) const;
    Handle GetTrackingRef() const;
  };
};
class TESBoundObject : public TESForm {};
class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...);
};
extern ConsoleLog *DAT_1458e0ae0;

// The closure stores a reference to the counter. Its call operator returns a full integer.
struct QuestTargetPrinter {
  unsigned &index;
  int operator()(TESQuestTarget::REF_DATA *apData) const;
};

// src: PC_PDB_2019 0x1405353a0
int QuestTargetPrinter::operator()(TESQuestTarget::REF_DATA *apData) const {
  BSString cRefName, cDoorName;
  Handle horigtargref = apData->GetReference(false);
  Handle htargref = apData->GetReference(true);
  if (htargref.iBits && horigtargref.iBits) {
    RefPointer sptargref;
    FUN_14000ab60(htargref, sptargref);
    RefPointer sporigtargref;
    FUN_14000ab60(horigtargref, sporigtargref);
    if (htargref == horigtargref) {
      FUN_14006e490(&cRefName, "%s (%08X)", sporigtargref->GetFormEditorID(), sporigtargref->GetFormID());
    } else {
      FUN_14006e490(&cRefName, "%s (%08X) (carrying %s (%08X))",
                    sptargref->GetFormEditorID(), sptargref->GetFormID(),
                    sporigtargref->GetFormEditorID(), sporigtargref->GetFormID());
    }
  }
  RefPointer sptrackingRef = GetSmartPointer(apData->GetTrackingRef());
  const unsigned char doorType = 0x20;
  if (sptrackingRef && sptrackingRef->data.pObjectReference->cFormType == doorType) {
    FUN_14006e490(&cDoorName, "%s (%08X)", sptrackingRef->GetFormEditorID(), sptrackingRef->GetFormID());
  } else {
    FUN_140044040(&cDoorName, apData->_TeleportPath.Doors.size || apData->_TeleportPath.Spaces.size
                              ? "Same cell/exterior" : "UNREACHABLE", 0);
  }
  DAT_1458e0ae0->PrintLine("Target %d:  Reference: %s, load door: %s", index,
                            cRefName.c_str(), cDoorName.c_str());
  ++index;
  return 1;
}
