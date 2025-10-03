#include <linux/proc_fs.h>

struct proc_dir_entry *makeProc(char *name, umode_t mode, struct proc_dir_entry *parent, const struct proc_ops *ops);

void procRemove(struct proc_dir_entry *entry);