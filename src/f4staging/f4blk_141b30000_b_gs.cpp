// src/f4staging/f4blk_141b30000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <process.h>
#include <stdlib.h>
#include <wchar.h>
#include <utility>
#include <string>

// @f4 0x141b3b100
namespace f4m_141b3b100 {
extern "C" {
}

// Heap hooks installed by the pad library; null means the C runtime heap.
static void* (__cdecl* DAT_145b67288)(size_t); // DAT_145b67288
// both heap hooks are statics of the pad library's own file (set by its init in the same unit)
static void (__cdecl* DAT_145b67280)(void*);   // DAT_145b67280

extern uint8_t DAT_145b65d42; // DAT_145b65d42
extern uint8_t DAT_145b65d43; // DAT_145b65d43
extern void* DAT_145b65d48;   // DAT_145b65d48

struct DeviceEntry
{
    wchar_t* path;              // +0x00
    uint32_t code;              // +0x08
    uint32_t unk0c;             // +0x0c
    // the open file handle kept as an integer; the listing places the record locals among the protected
    // buffers right under the text arrays, which a void* member here prevents
    uintptr_t handle;           // +0x10
    uintptr_t thread;           // +0x18
    uint16_t vendorId;          // +0x20
    uint16_t productId;         // +0x22
    uint32_t version;           // +0x24
    uint8_t connected;          // +0x28
    uint8_t report[6];          // +0x29
    uint8_t flag2f;             // +0x2f
    uint8_t manufacturer[0x81]; // +0x30
    uint8_t product[0x81];      // +0xb1
    uint8_t serial[0x81];       // +0x132
    uint8_t unk1b3;             // +0x1b3
    uint8_t unk1b4;             // +0x1b4
    uint8_t unk1b5;             // +0x1b5
    uint8_t unk1b6;             // +0x1b6
    uint8_t unk1b7;             // +0x1b7
    uint64_t unk1b8;            // +0x1b8
    uint64_t unk1c0;            // +0x1c0
    uint64_t unk1c8;            // +0x1c8
    uint64_t unk1d0;            // +0x1d0
    uint64_t unk1d8;            // +0x1d8
    uint64_t unk1e0;            // +0x1e0
};

extern DeviceEntry DAT_145b65d60[8]; // DAT_145b65d60
extern uintptr_t DAT_145b66ca0[8];   // DAT_145b66ca0

struct PathFilter
{
    uint8_t used;      // +0x00
    uint8_t report[6]; // +0x01
    uint8_t unk07;     // +0x07
    wchar_t* path;     // +0x08
};

struct DeviceCode
{
    uint8_t used;  // +0x00
    uint8_t unk01; // +0x01
    uint16_t unk02; // +0x02
    uint32_t code; // +0x04
};

extern PathFilter DAT_145b66ce0[4]; // DAT_145b66ce0
extern DeviceCode DAT_145b66d20[4]; // DAT_145b66d20

inline void* allocateBuffer(size_t size)
{
    if (DAT_145b67288)
        return DAT_145b67288(size);
    return malloc(size);
}

inline void freeBuffer(void* memory)
{
    if (DAT_145b67280)
        DAT_145b67280(memory);
    else
        free(memory);
}

// The pad library's allocator: the heap hooks, else the C runtime heap.
// derived from std::allocator for the members the library does not replace
template <class T>
class myallocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef myallocator<U> other;
    };

    myallocator() throw() {}
    myallocator(const myallocator&) throw() {}
    template <class U>
    myallocator(const myallocator<U>&) throw() {}

    T* allocate(size_t count)
    {
        return static_cast<T*>(allocateBuffer(count * sizeof(T)));
    }

    void deallocate(T* memory, size_t)
    {
        freeBuffer(memory);
    }
};

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > WStringBase;

struct WString : public WStringBase
{
    WString(const wchar_t* text)
    {
        assign(text, traits_type::length(text));
    }

    WString& assign(const wchar_t* text, size_t count);
};

class WStringSet
{
public:
    struct Node
    {
        Node* left;    // +0x00
        Node* parent;  // +0x08
        Node* right;   // +0x10
        uint8_t color; // +0x18
        uint8_t isnil; // +0x19
        uint8_t unk1a; // +0x1a
        WString value; // +0x20
    };

