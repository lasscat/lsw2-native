/* Offline wireless completions on the emulation thread. */
#ifndef LSW2_DS_NET_H
#define LSW2_DS_NET_H

#ifdef __cplusplus
extern "C" {
#endif

/* Deliver the completions queued before this poll. Callbacks can queue more work. */
void ds_net_poll(void);
void ds_net_reset(void);

#ifdef __cplusplus
}
#endif

#endif
