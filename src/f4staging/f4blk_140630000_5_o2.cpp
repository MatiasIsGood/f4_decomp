// src/f4staging/f4blk_140630000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stdint.h>
#include "Setting.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140635090
namespace f4m_140635090 {
// src: PC_PDB_2019 0x140635090

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
};

class hkMemoryRouter {
public:
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;

    static void easyFree(hkMemoryAllocator& a, void* p);
};

struct hkContainerHeapAllocator {
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    int32_t getSize() const {
        return m_size;
    }

    T& operator[](int32_t i) {
        return m_data[i];
    }
};

class HavokError {
public:
    struct hkFileLine {
        char* pFile;
        int64_t iLine;
    };

protected:
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray);
};

void HavokError::KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray) {
    for (int32_t i = 0; i < arArray.getSize(); ++i) {
        hkFileLine item = arArray[i];
        hkMemoryRouter* pRouter = reinterpret_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        hkMemoryRouter::easyFree(*pRouter->m_heap, item.pFile);
    }
}
}   // namespace f4m_140635090

// @f4 0x140635100
namespace f4m_140635100 {
struct ProcessState
{
    virtual ~ProcessState();
};

extern ProcessState* DAT_1459d6df8;

void FUN_140635100()
{
    if (DAT_1459d6df8)
    {
        DAT_1459d6df8->~ProcessState();
        DAT_1459d6df8 = 0;
    }
}
}   // namespace f4m_140635100

// @f4 0x140635130
namespace f4m_140635130 {
// RagdollFurnitureModifier: the singleton object (destroyed through its virtual destructor).
class RagdollFurnitureModifier {
public:
    virtual ~RagdollFurnitureModifier();
};

extern RagdollFurnitureModifier* g_1459d6df8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier,BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>
struct RagdollFurnitureModifierSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void RagdollFurnitureModifierSingleton::KillSDM()
{
    if (g_1459d6df8) {
        g_1459d6df8->~RagdollFurnitureModifier();
        g_1459d6df8 = nullptr;
    }
}
}   // namespace f4m_140635130

// @f4 0x1406352c0
namespace f4m_1406352c0 {
struct SixteenByteElementBuffer
{
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct BufferMemoryAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void FreeBlock(void* data, unsigned int bytes);
};

// src: reasoned name; clears a buffer and frees owned storage containing sixteen-byte elements.
void ClearAndFreeSixteenByteElementBuffer(
    SixteenByteElementBuffer* buffer, BufferMemoryAllocator* allocator)
{
    buffer->size = 0;
    if (buffer->capacityAndFlags >= 0) {
        unsigned int capacity = buffer->capacityAndFlags & 0x3fffffff;
        allocator->FreeBlock(buffer->data, capacity * 16);
    }
    buffer->data = 0;
    buffer->capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_1406352c0

// @f4 0x140635380
namespace f4m_140635380 {
// Reports a Havok assertion through the engine's assert channel, naming the source file without its directory.

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSCoreMessage {
    // src: PC_PDB_2019 0x141b15de0
    void Assert(const char* file, unsigned int line, const char* format, ...);
}

// src: PC_PDB_2019 (class name)
class HavokError {
public:
    // src: PC_PDB_2019 0x140635380
    virtual void assertMessage(const char* what, int id, const char* description, const char* file, int line);
};

// src: PC_PDB_2019 0x140635380
void HavokError::assertMessage(const char* what, int id, const char* description, const char* file, int line)
{
    char message[1024] = "";
    if (what) {
        strcpy_s(message, sizeof(message), what);
    }
    char idText[1024] = "";
    FormatTextBuffer(idText, sizeof(idText), " ID: 0x%X Message: ", id);
    strcat_s(message, sizeof(message), idText);
    if (description) {
        strcat_s(message, sizeof(message), description);
    }

    const char* fileName = 0;
    if (file) {
        const char* separator = strrchr(file, '\\');
        fileName = (separator && separator[1] != '\0') ? separator + 1 : 0;
    }
    BSCoreMessage::Assert(fileName ? fileName : file, line, message);
}
}   // namespace f4m_140635380

// @f4 0x140635490
namespace f4m_140635490 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBodyBase;
struct hknpCollisionCache;

class hknpModifier
{
public:
    virtual void cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                          hknpModifierSharedData const& sharedData,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x140635490
void hknpModifier::cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                            hknpModifierSharedData const& sharedData,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpCollisionCache const* cdCache)
{
}
}   // namespace f4m_140635490

// @f4 0x1406354a0
namespace f4m_1406354a0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpCdBodyBase;
class hknpCollisionCache;

class hknpModifier {
public:
    virtual void cacheReactivatedCallback(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCdBodyBase const& cdBodyA,
        hknpCdBodyBase const& cdBodyB,
        hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x1406354a0
void hknpModifier::cacheReactivatedCallback(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpCdBodyBase const& cdBodyA,
    hknpCdBodyBase const& cdBodyB,
    hknpCollisionCache const* cdCache)
{
}
}   // namespace f4m_1406354a0

// @f4 0x1406354b0
namespace f4m_1406354b0 {
// FUN_1406354b0: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1406354b0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1406354b0();
};

void Object_1406354b0::FUN_1406354b0()
{
    value = 0;
}
}   // namespace f4m_1406354b0

// @f4 0x1406354c0
namespace f4m_1406354c0 {
void FUN_1416dc6e0();

void FUN_1406354c0(void)
{
    FUN_1416dc6e0();
    return;
}
}   // namespace f4m_1406354c0

// @f4 0x1406354d0
namespace f4m_1406354d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1406354d0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1406354d0

// @f4 0x140635530
namespace f4m_140635530 {
extern "C" unsigned __int64 FUN_141654fb0(const char* apString);

class HavokError : public hkReferencedObject
{
public:
    struct hkFileLine
    {
        unsigned __int64 fileHash;
        int line;
    };

    hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;

    virtual void disableReport(const char* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635530
void HavokError::disableReport(const char* apFile, int aiLine)
{
    char pfile[128];
    char pext[32];
    _splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
    strcat_s(pfile, sizeof(pfile), pext);

    hkFileLine ap;
    ap.fileHash = FUN_141654fb0(pfile);
    ap.line = aiLine;
    m_disabledReports.pushBack(ap);
}
}   // namespace f4m_140635530

// @f4 0x140635610
namespace f4m_140635610 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1416dc6e0(void*);

void FUN_140635610(Object* apArg1)
{
    FUN_1416dc6e0(&apArg1->m20);
}
}   // namespace f4m_140635610

// @f4 0x140635620
namespace f4m_140635620 {
class HavokError : public hkError // src: PC_PDB_2019 0x140635620
{
public:
	struct hkFileLine
	{
		const char* m_file;
		int m_line;
	};

	virtual void disableReport(const char* apFile, int aiLine);
	virtual void enableReport(const char* apFile, int aiLine);

	hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;
	hkPointerMap<int, int, hkContainerHeapAllocator> m_disabledAssertIds;
};

// src: PC_PDB_2019 0x140635620
void HavokError::enableReport(const char* apFile, int aiLine)
{
	char pfile[128];
	char pext[32];
	_splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
	strcat_s(pfile, sizeof(pfile), pext);

	for (int i = 0; i < m_disabledReports.getSize(); ++i)
	{
		hkFileLine entry = m_disabledReports[i];
		if (hkString::strCasecmp(pfile, entry.m_file) == 0 && aiLine == entry.m_line)
		{
			hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), const_cast<char*>(entry.m_file));
			m_disabledReports.removeAt(i);
			break;
		}
	}
}
}   // namespace f4m_140635620

// @f4 0x140635760
namespace f4m_140635760 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void FUN_140635760();  // vtable slot 15
    virtual void FUN_140635da0();  // vtable slot 16
    virtual void FUN_140635b60();  // vtable slot 17
    virtual void FUN_140635d90();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::FUN_140635760()
{
}
}   // namespace f4m_140635760

// @f4 0x140635770
namespace f4m_140635770 {
// hkStreamWriter is a Havok stream sink; flush forces pending bytes out.
class hkStreamWriter {
public:
    virtual void flush();
};

// src: PC_PDB_2019 0x140635770
void hkStreamWriter::flush() {}
}   // namespace f4m_140635770

