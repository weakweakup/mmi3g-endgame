/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x38 - 0x24];
    int msgId;
    char pad3c[0x5ac - 0x3c];
    void *rejectReq;
    void *rejectTimer;
    int rejectIndex;
};

struct BssGapServiceEntry {
    const char *service;
    const char *format;
    const char *result;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("CDispatcher_SendError2Router");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("CDispatcher_SendInfo2Router");
int CDispatcher_SendMsg2Router(void *owner, const char *msg) __asm__("CDispatcher_SendMsg2Router");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("GCFStruct_GetString");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("StarRec_PAL_strcmp");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("StarRec_PAL_sprintf");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGap *ud), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespServiceReject(const char *error) __asm__("FUN_081ab030");
void BssGap_TimeoutServiceReject(struct BssGap *ud) __asm__("FUN_081b069c");

void a2dp_dbg_gap(const char *tag, int code, int handle, const char *service);
int BssGap_CallServiceRejectCB(struct BssGap *g, void *req) __asm__("FUN_081b06e0");

struct BssGapServiceEntry bssgap_services[] __asm__("d_083b5a48") = {
    { "A2DP_SOURCE", "CALL BSS_GAP_ServiceReject:%d BSS_A2DP_Reject remoteAddr='%s' localStreamrole=SINK ;",
        "BSS_A2DP_OK" },
    { "A2DP_SINK", "CALL BSS_GAP_ServiceReject:%d BSS_A2DP_Reject remoteAddr='%s' localStreamrole=SOURCE ;",
        "BSS_A2DP_OK" },
    { "AVRCP_CONTROLLER", "CALL BSS_GAP_ServiceReject:%d BSS_AVRCP_Reject addr='%s' role=TARGET ;", "BSS_AVRCP_OK" },
    { "AVRCP_TARGET", "CALL BSS_GAP_ServiceReject:%d BSS_AVRCP_Reject addr='%s' role=CONTROLLER ;", "BSS_AVRCP_OK" },
    { "HSP", "CALL BSS_GAP_ServiceReject:%d BSS_HSPGW_Reject address='%s' ;", "BSS_HSPGW_OK" },
    { "OPP", "CALL BSS_GAP_ServiceReject:%d BSS_OPP_Reject address='%s' ;", "BSS_OPP_OK" },
    { "HFPGW", "CALL BSS_GAP_ServiceReject:%d BSS_HFP_Reject address='%s' ;", "BSS_HFP_ERROR_NONE" },
    { "SPPCRD", "CALL BSS_GAP_ServiceReject:%d BSS_SPPCRD_Reject address='%s' ;", "BSS_SPPCRD_ERROR_NONE" },
};

static void ExecServiceReject(const char *address, const char *service)
{
    char buf[1024];
    int i;

    for (i = 0; i <= 7; i++)
        if (StarRec_PAL_strcmp(bssgap_services[i].service, service) == 0)
            break;
    a2dp_dbg_gap("gaprej", i > 7, i, service);
    if (i > 7) {
        CDispatcher_SendError2Router(bssgap.owner, "ExecServiceReject(): service not supported.");
        BssGap_RespServiceReject("BSS_GAP_ERROR_DEFAULT");
        return;
    }
    bssgap.rejectIndex = i;
    bssgap.msgId++;
    if (bssgap.msgId < 1)
        bssgap.msgId = 1;
    StarRec_PAL_sprintf(buf, bssgap_services[i].format, bssgap.msgId, address);
    if (CDispatcher_SendMsg2Router(bssgap.owner, buf) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, "ExecServiceReject(): CDispatcher_SendMsg2Router() failed.");
        BssGap_RespServiceReject("BSS_GAP_ERROR_DEFAULT");
    }
}

int BssGap_CallServiceRejectCB(struct BssGap *g, void *req)
{
    const char *address = 0;
    const char *service = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, "CallServiceRejectCB(): invalid component handle.");
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, "CallServiceRejectCB(): invalid system call handle.");
    else if (g->rejectReq != 0) {
        a2dp_dbg_gap("gaprej", 2, 0, 0);
        CDispatcher_SendInfo2Router(g->owner, "CallServiceRejectCB(): system call already busy.");
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->rejectReq, BssGap_TimeoutServiceReject, g, 60, &g->rejectTimer) == 0)
        CDispatcher_SendError2Router(g->owner, "CallServiceRejectCB(): BSS_CreateResp() failed.");
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, "CallServiceRejectCB(): BSS openend to receive HCI commands.");
        BssGap_RespServiceReject("BSS_GAP_ERROR_STATE");
    } else if (GCFStruct_GetString(req, "address", &address) != 0) {
        CDispatcher_SendError2Router(g->owner,
            "CallServiceRejectCB(): GCFStruct_GetString() for GCF parameter 'address' failed.");
        BssGap_RespServiceReject("BSS_GAP_ERROR_DEFAULT");
    } else if (GCFStruct_GetString(req, "service", &service) != 0) {
        CDispatcher_SendError2Router(g->owner,
            "CallServiceRejectCB(): GCFStruct_GetString() for GCF parameter 'service' failed.");
        BssGap_RespServiceReject("BSS_GAP_ERROR_DEFAULT");
    } else {
        g->f20 = 1;
        ExecServiceReject(address, service);
    }
    BSS_Unlock();
    return 0;
}
