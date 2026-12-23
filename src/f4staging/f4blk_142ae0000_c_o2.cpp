// src/f4staging/f4blk_142ae0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec0a0
namespace f4m_142aec0a0 {
struct GlobalObject;
extern GlobalObject DAT_143842d38;
void FUN_141b10d00(GlobalObject* object);
void FUN_142bfcf10();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aec0a0()
{
    FUN_141b10d00(&DAT_143842d38);
    return FUN_142936bcc(FUN_142bfcf10);
}
}   // namespace f4m_142aec0a0

// @f4 0x142aec0c0
namespace f4m_142aec0c0 {
extern "C" {
extern const char DAT_142c5f908[];           // ".wav"
extern const unsigned char DAT_142e09e08[];  // allocator functor vftable
extern unsigned DAT_143842d08;
extern unsigned __int64 DAT_143842d10;
extern unsigned char DAT_143842d38[];
extern unsigned DAT_145b0d6e0;
extern unsigned DAT_145b0d6e4;
extern unsigned DAT_145b0d6e8;
void FUN_141b6f0e0(void* id, const char* extension);  // BSResource::ID::ID
unsigned int FUN_141b10d80(void* array, void* functor, unsigned int capacity, unsigned int itemSize);  // BSTArrayBase::AddUninitialized
}

// The 31-bit allocation size and the internal-buffer flag.  // src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(DAT_142e09e08), allocator(a) {}
};

// A resource ID is three 32-bit values.  // src: PDB 1.10.155
struct ResourceId {
    unsigned uiFile;
    unsigned uiExt;
    unsigned uiDir;
};

// dynamic initializer for 'BSXAudio2DataSrc::WavExt'  // src: PC_PDB_2019 0x142aec0c0
void FUN_142aec0c0()
{
    FUN_141b6f0e0(&DAT_145b0d6e0, DAT_142c5f908);

    const SmallArrayCore& core = *(const SmallArrayCore*)&DAT_143842d08;
    AllocatorFunctor functor(&DAT_143842d08);
    unsigned int index = FUN_141b10d80(
        (void*)DAT_143842d38, &functor, core.uiAllocSize, sizeof(ResourceId));

    if (index != 0xFFFFFFFFu) {
        void* buffer = (void*)&DAT_143842d10;
        if (!core.uiUsingInternalBuffer)
            buffer = *(void**)&DAT_143842d10;
        unsigned int* entry = (unsigned int*)buffer + (unsigned __int64)index * 3;
        if (entry != nullptr) {
            entry[0] = DAT_145b0d6e0;
            entry[1] = DAT_145b0d6e4;
            entry[2] = DAT_145b0d6e8;
        }
    }
}
}   // namespace f4m_142aec0c0

// @f4 0x142aec170
namespace f4m_142aec170 {
extern uint32_t DAT_145b0d6d4;

void FUN_142aec170()
{
    DAT_145b0d6d4 = 0;
}
}   // namespace f4m_142aec170

// @f4 0x142aec180
namespace f4m_142aec180 {
struct GlobalObject;
extern GlobalObject DAT_143842d78;
void FUN_141b10d00(GlobalObject* object);
void FUN_142bfcf70();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aec180()
{
    FUN_141b10d00(&DAT_143842d78);
    return FUN_142936bcc(FUN_142bfcf70);
}
}   // namespace f4m_142aec180

// @f4 0x142aec1a0
namespace f4m_142aec1a0 {
void FUN_142bfcfd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aec1a0()
{
    FUN_142936bcc(FUN_142bfcfd0);
}
}   // namespace f4m_142aec1a0

// @f4 0x142aec1b0
namespace f4m_142aec1b0 {
extern uint32_t DAT_145b0d6dc;

void FUN_142aec1b0()
{
    DAT_145b0d6dc = 0;
}
}   // namespace f4m_142aec1b0

