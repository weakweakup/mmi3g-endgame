/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct MCtrl_inst {
    int busy;               /* 0x000 */
    char name[0x40];        /* 0x004 */
    unsigned int type;      /* 0x044 */
    int disposition;        /* 0x048 */
    int codecType;          /* 0x04c */
    char localFeat[0x80];   /* 0x050 */
    int autoConnect;        /* 0x0d0 */
    char remoteFeat[0x40];  /* 0x0d4 */
    char bestFeat[0x40];    /* 0x114 */
    int a2dpConnected;      /* 0x154 */
    int f158;               /* 0x158 */
    int avrcpConnected;     /* 0x15c */
    int mediaOpen;          /* 0x160 */
    int a2dpSvcHandle;      /* 0x164 */
    int avrcpSvcHandle;     /* 0x168 */
    int a2dpHandle;         /* 0x16c */
    int avrcpHandle;        /* 0x170 */
    int svcType;            /* 0x174 */
    char pad178[0x188 - 0x178];
    int f188;               /* 0x188 */
    char btAddr[18];        /* 0x18c */
    char pad19e[2];
};

struct MCtrl {
    void *owner;            /* 0x00 */
    int f04;                /* 0x04 */
    unsigned int ctrlMode;  /* 0x08 */
    void *mutex;            /* 0x0c */
};

struct MCtrl_svcConnect {
    struct MCtrl *m;        /* 0x00 */
    char address[18];       /* 0x04 */
    char service[64];       /* 0x16 */
    char instance[64];      /* 0x56 */
    int handle;             /* 0x98 */
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("CDispatcher_SendError2Router");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("CDispatcher_SendInfo2Router");
int StarRec_PAL_MutexWait(void *mutex) __asm__("StarRec_PAL_MutexWait");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("StarRec_PAL_MutexSignal");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("StarRec_PAL_strcpy");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("StarRec_PAL_memset");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("StarRec_PAL_sprintf");
void internStarRec_PAL_free(void *p) __asm__("internStarRec_PAL_free");

int MediaCtrl_GetMediaDataPtrByName(struct MCtrl *m, const char *name, struct MCtrl_inst **out) __asm__("FUN_08229d14");
int MCtrl_GetServiceTypeID(const char *svc, int *out) __asm__("FUN_081fb994");
void MCtrlDump(struct MCtrl *m) __asm__("FUN_0822a9c8");
int sMCtrl_HexStr2Bin(const char *src, unsigned char *dst, int len) __asm__("FUN_0822a928");
int MCtrl_BssA2dpAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst, int *out) __asm__("FUN_0822ba94");
int MCtrl_BssA2dpConnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822b3cc");
int MCtrl_BssA2dpConfigure_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822b808");
int MCtrl_BssA2dpStart_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822c118");
int MCtrl_BssA2dpDisconnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822c7f0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("StarRec_PAL_strlen");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

extern int a2dp_aacSink;
extern int a2dp_linkError;

