#include "scene/setting/iplUSBAP.h"

#include "revolution/os/OSInterrupt.h"
#include "revolution/os/OSMessage.h"
#include "revolution/os/OSThread.h"

#include <revolution/wd.h>

#include <string.h>

OSThread usbapThread;
static wchar_t usbapNickname[10];
static OSMessageQueue usbapMessageQ;
static u8 usbapStack[0x1000];

u8* usbapState;
static u8* usbapBSSIDBuf;
static u8* usbapResultBuf;
static u16 usbapChannelBitmap;
static BOOL usbapSomeConnectFlag;
static USBAPRegisterCallbackFn usbapRegisterCb;
static OSMessage usbapMessageQBuf[1];

typedef struct {
    u8 counter;
    u8 bssids[20][6];
} USBAPBSSIDBuf;

#ifdef __cplusplus
extern "C" {
#endif

static void* DoRegistration(void*);

#ifdef __cplusplus
}
#endif

int USBAPCreateThread(int priority) {
    return OSCreateThread(&usbapThread, DoRegistration, NULL, usbapStack + sizeof(usbapStack), sizeof(usbapStack), priority, 1);
}
void USBAPInitQueue() {
    OSInitMessageQueue(&usbapMessageQ, usbapMessageQBuf, ARRAY_LENGTH(usbapMessageQBuf));
}

BOOL USBAPStartRegistration(u64 __unused, u32 priority, BOOL someFlag, const wchar_t* nickname, USBAPRegisterCallbackFn registerCb, u16* resPtr,
                            u8* statePtr) {
    BOOL level;
    int createThreadRes;

    level = OSDisableInterrupts();
    usbapResultBuf = (u8*)resPtr;
    usbapBSSIDBuf = (u8*)statePtr;
    if (usbapThread.state != OS_THREAD_STATE_UNINITIALIZED && !OSIsThreadTerminated(&usbapThread)) {
        OSRestoreInterrupts(level);
        return FALSE;
    }

    if (priority > 31 || nickname == NULL || registerCb == NULL) {
        OSRestoreInterrupts(level);
        return FALSE;
    }

    usbapSomeConnectFlag = someFlag;
    usbapRegisterCb = registerCb;
    memcpy(usbapNickname, nickname, 0x14);
    USBAPInitQueue();
    if (USBAPCreateThread(priority) == TRUE) {
        OSRestoreInterrupts(level);
        while (OSResumeThread(&usbapThread) > 1)
            ;
        return TRUE;
    } else {
        OSRestoreInterrupts(level);
        return FALSE;
    }
}

BOOL USBAPCancelRegistration() {
    // Message value doesn't matter, thread is stopped as soon as ANY message is received
    return OSSendMessage(&usbapMessageQ, (OSMessage)0, 0);
}

BOOL USBAPIsThreadTerminated() {
    return OSIsThreadTerminated(&usbapThread);
}

typedef enum {
    USBAP_REGISTRATION_STATE_WORKING = 0,
    USBAP_REGISTRATION_STATE_DONE_OK = 1,
    USBAP_REGISTRATION_STATE_DONE_ERR = 2,
} USBAPRegistrationResult;

static u8 USBAPGetBSSIDCount(u8* bssidBuf) {
    return *(bssidBuf + offsetof(USBAPBSSIDBuf, counter));
}
static void USBAPSetBSSIDCount(u8* bssidBuf, u8 count) {
    *(bssidBuf + offsetof(USBAPBSSIDBuf, counter)) = count;
}
static u8* USBAPGetBSSID(u8* bssidBuf, int i) {
    return bssidBuf + offsetof(USBAPBSSIDBuf, bssids[i]);
}

static BOOL USBAP_BssidMatches(WDBssDesc* desc, u8* bssidBuf) {
    int j;
    for (j = 0; j < 20; j++) {
        if (memcmp(desc->bssid, USBAPGetBSSID(bssidBuf, j), 6) == 0)
            break;
    }
    return j != 20;
}

static void* DoRegistration(void* __unused_args) {
    WDScanParam scanParams;
    OSMessage msgBuf;
    BOOL isBad;
    BOOL foundMatchingSSID;
    int i;
    int totalCount;
    WDBssDesc* currDesc;
    int state;
    BOOL ret;
    if (WDCheckEnableChannel(&usbapChannelBitmap) != 0) {
        ret = FALSE;
        if (usbapRegisterCb != NULL) {
            usbapRegisterCb(ret);
        }
        goto RETURN;
    }

    do {
        OSYieldThread();

        // Check for termination message (any message is a termination message)
        if (OSReceiveMessage(&usbapMessageQ, &msgBuf, 0) == 1) {
            ret = FALSE;
            if (usbapRegisterCb != NULL) {
                usbapRegisterCb(ret);
            }
            goto RETURN;
        }

        scanParams.maxChannelTime = 100;
        state = USBAP_REGISTRATION_STATE_WORKING;
        scanParams.channelBit = usbapChannelBitmap;
        memset(scanParams.bssid, 0xFF, 6);
        scanParams.type = 0;
        scanParams.ssidLength = 0x20;

        // SSID is NWCUSBAP____??????????
        // ____ are 4 bytes of parameters
        // ?????????? is the nickname of the access point
        memcpy(scanParams.ssid, "NWCUSBAP", 8);
        scanParams.ssid[8] = 0x00;
        scanParams.ssid[9] = 0x01;
        if (usbapSomeConnectFlag == 1)
            scanParams.ssid[9] |= 0x02;

        scanParams.ssid[10] = 0x01;
        scanParams.ssid[11] = 0x00;
        memcpy(scanParams.ssid + 0xc, &usbapNickname, 0x14);

        memset(scanParams.ssidMask, 0, 8);
        memset(scanParams.ssidMask + 8, 0xFF, 0x18);

        if (WDScanOnce((u8*)usbapResultBuf, 0x800, &scanParams) != 0)
            continue;

        totalCount = *(u16*)usbapResultBuf;
        foundMatchingSSID = FALSE;
        isBad = FALSE;
        currDesc = (WDBssDesc*)(usbapResultBuf + 2);
        for (i = 0; i < totalCount; currDesc = (WDBssDesc*)((u16*)currDesc + currDesc->length), i++) {
            if (currDesc->ssidLength != sizeof(currDesc->ssid))
                continue;
            if (strncmp((const char*)currDesc->ssid, "NWCUSBAP", 8) != 0)
                continue;

            if (USBAP_BssidMatches(currDesc, usbapBSSIDBuf))
                continue;

            if (currDesc->ssid[9] == 0x01) {
                memcpy(USBAPGetBSSID(usbapBSSIDBuf, USBAPGetBSSIDCount(usbapBSSIDBuf)), currDesc->bssid, 6);
                foundMatchingSSID = TRUE;
                USBAPSetBSSIDCount(usbapBSSIDBuf, USBAPGetBSSIDCount(usbapBSSIDBuf) + 1);
            } else if (currDesc->ssid[9] == 0x00) {
                isBad = TRUE;
            }
        }
        if (foundMatchingSSID) {
            state = USBAP_REGISTRATION_STATE_DONE_OK + !(isBad == FALSE);
        }
    } while (state == USBAP_REGISTRATION_STATE_WORKING);

    ret = state == USBAP_REGISTRATION_STATE_DONE_OK;
    if (usbapRegisterCb != NULL) {
        usbapRegisterCb(ret);
    }
RETURN:
    return (void*)ret;
}
