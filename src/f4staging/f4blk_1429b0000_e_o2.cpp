// src/f4staging/f4blk_1429b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1429be010
namespace f4m_1429be010 {
extern float DAT_1458e1350;
extern float DAT_1458e1354;

void FUN_1429be010()
{
    DAT_1458e1354 = DAT_1458e1350;
}
}   // namespace f4m_1429be010

// @f4 0x1429be030
namespace f4m_1429be030 {
extern float DAT_1458e1344;
extern float DAT_1458e1348;

void FUN_1429be030()
{
    DAT_1458e1348 = DAT_1458e1344;
}
}   // namespace f4m_1429be030

// @f4 0x1429be050
namespace f4m_1429be050 {
extern float DAT_1458e1344;
extern float DAT_1458e134c;

void FUN_1429be050()
{
    DAT_1458e134c = DAT_1458e1344;
}
}   // namespace f4m_1429be050

// @f4 0x1429be070
namespace f4m_1429be070 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436de488;   // INIPrefSetting "iMaxNeighbors0:NVFlex"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b61200();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors0:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors0:NVFlex" (the key of the setting at DAT_1436de488)
void InitINIPrefSetting_iMaxNeighbors0_NVFlex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436de488);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b61200);
}
}   // namespace f4m_1429be070

// @f4 0x1429be0d0
namespace f4m_1429be0d0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436de4a0;   // INIPrefSetting "iMaxNeighbors1:NVFlex"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b61240();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors1:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors1:NVFlex" (the key of the setting at DAT_1436de4a0)
void InitINIPrefSetting_iMaxNeighbors1_NVFlex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436de4a0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b61240);
}
}   // namespace f4m_1429be0d0

// @f4 0x1429be130
namespace f4m_1429be130 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436de4b8;   // INIPrefSetting "iMaxNeighbors2:NVFlex"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b61280();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors2:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors2:NVFlex" (the key of the setting at DAT_1436de4b8)
void InitINIPrefSetting_iMaxNeighbors2_NVFlex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436de4b8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b61280);
}
}   // namespace f4m_1429be130

// @f4 0x1429be190
namespace f4m_1429be190 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436de440;   // INIPrefSetting "iMaxParticles0:NVFlex"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b612c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles0:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles0:NVFlex" (the key of the setting at DAT_1436de440)
void InitINIPrefSetting_iMaxParticles0_NVFlex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436de440);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b612c0);
}
}   // namespace f4m_1429be190

// @f4 0x1429be1f0
namespace f4m_1429be1f0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436de458;   // INIPrefSetting "iMaxParticles1:NVFlex"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b61300();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles1:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles1:NVFlex" (the key of the setting at DAT_1436de458)
void InitINIPrefSetting_iMaxParticles1_NVFlex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436de458);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b61300);
}
}   // namespace f4m_1429be1f0

// @f4 0x1429be250
namespace f4m_1429be250 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436de470;   // INIPrefSetting "iMaxParticles2:NVFlex"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b61340();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles2:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles2:NVFlex" (the key of the setting at DAT_1436de470)
void InitINIPrefSetting_iMaxParticles2_NVFlex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436de470);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b61340);
}
}   // namespace f4m_1429be250

// @f4 0x1429be2b0
namespace f4m_1429be2b0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1436de3e0;   // INIPrefSetting "iQuality:NVFlex"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142b61380();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iQuality:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iQuality:NVFlex" (the key of the setting at DAT_1436de3e0)
void InitINIPrefSetting_iQuality_NVFlex()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1436de3e0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b61380);
}
}   // namespace f4m_1429be2b0

// @f4 0x1429be310
namespace f4m_1429be310 {
extern "C" float DAT_1458e1328;
extern "C" float DAT_1458e1370;
extern "C" float DAT_1458e1374;
extern "C" float DAT_1458e1378;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429be310()
{
    float v = DAT_1458e1328;
    DAT_1458e1370 = v;
    DAT_1458e1374 = v;
    DAT_1458e1378 = v;
}
}   // namespace f4m_1429be310

// @f4 0x1429be340
namespace f4m_1429be340 {
extern "C" float DAT_1436de3a8;
extern "C" float DAT_1458e1360;
extern "C" float DAT_1458e1364;
extern "C" float DAT_1458e1368;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429be340()
{
    float v = DAT_1436de3a8;
    DAT_1458e1360 = v;
    DAT_1458e1364 = v;
    DAT_1458e1368 = v;
}
}   // namespace f4m_1429be340