// @f4 0x142aec1c0
namespace f4m_142aec1c0 {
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
extern Setting DAT_143842ec0;   // INISetting "bShowMissingAudioWarnings:MESSAGES"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfcfe0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowMissingAudioWarnings:MESSAGES": registers it with the INISettingCollection.
// src: STRING "bShowMissingAudioWarnings:MESSAGES" (the key of the setting at DAT_143842ec0)
void InitINISetting_bShowMissingAudioWarnings_MESSAGES()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143842ec0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfcfe0);
}
}   // namespace f4m_142aec1c0

// @f4 0x142aec220
namespace f4m_142aec220 {
void FUN_142bfd020();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aec220()
{
    FUN_142936bcc(FUN_142bfd020);
}
}   // namespace f4m_142aec220

// @f4 0x142aec230
namespace f4m_142aec230 {
struct GlobalObject;
extern GlobalObject DAT_145b0e4e0;
void FUN_141b03c10(GlobalObject* object);
void FUN_142bfd030();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aec230()
{
    FUN_141b03c10(&DAT_145b0e4e0);
    return FUN_142936bcc(FUN_142bfd030);
}
}   // namespace f4m_142aec230

// @f4 0x142aec250
namespace f4m_142aec250 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the checker
// binds only placeholders.
// FUN_142aec250: after FUN_141aec720, registers DAT_141b038c0 under the key FUN_141aec680 gives in the global scatter
// table DAT_143843ce8, growing the table until the insertion succeeds. The table (a BSTScatterTable, field names after
// CommonLibF4) and its entries are private stand-ins in own words.

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

struct Registered;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        Registered* value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument starts null.
    bool FUN_141b03a00(Entry* table, uint32_t hash, const uint32_t& key, Registered* const& value, Entry*& entry);
    void FUN_141b054e0();  // grows the table

    void Insert(const uint32_t& key, Registered* const& value)
    {
        Entry* entry = 0;
        uint32_t hash = HashKey(key);
        while (!FUN_141b03a00(entries, hash, key, value, entry))
            FUN_141b054e0();
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

extern ScatterTable DAT_143843ce8;
extern Registered DAT_141b038c0;

void FUN_141aec720();
uint32_t FUN_141aec680();

void FUN_142aec250()
{
    FUN_141aec720();
    DAT_143843ce8.Insert(FUN_141aec680(), &DAT_141b038c0);
}
}   // namespace f4m_142aec250

// @f4 0x142aec310
namespace f4m_142aec310 {
// src: PC_PDB_2019 0x142aec310 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142e0a2a0;
extern __m128 DAT_142e0a2b0;
extern __m128 DAT_142e0a2c0;
extern __m128 DAT_142e0a2d0;
extern __m128 DAT_142e0a2e0;
extern __m128 DAT_143843ac0;
extern __m128 DAT_143843ad0;
extern __m128 DAT_143843ae0;
extern __m128 DAT_143843af0;
extern __m128 DAT_143843b00;
extern double DAT_142e0a2f0;
extern double DAT_143843b10;
extern uint16_t DAT_142e0a2fc;
extern uint16_t DAT_143843b1c;
extern uint32_t DAT_142e0a2f8;
extern uint32_t DAT_143843b18;
extern uint32_t DAT_143843cc8;
extern uint32_t DAT_143843ccc;
extern uint32_t DAT_143843cd0;
extern uint32_t DAT_143843cd4;
extern uint32_t DAT_143843cd8;
extern uint64_t DAT_143843cc0;
extern uint8_t DAT_1438438dc[];
extern uint8_t DAT_143843b1e[];
void FUN_142936d38(uint8_t*, uint32_t, uint32_t);

void FUN_142aec310()
{
    __m128 t0;
    __m128 t1;
    uint16_t t2;
    __m128 t3;
    __m128 t4;
    __m128 t5;
    FUN_142936d38(DAT_1438438dc, 0, 0x1e4);
    t0 = DAT_142e0a2a0;
    t1 = DAT_142e0a2b0;
    DAT_143843b18 = DAT_142e0a2f8;
    t2 = DAT_142e0a2fc;
    DAT_143843ac0 = t0;
    t3 = DAT_142e0a2c0;
    DAT_143843ad0 = t1;
    DAT_143843b1c = (uint16_t)t2;
    t4 = DAT_142e0a2d0;
    DAT_143843ae0 = t3;
    t5 = DAT_142e0a2e0;
    DAT_143843af0 = t4;
    DAT_143843b00 = t5;
    DAT_143843b10 = DAT_142e0a2f0;
    FUN_142936d38(DAT_143843b1e, 0, 0x1a2);
    DAT_143843cc0 = (uint64_t)1;
    DAT_143843cc8 = 0x3f;
    DAT_143843ccc = 1;
    DAT_143843cd0 = 1;
    DAT_143843cd4 = 1;
    DAT_143843cd8 = 1;
}
}   // namespace f4m_142aec310

