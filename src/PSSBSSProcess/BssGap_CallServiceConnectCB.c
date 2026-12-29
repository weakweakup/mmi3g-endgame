/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=12 */
struct BssGapSvcConn {
    int used;
    char *device;
    char *instance;
    char *address;
    char *service;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x2c - 0x24];
    int maxConn;
    int connCount;
    struct BssGapSvcConn *conns;
    char pad38[0x23c - 0x38];
    void *searchReq;
    char pad240[0x3f0 - 0x240];
    char remoteAddr[20];
    int remoteNameDone;
    char pad408[0x58c - 0x408];
    void *connReq;
    void *connTimer;
    int connHandle;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("CDispatcher_SendError2Router");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("CDispatcher_SendInfo2Router");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("CDispatcher_SendGCFStruct2Router");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("StarRec_PAL_strcpy");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("GCFStruct_GetString");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("GCFStruct_CreateEvnt");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("GCFStruct_AppendStringFV");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("GCFStruct_AppendIntFV");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("GCFStruct_FreeGCFStruct");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGap *g), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
void BssGap_RemoveServiceConnection(int id) __asm__("FUN_081a9418");
int BssGap_StrDup(const char *s, char **out) __asm__("FUN_081a97d4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespServiceConnect(const char *error) __asm__("FUN_081aadf8");
int BssGap_GetServiceConnectionHandle(const char *device, const char *instance, const char *address, const char *service) __asm__("FUN_081b0270");
void BssGap_TimeoutServiceConnect(struct BssGap *g) __asm__("FUN_081b0394");

void a2dp_dbg_gap(const char *tag, int code, int handle, const char *service);
int BssGap_CallServiceConnectCB(struct BssGap *g, void *req) __asm__("FUN_081b304c");

static int AddServiceConnection(const char *device, const char *instance, const char *address, const char *service)
{
    int id = -1;
    int i;

    if (bssgap.conns == 0)
        CDispatcher_SendError2Router(bssgap.owner, "AddServiceConnection(): invalid service connection list.");
    else if (bssgap.connCount >= bssgap.maxConn)
        CDispatcher_SendError2Router(bssgap.owner, "AddServiceConnection(): no service connection available.");
    else {
        for (i = 0; i < bssgap.maxConn; i++) {
            if (bssgap.conns[i].used == 0) {
                id = i + 1;
                break;
            }
        }
        if (id == -1)
            CDispatcher_SendError2Router(bssgap.owner,
                "AddServiceConnection(): no service connection list entry found.");
        else if (BssGap_StrDup(device, &bssgap.conns[i].device) == 0)
            CDispatcher_SendError2Router(bssgap.owner, "AddServiceConnection(): CopyString() for 'device' failed.");
        else if (BssGap_StrDup(instance, &bssgap.conns[i].instance) == 0)
            CDispatcher_SendError2Router(bssgap.owner, "AddServiceConnection(): CopyString() for 'instance' failed.");
        else if (BssGap_StrDup(address, &bssgap.conns[i].address) == 0)
            CDispatcher_SendError2Router(bssgap.owner, "AddServiceConnection(): CopyString() for 'address' failed.");
        else if (BssGap_StrDup(service, &bssgap.conns[i].service) == 0)
            CDispatcher_SendError2Router(bssgap.owner, "AddServiceConnection(): CopyString() for 'service' failed.");
        else {
            bssgap.conns[i].used = 1;
            bssgap.connCount++;
        }
    }
    return id;
}

static int EvntServiceConnect(const char *device, const char *instance, const char *address, const char *service,
                              int handle)
{
    int ok = 0;
    void *evnt = 0;

    if (device == 0)
        CDispatcher_SendError2Router(bssgap.owner, "EvntServiceConnect(): invalid parameter: StarRec_NULL == pDevice.");
    else if (instance == 0)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): invalid parameter: StarRec_NULL == pInstance.");
    else if (address == 0)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): invalid parameter: StarRec_NULL == pAddress.");
    else if (service == 0)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): invalid parameter: StarRec_NULL == pService.");
    else if (handle <= 0 || bssgap.maxConn < handle)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): invalid parameter: (0 >= iHandle) || (sGAP.iMaxServiceConnections < iHandle).");
    else if (GCFStruct_CreateEvnt(device, "BSS_GAP_SERVICE_CONNECT", &evnt) != 0)
        CDispatcher_SendError2Router(bssgap.owner, "EvntServiceConnect(): GCFStruct_CreateEvnt() failed.");
    else if (GCFStruct_AppendStringFV(evnt, "instance", instance) != 0)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): GCFStruct_AppendStringFV() for GCF parameter 'instance' failed.");
    else if (GCFStruct_AppendStringFV(evnt, "address", address) != 0)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): GCFStruct_AppendStringFV() for GCF parameter 'address' failed.");
    else if (GCFStruct_AppendStringFV(evnt, "service", service) != 0)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): GCFStruct_AppendStringFV() for GCF parameter 'service' failed.");
    else if (GCFStruct_AppendIntFV(evnt, "handle", handle) != 0)
        CDispatcher_SendError2Router(bssgap.owner,
            "EvntServiceConnect(): GCFStruct_AppendStringFV() for GCF parameter 'handle' failed.");
    else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
        GCFStruct_FreeGCFStruct(evnt);
        CDispatcher_SendError2Router(bssgap.owner, "EvntServiceConnect(): CDispatcher_SendGCFStruct2Router() failed.");
    } else
        ok = 1;
    return ok;
}