// @f4 0x1429be370
namespace f4m_1429be370 {
extern uint8_t DAT_142b613c0;
void* FUN_142936bcc(void*);

void* FUN_1429be370(void) {
    return FUN_142936bcc(&DAT_142b613c0);
}
}   // namespace f4m_1429be370

// @f4 0x1429be380
namespace f4m_1429be380 {
extern uint8_t DAT_142b613d0;
void* FUN_142936bcc(void*);

void* FUN_1429be380(void) {
    return FUN_142936bcc(&DAT_142b613d0);
}
}   // namespace f4m_1429be380

// @f4 0x1429be390
namespace f4m_1429be390 {
extern unsigned char DAT_1458e13a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429be390()
{
	FUN_1414a5bf0(DAT_1458e13a0, 0);
}
}   // namespace f4m_1429be390

// @f4 0x1429be3a0
namespace f4m_1429be3a0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_140259f10(void* object);
void FUN_142b613e0();

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node_1429be3a0 {
    Node_1429be3a0* left;
    Node_1429be3a0* right;
};

extern Node_1429be3a0* volatile DAT_1458e13c8;

static inline void setSelfPointer_1429be3a0(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

void FUN_1429be3a0()
{
    {
        uint64_t allocator1;
        FUN_140259f10(&allocator1);
    }

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Node_1429be3a0* node = (Node_1429be3a0*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    if (!node)
        std::_Xbad_alloc();

    {
        uint64_t allocator2;
        FUN_140259f10(&allocator2);
    }

    (&node->left)[0] = node;

    {
        uint64_t allocator3;
        FUN_140259f10(&allocator3);
    }

    setSelfPointer_1429be3a0((void**)&node->right, node);

    DAT_1458e13c8 = node;
    atexit(FUN_142b613e0);
}
}   // namespace f4m_1429be3a0

// @f4 0x1429be430
namespace f4m_1429be430 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_140259f20(void* object);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node_1429be430 {
    Node_1429be430* unk00;               
    Node_1429be430* unk08;               
    Node_1429be430* unk10;               
    uint8_t unk18;
    uint8_t unk18_hi;                      
};

extern Node_1429be430* volatile DAT_1458e13a8;

typedef void (*Callback_1429be430)();
void FUN_142b61530();
void FUN_142936bcc(Callback_1429be430 callback);

static inline void setSelfPointer_1429be430(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

static __forceinline void Help_1()
{
    uint64_t local4;
    FUN_140259f20(&local4);
}

void FUN_1429be430()
{
    {
      __declspec(align(16)) uint64_t local1;
    
      FUN_140259f20(&local1);
    }

    if (DAT_1438cce00 != 0x2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    {
      Node_1429be430* node = (Node_1429be430*)FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false);
      if (!node)
          std::_Xbad_alloc();
      {

      uint64_t local2;
      FUN_140259f20(&local2);
      }
      (&node->unk00)[0] = node;

    
      __declspec(align(16)) uint64_t local3;
      FUN_140259f20(&local3);
      setSelfPointer_1429be430((void**)&node->unk08, node);

      {
          int64_t local4;
          FUN_140259f20(&local4);
      }
      setSelfPointer_1429be430((void**)&node->unk10, node);

      node->unk18 = 1; node->unk18_hi = 0x1;
      DAT_1458e13a8 = node;
    }
    FUN_142936bcc(FUN_142b61530);
}
}   // namespace f4m_1429be430

// @f4 0x1429be4e0
namespace f4m_1429be4e0 {
// src: PC_PDB_2019 0x1429be4e0

extern "C" void FUN_142936bcc(void (*)(void));
extern "C" void FUN_142b615e0();

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t a_size, unsigned int a_alignment, bool a_aligned);

protected:
    static void UpdateInitState(char* a_buffer, unsigned int* a_initFence);
};

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();

    template <typename T1, typename T2>
    struct pair {
        T1 first;
        T2 second;
    };

    template <typename T_Value, typename T_VoidPtr>
    struct _Tree_node {
        _Tree_node* _Left;
        _Tree_node* _Parent;
        _Tree_node* _Right;
        char _Color;
        char _Isnil;
        T_Value _Myval;
        uint64_t _Unk30;
    };

    template <typename T>
    class allocator {
    public:
        allocator();

        T* allocate(size_t a_count)
        {
            T* p = static_cast<T*>(MemoryManager::GetSingleton()->Allocate(a_count * sizeof(T), 0, false));
            if (!p) {
                std::_Xbad_alloc();
            }
            return p;
        }

        void construct(T** a_where, T* const& a_value)
        {
            ::new (static_cast<void*>(a_where)) T*(a_value);
        }
    };
}