// @f4 0x142aec3f0
namespace f4m_142aec3f0 {
// Dynamic initializer: constructs a global object in place, then schedules its destructor at exit.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_145b0d750[];

void FUN_141b03cb0(void* object);   // the object's constructor
void FUN_142bfd080();               // its exit-time destructor
int FUN_142936bcc(void (*function)());   // atexit

int FUN_142aec3f0()
{
    FUN_141b03cb0(DAT_145b0d750);
    return FUN_142936bcc(FUN_142bfd080);
}
}   // namespace f4m_142aec3f0

// @f4 0x142aec410
namespace f4m_142aec410 {
// `anonymous namespace'::`dynamic initializer for 'BSOverdrive_XAPOCreator''  // src: PDB 1.10.155

extern unsigned char DAT_143843ce8[];       // BSCXAPOFactory scatter table
extern unsigned __int64 DAT_143843d08;      // BSCXAPOFactory table entries

void FUN_141aebb10();                                       // GetNameS
unsigned int FUN_141aeba70();                               // GetKeyS
void* FUN_141b03880();                                      // GetBSOverdrive_XAPOInstance
void FUN_141b107a0(unsigned* crc, unsigned key, unsigned seed); // GenerateCRC
void FUN_141b054e0(void* table);                            // Rehash

typedef void* (*XapoFactory)();
bool FUN_141b03a00(void* table, unsigned __int64 entries, unsigned crc,
                   unsigned* key, XapoFactory* value, XapoFactory* previous); // SetAt

bool FUN_142aec410()
{
    unsigned int aKey;
    unsigned int aiCRC;
    XapoFactory previousValueHandler;
    XapoFactory value;

    FUN_141aebb10();
    value = FUN_141b03880;
    unsigned int keyS = FUN_141aeba70();
    previousValueHandler = nullptr;
    aKey = keyS;
    FUN_141b107a0(&aiCRC, keyS, 0);
    unsigned int crc = aiCRC;

    bool result = FUN_141b03a00(DAT_143843ce8, DAT_143843d08, crc, &aKey, &value, &previousValueHandler);
    while (!result)
    {
        FUN_141b054e0(DAT_143843ce8);
        result = FUN_141b03a00(DAT_143843ce8, DAT_143843d08, crc, &aKey, &value, &previousValueHandler);
    }
    return result;
}
}   // namespace f4m_142aec410

// @f4 0x142aec4d0
namespace f4m_142aec4d0 {
extern char DAT_143843078[0x1e8];
extern __declspec(align(16)) char DAT_143843260[0x5e];
extern const __declspec(align(16)) char DAT_142e0a2a0[0x5e];
extern char DAT_1438432be[0x1a2];
extern uint64_t DAT_143843460;
extern uint32_t DAT_143843468;
extern uint32_t DAT_14384346c;
extern uint32_t DAT_143843470;
extern uint32_t DAT_143843474;
extern uint32_t DAT_143843478;

void FUN_142aec4d0()
{
    memset(DAT_143843078, 0, sizeof(DAT_143843078));
    memcpy(DAT_143843260, DAT_142e0a2a0, sizeof(DAT_143843260));
    memset(DAT_1438432be, 0, sizeof(DAT_1438432be));
    DAT_143843460 = 1;
    DAT_143843468 = 0x3f;
    DAT_14384346c = 1;
    DAT_143843470 = 1;
    DAT_143843474 = 1;
    DAT_143843478 = 1;
}
}   // namespace f4m_142aec4d0