int BssGap_CallServiceConnectCB(struct BssGap *g, void *req)
{
    const char *device = 0;
    const char *instance = 0;
    const char *address = 0;
    const char *service = 0;
    int handle = 0;
    int code = 9;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, "CallServiceConnectCB(): invalid component handle.");
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): invalid system call handle.");
    else if (g->connReq != 0) {
        code = 1;
        CDispatcher_SendInfo2Router(g->owner, "CallServiceConnectCB(): system call already busy.");
        BssGap_BusyCommon(req);
    } else if (g->searchReq != 0) {
        code = 2;
        CDispatcher_SendInfo2Router(g->owner, "CallServiceConnectCB(): system call BSS_GAP_DeviceSearch busy.");
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->connReq, BssGap_TimeoutServiceConnect, g, 120, &g->connTimer) == 0)
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): BSS_CreateResp() failed.");
    else if (g->state == 1) {
        code = 3;
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): BSS openend to receive HCI commands.");
        BssGap_RespServiceConnect("BSS_GAP_ERROR_STATE");
    } else if (GCFStruct_GetString(req, "device", &device) != 0) {
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): GCFStruct_GetString() for GCF parameter 'device' failed.");
        BssGap_RespServiceConnect("BSS_GAP_ERROR_DEFAULT");
    } else if (GCFStruct_GetString(req, "instance", &instance) != 0) {
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): GCFStruct_GetString() for GCF parameter 'instance' failed.");
        BssGap_RespServiceConnect("BSS_GAP_ERROR_DEFAULT");
    } else if (GCFStruct_GetString(req, "address", &address) != 0) {
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): GCFStruct_GetString() for GCF parameter 'address' failed.");
        BssGap_RespServiceConnect("BSS_GAP_ERROR_DEFAULT");
    } else if (GCFStruct_GetString(req, "service", &service) != 0) {
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): GCFStruct_GetString() for GCF parameter 'service' failed.");
        BssGap_RespServiceConnect("BSS_GAP_ERROR_DEFAULT");
    } else if ((handle = BssGap_GetServiceConnectionHandle(device, instance, address, service)) > 0) {
        a2dp_dbg_gap("gapconn", 4, handle, service);
        code = -1;
        CDispatcher_SendError2Router(g->owner, "CallServiceConnectCB(): service connection already active.");
        BssGap_RespServiceConnect("BSS_GAP_ERROR_DEFAULT");
    } else {
        g->f20 = 1;
        handle = AddServiceConnection(device, instance, address, service);
        if (handle <= 0) {
            a2dp_dbg_gap("gapconn", 5, handle, service);
            code = -1;
            CDispatcher_SendError2Router(bssgap.owner, "CallServiceConnectCB(): AddServiceConnection() failed.");
            BssGap_RespServiceConnect("BSS_GAP_ERROR_DEFAULT");
        } else if (EvntServiceConnect(device, instance, address, service, handle) == 0) {
            a2dp_dbg_gap("gapconn", 6, handle, service);
            code = -1;
            BssGap_RemoveServiceConnection(handle);
            CDispatcher_SendError2Router(bssgap.owner, "CallServiceConnectCB(): EvntServiceConnect() failed.");
            BssGap_RespServiceConnect("BSS_GAP_ERROR_DEFAULT");
        } else {
            code = 0;
            bssgap.connHandle = handle;
            StarRec_PAL_strcpy(bssgap.remoteAddr, address);
            bssgap.remoteNameDone = 0;
        }
    }
    if (code >= 0)
        a2dp_dbg_gap("gapconn", code, handle, service);
    BSS_Unlock();
    return 0;
}