    class iterator
    {
    public:
        Node* node;

        iterator(Node* where) : node(where) {}

        bool operator==(const iterator& other) const
        {
            return node == other.node;
        }
    };

    struct NoNode
    {
        uint8_t unk00;
    };

    WStringSet();

    ~WStringSet()
    {
        clear();
        freeBuffer(head);
    }

    // one level of the tree erase, the rest through the out-of-line erase
    void eraseTree(Node* root)
    {
        for (Node* node = root; !node->isnil; root = node)
        {
            FUN_141b37210(this, node->right);
            node = node->left;
            root->value.~WString();
            freeBuffer(root);
        }
    }

    void clear()
    {
        eraseTree(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }

    iterator end()
    {
        return iterator(head);
    }

    iterator lower_bound(const WString& key)
    {
        return iterator(FUN_141b37450(this, &key));
    }

    iterator find(const WString& key)
    {
        iterator where = lower_bound(key);
        return where == end() || key < where.node->value ? end() : where;
    }

    std::pair<iterator, bool> InsertNoHint(bool leftish, const WString& key, NoNode where);

    static Node* FUN_141b36fe0(WStringSet* set);               // _Buyheadnode
    static void FUN_141b37210(WStringSet* set, Node* root);     // _Erase
    static Node* FUN_141b37450(WStringSet* set, const WString* key); // _Lbound

    Node* head;  // +0x00
    size_t size; // +0x08
};

extern WStringSet::NoNode DAT_145b65d5a; // DAT_145b65d5a

inline WStringSet::WStringSet()
{
    head = 0;
    size = 0;
    head = FUN_141b36fe0(this);
}

int FUN_141b32a20();
void FUN_141b39ee0();
bool FUN_141b3c020();
int FUN_141b3aed0(HANDLE handle, uint8_t* report, uint8_t reportSize, uint16_t featureSize);
DeviceEntry* FUN_141b3acf0(uint8_t* report, uint8_t size);
void FUN_141b39d60(const wchar_t* path, uint8_t* report, uint8_t size);
DeviceEntry* FUN_141b39af0(DeviceEntry* device, const wchar_t* path, uint8_t mode);
uint8_t FUN_141b355a0(uint16_t vendorId, uint16_t productId, uint32_t version);
uint8_t FUN_141b35540(uint16_t vendorId, uint16_t productId);
int FUN_141b35790();
void FUN_141b357c0();
uint32_t BcdToDecimal(uint16_t value);

void FUN_141b38bd0(void* device);
void FUN_141b3a070(void* device);

// an open device slot whose path equals this one
inline bool isPathOpen(const wchar_t* path)
{
    for (int knownIndex = 0; knownIndex < 8; ++knownIndex)
    {
        DeviceEntry& known = DAT_145b65d60[knownIndex];
        if (known.path != 0 && wcscmp(known.path, path) == 0 && known.connected == 0)
            return true;
    }
    return false;
}

void FUN_141b3b100()
{
    bool firstPass = true;
    GUID hidGuid;
    memset(&hidGuid, 0, sizeof(hidGuid));
    HidD_GetHidGuid(&hidGuid);
    {
        WStringSet failedPaths;

        while (DAT_145b65d43 != 0)
        {
            if (FUN_141b32a20() != 0)
            {
                HDEVINFO deviceSet = SetupDiGetClassDevsW(&hidGuid, 0, 0, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE | DIGCF_ALLCLASSES);
                if (deviceSet != 0)
                {
                    DWORD index = 0;
                    if (!firstPass)
                    {
                        FUN_141b39ee0();
                        DAT_145b66ce0[0].used = false;
                        DAT_145b66ce0[1].used = false;
                        DAT_145b66ce0[2].used = false;
                        DAT_145b66ce0[3].used = false;
                    }
                    while (DAT_145b65d43 != 0)
                    {
                        SP_DEVICE_INTERFACE_DATA interfaceData;
                        memset(&interfaceData, 0, sizeof(interfaceData));
                        interfaceData.cbSize = sizeof(interfaceData);
                        if (SetupDiEnumDeviceInterfaces(deviceSet, 0, &hidGuid, index, &interfaceData))
                        {
                        DWORD requiredSize = 0;
                        SetupDiGetDeviceInterfaceDetailW(deviceSet, &interfaceData, 0, 0, &requiredSize, 0);
                        SP_DEVICE_INTERFACE_DETAIL_DATA_W* detail = (SP_DEVICE_INTERFACE_DETAIL_DATA_W*)allocateBuffer(requiredSize);
                        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
                        if (SetupDiGetDeviceInterfaceDetailW(deviceSet, &interfaceData, detail, requiredSize, &requiredSize, 0))
                        {
                            PathFilter* matchedFilter = 0;
                            for (int filterIndex = 0; filterIndex < 4; ++filterIndex)
                            {
                                PathFilter& filter = DAT_145b66ce0[filterIndex];
                                if (filter.path != 0 && wcscmp(filter.path, detail->DevicePath) == 0)
                                {
                                    matchedFilter = &filter;
                                    break;
                                }
                            }

                            if (matchedFilter != 0)
                            {
                                if (!isPathOpen(detail->DevicePath))
                                    matchedFilter->used = true;
                            }
                            else if (!isPathOpen(detail->DevicePath) && failedPaths.find(WString(detail->DevicePath)) == failedPaths.end())
                            {
                                HANDLE file = CreateFileW(detail->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
                                if (file != INVALID_HANDLE_VALUE)
                                {
                                    HIDD_ATTRIBUTES attributes;
                                    memset(&attributes, 0, sizeof(attributes));
                                    attributes.Size = sizeof(attributes);
                                    DeviceEntry* matched = 0;
                                    if (HidD_GetAttributes(file, &attributes))
                                    {
                                        uint32_t version = BcdToDecimal(attributes.VersionNumber);
                                        DeviceEntry* device = 0;
                                        if (FUN_141b355a0(attributes.VendorID, attributes.ProductID, version))
                                        {
                                            if (!FUN_141b3c020() || firstPass)
                                                // each early exit closes, frees and steps on by itself; the listing's register seats follow this form,
                                                // the compiler merges the copies into the shared close / free blocks
                                                { CloseHandle(file); freeBuffer(detail); ++index; continue; }

                                            uint8_t report[6];
                                            if (FUN_141b3aed0(file, report, sizeof(report), 0x10) != 0)
                                                { freeBuffer(detail); ++index; continue; }

                                            DeviceEntry deviceA;
                                            memset(&deviceA, 0, sizeof(deviceA));
                                            matched = FUN_141b3acf0(report, 6);
                                            if (matched == 0)
                                            {
                                            deviceA.connected = 0;
                                            deviceA.flag2f = 0;
                                            deviceA.report[0] = report[0];
                                            deviceA.report[1] = report[1];
                                            deviceA.report[2] = report[2];
                                            deviceA.report[3] = report[3];
                                            deviceA.report[4] = report[4];
                                            deviceA.report[5] = report[5];
                                            deviceA.handle = (uintptr_t)file;
                                            deviceA.vendorId = attributes.VendorID;
                                            deviceA.productId = attributes.ProductID;
                                            deviceA.version = version;

                                            wchar_t text[0x81];
                                            memset(deviceA.manufacturer, 0, sizeof(deviceA.manufacturer));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetManufacturerString(file, text, sizeof(text)))
                                                memcpy(deviceA.manufacturer, text, sizeof(deviceA.manufacturer));

                                            memset(deviceA.product, 0, sizeof(deviceA.product));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetProductString(file, text, sizeof(text)))
                                                memcpy(deviceA.product, text, sizeof(deviceA.product));

                                            memset(deviceA.serial, 0, sizeof(deviceA.serial));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetSerialNumberString(file, text, sizeof(text)))
                                                memcpy(deviceA.serial, text, sizeof(deviceA.serial));

                                            device = FUN_141b39af0(&deviceA, detail->DevicePath, 1);
                                            }
                                            else
                                            {
                                                FUN_141b39d60(detail->DevicePath, report, 6);
                                                CloseHandle(file);
                                                if (FUN_141b35790() == 0)
                                                {
                                                    matched->flag2f = 1;
                                                    FUN_141b357c0();
                                                }
                                            }
                                        }
                                        else if (FUN_141b35540(attributes.VendorID, attributes.ProductID))
                                        {
                                            DeviceEntry deviceB;
                                            memset(&deviceB, 0, sizeof(deviceB));
                                            deviceB.handle = (uintptr_t)file;
                                            deviceB.vendorId = attributes.VendorID;
                                            deviceB.productId = attributes.ProductID;
                                            deviceB.version = version;
                                            deviceB.connected = 0;
                                            deviceB.flag2f = 0;
                                            memset(deviceB.report, 0, sizeof(deviceB.report));

                                            wchar_t text[0x81];
                                            memset(deviceB.manufacturer, 0, sizeof(deviceB.manufacturer));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetManufacturerString(file, text, sizeof(text)))
                                                memcpy(deviceB.manufacturer, text, sizeof(deviceB.manufacturer));

                                            memset(deviceB.product, 0, sizeof(deviceB.product));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetProductString(file, text, sizeof(text)))
                                                memcpy(deviceB.product, text, sizeof(deviceB.product));

                                            memset(deviceB.serial, 0, sizeof(deviceB.serial));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetSerialNumberString(file, text, sizeof(text)))
                                                memcpy(deviceB.serial, text, sizeof(deviceB.serial));

                                            device = FUN_141b39af0(&deviceB, detail->DevicePath, 0);
                                            if (firstPass && device != 0)
                                            {
                                                uint32_t code = device->code;
                                                if (code - 1 <= 7)
                                                {
                                                    for (int slotIndex = 0; slotIndex < 4; ++slotIndex)
                                                    {
                                                        DeviceCode& slot = DAT_145b66d20[slotIndex];
                                                        if (!slot.used)
                                                        {
                                                            slot.code = code;
                                                            slot.used = true;
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                        }

                                        if (device != 0 && DAT_145b65d42 != 0)
                                        {
                                        if (FUN_141b35540(device->vendorId, device->productId))
                                        {
                                            if (!DAT_145b65d42)
                                                { CloseHandle(file); freeBuffer(detail); ++index; continue; }
                                            uintptr_t thread = _beginthread(FUN_141b38bd0, 0, device);
                                            device->thread = thread;
                                            if (thread != (uintptr_t)-1)
                                            {
                                                for (int slotIndex = 0; slotIndex < 8; ++slotIndex)
                                                {
                                                    uintptr_t& slot = DAT_145b66ca0[slotIndex];
                                                    if (slot == 0)
                                                    {
                                                        slot = thread;
                                                        break;
                                                    }
                                                }
                                                freeBuffer(detail); ++index; continue;
                                            }
                                            CloseHandle(file); freeBuffer(detail); ++index; continue;
                                        }
                                        else
                                        {
                                            if (!DAT_145b65d42)
                                                { CloseHandle(file); freeBuffer(detail); ++index; continue; }
                                            uintptr_t thread = _beginthread(FUN_141b3a070, 0, device);
                                            device->thread = thread;
                                            if (thread != (uintptr_t)-1)
                                            {
                                                for (int slotIndex = 0; slotIndex < 8; ++slotIndex)
                                                {
                                                    uintptr_t& slot = DAT_145b66ca0[slotIndex];
                                                    if (slot == 0)
                                                    {
                                                        slot = thread;
                                                        break;
                                                    }
                                                }
                                                freeBuffer(detail); ++index; continue;
                                            }
                                            CloseHandle(file); freeBuffer(detail); ++index; continue;
                                        }
                                        { freeBuffer(detail); ++index; continue; }
                                        }
                                    }

                                    if (matched == 0)
                                    {
                                    failedPaths.InsertNoHint(false, WString(detail->DevicePath), DAT_145b65d5a);

                                    CloseHandle(file);
                                    }
                                }
                            }
                        }
                        freeBuffer(detail);
                        ++index;
                        }
                        else if (GetLastError() == ERROR_NO_MORE_ITEMS)
                        {
                            break;
                        }
                    }
                    firstPass = false;
                    SetupDiDestroyDeviceInfoList(deviceSet);
                }
            }
            Sleep(500);
        }

        DAT_145b66ce0[0].used = false;
        DAT_145b66ce0[1].used = false;
        DAT_145b66ce0[2].used = false;
        DAT_145b66ce0[3].used = false;
        FUN_141b39ee0();
    }
    TerminateThread(DAT_145b65d48, 0);
    _endthread();
}
}   // namespace f4m_141b3b100