// @f4 0x140635780
namespace f4m_140635780 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_140635780(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_140635780

// @f4 0x140635790
namespace f4m_140635790 {
// src: RTTI .?AVRagdollFurnitureModifier@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class RagdollFurnitureModifier {
public:
    virtual uint32_t FUN_140635790();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t RagdollFurnitureModifier::FUN_140635790()
{
    return 2;
}
}   // namespace f4m_140635790

// @f4 0x1406357a0
namespace f4m_1406357a0 {
// src: PC_PDB_2019 0x1406357a0

class hkError {
public:
    enum Message {
        MESSAGE_NONE = 0
    };

    virtual Message getMinimumMessageLevel();
};

hkError::Message hkError::getMinimumMessageLevel()
{
    return MESSAGE_NONE;
}
}   // namespace f4m_1406357a0

// @f4 0x1406357b0
namespace f4m_1406357b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1406357b0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1406357b0(Owner_1406357b0* p) { return p->value; }
}   // namespace f4m_1406357b0

// @f4 0x1406357c0
namespace f4m_1406357c0 {
void FUN_1416dc990(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1406357c0(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned int auiArg2)
{
	FUN_1416dc990(auiArg0, (int)((unsigned int)auiArg1), (int)((unsigned int)auiArg2));
}
}   // namespace f4m_1406357c0

// @f4 0x1406357d0
namespace f4m_1406357d0 {
uint64_t FUN_141654c00(uint64_t, int32_t);

extern unsigned char DAT_142cbec34[];

void FUN_1406357d0(uint64_t arg1, uint64_t arg2)
{
    uint64_t loopValue1 = arg2;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const int8_t value321 = *reinterpret_cast<const int8_t*>(loopValue2 + reinterpret_cast<uintptr_t>(DAT_142cbec34));
        const uint64_t callResult391 = FUN_141654c00(loopValue1, static_cast<int32_t>(value321));
        loopValue1 = callResult391;
        if (!(loopValue1 == 0)) {
            loopValue1 = (loopValue1 + 1);
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(2))) {
            break;
        }
    }
}
}   // namespace f4m_1406357d0

// @f4 0x140635860
namespace f4m_140635860 {
uint64_t FUN_1416dc990(uint64_t, int64_t, uint32_t);

uint64_t FUN_140635860(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_1416dc990((arg1 + 0x20), static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))), 0);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<uint32_t>(callResult1) == 0);
    return arg2;
}
}   // namespace f4m_140635860

// @f4 0x140635890
namespace f4m_140635890 {
struct FileEntry
{
    const char* name;
    uint64_t id;
};

struct FileFilter
{
    char filterState[0x10];
    FileEntry* entries;
    int32_t count;

    bool FUN_140635890(const char* path, uint32_t id) const;
};

int FUN_141654880(const char* left, const char* right);

bool FileFilter::FUN_140635890(const char* path, uint32_t id) const
{
    if (count)
    {
        char extension[32];
        char fileName[128];
        _splitpath_s(path, 0, 0, 0, 0, fileName, sizeof(fileName), extension, sizeof(extension));
        strcat_s(fileName, sizeof(fileName), extension);

        for (int32_t index = 0; index < count; ++index)
        {
            FileEntry entry = entries[index];
            if (FUN_141654880(fileName, entry.name) == 0 && id == static_cast<uint32_t>(entry.id))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_140635890

// @f4 0x140635970
namespace f4m_140635970 {
// src: PC_PDB_2019 0x140635970
extern "C" int FUN_140635970()
{
    return 0;
}
}   // namespace f4m_140635970

// @f4 0x140635980
namespace f4m_140635980 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput;
    virtual void manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         ManifoldCreatedCallbackInput* __restrict input);
};

// src: PC_PDB_2019 0x140635980
void hknpModifier::manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           ManifoldCreatedCallbackInput* __restrict input)
{
}
}   // namespace f4m_140635980

// @f4 0x140635990
namespace f4m_140635990 {
// Minimal declarations of the types named in the callback signature.
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpManifold;

class hknpModifier
{
public:
    // src: PC_PDB_2019 0x140635990
    virtual void FUN_140635990(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// Virtual function slot 4; the default implementation has no work to do.
void hknpModifier::FUN_140635990(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict manifold)
{
}
}   // namespace f4m_140635990

// @f4 0x1406359a0
namespace f4m_1406359a0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpManifold;

class hknpModifier
{
public:
    virtual void manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x1406359a0
void hknpModifier::manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict manifold)
{
}
}   // namespace f4m_1406359a0

// @f4 0x1406359b0
namespace f4m_1406359b0 {
// src: PC_PDB_2019 0x1437182c0
extern SettingT<INISettingCollection> bDisableHavokAsserts;

// src: PC_PDB_2019 0x1406359b0
class HavokError : public hkError
{
public:
    virtual int message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine);