enum { CODEC_SBC = 0, CODEC_AAC = 2, SERVICE_A2DP_SOURCE = 2 };
int MCtrl_BssAvrcpAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst, int *out) __asm__("FUN_0822ce30");
int MCtrl_BssAvrcpConnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822d128");
int MCtrl_MediaOpen_Call(struct MCtrl *m, struct MCtrl_inst *inst, int reopen) __asm__("FUN_0822d640");
int MCtrl_BSSServiceConnected_Call(struct MCtrl *m, int handle, int ok) __asm__("FUN_0822db7c");
int MCtrl_MediaConnected_Event(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822e06c");

static int sMctrl_CalculateBestFeatureMatch(struct MCtrl *m, struct MCtrl_inst *pInstData)
{
    int ret = 0;
    unsigned char local[16];
    unsigned char remote[16];
    unsigned char best[16];
    unsigned int len = 0;
    unsigned int i;

    if (m == 0) {
        ret = 1;
    } else if (pInstData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, "sMctrl_CalculateBestFeatureMatch(), invalid parameter pInstData.");
    } else if (sMCtrl_HexStr2Bin(pInstData->localFeat, local, 16) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, "sMctrl_CalculateBestFeatureMatch(), couldn't convert local features.");
    } else if (sMCtrl_HexStr2Bin(pInstData->remoteFeat, remote, 16) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, "sMctrl_CalculateBestFeatureMatch(), couldn't convert local features.");
    } else {
        StarRec_PAL_memset(best, 0, 16);
        if (pInstData->codecType == 0) {
            len = 4;
            if ((local[0] & remote[0]) & 0x20)
                best[0] |= 0x20;
            else if ((local[0] & remote[0]) & 0x10)
                best[0] |= 0x10;
            else if ((local[0] & remote[0]) & 0x40)
                best[0] |= 0x40;
            else if ((local[0] & remote[0]) & 0x80)
                best[0] |= 0x80;

            if ((local[0] & remote[0]) & 0x01)
                best[0] |= 0x01;
            else if ((local[0] & remote[0]) & 0x02)
                best[0] |= 0x02;
            else if ((local[0] & remote[0]) & 0x04)
                best[0] |= 0x04;
            else if ((local[0] & remote[0]) & 0x08)
                best[0] |= 0x08;

            if ((local[1] & remote[1]) & 0x10)
                best[1] |= 0x10;
            else if ((local[1] & remote[1]) & 0x20)
                best[1] |= 0x20;
            else if ((local[1] & remote[1]) & 0x40)
                best[1] |= 0x40;
            else if ((local[1] & remote[1]) & 0x80)
                best[1] |= 0x80;

            if ((local[1] & remote[1]) & 0x04)
                best[1] |= 0x04;
            else if ((local[1] & remote[1]) & 0x08)
                best[1] |= 0x08;

            if ((local[1] & remote[1]) & 0x01)
                best[1] |= 0x01;
            else if ((local[1] & remote[1]) & 0x02)
                best[1] |= 0x02;

            if (remote[2] > local[2])
                best[2] = remote[2];
            else
                best[2] = local[2];

            if (remote[3] < local[3]) {
                best[3] = remote[3];
                best[2] = remote[3];
            } else {
                best[3] = local[3];
                best[2] = local[3];
            }
        } else if (pInstData->codecType == CODEC_AAC) {
            unsigned int rate;

            len = 6;
            rate = (remote[3] & 0x7f) << 16 | remote[4] << 8 | remote[5];
            if (rate == 0 || rate > 256000)
                rate = 256000;
            best[0] = 0x80;
            if (remote[1] & 0x01)
                best[1] = 0x01;
            else if (remote[2] & 0x80)
                best[2] = 0x80;
            else
                ret = 1;
            if (remote[2] & 0x04)
                best[2] |= 0x04;
            else if (remote[2] & 0x08)
                best[2] |= 0x08;
            else
                ret = 1;
            best[3] = (remote[3] & 0x80) | rate >> 16;
            best[4] = rate >> 8;
            best[5] = rate;
            if (StarRec_PAL_strlen(pInstData->remoteFeat) < 12 || !(remote[0] & 0x80))
                ret = 1;
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, "sMctrl_CalculateBestFeatureMatch(), feature calculator does not work for codec type %d.");
        } else {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, "sMctrl_CalculateBestFeatureMatch(), feature calculator does not work for codec type %d.");
        }
        for (i = 0; ret == 0 && i < len; i++)
            StarRec_PAL_sprintf(&pInstData->bestFeat[i * 2], "%02x", best[i]);
    }
    return ret;
}

static int sMCtrl_A2dpOpen(struct MCtrl *m, struct MCtrl_inst *pInst, int codec)
{
    int step = 1;

    pInst->codecType = codec;
    a2dp_linkError = 0;
    if (MCtrl_BssA2dpConnect_Call(m, pInst) == 0) {
        step = 2;
        if (sMctrl_CalculateBestFeatureMatch(m, pInst) == 0) {
            step = 3;
            if (MCtrl_BssA2dpConfigure_Call(m, pInst) == 0) {
                step = 4;
                if (MCtrl_BssA2dpStart_Call(m, pInst) == 0)
                    step = 0;
            }
        }
        if (step != 0) {
            MCtrl_BssA2dpDisconnect_Call(m, pInst);
            pInst->a2dpHandle = -1;
        }
    }
    a2dp_dbg_conn("a2dpcodec", codec, step, a2dp_linkError);
    return step;
}

