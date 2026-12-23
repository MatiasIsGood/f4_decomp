// src/f4staging/f4blk_141b50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141b5c980
namespace f4m_141b5c980 {
extern "C" void FUN_141b69580(void* self, void* a, uint32_t b);
extern "C" int FUN_141b60a00(void* self, void* a);

extern "C" bool FUN_141b5c980(void* a, void* b)
{
    uint8_t local[8];
    FUN_141b69580(local, a, 0);
    return FUN_141b60a00(b, local) == 0;
}
}   // namespace f4m_141b5c980

// @f4 0x141b5c9e0
namespace f4m_141b5c9e0 {
enum ARCHIVE_TYPE {
};

// One entry of the extension -> archive type table searched below: the extension without its dot, then its type.
struct ArchiveExtensionType {
    char acExtension[4];
    ARCHIVE_TYPE eType;
};

// The extension table (29 entries: "kf", "nif", "egm", ...).
extern ArchiveExtensionType DAT_143846dd0[];

class ArchiveManager {
public:
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char* apExtension);
};

// src: PC_PDB_2019 0x141b5c9e0
ARCHIVE_TYPE ArchiveManager::GetArchiveTypeFromFileExtension(const char* apExtension) {
    unsigned int uiLow = 0;
    unsigned int uiHigh = 29;
    if (*apExtension == '.') {
        ++apExtension;
    } else if (apExtension[1] == '.') {
        apExtension += 2;
    }

    unsigned int uiHalf;
    unsigned int uiMid;
    int iResult;
    do {
        uiHalf = (uiHigh - uiLow) >> 1;
        uiMid = uiHalf + uiLow;
        iResult = _stricmp(apExtension, DAT_143846dd0[uiMid].acExtension);
        if (iResult > 0) {
            uiLow = uiMid;
        } else if (iResult < 0) {
            uiHigh = uiMid;
        } else {
            break;
        }
    } while (uiHalf != 0);

    if (iResult == 0) {
        return DAT_143846dd0[uiMid].eType;
    }
    return static_cast<ARCHIVE_TYPE>(0x100);
}
}   // namespace f4m_141b5c9e0

// @f4 0x141b5ca80
namespace f4m_141b5ca80 {
// Always false (a trivial override).
bool FUN_141b5ca80()
{
    return false;
}
}   // namespace f4m_141b5ca80

// @f4 0x141b5ca90
namespace f4m_141b5ca90 {
class NiRefObject {
public:
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() { long cnt = _InterlockedDecrement(&m_uiRefCount); if (cnt == 0) DeleteThis(); }
    volatile long m_uiRefCount;
};

class ArchiveFileBase {
public:
    virtual ~ArchiveFileBase() throw() {}
    uint8_t unk8[0x1a8];
};

class ArchiveManager;

class Archive : public ArchiveFileBase, public NiRefObject {
protected:
    
    
public:
    uint32_t unk1c0;
    uint32_t unk1c4;
    uint32_t unk1c8;
    uint32_t uiFlags;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& sp) throw() : m_pObject(sp.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class T>
class ArchiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const throw() { T* first = 0; if (size) first = static_cast<T*>(data); return first; }
    T* end() const throw() { T* last = 0; if (size) last = static_cast<T*>(data) + size; return last; }
};

void FUN_141b5e5c0(Archive* a) throw();
void FUN_141b5e690(Archive* a, bool preserveOffsets) throw();
extern uint32_t DAT_143846dbc;
extern uint32_t DAT_143846dc0;
extern uint32_t DAT_143846dc4;
extern ArchiveArray<NiPointer<Archive> >* DAT_145c052f8;

class ArchiveManager {
public:
    static void CleanupArchiveStringsAfterStartup() throw();
};

// src: PC_PDB_2019 0x141b5ca90
void ArchiveManager::CleanupArchiveStringsAfterStartup() throw()
{
    ArchiveArray<NiPointer<Archive> >* arr = DAT_145c052f8;
    if (!arr) return;
    struct It { NiPointer<Archive>* p; };
    It it = { arr->begin() }, *pit = &it;
    NiPointer<Archive>* end = arr->end();
    for (; pit->p != end; ++pit->p) {
        Archive* pArch = pit->p->m_pObject;
        NiPointer<Archive> spArchive = *pit->p;
        bool keepDirs = DAT_143846dbc == 1 ? ((pArch->uiFlags >> 3) & 1) != 0 : DAT_143846dbc != 0;
        if (!keepDirs)
            FUN_141b5e5c0(pArch);
        bool keepNames = DAT_143846dc0 == 1 ? ((pArch->uiFlags >> 4) & 1) != 0 : DAT_143846dc0 != 0;
        if (!keepNames) {
            uint32_t offsets = DAT_143846dc4;
            bool keepOffsets = offsets == 1 ? ((pArch->uiFlags >> 5) & 1) != 0 : offsets != 0;
            FUN_141b5e690(pArch, keepOffsets);
        }
    }
}
}   // namespace f4m_141b5ca90

// @f4 0x141b5cbc0
namespace f4m_141b5cbc0 {
extern uint64_t DAT_145c051d0;

void FUN_141b5cbc0()
{
    DAT_145c051d0 = 0x20000;
}
}   // namespace f4m_141b5cbc0