// @f4 0x142aec5b0
namespace f4m_142aec5b0 {
struct GlobalObject;
extern GlobalObject DAT_145b0dc60;
void FUN_141b03d50(GlobalObject* object);
void FUN_142bfd0e0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aec5b0()
{
    FUN_141b03d50(&DAT_145b0dc60);
    return FUN_142936bcc(FUN_142bfd0e0);
}
}   // namespace f4m_142aec5b0

// @f4 0x142aec5d0
namespace f4m_142aec5d0 {
struct Map { char data[0x20]; void* entries; };
extern Map DAT_143843ce8;
void DAT_141b038a0();
void FUN_141aec190();
unsigned int FUN_141aec0f0();
void FUN_141b107a0(unsigned int* out, unsigned int key, int seed);
bool FUN_141b03a00(Map*, void*, unsigned int, unsigned int*, void (**)(), void**);
void FUN_141b054e0(Map*);
void FUN_142aec5d0() {
    FUN_141aec190();
    void (*fn)() = DAT_141b038a0;
    unsigned int key = FUN_141aec0f0();
    void* extra = 0;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    unsigned int hash = hashOut;
    while (!FUN_141b03a00(&DAT_143843ce8, DAT_143843ce8.entries, hash, &key, &fn, &extra)) {
        FUN_141b054e0(&DAT_143843ce8);
    }
}
}   // namespace f4m_142aec5d0

// @f4 0x142aec690
namespace f4m_142aec690 {
// XAPO registration properties of the state variable filter effect: class id,
// friendly name, copyright text, then the version and buffer-count limits.
struct CopyrightText  // src: PDB 1.10.155
{
    wchar_t text[47];
};

struct __declspec(align(16)) XAPO_REGISTRATION_PROPERTIES  // src: PDB 1.10.155
{
    unsigned char clsid[16];
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    unsigned int MajorVersion;
    unsigned int MinorVersion;
    unsigned int Flags;
    unsigned int MinInputBufferCount;
    unsigned int MaxInputBufferCount;
    unsigned int MinOutputBufferCount;
    unsigned int MaxOutputBufferCount;
};

extern XAPO_REGISTRATION_PROPERTIES DAT_143843480;
extern const __declspec(align(16)) CopyrightText DAT_142e0a2a0;

// Dynamic initializer of the state variable filter's registration properties:
// blanks the tail of the friendly name above the first 22 characters, writes
// the copyright notice and its blank tail, then the version and limits.
void FUN_142aec690()  // src: PDB 1.10.155
{
    memset(&DAT_143843480.FriendlyName[22], 0, 0x1D4);
    *(CopyrightText*)DAT_143843480.CopyrightInfo = DAT_142e0a2a0;
    memset(&DAT_143843480.CopyrightInfo[47], 0, 0x1A2);
    DAT_143843480.MajorVersion = 1;
    DAT_143843480.MinorVersion = 0;
    DAT_143843480.Flags = 63;
    DAT_143843480.MinInputBufferCount = 1;
    DAT_143843480.MaxInputBufferCount = 1;
    DAT_143843480.MinOutputBufferCount = 1;
    DAT_143843480.MaxOutputBufferCount = 1;
}
}   // namespace f4m_142aec690

// @f4 0x142aec770
namespace f4m_142aec770 {
class BSFixedString;

extern BSFixedString DAT_145b59760;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfd130();

// src: The initializer's string literal supplies the name.
void InitializeIsBusyFixedString()
{
    FUN_141b41d40(&DAT_145b59760, "IsBusy");
    FUN_142936bcc(FUN_142bfd130);
}
}   // namespace f4m_142aec770

// @f4 0x142aec7a0
namespace f4m_142aec7a0 {
class BSFixedString;

extern BSFixedString DAT_145b59768;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfd140();

// src: The initializer's string literal supplies the name.
void InitializeMachineTypeFixedString()
{
    FUN_141b41d40(&DAT_145b59768, "MachineType");
    FUN_142936bcc(FUN_142bfd140);
}
}   // namespace f4m_142aec7a0