    // src: PC_PDB_2019
    virtual void disableReport(const char* file, int line);
    virtual void enableReport(const char* file, int line);
    virtual void assertMessage(const char* label, int id, const char* description,
                               const char* file, int line);
    // src: reasoned name from the severity of the message it receives
    virtual void errorMessage(const char* label, int id, const char* description,
                              const char* file, int line);
    // src: PC_PDB_2019
    virtual void warningMessage(const char* label, int id, const char* description,
                                const char* file, int line);
    virtual void programFlowMessage(const char* label, int id, const char* description,
                                    const char* file, int line);

protected:
    // src: PC_PDB_2019 0x140635890
    bool isReportEnabled(const char* file, int line);
};

// src: PC_PDB_2019 0x1406359b0
int HavokError::message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine)
{
    int ret = 1;
    if (aiId == -1) {
        if (!isReportEnabled(apFile, aiLine))
            ret = 0;
    } else {
        if (!isEnabled(aiId))
            ret = 0;
        else if (aMessage == MESSAGE_ASSERT && bDisableHavokAsserts.uValue.b)
            ret = 0;
    }

    if (ret) {
        switch (aMessage) {
        case MESSAGE_REPORT:
            programFlowMessage("Report", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_WARNING:
            warningMessage("Warning", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_ASSERT:
        case MESSAGE_ERROR:
            assertMessage("Assert", aiId, apDescription, apFile, aiLine);
            break;
        default:
            errorMessage("Error", aiId, apDescription, apFile, aiLine);
            break;
        }
    }

    return ret;
}
}   // namespace f4m_1406359b0

// @f4 0x140635aa0
namespace f4m_140635aa0 {
enum hkFileSystemResult {
    HKFS_OK = 0,
    HKFS_FAIL = 1,
    HKFS_UNSUPPORTED = 2
};

class hkFileSystem {
public:
    virtual ~hkFileSystem();
    virtual hkFileSystemResult mkdir(char const* path);
};

// src: PC_PDB_2019 0x140635aa0
hkFileSystemResult hkFileSystem::mkdir(char const* path) {
    return HKFS_UNSUPPORTED;
}
}   // namespace f4m_140635aa0

// @f4 0x140635ab0
namespace f4m_140635ab0 {
class hknpSimulationThreadContext;
struct hknpMotionId
{
    unsigned int m_id;   // 0x00
};
class hkVector4f;

class hknpModifier
{
public:
    virtual void modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                     hknpMotionId motionId,
                                     hkVector4f& gravity);
};

// src: PC_PDB_2019 0x140635ab0
void hknpModifier::modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                       hknpMotionId motionId,
                                       hkVector4f& gravity)
{
}
}   // namespace f4m_140635ab0

// @f4 0x140635ac0
namespace f4m_140635ac0 {
class DispatchInterface140635ac0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_140633990(uint64_t, uint64_t);

extern uint32_t DAT_145b02960;

uint64_t FUN_140635ac0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = DAT_145b02960;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface140635ac0_21*>(value3)->Invoke(0x20);
    if (!(callResult2 == 0)) {
        return FUN_140633990(callResult2, arg2);
    }
    return callResult2;
}
}   // namespace f4m_140635ac0

// @f4 0x140635b00
namespace f4m_140635b00 {
// src: PC_PDB_2019 0x140635b00

class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpModifier
{
public:
    virtual int postCompositeQueryAabb(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpAabbQuery const& aabbQuery,
        hknpShapeQueryInfo const& queryShapeInfo,
        hknpShapeQueryInfo const& targetShapeInfo,
        unsigned int* keys,
        int numKeys,
        int maxNumKeys);
};

int hknpModifier::postCompositeQueryAabb(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpAabbQuery const& aabbQuery,
    hknpShapeQueryInfo const& queryShapeInfo,
    hknpShapeQueryInfo const& targetShapeInfo,
    unsigned int* keys,
    int numKeys,
    int maxNumKeys)
{
    return numKeys;
}
}   // namespace f4m_140635b00

