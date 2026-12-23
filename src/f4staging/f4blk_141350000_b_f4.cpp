// src/f4staging/f4blk_141350000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x14135b850
namespace f4m_14135b850 {
class BSFixedString
{
public:
    BSFixedString();    // src: PC_PDB_2019 0x141b41ca0
    ~BSFixedString();   // src: PC_PDB_2019 0x141b41e60

    const char* data;
};

class PlayerCharacter : public Actor
{
};

// The player.
extern PlayerCharacter* DAT_1459d6fd0;

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };

    // src: RTTI
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();            // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();   // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& a_message) const = 0;   // src: reasoned name
    };

    namespace Internal
    {
        // src: RTTI
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T a_source) : source(a_source) {}

            virtual void GetErrorMsg(BSFixedString& a_message) const;

            T source;
            BSFixedString cachedMessage;
        };
    }

    class IVirtualMachine
    {
    public:
        // src: PC_PDB_2019 0x141361ec0 / 0x141361f50
        template <class T>
        void PostErrorToLogger(T& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const;

        virtual void Unk00() = 0;
        virtual void Unk01() = 0;
        virtual void Unk02() = 0;
        virtual void Unk03() = 0;
        virtual void Unk04() = 0;
        virtual void Unk05() = 0;
        virtual void Unk06() = 0;
        virtual void Unk07() = 0;
        virtual void Unk08() = 0;
        virtual void Unk09() = 0;
        virtual void Unk0A() = 0;
        virtual void Unk0B() = 0;
        virtual void Unk0C() = 0;
        virtual void Unk0D() = 0;
        virtual void Unk0E() = 0;
        virtual void Unk0F() = 0;
        virtual void Unk10() = 0;
        virtual void Unk11() = 0;
        virtual void Unk12() = 0;
        virtual void Unk13() = 0;
        virtual void Unk14() = 0;
        virtual void Unk15() = 0;
        virtual void Unk16() = 0;
        virtual void Unk17() = 0;
        virtual void Unk18() = 0;
        virtual void Unk19() = 0;
        virtual void Unk1A() = 0;
        virtual void Unk1B() = 0;
        virtual void Unk1C() = 0;
        virtual void Unk1D() = 0;
        virtual void Unk1E() = 0;
        virtual void Unk1F() = 0;
        virtual void Unk20() = 0;
        virtual void Unk21() = 0;
        virtual void Unk22() = 0;
        virtual void Unk23() = 0;
        virtual void Unk24() = 0;
        virtual void Unk25() = 0;
        virtual void Unk26() = 0;
        virtual void Unk27() = 0;
        virtual void Unk28() = 0;
        virtual void Unk29() = 0;
        virtual void Unk2A() = 0;
        virtual void Unk2B() = 0;
        virtual void Unk2C() = 0;
        virtual void Unk2D() = 0;
        virtual void Unk2E() = 0;
        virtual void Unk2F() = 0;
        virtual void Unk30() = 0;
        virtual void Unk31() = 0;
        virtual void Unk32() = 0;
        virtual void Unk33() = 0;
        virtual void Unk34() = 0;
        virtual void Unk35() = 0;
        virtual void Unk36() = 0;
        virtual void Unk37() = 0;
        virtual void Unk38() = 0;
        virtual void Unk39() = 0;
        virtual void Unk3A() = 0;

        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, ErrorLogger::Severity a_severity) const = 0;
    };
}

namespace GameScript
{
    bool CheckDetectionLOSValid(Actor* a_actor, TESObjectREFR* a_target, BSScript::IVirtualMachine* a_vm, uint32_t a_stackID);
}

// src: PC_PDB_2019 0x14135b850
bool GameScript::CheckDetectionLOSValid(Actor* a_actor, TESObjectREFR* a_target, BSScript::IVirtualMachine* a_vm, uint32_t a_stackID)
{
    if (a_actor) {
        if (a_target) {
            Actor* targetActor = a_target->cFormType == 0x41 ? static_cast<Actor*>(a_target) : 0;
            bool targetIsActor = targetActor != 0;
            if (!targetIsActor) {
                if (a_actor != DAT_1459d6fd0) {
                    a_vm->PostErrorToLogger("Non-player actors cannot request detection-based LOS to a non-actor", a_stackID, BSScript::ErrorLogger::kError);
                } else {
                    return true;
                }
            }
            return targetIsActor;
        }
        a_vm->PostErrorToLogger("Cannot check for detection LOS with a None target", a_stackID, BSScript::ErrorLogger::kError);
        return false;
    }
    a_vm->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check for detection LOS from a None actor"), a_stackID, BSScript::ErrorLogger::kError);
    return false;
}
}   // namespace f4m_14135b850

// @f4 0x14135b960
namespace f4m_14135b960 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


namespace BSStorageDefs {
// src: PC_PDB_2019 BSStorageDefs::ErrorCode
enum ErrorCode {
    kSuccess = 0
};
}

