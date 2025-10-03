#include "includes/proc.h"

struct proc_dir_entry *makeProc(char *name, umode_t mode, struct proc_dir_entry *parent, const struct proc_ops *ops)
{
    return proc_create(name, mode, parent, ops);
}

void procRemove(struct proc_dir_entry *entry)
{
    proc_remove(entry);
}