// @f4 0x140635b10
namespace f4m_140635b10 {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                           hknpSolverInfo const& solverInfo,
                                           hknpCdBodyBase const& cdBodyA,
                                           hknpCdBodyBase const& cdBodyB,
                                           hknpManifoldCollisionCache* cache,
                                           hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x140635b10
void hknpModifier::postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                             hknpSolverInfo const& solverInfo,
                                             hknpCdBodyBase const& cdBodyA,
                                             hknpCdBodyBase const& cdBodyB,
                                             hknpManifoldCollisionCache* cache,
                                             hknpStreamContactJacobian* jac)
{
}
}   // namespace f4m_140635b10

// @f4 0x140635b20
namespace f4m_140635b20 {
class hknpSimulationThreadContext;

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                           ContactSolverCallbackInput const& input,
                                           float const& sumContactImpulseUnclipped,
                                           float const& sumContactImpulseClipped);
};

// src: PC_PDB_2019 0x140635b20
void hknpModifier::postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                             ContactSolverCallbackInput const& input,
                                             float const& sumContactImpulseUnclipped,
                                             float const& sumContactImpulseClipped)
{
}
}   // namespace f4m_140635b20

// @f4 0x140635b30
namespace f4m_140635b30 {
class hknpSimulationThreadContext;
class hkVector4f;

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactSolve(hknpSimulationThreadContext const& tl,
                                  ContactSolverCallbackInput const& input,
                                  hkVector4f const& contactImpulses,
                                  float frictionFactor);
};

// src: PC_PDB_2019 0x140635b30
void hknpModifier::postContactSolve(hknpSimulationThreadContext const& tl,
                                    ContactSolverCallbackInput const& input,
                                    hkVector4f const& contactImpulses,
                                    float frictionFactor)
{
}
}   // namespace f4m_140635b30

// @f4 0x140635b40
namespace f4m_140635b40 {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
struct hknpManifold;
struct hknpContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                          hknpSolverInfo const& solverInfo,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpManifoldCollisionCache const* cache,
                                          hknpManifold const* manifold,
                                          hknpContactJacobian* jacobian,
                                          int mxJacIdx);
};

// src: PC_PDB_2019 0x140635b40
void hknpModifier::postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                            hknpSolverInfo const& solverInfo,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpManifoldCollisionCache const* cache,
                                            hknpManifold const* manifold,
                                            hknpContactJacobian* jacobian,
                                            int mxJacIdx)
{
}
}   // namespace f4m_140635b40

// @f4 0x140635b50
namespace f4m_140635b50 {
class HavokError {
public:
    virtual void programFlowMessage(char const* apWhat, int, char const* apDescription, char const* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635b50
void HavokError::programFlowMessage(char const* apWhat, int, char const* apDescription, char const* apFile, int aiLine) {}
}   // namespace f4m_140635b50

// @f4 0x140635b60
namespace f4m_140635b60 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void FUN_140635760();  // vtable slot 15
    virtual void FUN_140635da0();  // vtable slot 16
    virtual void FUN_140635b60();  // vtable slot 17
    virtual void FUN_140635d90();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::FUN_140635b60()
{
}
}   // namespace f4m_140635b60

// @f4 0x140635b70
namespace f4m_140635b70 {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

void FUN_140635b70(Array* array, const Entry* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry)
        *entry = *source;
    ++array->count;
}
}   // namespace f4m_140635b70

// @f4 0x140635bd0
namespace f4m_140635bd0 {
void FUN_1416dcbc0(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_140635bd0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_1416dcbc0(auiArg0, auiArg1, (int)((unsigned int)auiArg2));
	return auiArg1;
}
}   // namespace f4m_140635bd0

// @f4 0x140635bf0
namespace f4m_140635bf0 {
struct Obj_140635bf0
{
    int FUN_140635bf0();
};

int Obj_140635bf0::FUN_140635bf0()
{
    return 2;
}
}   // namespace f4m_140635bf0

// @f4 0x140635c50
namespace f4m_140635c50 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();

protected:
    virtual void deleteThisReferencedObject() const;

public:
    uint16_t GetMemorySize() const { return m_memSize; }

    void removeReference() const
    {
        if (GetMemorySize() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                RefCountWord word;
                word.raw = static_cast<uint32_t>(oldValue);
                word.bits.count = word.bits.count - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    // Lower half: reference count; upper half: allocation size (0 for objects that are not heap allocated).
    union RefCountWord {
        uint32_t raw;
        struct {
            uint32_t count : 16;
            uint32_t size : 16;
        } bits;
    };

    union {
        mutable uint32_t m_memSizeAndRefCount;  // 08
        struct {
            uint16_t m_refCount;  // 08
            uint16_t m_memSize;   // 0A
        };
    };
};

class hkError : public hkReferencedObject {
};

// hkSingleton<hkError>::s_instance
extern hkError* DAT_145b03130;

template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* p);
};