// A stream of bytes.  src: PC_PDB_2019 BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, void* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const void* apBuffer);
};

// A form ID packed into three bytes.  src: PC_PDB_2019 BGSNumericIDIndex
class BGSNumericIDIndex {
public:
    BGSNumericIDIndex() : cData1(0), cData2(0), cData3(0) {}

    void SetNumericID(unsigned int auiID);

    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

namespace GameScript {
bool WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID);
bool SaveObjectReferenceHandle(BSStorage& arkStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahObj);
}

// Writes a form ID as its three-byte index.  src: PC_PDB_2019 0x141359470
inline bool GameScript::WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID)
{
    BGSNumericIDIndex formIDIndex;
    formIDIndex.SetNumericID(auiFormID);
    return arkStorage.Write(3, &formIDIndex) == BSStorageDefs::kSuccess;
}

// Writes the form ID of the handle's reference, or 0 when it has none.
// src: PC_PDB_2019 0x14135b960
bool GameScript::SaveObjectReferenceHandle(BSStorage& arkStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahObj)
{
    NiPointer<TESObjectREFR> pobjToMove;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahObj, pobjToMove);
    return WriteFormIDToSave(arkStorage, pobjToMove ? pobjToMove->iFormID : 0);
}
}   // namespace f4m_14135b960

// @f4 0x14135baf0
namespace f4m_14135baf0 {
struct BSTSmartPointerIntrusiveRefCount;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned int *) throw();
extern void FUN_141b0f2e0(MemoryManager *, void *, bool) throw();

struct BSFixedString {
    const char *entry;
};
extern const char *FUN_141b41fe0(const BSFixedString *) throw();

namespace BSScript {
class Object {
public:
    unsigned DecRef() throw();
    ~Object() throw();
    static void operator delete(void *memory) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), memory, false);
    }
};
}

extern unsigned FUN_1426ed210(BSScript::Object *) throw();
extern void FUN_1426ebfa0(BSScript::Object *) throw();

template <class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    T *operator->() const throw() { return ptr; }
    ~BSTSmartPointer() throw() {
        T *current = ptr;
        if (current && !current->DecRef()) delete current;
    }
};

namespace BSScript {
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    long refCount;
    BSFixedString name;
};

struct TypeInfo {
    unsigned __int64 type;
};

struct Variable {
    TypeInfo varType;
    unsigned __int64 value;
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy() throw();
    virtual bool HandleIsLoaded(unsigned id, unsigned __int64 handle) throw();
    virtual void pad2() throw();
    virtual void pad3() throw();
    virtual void pad4() throw();
    virtual void pad5() throw();
    virtual unsigned __int64 GetInvalidHandle() throw();
};

class ObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine() throw();
    virtual void pad1() throw();
    virtual void pad2() throw();
    virtual void pad3() throw();
    virtual void pad4() throw();
    virtual void pad5() throw();
    virtual void pad6() throw();
    virtual void pad7() throw();
    virtual void pad8() throw();
    virtual void pad9() throw();
    virtual void pad10() throw();
    virtual void pad11() throw();
    virtual bool GetTypeForName(const BSFixedString &, unsigned *) throw();
    virtual void pad13() throw();
    virtual void pad14() throw();
    virtual void pad15() throw();
    virtual void pad16() throw();
    virtual void pad17() throw();
    virtual void pad18() throw();
    virtual void pad19() throw();
    virtual void pad20() throw();
    virtual void pad21() throw();
    virtual void pad22() throw();
    virtual bool CreateObject(const BSFixedString &, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &) throw();
    virtual void pad24() throw();
    virtual void pad25() throw();
    virtual void pad26() throw();
    virtual void pad27() throw();
    virtual void pad28() throw();
    virtual void pad29() throw();
    virtual void pad30() throw();
    virtual bool GetObjectForHandle(unsigned __int64, const char *, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> *, bool) throw();
    virtual void pad32() throw();
    virtual void pad33() throw();
    virtual void pad34() throw();
    virtual void pad35() throw();
    virtual void pad36() throw();
    virtual void pad37() throw();
    virtual void pad38() throw();
    virtual void pad39() throw();
    virtual void pad40() throw();
    virtual void pad41() throw();
    virtual void pad42() throw();
    virtual void pad43() throw();
    virtual void pad44() throw();
    virtual void pad45() throw();
    virtual void pad46() throw();
    virtual void pad47() throw();
    virtual void pad48() throw();
    virtual void pad49() throw();
    virtual void pad50() throw();
    virtual IObjectHandlePolicy *GetHandlePolicy() throw();
    virtual void pad52() throw();
    virtual ObjectBindPolicy *GetObjectBindPolicy() throw();
};
}