// @f4 0x142aec7d0
namespace f4m_142aec7d0 {
class BSFixedString;

extern BSFixedString DAT_145b597f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfd150();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142aec7d0()
{
    FUN_141b41d40(&DAT_145b597f0, "unnamed");
    FUN_142936bcc(FUN_142bfd150);
}
}   // namespace f4m_142aec7d0

// @f4 0x142aec850
namespace f4m_142aec850 {
extern float DAT_145b5985c;
extern float DAT_145b59824;

// Derives one global setting from another at startup.
void FUN_142aec850()
{
    DAT_145b59824 = DAT_145b5985c * 10.0f;
}
}   // namespace f4m_142aec850

// @f4 0x142aec870
namespace f4m_142aec870 {
extern float DAT_145b5985c;
extern float DAT_145b5980c;

// Derives one global setting from another at startup.
void FUN_142aec870()
{
    DAT_145b5980c = DAT_145b5985c * 120.0f;
}
}   // namespace f4m_142aec870

// @f4 0x142aec890
namespace f4m_142aec890 {
extern float DAT_145b5985c;
extern float DAT_145b59838;

// Derives one global setting from another at startup.
void FUN_142aec890()
{
    DAT_145b59838 = DAT_145b5985c * 135.0f;
}
}   // namespace f4m_142aec890

// @f4 0x142aec8b0
namespace f4m_142aec8b0 {
extern float DAT_145b5985c;
extern float DAT_145b5983c;

// Derives one global setting from another at startup.
void FUN_142aec8b0()
{
    DAT_145b5983c = DAT_145b5985c * 150.0f;
}
}   // namespace f4m_142aec8b0

// @f4 0x142aec8d0
namespace f4m_142aec8d0 {
extern float DAT_145b5985c;
extern float DAT_145b59818;

// Derives one global setting from another at startup.
void FUN_142aec8d0()
{
    DAT_145b59818 = DAT_145b5985c * 15.0f;
}
}   // namespace f4m_142aec8d0

// @f4 0x142aec8f0
namespace f4m_142aec8f0 {
// FUN_142aec8f0: static initialiser: DAT_145b5981c = DAT_145b5985c * 180.

extern float DAT_145b5981c;
extern float DAT_145b5985c;

void FUN_142aec8f0()
{
    DAT_145b5981c = DAT_145b5985c * 180.0f;
}
}   // namespace f4m_142aec8f0

// @f4 0x142aec910
namespace f4m_142aec910 {
extern float DAT_143844240;
extern float DAT_145b5985c;

void FUN_142aec910()
{
    DAT_145b5985c = DAT_143844240;
}
}   // namespace f4m_142aec910

// @f4 0x142aec930
namespace f4m_142aec930 {
extern float DAT_145b5985c;
extern float DAT_145b59820;

// Derives one global setting from another at startup.
void FUN_142aec930()
{
    DAT_145b59820 = DAT_145b5985c * 270.0f;
}
}   // namespace f4m_142aec930

// @f4 0x142aec950
namespace f4m_142aec950 {
extern float DAT_145b5985c;
extern float DAT_145b59804;

// Derives one global setting from another at startup.
void FUN_142aec950()
{
    DAT_145b59804 = DAT_145b5985c * 30.0f;
}
}   // namespace f4m_142aec950

// @f4 0x142aec970
namespace f4m_142aec970 {
extern float DAT_145b5985c;
extern float DAT_145b59830;

// Static initializer: converts the turns setting into degrees.
void FUN_142aec970()
{
    DAT_145b59830 = DAT_145b5985c * 360.0f;
}
}   // namespace f4m_142aec970

// @f4 0x142aec990
namespace f4m_142aec990 {
extern float DAT_145b5985c;
extern float DAT_145b59810;

// Derives one global setting from another at startup.
void FUN_142aec990()
{
    DAT_145b59810 = DAT_145b5985c * 45.0f;
}
}   // namespace f4m_142aec990