typedef std::_Tree_node<std::pair<const char* const, double>, void*> TimingTreeNode;
extern TimingTreeNode* DAT_1458e13b8;

namespace NVFlex {
    void FUN_1429be4e0()
    {
        {
            std::allocator<TimingTreeNode> alloc0;
            TimingTreeNode* node = alloc0.allocate(1);
            std::allocator<TimingTreeNode> alloc1;
            alloc1.construct(&node->_Left, node);
            std::allocator<TimingTreeNode> alloc2;
            alloc2.construct(&node->_Parent, node);
            std::allocator<TimingTreeNode> alloc3;
            alloc3.construct(&node->_Right, node);
            node->_Color = 1;
            node->_Isnil = 1;
            DAT_1458e13b8 = node;
        }
        return FUN_142936bcc(FUN_142b615e0);
    }
}
}   // namespace f4m_1429be4e0

// @f4 0x1429be630
namespace f4m_1429be630 {
extern float DAT_1458e13ec;
extern float DAT_142c494e8;
extern float DAT_1458e13f8;

void FUN_1429be630()
{
	DAT_1458e13f8 = DAT_142c494e8 * DAT_1458e13ec;
}
}   // namespace f4m_1429be630

// @f4 0x1429be650
namespace f4m_1429be650 {
extern float DAT_1436de538;
extern float DAT_1458e13ec;

void FUN_1429be650()
{
    DAT_1458e13ec = DAT_1436de538;
}
}   // namespace f4m_1429be650

// @f4 0x1429be670
namespace f4m_1429be670 {
extern unsigned char DAT_1458e13e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429be670()
{
	FUN_1414a5bf0(DAT_1458e13e0, 0);
}
}   // namespace f4m_1429be670

// @f4 0x1429be680
namespace f4m_1429be680 {
extern float DAT_1436de54c;
extern float DAT_1458e13e8;

float FUN_1429be680()
{
    DAT_1458e13e8 = 1.0f / DAT_1436de54c;
    return 1.0f / DAT_1436de54c;
}
}   // namespace f4m_1429be680

// @f4 0x1429be6a0
namespace f4m_1429be6a0 {
extern float DAT_1458e13f8;
extern float DAT_1458e13fc;

void FUN_1429be6a0()
{
    DAT_1458e13fc = DAT_1458e13f8;
}
}   // namespace f4m_1429be6a0

// @f4 0x1429be6c0
namespace f4m_1429be6c0 {
extern float DAT_1458e13ec;
extern float DAT_1458e13f0;

void FUN_1429be6c0()
{
    DAT_1458e13f0 = DAT_1458e13ec;
}
}   // namespace f4m_1429be6c0

// @f4 0x1429be6e0
namespace f4m_1429be6e0 {
extern float DAT_1458e13ec;
extern float DAT_1458e13f4;

void FUN_1429be6e0()
{
    DAT_1458e13f4 = DAT_1458e13ec;
}
}   // namespace f4m_1429be6e0

// @f4 0x1429be700
namespace f4m_1429be700 {
extern "C" float DAT_1458e13e8;
extern "C" float DAT_1458e1410;
extern "C" float DAT_1458e1414;
extern "C" float DAT_1458e1418;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429be700()
{
    float v = DAT_1458e13e8;
    DAT_1458e1410 = v;
    DAT_1458e1414 = v;
    DAT_1458e1418 = v;
}
}   // namespace f4m_1429be700

// @f4 0x1429be730
namespace f4m_1429be730 {
extern "C" float DAT_1436de54c;
extern "C" float DAT_1458e1400;
extern "C" float DAT_1458e1404;
extern "C" float DAT_1458e1408;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429be730()
{
    float v = DAT_1436de54c;
    DAT_1458e1400 = v;
    DAT_1458e1404 = v;
    DAT_1458e1408 = v;
}
}   // namespace f4m_1429be730

// @f4 0x1429be760
namespace f4m_1429be760 {
extern unsigned char DAT_1438cd038[];
void FUN_142b61760();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429be760() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b61760);
}
}   // namespace f4m_1429be760

// @f4 0x1429be790
namespace f4m_1429be790 {
extern uint8_t DAT_142b617c0;
void* FUN_142936bcc(void*);

void* FUN_1429be790(void) {
    return FUN_142936bcc(&DAT_142b617c0);
}
}   // namespace f4m_1429be790

