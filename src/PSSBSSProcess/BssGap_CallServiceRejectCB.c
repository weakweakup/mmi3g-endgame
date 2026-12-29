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
extern struct BssGapServiceEntry bssgap_services[] __asm__("d_083b5a48");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f394");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ec0c");
extern const char s_address[] __asm__("s_0835ec80");
extern const char s_service[] __asm__("s_083665e4");
extern const char s_inval_comp[] __asm__("s_08366488");
extern const char s_inval_call[] __asm__("s_083664bc");
extern const char s_busy[] __asm__("s_083664f0");
extern const char s_create[] __asm__("s_08366524");
extern const char s_hci[] __asm__("s_08366554");
extern const char s_get_address[] __asm__("s_08366590");
extern const char s_get_service[] __asm__("s_083665ec");
extern const char s_unsupported[] __asm__("s_08366640");
extern const char s_sendmsg[] __asm__("s_0836666c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendMsg2Router(void *owner, const char *msg) __asm__("FUN_08047a18");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void BSS_Lock(void) __asm__("FUN_081a8c74");
void BSS_Unlock(void) __asm__("FUN_081a8c94");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGap *ud), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8e1c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa1dc");
int BssGap_RespServiceReject(const char *error) __asm__("FUN_081aae78");
void BssGap_TimeoutServiceReject(struct BssGap *ud) __asm__("FUN_081b04e4");

void a2dp_dbg_gap(const char *tag, int code, int handle, const char *service);
int BssGap_CallServiceRejectCB(struct BssGap *g, void *req) __asm__("FUN_081b0528");

static void ExecServiceReject(const char *address, const char *service)
{
    char buf[1024];
    int i;

    for (i = 0; i <= 7; i++)
        if (StarRec_PAL_strcmp(bssgap_services[i].service, service) == 0)
            break;
    a2dp_dbg_gap("gaprej", i > 7, i, service);
    if (i > 7) {
        CDispatcher_SendError2Router(bssgap.owner, s_unsupported);
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
        return;
    }
    bssgap.rejectIndex = i;
    bssgap.msgId++;
    if (bssgap.msgId < 1)
        bssgap.msgId = 1;
    StarRec_PAL_sprintf(buf, bssgap_services[i].format, bssgap.msgId, address);
    if (CDispatcher_SendMsg2Router(bssgap.owner, buf) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_sendmsg);
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
    }
}

int BssGap_CallServiceRejectCB(struct BssGap *g, void *req)
{
    const char *address = 0;
    const char *service = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->rejectReq != 0) {
        a2dp_dbg_gap("gaprej", 2, 0, 0);
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->rejectReq, BssGap_TimeoutServiceReject, g, 60, &g->rejectTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespServiceReject(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_address, &address) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_address);
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetString(req, s_service, &service) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_service);
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        ExecServiceReject(address, service);
    }
    BSS_Unlock();
    return 0;
}