// @f4 0x142aec9b0
namespace f4m_142aec9b0 {
extern float DAT_145b5985c;
extern float DAT_145b59808;

// Derives one global setting from another at startup.
void FUN_142aec9b0()
{
    DAT_145b59808 = DAT_145b5985c * 5.0f;
}
}   // namespace f4m_142aec9b0

// @f4 0x142aec9d0
namespace f4m_142aec9d0 {
extern float DAT_145b5985c;
extern float DAT_145b59814;

// Derives one global setting from another at startup.
void FUN_142aec9d0()
{
    DAT_145b59814 = DAT_145b5985c * 60.0f;
}
}   // namespace f4m_142aec9d0

// @f4 0x142aec9f0
namespace f4m_142aec9f0 {
extern float DAT_145b5985c;
extern float DAT_145b59834;

// Derives one global setting from another at startup.
void FUN_142aec9f0()
{
    DAT_145b59834 = DAT_145b5985c * 75.0f;
}
}   // namespace f4m_142aec9f0

// @f4 0x142aeca10
namespace f4m_142aeca10 {
extern float DAT_145b5985c;
extern float DAT_145b59828;

// Derives one global setting from another at startup.
void FUN_142aeca10()
{
    DAT_145b59828 = DAT_145b5985c * 90.0f;
}
}   // namespace f4m_142aeca10

// @f4 0x142aecd40
namespace f4m_142aecd40 {
extern float DAT_143844420;
extern float DAT_145b5b6a4;

float FUN_142aecd40()
{
    DAT_145b5b6a4 = DAT_143844420 - 1e-05f;
    return DAT_143844420 - 1e-05f;
}
}   // namespace f4m_142aecd40

// @f4 0x142aecd60
namespace f4m_142aecd60 {
extern uint32_t DAT_143844430;
extern uint32_t DAT_143844438[];
extern uint32_t DAT_143844df4;

// src: PC_PDB_2019 0x142aecd60 (`anonymous namespace'::`dynamic initializer for 'Generator'')
void GeneratorDynamicInitializer()
{
    intptr_t value = 0x1571;
    uint32_t index = 1;
    uint32_t* current = DAT_143844438;
    uint32_t* end = &DAT_143844df4;

    do
    {
        uint32_t shifted = (uint32_t)value >> 30;
        value = (intptr_t)((uint32_t)value ^ shifted);
        value = (intptr_t)((uint32_t)value * 0x6c078965 + index);
        ++index;
        *current++ = (uint32_t)value;
    } while ((intptr_t)current < (intptr_t)end);

    DAT_143844430 = 0x270;
}
}   // namespace f4m_142aecd60

// @f4 0x142aecdb0
namespace f4m_142aecdb0 {
extern unsigned char DAT_145b5b6c0[];
void FUN_141b1a0f0(void* apData, int aiValue);

void FUN_142aecdb0()
{
	FUN_141b1a0f0(DAT_145b5b6c0, 0);
}
}   // namespace f4m_142aecdb0

// @f4 0x142aecdc0
namespace f4m_142aecdc0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float DAT_142c48d60;
extern float DAT_142c4b194;
extern float DAT_143845850;
extern float DAT_143845854;

void FUN_142aecdc0()
{
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    float ticks = (float)frequency.QuadPart * DAT_142c4b194;
    float value = DAT_142c48d60 / ticks;
    DAT_143845850 = ticks;
    DAT_143845854 = value;
}
}   // namespace f4m_142aecdc0

// @f4 0x142aece10
namespace f4m_142aece10 {
void DAT_142bfd3b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143845988 is statically initialised with the CompactingStore::NoopMoveCallback vtable)
// Registers the exit-time destructor of that CompactingStore::NoopMoveCallback object.
int RegisterExitDestructor_CompactingStore_NoopMoveCallback()
{
    return FUN_142936bcc(DAT_142bfd3b0);
}
}   // namespace f4m_142aece10

// @f4 0x142aece20
namespace f4m_142aece20 {
void DAT_142bfd3c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aece20()
{
    return FUN_142936bcc(DAT_142bfd3c0);
}
}   // namespace f4m_142aece20