// @f4 0x1429be7a0
namespace f4m_1429be7a0 {
extern uint8_t DAT_142b617d0;
void* FUN_142936bcc(void*);

void* FUN_1429be7a0(void) {
    return FUN_142936bcc(&DAT_142b617d0);
}
}   // namespace f4m_1429be7a0

// @f4 0x1429be7b0
namespace f4m_1429be7b0 {
extern float DAT_1458e1458;
extern float DAT_142c494e8;
extern float DAT_1458e1464;

void FUN_1429be7b0()
{
	DAT_1458e1464 = DAT_142c494e8 * DAT_1458e1458;
}
}   // namespace f4m_1429be7b0

// @f4 0x1429be7d0
namespace f4m_1429be7d0 {
extern float DAT_1436de5b8;
extern float DAT_1458e1458;

void FUN_1429be7d0()
{
    DAT_1458e1458 = DAT_1436de5b8;
}
}   // namespace f4m_1429be7d0

// @f4 0x1429be7f0
namespace f4m_1429be7f0 {
extern unsigned char DAT_1458e1470[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429be7f0()
{
	FUN_1414a5bf0(DAT_1458e1470, 0);
}
}   // namespace f4m_1429be7f0

// @f4 0x1429be920
namespace f4m_1429be920 {
extern float DAT_1458e1464;
extern float DAT_1458e1468;

void FUN_1429be920()
{
    DAT_1458e1468 = DAT_1458e1464;
}
}   // namespace f4m_1429be920

// @f4 0x1429be940
namespace f4m_1429be940 {
extern float DAT_1458e1458;
extern float DAT_1458e145c;

void FUN_1429be940()
{
    DAT_1458e145c = DAT_1458e1458;
}
}   // namespace f4m_1429be940

// @f4 0x1429be960
namespace f4m_1429be960 {
extern float DAT_1458e1458;
extern float DAT_1458e1460;

void FUN_1429be960()
{
    DAT_1458e1460 = DAT_1458e1458;
}
}   // namespace f4m_1429be960

// @f4 0x1429be980
namespace f4m_1429be980 {
extern unsigned char DAT_1438cd038[];
void FUN_142b61810();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429be980() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b61810);
}
}   // namespace f4m_1429be980

// @f4 0x1429be9b0
namespace f4m_1429be9b0 {
extern uint8_t DAT_142b61870;
void* FUN_142936bcc(void*);

void* FUN_1429be9b0(void) {
    return FUN_142936bcc(&DAT_142b61870);
}
}   // namespace f4m_1429be9b0

// @f4 0x1429be9c0
namespace f4m_1429be9c0 {
extern uint8_t DAT_142b61880;
void* FUN_142936bcc(void*);

void* FUN_1429be9c0(void) {
    return FUN_142936bcc(&DAT_142b61880);
}
}   // namespace f4m_1429be9c0

// @f4 0x1429be9d0
namespace f4m_1429be9d0 {
extern float DAT_1458e1ac0;
extern float DAT_142c494e8;
extern float DAT_1458e1acc;

void FUN_1429be9d0()
{
	DAT_1458e1acc = DAT_142c494e8 * DAT_1458e1ac0;
}
}   // namespace f4m_1429be9d0

// @f4 0x1429be9f0
namespace f4m_1429be9f0 {
extern float DAT_1436de950;
extern float DAT_1458e1ac0;

void FUN_1429be9f0()
{
    DAT_1458e1ac0 = DAT_1436de950;
}
}   // namespace f4m_1429be9f0

// @f4 0x1429bea10
namespace f4m_1429bea10 {
extern unsigned char DAT_1458e1ad8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429bea10()
{
	FUN_1414a5bf0(DAT_1458e1ad8, 0);
}
}   // namespace f4m_1429bea10

// @f4 0x1429beb40
namespace f4m_1429beb40 {
extern float DAT_1458e1acc;
extern float DAT_1458e1ad0;

void FUN_1429beb40()
{
    DAT_1458e1ad0 = DAT_1458e1acc;
}
}   // namespace f4m_1429beb40

// @f4 0x1429beb60
namespace f4m_1429beb60 {
extern float DAT_1458e1ac0;
extern float DAT_1458e1ac4;

void FUN_1429beb60()
{
    DAT_1458e1ac4 = DAT_1458e1ac0;
}
}   // namespace f4m_1429beb60