// src: PC_PDB_2019 0x140635c50
template <>
void hkSingleton<hkError>::replaceInstance(hkError* p)
{
    if (DAT_145b03130) {
        DAT_145b03130->removeReference();
    }
    DAT_145b03130 = p;
}
}   // namespace f4m_140635c50

// @f4 0x140635cb0
namespace f4m_140635cb0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkFileSystem : public hkReferencedObject {};
extern hkFileSystem* DAT_145b03138;   // hkSingleton<hkFileSystem>::s_instance
template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 0x140635cb0
template <>
void hkSingleton<hkFileSystem>::replaceInstance(hkFileSystem* t) {
    if (DAT_145b03138)
        DAT_145b03138->removeReference();
    DAT_145b03138 = t;
}
}   // namespace f4m_140635cb0

// @f4 0x140635d20
namespace f4m_140635d20 {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void sectionEnd();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d20
void hkError::sectionEnd()
{
}
}   // namespace f4m_140635d20

// @f4 0x140635d30
namespace f4m_140635d30 {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void FUN_140635d30();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d30
void hkError::FUN_140635d30()
{
}
}   // namespace f4m_140635d30

// @f4 0x140635d40
namespace f4m_140635d40 {
struct Object;
struct Local20;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

struct Local20
{
	char pad00[0x8];
};

extern char DAT_14382a4d0[];
void FUN_1416dcbc0(void*, void*, unsigned __int64);
void FUN_1416dca50(void*, void*, unsigned __int64, unsigned int);

void FUN_140635d40(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	if ((unsigned char)auiArg2)
	{
	FUN_1416dcbc0(&apThis->k20, &kLocal20, (int)((unsigned int)auiArg1));
	return;
	}
	FUN_1416dca50(&apThis->k20, DAT_14382a4d0, (int)((unsigned int)auiArg1), 1);
}
}   // namespace f4m_140635d40

// @f4 0x140635d80
namespace f4m_140635d80 {
// src: PC_PDB_2019 (HavokError), 48 bytes
class HavokError {
public:
    virtual void warningMessage(const char* apWhat, int, const char* apDescription,
                                const char* apFile, int aiLine);
};

// Nothing to report through the error handler.
// src: PC_PDB_2019 0x140635d80
void HavokError::warningMessage(const char* apWhat, int, const char* apDescription,
                                const char* apFile, int aiLine)
{
}
}   // namespace f4m_140635d80

// @f4 0x140635d90
namespace f4m_140635d90 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void FUN_140635760();  // vtable slot 15
    virtual void FUN_140635da0();  // vtable slot 16
    virtual void FUN_140635b60();  // vtable slot 17
    virtual void FUN_140635d90();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::FUN_140635d90()
{
}
}   // namespace f4m_140635d90

// @f4 0x140635da0
namespace f4m_140635da0 {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void FUN_140635760();  // vtable slot 15
    virtual void FUN_140635da0();  // vtable slot 16
    virtual void FUN_140635b60();  // vtable slot 17
    virtual void FUN_140635d90();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::FUN_140635da0()
{
}
}   // namespace f4m_140635da0

// @f4 0x140635db0
namespace f4m_140635db0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140635db0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140635db0

// @f4 0x140635dd0
namespace f4m_140635dd0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140635dd0(void **item);
};

bool HolderStub::FUN_140635dd0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140635dd0

// @f4 0x140635e10
namespace f4m_140635e10 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_140635e10(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_140635e10

// @f4 0x140635e30
namespace f4m_140635e30 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140635e30(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140635e30

// @f4 0x140635e50
namespace f4m_140635e50 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140635e50(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140635e50

// @f4 0x140635eb0
namespace f4m_140635eb0 {
// FUN_140635eb0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140635eb0;

class Checker_140635eb0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140635eb0* a_item);  // 20
};

struct Callback_140635eb0 {
    bool*              result;   // 00
    Checker_140635eb0* checker;  // 08

    uint32_t FUN_140635eb0(void* a_key, Item_140635eb0* a_item);
};

uint32_t Callback_140635eb0::FUN_140635eb0(void* a_key, Item_140635eb0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140635eb0