// @f4 0x142aece30
namespace f4m_142aece30 {
void DAT_142bfd3e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aece30()
{
    return FUN_142936bcc(DAT_142bfd3e0);
}
}   // namespace f4m_142aece30

// @f4 0x142aece40
namespace f4m_142aece40 {
void DAT_142bfd3f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aece40()
{
    return FUN_142936bcc(DAT_142bfd3f0);
}
}   // namespace f4m_142aece40

// @f4 0x142aece50
namespace f4m_142aece50 {
void DAT_142bfd400();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aece50()
{
    return FUN_142936bcc(DAT_142bfd400);
}
}   // namespace f4m_142aece50

// @f4 0x142aece80
namespace f4m_142aece80 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bcf4;

// Derives one global setting from another at startup.
void FUN_142aece80()
{
    DAT_145b5bcf4 = DAT_145b5bd2c * 10.0f;
}
}   // namespace f4m_142aece80

// @f4 0x142aecea0
namespace f4m_142aecea0 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bcdc;

// Derives one global setting from another at startup.
void FUN_142aecea0()
{
    DAT_145b5bcdc = DAT_145b5bd2c * 120.0f;
}
}   // namespace f4m_142aecea0

// @f4 0x142aecec0
namespace f4m_142aecec0 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bd08;

// Derives one global setting from another at startup.
void FUN_142aecec0()
{
    DAT_145b5bd08 = DAT_145b5bd2c * 135.0f;
}
}   // namespace f4m_142aecec0

// @f4 0x142aecee0
namespace f4m_142aecee0 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bd0c;

// Derives one global setting from another at startup.
void FUN_142aecee0()
{
    DAT_145b5bd0c = DAT_145b5bd2c * 150.0f;
}
}   // namespace f4m_142aecee0

// @f4 0x142aecf00
namespace f4m_142aecf00 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bce8;

// Derives one global setting from another at startup.
void FUN_142aecf00()
{
    DAT_145b5bce8 = DAT_145b5bd2c * 15.0f;
}
}   // namespace f4m_142aecf00

// @f4 0x142aecf20
namespace f4m_142aecf20 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bcec;

// Derives one global setting from another at startup.
void FUN_142aecf20()
{
    DAT_145b5bcec = DAT_145b5bd2c * 180.0f;
}
}   // namespace f4m_142aecf20

// @f4 0x142aecf40
namespace f4m_142aecf40 {
extern float DAT_143845f40;
extern float DAT_145b5bd2c;

void FUN_142aecf40()
{
    DAT_145b5bd2c = DAT_143845f40;
}
}   // namespace f4m_142aecf40

// @f4 0x142aecf60
namespace f4m_142aecf60 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bcf0;

// Derives one global setting from another at startup.
void FUN_142aecf60()
{
    DAT_145b5bcf0 = DAT_145b5bd2c * 270.0f;
}
}   // namespace f4m_142aecf60

// @f4 0x142aecf80
namespace f4m_142aecf80 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bcd4;

// Derives one global setting from another at startup.
void FUN_142aecf80()
{
    DAT_145b5bcd4 = DAT_145b5bd2c * 30.0f;
}
}   // namespace f4m_142aecf80

// @f4 0x142aecfa0
namespace f4m_142aecfa0 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bd00;

// Derives one global setting from another at startup.
void FUN_142aecfa0()
{
    DAT_145b5bd00 = DAT_145b5bd2c * 360.0f;
}
}   // namespace f4m_142aecfa0

// @f4 0x142aecfc0
namespace f4m_142aecfc0 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bce0;

// Derives one global setting from another at startup.
void FUN_142aecfc0()
{
    DAT_145b5bce0 = DAT_145b5bd2c * 45.0f;
}
}   // namespace f4m_142aecfc0

// @f4 0x142aecfe0
namespace f4m_142aecfe0 {
extern float DAT_145b5bd2c;
extern float DAT_145b5bcd8;

// Derives one global setting from another at startup.
void FUN_142aecfe0()
{
    DAT_145b5bcd8 = DAT_145b5bd2c * 5.0f;
}
}   // namespace f4m_142aecfe0
