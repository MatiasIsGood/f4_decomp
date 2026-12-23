// src/f4staging/f4blk_141c00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c0c090
namespace f4m_141c0c090 {
// The per-thread scratch flag at TLS offset 0x9c0.  src: reasoned name (TLS family)
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

// Finishes the manager's one-time initialisation.  src: traced callee
extern "C" void FUN_141b0f450(void* heap, int32_t* state);

// Constructs the controller manager in the given storage and returns it.  src: RTTI
// (the constructor stores ??_7NiControllerManager@@6B@)
extern "C" void* FUN_141c0f8a0(void* memory);

// Binds the new manager to the owner.  src: traced callee
extern "C" void FUN_141c0c150(void* self, void* manager, void* arg);

// Holds the thread flag while the manager is built.  src: reasoned name
struct ThreadFlagGuard {
    int32_t saved;
};

// Creates a controller manager under the thread's busy flag and hands it to the
// owner.  src: reasoned name
void* FUN_141c0c090(void* self, void* arg)
{
    ThreadFlagGuard guard;
    guard.saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x74;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* memory = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0xc8, 0, false);
    void* manager = memory ? FUN_141c0f8a0(memory) : NULL;

    FUN_141c0c150(self, manager, arg);

    DAT_146a8c9c0 = guard.saved;
    return manager;
}
}   // namespace f4m_141c0c090

// @f4 0x141c0c150
namespace f4m_141c0c150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x2];
    unsigned short m5a; // +0x5a
    uint8_t pad5c[0x4c];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x17];
    Object4* mc0; // +0xc0
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x17];
    Object6* mc0; // +0xc0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual Object5* vf26(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_141ba6410(void*, void*, void*);
void* FUN_141c0d3e0(void*, void*, void*, int);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_141c0c150(Object* apArg1, Object2* apArg2, void* apArg3)
{
    FUN_141ba6410(apArg1, apArg2, apArg3);
    apArg2->ma8 = apArg1->ma8;
    int value9 = 0;
    if (0 < apArg1->m5a)
    {
        int cur = 0;
        do
        {
            if ((((void**)apArg1->m50)[(unsigned int)cur]) != 0)
            {
                Object3* sub = (Object3*)(((void**)apArg1->m50)[(unsigned int)cur]);
                void* result2 = sub->vf26(apArg3);
                if ((DAT_1458d4178 & 1) == 0)
                {
                    DAT_1458d4178 = DAT_1458d4178 | 1;
                    FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
                    FUN_142936bcc(FUN_142b57d10);
                }
                FUN_141c0d3e0(apArg2, result2, DAT_1458d4170, 0);
            }
            cur = cur + 1;
        } while (((unsigned int)(cur)) < (unsigned int)apArg1->m5a);
        value9 = cur;
    }
    if (apArg1->mc0 != 0)
    {
        Object5* result6 = (Object5*)apArg1->mc0->vf26(apArg3);
        if ((void*)apArg2->mc0 != (void*)result6)
        {
            Object6* value12 = apArg2->mc0;
            if (result6 != 0)
            {
                void* value11 = apArg2->mc0;
                _InterlockedIncrement((long*)&result6->m8);
                value12 = (Object6*)value11;
            }
            apArg2->mc0 = (Object6*)result6;
            if (value12 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value12->m8);
                if (count0 == 0)
                {
                    value12->vf1();
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_141c0c150

// @f4 0x141c0c270
namespace f4m_141c0c270 {
uint64_t FUN_141ba6580();
class DispatchInterface141c0c270_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141bba070(uint64_t);
uint64_t FUN_141bba130(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c0c270_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c0c270(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    FUN_141ba6580();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult501 = reinterpret_cast<DispatchInterface141c0c270_32*>(value261)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult501);
    const uint8_t value601 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = static_cast<uint8_t>(value601 != 0);
    FUN_141bba070(arg2);
    const uint64_t callResult821 = FUN_141bba130(arg2);
    const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
    if (!(value871 == callResult821)) {
        if (!(callResult821 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult821)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0xc0) = callResult821;
        if (!(value871 == 0)) {
            const uint32_t atomicValue1201 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value871)->value));
            if (!(atomicValue1201 != 0)) {
                const uint64_t value1261 = *reinterpret_cast<const uint64_t*>(value871);
                const uint64_t callResult1291 = reinterpret_cast<DispatchInterface141c0c270_81*>(value871)->Invoke();
                return callResult1291;
            } else {
                return callResult821;
            }
        } else {
            return callResult821;
        }
    } else {
        return callResult821;
    }
}
}   // namespace f4m_141c0c270

// @f4 0x141c0c310
namespace f4m_141c0c310 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_141ba6680(void*, void*);
void* FUN_141bba1a0(void*);
int FUN_141bba200(void*);
void* FUN_141c0d3e0(void*, void*, void*, int);
void* FUN_141c11b10(void*, int);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_141c0c310(Object* apArg1, void* apArg2)
{
    FUN_141ba6680(apArg1, apArg2);
    int result2 = FUN_141bba200(apArg2);
    FUN_141c11b10(&apArg1->m48, result2);
    unsigned __int64 value9 = result2;
    if (result2 != 0)
    {
        unsigned __int64 cur = (unsigned int)result2;
        void* result4;
        do
        {
            result4 = FUN_141bba1a0(apArg2);
            if ((DAT_1458d4178 & 1) == 0)
            {
                DAT_1458d4178 = DAT_1458d4178 | 1;
                FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
                FUN_142936bcc(FUN_142b57d10);
            }
            FUN_141c0d3e0(apArg1, result4, DAT_1458d4170, 0);
            cur = cur - 1;
        } while ((cur) != 0);
        value9 = cur;
    }
}
}   // namespace f4m_141c0c310