extern const char *FUN_141b41fe0(const BSFixedString *) throw();
extern BSScript::TypeInfo *FUN_1426fcb40(BSScript::TypeInfo *, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, bool) throw();
extern void FUN_1426f0960(BSScript::Variable *) throw();
extern void FUN_1426ef120(BSScript::Variable *, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) throw();
extern void FUN_1426e3bc0(BSScript::ObjectBindPolicy *, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, unsigned __int64) throw();

namespace GameScript {
// src: PC_PDB_2019 0x14135baf0
bool CreateVarFromValue(unsigned __int64 ahObjToConvert,
                        const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apTargetType,
                        BSScript::IVirtualMachine &arVM, BSScript::Variable &arVarOut)
{
    unsigned uinativeTypeID = 0;
    bool bNative = arVM.GetTypeForName(apTargetType->name, &uinativeTypeID);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pnewObj;
    bool bResult;
    BSScript::IObjectHandlePolicy &rkPolicy = *arVM.GetHandlePolicy();
    if (ahObjToConvert == rkPolicy.GetInvalidHandle()) {
        bResult = true;
    } else {
        const char *name = FUN_141b41fe0(&apTargetType->name);
        if (arVM.GetObjectForHandle(ahObjToConvert, name, !bNative, &pnewObj, false) && pnewObj.ptr) {
            bResult = true;
        } else {
            bResult = false;
            if (bNative) {
                if (arVM.GetHandlePolicy()->HandleIsLoaded(uinativeTypeID, ahObjToConvert)
                    && arVM.CreateObject(apTargetType->name, pnewObj) && pnewObj.ptr) {
                    bResult = true;
                    FUN_1426e3bc0(arVM.GetObjectBindPolicy(), pnewObj, ahObjToConvert);
                }
            }
        }
    }
    if (bResult) {
        BSScript::TypeInfo kInfo;
        BSScript::TypeInfo newType = *FUN_1426fcb40(&kInfo, apTargetType, false);
        BSScript::Variable kOld;
        kOld.varType = arVarOut.varType;
        arVarOut.varType = newType;
        kOld.value = arVarOut.value;
        arVarOut.value = 0;
        FUN_1426f0960(&kOld);
        FUN_1426ef120(&arVarOut, pnewObj);
    }
    return bResult;
}
}
}   // namespace f4m_14135baf0

// @f4 0x14135bd00
namespace f4m_14135bd00 {
struct Node135bd00 {
    uint8_t unk00[0x14];
    uint32_t id14;
    uint8_t unk18[2];
    uint8_t b1a;
};

struct Str135bd00 {
    void* p;
    Str135bd00() : p(0) {}
    void Init(const void* src);
};

extern void FUN_14270a120(void* p);
extern void FUN_14270a140(void* p);
extern void FUN_141b41ca0(void* s);
extern void FUN_141b41e60(void* s);

struct MsgBase {
    void* vftable;
    void* ptr;
    MsgBase(void* vt, void* p) : vftable(vt), ptr(p) {}
};

struct Obj135bd00 {
    // 0x1e8 / 8 = 61
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void vfn1e8(void* msg, uint32_t level);
};

extern BSSpinLock DAT_145add290;
extern uint8_t DAT_145add2c4;
extern uint32_t DAT_145add2c0;
extern char* DAT_143811148;
extern void* DAT_142d919b8;
extern void* DAT_142d919d0;
extern void* DAT_142d919e8;

extern Node135bd00* FUN_140153500(const char* name, uint8_t type);

struct Msg1 {
    void* vt;
    void* ptr;
    uint8_t unk10[8];
    Msg1() {
        FUN_14270a120(this);
    }
    void Init(void* v, void* p) {
        vt = v;
        ptr = p;
        FUN_141b41ca0(unk10);
    }
    ~Msg1() {
        FUN_141b41e60(unk10);
        FUN_14270a140(this);
    }
};

// src: PC_PDB_2019 0x14135bd00
uint32_t fn_14135bd00(Obj135bd00* self) {
    DAT_145add290.Lock();
    if (!DAT_145add2c4) {
        const char* name = DAT_143811148;
        DAT_145add2c4 = 1;
        if (name && *name) {
            Node135bd00* n = FUN_140153500(name, 0x2c);
            if (n) {
                if (n->b1a == 0x50) {
                    DAT_145add2c0 = n->id14;
                    Node135bd00* s = n;
                    Msg1 m;
                    m.Init(&DAT_142d919b8, &s);
                    self->vfn1e8(&m, 0);
                } else {
                    Node135bd00* s = n;
                    Msg1 m;
                    m.Init(&DAT_142d919d0, &s);
                    self->vfn1e8(&m, 2);
                }
            } else {
                const char* s = name;
                Msg1 m;
                m.Init(&DAT_142d919e8, &s);
                self->vfn1e8(&m, 2);
            }
        }
    }
    uint32_t res = DAT_145add2c0;
    DAT_145add290.Unlock();
    return res;
}
}   // namespace f4m_14135bd00