// @f4 0x1429beb80
namespace f4m_1429beb80 {
extern float DAT_1458e1ac0;
extern float DAT_1458e1ac8;

void FUN_1429beb80()
{
    DAT_1458e1ac8 = DAT_1458e1ac0;
}
}   // namespace f4m_1429beb80

// @f4 0x1429beba0
namespace f4m_1429beba0 {
class BSFixedString;

extern BSFixedString DAT_1458e1b10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b618b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429beba0()
{
    FUN_141b41d40(&DAT_1458e1b10, "IMovementPlayerControls");
    FUN_142936bcc(FUN_142b618b0);
}
}   // namespace f4m_1429beba0

// @f4 0x1429bebd0
namespace f4m_1429bebd0 {
class BSFixedString;

extern BSFixedString DAT_1458e1b18;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b618c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429bebd0()
{
    FUN_141b41d40(&DAT_1458e1b18, "IMovementPlayerControlsFilter");
    FUN_142936bcc(FUN_142b618c0);
}
}   // namespace f4m_1429bebd0

// @f4 0x1429bec00
namespace f4m_1429bec00 {
class BSFixedString;

extern BSFixedString DAT_1458e1b20;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b618d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429bec00()
{
    FUN_141b41d40(&DAT_1458e1b20, "Set Player Controls");
    FUN_142936bcc(FUN_142b618d0);
}
}   // namespace f4m_1429bec00

// @f4 0x1429bec30
namespace f4m_1429bec30 {
extern float DAT_1458e1af8;
extern float DAT_1458e1b04;

void FUN_1429bec30()
{
    DAT_1458e1b04 = DAT_1458e1af8 * 15.0f;
}
}   // namespace f4m_1429bec30

// @f4 0x1429bec50
namespace f4m_1429bec50 {
extern float DAT_1436dec30;
extern float DAT_1458e1af8;

void FUN_1429bec50()
{
    DAT_1458e1af8 = DAT_1436dec30;
}
}   // namespace f4m_1429bec50

// @f4 0x1429bec70
namespace f4m_1429bec70 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436decf8;
void DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fThirdPersonAngularAccelerationMult:Controls"
void InitINISetting_fThirdPersonAngularAccelerationMult_Controls()
{
    INISettingCollection::Register(&DAT_1436decf8, 1.5f);
    FUN_142936bcc(DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls);
}
}   // namespace f4m_1429bec70

// @f4 0x1429bece0
namespace f4m_1429bece0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436ded10;
void DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fThirdPersonTransitionExtraAngularSpeed"
void InitINISetting_fThirdPersonTransitionExtraAngularSpeed()
{
    INISettingCollection::Register(&DAT_1436ded10, 90.0f);
    FUN_142936bcc(DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed);
}
}   // namespace f4m_1429bece0

// @f4 0x1429bee70
namespace f4m_1429bee70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dec68;   // INISetting "bDoPlayerControlsPickIdle:Controls"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b61970();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoPlayerControlsPickIdle:Controls": registers it with the INISettingCollection.
// src: STRING "bDoPlayerControlsPickIdle:Controls" (the key of the setting at DAT_1436dec68)
void InitINISetting_bDoPlayerControlsPickIdle_Controls()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dec68);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b61970);
}
}   // namespace f4m_1429bee70

// @f4 0x1429beed0
namespace f4m_1429beed0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dec80;
void DestroyINISetting_fDefaultAngleThreshold_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDefaultAngleThreshold:Controls"
void InitINISetting_fDefaultAngleThreshold_Controls()
{
    INISettingCollection::Register(&DAT_1436dec80, 60.0f);
    FUN_142936bcc(DestroyINISetting_fDefaultAngleThreshold_Controls);
}
}   // namespace f4m_1429beed0

// @f4 0x1429bef40
namespace f4m_1429bef40 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dec98;
void DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDefaultWalkSpeedPercentageThreshold:Controls"
void InitINISetting_fDefaultWalkSpeedPercentageThreshold_Controls()
{
    INISettingCollection::Register(&DAT_1436dec98, 0.4f);
    FUN_142936bcc(DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls);
}
}   // namespace f4m_1429bef40

// @f4 0x1429befb0
namespace f4m_1429befb0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436decc8;
void DestroyINISetting_fLockCooldownFromRunTime_Controls();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fLockCooldownFromRunTime:Controls"
void InitINISetting_fLockCooldownFromRunTime_Controls()
{
    INISettingCollection::Register(&DAT_1436decc8, 0.1f);
    FUN_142936bcc(DestroyINISetting_fLockCooldownFromRunTime_Controls);
}
}   // namespace f4m_1429befb0