static int sMCtrl_Connect(struct MCtrl *m, const char *BTAddress, const char *pService, const char *pInstance, int handle)
{
    int err = 0;
    int state = 1;
    struct MCtrl_inst *pInst = 0;
    int svcType = 0;
    int a2dpAcc = 0;
    int avrcpAcc = 0;

    if (m == 0) {
        return 1;
    } else if (BTAddress == 0) {
        CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), invalid parameter \"BTAddress\".");
        return 1;
    } else if (pService == 0) {
        CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), invalid parameter \"pService\".");
        return 1;
    } else if (pInstance == 0) {
        CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), invalid parameter \"pInstance\".");
        return 1;
    }

    while (state != 0) {
        if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), function call StarRec_PAL_MutexWait() failed.");
        } else {
            switch (m->ctrlMode) {
            case 0:
                break;
            case 1:
                state = 0;
                break;
            case 2:
                state = 0;
                break;
            default:
                state = 0;
                CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), invalid control mode.");
                break;
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), function call StarRec_PAL_MutexSignal() failed.");
            }
        }

        switch (state) {
        case 0:
            break;
        case 1:
            if (MediaCtrl_GetMediaDataPtrByName(m, pInstance, &pInst) != 0) {
                state = 11;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), MediaCtrl_GetMediaDataPtrByName() failed, wrong or unknown media instance (please check media configuration).");
                MCtrlDump(m);
            } else if (pInst->disposition != 1) {
                state = 11;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), media disposition isn't correct (please check media configuration).");
                MCtrlDump(m);
            } else if (pInst->type > 1) {
                state = 11;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), media type isn't set to neither MEDIA_TYPE_BT_PLAYER nor MEDIA_TYPE_HEADPHONE(please check media configuration).");
                MCtrlDump(m);
            } else {
                state = 2;
            }
            break;
        case 2:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
                MCtrlDump(m);
            } else if (MCtrl_GetServiceTypeID(pService, &svcType) != 0) {
                state = 11;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), MCtrl_GetServiceTypeID() failed, wrong or unknown service identifier.");
                MCtrlDump(m);
            } else {
                pInst->svcType = svcType;
                state = 3;
            }
            break;
        case 3:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData and pServiceCfg pointer respectively.");
                MCtrlDump(m);
            } else if (err == 0) {
                switch (svcType) {
                case 1:
                case 2:
                    pInst->a2dpSvcHandle = handle;
                    break;
                case 3:
                case 4:
                    pInst->avrcpSvcHandle = handle;
                    break;
                default:
                    pInst->a2dpSvcHandle = handle;
                    break;
                }
                StarRec_PAL_strcpy(pInst->btAddr, BTAddress);
                pInst->f188 = 0;
                state = 4;
            }
            break;
        case 4:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
                MCtrlDump(m);
            } else {
                switch (svcType) {
                case 1:
                case 2:
                    if (pInst->a2dpHandle != -1) {
                        state = 11;
                        err = 1;
                        CDispatcher_SendError2Router(m->owner,
                            "sMCtrl_Connect(), media instance already connected to service, please dissconnect first.");
                        MCtrlDump(m);
                    } else {
                        state = 5;
                    }
                    break;
                case 3:
                case 4:
                    if (pInst->avrcpHandle != -1) {
                        state = 11;
                        err = 1;
                        CDispatcher_SendError2Router(m->owner,
                            "sMCtrl_Connect(), media instance already connected to service, please dissconnect first.");
                        MCtrlDump(m);
                    } else {
                        state = 8;
                    }
                    break;
                default:
                    state = 11;
                    err = 1;
                    CDispatcher_SendError2Router(m->owner,
                        "sMCtrl_Connect(), internal failure, unknown service identifer.");
                    MCtrlDump(m);
                    break;
                }
            }
            break;
        case 5:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
            } else {
                state = 6;
                if (MCtrl_BssA2dpAccept_Call(m, pInst, &a2dpAcc) == 0) {
                    pInst->a2dpConnected = 1;
                    state = 7;
                }
            }
            break;
        case 6:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
            } else {
                int step = 1;
                int reached = 1;

                if (svcType == SERVICE_A2DP_SOURCE && a2dp_aacSink) {
                    step = sMCtrl_A2dpOpen(m, pInst, CODEC_AAC);
                    reached = step != 1 || a2dp_linkError == 0;
                    if (step != 0 && reached) {
                        int accepted = MCtrl_BssA2dpAccept_Call(m, pInst, &a2dpAcc) == 0;

                        a2dp_dbg_conn("a2dpaccept", accepted, a2dpAcc, 0);
                        if (accepted)
                            step = 0;
                    }
                }
                if (step != 0 && reached)
                    step = sMCtrl_A2dpOpen(m, pInst, CODEC_SBC);
                if (step != 0) {
                    pInst->a2dpConnected = 0;
                    state = 11;
                    err = 1;
                } else {
                    pInst->a2dpConnected = 1;
                    state = 7;
                }
            }
            break;
        case 7:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
            } else if (pInst->autoConnect != 0 && pInst->avrcpConnected == 0) {
                state = 8;
            } else {
                state = 10;
            }
            break;
        case 8:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
            } else {
                state = 9;
                if (MCtrl_BssAvrcpAccept_Call(m, pInst, &avrcpAcc) == 0) {
                    pInst->avrcpConnected = 1;
                    state = 10;
                }
            }
            break;
        case 9:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
            } else if (MCtrl_BssAvrcpConnect_Call(m, pInst) != 0) {
                if (svcType != 3 && svcType != 4) {
                    pInst->avrcpConnected = 0;
                    pInst->avrcpHandle = -1;
                    state = 10;
                } else {
                    pInst->avrcpConnected = 0;
                    pInst->avrcpHandle = -1;
                    state = 11;
                    err = 1;
                }
            } else {
                pInst->avrcpConnected = 1;
                state = 10;
            }
            break;
        case 10:
            if (pInst == 0) {
                state = 0;
                err = 1;
                CDispatcher_SendError2Router(m->owner,
                    "sMCtrl_Connect(), internal failure, invalid pInstData pointer.");
            } else if (MCtrl_MediaOpen_Call(m, pInst, pInst->mediaOpen == 1) != 0) {
                pInst->mediaOpen = 0;
                state = 11;
                err = 1;
            } else {
                pInst->mediaOpen = 1;
                state = 11;
            }
            break;
        case 11:
            if (MCtrl_BSSServiceConnected_Call(m, handle, err == 0) != 0)
                CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), MediaCtrl_BTServiceConnected_Call() failed.");
            if (err == 1) {
                state = 0;
                if (pInst != 0) {
                    switch (svcType) {
                    case 1:
                    case 2:
                        pInst->a2dpSvcHandle = -1;
                        break;
                    case 3:
                    case 4:
                        pInst->avrcpSvcHandle = -1;
                        break;
                    default:
                        pInst->a2dpSvcHandle = -1;
                        break;
                    }
                    StarRec_PAL_memset(pInst->btAddr, 0, 18);
                }
            } else {
                state = 12;
            }
            break;
        case 12:
            if (pInst != 0 && pInst->busy == 0) {
                if (MCtrl_MediaConnected_Event(m, pInst) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner,
                        "sMCtrl_Connect(), function call MCtrl_MediaConnected_Event() failed.");
                }
            }
            state = 0;
            break;
        default:
            state = 0;
            err = 1;
            CDispatcher_SendError2Router(m->owner, "sMCtrl_Connect(), invalid state.");
            break;
        }
    }
    return err;
}

void MCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pv, int cmd) __asm__("FUN_0822ac34");

void MCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pv, int cmd)
{
    struct MCtrl_svcConnect *pData = pv;

    if (pv == 0)
        return;
    if (pData->m != 0) {
        if (cmd == 1)
            sMCtrl_Connect(pData->m, pData->address, pData->service, pData->instance, pData->handle);
        else if (cmd == 2)
            CDispatcher_SendWarning2Router(pData->m->owner,
                "MCtrl_GcfMsgMgr_Event_ServiceConnectCB(), event BSS_GAP_SERVICE_CONNECT aborted.");
        else
            CDispatcher_SendWarning2Router(pData->m->owner,
                "MCtrl_GcfMsgMgr_Event_ServiceConnectCB(), event BSS_GAP_SERVICE_CONNECT discarded.");
    }
    internStarRec_PAL_free(pData);
}