// @f4 0x141c0c590
namespace f4m_141c0c590 {
// Binary output stream; the position advances by what each write reports.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t DoWrite(const void* buffer, uint32_t bytes);

    void Write(const void* buffer, uint32_t bytes) { position += DoWrite(buffer, bytes); }

    uint64_t position;  // 0x08
};

class NiObject;

// Serialisation stream.
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void SaveLinkID(NiObject* object);

    uint8_t pad008[0x398];
    NiBinaryStream* output;  // 0x3a0
};

// Controller that runs animation sequences.
class NiControllerManager
{
public:
    void FUN_141c0c590(NiStream& stream);

    uint8_t pad00[0x50];
    NiObject** sequences;     // 0x50
    uint8_t pad58[2];
    uint16_t sequenceCount;   // 0x5a
    uint8_t pad5c[0x4c];
    bool cumulative;          // 0xa8
    uint8_t pada9[0x17];
    NiObject* objectPalette;  // 0xc0
};

void FUN_141ba6730(NiControllerManager* manager, NiStream& stream);

// Saves the base controller, the cumulative flag, the sequence links and the object palette link.
void NiControllerManager::FUN_141c0c590(NiStream& stream)
{
    FUN_141ba6730(this, stream);
    bool saveCumulative = cumulative;
    stream.output->Write(&saveCumulative, 1);
    uint32_t count = sequenceCount;
    stream.output->Write(&count, 4);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (sequences[i])
            stream.SaveLinkID(sequences[i]);
    }
    stream.SaveLinkID(objectPalette);
}
}   // namespace f4m_141c0c590

// @f4 0x141c0c860
namespace f4m_141c0c860 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141c0f8a0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141c0c860 {
    uint32_t prev;

    AutoTag_141c0c860(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_141c0c860()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_141c0c860()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xc8-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag_141c0c860()
{
    AutoTag_141c0c860 guard(0x74);
    void* obj = FUN_141b0efd0(GetMemMgr_141c0c860(), 0xc8, 0, false);
    if (obj) {
        return FUN_141c0f8a0(obj);
    }
    return 0;
}
}   // namespace f4m_141c0c860

// @f4 0x141c0cc40
namespace f4m_141c0cc40 {
// src: PC_PDB_2019 0x141c0cc40 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiCamera;

// src: PDB 1.10.155 (members)
class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, GetSize, GetAt, RemoveAt): an unordered set, removal moves the last item into the gap
template <class T>
class NiTPrimitiveSet
{
public:
    unsigned int GetSize() const { return m_uiUsed; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAt(unsigned int uiIndex) { m_pBase[uiIndex] = m_pBase[--m_uiUsed]; }

private:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

// src: PDB 1.10.155 (members, the virtual destructor, Update, GetActive)
class NiTimeController
{
public:
    virtual ~NiTimeController();
    virtual void Update(NiUpdateData& UpdateData);

    // 0x0008: the flag for an active controller
    bool GetActive() const { return m_uFlags.GetBit(0x0008); }

protected:
    uint8_t unknown008[0x8];
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    uint8_t unknown012[0x4E];
};

// src: PDB 1.10.155 (members, the animation states with their literal values, GetState, Update)
class NiControllerSequence
{
public:
    enum AnimState
    {
        INACTIVE = 0,
        ANIMATING = 1,
        EASEIN = 2,
        EASEOUT = 3,
        TRANSSOURCE = 4,
        TRANSDEST = 5,
        MORPHSOURCE = 6
    };

    AnimState GetState() const { return m_eState; }
    void Update(float fTime, bool bUpdateInterpolators);

private:
    uint8_t unknown000[0x68];
    AnimState m_eState;
};

// src: PDB 1.10.155 (base, member, Update and its parameter)
class NiControllerManager : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);

private:
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
};

// Updates every active sequence at the frame's time and drops the ones that have finished. Nothing while the manager
// itself is inactive.
void NiControllerManager::Update(NiUpdateData& UpdateData)
{
    if (!GetActive())
    {
        return;
    }

    for (unsigned int i = 0; i < m_kActiveSequences.GetSize(); i++)
    {
        NiControllerSequence* sequence = m_kActiveSequences.GetAt(i);
        sequence->Update(UpdateData.fTime, true);

        if (sequence->GetState() == NiControllerSequence::INACTIVE)
        {
            // the last sequence moves into this slot: look at it again
            m_kActiveSequences.RemoveAt(i);
            i--;
        }
    }
}
}   // namespace f4m_141c0cc40
