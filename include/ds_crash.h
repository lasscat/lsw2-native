#ifndef LSW2_DS_CRASH_H
#define LSW2_DS_CRASH_H

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*ds_crash_signal_hook_fn)(int sig, const void *fault_addr, const char *fatal_msg);

void ds_runtime_set_crash_hook(ds_crash_signal_hook_fn fn);
void ds_runtime_record_fatal(const char *msg);
const char *ds_runtime_last_fatal(void);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_CRASH_H */
